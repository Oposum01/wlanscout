"""Backup and Restore under Settings -> System."""
from test_settings_tabs import settings


def test_backup_downloads_a_named_file(opened):
    opened.page.route("**/api/backup*", lambda r: r.fulfill(
        status=200, content_type="application/octet-stream",
        body=b"WLKP" + bytes(300)))
    settings(opened)

    with opened.page.expect_download() as info:
        opened.js("backupSensor()")

    name = info.value.suggested_filename

    assert name.startswith("wlanscout-") and name.endswith(".wlsbak")
    opened.page.wait_for_function(
        "() => document.getElementById('otaStatus').innerText"
        ".startsWith('backup saved')")


def test_backup_with_frames_asks_for_them(opened):
    urls = []

    def answer(r):
        urls.append(r.request.url)
        r.fulfill(status=200, body=b"x")

    opened.page.route("**/api/backup*", answer)
    settings(opened)
    opened.js("document.getElementById('keepPcap').checked = true")

    with opened.page.expect_download():
        opened.js("backupSensor()")

    assert urls[-1].endswith("/api/backup?pcap=1")


def test_backup_refused_says_why(opened):
    opened.page.route("**/api/backup*", lambda r: r.fulfill(
        status=500, body="the file system is full"))
    settings(opened)
    opened.js("backupSensor()")

    opened.page.wait_for_function(
        "() => document.getElementById('otaStatus').innerText === "
        "'backup failed: the file system is full'")


def test_backup_is_not_connection_lost(opened):
    # The sensor answers nothing while it writes
    held = []

    opened.page.route("**/api/backup*", lambda r: held.append(r))
    settings(opened)
    opened.js("void backupSensor()")
    opened.page.wait_for_function("() => backupRunning")
    opened.page.wait_for_timeout(300)

    status = "document.getElementById('status').innerText"

    opened.js("showOffline()")
    assert "do not reload" in opened.js(status)

    with opened.page.expect_download():
        held[0].fulfill(status=200, body=b"x")

    opened.page.wait_for_function("() => !backupRunning")
    opened.js("clearOfflineText()")
    assert opened.js(status) == ""

    opened.js("showOffline()")
    assert opened.js(status) == "Connection lost"


def choose(app, tmp_path, accept=True):
    path = tmp_path / "wlanscout-Jan-2026-12-10-1500.wlsbak"
    path.write_bytes(b"WLKP" + bytes(100))

    app.page.once("dialog", lambda d: d.accept() if accept else d.dismiss())
    app.page.set_input_files("#restoreFile", str(path))
    app.page.wait_for_timeout(300)


def test_restore_uploads_and_restarts(opened, tmp_path):
    settings(opened)
    choose(opened, tmp_path)

    assert "/api/restore" in opened.http_api
    assert opened.js("document.getElementById('otaStatus').innerText") == \
        "backup restored, restarting"


def test_restore_cancelled_sends_nothing(opened, tmp_path):
    settings(opened)
    choose(opened, tmp_path, accept=False)

    assert "/api/restore" not in opened.http_api
    assert not opened.js("otaBusy")


def test_restore_refused(app, tmp_path):
    app.api["restore"] = {"ok": 0, "error": "a backup of another sensor"}
    app.open()
    settings(app)
    choose(app, tmp_path)

    assert app.js("document.getElementById('otaStatus').innerText") == \
        "restore failed: a backup of another sensor"
    assert not app.js("otaBusy")
