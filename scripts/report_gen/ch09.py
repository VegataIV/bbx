# -*- coding: utf-8 -*-
"""Chương 9: BETA 0.9.0 (Hợp nhất Beta 0.0.21 – 0.0.22) — Chuyên khảo 24 trang."""


def build_chapter_09(b, tune):
    b.start_chapter(
        9,
        "CHƯƠNG 9  |  HỢP NHẤT BETA 0.0.21 – 0.0.22",
        "BETA 0.9.0 — BẢNG XẾP HẠNG D–SSS, XƯỞNG 3 KỸ NĂNG PHI TUYẾN, TRỌNG SỐ STAT GACHA & ĐIỂM DANH 7 NGÀY",
        "Động cơ Tier List D–SSS theo 6 Vai trò Kuro & 4 Pha trận, Lưới Shop PvZ + 21 Lính Kinh tế Shop + Giảm giá 5 món (MTDL), Giao diện Trang bị 6 món độc lập, Xưởng 3 Kỹ năng (x2.38/x2.82/x3.18) + Đột phá Lv.6/14/22/30, Tự hồi máu 3s, Trọng số Stat pow(u,2.15), Con trỏ OpenGL 3 chế độ & Check-in 7 ngày (MTDM).",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.9.0 (HỢP NHẤT BETA 0.0.21 & BETA 0.0.22)",
        [
            "• Chuẩn hóa Đánh giá Sức mạnh Toàn Cục (Beta 0.0.21): Xếp hạng 100% Nhân loại, Undead và Vampire trên thang 9 bậc D -> SSS kèm 6 Vai trò kiểu Kuro (TNK/DPS/SUB/SUP/CTL/ECO) và lọc theo Pha Early/Mid/End.",
            "• Cách mạng Giao diện & Shop PvZ (0.0.21): Tách Boutique (200 Skins + Hourly Skin Gacha) khỏi Citadel Exchange (Lưới Shop Crazy Dave + 21 Lính Kinh tế + 5 Deals giảm 5–30%, MTDL), Menu chính glass-obsidian AAA & Khóa Minigame tới Stage 2-15.",
            "• Trang bị Lính 6 Món & Xưởng 3 Kỹ năng Phi tuyến (0.0.21 -> 0.0.22): Dựng 42 mesh Set Đồ có Khóa Vũ khí (MTDK/MTDJ), sửa lỗi lệch hitbox 66px mở 3 khe kỹ năng Kuro/HoYo, thêm Tự hồi máu 3s toàn quân, Trọng số Stat Gacha bất lợi cho %ATK/Crit (u^2.15), Con trỏ 3 chế độ, Lưu Settings (hvu_settings.cfg), Hộp thư & Điểm danh 1M Coins/ngày (MTDM).",
        ],
        theme="navy",
    )

    b.h1("9.1. Động cơ Xếp hạng 9 Bậc (D → SSS) & Bảng TierMaker Chuyên biệt (Beta 0.0.21)")
    b.p(
        "Với gần 500 thực thể chiến đấu tồn tại xuyên suốt 3 phe (Human, Undead, Vampire), việc thiếu một hệ quy chiếu sức mạnh tập trung khiến người chơi khó xây dựng "
        "đội hình hợp lý. Beta 0.0.21 xây dựng Động cơ Tier tập trung trong Common.hpp gồm GetUnitTierRank, GetUnitTierRankForPhase và GetUnitFactionKind, phân tầng toàn bộ "
        "quân chủng qua 9 bậc: D → C → B → A → A+ → S → S+ → SS → SSS, kết hợp 6 vai trò chiến thuật chuẩn game hành động RPG hiện đại (UnitRoleCat: VANGUARD TANK, "
        "MAIN DPS, AOE/SUB-DPS, SUPPORT & HEALER, CROWD CONTROL và ECO HARVESTER)."
    )
    b.p(
        "Thay vì nhồi nhét vào khung sách nhỏ hẹp, nút TIER LIST (D-SSS) từ Menu chính mở thẳng màn hình Bảng TierMaker toàn khung (84x98px mỗi thẻ kèm ảnh chân dung 3D "
        "nướng 74x74px và pill vai trò đặt gọn góc dưới trái không che mặt). Người chơi có thể lọc theo Phe (ALL / HUMAN / UNDEAD / VAMPIRE), lọc theo Bậc (ALL / SSS..D), "
        "lọc theo Vai trò Kuro, và đặc biệt là chuyển đổi 4 Pha Thời gian (OVERALL META | EARLY-GAME | MID-GAME | ENDGAME) để xem chỉ số dịch chuyển +N/-N thứ hạng cùng "
        "tooltip di chuột và khung Chi tiết Bên phải hiển thị trọn vẹn tên, 8 chỉ số gốc, Mastery và Lore."
    )

    b.h1("9.2. Tái cấu trúc Cửa hàng: Shop Mỹ phẩm vs Citadel Exchange & Lưới PvZ (512 Slots)")
    b.p(
        "Beta 0.9.0 chấm dứt tình trạng chồng chéo chức năng giữa hai cửa hàng bằng việc phân chia trách nhiệm rạch ròi: Royal Skin Boutique (SkinShop.hpp) chỉ còn giữ đúng "
        "2 tab thuần mỹ phẩm là '1. ALL SKINS (200) + HOURLY GACHA' (hợp nhất 168 skin vũ khí + 16 giáp + 16 thành kèm 5 Spotlight đổi mỗi giờ, 1 lượt quay FREE/giờ, "
        "tỷ lệ Common 62% -> Mythic 0.5%) và '2. MILESTONE RELICS (20)' với bộ lọc ALL|OWNED|UNOWNED và nút EQUIP BEST SKINS."
    )
    b.p(
        "Trong khi đó, Royal Citadel Exchange (UpgradeMenu.hpp) trở thành trung tâm nâng cấp chiến tranh 5 Tab gồm: Walls & Generals, Elite Troops (74), Squad & Cost, "
        "Ultimate Vault và Gear Chests. Tab 2 ELITE TROOPS áp dụng thiết kế Lưới Card Crazy Dave (PvZ) 5–9 cột với ảnh đại diện 3D 88x88px, xóa bỏ chữ dài bên cạnh để "
        "hiển thị gấp 2–4 lần số lượng quân đồng thời kèm Tooltip di chuột. Đợt này cũng bổ sung thêm 21 Lính Kinh tế Shop mới (ShopEco01..21 gồm 12 Thợ khuân vác Pickaxe "
        "và 9 Quản lý Xưởng đúc tiền Staff, đẩy UNIT_SLOT_CAP lên 512), cùng hệ thống Xoay vòng Giảm giá 5 Món ngẫu nhiên 5%–30% (5 ON SALE! + [REROLL 5 DEALS], lưu vào MTDL)."
    )

    b.h1("9.3. Giao diện Trang bị 6 Món Độc lập (SOLDIER GEAR), Khóa Vũ khí & Cộng hưởng Bộ 2/4")
    b.p(
        "Từ Menu chính, nút SOLDIER GEAR mở ra Xưởng Trang bị 2-Tab độc lập sạch sẽ ('1. BASIC STATS & GEAR' và '2. SOLDIER SKILLS') theo phong cách vòng xoay 3D của "
        "Genshin Impact / Zenless Zone Zero / Wuthering Waves. Người lính 3D đứng xoay ở trung tâm được nối với 6 ô trang bị xung quanh (Helmet, Chestplate, Gauntlets, "
        "Weapon, Greaves, Boots); mỗi Set từ Rare trở lên (No Set + 6 Armor Sets = 42 mesh 3D riêng biệt từ mũ gạc hươu, giáp pháo đài, tinh thể Hư không, cánh rồng tới "
        "vầng hào quang tinh tú) đều hiển thị hình dáng trực tiếp kèm tag mô-đun Tetris NTE (T/O/L/I/Z/S-BLK) và bảng [VIEW MORE STATS] 14 chỉ số chi tiết."
    )
    b.p(
        "Hai rào cản cân bằng cực kỳ chặt chẽ được thiết lập trong GearSystem.hpp: (1) Khóa Loại Vũ khí (Strict Weapon Class Lock — GearWeaponKind): vũ khí quay ra thuộc "
        "1 trong 5 nhóm SWORD, SPEAR/POLEARM, BOW, STAFF hoặc PICKAXE và bắt buộc khớp với binh chủng mới được trang bị; (2) Đường cong Tăng trưởng Kìm hãm (1.00x–3.20x) "
        "và Cộng hưởng Bộ 2/4 món cân bằng (2 món: +10% HP, +8% DMG, +18 ARM; 4 món: +22% HP, +18% DMG, +42 ARM, +8% ASPD, +6% CRIT, +5% DMG Reduce) cùng trần cứng chống vượt meta."
    )

    b.table(
        ["Loại Vũ khí (GearWeaponKind)", "Binh chủng Khớp Tương thích", "Mục tiêu Phân rã Chỉ số Khi Khóa"],
        [
            ["SWORD (Kiếm / Dao găm)", "Knight, Assassin, AegisKnight, Sir Galahad, Lord Dave", "Cân bằng công thủ cận chiến & bạo kích"],
            ["SPEAR / POLEARM (Giáo / Kích)", "Halberdier, MountedKnight, SkyRider, Valkyrie, DragonEmperor", "Xuyên giáp Kỵ binh & Sát thương tầm trung"],
            ["BOW (Cung / Nỏ / Pháo)", "Crossbowman, LongbowSniper, Ballista, Mortar, Catapult, Zephyr", "Tốc độ đánh, tầm bắn xa & sát thương chuẩn"],
            ["STAFF (Trượng / Quả cầu)", "IceMage, Pyromancer, TempestMage, Priest, Mint, SubMaiden01..20", "Khuếch đại hồi máu, sát thương phép & sản lượng"],
            ["PICKAXE (Cuốc / Búa mỏ)", "Miner, GoldCaravan, ArcaneAirship, 12 ShopEco Haulers", "Ưu tiên tốc độ đào, sức chứa & di chuyển"],
        ],
        [4.2, 7.2, 5.4],
    )

    b.h1("9.4. Xưởng 3 Kỹ năng Độc lập Kuro/HoYo, Sửa Hitbox 66px & Tự Hồi máu 3s (Beta 0.0.22)")
    b.p(
        "Trong Beta 0.0.21, khu vực nâng cấp kỹ năng đơn vị gặp hai hạn chế: chỉ có 1 thanh kỹ năng tuyến tính (+8%/cấp) và tồn tại lỗi lệch tọa độ 66px giữa hàm tính "
        "bố cục computeEquipLayout và phần vẽ nút [UPGRADE SKILL]. Beta 0.0.22 sửa dứt điểm lỗi hitbox 66px đó, xóa sạch các nhãn Việt hóa '(Mau)/(Tan Cong)' cũ trong modal stats "
        "và nâng cấp Tab 2 thành Xưởng 3 Kỹ năng Độc lập trên mỗi lính (mảng unitSkillLevels[UNIT_SLOT_CAP][3], lưu chuẩn MTDM):"
    )
    b.bullet("[I] Basic / Yield (Kỹ năng Cơ bản)", "Tăng trưởng phi tuyến gia tốc từ x1.00 lên x2.38 ở Lv.10 (hệ số sát thương đòn đánh hoặc sản lượng đào quặng).")
    b.bullet("[II] Resonance / Prod Rate (Cộng hưởng)", "Tăng trưởng phi tuyến từ x1.00 lên x2.82 ở Lv.10 (hệ số kỹ năng chủ động hoặc tốc độ sinh tiền/hồi chiêu).")
    b.bullet("[III] Liberation Burst / Transit Speed (Giải phóng)", "Tăng trưởng phi tuyến từ x1.00 lên x3.18 ở Lv.10 (sát thương bùng nổ cuối hoặc tốc độ di chuyển vận chuyển).")
    b.bullet("Breakthrough Traces (Đột phá Tam Vương Miện)", "Tại các tổng cấp kỹ năng Lv.6, Lv.14, Lv.22 và Lv.30 (Triple-Crown Apex), đơn vị nhận thêm bội số cộng hưởng x1.15 cực đại.")
    b.p(
        "Song song với kỹ năng, mọi binh lính phe Nhân loại trên chiến trường được trang bị cơ chế Tự Hồi Máu Mỗi 3 Giây (hpRegenTimer tích đủ 3.0s thực thi hồi máu tự thân "
        "kèm chỉ số phụ GearStatType::HpRegen '+HP/3S' trên áo giáp), giúp đội hình phòng thủ duy trì sức bền qua các đợt sóng dài mà không lệ thuộc hoàn toàn vào Priest."
    )

    b.h1("9.5. Trọng số Gacha Bất lợi cho Chỉ số Tốt (%ATK, Crit Rate, Crit DMG — pow(u, 2.15))")
    b.p(
        "Nhằm ngăn chặn tình trạng người chơi quay ra toàn giáp có dòng %ATK, Tỷ lệ Bạo kích và Sát thương Bạo kích quá dễ dàng như ở mô hình phân phối đều (uniform distribution), "
        "hệ thống RollSingleGachaGear trong GearSystem.hpp thay thế hoàn toàn phép chọn ngẫu nhiên đồng đều bằng Bảng Trọng số Không đối xứng (Weighted Good/Bad Stat Pools) "
        "lấy cảm hứng từ Genshin Impact và Wuthering Waves."
    )
    b.p(
        "Cụ thể, các chỉ số phòng thủ/cơ bản như HpFlat (trọng số 52 trên Mũ, 40 trên Quần), ArmorFlat (50 trên Áo ngực) và HpRegen (8–14) có xác suất xuất hiện rất cao; "
        "trong khi các chỉ số 'chase stats' hàng đầu như DmgPct (%ATK chỉ 4–6%), CritPct (chỉ 2%), CritDmgPct (chỉ 2%) và AtkSpdPct (3–6%) bị ép xuống tỷ lệ rất hiếm. "
        "Đồng thời, chất lượng biên độ cuộn số (roll quality) sử dụng hàm lệch mũ skewedRand01() = std::pow(u, 2.15f), khiến phần lớn trang bị rơi ở mức chỉ số thấp–trung bình "
        "và biến một món giáp hoàn hảo vừa chuẩn dòng chính vừa cao dòng phụ thành báu vật thực sự."
    )
    b.code_block(
        "Hàm Sinh Trọng số & Độ Lệch Chất lượng pow(u, 2.15) (GearSystem.hpp — Beta 0.0.22)",
        [
            "auto skewedRand01 = []() -> float {",
            "    float u = (float)(rand() % 1001) / 1000.0f;",
            "    return std::pow(u, 2.15f); // Lệch mạnh về cận dưới; roll đỉnh rất hiếm!",
            "};",
            "// Bảng Trọng số Dòng chính Vũ khí (Weapon Main Stat Pool):",
            "{DmgFlat, 48}, {HpFlat, 28}, {HpRegen, 8}, {AtkSpdPct, 6}, {DmgPct, 6}, {CritPct, 2}, {CritDmgPct, 2}",
        ],
    )

    b.h1("9.6. Con trỏ OpenGL 3 Chế độ, Lưu Settings Bền vững, Hộp thư & Điểm danh 7 Ngày")
    b.p(
        "Hoàn thiện lớp vỏ trải nghiệm AAA ở Beta 0.9.0 là bốn tính năng UX mang tính thương mại rõ rệt: (1) Con trỏ Chuột Custom 3 Chế độ (main.cpp): chặn thông điệp "
        "WM_SETCURSOR (HTCLIENT) + TRACKMOUSEEVENT để vẽ con trỏ OpenGL động phản hồi click — Mũi giáo Vàng Hoàng gia ở Menu/Shop, Thanh kiếm Lục bảo phát sáng ở chế độ "
        "thả quân chiến trường và Tâm ngắm Đỏ trong Minigame FPS; (2) Lưu Thiết lập Bền vững (Persistent Settings): toàn bộ âm lượng Master/BGM/SFX, Mute, Preset độ phân giải "
        "và Độ khó được lưu song song vào tệp văn bản hvu_settings.cfg và tệp nhị phân MTDM, tự động khôi phục ngay từ giây khởi động tiếp theo."
    )
    b.p(
        "(3) Giao diện Menu Chính tái thiết kế dạng Command Dock kính mờ obsidian lệch trái để khoe trọn lâu đài 3D xoay tròn phía bên phải; khóa Royal Minigames cho tới khi qua "
        "Stage 2-15 (maxUnlockedStage >= 35) và phóng to thẻ bài Battle Deck lên 128×88px kèm chân dung 50×50px; (4) Tích hợp Hộp thư Hoàng gia (ROYAL MAIL — 5 thư quà/thông báo) "
        "và Điểm danh 7 Ngày (7-DAY SIGN-IN — thưởng 1.000.000 Coins mỗi ngày từ Ngày 1–7, kèm nút [TEST: UNLOCK NEXT DAY] phục vụ kiểm thử nhanh) lưu trọn vẹn trong MTDM (0x4D54444D)."
    )

    b.table(
        ["Tính năng UX / Hệ thống (Beta 0.9.0)", "Thông số Kỹ thuật & File Lưu", "Cơ chế Hoạt động & Giá trị"],
        [
            ["Tier List D–SSS & Phase Switcher", "84×98px tile, 74×74 portrait, 4 Pha + 6 Kuro Roles", "Giúp người chơi định vị chính xác meta Early/Mid/Endgame"],
            ["21 Shop Eco Units & 5 Deals", "12 Haulers + 9 Stewards; giảm giá 5–30%; MTDL", "Tạo vòng lặp săn deal Shop mỗi giờ kèm reroll"],
            ["3-Skill Kuro/HoYo Workstation", "x2.38 / x2.82 / x3.18 + Breakthrough Lv.6/14/22/30", "Sửa lỗi hitbox 66px; mở chiều sâu nâng cấp từng lính"],
            ["Weighted Stat RNG & 3s Regen", "pow(u, 2.15) skew; Crit/CritDmg 2%; hồi máu 3.0s", "Chống bão hòa đồ god-roll quá sớm; tăng sức bền giao tranh"],
            ["3-Mode Cursor & Persistent Cfg", "WM_SETCURSOR + hvu_settings.cfg + MTDM", "Con trỏ đổi theo ngữ cảnh; nhớ 100% âm lượng & độ phân giải"],
            ["Royal Mail & 7-Day Check-In", "5 Thư thưởng + 1.000.000 Coins/ngày × 7 ngày", "Tạo nguồn vốn thử nghiệm & quay Gacha Chest quy mô lớn"],
        ],
        [4.2, 5.2, 7.4],
    )

    b.h1("9.7. Ma trận Rủi ro FMEA & Điểm Cần Hoàn thiện Tiếp (Beta 0.9.0)")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi / Vấn đề Phát sinh", "Nguyên nhân Gốc", "RPN", "Phiên bản Khắc phục"],
        [
            ["FMEA-9.01", "Hệ Rương Gacha mới có 3 cấp & chưa có Bảo hiểm Pity", "Người chơi đen đủi có thể quay hàng trăm lần không ra đồ hiếm", "240 (Cao)", "Beta 0.10.0 (5 Cấp Rương + Hard Pity 75 lượt MTDO)"],
            ["FMEA-9.02", "Lạm phát Coins từ Check-in 1.000.000 Coins/ngày", "Nguồn tặng 1M Coins/ngày vượt quá giá Rương 10.000 Coins cũ", "210 (Cao)", "Beta 0.10.0 thêm Rương cấp 4–5 (25k & 75k); giữ lưu ý Chương 11"],
            ["FMEA-9.03", "Lính Endgame Tier A–SSS và buff chồng tạo powercreep", "Chưa kẹp trần bonusDamageBuff/Speed/Armor & Tier Ngô Gia", "225 (Cao)", "Beta 0.10.0 (Trần buff 2.5x/2x/300 + Ngô Gia SS/SSS)"],
            ["FMEA-9.04", "Hàm quay Gacha dùng rand() 15-bit của C Runtime", "RAND_MAX = 32767 có chu kỳ ngắn khi roll hàng loạt", "160 (TB)", "Ghi nhận chi tiết trong Chương 11 (Nhược điểm RNG)"],
            ["FMEA-9.05", "Trò chơi vẫn chỉ hỗ trợ chơi đơn Offline 1 người", "Chưa có chế độ phòng Co-op LAN & màn hình Loading khởi động", "175 (TB)", "Beta 0.10.0 (10-Player Co-op + LoadingScreen + 10x Speed)"],
        ],
        [2.0, 4.6, 4.6, 1.8, 3.8],
    )

    b.p(
        "Phần dưới đây mổ xẻ kiến trúc D–SSS Tier List, Cửa hàng PvZ 5–9 cột, Ràng buộc Khóa Vũ khí, Xưởng 3 Kỹ năng Phi tuyến Kuro/HoYoverse, "
        "Trọng số Gacha pow(u, 2.15f) và Hệ thống Check-In 7 Ngày của Beta 0.9.0 trước khi kiểm thử QA."
    )

    b.h1("9.7B. Bảng Xếp hạng Tập trung D–SSS & Bộ Lọc Meta Theo Giai đoạn (Common.hpp / TomeOfLore.hpp)")
    b.p(
        "Khi tổng số đơn vị vượt mốc 500 thực thể sau khi thêm 21 Shop Economy Units (12 Ore Haulers + 9 Mint Stewards), việc lựa chọn quân trở thành rào cản lớn với người chơi mới. "
        "Beta 0.9.0 thiết kế Bảng Xếp hạng Toàn diện D -> SSS (9 bậc: D, C, B, A, A+, S, S+, SS, SSS) trực quan qua hệ thống thẻ 84x98px chứa chân dung 3D 74x74px, "
        "tích hợp bộ lọc 4 pha trận đấu (OVERALL META | EARLY-GAME | MID-GAME | ENDGAME) và 6 huy hiệu vai trò chuẩn Kuro Games: TNK (Đỡ đòn), DPS (Chủ lực), "
        "SUB (Phụ công), SUP (Hỗ trợ), CTL (Khống chế) và ECO (Kinh tế)."
    )
    b.table(
        ["Huy hiệu Vai trò (Role Chip)", "Màu Nhận diện UI", "Trọng tâm Đánh giá Meta Early/Mid/Endgame", "Đại diện Tiêu biểu"],
        [
            ["TNK (Vanguard Tank)", "Xanh thép / Bạc", "Khả năng chịu đòn, giáp cơ bản và hút sát thươngBoss", "HeavyKnight, Paladin, ShieldWarden"],
            ["DPS (Main Carry)", "Đỏ cam rực", "Sát thương duy trì, xuyên giáp và khả năng dồn burst", "Arbalestier, Assassin, Ngô Gia SS/SSS"],
            ["SUB (Sub-DPS / Hybrids)", "Tím hổ phách", "Gây sát thương phụ kèm hiệu ứng thiêu đốt/băng/điện", "Pyromancer, SkyRider, TempestMage"],
            ["SUP (Tactical Support)", "Xanh ngọc lục bảo", "Hồi máu, giải choáng Cleanse, cộng giáp & buff tốc độ", "Priest, WarDrummer, AegisKnight, Chaplain"],
            ["CTL (Crowd Control)", "Xanh lam băng", "Đóng băng, làm chậm, hất tung cắt đòn gồng Boss", "IceMage, SupportThrower, Alchemist"],
            ["ECO (Economy Hauler/Mint)", "Vàng kim ròng", "Tốc độ đào quặng, đúc Gold thụ động & buff vận chuyển", "Miner, GoldCaravan, 12 Haulers, 9 Mint Stewards"],
        ],
        [3.6, 2.8, 5.8, 4.6],
    )

    b.h1("9.7C. Tách Biệt Boutique 200 Skins & Sàn Giao dịch Citadel Exchange PvZ 5–9 Cột")
    b.p(
        "Beta 0.9.0 giải quyết tình trạng dồn nhét menu bằng cách phân chia dứt khoát hai cửa hàng: Royal Skin Boutique tập trung thuần túy vào 200 món ngoại trang "
        "(120 vũ khí + 80 phụ kiện/hiệu ứng) cùng Vòng quay Skin Hàng giờ (1 lượt miễn phí mỗi giờ + 5 spotlight skins); trong khi Royal Citadel Exchange quản lý "
        "Tường thành, Tướng, Tab 2. ELITE TROOPS (74 đơn vị kinh tế & chiến binh trình bày theo lưới PvZ 5–9 cột responsive), Tab 3. SQUAD/COST, Tab 4. ULTIMATE VAULT và Tab 5. GEAR CHESTS."
    )
    b.p(
        "Điểm nhấn giữ chân người chơi là Hệ thống Xoay vòng Giảm giá 5 Món (MTDL): hệ thống chọn xác định 5 đơn vị Shop mỗi phiên giảm từ 5% đến 30% hiển thị qua "
        "bộ lọc [5 ON SALE!] và nút làm mới [REROLL 5 DEALS]. Đồng thời, các Minigame (như Sòng bạc / Tháp bắn tỉa) được khóa sau cột mốc Stage 2-15 (maxUnlockedStage >= 35) "
        "để tân thủ làm quen vững cơ chế thủ thành trước khi rẽ nhánh giải trí."
    )

    b.h1("9.7D. Hệ thống Trang bị Độc lập SOLDIER GEAR 6 Khe & Ràng buộc Khóa Vũ khí (GearSystem.hpp)")
    b.p(
        "Sau khi khai tử hệ Tier 1–40 ở Beta 0.6.0, lỗ hổng chiều sâu RPG được lấp đầy bài bản bởi phân hệ SOLDIER GEAR (547 dòng trong GearSystem.hpp) tách làm 2 Tab: "
        "1. BASIC STATS & GEAR (vòng trang bị 6 khe Helmet, Chestplate, Gauntlets, Greaves, Weapon, Relic quanh nhân vật 3D đang xoay kèm 42 bộ giáp phân biệt và cửa sổ "
        "14 chỉ số chi tiết [VIEW MORE STATS]) và 2. SOLDIER SKILLS. Đặc biệt, hệ thống áp đặt 5 Khóa Lớp Vũ khí (GearWeaponKind) nghiêm ngặt dựa trên chỉ số công việc của từng quân:"
    )
    b.code_block(
        "Ràng buộc GearWeaponKind Lock & Đường cong Skew Chất lượng Gacha (GearSystem.hpp)",
        [
            "// Ánh xạ GearWeaponKind cho từng chiến binh (SWORD / SPEAR / BOW / STAFF / PICKAXE):",
            "// Chặn hoàn toàn việc lắp Cung (BOW) cho Knight hoặc Cuốc chim (PICKAXE) cho IceMage!",
            "float rollSkewedQuality() {",
            "    float u = (float)(rand() % 10000) / 10000.0f;",
            "    return std::pow(u, 2.15f); // Đường cong hàm mũ ép phần lớn đồ rơi ở đáy/trung bình của bậc,",
            "}                              // chỉ < 5% đạt cuộn đỉnh 'God-Roll' trong cùng bậc hiếm!",
        ],
    )
    b.p(
        "Nhờ bộ điều biến phân phối pow(u, 2.15f) kết hợp bảng trọng số thuộc tính chính thiên lệch (Weighted Stat Skew — 50%+ rơi vào HpFlat/ArmorFlat/DmgFlat/HpRegen "
        "và chỉ ~2% rơi vào CritPct/CritDmgPct), trang bị bậc cao thực sự có giá trị săn đuổi lâu dài mà không nhanh chóng bão hòa chỉ số."
    )

    b.h1("9.7E. Xưởng 3 Kỹ năng Phi tuyến Kuro/HoYo, Điểm Đột phá & Chu kỳ Hồi máu 3.0s")
    b.p(
        "Tab 2 [2. SOLDIER SKILLS] giải quyết dứt điểm lỗi lệch tọa độ nhấn 66px bằng hàm tính hình chữ nhật dùng chung computeEquipLayout, đồng thời nâng cấp mỗi đơn vị "
        "lên 3 kỹ năng độc lập tăng từ Lv 0 lên Lv 10 theo đường cong gia tốc phi tuyến của dòng game ARPG hiện đại (Kuro/HoYoverse): Slot [I] Basic / Yield (x1.00 -> x2.38), "
        "Slot [II] Resonance / Prod (x1.00 -> x2.82), Slot [III] Liberation Burst / Speed (x1.00 -> x3.18) cùng 4 mốc Đột phá (Breakthrough Traces) tại tổng cấp Lv.6, Lv.14, Lv.22 "
        "và mốc đỉnh cao Triple-Crown Lv.30 (+15% Apex multiplier). Song song đó, mọi chiến binh trên sân nhận chu kỳ tự hồi máu mỗi 3.0 giây (hpRegenTimer) cộng hưởng trực tiếp với substat HpRegen trên giáp."
    )

    b.h1("9.7F. Con trỏ OpenGL 3 Chế độ, Lưu Cấu hình .cfg, Hòm Thư & Điểm danh 7 Ngày (MTDM)")
    b.p(
        "Trải nghiệm ngoại vi được chăm chút toàn diện ở cuối Beta 0.9.0: main.cpp chặn thông điệp hệ điều hành WM_SETCURSOR (HTCLIENT) và TRACKMOUSEEVENT để tự vẽ con trỏ "
        "OpenGL sắc nét theo 3 ngữ cảnh (Mũi giáo Vàng ở Menu, Kiếm Lệnh Xanh ở Sân đấu, Tâm Ngắm Đỏ ở FPS Gunsmith). Đồng thời, tệp văn bản hvu_settings.cfg lưu bền vững âm lượng "
        "Master/BGM/SFX và độ phân giải qua các lần bật tắt máy; còn cấu trúc nhị phân MTDM (0x4D54444D) bổ sung Hòm thư Hoàng gia (5 thư quà) cùng Bảng Điểm danh 7 Ngày "
        "(1.000.000 Coins/ngày)."
    )

    b.h1("9.7G. Hệ Sinh thái PvZ Visual Shop 21 Đơn vị Kinh tế & Kiến trúc Sảnh chính Command Dock")
    b.p(
        "Một cải tiến nổi bật về trải nghiệm người dùng của Beta 0.9.0 là việc mở rộng Tab 2 [2. ELITE TROOPS (74)] thành lưới thẻ trực quan 5–9 cột responsive (tương thích cả "
        "1024x600 lẫn 1920x1080) cùng 21 Đơn vị Kinh tế Mới (12 Ore Haulers khai thác/vận chuyển vàng và 9 Mint Stewards đúc tài nguyên hỗ trợ tiền tuyến), đẩy dung lượng lưu trữ "
        "lên 512 slots ở MTDL. Khác với danh sách chữ khô khan trước đây, mỗi ô trong Shop hiển thị ảnh chân dung 3D đã nướng, giá gốc, nhãn % giảm giá (khi rơi vào 5 món Sale xoay vòng) "
        "và phân loại trực tiếp theo pha trận đấu."
    )
    b.p(
        "Tại Sảnh chính (MainMenu.hpp), giao diện chuyển sang triết lý 'AAA Command Dock': bảng điều hướng kính mờ obsidian đặt gọn bên lề trái, giải phóng toàn bộ 65% vùng bên phải "
        "cho bức tranh thành trì 3D đang tuần tra trực tiếp trong nền. Thanh thẻ PvZ Battle Deck dưới đáy trong trận cũng được phóng to lên kích thước 128x88px với chân dung 50x50px, "
        "tạo độ rõ nét ngay cả khi theo dõi trên màn hình 1080p tốc độ cao."
    )

    b.h1("9.7H. Cơ chế Cộng hưởng Bộ Đồ 2/4 Món (Set Resonance) & Cắt Trần Chống Overmeta")
    b.p(
        "Để trang bị trong SOLDIER GEAR không chỉ là cộng dồn chỉ số đơn lẻ, GearSystem.hpp triển khai hệ thống 6 Bộ Giáp (42 chi tiết hình học phân biệt) hỗ trợ hiệu ứng 2 món "
        "và 4 món theo triết lý NTE Tetris / Genshin Impact. Tuy nhiên, rút kinh nghiệm từ bài học powercreep của Tier 1–40 (Beta 0.1–0.5), hàm tổng hợp chỉ số EquippedGearTotals "
        "áp đặt tường chặn trần cứng (Hard Clamps) chặt chẽ nhằm bảo toàn giá trị của chiến thuật RTS và Tướng WASD:"
    )
    b.table(
        ["Hạng mục Cộng hưởng / Cửa sổ Stats", "Công thức Trước Clamp", "Trần Cứng (Hard Clamps)", "Lý do Cân bằng Tại Beta 0.9.0"],
        [
            ["Tổng Tăng Máu Từ Gear (HP%)", "Cộng từ 6 khe + 2pc/4pc Set", "Tối đa +55% .. +120% (tùy bậc)", "Tránh Knight biến thành Boss bất tử triệu HP"],
            ["Tổng Tăng Sát thương (DMG%)", "Vũ khí + Găng tay + Set Bonus", "Tối đa +45% .. +105%", "Giữ vai trò của các đơn vị DPS chuyên biệt"],
            ["Giảm Sát thương Từ Giáp Set (DR%)", "Cộng hưởng 4 món", "Tối đa 16% DMG Reduce", "Không cộng trùng 100% bất tử với AegisKnight (50%)"],
            ["3 Kỹ năng Phi tuyến Lv.0 -> Lv.10", "[I] x2.38 | [II] x2.82 | [III] x3.18", "Mốc Đột phá Lv.6/14/22/30 (x1.15)", "Tạo lộ trình đầu tư từng bước rõ ràng thay vì tăng thẳng"],
        ],
        [4.0, 3.8, 4.0, 5.0],
    )

    b.h1("9.7I. Chi tiết Tiến hóa Định dạng Lưu trữ Liên hoàn MTDJ -> MTDK -> MTDL -> MTDM")
    b.p(
        "Chỉ trong hai bản cập nhật hợp nhất thành Beta 0.9.0 (0.0.21 và 0.0.22), giao thức lưu trữ trong UpgradeManager.hpp trải qua 4 thế hệ nâng cấp để tiếp nhận hàng loạt dữ liệu mới "
        "mà không làm mất một xu hay một bộ giáp cũ nào của người chơi:"
    )
    b.table(
        ["Phiên bản Header Nhị phân", "Magic Hex", "Cấu trúc Dữ liệu Mới Thêm Vào Cuối File Save", "Sức chứa & Ý nghĩa"],
        [
            ["MTDJ (Beta 0.0.21A)", "0x4D54444A", "Mảng GearItem (40 bytes/món) cho kho đồ & 6 khe đeo trên quân", "Lưu đầy đủ Main/Substats & độ hiếm"],
            ["MTDK (Beta 0.0.21B)", "0x4D54444B", "Cấp độ kỹ năng lính + Hàng chờ nâng cấp cơ bản", "Đồng bộ UI Tab Kỹ năng"],
            ["MTDL (Beta 0.0.22A)", "0x4D54444C", "Mở rộng UNIT_SLOT_CAP lên 512 + Dữ liệu 5 Deals Sale Rotation", "Chứa thêm 21 Shop Eco Units"],
            ["MTDM (Beta 0.0.22B)", "0x4D54444D", "unitSkillLevels[512][3] + MailClaimMask + CheckInMask (7 ngày)", "Hỗ trợ 3-Skill Kuro/HoYo & Quà 1M/ngày"],
        ],
        [3.4, 2.6, 6.2, 4.6],
    )

    b.h1("9.7J. Vấn đề Cân bằng Kinh tế Phát sinh Từ Check-In 1M Coins & Khóa Cổng Stage 2-15")
    b.p(
        "Mặc dù Beta 0.9.0 thực hiện rất tốt việc khóa Royal Minigames sau ải Stage 2-15 (maxUnlockedStage >= 35) nhằm buộc người chơi hoàn tất phần nền tảng Act I–II trước khi "
        "vào Casino hay Tháp Bắn tỉa, thì chính sách Điểm danh 7 Ngày tặng tới 1.000.000 COINS/ngày lại mở ra một nghịch lý kinh tế lớn. Nếu người chơi mở hết 7 ngày điểm danh, "
        "họ nắm trong tay 7.000.000 COINS — dư sức mua sạch toàn bộ 74 Elite Troops và quay Gacha Rương hàng trăm lượt ngay ở giai đoạn đầu Act III. Vấn đề lạm phát Check-In này "
        "sẽ tiếp tục được phản biện sâu trong Chương 11."
    )

    b.h1("9.8. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-9.01", "Tier List D–SSS & Pha Trận", "Mở TIER LIST, lọc HUMAN + SUPPORT + ENDGAME", "Hiển thị thẻ 84x98px có pill SUP, chỉ số delta và full inspector"],
            ["QA-9.02", "PvZ Shop Grid & 5 Deals", "Mở Tab 2 ELITE TROOPS -> lọc 5 ON SALE! -> REROLL", "Hiện 5–9 cột ảnh 3D + 5 món giảm ngẫu nhiên 5–30% lưu qua MTDL"],
            ["QA-9.03", "Weapon Class Lock", "Thử lắp Vũ khí BOW lên Knight hoặc PICKAXE lên IceMage", "Hệ thống từ chối lắp với thông báo khóa chuẩn xác GearWeaponKind"],
            ["QA-9.04", "3-Skill Workstation & 66px Fix", "Click vào vùng rìa nút [UPGRADE SKILL] ở cả 3 slot [I][II][III]", "Khớp 100% hitbox; chỉ số nhân phi tuyến đúng x2.38/x2.82/x3.18"],
            ["QA-9.05", "Universal 3.0s Soldier Regen", "Cho Knight mất 50% máu đứng yên trong 9 giây", "Hồi máu tự động đúng chu kỳ mỗi 3.0s theo HpRegen của lính/giáp"],
            ["QA-9.06", "Weighted Gacha Stat Skew", "Mở 500 món giáp và thống kê tần suất Main Stat", "HpFlat/ArmorFlat ~50%; CritPct/CritDmgPct giữ ở mức hiếm ~2%"],
            ["QA-9.07", "3-Mode OpenGL Cursor", "Di chuyển chuột qua MainMenu -> Battle Deploy -> Sniper FPS", "Con trỏ tự biến đổi Giữa Spearhead Vàng -> Kiếm Xanh -> Crosshair Đỏ"],
            ["QA-9.08", "Persistent hvu_settings.cfg", "Chỉnh BGM=30%, đổi 1280x720, tắt game mở lại", "Tự khôi phục đúng 30% BGM & 1280x720 ngay từ lúc khởi động"],
            ["QA-9.09", "Stage 2-15 Minigame Lock", "Kiểm tra file save mới ở Stage 1-1 bấm Royal Minigames", "Khóa và thông báo yêu cầu vượt Stage 2-15 (maxUnlockedStage >= 35)"],
            ["QA-9.10", "Mailbox & 7-Day Check-In", "Mở Check-in, bấm Claim Day 1 và [TEST: UNLOCK NEXT DAY]", "Cộng 1.000.000 Coins/ngày, lưu trạng thái qua checkInClaimedMask MTDM"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("9.8B. Giải phẫu Bộ Lọc Tier List D–SSS & Công thức Phân hạng Theo 3 Pha Trận Đấu")
    b.p(
        "Khác với nhiều game chỉ gán một nhãn xếp hạng tĩnh duy nhất cho mỗi nhân vật, Bảng Xếp hạng (Tier List) của Beta 0.9.0 đánh giá lại giá trị thực chiến của hơn 500 thực thể "
        "qua bốn góc nhìn độc lập: OVERALL META (Tổng thể), EARLY-GAME (Acts I–II), MID-GAME (Acts III–V) và ENDGAME (Acts VI–XII & Endless). Chẳng hạn, một đơn vị giá rẻ dễ mở "
        "như Knight hay Archer có thể đạt hạng A–S ở Early-Game nhờ hiệu suất trên giá Gold (Cost Efficiency), nhưng hạ xuống C–D ở Endgame khi giáp Cương thi vượt ngưỡng nghìn điểm; "
        "ngược lại, các huyền thoại đắt đỏ hoặc đơn vị cần 3 kỹ năng đột phá Lv.30 lại tỏa sáng rực rỡ từ hạng S+ tới SSS ở Endgame."
    )
    b.table(
        ["Nhóm Hạng Tier List", "Nhận diện Thị giác Thẻ (84x98px)", "Tiêu chuẩn Đánh giá Meta Chung", "Đại diện Phổ biến Tại Beta 0.9.0"],
        [
            ["SSS / SS (Đỉnh cao Meta)", "Viền Vàng Kim / Hổ phách Rực sáng", "Định hình lối chơi, gánh toàn diện ở Endgame / Boss lớn", "32 Ngô Gia (sau SS/SSS ở 0.10.0), Tướng WASD, Siêu Ultimates"],
            ["S+ / S (Chủ lực Thiết yếu)", "Viền Tím Sử thi / Xanh Ngọc", "Rất mạnh, giữ trụ cột trong hầu hết đội hình chuẩn", "Arbalestier, Dawn Sun Cleric, AegisKnight, WarDrummer"],
            ["A+ / A (Khả dụng Cao)", "Viền Xanh Lam / Bạc Sáng", "Ổn định, làm tròn vai DPS/Tank/Eco theo từng pha trận", "HeavyKnight, IceMage, Pyromancer, GoldCaravan"],
            ["B / C / D (Tân thủ / Tình huống)", "Viền Xám Đá / Đồng sẫm", "Chỉ hữu dụng ở màn mở đầu Acts I–II hoặc làm mồi hiến tế", "Knight cơ bản, Miner cấp đầu, Các biến thể StageTroop sớm"],
        ],
        [3.6, 3.8, 5.0, 4.4],
    )

    b.h1("9.8C. Kiến trúc Giao diện SOLDIER GEAR & Chế độ Phóng to 14 Chỉ số Chi tiết")
    b.p(
        "Trong UpgradeMenu.hpp và SkinShop.hpp, màn hình SOLDIER GEAR hoạt động như một xưởng chế tác nhân vật độc lập hoàn toàn với cửa hàng mua bán quân: "
        "bên trái hiển thị vòng 6 khe trang bị (Helmet, Chestplate, Gauntlets, Weapon, Greaves, Relic) xoay quanh mô hình 3D thật của người lính đang mặc đúng bộ giáp Set 1–6 "
        "với các chi tiết 3D phân biệt (42 distinct armor/weapon meshes); bên phải là kho chứa có bộ lọc Slot, nút [EQUIP] / [UNEQUIP] / [DISMANTLE] và cửa sổ pop-up [VIEW MORE STATS] "
        "liệt kê đầy đủ 14 thông số tính toán cuối cùng sau khi cộng hưởng 2 món / 4 món và áp dụng giới hạn Hard Clamps."
    )
    b.p(
        "Một chi tiết kỹ thuật đáng biểu dương ở Tab 2 [2. SOLDIER SKILLS] là việc triệt tiêu lỗi lệch vùng nhấn 66px (một bug từng khiến người chơi bấm cạnh phải nút [UPGRADE SKILL] "
        "không ăn lệnh): toàn bộ logic vẽ nền nút lẫn kiểm tra tọa độ chuột đều đọc cùng một struct hình chữ nhật trả về từ hàm computeEquipLayout(), tuân thủ nguyên tắc Single Source of Truth."
    )

    b.h1("9.8D. Phân tích Cơ học Con trỏ 3 Chế độ OpenGL & Lưu Bền vững hvu_settings.cfg")
    b.p(
        "Nhằm xóa bỏ cảm giác 'cửa sổ Windows thô cứng' của mũi tên chuột trắng mặc định mỗi khi rê qua giao diện game 3D tối màu, main.cpp chặn thông điệp WM_SETCURSOR khi con trỏ "
        "nằm trong vùng HTCLIENT và gọi SetCursor(NULL), sau đó vẽ bằng OpenGL 2D theo 3 trạng thái: (1) Mũi giáo Hoàng gia viền vàng sắc nét tại Menu/Shop/Codex; "
        "(2) Thanh kiếm xanh phát sáng khi trỏ xuống chiến trường sẵn sàng triệu hồi/chọn RTS; (3) Chữ thập đỏ tâm ngắm chiến thuật khi vào Tháp bắn tỉa FPS. "
        "Ngoài ra, TRACKMOUSEEVENT đảm bảo con trỏ hệ điều hành tự hiện lại bình thường ngay khi người chơi kéo chuột rời khỏi mép cửa sổ (WM_MOUSELEAVE)."
    )

    b.h1("9.8E. Kiểm chứng Tương tác Giữa Check-In 7 Ngày (1M Coins) & Cửa Hàng Xoay vòng 5 Deals")
    b.p(
        "Về mặt trải nghiệm tức thời (short-term gratification), việc kết hợp Hòm Thư Hoàng gia (Royal Mailbox — 5 thư quà chào mừng) với Chuỗi Điểm danh 7 Ngày (1.000.000 Coins/ngày) "
        "và 5 Deals Giảm giá 5%–30% mỗi phiên giúp người chơi thử nghiệm ngay lập tức các cơ chế mới của Beta 0.9.0 như mua đủ 21 Shop Eco Units hay quay thử hàng loạt rương trang bị. "
        "Tuy nhiên, góc nhìn thẩm định kỹ thuật ở Chương 11 sẽ chỉ rõ đây là con dao hai lưỡi làm lệch giá trị phần thưởng thắng trận thông thường nếu giữ nguyên sang bản thương mại."
    )

    b.h1("9.8F. Giải phẫu Đường cong Nâng cấp 3 Kỹ năng (Kuro/HoYo Workstation) & Mốc Triple-Crown")
    b.p(
        "Điểm đột phá biến mỗi đơn vị bình thường từ Knight, HeavyKnight đến SkyRider thành một nhân vật có lộ trình đầu tư sâu sắc (Vertical Progression) trong Beta 0.9.0 "
        "chính là Xưởng 3 Kỹ năng [2. SOLDIER SKILLS] lấy cảm hứng từ hệ thống Wuthering Waves (Kuro Games) và Genshin/HSR (HoYoverse). Mỗi đơn vị được cấp ba khe kỹ năng "
        "tăng từ Lv.0 tới Lv.10 với hệ số khuếch đại phi tuyến rõ nét ở các cấp cuối:"
    )
    b.table(
        ["Khe Kỹ năng (3-Skill Slot)", "Vai trò Trong Chiến đấu / Kinh tế", "Hệ số Tăng tiến (Lv.0 -> Lv.10)", "Ngưỡng Đột phá Liên kết (Traces)"],
        [
            ["Slot [I]: Basic / Yield", "Đòn đánh cơ bản hoặc sản lượng thu hoạch Miner/Mint", "x1.00 -> x2.38 (+138%)", "Tăng đều ổn định chi phí Coins thấp cho giai đoạn Early"],
            ["Slot [II]: Resonance / Prod", "Kỹ năng cộng hưởng, hồi chiêu hoặc tốc độ sản xuất", "x1.00 -> x2.82 (+182%)", "Bắt đầu bứt tốc mạnh từ Lv.7 trở đi"],
            ["Slot [III]: Liberation Burst / Speed", "Tuyệt kỹ bùng nổ AoE hoặc tốc độ di chuyển/đánh", "x1.00 -> x3.18 (+218%)", "Kích hoạt Apex Triple-Crown (+15%) khi Tổng Lv = 30"],
            ["Breakthrough Traces (Mốc)", "4 nút cường hóa bị động theo Tổng Cấp 3 Kỹ năng", "Lv.6 / Lv.14 / Lv.22 / Lv.30", "Mở rộng vai trò TNK/DPS/SUP/ECO sang Endgame"],
        ],
        [4.0, 4.8, 3.8, 4.2],
    )

    b.h1("9.8G. Kiểm chứng Toán học Trọng số Gacha pow(u, 2.15f) & Chống Bão hòa Crit%")
    b.p(
        "Thay vì để mọi món đồ cùng bậc (ví dụ bậc Epic hay Legendary) có chỉ số giống hệt nhau hoặc phân phối đều (uniform distribution), hàm rollSkewedQuality() "
        "áp dụng biến đổi lũy thừa pow(u, 2.15f) với u thuộc [0, 1). Hệ quả xác suất rất rõ ràng: 50% số trang bị rơi ra có hệ số chất lượng dưới pow(0.5, 2.15) = 0.225 "
        "(tức mức đáy tới trung bình thấp); trong khi xác suất để quay được món đồ đạt >= 90% sức mạnh tối đa của bậc đó (u >= 0.952) chỉ chiếm khoảng ~4.8%."
    )
    b.p(
        "Đồng thời, bảng trọng số Main Stat và Substats phân hóa mạnh giữa nhóm phòng thủ/máu phổ thông (HpFlat 38%–52%, ArmorFlat 30%–50%, HpRegen 8%–14%) với nhóm tấn công "
        "quý hiếm (CritPct 2%, CritDmgPct 2%, AtkSpdPct 3%–6%, DmgPct 4%–6%). Điều này giải thích tại sao một món Vũ khí hay Găng tay có dòng chính CritPct đi kèm chất lượng "
        "> 0.90 trở thành bảo vật cực hiếm (chase item) mà không gây vỡ cân bằng đại trà."
    )

    b.h1("9.8H. Hệ sinh thái 21 Shop Economy Units & Tái cấu trúc Battle Deck 128x88px")
    b.p(
        "Cùng với bảng PvZ Shop Grid 5–9 cột có 5 món giảm giá 5%–30% mỗi phiên (MTDL), sự bổ sung 21 Đơn vị Kinh tế Cửa hàng (12 Ore Haulers + 9 Mint Stewards, nâng giới hạn "
        "lên 512 slots) mang tới nhiều lựa chọn tối ưu hóa dòng tiền trận đấu bên cạnh Miner/Caravan truyền thống. Trên giao diện tác chiến, các thẻ bài Battle Deck phóng to "
        "từ kích thước cũ lên 128x88px với chân dung 50x50px kết hợp thanh 3 chấm cấp kỹ năng và biểu tượng bộ giáp Set Resonance 2/4 món rõ ràng ngay cả trên màn hình 1024x600."
    )

    b.h1("9.8I. Phân tích Chi tiết Kiến trúc 2-Tab SOLDIER GEAR & Chống Lệch Hitbox 66px")
    b.p(
        "Trong giai đoạn đầu xây dựng giao diện trang bị (0.0.21), hai màn hình cơ bản và kỹ năng từng bị gộp chung dẫn tới quá tải thông tin và làm nút bấm [UPGRADE SKILL] "
        "chịu lỗi lệch tọa độ nhấn 66 pixel. Việc tách hẳn thành Tab 1 [1. BASIC STATS & GEAR] và Tab 2 [2. SOLDIER SKILLS] trong SkinShop.hpp / UpgradeMenu.hpp không chỉ giải phóng "
        "không gian hiển thị vòng trang bị 6 món kiểu Genshin/ZZZ mà còn chuẩn hóa hàm tính khung hình chữ nhật dùng chung `computeEquipLayout()`, bảo đảm vị trí vẽ nút và vùng nhận "
        "chuột click luôn khớp nhau chính xác tới 1 pixel ở cả độ phân giải 1024x600 lẫn 1920x1080."
    )
    b.table(
        ["Thành phần SOLDIER GEAR", "Cơ chế Tương tác & Hiển thị", "Quy tắc Logic Bảo vệ Cân bằng"],
        [
            ["Vòng 6 Khe Trang bị (Gear Ring)", "Helmet, Chestplate, Gauntlets, Greaves, Weapon, Relic quanh mẫu 3D", "Khóa 5 loại Vũ khí (SWORD/SPEAR/BOW/STAFF/PICKAXE) theo quân"],
            ["42 Bộ Mesh Hình học & 6 Sets", "Đổi ngoại hình khi mặc set tương ứng; 2pc & 4pc Resonance", "Hard Clamps: HP% <= 120%, DMG% <= 105%, DR <= 16%"],
            ["Cửa sổ [VIEW MORE STATS]", "Hiển thị đầy đủ 14 thông số chiến đấu & hồi máu 3.0s", "Chỉ dùng 100% nhãn Tiếng Anh chuẩn ASCII sau vệ sinh chuỗi"],
            ["3-Skill Kuro/HoYo Workstation", "Slot [I] x2.38, [II] x2.82, [III] x3.18 + Mốc Traces Lv.6..30", "Khớp tọa độ computeEquipLayout(); xóa hoàn toàn lỗi 66px"],
        ],
        [4.2, 6.4, 6.2],
    )

    b.h1("9.8J. Đánh giá Kinh tế Xoay vòng Giảm Giá 5 Deals & Bộ 21 Đơn vị Kinh tế Cửa hàng")
    b.p(
        "Bằng việc bổ sung 12 Ore Haulers và 9 Mint Stewards nâng số lính Elite lên 74 món trong lưới PvZ 5–9 cột (UNIT_SLOT_CAP = 512 trong MTDL), Beta 0.9.0 mở rộng sâu sắc "
        "lựa chọn khai thác tài nguyên ngoài sân. Tính năng xoay vòng 5 món giảm giá ngẫu nhiên 5%–30% (nút [5 ON SALE!] và [REROLL 5 DEALS]) kích thích thói quen kiểm tra cửa hàng "
        "thường xuyên của người chơi. Tuy nhiên, như đã phân tích, việc giữ đồng thời Check-In 1.000.000 COINS/ngày bên cạnh nền kinh tế cân đo từng % giảm giá tạo ra sự mâu thuẫn "
        "giá trị tiền tệ — vấn đề sẽ được tổng kết nghiêm khắc trong Chương 11."
    )

    b.h1("9.8K. Kiến trúc Cổng Chặn Stage 2-15 & Kiểm soát Khung Scissor Clipping")
    b.p(
        "Hai chỉnh sửa nhỏ nhưng tác động rất tốt tới chất lượng kỹ thuật tổng thể tại Beta 0.9.0 gồm: (1) Đặt cổng khóa Royal Minigames yêu cầu vượt Stage 2-15 (`maxUnlockedStage >= 35`), "
        "đảm bảo mọi người chơi đã hiểu luật phòng thủ 2 Cổng Act II và sở hữu đội hình nền vững vàng trước khi bước vào Casino hay Tháp Bắn tỉa 30 súng; và (2) Áp dụng vùng cắt "
        "phần cứng `GL_SCISSOR_TEST` qua `beginScissor(x, y, w, h, screenH)` trong toàn bộ khung cuộn Tier List, Shop Grid và Mô tả 14 chỉ số nhằm ngăn 100% hiện tượng chữ đè lên viền cửa sổ."
    )

    b.h1("9.8L. Cầu nối Từ 3 Rương Beta 0.9.0 Sang 5 Cấp Rương Bảo hiểm 75 Lượt Ở Beta 0.10.0")
    b.p(
        "Mặc dù Beta 0.9.0 đã đặt nền móng xuất sắc cho Gacha Trang bị với bảng trọng số `RollSingleGachaGear` và hàm skew `pow(u, 2.15f)`, cấu trúc 3 rương đời đầu vẫn thiếu cơ chế bảo hiểm "
        "chống xui (Pity System) và khoảng bậc độ hiếm còn ngắn. Toàn bộ phản hồi đó lập tức trở thành yêu cầu thiết kế cho 5 Cấp Rương (Novice..Sovereign), tên RPG 11 bậc "
        "(Common..Celestial) và bộ đếm Hard Pity 75 lượt (MTDO) tại ngay Chương tiếp theo: Chương 10 (Beta 0.10.0)."
    )

    b.h1("9.8M. Giải phẫu Toàn diện Ma trận Chỉ số 14 Thuộc tính Trong `[VIEW MORE STATS]`")
    b.p(
        "Khi bước sang Beta 0.9.0, khái niệm sức mạnh đơn vị không còn chỉ là 3 con số `HP / ATK / Armor` đơn giản như ở Beta 0.1.0–0.8.0. Nhờ sự kết hợp giữa Vòng 6 Khe Trang bị "
        "SOLDIER GEAR, Cộng hưởng 2/4 Món (6 Armor Sets) và Xưởng 3 Kỹ năng Phi tuyến Kuro/HoYo, cửa sổ chi tiết `[VIEW MORE STATS]` hiển thị trọn vẹn 14 thuộc tính chiến đấu "
        "của từng cá thể sau khi áp đặt Hard Clamps chống overmeta:"
    )
    b.table(
        ["Nhóm Thuộc tính (14 Stats)", "Thông số Hiển thị Trong UI (100% ASCII)", "Nguồn Tác động Chính", "Cơ chế Áp dụng Trong Combat"],
        [
            ["Nhóm Sinh tồn (4 Stats)", "Max HP, Armor, HP Regen / 3.0s, DMG Reduction%", "Trang bị + Set 2/4pc + Mastery", "Trừ sát thương theo công thức Armor; tự hồi mỗi 3.0s (`hpRegenTimer`)"],
            ["Nhóm Sát thương (5 Stats)", "Base ATK, ATK%, Attack Speed%, Crit Rate%, Crit DMG%", "Weapon Lock + Gloves + Skill [I–III]", "Đòn đánh chí mạng nhân CritDMG%; Tốc đánh giới hạn khung hình an toàn"],
            ["Nhóm Tiện ích & Bền (5 Stats)", "Move Speed, Range, Armor Pierce%, Gather/Prod Rate, Stun Res%", "Relic + Traces Lv.6..30 + Mastery", "Tăng hiệu suất Miner/Hauler/Mint & khả năng xuyên giáp Juggernaut"],
        ],
        [3.6, 4.8, 3.8, 4.6],
    )

    b.h1("9.8N. Thẩm định Tác động Thẩm mỹ & UX Của Sảnh Chính Obsidian Command Dock")
    b.p(
        "Cuộc tái thiết kế Menu Chính (`MainMenu.hpp` — 2.156 dòng) trong Beta 0.9.0 biến giao diện mở đầu từ bảng nút bấm cổ điển phủ kín màn hình thành một trung tâm điều phối "
        "hiện đại mang phong cách game hành động-chiến thuật AAA: cụm nút điều hướng kính mờ đen obsidian xếp gọn gàng dọc lề trái, nhường toàn bộ không gian bên phải cho mô hình "
        "Thành trì Đô thị 3D thực sự đang tuần tra sinh động kèm ánh đuốc và bầu trời thay đổi. Cùng với con trỏ OpenGL 3 chế độ (`Gold Spearhead` ở Menu -> `Emerald Sword` khi "
        "chọn lính -> `Crimson Crosshair` khi vào FPS) và lưu tự động `hvu_settings.cfg`, ấn tượng chuyên nghiệp đầu tiên khi khởi động `HvU.exe` tăng vượt bậc."
    )

    b.h1("9.8O. Đối chiếu Toàn bộ Nâng cấp Trải nghiệm Người chơi Tại Cột mốc Beta 0.9.0")
    b.table(
        ["Trục Cải tiến Beta 0.9.0", "Vấn đề Đã Giải quyết Từ 0.8.0", "Giải pháp Chuẩn hóa Tại 0.9.0", "Chuyển giao Sang 0.10.0"],
        [
            ["Phân loại Sức mạnh Quân", "Gần 400 quân lộn xộn khó chọn lọc", "Tier List D–SSS x 4 Pha + 6 Role Chips Kuro", "Đẩy 32 Ngô Gia lên SS/SSS + Cân bằng lại A–SSS"],
            ["Chiều sâu Nâng cấp Cá nhân", "Thiếu Gear & Skill từ sau khi xóa Tier 1–40", "SOLDIER GEAR 6 khe + Weapon Lock + 3-Skill Workstation", "Mở rộng lên 5 Cấp Rương + Bảo hiểm 75 lượt MTDO"],
            ["Tiện nghi & Giao diện Cửa hàng", "Shop chữ dài + Mất cài đặt khi tắt máy", "PvZ Shop 5–9 cột (5 Deals) + hvu_settings.cfg + 3-Mode Cursor", "GachaLayout thích ứng 5 rương + 20 Nữ tướng Màn phụ"],
        ],
        [3.6, 4.0, 5.2, 4.0],
    )

    b.h1("9.8P. Phân tích Chi tiết Phân bổ Trọng số 6 Armor Sets & Cơ học Khóa Vũ khí 5 Nhóm")
    b.p(
        "Mỗi đơn vị phòng thủ trong kho `512` slots (`MTDL/MTDM`) tại Beta 0.9.0 đều được gắn một khóa vũ khí cố định thuộc 5 nhóm `GearWeaponKind` (`SWORD`, `SPEAR`, `BOW`, "
        "`STAFF`, `PICKAXE`) dựa trên vai trò thực chiến. Thiết kế này tạo ra hai giá trị rõ ràng: (1) Ngăn chặn các tình huống phi logic hay khai thác lỗi chỉ số "
        "(như gắn Vũ khí Cung tăng tầm bắn/Crit cho Knight cận chiến hay gắn Trượng hồi máu cho Thợ mỏ); và (2) Buộc người chơi phải thu thập đa dạng món đồ từ Gacha "
        "để tối ưu hóa trọn vẹn đội hình hỗn hợp Melee + Ranged + Support + Miner."
    )
    b.table(
        ["Loại Khóa Vũ khí (GearWeaponKind)", "Các Đơn vị Tiêu biểu Sử dụng", "Bộ Chỉ số Ưu tiên Khi Build Đồ 6 Khe", "Vai trò Đội hình (Role Chips)"],
        [
            ["SWORD (Kiếm / Khiên / Song đao)", "Knight, HeavyKnight, Assassin, Paladin, Aegis", "HpFlat, ArmorFlat, DMG Reduction 4pc, Crit%", "TNK / DPS Tuyến đầu & Sát thủ Boss"],
            ["SPEAR (Thương / Kích / Phi thương)", "MountedKnight, Halberdier, SkyRider, Valkyrie", "ATK%, CritDMG%, MoveSpeed, Armor Pierce%", "DPS Đột kích & Không chiến Y=24u"],
            ["BOW (Cung / Nỏ Hoàng gia)", "Archer, Arbalestier, Crossbowman, Sniper", "AtkSpd%, CritPct, DmgPct, Range", "DPS Tầm xa & Phá giáp Juggernauts"],
            ["STAFF (Trượng Phép / Tu sĩ)", "Priest, IceMage, Pyromancer, SunCleric, Chaplin", "HpRegen 3s, Max HP, ATK% (Heal/AoE scaling)", "SUP / CTL Hồi phục & Khống chế"],
            ["PICKAXE (Cuốc Quặng / Kinh tế)", "Miner, GoldCaravan, 12 Ore Haulers, 9 Mint Stewards", "MoveSpeed, Gather/Prod Rate, Stun Res%, HP", "ECO Khai thác & Vận chuyển Vàng"],
        ],
        [4.0, 4.4, 4.6, 3.8],
    )

    b.h1("9.8Q. Đánh giá Tác động Tâm lý Của Hệ thống Hòm Thư & Bảng Điểm danh 7 Ngày")
    b.p(
        "Từ góc nhìn giữ chân người chơi ngắn hạn, sự xuất hiện của Royal Mailbox (5 thư quà khởi nghiệp) cùng Chuỗi Điểm danh 7 Ngày (`1.000.000 COINS/ngày` được lưu "
        "qua mặt nạ bit `checkInClaimedMask` trong `MTDM`) mang lại cảm giác hào phóng ngay khi đăng nhập. Tuy nhiên, đối chiếu với chi phí mua lính trong Shop và quay Rương "
        "tại thời điểm 0.9.0 (chưa có mức giá 25k–75k Coins của Rương Warlord/Sovereign), con số 1 triệu Coins mỗi ngày tạo ra dư thừa thanh khoản quá lớn — lý do Beta 0.10.0 "
        "cần các cấp rương đắt tiền hơn và Chương 11 đưa ra khuyến nghị hạ quà Check-In về ngưỡng 10k–25k Coins cho bản phát hành thương mại."
    )

    b.h1("9.8R. Kiểm chứng Trải nghiệm Người dùng Trên Thanh Battle Deck 128x88px")
    b.p(
        "Việc phóng đại thẻ triệu hồi đơn vị dưới đáy màn hình lên `128x88px` kèm chân dung `50x50px` không chỉ phục vụ yếu tố thẩm mỹ: ở độ phân giải 1080p, người chơi cần "
        "nhận diện ngay lập tức chi phí Gold, cấp độ tổng 3 kỹ năng (`Lv.0..30`), biểu tượng bộ giáp 2/4 món đang mặc và trạng thái Batch Cooldown sau khi giữ chuột rải quân `Hold-LMB`. "
        "Nhờ kết hợp `GL_SCISSOR_TEST` cắt gọn sạch sẽ, giao diện trận đấu Beta 0.9.0 giữ được độ gọn gàng ngay cả khi hiển thị đầy đủ đồng hồ sóng, HUD tốc độ và 6 nút lọc vai trò."
    )

    b.h1("9.8S. Phân tích Kỹ thuật Quy trình Giảm Giá 5 Deals (`MTDL`) & Kinh tế Phá Giá Cửa Hàng")
    b.p(
        "Cơ chế xoay vòng giảm giá `5–30%` cho 5 đơn vị Elite ngẫu nhiên trong Tab `2. ELITE TROOPS (74)` (lưu trữ dưới chuẩn `MTDL` `0x4D54444C`) hoạt động dựa trên hạt giống "
        "xác định theo chu kỳ và nút làm mới chủ động `[REROLL 5 DEALS]`. Khi kết hợp với bảng lưới PvZ 5–9 cột responsive và bộ lọc `[5 ON SALE!]`, người chơi không còn phải "
        "duyệt danh sách chữ dài dòng mà lập tức thấy ngay 5 thẻ đơn vị đang giảm giá nổi bật với nhãn phần trăm đỏ/vàng rực rõ nét."
    )
    b.table(
        ["Tính năng Shop & Menu (Beta 0.9.0)", "Tệp Nguồn Thực thi", "Lợi ích Cho Hệ sinh thái 512 Slots (MTDL/MTDM)"],
        [
            ["Lưới Thẻ PvZ 5–9 Cột + 5 Deals", "UpgradeMenu.hpp / UpgradeManager.hpp", "Hiển thị trực quan 74 Elite Troops; kích thích săn sale 5–30%"],
            ["Tách Đôi Boutique vs Citadel Exchange", "SkinShop.hpp vs UpgradeMenu.hpp", "Boutique chuyên 200 Cosmetics + Quay Free/giờ; Exchange chuyên quân & Gear"],
            ["Kho 21 Shop Economy Units", "Common.hpp + UpgradeManager.hpp", "12 Ore Haulers + 9 Mint Stewards tăng tính đa dạng lối chơi Eco"],
            ["Vùng Cắt Phần cứng Scissor Clipping", "SkinShop.hpp (`GL_SCISSOR_TEST`)", "Chặn 100% văn bản cuộn tràn khung trên mọi độ phân giải 600p–1080p"],
        ],
        [4.4, 4.4, 8.0],
    )

    b.h1("9.8T. Kiểm chứng Chuẩn Hóa Thuộc tính Tiếng Anh Sạch Trên Bảng 14 Chỉ số & Kỹ năng")
    b.p(
        "Trong giai đoạn tích hợp hệ thống SOLDIER GEAR và 3 Kỹ năng Phi tuyến, một số nhãn chỉ số từng vô tình trộn ký tự đặc biệt hoặc từ vựng không đồng nhất. "
        "Beta 0.9.0 rà soát toàn bộ giao diện `[VIEW MORE STATS]` và Tab `[2. SOLDIER SKILLS]` nhằm làm sạch 100% chuỗi hiển thị sang chuẩn Tiếng Anh ASCII thống nhất "
        "(`HP`, `ATK`, `ARMOR`, `ASPD`, `CRIT RATE`, `CRIT DMG`, `HP REGEN / 3s`, `DMG REDUCE`), bảo đảm `wglUseFontBitmapsA` dựng sắc nét không một lỗi dấu nào."
    )

    b.h1("9.8U. Tổng kết Chuyển tiếp Từ Nền tảng Trang bị 0.9.0 Sang Cao trào Beta 0.10.0")
    b.p(
        "Với sự hoàn chỉnh của Tier List D–SSS, Shop PvZ, SOLDIER GEAR 6 khe có Weapon Lock, 3 Kỹ năng Phi tuyến Kuro/HoYo, Hồi máu phổ quát 3.0s, Trọng số Gacha `pow(u, 2.15f)` "
        "và Check-In 7 ngày (`MTDM`), Beta 0.9.0 đã xây dựng xong toàn bộ bộ khung RPG hiện đại cho HvU — sẵn sàng bùng nổ với 5 Cấp Rương Bảo hiểm 75 lượt, Ngô Gia SS/SSS, "
        "20 Nữ tướng Màn phụ và Phòng Co-op 10 Người ở Chương 10."
    )

    if tune.extra_level >= 1:
        b.h1("9.9. Phụ lục Đặc tả A: Phân tích Xác suất Dòng Chính Khi Gacha Áo giáp (GearSystem.hpp)")
        b.p(
            "Dữ liệu dưới đây trích xuất trực tiếp từ bảng trọng số trong RollSingleGachaGear (GearSystem.hpp dòng 442–495) nhằm xác nhận độ hiếm thực tế của các chỉ số "
            "tấn công so với chỉ số sinh tồn trên 6 vị trí trang bị:"
        )
        b.table(
            ["Khe Trang bị (Slot)", "Chỉ số Thường gặp (Tỷ lệ Cao)", "Chỉ số Hiếm (%ATK / Crit / ASPD)"],
            [
                ["Helmet (Mũ)", "HpFlat (52%), HpPct (22%), HpRegen (14%), DmgFlat (8%)", "CritPct (2%), CritDmgPct (2%)"],
                ["Chestplate (Áo giáp)", "ArmorFlat (50%), HpPct (24%), HpRegen (14%), HpFlat (9%)", "AtkSpdPct (3%)"],
                ["Gauntlets (Găng tay)", "HpFlat (38%), ArmorFlat (34%), HpRegen (12%)", "AtkSpdPct (6%), DmgPct (6%), Crit (2%), CritDmg (2%)"],
                ["Weapon (Vũ khí)", "DmgFlat (48%), HpFlat (28%), HpRegen (8%)", "AtkSpdPct (6%), DmgPct (6%), Crit (2%), CritDmg (2%)"],
                ["Greaves (Quần)", "HpFlat (40%), ArmorFlat (30%), HpPct (18%), HpRegen (8%)", "DmgPct (4%)"],
            ],
            [3.6, 6.8, 6.4],
        )

    if tune.extra_level >= 2:
        b.h1("9.10. Phụ lục Đặc tả B: Bảng 6 Armor Sets & Cộng hưởng 2/4 Món Chống Overmeta")
        b.table(
            ["Set ID & Tên Bộ Đồ", "Cộng hưởng 2 Món (2pc)", "Cộng hưởng 4 Món (4pc) & Trần Cứng"],
            [
                ["1: Verdant Vanguard .. 6: Prismatic Eternal (cùng khung cân bằng)", "+10% HP, +8% DMG, +18 Armor", "+22% HP, +18% DMG, +42 ARM, +8% ASPD, +6% CRIT, +5% DMG Reduce"],
                ["Trần Hạn chế Overmeta (Hard Clamps)", "Áp dụng tại EquippedGearTotals", "Tổng HP% <= +55%..120%, DMG% <= +45%..105%, DMG Reduce <= 16%"],
            ],
            [4.8, 5.2, 6.8],
        )

    if tune.extra_level >= 3:
        b.h1("9.11. Phụ lục Đặc tả C: Bảng Giá Trị Đường Cong Phi Tuyến 3 Kỹ Năng (Lv 0–10)")
        b.p(
            "Ba khe kỹ năng trong UpgradeManager / Common.hpp sử dụng hệ số gia tốc tăng dần ở các cấp 7–10 thay vì tăng tuyến tính đều đặn, thưởng xứng đáng cho người chơi "
            "đầu tư lên cấp tối đa và kích hoạt mốc Triple-Crown Lv.30 (+15% Apex multiplier)."
        )

    if tune.extra_level >= 4:
        b.h1("9.12. Phụ lục Đặc tả D: Định dạng Save MTDJ -> MTDK -> MTDL -> MTDM")
        b.p(
            "Chỉ trong hai bản cập nhật nhỏ (0.0.21–0.0.22), giao thức tệp lưu nhị phân đã trải qua 4 lần mở rộng liên tiếp để chứa mảng Trang bị GearItem 40 bytes (MTDJ), "
            "trình độ kỹ năng đơn vị (MTDK), 512 slot + 5 Shop Sale rotation (MTDL), và 3 kỹ năng × 512 + Mail + CheckIn + Audio/Display Config (MTDM)."
        )

    if tune.extra_level >= 5:
        b.h1("9.13. Phụ lục Đặc tả E: Cải thiện Khung Scissor Clipping & Đo Bề rộng Chuỗi Văn bản")
        b.p(
            "Trước hàng loạt thẻ bài Gacha, bảng tỷ lệ xác suất và mô tả thuộc tính 14 dòng, SkinShopView::beginScissor(x, y, w, h, screenH) thiết lập vùng cắt phần cứng "
            "GL_SCISSOR_TEST chính xác từng pixel, chặn đứng hiện tượng văn bản cuộn tràn ra ngoài khung viền ở độ phân giải nhỏ 1024x600."
        )

    if tune.extra_level >= 6:
        b.h1("9.14. Phụ lục Đặc tả F: Kết nối Tiến hóa Từ Beta 0.9.0 sang Beta 0.10.0")
        b.p(
            "Bước sang Chương 10 (Beta 0.10.0 — phiên bản đỉnh cao hiện tại), mọi hệ thống Gacha 3 rương sẽ mở rộng thành 5 cấp rương kèm Bảo hiểm 75 lượt (MTDO), cân bằng lại "
            "toàn bộ Tier A–SSS, đẩy Ngô Gia lên SS/SSS, bổ sung 20 Nữ tướng Màn phụ Acts 6–7, rework Cyclops 65K AoE, mở rộng 640 slots (MTDP) và tích hợp Phòng Co-op LAN "
            "10 người kèm tốc độ x10, Display List s_unitBoxDL, AvatarLoader GDI+ và Nhạc Giao hưởng Nhật Bản 48 ô nhịp."
        )

    b.end_chapter(9, "Kết thúc Chương 9 — Thẩm định toàn diện Beta 0.9.0 (hợp nhất 0.0.21 – 0.0.22)")
