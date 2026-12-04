# -*- coding: utf-8 -*-
"""Trình hợp nhất & hiệu chuẩn Báo cáo Thẩm định HvU (13 Chương x 24 Trang, có Beta 0.0.11 tách chương)."""
import argparse
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from style_engine import DocBuilder, ChapterTune
from ch01 import build_chapter_01
from ch02 import build_chapter_02
from ch03 import build_chapter_03
from ch04 import build_chapter_04
from ch05 import build_chapter_05
from ch06 import build_chapter_06
from ch07 import build_chapter_07
from ch08 import build_chapter_08
from ch09 import build_chapter_09
from ch10 import build_chapter_10
from ch11 import build_chapter_11
from ch12 import build_chapter_12
from ch13 import build_chapter_13

CHAPTER_BUILDERS = [
    build_chapter_01,
    build_chapter_02,
    build_chapter_03,
    build_chapter_04,
    build_chapter_05,
    build_chapter_06,
    build_chapter_07,
    build_chapter_08,
    build_chapter_09,
    build_chapter_10,
    build_chapter_11,
    build_chapter_12,
    build_chapter_13,
]

VERSION_ROWS = [
    ["Chương 1", "Beta 0.1.0 (0.0.1 – 0.0.3)", "Kiến trúc pháo đài 3D, RTS Marquee/Boids, 6 Casino, Ngân hàng & Pháo Sunfire", "24 trang"],
    ["Chương 2", "Beta 0.2.0 (0.0.4 – 0.0.6)", "Camera 10x AoE, Không quân SkyRider, Endless Survival, 10 Support & 5 Calamity", "24 trang"],
    ["Chương 3", "Beta 0.3.0 (0.0.7 – 0.0.9)", "Nhạc nền Trung cổ gốc, Đô thị 50+ nhà Tudor, Bản đồ Chiến dịch & 10 Waves", "24 trang"],
    ["Chương 4", "Beta 0.4.0 (0.0.10 – 0.0.12)", "Sửa kẹt 0.7s, Cổng kép 2-1, Khớp xương người/ngựa, Vaelgor 2-10 & Story 3D", "24 trang"],
    ["Chương 5", "Beta 0.5.0 (0.0.12 – 0.0.14)", "Chiến dịch 100 màn (5 Acts), Phe Ma cà rồng, 5 Độ khó & Quái bay 8–33u", "24 trang"],
    ["Chương 6", "Beta 0.6.0 (0.0.15 – 0.0.16)", "Tướng lái trực tiếp WASD (Huyền Vũ), 120 Skin Vũ khí & Thư viện Lore 42 trang", "24 trang"],
    ["Chương 7", "Beta 0.7.0 (0.0.17 – 0.0.18)", "Spatial Hash O(N), Gear-Lift, Audio 44.1kHz, Auto-Save 15s & Quà 1M CR", "24 trang"],
    ["Chương 8", "Beta 0.8.0 (0.0.19 – 0.0.20)", "FPS Gunsmith 3D (30 súng + 30 phụ kiện), Acts 6–7 (32 Ngô Gia) & 9 Cương thi", "24 trang"],
    ["Chương 9", "Beta 0.9.0 (0.0.21 – 0.0.22)", "Tier List D–SSS, Xưởng 3 Kỹ năng Kuro/HoYo, Gacha Trang bị & Hào Phản công", "24 trang"],
    ["Chương 10", "Beta 0.10.0 (0.0.23–0.0.24+)", "5 Rương & 75-Pity, Cân bằng A–SSS, Ngô Gia SS/SSS, 20 Nữ tướng & Co-op 10P", "24 trang"],
    ["Chương 11", "Beta 0.0.11 (Mở rộng 22–24/11)", "Tài khoản HVUA, Kinh tế Phi-Mỏ, 125 Thôi miên, 43 Boss, 11-Slot VRM, Tướng Thỏ Nene, VladNeneBoss & Cứu 12-20", "24 trang"],
    ["Chương 12", "Nhược điểm Toàn diện", "Kiểm toán 12 nhóm khuyết tật kiến trúc, đồ họa, RNG, LAN, âm thanh & kinh tế", "24 trang"],
    ["Chương 13", "Kết luận & Lộ trình", "Tổng kết ISO/IEC 25010 (7.45/10), đánh giá thương mại & Lộ trình 4 Pha v1.0", "24 trang"],
]

CODEBASE_ROWS = [
    ["src_cpp/Models.hpp", "10.711", "496.0 KB", "Dựng hình 3D hợp nhất (11 Slot VRM, Quân .glb, Thành, Đô thị 120+ nhà, Boss, Sân khấu)"],
    ["src_cpp/GameManager.hpp", "8.116", "441.4 KB", "Mô phỏng TD/RTS/Endless, Nene Bunny Gacha, VladNeneBoss Chiếm hữu/12-20 & Co-op"],
    ["main.cpp", "4.894", "263.8 KB", "Single Translation Unit duy nhất; WndProc, OpenGL 2D/3D, Font, Loop & Lưu MTDS"],
    ["src_cpp/Minigame.hpp", "3.901", "200.5 KB", "Phân hệ FPS Gunsmith 3D (30 súng thật + 30 phụ kiện) & 7 Minigames giải trí"],
    ["src_cpp/TomeOfLore.hpp", "3.791", "215.8 KB", "Đại điển Codex tương phản tối, Chủng tộc chính xác, Idle Nene 180s & 9 Cương thi"],
    ["src_cpp/SkinShop.hpp", "3.612", "202.6 KB", "120 Skin Vũ khí (4 độ hiếm) & Xưởng 3 Kỹ năng / Gacha Rương trang bị"],
    ["src_cpp/Common.hpp", "2.699", "202.4 KB", "Enums UnitType (HeroChronoTraveler, VladNeneBoss), GetUnitRaceLabel & Hệ số 5 Độ khó"],
    ["src_cpp/MainMenu.hpp", "2.209", "146.3 KB", "Sảnh chính 3D sống, Patch Notes viewer, Daily Check-In & Điều hướng Co-op"],
    ["src_cpp/GlbCharacterLoader.hpp", "1.909", "94.6 KB", "Trình nạp .glb & 11-Slot LBS VRM (BlendShapes, Tóc/Áo gió động & Capsule chống xuyên váy)"],
    ["src_cpp/UpgradeManager.hpp", "1.828", "77.8 KB", "Sổ cái lưu trữ MTD3..MTDS (704 Slots), Quỹ COINS, Pity[5], isNenePossessed & Tường thành"],
    ["src_cpp/StoryDialogue.hpp", "1.820", "113.9 KB", "Đạo diễn Hội thoại & Cắt cảnh Trước/Sau trận (8–10 cảnh, không T-pose) Acts I–XII"],
    ["src_cpp/Audio.hpp", "1.700", "76.6 KB", "Bộ trộn PCM 44.1kHz HWAVEOUT, SFX/BGM Trung cổ, OST Nhật & 12 tệp lồng tiếng WAV"],
    ["src_cpp/Unit.hpp", "1.683", "68.9 KB", "Định nghĩa Unit, Bunny Gacha variants, VladNeneBoss Phase 6, 3-Skill scaling & Gear buffs"],
    ["src_cpp/Casino.hpp", "1.674", "74.7 KB", "Tổ hợp 6 trò chơi Sòng bạc (Hold'em 10 vòng, Blackjack, Roulette, Baccarat...)"],
    ["src_cpp/Renderer3D.hpp", "1.606", "64.4 KB", "Quản lý Camera RTS 10x, s_unitBoxDL Display List, GL_FOG & Đổ bóng tiếp xúc"],
    ["src_cpp/CampaignMap.hpp", "1.188", "67.7 KB", "Bản đồ Chiến dịch mở dần, 20 Màn phụ 6-1S..7-19S & Chọn 5 Độ khó"],
    ["src_cpp/AnimeModels.hpp", "1.068", "50.2 KB", "Tổ hợp 16 tóc x 14 mũ x 12 giáp x 8 vai x 10 lưng x 5 mắt chống trùng lặp"],
    ["src_cpp/CoopManager.hpp", "908", "32.8 KB", "LAN Co-op tối đa 10 người (TCP 27450–27459, UDP Discovery 27460)"],
    ["src_cpp/SkinManager.hpp", "872", "83.0 KB", "Registry 120 hình thái vũ khí & Ánh xạ màu sắc/hiệu ứng cường hóa"],
    ["src_cpp/UpgradeMenu.hpp", "847", "52.0 KB", "Giao diện Cửa hàng, Ẩn Nene khỏi Shop khi bị chiếm hữu, Bộ lọc & Thẻ Tướng 200M Coins"],
    ["src_cpp/AccountManager.hpp", "675", "28.3 KB", "Đăng ký/đăng nhập mật khẩu băm 128-bit & lưu trữ nhiều tài khoản HVUA"],
    ["src_cpp/GearSystem.hpp", "543", "23.6 KB", "Gacha 5 Cấp Rương, Hard Pity 75 (40/35/15/10%), 11 Tầng Hiếm & 6 Slot"],
    ["src_cpp/UI.hpp", "500", "18.7 KB", "CreateFontA (ANSI_CHARSET), wglUseFontBitmapsA, sanitizeAscii & Nút bấm HUD"],
    ["src_cpp/NeneChronicleLore.hpp", "496", "74.8 KB", "Biên niên sử 10.188 từ kể lại 15 năm tuổi thơ Karakuri Nene tại Kyoto-Zero"],
    ["src_cpp/DiscordPresence.hpp", "236", "7.7 KB", "Tích hợp Rich Presence hiển thị trạng thái trận đấu qua Named Pipe"],
    ["src_cpp/AvatarLoader.hpp", "151", "7.8 KB", "Nạp chân dung GDI+ JPG từ đĩa (~48 đơn vị có ảnh riêng, còn lại nullptr)"],
]


def default_tunes():
    return {
        i: ChapterTune(
            font_pt=11.8,
            line_spacing=1.46,
            space_after=6.5,
            h1_before=16.5,
            h1_after=5.5,
            h2_before=11.0,
            h2_after=4.0,
            table_pt=9.6,
            cell_pad_v=115,
            extra_level=6,
        )
        for i in range(1, len(CHAPTER_BUILDERS) + 1)
    }


def load_tunes(json_path):
    tunes = default_tunes()
    if json_path and os.path.exists(json_path):
        with open(json_path, "r", encoding="utf-8") as f:
            raw = json.load(f)
        for k, v in raw.items():
            idx = int(k)
            if idx in tunes:
                for field_name, val in v.items():
                    if hasattr(tunes[idx], field_name):
                        setattr(tunes[idx], field_name, val)
    return tunes


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--out",
        default=r"e:\Human_vs_Undead\docs\HvU_Release_Evaluation_Report.docx",
    )
    parser.add_argument(
        "--tunes-json",
        default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "calibrated_tunes.json"),
    )
    args = parser.parse_args()

    tunes = load_tunes(args.tunes_json)
    b = DocBuilder()
    b.add_cover_and_front_matter(VERSION_ROWS, CODEBASE_ROWS)

    for idx, fn in enumerate(CHAPTER_BUILDERS, start=1):
        fn(b, tunes[idx])

    b.save(args.out)
    print(f"SAVED: {args.out}")


if __name__ == "__main__":
    main()
