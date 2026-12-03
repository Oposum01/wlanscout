"""The version line in the header."""


def test_version_line_without_static_ip(app):
    # Removed in 3.1.17: it pushed the line wider than a phone screen;
    # Settings still names the address mode
    app.api["status"] = dict(app.api["status"], static=1,
                             ip="192.168.1.23")
    app.open()

    text = app.js("document.getElementById('version').innerText")

    assert text.startswith("v")
    assert "static" not in text
    assert "192.168.1.23" not in text
