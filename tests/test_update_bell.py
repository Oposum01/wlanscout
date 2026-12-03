"""New firmware pinned in the bell (3.2.1): asked when the page starts,
the entry on top of the list leads to Settings, Sensor, where the
update button is green."""

import hashlib


def sensor(app, running="2.7.0", latest="2.7.1", board="kit", ota=1):
    app.api["status"] = dict(app.api["status"], version=running,
                             boardid=board, ota=ota, cfgseq=0, cfgver=0,
                             boot=1)
    app.api["system"]["version"] = running
    app.api["system"]["boardid"] = board
    app.api["changes"] = {"boot": 1, "seq": 0, "changes": []}

    if latest:
        image = b"\xe9" * 64
        app.updates["version.json"] = {
            "version": latest, "size": len(image),
            "sha256": hashlib.sha256(image).hexdigest()}

    app.open()


def panel(app):
    app.js("toggleChanges()")
    return app.js("document.getElementById('changesPanel').innerText")


def green(app, button):
    return app.js("b => document.getElementById(b).classList"
                  ".contains('updateReady')", button)


def test_asked_at_start_and_pinned_on_top(app):
    sensor(app)
    app.page.wait_for_function("() => updateLatest !== null")

    # Without opening Settings
    assert app.js("uiPage") != "settings"
    assert app.update_requests.count("version.json") == 1

    app.page.wait_for_function("() => cfgList.boot === 1")
    assert app.js("document.getElementById('bellCount').innerText") == "1"
    assert app.js("document.getElementById('bellBtn').title") == \
        "New firmware v2.7.1"

    text = panel(app)
    assert text.startswith("New firmware v2.7.1")
    assert text.index("New firmware") < text.index("Configuration changes")

    # Opened is seen, the entry stays pinned
    app.js("toggleChanges()")
    assert app.js("document.getElementById('bellCount').innerText") == "0"
    assert panel(app).startswith("New firmware v2.7.1")


def test_click_leads_to_settings_sensor_with_green_button(app):
    sensor(app)
    app.page.wait_for_function("() => updateLatest !== null")

    app.js("toggleChanges()")
    app.page.locator("#changesPanel .chg.update").click()

    assert app.js("uiPage") == "settings"
    assert app.js("document.querySelector('#setTabs button.active')"
                  ".dataset.tab") == "sensor"
    assert not app.js("document.getElementById('changesPanel')"
                      ".classList.contains('open')")

    app.page.wait_for_function(
        "() => document.getElementById('otaFetch').style.display !== 'none'")
    assert green(app, "otaFetch")
    assert app.js("getComputedStyle(document.getElementById('otaFetch'))"
                  ".backgroundColor") == "rgb(36, 100, 43)"


def test_up_to_date_nothing_pinned_nothing_green(app):
    sensor(app, latest="2.7.0")
    app.page.wait_for_function("() => updateLatest !== null")

    assert "New firmware" not in panel(app)
    assert not green(app, "otaFetch")
    assert not green(app, "otaFlasher")


def test_flasher_green_without_page_updates(app):
    sensor(app, board="xiao", ota=0)
    app.page.wait_for_function("() => updateLatest !== null")

    assert app.js("updateBase()").endswith("/xiao/")
    assert "New firmware v2.7.1" in panel(app)
    assert green(app, "otaFlasher")


def test_reload_takes_the_kept_answer(app):
    sensor(app)
    app.page.wait_for_function("() => updateLatest !== null")

    app.page.reload()
    app.page.wait_for_function("() => updateLatest !== null")

    assert app.update_requests.count("version.json") == 1
    assert panel(app).startswith("New firmware v2.7.1")


def test_older_firmware_asks_only_in_settings(app):
    app.api["system"]["version"] = "2.7.0"
    app.updates["version.json"] = {"version": "2.7.1"}
    app.open()
    app.page.wait_for_timeout(800)

    # No board in /api/status: the check waits for /api/system
    assert app.update_requests.count("version.json") == 0

    app.js("showSettings()")
    app.page.wait_for_function("() => updateLatest !== null")

    assert app.update_requests.count("version.json") == 1
