"""source/wlanscout/keep_layout.h: per kept section the hash of its
layout."""

import importlib.util
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent


def tool():
    spec = importlib.util.spec_from_file_location(
        "make_keep_layout", ROOT / "tools" / "make_keep_layout.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)

    return mod


def test_keep_layout_is_current():
    # After a change to a saved structure:
    # python3 tools/make_keep_layout.py
    mod = tool()

    assert mod.OUT.read_text() == mod.header()


def test_a_changed_field_changes_only_its_sections(monkeypatch):
    mod = tool()
    before = {k: v[1] for k, v in mod.layouts().items()}

    real = mod.sources

    def changed():
        srcs = real()
        name = next(n for n, t in srcs.items() if "struct WiFiNetwork : DeviceIds" in t)
        srcs[name] = srcs[name].replace("struct WiFiNetwork : DeviceIds\n{",
                                        "struct WiFiNetwork : DeviceIds\n{ int extra;", 1)
        return srcs

    monkeypatch.setattr(mod, "sources", changed)
    after = {k: v[1] for k, v in mod.layouts().items()}

    assert {k for k in before if before[k] != after[k]} == \
        {"NETWORKS", "SIXNETS"}


def test_nested_structures_are_followed():
    text = tool().layouts()["NETWORKS"][0]

    # WiFiNetwork holds its multi-link info
    assert "\nMloInfo=" in text
    assert "MAX_NETWORKS=" in text


def test_every_section_of_the_firmware_has_a_layout():
    src = (ROOT / "source" / "wlanscout" / "41_keep.ino").read_text()
    used = set(__import__("re").findall(r"KEEP_LAYOUT_(\w+)", src))

    assert used == set(tool().SECTIONS)
