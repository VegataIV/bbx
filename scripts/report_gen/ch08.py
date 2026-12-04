# -*- coding: utf-8 -*-
"""Chương 8: BETA 0.8.0 (Hợp nhất Beta 0.0.19 – 0.0.20) — Chuyên khảo 24 trang."""


def build_chapter_08(b, tune):
    b.start_chapter(
        8,
        "CHƯƠNG 8  |  HỢP NHẤT BETA 0.0.19 – 0.0.20",
        "BETA 0.8.0 — KHO SÚNG GUNSMITH 30 KHẨU, LÀNG NGÔ GIA (ACTS 6–7) & BÁCH KHOA CƯƠNG THI",
        "Minigame Tháp canh FPS 300m với 30 Súng thật (AR/BR/SR) + 30 Phụ kiện + 8 Ống ngắm, 128 Lính Act 5–12 + 40 Lính Shop (384 Slots), Làng Ngô Gia 32 Thành viên (9 Kỹ năng & Zero-Buff), Nổi loạn Nông dân >=100.000G, 9 Bậc Cương thi, 80 Ma cà rồng & Giữ chuột Rải quân.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.8.0 (HỢP NHẤT BETA 0.0.19 & BETA 0.0.20)",
        [
            "• Xưởng Súng Gunsmith 3D & FPS 300m (Beta 0.0.19): Trang bị 30 khẩu súng quân sự thật (10 AR, 8 BR/DMR, 12 SR tới Barrett M82A1 .50 BMG) cùng 30 phụ kiện 5 slot và 8 ống ngắm 1.0x–16.0x chạy trên vật lý giật nảy mouselook khóa con trỏ RMB.",
            "• Bùng nổ Quy mô Nội dung Act 5–12 (0.0.19 -> 0.0.20): Mở UNIT_SLOT_CAP lên 384 với 40 Shop Troops, 128 Lính Act 5–12, 45 Undead Act 6+, 80 Ma cà rồng mới (tổng 85) và 10 màn nữ tướng kép Acts 3–5.",
            "• Làng Ngô Gia (Ngô Gia Thôn) & Dân gian Á Đông (Beta 0.0.20): Giới thiệu 32 Huyền thoại Làng Ngô Gia (Acts 6–7, tối đa 1 quân trên sân, bộ 9 kỹ năng, Zero External Buff, Nổi loạn 120 nông dân nếu giá >= 100.000G) và 9 bậc Cương thi từ Bạch Cương tới Hạn Bạt.",
        ],
        theme="gold",
    )

    b.h1("8.1. Minigame Bắn tỉa Tháp canh 300m & Xưởng Súng 30 Khẩu Thực tế (Beta 0.0.19)")
    b.p(
        "Thay vì chỉ giữ Minigame 2 (Bone Sniper Drill) như một trò ngắm bắn thô sơ, Beta 0.0.19 biến phân hệ này thành một game Bắn súng Góc nhìn Thứ nhất (FPS) chiến thuật "
        "300m hoàn chỉnh ngay trong Minigame.hpp (BoneSniperMinigame). Người chơi được tiếp cận kho vũ khí Gunsmith gồm đúng 30 khẩu súng mô phỏng ngoài đời thực chia làm "
        "3 phân hạng chiến đấu rạch ròi:"
    )
    b.bullet(
        "10 Súng trường Tấn công (Assault Rifles — AR, Hỗ trợ bắn Liên thanh Full-Auto)",
        "M4A1 SOPMOD II, AK-47 / AKM, AK-74M Modern, HK416D CQB, FN SCAR-L Mk16, Steyr AUG A3, FAMAS F1 Valorise, FN F2000 Tactical, SIG MCX Spear-LT và AS Val 9x39 giảm thanh.",
    )
    b.bullet(
        "8 Súng trường Chiến đấu & Thiện xạ (Battle / DMR Rifles — BR/DMR)",
        "FN SCAR-H Mk17, Mk14 EBR Mod 0, M110 SASS / SR-25, HK G3A3, FN FAL 50.00, SVD Dragunov, VSS Vintorez và SIG XM7 Spear.",
    )
    b.bullet(
        "12 Súng trường Bắn tỉa & Công phá Vật liệu (Bolt-Action & Anti-Materiel — SR)",
        "Kar98k Mauser, M24 SWS, M40A5 USMC, Remington 700 PSS, SV-98 Precision, L96A1 / AWP, AWM .338 Lapua, CheyTac M200, AI AXMC .338, McMillan TAC-50, Barrett M82A1 (.50 BMG nổ lan) và Barrett M98B.",
    )
    b.p(
        "Trong Xưởng Súng, mỗi thẻ súng vẽ hình bóng vector 2D đặc trưng (phân biệt báng bullpup của AUG/FAMAS, băng cong AK, nòng giảm thanh AS Val và loa giảm giật Barrett) "
        "đi kèm bàn xoay 3D trực tiếp cập nhật hình khối thực của khẩu súng khi thay phụ kiện. Người chơi có 30 phụ kiện chia đều qua 5 khe lắp (Muzzle 6, Underbarrel 6, "
        "Barrel 6, Stock & Chassis 6, Rail/Trigger/Ammo 6 gồm đạn xuyên giáp M993 +1 pierce) cùng 8 Kính ngắm quang học từ Iron Sights 1.0x tới Ballistic Range-X 16.0x."
    )
    b.p(
        "Khi vào trận trên tháp canh ở cao độ Y = 148, chuột phải [RMB] khóa con trỏ vào chế độ mouselook và bật ống ngắm ADS; hệ thống mô phỏng vật lý giật lò xo giảm chấn "
        "(spring-damper recoil climb), phím [SHIFT] nín thở giữ thăng bằng đường ngắm, phím [WASD] chạy dọc tháp canh nhặt hòm đạn thả dù phía sau lưng, và cho phép cấu hình "
        "băng đạn tùy biến từ 3 tới 120 viên."
    )

    b.table(
        ["Khe Phụ kiện Gunsmith (5 × 6 = 30)", "6 Món Tiêu biểu trong Hệ thống", "Tác động Vật lý & Chỉ số FPS"],
        [
            ["Muzzle (Đầu nòng — 6 món)", "A2 Flash Hider, SureFire SOCOM556RC, Dead Air Sandman-S, Barrett Arrowhead...", "Giảm tia chớp, giảm giật dọc & độ nảy nòng"],
            ["Underbarrel (Tay nắm/Chân chống — 6)", "Magpul AFG-2, BCM Mod 3, KAC Grip, Harris S-BRM, Atlas PSR, Accu-Tac", "Ổn định độ rung tay khi đứng hoặc bật chân chống"],
            ["Barrel (Nòng súng — 6 món)", "14.5\" SOCOM, 18\" SPR, 20\" Match, 24\" Fluted, 26\" Bartlein, 29\" Magnum", "Tăng sơ tốc đạn và tầm sát thương hiệu dụng 300m"],
            ["Stock & Chassis (Báng — 6 món)", "Magpul CTR, B5 SOPMOD, PRS Gen3, Luth-AR, AI AICS 2.0, Cadex Dual-Strike", "Tăng tốc độ bật ống ngắm ADS & giảm hồi giật"],
            ["Rail, Cò & Đạn (6 món)", "AN/PEQ-15 Laser, Wilcox RAPTAR-S LRF, Geissele SSA-E, .300 BTHP, M993 AP", "Hiện tia laser/đo khoảng cách & +1 xuyên mục tiêu"],
            ["8 Kính ngắm (Optic Scopes)", "Iron (1x), EOTech (1.5x), Aimpoint (2x), ACOG (4x), Razor (6x), Mk4 (8x), ATACR (12x), Range-X (16x)", "Thay đổi FOV chiếu phối cảnh mượt mà theo độ phóng đại"],
        ],
        [4.2, 7.2, 5.4],
    )

    b.h1("8.2. Mở rộng Đội quân Acts 5–12 (384 Slots), Cấm Farm Giết Quái & Nâng cấp Thị trấn")
    b.p(
        "Để cung cấp nội dung cho một chiến dịch kéo dài tới tận Act 12, Beta 0.0.19 bổ sung đồng loạt 40 Lính Shop Độc quyền (ShopUnit11 đến ShopUnit50) và "
        "128 Lính Chiến dịch mới từ Act 5 đến Act 12 (StageTroop001 đến StageTroop128), đẩy giới hạn mảng lưu trữ UNIT_SLOT_CAP lên 384 ô cùng 48 Minigame cột mốc x-5/10/15/20 "
        "khắp Acts 5–12. Khu đô thị sau tường thành cũng được mở rộng thêm Tòa Hội phường Gỗ, Kho Thóc Đá, Tháp Canh, Lò Rèn và Gác Chuông."
    )
    b.p(
        "Đặc biệt, đội ngũ thiết kế vá triệt để lỗ hổng cày vàng AFK kéo dài từ bản 0.0.1 bằng cách đưa hằng số ENEMY_KILL_BOUNTY về đúng 0 và ở Beta 0.0.20 xóa sạch "
        "việc quy đổi vàng dư/số mạng giết thành tiền thưởng Coins cuối trận — buộc thu nhập Coins thuần túy phụ thuộc vào hợp đồng vượt ải cố định và cổ tức Ngân hàng có trần."
    )

    b.h1("8.3. Làng Ngô Gia (Ngô Gia Thôn — Acts 6–7): Bộ 9 Kỹ năng, Zero External Buff & Nổi loạn 100K Gold")
    b.p(
        "Điểm nhấn đậm chất văn hóa Á Đông và cân bằng độc đáo nhất của Beta 0.0.20 là sự xuất hiện của Phe Làng Ngô Gia (Wu Village / Ngô Gia Thôn) trải dài khắp 32 màn "
        "thường của Act 6 (6-1..6-19) và Act 7 (7-1..7-19), ánh xạ vào các slot StageTroop017 đến StageTroop048. Đây là một nhóm đơn vị siêu cường độc tôn với các quy tắc "
        "vận hành hoàn toàn riêng biệt:"
    )
    b.bullet(
        "Giới hạn Tối đa 1 Thành viên Trên Sân & Luật Tuyệt đối Không Nhận Buff Ngoài (Zero External Buff)",
        "Từ chú Chó Canh Làng Ngô Gia đến Cô Bảy, Chú Ba, Bà Nội Ngô, Lão Đạo Sĩ và Tối Thượng Tổ Sư Ngô, mỗi thời điểm chỉ được phép hiện diện 1 đại diện Làng Ngô Gia trên sân. "
        "Họ hoàn toàn miễn nhiễm với mọi hào quang buff hoặc giảm giá từ ngoài: không nhận Mastery Cost/Stat, không nhận War Drummer, Bannerman, Empress hay Shop Ally buffs.",
    )
    b.bullet(
        "9 Kỹ năng Độc lập Trên Mỗi Nhân vật (5 Chủ động Xoay vòng + 4 Nội tại)",
        "Biến wuActiveSkillCycle xoay vòng 5 tuyệt kỹ chủ động (Quét AoE diện rộng, Khống chế Choáng/Hất lùi, Tự phục hồi 8% HP, Xuyên phá 85% Giáp và Lãnh địa Làm chậm) "
        "kết hợp 4 nội tại bẩm sinh (16–28% Giảm sát thương & 70% Kháng nổ, 18–34% Phản sát thương cận chiến, Miễn nhiễm Choáng + 0.8% HP/s, và Trừ -8..-18 Giáp / +18–35% DMG vs Boss & Cương thi).",
    )
    b.bullet(
        "Định giá Công bằng (20.000G–88.000G) & Sự kiện Bạo loạn Nông dân (>= 100.000G)",
        "Bảng giá 32 thành viên Làng Ngô Gia được định giá theo thực lực từ 20.000G (Chó Canh yếu nhất, giá không bị giảm xuống dưới 20.000G bởi Mastery) tới 88.000G (Tổ sư). "
        "Tuy nhiên, hệ thống ẩn hàm bẫy chính trị-kinh tế spawnCitadelTaxRebellion(): nếu bất kỳ lượt triển khai đơn lẻ nào có giá vọt tới >= 100.000 Gold vì bóc lột thuế quá mức, "
        "120 Dân Đen Phẫn Nộ (Rebel Citizen) sẽ đồng loạt nổi dậy từ cả bên trong lẫn ngoài Thành lũy tấn công thẳng vào Quân Bảo vệ và đập sập Tường thành cho tới khi vương quốc sụp đổ.",
    )

    b.code_block(
        "Logic Xoay Vòng Kỹ năng Làng Ngô Gia & Bẫy Nổi Loạn Thuế >= 100K Gold (Beta 0.0.20)",
        [
            "// 32 thành viên Ngô Gia (StageTroop017..048): miễn nhiễm mọi buff/discount bên ngoài",
            "if (IsWuVillageUnit(type)) { bonusDamageBuff = 1.0f; bonusSpeedBuff = 1.0f; bonusArmorBuff = 0.0f; }",
            "// Bẫy Bạo loạn Đánh thuế Quá Mức (Capitalist Uprising):",
            "if (deployGoldCost >= 100000) {",
            "    spawnCitadelTaxRebellion(120); // 120 Rebel Citizens đánh từ cả Tây & Đông vào quân ta và thành!",
            "}",
        ],
    )

    b.h1("8.4. 9 Bậc Cương thi Dân gian Á Đông, 45 Undead Act 6+ & 80 Ma cà rồng Mới")
    b.p(
        "Để đối trọng với sức mạnh Làng Ngô Gia ở Acts 6–7, phe phản diện được mở rộng quy mô khủng khiếp trên cả ba nhánh: (1) Chuẩn hóa 9 Bậc Cương thi theo truyền thuyết "
        "Á Đông từ thấp tới cao: Bạch Cương (Baijiang), Lục Cương (Lyujiang), Hắc Cương (Heijiang), Mao Cương (Maojiang), Đồng Giáp (Tongjia), Ngân Giáp (Yinjia), Kim Giáp (Jinjia), "
        "Phi Cương (Feijiang) và Chúa tể Hạn Bạt Độc tôn (Max 1 Hanba Drought Sovereign nhảy vọt từ 6.800 HP lên 38.000 HP) kèm giới hạn số lượng sống đồng thời (6..1) "
        "và tuyệt kỹ dân gian riêng; (2) Bổ sung 45 biến thể Undead Act 6+ (UndeadAct6_01..45) trải qua 5 cõi tử địa; (3) Mở rộng phe Ma cà rồng thêm 80 biến thể mới "
        "(VampireExt01..80: 8 Huyết tộc Crimson/Nosferatu/Sanguine/Eclipse/Obsidian/Ashen/Bloodmoon/Progenitor × 10 binh chủng), nâng tổng số Ma cà rồng lên 85 đơn vị."
    )
    b.p(
        "Bên cạnh đó, kể từ Act 6 (Stage >= 6-1) xuất hiện sự kiện 'Defiant Queen's Undead': một số toán quân Xác sống cũ của Huyền Vũ bất tuân mệnh lệnh tách ra tiến đánh "
        "cùng phe Ma cà rồng. Đồng thời, hỏa lực trên tường thành từ Beta 0.7.0 được điều chỉnh lại cho thực tế hơn: nâng Vàng khởi đầu Normal lên 2.500G; chuyển Tier 3 AR "
        "thành súng bắn loạt 30 viên nạp đạn 2.8s có độ giật tản ±35–42° dễ bắn trượt xuống đất (20% pierce, 24–40 DMG) và nerf Tier 4 SR xuống nhịp 4.80s, 1 phát/người, "
        "tầm giới hạn 144m thay vì vô tận cả bản đồ."
    )

    b.table(
        ["Hạng Cương thi Á Đông", "Mã Định danh C++", "Giới hạn Sống", "Kỹ năng / Sức mạnh Đặc trưng"],
        [
            ["1–3: Bạch / Lục / Hắc Cương", "Baijiang / Lyujiang / Heijiang", "Tối đa 6 con/loại", "Nhảy vồ áp sát nhanh; độc thi khí cơ bản"],
            ["4–6: Mao / Đồng Giáp / Ngân Giáp", "Maojiang / Tongjia / Yinjia", "Tối đa 3–4 con", "Lông cứng/giáp đồng-bạc giảm sát thương tên và chém"],
            ["7–8: Kim Giáp / Phi Cương", "Jinjia / Feijiang", "Tối đa 2 con", "Giáp vàng cực dày; Phi Cương bay lướt trên không trung"],
            ["9: Hạn Bạt (Drought Sovereign)", "Hanba (Rank SSS Enemy)", "Max 1 Boss phụ", "Nâng tới 38.000 HP; hào quang hạn hán đốt & thiêu cháy"],
        ],
        [4.2, 4.0, 2.8, 5.8],
    )

    b.h1("8.5. 10 Màn Nữ tướng Kép Acts 3–5, Kéo Chuột Thả Quân Liên thanh & Tổ chức Lại Codex")
    b.p(
        "Nhằm tăng tỷ lệ phần thưởng ở giai đoạn giữa chiến dịch, 10 màn chơi cố định trong Acts 3–5 (3-1, 3-3, 3-7, 3-12, 4-2, 4-7, 4-14, 5-2, 5-7, 5-14) kích hoạt cơ chế "
        "Dual-Female Unlocks trao cùng lúc 2 nữ chiến binh (10 nhân vật nữ mới từ FemaleFlameMaiden tới FemaleDawnValkyrie). Thao tác thả quân trên chiến trường cũng được "
        "nâng cấp đáng kể: nhấn giữ chuột trái (Hold-LMB) trên sân hoặc kéo rê qua nhiều làn sẽ tự động thả quân liên tục mỗi 0.105 giây, và khi nhả chuột sau >= 2 lần thả "
        "sẽ tính một chu kỳ Batch Cooldown (BATCH xS) tách biệt với cooldown nhấn đơn."
    )
    b.p(
        "Trong Bách khoa Toàn thư và Bộ bài chiến đấu, mọi Quân Mở theo Màn (SOLDIERS, sắp xếp chặt chẽ 1-1 -> 12-19) được tách hoàn toàn khỏi Lính Mua Shop (50 Shop Troops) "
        "với tab lọc SHOP riêng trên thanh Deck, đánh số thứ tự #1..#N liên tục, bổ sung nốt hồ sơ General Grim Ironbeard & Emperor Vladrik XII cùng hai nút chuyển trang "
        "◄ PREV PAGE / NEXT PAGE ► căn giữa mép dưới màn hình."
    )

    b.p(
        "Chương 8 phân tích hai cột mốc mở rộng nội dung đồ sộ nhất toàn bộ dự án: Kho vũ khí FPS Gunsmith 30 khẩu súng thật trong chế độ Phòng thủ Tháp Bắn tỉa 300m "
        "và sự mở rộng Chiến dịch lên tới Act 12 (384 Slots) với tâm điểm là Làng Ngô Gia (Ngô Gia Thôn) và 9 bậc Cương thi Á Đông."
    )

    b.h1("8.5B. Phân tích Phân hệ FPS Gunsmith 3D: 30 Khẩu Súng, 30 Phụ kiện & Vật lý Đạn Đạo")
    b.p(
        "Thay vì dừng lại ở một trò phụ tập bắn đơn điệu, Minigame.hpp (3.901 dòng mã C++) xây dựng hẳn một bộ mô phỏng vũ khí bộ binh 3D ở tầm bắn 300 mét đặt trên chòi gác "
        "cao độ Y = 148. Người chơi trải nghiệm đầy đủ các trạng thái vật lý: xoay chuột mouselook trực tiếp (RMB ngắm ADS chuyển đổi FOV theo 8 loại kính ngắm từ 1.0x Iron "
        "lên tới 16.0x Range-X), độ giật nảy lò xo hồi vị theo từng phát bắn (kickPitch / kickYaw), giữ phím SHIFT nín thở làm phẳng nhịp lắc tâm ngắm, và đi bộ W/A/S/D "
        "trên sàn tháp để nhặt hòm tiếp tế đạn thả dù phía sau lưng."
    )
    b.code_block(
        "Bảng Đặc tả Cấu trúc Súng & Phụ kiện Trong Minigame.hpp (Dòng 824–875)",
        [
            "enum class FirearmClass { AR = 0, DMR = 1, SR = 2 }; // 10 AR + 8 BR/DMR + 12 Bolt/AMR SR = 30 Khẩu",
            "struct SniperWeaponSpec {",
            "    const char* name; FirearmClass fClass;",
            "    float baseDamage, headshotMult, cycleTime, kickPitch, kickYaw, muzzleVel, splashRadius;",
            "    bool isSemiAuto, isFullAuto, isBullpup, isIntegralSupp, isDualBarrel, isEnergyTrim;",
            "    int defaultMag; // Tùy biến băng đạn từ 3 viên đến 120 viên (Drum mag)",
            "};",
            "struct SniperAttachmentSpec { // 5 khe x 6 món = 30 phụ kiện ảnh hưởng 3D Turntable lẫn chỉ số",
            "    const char* name; float dmgMult, headshotBonus, recoilMult, swayMult, fireRateMult;",
            "};",
        ],
    )
    b.p(
        "Điểm sáng về trình diễn kỹ thuật là Bục Xoay 3D 360° (3D Turntable Showcase): khi người chơi bấm chọn từng phụ kiện trong 5 khe (Nòng giảm thanh/loa che lửa, Tay cầm dưới, "
        "Nòng dài/nặng, Báng súng, Thanh ray & Đạn xuyên giáp M993 AP +1 pierce), mô hình 3D xoay giữa màn hình và ảnh bóng vector 2D đều cập nhật hình dáng ngay lập tức."
    )

    b.h1("8.5C. Đại Mở rộng Kho Quân số Lên 384 Slots & Quy chuẩn Kinh tế Anti-Farm")
    b.p(
        "Nhằm lấp đầy chiều sâu chiến lược cho 8 Acts mới (từ Act 5 đến Act 12), tổng sức chứa quản lý đơn vị UNIT_SLOT_CAP tăng vọt lên 384 ô (sau tiếp tục lên 512 ở 0.9.0 "
        "và 640 ở 0.10.0), tiếp nhận 40 Lính Cửa hàng mới (ShopUnit11..50) cùng 128 Lính Chiến dịch mở khóa dần qua từng ải (StageTroop001..128) và 48 Minigames cột mốc."
    )
    b.table(
        ["Chính sách Kinh tế / Vũ khí Beta 0.8.0", "Trạng thái Cũ (0.7.0)", "Quy định Mới (0.8.0)", "Tác động Cân bằng Dài hạn"],
        [
            ["Thưởng Gold Giết Quái (ENEMY_KILL_BOUNTY)", "Cộng Gold mỗi con quái chết", "ENEMY_KILL_BOUNTY = 0 (Bằng 0)", "Chấm dứt exploit đứng cày tiền vô tận từ bầy quái lẻ"],
            ["Khởi đầu Gold Màn Thường (Normal)", "Vốn thấp, phụ thuộc kill quái", "Tăng vốn ban đầu lên 2.500 Gold", "Khuyến khích dàn đội hình chiến thuật chuẩn ngay Wave 1"],
            ["Tháp Tường Thành Tier 3 Arcane AR", "Bắn 0.16s chuẩn xác quá bá", "Bắn tản đạn 35–42° cực hỗn loạn", "Không còn xóa sổ cả bản đồ thay cho bộ binh"],
            ["Tháp Tường Thành Tier 4 Arcane SR", "Toàn bản đồ (Global) / 3.00s", "Giới hạn 144m max / 4.80s mỗi phát", "Giữ vai trò tỉa mục tiêu lớn, không giết hết lính thường"],
            ["Cấp phát Xu Bạc Chiến thắng", "Biến động theo thời gian đánh", "Fixed Match Coins theo từng ải", "Kiểm soát hoàn toàn tốc độ tích lũy Coins vào Shop/Gacha"],
        ],
        [4.2, 3.6, 4.2, 4.8],
    )

    b.h1("8.5D. Hồ sơ Huyền thoại Làng Ngô Gia (Ngô Gia Thôn — Acts 6–7) & Bộ 9 Kỹ năng Độc lập")
    b.p(
        "Đóng vai trò trái tim lore và sức mạnh của phân đoạn Act VI–VII, 32 vị cao thủ của Làng Ngô Gia (từ WuElderBao đến WuGrandAncestor trong mảng kWuRoster[32], "
        "tương ứng StageTroop017..StageTroop048) được thiết kế theo triết lý hoàn toàn khác biệt: 'Cô độc Kiêu hãnh' (Solitary Supremacy)."
    )
    b.bullet(
        "Luật Giới hạn & Zero-Buff Tuyệt đối",
        "Tại mỗi thời điểm chỉ được phép có tối đa 1 thành viên Làng Ngô Gia hiện diện ngoài sân; đồng thời hệ thống khóa cứng khiến họ miễn nhiễm với mọi buff từ WarDrummer, Bannerman, Aegis hay giảm giá Mastery (bảo đảm bộ 9 kỹ năng nội tại đủ sức gánh đội).",
    )
    b.bullet(
        "Tổ hợp 9 Kỹ năng (5 Chủ động Luân phiên + 4 Nội tại Thường trực)",
        "Cơ chế chiến đấu tự xoay vòng qua 5 kỹ năng chủ động (Chém quét AoE, Đẩy lùi/Choáng khống chế, Tự hồi 8% Max HP, Đòn xuyên 85% Giáp và Vùng khí làm chậm diện rộng) hậu thuẫn bởi 4 nội tại (16–28% Giảm sát thương + 70% Kháng nổ, 18–34% Phản đòn, Miễn choáng + Hồi 0.8% HP/s, Khí áp giảm giáp & tăng sát thương lên Boss/Cương thi).",
    )
    b.bullet(
        "Sự kiện Nổi dậy Thuế Đô thị (>= 100.000 Gold Tax Rebellion)",
        "Mức giá thuê 32 cao thủ Ngô Gia nằm trong ngưỡng hợp lý 20.000–88.000 Gold. Nếu bất kỳ đơn vị nào vượt ngưỡng chi phí >= 100.000 Gold được gọi ra sân, hàm spawnCitadelTaxRebellion() lập tức kích hoạt cuộc bạo loạn gồm 120 Dân chúng Phẫn nộ ùa ra tấn công cả quân đội lẫn bức tường thành.",
    )

    b.h1("8.5E. Phân tầng 9 Bậc Cương thi Á Đông (Jiangshi) & 80 Biến thể Ma cà rồng Mở rộng")
    b.p(
        "Để tương xứng với sức mạnh võ học Á Đông của Làng Ngô Gia, phe phản diện tại Acts 6–12 được bổ sung hai nhánh quái đồ sộ: 9 Bậc Cương thi truyền thuyết theo hệ thống cấp bậc dân gian "
        "phương Đông (từ Bạch Cương - Baijiang, Lục Cương, Hắc Cương, Mao Cương, Đồng Giáp, Ngân Giáp, Kim Giáp, Phi Cương tới tối đa 1 Hạn Bạt Khô Hạn Đại Đế - Hanba 38.000 HP), "
        "cộng với 45 Undead Act 6+ và 80 Ma cà rồng thuộc 8 Huyết tộc khác nhau (tổng cộng 85 biến thể Vampire)."
    )
    b.table(
        ["Cấp Bậc Cương thi / Thực thể", "Giới hạn Tồn tại Sống (Alive Cap)", "Ngưỡng HP & Đặc điểm Giao tranh", "Cách Khắc chế Chiến thuật"],
        [
            ["Bạch Cương -> Mao Cương (Tier 1–4)", "Cap 6 -> 4 con cùng lúc", "6.800 – 12.000 HP; nhảy vọt & sát thương vật lý nhanh", "Chặn tuyến bằng Knight/HeavyKnight có hồi máu"],
            ["Đồng Giáp -> Kim Giáp Cương thi (Tier 5–7)", "Cap 3 -> 2 con cùng lúc", "15.000 – 24.000 HP; giáp cực dày kháng tên thường", "Bắt buộc dùng Xuyên 85% Giáp của Ngô Gia hoặc Arbalestier"],
            ["Phi Cương (Feijiang — Cương thi Bay)", "Cap tối đa 2 con", "Đột kích trên không trung, áp sát tuyến Support", "Kéo SkyRider hoặc Cung thủ tầm xa bắn hạ"],
            ["Hạn Bạt Đại Đế (Hanba Drought Sovereign)", "Strict Cap = Max 1 con", "38.000 HP; hào quang thiêu đốt hạn hán & kháng hiệu ứng", "Dồn Tướng WASD + Ngô Gia + Sát thương liên hoàn"],
            ["Undead Phản loạn (Defiant Undead Acts 6+)", "Theo đợt phối hợp Vampire", "Các xác sống cũ của Huyền Vũ nổi dậy theo phe Ma cà rồng", "Quản lý đa mặt trận chống hút máu & đánh giáp lá cà"],
        ],
        [4.4, 3.0, 4.8, 4.6],
    )

    b.h1("8.5F. Mở khóa Nữ Tướng Kép (10 Màn Acts III–V) & Thả Quân Rê Chuột Hold-LMB")
    b.p(
        "Bên cạnh sức mạnh của Làng Ngô Gia, Beta 0.8.0 tiếp tục chuẩn hóa trải nghiệm điều khiển và phần thưởng sưu tầm: các màn 3-1, 3-3, 3-7, 3-12, 4-2, 4-7, 4-14, 5-2, 5-7 "
        "và 5-14 trao đồng thời 2 Nữ chiến binh (từ FemaleFlameMaiden tới FemaleDawnValkyrie) trong cùng một chiến thắng. Trên sân chơi, việc nhấn giữ chuột trái (Hold-LMB) "
        "nay cho phép rải đều từng người lính với nhịp mỗi 0.105 giây kèm bộ đếm Batch Cooldown riêng khi nhả nút, giúp triển khai nhanh tiểu đội hàng chục quân mà không bị mỏi ngón tay."
    )

    b.h1("8.5G. Đường ống Vật lý Đạn đạo & Ngắm Bắn Chuyên sâu Trong Tháp Bắn tỉa 300m")
    b.p(
        "Trong BoneSniperMinigame (Minigame.hpp), hệ thống súng 30 khẩu không chỉ khác nhau về hình dáng 3D trên bàn xoay mà vận hành dựa trên mô phỏng thông số đạn đạo "
        "cụ thể: gia tốc trọng trường rơi đạn theo khoảng cách 300m, vận tốc đầu nòng muzzleVel (khiến người chơi phải đón đầu nếu quái chạy ngang), hệ số xuyên giáp AP "
        "(đạn M993 AP cộng thêm +1 mục tiêu xuyên thấu), và đặc biệt là đầu đạn .50 BMG của Barrett M82A1 tạo vùng nổ lan (splashRadius) thổi bay cụm nhiều xác sống cùng lúc. "
        "Mỗi phát bắn cũng sinh thực thể vỏ đạn đồng EjectedBrassShell nảy ra khỏi khoang khóa nòng và xoay vòng rơi xuống sàn gỗ chòi gác."
    )
    b.table(
        ["Phân lớp Kính ngắm (SniperScopeSpec)", "Phóng đại FOV (fovDeg)", "Độ Rung Lắc (swayDeg)", "Độ Nhạy Chuột (sensMult)", "Ngữ cảnh Tác chiến Tối ưu"],
        [
            ["Style 0: Iron Sights (1.0x)", "FOV rộng chuẩn góc nhìn thường", "Thấp, dễ kiểm soát tốc độ cao", "1.00x (Quay nhanh)", "Cự ly gần < 60m khi dùng AR M4A1/AK-47 liên thanh"],
            ["Style 1: Red Dot / Holo (1.4x)", "Thu hẹp nhẹ khung ngắm", "Ổn định cao khi đi WASD", "0.85x", "Bắn quét bầy ZombieSprint tốc độ cao ở cự ly trung"],
            ["Style 2: ACOG / LPVO (3x–4x)", "Tầm trung sắc nét rõ đầu địch", "Trung bình; triệt tiêu bằng SHIFT", "0.55x", "Thích hợp nhất cho dòng BR/DMR (Mk14 EBR, SCAR-H, SVD)"],
            ["Style 3–4: Mark4 / Ballistic 16x", "Zoom siêu xa phủ trọn dải 300m", "Dao động rõ theo nhịp thở tay", "0.20x – 0.32x", "Ngắm chuẩn Headshot Cương thi & Boss từ xa bằng AWM/Barrett"],
        ],
        [3.8, 3.2, 3.2, 2.8, 3.8],
    )

    b.h1("8.5H. Kiểm toán Kiến trúc 32 Cao thủ Ngô Gia: Quy tắc Zero-Buff & Ma trận Kỹ năng")
    b.p(
        "Điểm độc đáo về thiết kế toán học của 32 thành viên Làng Ngô Gia (từ WuElderBao đến WuGrandAncestor) nằm ở chỗ họ tách mình hoàn toàn khỏi 'ma trận nhân buff' của phần còn lại. "
        "Nếu một đơn vị thường như Knight chịu ảnh hưởng từ Huy chương Mastery (-15% giá, +10% ATK, +25% HP, +45% ASPD) cộng với hào quang của WarDrummer/Bannerman, thì 32 vị trưởng lão "
        "và cao thủ Ngô Gia từ chối 100% mọi hào quang ngoại lai và giảm giá. Nhờ thiết kế cô lập này, nhà phát triển có thể cân chỉnh trực tiếp ngưỡng sức mạnh thực chiến của từng thành viên "
        "Ngô Gia mà không sợ bị phép nhân buff phá hỏng các màn Act VI–VII."
    )
    b.code_block(
        "Cơ chế Luật Zero-Buff & Kiểm tra Chi phí >= 100K Gold Rebellion (GameManager.hpp)",
        [
            "bool isWuClanUnit(UnitType t) {",
            "    return (t >= UnitType::StageTroop017 && t <= UnitType::StageTroop048);",
            "}",
            "if (isWuClanUnit(u->type)) {",
            "    // Bỏ qua mọi Mastery Bonus và Aura Buff từ WarDrummer / Bannerman / Maidens",
            "    u->immuneToExternalBuffs = true;",
            "}",
            "if (deployCostGold >= 100000) {",
            "    spawnCitadelTaxRebellion(deployCostGold); // Tung 120 Dân Nổi Dậy đánh cả hai phía!",
            "}",
        ],
    )

    b.h1("8.5I. Hệ sinh thái Quái Vật Đông–Tây Hợp lưu (Acts 6–12): Cương thi & 85 Ma cà rồng")
    b.p(
        "Từ Act VI trở đi, bản đồ kẻ thù không còn chỉ là những bộ xương phương Tây. Hàm pickFolkloreJiangshiForStage() điều phối nhịp ra quân theo 9 cấp bậc Cương thi dân gian Á Đông "
        "với bộ đếm kiểm soát số lượng sống tối đa (GetJiangshiMaxAliveCap) tránh việc nhiều Hạn Bạt 38.000 HP xuất hiện cùng lúc gây bế tắc không thể vượt qua. "
        "Song song, 80 biến thể Ma cà rồng mới (VampireExt01..80 chia đều qua 8 Huyết tộc từ Huyết tộc Tốc biến đến Huyết tộc Pháp sư cổ) phối hợp cùng nhóm 'Defiant Undead' — tàn quân xác sống cũ "
        "của Huyền Vũ nổi loạn chống lại chủ cũ sau khi bà theo phe Nhân loại."
    )

    b.h1("8.5J. Giải quyết Bài toán Cửa hàng & Thanh Thả quân Khi Quân số Chạm Ngưỡng 384")
    b.p(
        "Việc bổ sung 128 Stage Troops + 40 Shop Troops + 32 Ngô Gia ngay lập tức tạo ra bài toán UX: nếu đổ tất cả vào một danh sách Shop duy nhất, người chơi sẽ phải cuộn hàng trăm thẻ "
        "chồng chéo. Beta 0.8.0 đặt nền móng cho cuộc cải tổ Shop của Beta 0.9.0 bằng cách tách luồng dữ liệu mở khóa: TomeOfLore chia rõ phần Soldiers xếp thứ tự 1-1 -> 12-19 và phần "
        "Shop Troops có thanh phân trang độc lập; đồng thời tính năng Hold-LMB (rải 1 lính / 0.105s kèm Batch Cooldown) giảm áp lực thao tác chuột khi triệu hồi đội quân lớn."
    )

    b.h1("8.6. Bảng Đối chiếu Tiến hóa Quy mô Từ Beta 0.7.0 lên Beta 0.8.0")
    b.table(
        ["Hạng mục Kiểm định", "Beta 0.7.0 (5 Acts)", "Beta 0.8.0 (Gunsmith & 12 Acts)", "Mức Mở rộng"],
        [
            ["Minigame Bắn tỉa", "Bài tập ngắm bắn đơn giản", "FPS 300m + 30 Súng thật + 30 Phụ kiện + 8 Scopes", "Thành một phân hệ FPS hoàn chỉnh"],
            ["Giới hạn Slot Đơn vị", "~200 Slots", "UNIT_SLOT_CAP = 384 (128 Stage + 50 Shop + Boss)", "Mở rộng phủ hết 12 Acts"],
            ["Hệ Sinh thái Quái", "Undead & 6 Vampires", "+ 9 Jiangshi + 45 Act 6+ Undead + 80 VampireExt", "Thêm ~134 biến thể kẻ thù"],
            ["Cân bằng Tường AR/SR", "SR bắn toàn map, AR quá nhanh", "AR bắn tản 35–42°, SR nerf 4.8s & 144m max", "Khôi phục vai trò quân bộ binh"],
            ["Tương tác Thả quân", "Nhấp từng cú hoặc Stepper", "Hold-LMB rải 0.105s + Batch Cooldown + 10 màn nữ kép", "Mượt hóa thao tác điều quân số lớn"],
        ],
        [3.6, 3.8, 5.4, 4.0],
    )

    b.h1("8.7. Ma trận Rủi ro FMEA & Khiếm khuyết Còn Tồn đọng (Beta 0.8.0)")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi / Mất Cân bằng", "Nguyên nhân Gốc", "RPN", "Phiên bản Khắc phục"],
        [
            ["FMEA-8.01", "Hàng trăm lính mới khiến người chơi không biết ai mạnh/yếu", "Thiếu Bảng xếp hạng Tier List D->SSS theo vai trò & pha", "220 (Cao)", "Beta 0.9.0 (Unified Tier List D->SSS & Kuro Roles)"],
            ["FMEA-8.02", "Chưa có hệ thống trang bị 6 món & kỹ năng riêng từng lính", "Sau khi xóa Tier 1–40, lính chưa có chiều sâu build đồ", "210 (Cao)", "Beta 0.9.0 (Soldier Gear 6-Slot & 3-Skill Workstation)"],
            ["FMEA-8.03", "Nhiều StageTroop001..128/VampireExt dùng chung mẫu hình 3D", "Tăng số lượng lên 384 quá nhanh bằng tạo hình thủ tục", "195 (Cao)", "Ghi nhận là nhược điểm kiến trúc ở Chương 11"],
            ["FMEA-8.04", "Chưa giữ lại Settings Audio/Resolution & chưa có Check-In", "Mất tùy chỉnh sau khi thoát & thiếu động lực đăng nhập ngày", "150 (TB)", "Beta 0.9.0 (hvu_settings.cfg + Mail + 7-Day Check-In)"],
            ["FMEA-8.05", "Ngô Gia đang ở hạng A+..SS, chưa thống nhất SS/SSS theo lore", "Phân bậc ban đầu hơi thấp so với truyền thuyết Làng Ngô Gia", "140 (TB)", "Beta 0.10.0 (Bảo toàn 100% stat + đẩy hết lên SS/SSS)"],
        ],
        [2.0, 4.6, 4.6, 1.8, 3.8],
    )

    b.h1("8.8. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-8.01", "30 Firearms & 3D Turntable", "Mở Gunsmith duyệt qua 10 AR, 8 BR/DMR và 12 SR", "Hiện đủ 30 hình bóng vector + mô hình 3D xoay cập nhật theo phụ kiện"],
            ["QA-8.02", "FPS Recoil, ADS & Parachute", "Vào tháp canh Y=148, giữ RMB ngắm 16x, giữ SHIFT & đi WASD", "Mouselook mượt, nảy lò xo khi bắn, nhặt được hòm đạn sau lưng"],
            ["QA-8.03", "UNIT_SLOT_CAP 384 & Anti-Farm", "Kiểm tra số ShopUnit11..50, StageTroop001..128 & giết 50 quái", "ENEMY_KILL_BOUNTY = 0; cuối trận chỉ cộng Coins hợp đồng cố định"],
            ["QA-8.04", "Wu Clan 9 Skills & Zero Buff", "Triển khai 1 thành viên Ngô Gia đứng cạnh WarDrummer & Bannerman", "Không nhận bất kỳ buff ngoài nào; xoay vòng đủ 5 active + 4 passive"],
            ["QA-8.05", "Citadel Tax Rebellion >=100k G", "Kích hoạt lệnh thử triển khai đơn vị có giá >= 100.000 Gold", "120 Rebel Citizens xuất hiện từ hai phía tấn công tường và lính ta"],
            ["QA-8.06", "9 Folklore Jiangshi Caps", "Kiểm tra các màn Act 6–7 khi spawn Baijiang đến Hanba", "Số lượng sống tuân thủ cap 6..1; chỉ tối đa 1 Hanba 38.000 HP"],
            ["QA-8.07", "80 Vampires & Defiant Undead", "Vào TomeOfLore Tab Vampires và chơi màn Act 6+", "Thấy đủ 85 Vampire; đôi lúc có lính Undead cũ nổi loạn đi cùng Vampire"],
            ["QA-8.08", "Wall AR Chaos & SR Nerf", "Nâng Wall Lv 10..20 và quan sát đạn bắn xuống sân", "AR bắn tản 35–42° vào đất/quái; SR bắn 1 phát mỗi 4.80s tầm 144m"],
            ["QA-8.09", "10 Dual-Female Unlocks", "Vượt các màn 3-1, 3-3, 4-2, 5-14", "Mỗi màn trao đồng thời đúng 2 nữ chiến binh vào đội hình"],
            ["QA-8.10", "Hold-LMB Drag Summon", "Nhấn giữ chuột trái và rê ngang qua nhiều làn", "Thả quân đều mỗi 0.105s; khi nhả chuột kích hoạt Batch Cooldown riêng"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("8.8B. Giải phẫu Danh mục 30 Khẩu Súng Thực Tế & 30 Phụ kiện Trong Gunsmith (Minigame.hpp)")
    b.p(
        "Kho vũ khí FPS 30 khẩu trong Beta 0.8.0 (Beta 0.0.19) đạt độ chi tiết hiếm thấy trong một minigame nhúng bên trong game thủ thành. Toàn bộ 30 khẩu súng đều có tên thật, "
        "xuất xứ quân sự (gameOrigin), vật liệu gỗ/kim loại đặc trưng (woodCol / metalCol / trimCol), thông số chu kỳ nạp đạn cycleTime, sát thương đầu headshotMult và cấu tạo hình học 3D "
        "riêng biệt trên bàn xoay (bullpup, carry handle, băng đạn cong, hai nòng hoặc giảm thanh tích hợp). Hệ thống 30 phụ kiện (5 khe x 6 loại) thay đổi trực tiếp cả cảm giác bắn "
        "lẫn ngoại hình 3D gắn trên thân súng."
    )
    b.table(
        ["Khe Phụ kiện Gunsmith (5 Khe)", "6 Tùy chọn Tiêu biểu / Cơ chế", "Thông số Ảnh hưởng (SniperAttachmentSpec)", "Biến đổi Hình học Trên 3D Turntable"],
        [
            ["1. Nòng / Đầu nòng (Muzzle)", "Compensator, Flash Hider, Heavy Suppressor, Brake...", "recoilMult (giảm giật nảy), dmgMult, tốc độ đầu đạn", "Vẽ ống giảm thanh trụ tròn hoặc loa tản khí có rãnh"],
            ["2. Tay cầm Dưới (Underbarrel)", "Vertical Foregrip, Angled Grip, Bipod, Laser Sight...", "swayMult (giảm lắc khi ngắm 16x), recoveryMult", "Gắn chân chống Bipod hoặc tia laser ngắm ở cự ly gần"],
            ["3. Thân Nòng (Barrel)", "CQB Short, Heavy Fluted, Match Grade Extended...", "muzzleVel (độ phẳng đạn 300m), dmgMult, fireRateMult", "Kéo dài hoặc thu ngắn phần nòng thép + khía tản nhiệt"],
            ["4. Báng Súng (Stock / Chassis)", "Skeleton Light, Cheekpad Precision, Heavy Counterweight", "recoilMult, độ ổn định tâm sau mỗi viên đạn", "Đổi báng khung xương nhẹ hoặc báng gỗ/polyme dày"],
            ["5. Thanh Ray & Đạn (Rail/Ammo)", "Match HP, Tracer, M993 AP (+1 Pierce), Exploding .50", "headshotBonus, xuyên +1 mục tiêu hoặc nổ lan AoE", "Thêm hộp đạn mở rộng Drum Mag lên tới 120 viên"],
        ],
        [3.6, 4.4, 4.4, 4.4],
    )

    b.h1("8.8C. Bản Đồ Lãnh thổ 12 Acts & Cấu trúc 32 Cao thủ Làng Ngô Gia (StageTroop017–048)")
    b.p(
        "Việc mở rộng dung lượng từ 5 Acts (100 màn) lên 12 Acts (240+ màn) đòi hỏi một bước nhảy lớn về chiều sâu nhân vật. Phân khúc Act VI–VII giới thiệu trọn vẹn 32 thành viên "
        "của Làng Ngô Gia (kWuRoster[32], từ các trưởng lão WuElderBao, WuWitchQian ở nửa đầu tới WuDaoistHao và Thủy tổ WuGrandAncestor ở nửa sau). Khác với lính Hoàng gia "
        "chỉ có 1–2 hành vi cơ bản, mỗi cao thủ Ngô Gia mang trên mình cỗ máy trạng thái tự trị 9 kỹ năng (5 Active xoay vòng + 4 Passive cố hữu)."
    )
    b.p(
        "Đặc biệt, tính năng Bạo loạn Thuế >= 100.000 Gold (spawnCitadelTaxRebellion) giữ mức giá thuê 32 cao thủ Ngô Gia nằm trong khung kỷ luật 20.000–88.000 Gold — cao gấp hàng chục lần "
        "lính thường (đòi hỏi người chơi xây dựng nền kinh tế Miner/Caravan/Mint vững chắc) nhưng vẫn nằm dưới lằn ranh đỏ 100.000G để không làm dân thành Tây nổi loạn."
    )

    b.h1("8.8D. Cơ chế Giữ LMB Rải Quân (0.105s Hold-LMB) & Phân tách Sách TomeOfLore")
    b.p(
        "Ở mặt tương tác điều khiển (Input UX), Beta 0.8.0 giải quyết cùng lúc hai điểm nghẽn khi người chơi quản lý kho gần 400 đơn vị: (1) Thay vì bắt buộc bấm nhả chuột trái liên tục "
        "khi gọi đội hình đông, giữ phím chuột trái (Hold-LMB) tự động thả từng đơn vị theo nhịp đồng hồ 0.105 giây và chỉ kích hoạt bộ đếm Batch Cooldown khi nhả phím; "
        "(2) Trong sách Liber Royalis (TomeOfLore.hpp), danh sách lính mở theo màn (Soldiers sắp xếp nghiêm ngặt từ Stage 1-1 đến 12-19) được tách bạch hoàn toàn khỏi danh sách "
        "Shop Troops (ShopUnit11..50), có nút lật trang riêng biệt và hiển thị rõ mức thưởng Fixed Match Coins của từng ải."
    )

    b.h1("8.8E. Tái Cân bằng Pháo Tường AR/SR & Lệnh ENEMY_KILL_BOUNTY = 0")
    b.p(
        "Đáp lại phản hồi FMEA-7.02 và FMEA-7.04 từ Beta 0.7.0, Beta 0.8.0 dũng cảm cắt bỏ hai nguồn mất cân bằng lớn nhất: xóa bỏ tiền thưởng Gold khi giết từng con zombie "
        "(ENEMY_KILL_BOUNTY = 0) đồng thời bù lại bằng việc nâng vốn khởi đầu màn Normal lên 2.500 Gold — khiến nguồn thu duy nhất trong trận đến từ bộ máy kinh tế (Miner/Caravan/Mint) "
        "và phần thưởng hoàn thành trận đấu; đồng thời giảm hỏa lực tháp tường thành (AR bắn tản 35–42°, SR còn 144m / 4.80s) để bộ binh, Ngô Gia và Tướng WASD lấy lại vai trò trung tâm."
    )

    b.h1("8.8F. Phân tầng Toàn diện 85 Biến thể Ma cà rồng (VampireExt01..80) & Bạo loạn Undead")
    b.p(
        "Bước sang Acts VI–XII, phe địch không còn đơn điệu ở vài chủng loại Act V mà mở rộng thêm 80 biến thể Ma cà rồng mới (VampireExt01..80 thuộc 8 Huyết tộc cổ đại) "
        "cộng với 5 chủng loại gốc thành tổng cộng 85 thực thể Vampire trong Bách khoa TomeOfLore, kết hợp cùng 45 Act 6+ Undead và 9 bậc Cương thi dân gian Á Đông (Baijiang..Hanba). "
        "Một chi tiết cốt truyện-gameplay thú vị trong Acts 6+ là hiện tượng 'Defiant Undead Rebels': một số tiểu đội Xác sống cũ dưới trướng Huyền Vũ trước đây từ chối khuất phục "
        "sự cải tà quy chính của bà, tự động hành quân song hành cùng lực lượng Ma cà rồng tạo nên các đợt công thành đa chủng tộc phức tạp."
    )
    b.table(
        ["Huyết tộc / Nhóm Địch Acts 6–12", "Phạm vi Mã / Tên Gọi", "Đặc tính Tác chiến Đặc thù", "Mối Đe dọa Lên Tuyến Phòng thủ"],
        [
            ["8 Huyết tộc Vampire Mới (80 lớp)", "VampireExt01 .. VampireExt80", "Chia 10 vai trò mỗi tộc: Đột kích, Hút máu, Pháp sư, Kỵ sĩ", "Hồi máu liên tục nếu gặp cụm bộ binh mỏng"],
            ["9 Cấp bậc Cương thi Á Đông", "Baijiang -> Feijiang -> Hanba", "Giới hạn cap sống 6..1 con; Hanba đạt 38.000 HP", "Kháng đòn thường, đốt sát thương, ép dùng Ngô Gia"],
            ["45 Act 6+ Undead Mở rộng", "UndeadAct6_01 .. 45", "Chỉ số HP/Armor tăng mạnh phục vụ 12 Acts", "Tạo áp lực số lượng kết hợp quái bay & pháp sư"],
            ["Xác sống Nổi loạn (Defiant Undead)", "Xuất hiện kèm đợt Vampire Acts 6+", "Phối hợp đánh giáp lá cà cùng BloodMage hút máu", "Buộc kết hợp sát thương AoE + Xuyên giáp cao"],
        ],
        [4.0, 3.8, 4.8, 4.2],
    )

    b.h1("8.8G. Đánh giá Kỹ thuật Mô hình Bắn tỉa 30 Súng Trên Chòi Y = 148 & Vật lý Tiếp tế Dù")
    b.p(
        "Ở chế độ BoneSniperMinigame (Minigame.hpp), người chơi không chỉ đứng cố định một điểm click chuột 2D như đa số minigame flash/indie. Vị trí nhân vật đặt trên sàn chòi canh "
        "cao độ Y = 148 nhìn xuống con đường tiến quân dài 300m phía dưới. Khi hết băng đạn (3–120 viên tùy khẩu từ Kar98k đến M4A1 hay Barrett M82A1), người chơi phải dùng các phím "
        "W/A/S/D xoay người chạy ra phía sau sàn tháp để nhặt các hòm đạn thả dù tiếp tế, trong khi tính toán góc nâng bù trọng lực (bullet drop) và giữ phím SHIFT nín thở nắn đường đạn "
        "qua kính ngắm Ballistic 16x nhằm bắn trúng đầu (headshotMult) đám Cương thi đang tiến lại gần chân thành."
    )

    b.h1("8.8H. Thẩm định Chuỗi Chiến dịch Mở rộng 128 Stage Troops & 10 Màn Thưởng Nữ Kép")
    b.p(
        "Việc bổ sung 128 StageTroop (StageTroop001..128) cùng 40 ShopUnit (ShopUnit11..50) giúp mọi ải trong chiến dịch 12 Acts đều mang lại phần thưởng mở khóa cụ thể — chấm dứt "
        "cảm giác đánh 10 màn liền mà không nhận được đơn vị mới như thời kỳ chuyển tiếp. Đặc biệt, 10 cột mốc kép (3-1, 3-3, 3-7, 3-12, 4-2, 4-7, 4-14, 5-2, 5-7, 5-14) "
        "trao cặp đôi hai nữ chiến binh trong một trận thắng (từ FemaleFlameMaiden tới FemaleDawnValkyrie), đặt nền móng kỹ thuật tạo hình nữ cho sự ra mắt 20 Nữ tướng Màn phụ ở Beta 0.10.0."
    )

    b.h1("8.8I. Điểm Nghẽn Chờ Xử lý Sang Beta 0.9.0: Khủng hoảng Tra cứu 384+ Quân & Thiếu Gear")
    b.p(
        "Dù Beta 0.8.0 thành công rực rỡ về quy mô nội dung (UNIT_SLOT_CAP = 384, FPS 30 Súng, 32 Ngô Gia 9-Skill), chính quy mô khổng lồ này lập tức sinh ra hai vấn đề cấp bách mới: "
        "(1) Người chơi không còn biết ai là Tier S/SS hay vai trò Tank/DPS/Support/Eco nếu thiếu Bảng Xếp hạng Tier List tập trung; và (2) Từ sau khi xóa Tier 1–40 ở Beta 0.6.0, "
        "người lính vẫn chưa có hệ thống trang bị 6 khe và cây kỹ năng nâng cấp riêng. Đó chính là động lực trực tiếp khai sinh Tier List D–SSS, Shop PvZ, Soldier Gear 6 món và "
        "Xưởng 3 Kỹ năng Phi tuyến tại Chương 9 (Beta 0.9.0)."
    )

    b.h1("8.8J. Phân tích Chi tiết Danh mục Vũ khí Thực tế Trong BoneSniperMinigame (30 Khẩu)")
    b.p(
        "Để thấy rõ chiều sâu kỹ thuật của phân hệ Gunsmith 3D trong Minigame.hpp, bảng dưới đây tổng hợp ba nhóm hỏa lực chính gồm 10 Súng trường Tấn công (AR), "
        "8 Súng trường Chiến đấu / Xạ thủ (BR/DMR) và 12 Súng Bắn tỉa Khóa nòng / Công phá (Bolt/AMR SR) kèm cơ chế đặc thù từng lớp:"
    )
    b.table(
        ["Phân lớp Súng (FirearmClass)", "Số Lượng & Danh sách Đại diện", "Cơ chế Nạp đạn & Băng đạn", "Đặc điểm Sát thương & Đạn đạo 300m"],
        [
            ["AR (Assault Rifles)", "10 Khẩu: M4A1 SOPMOD II, AK-47, HK416D, SCAR-L, AUG A3, FAMAS F1, F2000, SIG MCX, AS Val...", "Liên thanh (isFullAuto); Drum Mag tới 120 viên", "Tốc độ bắn cao dọn đàn ZombieSprint nhanh; cần kiểm soát giật nảy liên hồi"],
            ["BR / DMR (Marksman)", "8 Khẩu: SCAR-H, Mk14 EBR, M110 SASS, HK G3A3, FAL, SVD, VSS, XM7", "Bán tự động (isSemiAuto) ổn định 20–30 viên", "Sát thương đơn viên mạnh, xuyên giáp tốt, dễ đón đầu mục tiêu đang chạy ở 150–250m"],
            ["SR (Sniper / Anti-Materiel)", "12 Khẩu: Kar98k, M24, R700, AWP, AWM, CheyTac M200, TAC-50, Barrett M82A1, M98B...", "Kéo khóa nòng chậm; 3–10 viên", "Hệ số Headshot cao; Barrett .50 BMG nổ splashRadius quét bay cụm nhiều xác sống"],
        ],
        [3.2, 4.8, 3.6, 5.2],
    )

    b.h1("8.8K. Mô hình Hóa Sức mạnh Của 32 Cao thủ Làng Ngô Gia Trong Thế cân bằng Acts 6–7")
    b.p(
        "Trong lịch sử phát triển HvU, Làng Ngô Gia (StageTroop017..StageTroop048) đại diện cho đỉnh cao thiết kế 'đơn vị độc tôn' (Apex Solo Unit): chỉ cho phép tối đa 1 thành viên "
        "ra sân cùng lúc và không nhận bất kỳ buff ngoài nào, nhưng bù lại mỗi cao thủ tự vận hành trọn vẹn một chu trình 9 kỹ năng (5 Active xoay tua gồm AoE Sweep, Signature CC, "
        "Self-Mend 8% Max HP, Đòn xuyên 85% Giáp và Domain Slow Nova; hậu thuẫn bởi 4 Passive giảm sát thương 16–28%, kháng nổ 70%, phản đòn 18–34%, miễn stun + hồi 0.8% HP/s, "
        "và khí áp trừ giáp + tăng sát thương lên Boss/Cương thi). Nhờ mức giá 20.000–88.000 Gold (giữ ngay dưới ngưỡng 100.000G Tax Rebellion), một cao thủ Ngô Gia đủ sức một mình "
        "trụ vững trước làn sóng Cương thi Kim Giáp hay Hạn Bạt 38.000 HP nếu được người chơi đầu tư kinh tế hợp lý."
    )

    b.h1("8.8L. Kiểm toán Quy trình Khóa Cân bằng Chống Phá Giá (Anti-Farm & Coins Fixed Match)")
    b.p(
        "Việc xóa bỏ ENEMY_KILL_BOUNTY (= 0) ở Beta 0.8.0 đóng lại vĩnh viễn kẽ hở 'treo quân farm vàng' từng tồn tại ở một số màn kéo dài sóng quái. Thay vào đó, "
        "tất cả 12 Acts chiến dịch cấp phát lượng Xu Bạc (Fixed Match Coins) cố định rõ ràng ngay trên thẻ thông tin màn chơi trong CampaignMap / TomeOfLore. Điều này giúp "
        "đội ngũ thiết kế kiểm soát chính xác tổng lượng COINS người chơi kiếm được sau mỗi giờ chơi để cân chỉnh giá Shop Troops (50 bản thể) và chuẩn bị cho Hệ thống Gacha Rương ở Beta 0.9.0."
    )

    b.h1("8.8M. Thẩm định Kiến trúc Bàn Xoay 3D & Cây Súng Modular Trong `Minigame.hpp`")
    b.p(
        "Một lý do khiến `Minigame.hpp` chiếm tới 3.901 dòng mã C++ là vì hệ thống 30 khẩu súng thật trong BoneSniperMinigame không dựng theo kiểu '1 mẫu hộp chung sơn màu khác nhau', "
        "mà phân tách hình học theo hàng loạt cờ cấu trúc của `struct SniperWeaponSpec`: báng bullpup (`isBullpup` — FAMAS F1, AUG A3, F2000), quai xách (`hasCarryHandle` — M4A1), "
        "báng gỗ cổ điển (`isWoodStock` — AK-47, Kar98k, SVD), nòng giảm thanh tích hợp (`isIntegralSupp` — AS Val, VSS), băng đạn cong (`isCurvedMag`), báng khuyết ngón "
        "(`isThumbholeStock`) hay cơ cấu nòng kép (`isDualBarrel`). Khi người chơi gắn thêm một trong 30 phụ kiện (từ loa tản khí, chân chống Bipod tới ống ngắm 16x), hình dáng 3D "
        "trên bục xoay thay đổi khớp theo thời gian thực."
    )
    b.table(
        ["Thành phần Cửa sổ Gunsmith & FPS", "Tham số Kỹ thuật Xác minh", "Tác động Trực tiếp Lên Lối chơi Tầm 300m"],
        [
            ["Vị trí Chòi Canh (Watchtower)", "Cao độ Y = 148; Cho phép di chuyển WASD trên sàn", "Lùi ra sau nhặt hòm đạn thả dù (Parachute Ammo Drops)"],
            ["Độ Giật Lò xo (Spring-Damper)", "kickPitch / kickYaw nhân với attachment recoilMult", "Ép bắn tỉa từng phát DMR/SR hoặc kiểm soát chùm đạn AR"],
            ["Nín thở & Ngắm Thật (ADS/SHIFT)", "Giữ RMB đổi sang Scope FOV; Giữ SHIFT ổn định swayDeg", "Tăng tỷ lệ Headshot xuyên 300m vào Cương thi Kim Giáp"],
            ["Đạn Đặc biệt & Nổ Công phá", "M993 AP (+1 Pierce) & .50 BMG Barrett M82A1", "Xuyên đôi mục tiêu hoặc thổi tung cả cụm xác sống bằng splashRadius"],
        ],
        [4.2, 5.2, 7.4],
    )

    b.h1("8.8N. Đối chiếu Quy luật Hạn chế Đời Thực: Thuế Dân Đô thị >= 100K G & 9 Bậc Cương thi")
    b.p(
        "Hai thiết kế giàu tính sáng tạo nhất ở nửa sau Beta 0.8.0 đều xoay quanh chữ 'kỷ luật kiểm soát ngưỡng'. Thứ nhất là sự kiện bạo loạn thuế `spawnCitadelTaxRebellion()`: "
        "mức giá 20.000–88.000 Gold cho 32 cao thủ Làng Ngô Gia buộc người chơi đầu tư nghiêm túc vào Miner/Caravan/Mint, nhưng bất kỳ lệnh triệu hồi nào chạm ngưỡng >= 100.000G "
        "sẽ kích hoạt 120 Rebel Citizens quay ngược giáo mác đánh vào tường thành Tây. Thứ hai là hàm `pickFolkloreJiangshiForStage()` sử dụng `GetJiangshiMaxAliveCap()` "
        "giới hạn số lượng sống tối đa cho từng cấp bậc (từ 6 Bạch Cương xuống đúng Max 1 Hạn Bạt Đại Đế 38.000 HP), ngăn chặn hoàn toàn tình huống RNG sinh trùng nhiều đại quái làm kẹt ải."
    )

    b.h1("8.8O. Kiểm chứng Khả năng Mở rộng Của Bộ 384 Slots (`UNIT_SLOT_CAP`) Cho Chuỗi 0.9.0 – 0.10.0")
    b.p(
        "Việc nâng giới hạn đơn vị lên `384` slots ở Beta 0.8.0 (chứa 128 StageTroops + 50 ShopUnits + Boss/Elites) đã chứng minh cấu trúc bitmask 64-bit theo mảng trong "
        "`UpgradeManager.hpp` dễ dàng mở rộng tuyến tính mà không phá vỡ tương thích ngược từ `MTD3..MTDG` — đặt đường ray an toàn cho bước nhảy lên 512 slots ở Beta 0.9.0 (`MTDL`) "
        "và 640 slots ở Beta 0.10.0 (`MTDP`)."
    )

    b.h1("8.8P. Bảng Tham chiếu Hệ số Đầu nòng & Độ Giật Các Nhóm Súng Gunsmith (0.0.19)")
    b.p(
        "Mỗi nhóm súng trong 30 khẩu của `BoneSniperMinigame` tạo ra một phong cách chơi khác hẳn khi đứng canh tháp cao độ `Y = 148`: nhóm AR cho phép quét nhanh đàn ZombieSprint "
        "với băng đạn lớn 30–120 viên; nhóm DMR/BR cân bằng giữa sát thương cao và tốc độ phản ứng; còn nhóm Bolt-Action/AMR SRs đòi hỏi khả năng đọc vận tốc chạy ngang của Cương thi "
        "ở khoảng cách 200–300 mét và kiểm soát nhịp thở bằng phím `SHIFT`:"
    )
    b.table(
        ["Phân nhóm Súng (Minigame.hpp)", "Đại diện Tiêu biểu", "Nhịp Chu kỳ (cycleTime)", "Hệ số Đầu & Công phá (Headshot / Splash)"],
        [
            ["AR Cận–Trung (10 khẩu)", "M4A1 SOPMOD II, AK-47, HK416D, AS Val", "Nhanh (~0.09s – 0.12s liên thanh)", "1.8x–2.2x Headshot; ưu thế đạn nhiều & M993 AP (+1 pierce)"],
            ["BR / DMR (8 khẩu)", "SCAR-H, Mk14 EBR, M110 SASS, SVD", "Bán tự động (~0.18s – 0.28s)", "2.4x–3.0x Headshot; tốc độ đạn muzzleVel cao xuyên giáp tốt"],
            ["Bolt SR (10 khẩu)", "Kar98k, M24, Remington 700, AWM, M200", "Chậm (~0.85s – 1.25s kéo khóa)", "3.5x–4.5x Headshot; hạ gọn Cương thi Kim Giáp bằng 1 phát"],
            ["Anti-Materiel SR (2 khẩu)", "Barrett M82A1, TAC-50 (.50 BMG)", "Rất chậm (~1.40s+)", "Phát bắn kèm vùng nổ `splashRadius` hạ gục cụm xác sống gần nhau"],
        ],
        [3.6, 4.4, 3.8, 5.0],
    )

    b.h1("8.8Q. Tổng hợp Quy trình Kiểm soát 9 Kỹ năng Của 32 Huyền thoại Làng Ngô Gia")
    b.p(
        "Nhờ vòng lặp tự trị 9 kỹ năng (`5 Active + 4 Passive`) không phụ thuộc vào hào quang của WarDrummer hay Bannerman (`Zero-Buff Law`), từng chiến binh Ngô Gia hoạt động "
        "như một 'công thành đơn thể' (One-Army Champion). Trong thực chiến Acts 6–7, người chơi thường kết hợp 1 cao thủ Ngô Gia làm mũi nhọn chặn Hạn Bạt 38.000 HP ngay ngoài "
        "vòng thành, trong khi quân bộ binh Hoàng gia và cung thủ trên tường dọn sạch tàn quân Cương thi Bạch/Lục/Hắc ở hai bên sườn."
    )

    b.h1("8.8R. Phân tích Chi tiết Phân bổ 45 Undead Act 6+ & 80 Ma cà rồng Mới Trong Bản Đồ 12 Acts")
    b.p(
        "Sự bùng nổ số lượng kẻ thù thêm ~134 biến thể mới (`9` Jiangshi Ranks + `45` Act 6+ Undead + `80` VampireExt01..80) cộng với `128` StageTroops và `40` ShopUnits đặt ra "
        "bài toán điều phối đợt quái (Wave Orchestration) phức tạp hơn gấp nhiều lần so với 5 Acts đầu. Từ Act VI đến Act XII, mỗi wave không còn chỉ gửi một loại xác sống đơn lẻ "
        "mà kết hợp ba tầng đe dọa: tuyến đầu gồm Cương thi Đồng/Ngân/Kim Giáp kèm 1 Hạn Bạt đại đế chống chịu; tuyến giữa gồm Ma cà rồng hút máu VampireExt & Xác sống nổi loạn "
        "(Defiant Undead); và tuyến trên không gồm Phi Cương (`Feijiang`, cap tối đa 2 con) áp sát tuyến Support hậu phương."
    )
    b.table(
        ["Tầng Đe dọa Acts 6–12", "Phân loại Thực thể Mới", "Chỉ số Đặc trưng / Giới hạn", "Giải pháp Phối hợp Đội hình (0.8.0)"],
        [
            ["Tầng 1: Cương thi Á Đông", "9 Bậc (Baijiang -> Hanba)", "6.800 -> 38.000 HP; Cap 6..1 con", "Dùng Cao thủ Ngô Gia xuyên 85% Giáp & làm chậm khí công"],
            ["Tầng 2: Ma cà rồng & Xác sống Phản loạn", "80 VampireExt + 45 Act6+ Undead", "8 Huyết tộc x 10 lớp; Lifesteal & Đốt máu", "Kết hợp Dawn Sun Cleric + Giáp nặng HeavyKnight / ShopUnits"],
            ["Tầng 3: Đột kích Đường không", "Phi Cương (Feijiang, cap 2) & BatStalker", "Vượt qua hàng cận chiến lao thẳng tuyến sau", "Giữ SkyRider / Valkyrie tuần tra không phận Y = 24u"],
        ],
        [3.6, 4.2, 4.2, 4.8],
    )

    b.h1("8.8S. Kiểm chứng Độ Mượt Thao tác Rê Chuột Hold-LMB (0.105s) & Kinh tế Batch Cooldown")
    b.p(
        "Trên các màn dài thuộc Acts VI–XII đòi hỏi phải gọi liên tiếp 15–30 lính bảo vệ hai cánh cổng, việc nhấp LMB rời rạc gây mỏi tay và bỏ lỡ thời cơ trước đợt Phi Cương. "
        "Thuật toán `Hold-LMB Drag Summon` trong `GameManager.hpp` sử dụng bộ đếm `holdDeployTimer`: khi người chơi giữ chuột trái rê dọc khu vực triển khai hợp lệ, cứ mỗi `0.105` giây "
        "hệ thống sinh ra 1 đơn vị cho đến khi cạn Gold hoặc nhả chuột — và chỉ ngay lúc nhả chuột trái thì thanh hồi chiêu Batch Cooldown riêng của thẻ bài mới bắt đầu chạy, "
        "giữ cân bằng nhịp gọi quân cực kỳ thông minh."
    )

    b.h1("8.8T. Tổng hợp Bước Chuyển Chất lượng Từ Beta 0.8.0 Sang Beta 0.9.0")
    b.p(
        "Kết thúc Chương 8, trò chơi đã vươn từ một sản phẩm TD/RTS 100 màn thành một hệ sinh thái đồ sộ 384 slots kết hợp FPS 30 súng thật và văn hóa Ngô Gia. Tuy nhiên, "
        "thiếu bảng xếp hạng phân bậc rõ ràng và thiếu hệ thống trang bị cá nhân sau khi bỏ Tier 1–40 là hai khoảng trống lớn sẽ được lấp đầy trọn vẹn ở Chương 9 (Beta 0.9.0)."
    )

    if tune.extra_level >= 1:
        b.h1("8.9. Phụ lục Đặc tả A: Thống kê Chi tiết Kho Súng 30 Khẩu Gunsmith (Beta 0.0.19)")
        b.table(
            ["Phân lớp Súng", "Số lượng", "Cơ chế Bắn & Sát thương Đặc thù", "Ví dụ Tiêu biểu"],
            [
                ["Assault Rifles (AR)", "10 khẩu", "Bắn tự động liên thanh khi giữ LMB; giật xoay theo chuỗi", "M4A1 SOPMOD II, AK-47, HK416D, SIG MCX, AS Val"],
                ["Battle & Marksman (BR/DMR)", "8 khẩu", "Bán tự động sát thương cao, xuyên giáp tốt cự ly trung-xa", "SCAR-H Mk17, Mk14 EBR, M110 SASS, SVD Dragunov"],
                ["Bolt & Anti-Materiel (SR)", "12 khẩu", "Kéo khóa nòng chậm, cực chính xác 300m; .50 BMG nổ lan", "Kar98k, AWM .338, CheyTac M200, Barrett M82A1"],
            ],
            [4.0, 2.0, 5.6, 5.2],
        )

    if tune.extra_level >= 2:
        b.h1("8.10. Phụ lục Đặc tả B: Danh sách Bộ 9 Kỹ năng Tiêu chuẩn Làng Ngô Gia (kWuRoster)")
        b.table(
            ["Loại Kỹ năng", "Thứ tự", "Hiệu ứng & Thông số Cốt lõi"],
            [
                ["Chủ động (Active 1–5)", "Skill 1: AoE Sweep", "Đánh lan toàn bộ cụm địch đứng gần phía trước"],
                ["Chủ động (Active 1–5)", "Skill 2: Signature CC", "Đẩy lùi / Choáng phá thế tấn công của Cương thi"],
                ["Chủ động (Active 1–5)", "Skill 3: 8% Self-Mend", "Tự phục hồi 8% HP tối đa để trụ vững khi đi đơn độc"],
                ["Chủ động (Active 1–5)", "Skill 4: 85%-Pierce Sunder", "Đòn xuyên 85% Giáp đánh thẳng vào máu Juggernaut/Boss"],
                ["Chủ động (Active 1–5)", "Skill 5: Domain Slow Nova", "Tạo vùng khí công làm chậm mọi quái xung quanh"],
                ["Nội tại (Passive 1–4)", "P1..P4", "16–28% DR + 70% Kháng nổ | 18–34% Phản đòn | Miễn stun + 0.8%/s | -Giáp & +DMG Boss"],
            ],
            [3.6, 4.0, 9.2],
        )

    if tune.extra_level >= 3:
        b.h1("8.11. Phụ lục Đặc tả C: Phân tích Cơ học Bạo loạn Thuế >= 100.000 Gold (Anti-Hyperinflation)")
        b.p(
            "Hàm spawnCitadelTaxRebellion() không chỉ là một quả trứng phục sinh (Easter Egg) hài hước mà đóng vai trò cơ chế tự vệ triết lý thiết kế: nó nhắc nhở rằng "
            "khi quân đội Hoàng gia thu vơ vét tới hơn 100.000 vàng chỉ để gọi một cá thể đánh thuê, tầng lớp dân chúng bên trong thành phố Đô thị Tây sẽ cạn kiệt nguồn sống "
            "và quay ngược giáo mác lật đổ bức tường thành mà quân đội đang cố thủ."
        )

    if tune.extra_level >= 4:
        b.h1("8.12. Phụ lục Đặc tả D: Tách biệt Luồng Thưởng Màn (Soldiers) và Cửa hàng (Shop)")
        b.p(
            "Việc tách rời 50 Shop Troops khỏi danh sách Soldiers mở khóa theo màn (1-1 -> 12-19) giúp thanh bài trên HUD không còn trở thành một danh sách hỗn loạn dài hàng trăm ô. "
            "Tab bộ lọc SHOP mới kết hợp phân trang Codex cho phép người chơi tra cứu chính xác xem một đơn vị là chiến lợi phẩm Campaign hay hợp đồng tuyển ngoài."
        )

    if tune.extra_level >= 5:
        b.h1("8.13. Phụ lục Đặc tả E: Danh sách 10 Màn Thưởng Nữ Tướng Kép Acts III–V")
        b.p(
            "Mười cột mốc Dual-Female Unlocks tại 3-1, 3-3, 3-7, 3-12, 4-2, 4-7, 4-14, 5-2, 5-7 và 5-14 giới thiệu 10 nhân vật nữ trải dài từ FemaleFlameMaiden tới FemaleDawnValkyrie, "
            "tạo tiền đề về mặt cấu trúc mô hình nữ để đến Beta 0.10.0 mở rộng tiếp thành 20 Nữ Tướng Màn Phụ Acts 6–7 (19 Support + 1 Economy)."
        )

    if tune.extra_level >= 6:
        b.h1("8.14. Phụ lục Đặc tả F: Kết nối Tiến hóa Từ Beta 0.8.0 sang Beta 0.9.0")
        b.p(
            "Khi kho quân số đã chạm mốc gần 400 đơn vị ở Beta 0.8.0, người chơi đối mặt với câu hỏi cấp thiết: làm sao biết ai mạnh ai yếu theo từng giai đoạn, và làm sao "
            "nâng cấp chuyên sâu từng người lính thay vì hệ Tier 1–40 đã xóa? Chương 9 (Beta 0.9.0) trả lời trọn vẹn bằng Bảng Xếp hạng D–SSS, Shop PvZ, Hệ thống Đồ 6 món có Khóa Vũ khí "
            "và Xưởng 3 Kỹ năng Phi tuyến Kuro/HoYoverse."
        )

    b.end_chapter(8, "Kết thúc Chương 8 — Thẩm định toàn diện Beta 0.8.0 (hợp nhất 0.0.19 – 0.0.20)")
