# -*- coding: utf-8 -*-
"""Bộ hiệu chuẩn tự động Microsoft Word COM: Đưa toàn bộ các Chương (hiện tại 13 Chương) về ĐÚNG 24 TRANG."""
import json
import os
import re
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
GEN_SCRIPT = os.path.join(SCRIPT_DIR, "generate_report.py")
MEASURE_PS = os.path.join(SCRIPT_DIR, "measure_docx.ps1")
TUNES_JSON = os.path.join(SCRIPT_DIR, "calibrated_tunes.json")
DOC_OUT = r"e:\Human_vs_Undead\docs\HvU_Release_Evaluation_Report.docx"

TARGET_PAGES = 24


DEFAULT_TUNE = {
    "font_pt": 11.8,
    "line_spacing": 1.46,
    "space_after": 6.5,
    "h1_before": 16.5,
    "h1_after": 5.5,
    "h2_before": 11.0,
    "h2_after": 4.0,
    "table_pt": 9.6,
    "cell_pad_v": 115,
    "extra_level": 6,
}


def init_tunes():
    if os.path.exists(TUNES_JSON):
        with open(TUNES_JSON, "r", encoding="utf-8") as f:
            return json.load(f)
    return {str(i): dict(DEFAULT_TUNE) for i in range(1, 14)}


def build_and_measure():
    subprocess.run([sys.executable, GEN_SCRIPT, "--tunes-json", TUNES_JSON, "--out", DOC_OUT], check=True)
    res = subprocess.run(
        ["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", MEASURE_PS, "-DocPath", DOC_OUT],
        capture_output=True,
        text=True,
        check=True,
    )
    pages = {}
    tot = 0
    for line in res.stdout.splitlines():
        m = re.match(r"CH_(\d+): start=(\d+) end=(\d+) pages=(\d+)", line.strip())
        if m:
            pages[int(m.group(1))] = (int(m.group(2)), int(m.group(3)), int(m.group(4)))
        elif line.strip().startswith("TOTAL_PAGES="):
            tot = int(line.strip().split("=", 1)[1])
    return pages, tot


def adjust_chapter(cfg, current_pages):
    diff = TARGET_PAGES - current_pages  # >0 means too short, <0 means too long
    if diff == 0:
        return False

    if diff < 0:
        # Too long (> 24): gently tighten or reduce extra_level
        over = -diff
        if cfg["extra_level"] > 0 and over >= 1:
            cfg["extra_level"] = max(0, cfg["extra_level"] - min(over, 2))
        else:
            step = min(0.08, 0.03 * over)
            cfg["line_spacing"] = round(max(1.36, cfg["line_spacing"] - step), 3)
            cfg["space_after"] = round(max(4.5, cfg["space_after"] - 0.5 * over), 2)
            cfg["h1_before"] = round(max(12.0, cfg["h1_before"] - 1.0 * over), 2)
            cfg["cell_pad_v"] = max(80, cfg["cell_pad_v"] - 10 * over)
            if over >= 2:
                cfg["font_pt"] = round(max(11.3, cfg["font_pt"] - 0.15), 2)
        return True

    # Too short (< 24): bring extra_level to 6 first, then expand typography smoothly
    if cfg["extra_level"] < 6:
        cfg["extra_level"] = min(6, cfg["extra_level"] + diff)
        return True

    step = min(0.08, 0.028 * diff)
    cfg["line_spacing"] = round(min(1.62, cfg["line_spacing"] + step), 3)
    cfg["space_after"] = round(min(9.5, cfg["space_after"] + 0.55 * diff), 2)
    cfg["h1_before"] = round(min(22.0, cfg["h1_before"] + 1.0 * diff), 2)
    cfg["cell_pad_v"] = min(145, cfg["cell_pad_v"] + 8 * diff)
    if diff >= 2:
        cfg["font_pt"] = round(min(12.2, cfg["font_pt"] + 0.12), 2)
    elif diff == 1 and cfg["line_spacing"] >= 1.54:
        cfg["font_pt"] = round(min(12.2, cfg["font_pt"] + 0.08), 2)
    return True


def main():
    tunes = init_tunes()
    for it in range(1, 14):
        with open(TUNES_JSON, "w", encoding="utf-8") as f:
            json.dump(tunes, f, indent=2)
        pages, tot = build_and_measure()
        chap_ids = sorted(pages.keys())
        for c in chap_ids:
            if str(c) not in tunes:
                tunes[str(c)] = dict(DEFAULT_TUNE)
        status = [f"CH{c}:{pages[c][2]}" for c in chap_ids]
        print(f"[Iter {it:02d}] TOTAL={tot} | " + " ".join(status), flush=True)
        changed = False
        for c in chap_ids:
            pg = pages[c][2]
            if pg != TARGET_PAGES:
                if adjust_chapter(tunes[str(c)], pg):
                    changed = True
        if chap_ids and all(pages[c][2] == TARGET_PAGES for c in chap_ids):
            print(f"SUCCESS: ALL {len(chap_ids)} CHAPTERS LOCKED AT EXACTLY 24 PAGES!")
            return
        if not changed:
            print("WARNING: No further changes made.")
            break

    with open(TUNES_JSON, "w", encoding="utf-8") as f:
        json.dump(tunes, f, indent=2)


if __name__ == "__main__":
    main()
