#!/usr/bin/env python3
"""Builds the phone apps of NAFSAN MARS R1 (ESP32 edition) - run:  python build_app.py

  NafsanMars_Android.aia       MIT App Inventor project (Android, Bluetooth)
  NafsanMars_WiFi_iPhone.html  the Wi-Fi controller page (iPhone / iPad / any browser); the robot serves this
                          page itself at http://192.168.4.1 - built into the firmware as
                          Firmware/NafsanMars_ESP32/app_page.h
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "Common"))
import esp_app  # noqa: E402

H = lambda t, c, cls="": {"text": t, "hold": c, "cls": cls}          # drive while held  # noqa: E731
T = lambda t, c, cls="purple", st=None: {"text": t, "tap": c, "cls": cls, "status": st}  # noqa: E731

CFG = {
    "title": "NAFSAN MARS R1", "sub": "6-wheel rocker-bogie rover · ESP32 edition", "accent": "#e65100",
    "tele": "Eyes -- cm",
    "items": [
        ("row", [H("↖", "G", "big"), H("▲", "F", "big acc"), H("↗", "I", "big")]),
        ("row", [H("⟲", "L", "big acc"), T("■", "S", "big red"), H("⟳", "R", "big acc")]),
        ("row", [H("↙", "H", "big"), H("▼", "B", "big acc"), H("↘", "J", "big")]),
        ("slider", {"id": "spd", "label": "Speed", "min": 1, "max": 10, "value": 7, "cmd": "#", "digit": True,
                    "sendOnConnect": True}),
        ("row", [T("MAX SPEED", "q", "grey")]),
        ("sec", "Mast camera head"),
        ("row", [T("◀ LOOK", "P", "cyan"), T("LOOK ▲", "U", "cyan"), T("LOOK ▶", "O", "cyan")]),
        ("row", [T("CENTRE", "N", "cyan"), T("LOOK ▼", "u", "cyan"), T("PANORAMA", "K", "cyan", "Panorama")]),
        ("sec", "Rover"),
        ("row", [{"text": "HORN", "hold": "V", "up": "v", "cls": "green"},
                 T("ALL STOP", "D", "red", "Everything stopped")]),
        ("sec", "Modes"),
        ("row", [T("MANUAL", "M", "grey", "Manual"), T("AUTO EXPLORE", "A", "grey", "Auto explore"),
                 T("CALIBRATE", "C", "grey", "Calibrate: every servo at its centre")]),
    ],
    "note": "Held arrows drive, release = stop.",
    "note_wifi": "Held arrows drive, release = stop.<br>Wi-Fi: NAFSAN-MARS-xxxx · password nafsan123 · http://192.168.4.1<br>Android app (Bluetooth): PhoneApp/NafsanMars_Android.aia",
}

if __name__ == "__main__":
    esp_app.build_all(CFG, HERE, "NafsanMars", "MARS",
                      os.path.join(HERE, "..", "Firmware", "NafsanMars_ESP32"),
                      os.path.join(HERE, "..", "Images", "phone_app.png"))
