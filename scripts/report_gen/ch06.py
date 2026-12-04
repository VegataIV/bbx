# -*- coding: utf-8 -*-
"""Chương 6: BETA 0.6.0 (Hợp nhất Beta 0.0.15 – 0.0.16) — Chuyên khảo 24 trang."""


def build_chapter_06(b, tune):
    b.start_chapter(
        6,
        "CHƯƠNG 6  |  HỢP NHẤT BETA 0.0.15 – 0.0.16",
        "BETA 0.6.0 — TƯỚNG ĐIỀU KHIỂN WASD, 5 CẤP ĐỘ KHÓ & ĐẠI ĐIỂN LIBER ROYALIS",
        "Tướng Act V điều khiển WASD & Kỹ năng [1][2][3], Xóa bỏ Powercreep Tier 1–40, 8 Chuyên gia & Mốc Shop x-5/20, 5 Độ khó (Normal..Ultimate) + Huy chương Mastery, 30 Undead mới + Kỵ sĩ Không đầu, Chống đi xuống nước, 120 Skin Vũ khí + 9 VFX và Sách mở Liber Royalis.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.6.0 (HỢP NHẤT BETA 0.0.15 & BETA 0.0.16)",
        [
            "• Chủ động Điều khiển Anh hùng (Beta 0.0.15): Cho phép người chơi điều khiển trực tiếp 1 Tướng/trận (~50.000 HP) bằng phím W/A/S/D cùng 3 kỹ năng chủ động [1][2][3], mở đầu bằng Nữ hoàng Huyền Vũ cải tà quy chính khoác áo lụa Ngà–Lam Ngọc (Ivory-Sapphire) tại 5-1.",
            "• Tẩy sạch Powercreep Cũ & Tái cấu trúc Cửa hàng: Gỡ bỏ hoàn toàn thang nâng cấp Vũ khí/Áo giáp Tier 1–40 tuyến tính cũ (MTD6); chuyển các mốc x-5/10/15/20 thành phần thưởng Shop Milestone kết hợp 8 Lính Chuyên gia mới.",
            "• Quy mô Endgame & Thẩm mỹ Đỉnh cao (Beta 0.0.16): Bổ sung 5 cấp Độ khó (tới Ultimate 6.0x DMG) kèm Huy chương Mastery, 30 Undead mới + 15 Elites + 3 Heavy Juggernauts (2.000 Armor), Vật lý cấm đi xuống hào nước, Phim cắt cảnh 2.39:1, 120 Skin Vũ khí + 9 VFX Aura (MTDA) và Sách mở 6 chương Liber Royalis.",
        ],
        theme="gold",
    )

    b.h1("6.1. Cuộc Lột xác Gameplay: Tướng Act V Điều khiển WASD & Huyền Vũ Quy Hàng (Beta 0.0.15)")
    b.p(
        "Bước chuyển mình quan trọng nhất về trải nghiệm tay cầm/bàn phím trong Beta 0.6.0 là sự ra đời của hệ thống Tướng Chủ lực (Playable Allied Generals) tại Act V. "
        "Sau khi đánh bại Nữ hoàng Huyền Vũ ở cuối Act IV, màn mở màn Act V (Stage 5-1) chính thức chiêu mộ bà về phe Nhân loại: bà trút bỏ hồng bào tà ác để khoác lên "
        "bộ lụa Hoàng gia Trắng Ngà – Lam Ngọc (Ivory-White & Royal Sapphire) với áo choàng xanh biếc, hào quang Liên Hoa và Thái Cực đồ lam sắc (drawZombieQueen với isAllied=true). "
        "Tiếp bước bà là các Tướng huyền thoại Sir Galahad, Lady Zephyr, Captain Lyra, Grim Ironbeard và High Commander Lord Dave."
    )
    b.p(
        "Để tránh tình trạng spam toàn tướng làm mất vai trò lính thường, hệ thống giới hạn tối đa đúng 1 Tướng xuất trận tại cùng một thời điểm (~50.000 HP). Người chơi "
        "trực tiếp điều hướng Tướng qua phím W (lên/Bắc -Z), S (xuống/Nam +Z), D (tiến công +X) và A (rút lui vào bên trong Tường thành x <= CASTLE_WALL_X + 20 để kích hoạt "
        "Sanctuary Regen hồi 3% Max HP mỗi giây), kết hợp bộ phím [1][2][3] kích hoạt 3 kỹ năng chỉ huy chủ động cùng hai nút chiến thuật [RALLY ARMY] và [CHARGE EAST]. "
        "Cơ chế điều hướng bản đồ được tách rạch ròi sang phím mũi tên và chuột để không bao giờ giẫm chân lên WASD của Tướng."
    )

    b.h1("6.2. Xóa bỏ Hoàn toàn Powercreep Tier 1–40 & 8 Lính Chuyên gia Mới")
    b.p(
        "Một quyết định cân bằng dũng cảm của Beta 0.0.15 là tuyên bố xóa bỏ hoàn toàn hệ thống nâng cấp Vũ khí, Áo giáp và Cấp bậc Tier 1–40 tích lũy từ Beta 0.1.0 "
        "(chuyển sang định dạng save mới MTD6). Trong mô hình cũ, chỉ số tăng phi mã theo O(T^2) khiến người chơi nâng max đồ có thể đánh thắng bằng bất kỳ quân nào mà không cần "
        "hiểu tính khắc chế. Khi cắt bỏ thang nhân vô lý này, Cửa hàng đổi mới thành Citadel Exchange & Generals Hall gọn gàng, trả lại giá trị cốt lõi cho chiến thuật phối hợp binh chủng."
    )
    b.p(
        "Lấp vào chỗ trống đó là 8 Lính Chuyên gia (Specialist Defenders) mang bản sắc khắc chế rõ rệt, trong khi các màn mốc chẵn bội số 5 (x-5, x-10, x-15, x-20) không thưởng lính "
        "mà tặng thẳng Vật phẩm Boutique vào kho g_skins:"
    )
    b.table(
        ["Lính Chuyên gia (Beta 0.0.15)", "Cơ chế Khắc chế / Chỉ số Đặc biệt", "Vai trò Trong Đội hình Chuẩn"],
        [
            ["Royal Arbalestier", "Xuyên giáp 65% Armor Pierce bằng nỏ thép nặng", "Đục thủng giáp Juggernaut & Heavy Knight địch"],
            ["Citadel Halberdier", "Gây +60% sát thương cộng thêm lên Kỵ binh & Boss", "Chặn mũi Dread Nightmare Knight & Mini-Boss"],
            ["Tempest Storm-Mage", "Bắn Sét dây chuyền đa mục tiêu kèm hiệu ứng Choáng", "Ngắt nhịp di chuyển của cụm Skeleton Archer/Thrall"],
            ["Iron Shieldbreaker", "Búa chiến phá hủy giáp đối phương kèm hất lùi", "Mở đường cho bộ binh đánh tay thường gây sát thương"],
            ["Dawn Sun Cleric", "+80% sát thương đặc hiệu lên Undead/Vampire + Hồi máu", "Khắc tinh số 1 của Đế chế Ma cà rồng Act V"],
            ["Repeater Ballista", "Cỗ máy bắn nỏ công thành xuyên 75% Armor tầm rất xa", "Bắn tỉa trụ tuyến hậu phương phe địch"],
            ["Sentinel Thorn Warden", "Phản lại 35% sát thương cận chiến (Melee Reflect)", "Đứng mũi hứng đòn từ những con quái đánh nhanh"],
            ["Winged Valkyrie", "Đơn vị Không chiến cầm kích quét AoE + Tự hồi máu", "Áp chế trên không & tiêu diệt lính đánh xa dưới đất"],
        ],
        [4.0, 6.4, 6.4],
    )

    b.h1("6.3. Hệ 5 Cấp Độ Khó Chiến thuật (Normal..Ultimate) & Huy chương Mastery (Beta 0.0.16)")
    b.p(
        "Để phục vụ cả người chơi phổ thông lẫn những cao thủ thích thử thách cực hạn, Beta 0.0.16 chuyển bảng chọn Độ khó (GameDifficulty) vào trực tiếp giao diện "
        "Campaign và Endless với 5 cấp bậc phân tầng rõ rệt trong GetDifficultyConfig (Common.hpp): Normal, Hard (1.2x HP / 1.8x DMG / 1.35x quân), Very Hard "
        "(1.5x HP / 2.7x DMG / 1.75x quân + Cursed Ground), Nightmare (2.1x HP / 4.0x DMG / 2.25x quân + Fear/Toxic) và Ultimate (2.5x HP / 6.0x DMG / 2.85x quân + P1 Meteors)."
    )
    b.p(
        "Điểm thiết kế cực kỳ thông minh nằm ở cơ chế Thưởng Kỹ năng Vinh danh (Permanent Unit & Miner Mastery): chuyển độ khó chỉ đặt lại tiến độ bản đồ về 1-1 trên cấp "
        "độ khó đó chứ không khóa mất quân đã mở; mỗi khi hoàn thành một màn ở độ khó cao, đơn vị thưởng của màn đó (cùng Thợ mỏ +20% tốc độ đào) nhận cộng dồn vĩnh viễn "
        "Huy chương Mastery áp dụng xuyên mọi chế độ: Hard (+10% ATK), Very Hard (-15% Cost triển khai), Nightmare (+25% HP) và Ultimate (+45% Attack Speed)."
    )

    b.table(
        ["Cấp Độ Khó", "Vàng Đầu trận", "Hệ số HP / DMG Quái", "Mật độ & Tốc độ Quái", "Thưởng Mastery Độc quyền Khi Qua Màn"],
        [
            ["Normal (Mặc định)", "1.000G -> 2.500G", "1.0x HP | 1.0x DMG", "1.00x Quân | 1.00x Speed", "Mở khóa đơn vị gốc theo tiến độ màn"],
            ["Hard", "600 Gold", "1.2x HP | 1.8x DMG", "1.35x Quân | 1.12x Speed", "Mastery Tier 1: +10% ATK vĩnh viễn (+1.25x CR)"],
            ["Very Hard", "420 Gold", "1.5x HP | 2.7x DMG", "1.75x Quân | 1.22x Speed", "Mastery Tier 2: -15% Giá Gold thả quân (+1.6x CR)"],
            ["Nightmare", "280 Gold", "2.1x HP | 4.0x DMG", "2.25x Quân | 1.34x Speed", "Mastery Tier 3: +25% Max HP vĩnh viễn (+2.1x CR)"],
            ["Ultimate", "180 Gold", "2.5x HP | 6.0x DMG", "2.85x Quân | 1.48x Speed", "Mastery Tier 4: +45% Attack Speed (+3.0x CR)"],
        ],
        [3.2, 2.8, 3.2, 3.6, 4.0],
    )

    b.h1("6.4. Bùng nổ Thực thể Địch: 30 Undead Mới, Kỵ sĩ Không đầu, 15 Elites & 3 Juggernauts")
    b.p(
        "Nhịp độ chiến dịch qua 5 Acts được thiết lập lại với tổng số wave tăng theo cấp số hợp lý (Act I = 10, Act II = 20, Act III = 28, Act IV = 84 -> 40 Elite waves, "
        "Act V = 28 -> 20 waves). Đồng thời, kho kẻ thù mở rộng thêm 30 chủng loại Undead mới từ UndeadRisenMilitia, PlagueRat, BansheeWailer tới StoneGargoyle và BoneDragonet, "
        "nổi bật nhất là Kỵ sĩ Không đầu (UndeadHeadlessHorseman — 2.600 HP, 190 Armor, 145 DMG, tốc độ lao 48.0u, chém lan 46u kèm thiêu đốt Hellfire, phá giáp và kháng nổ)."
    )
    b.p(
        "Bên cạnh đó, sau khi vượt qua Stage 1-10 (từ 1-11+), 15 biến thể Elite Undead xuất hiện; từ Act II (2-1+) trở đi, toàn bộ Undead thường thăng cấp thành "
        "Quân Tinh nhuệ tốc độ cao có vòng hào quang chạy dưới chân cùng 3 gã khổng lồ siêu giáp non-boss (5.000 HP / 2.000 Armor: IroncladColossus, DreadBastion, "
        "AbyssalBulwark) xuất hiện theo định mức 3–4 con/màn ở Act 2, 10 con ở Act 3 và 16–25 con ở Act 4. Lỗi 'bức tường vô hình' ở góc Đông bản đồ khiến cung thủ địch "
        "đứng bắn từ ngoài biên cũng bị xóa bỏ khi đồng bộ tọa độ getEnemySpawnX() vào vùng đi được của kỵ binh ta."
    )

    b.h1("6.5. Vật lý Cấm Đi xuống Nước (No-Water-Walk), Cổng Mở Thành Tây & Thanh Tốc độ 5.0x")
    b.p(
        "Một bản vá vật lý địa hình cực kỳ công phu trong Beta 0.0.16 hoàn thiện bản đồ hai chiều Tây–Đông: các cánh cửa gỗ cổng thành ở Models.hpp (drawWallWithGateGaps) "
        "được mở toang thực sự cùng cầu nâng hào nước rộng 56u; đồng thời loại bỏ bức tường chặn nhân tạo ở CASTLE_WALL_X, cho phép Tướng WASD, lính và camera tự do tuần tra "
        "vào tận khu phố Thành Tây tới CITY_MIN_X = -892. Hàm kiểm tra địa hình isBlockedByTerrain, snapToDryLand và getBridgeAwareTarget ép 100% bộ binh, thợ mỏ, quái vật "
        "và hiệu ứng hất lùi chỉ di chuyển trên nền đất khô, cầu gỗ sồi và tránh quanh hồ đài phun nước hay Cung điện/Nhà thờ mà tuyệt đối không bao giờ lội xuống mặt nước hào thành."
    )
    b.p(
        "Ở góc giao diện trận đấu, nút đổi tốc độ thô sơ cũ nhường chỗ cho thanh trượt Battle Speed Slider từ 0.5x đến 5.0x (bước nhảy 0.1x), được hậu thuẫn bằng vòng lặp "
        "sub-stepping vật lý cố định giúp đạn đạo và va chạm không bị sai lệch ở tốc độ x5. Cùng với đó, lỗi Defenders đứng kẹt sau lưng đồng đội hoặc ở quảng trường đá cuội "
        "được sửa bằng thuật toán luồn lách đồng đội chủ động (proactive peer-flanking steering) và đường cong sin() chuyển tư thế mềm cho computeBipedalPose."
    )

    b.h1("6.6. Phim Cắt cảnh Điện ảnh 2.39:1, Nâng cấp Bản đồ 3D & Cung thủ Có Khớp Tường thành")
    b.p(
        "StoryDialogue.hpp bước lên một đẳng cấp mới khi chuyển sang khuôn hình điện ảnh widescreen 2.39:1 với hai dải đen letterbox trên dưới, đa dạng góc máy quay "
        "(crane establishing pan toàn cảnh, cận cảnh qua vai anh hùng, góc thấp ngẩng nhìn Boss, quỹ đạo tiến cận kết cảnh và rung lắc khi va chạm), nhân vật đi bộ từ "
        "cánh gà bước vào cảnh quay cùng 4 phim trường 3D theo từng Act (tường thành rực đuốc, vầng Thái Cực Ngọc Lục Bảo xoay, Trăng Máu dâng cao) và thanh tua Auto-Play [A]."
    )
    b.p(
        "Trong thế giới 3D, toàn bộ kiến trúc thành trì (đế đá vát bậc, hào nước cầu kéo có cột đèn, Đại lộ đa sắc, Nhà thờ có cửa sổ hoa hồng và cột chống bay, "
        "Cối xay gió có bao tải bột) được nâng chi tiết rõ rệt; đặc biệt 5–9 Cung thủ đứng trên tường thành (drawRampartArchers) được gắn khớp chân tách trụ, giáp brigandine, "
        "áo choàng bay phất phới, khiên gỗ sồi pavise che mặt tường và cây cung có dây cung đàn hồi kéo bằng GL_LINE_STRIP."
    )

    b.h1("6.7. 120 Skin Vũ khí Điêu khắc, 9 VFX Aura (MTDA) & Đại điển Mở 6 Chương Liber Royalis")
    b.p(
        "SkinManager.hpp thực hiện đợt nâng cấp mỹ phẩm đồ sộ nhất: phân chia vũ khí của mọi binh chủng thành 6 Nhóm Độc lập (Sword & Blade, Hammer & Axe, Spear & Lance, "
        "Bow & Crossbow, Staff & Orb, Shield & Aegis) với đúng 20 skin điêu khắc riêng cho mỗi nhóm — tổng cộng 120 Skin Vũ khí 3D (drawStyledSword..drawStyledShield), "
        "trang bị độc lập từng nhóm và lưu trong mặt nạ 192-bit chuẩn Save MTDA. Phối hợp cùng 9 phong cách hiệu ứng phát sáng phần cứng setEmissive / drawSkinVfxAura "
        "(Clean, SolarFire, GlacialFrost, ShadowVoid, StormLightning, HolyRadiant, BloodDragon, EmeraldNature, AstralPrism), mỗi thanh kiếm hay ngọn giáo tỏa ra vòng lửa, "
        "tinh thể băng, tia sét 3D hay con quay tinh tú sống động ngay trên tay binh lính ngoài chiến trường."
    )
    b.p(
        "Cuối cùng, TomeOfLore.hpp được thiết kế lại hoàn toàn thành cuốn Đại điển Bìa da Khóa đồng lật trang 2 mặt (Illuminated Open Book — Liber Royalis) với mép giấy "
        "xếp tầng, gáy sách khâu chỉ, 6 thẻ chương lụa (I. Soldiers 65+, II. Generals 6, III. Shop & x-5/20, IV. Undead 69+, V. Vampires 5+, VI. Bosses 9), nút lật trang "
        "< PREV / NEXT >, chữ cái đầu chương phóng to Drop-cap, huy hiệu Mastery theo độ khó và đồng bộ tức thời mọi tạo vật mốc x-5/10/15/20 vào cả Shop lẫn Codex."
    )

    b.table(
        ["6 Chương Đại điển Liber Royalis", "Phạm vi Thực thể Bao phủ (Beta 0.6.0)", "Tính năng Trình diễn 3D", "Đồng bộ Hệ thống"],
        [
            ["I. Soldiers", "Toàn bộ ~65 Lính thường, Chuyên gia, Pháo & Tướng mở màn", "3D xoay, zoom 0.5–3.2x, thẻ lọc vai trò", "Đồng bộ [LOCK] và Huy hiệu Mastery"],
            ["II. Generals", "6 Tướng Act V (Xuan Yu, Galahad, Zephyr, Lyra, Grim, Dave)", "Hiển thị đầy đủ 3 kỹ năng [1][2][3] & ~50k HP", "Cho phép ngắm trang phục Lam–Ngà mới"],
            ["III. Shop & x-5/20", "20 Vật phẩm/Kỳ quan mốc x-5/10/15/20 + Không quân/Support", "Đồng bộ 2 chiều với tab x-5/20 Boutique", "Xóa hoàn toàn sự lệch pha giữa Shop & Codex"],
            ["IV. Undead", "39 Xác sống gốc + 30 Undead mới (gồm Headless Horseman)", "Phân nhóm Infantry, Ranged/Magic, Heavy/Air", "Cung cấp chỉ số giúp chuẩn bị đội hình"],
            ["V. Vampires", "5–6 Dòng máu Ma cà rồng Act V + thông số Lifesteal", "Hiển thị chi tiết Bá tước hút máu & Kỵ sĩ", "Mở rộng tiếp lên 85 mục ở Beta 0.8.0"],
            ["VI. Bosses", "4 Chúa tể Act (Malakor, Vaelgor, Xuan Yu, Vladrik) + 5 Calamity", "Bản đồ chỉ số pha và chiêu thức hủy diệt", "Giúp người chơi nghiên cứu TTR trước khi đánh"],
        ],
        [3.2, 5.2, 4.4, 4.0],
    )

    b.h1("6.8. Phân tích Hiệu năng & Cân bằng Độ khó Cực hạn (Nightmare / Ultimate)")
    b.p(
        "Việc đưa vào hệ số khuếch đại Ultimate (2.5x HP, 6.0x Damage, 2.85x Số lượng quái, 1.48x Tốc độ chạy, chỉ 180 Gold khởi đầu và giảm 42% chu kỳ thả đòn Boss) "
        "tạo ra một bài toán tối ưu hóa nghiệt ngã cho người chơi, buộc phải kết hợp nhuần nhuyễn micro Tướng WASD, lách cổng thành né nước và khai thác các Huy chương "
        "Mastery (-15% Cost, +45% ASPD) cày được từ độ khó thấp hơn. Đồng thời, trên góc nhìn hiệu năng, 15 Elites + 2.85x Horde ở Act IV khiến tổng thực thể trên màn "
        "thường xuyên chạm ngưỡng 160–250, báo hiệu nhu cầu cấp thiết phải thay Boids O(N^2) sang O(N) Spatial Grid ở ngay phiên bản Beta 0.7.0."
    )

    b.h1("6.9. Ma trận Rủi ro FMEA & Điểm Cần Chỉnh sửa Sau Beta 0.6.0")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi / Giới hạn", "Nguyên nhân Gốc", "RPN", "Phiên bản Khắc phục"],
        [
            ["FMEA-6.01", "Hành lang bản đồ 880x680 & Cầu 56u hơi chật với đội hình 2.85x", "Độ rộng cầu 56u dễ dồn ùn kỵ binh + thợ mỏ chung đường", "225 (Cao)", "Beta 0.7.0 (Mở rộng 1300/1520 + Cầu 136u + Gear-Lift)"],
            ["FMEA-6.02", "Vòng lặp Boids O(N^2) tụt FPS tại 2.85x Horde Ultimate", "Chưa chuyển sang Spatial Hash Grid O(N)", "256 (Cao)", "Beta 0.7.0 (58x26 Grid O(N) + Batched Particles)"],
            ["FMEA-6.03", "Thanh PlaySoundA âm thanh bị cắt tiếng khi giao tranh đông", "Chưa có bộ trộn WaveOut đa kênh 44.1 kHz", "192 (TB)", "Beta 0.7.0 (44.1 kHz Polyphonic Mixer + stopAllSfx)"],
            ["FMEA-6.04", "Chưa có hình ảnh đại diện (3D Bust Avatar) thu nhỏ trên thẻ bài", "Nút Bottom Deck mới dùng icon chữ/ký hiệu phẳng", "130 (Thấp)", "Beta 0.7.0 & 0.9.0 (Baked 64x64 3D Bust Avatars)"],
            ["FMEA-6.05", "Thước đo 35u cầu nâng & Gold CR gây lạm phát shop sớm", "Chưa tách Silver Coins cho Shop vs Gold trong trận", "170 (TB)", "Beta 0.7.0 (Everyday COINS & Strict Stage Unlocks)"],
        ],
        [2.0, 4.6, 4.6, 1.8, 3.8],
    )

    b.p(
        "Chương 6 đánh dấu bước chuyển từ một game thủ thành chỉ huy gián tiếp sang trải nghiệm hành động-chiến thuật lai với hệ thống Tướng lái WASD, Xóa bỏ Powercreep Tier 1–40, "
        "5 Cấp Độ khó + Huy chương Mastery, 120 Skin Vũ khí có hào quang thật và Đại điển Liber Royalis."
    )

    b.h1("6.9B. Cơ chế Tướng Điều khiển Trực tiếp WASD & Tuyển mộ Huyền Vũ Áo Trắng-Lam Ngọc")
    b.p(
        "Tại Beta 0.6.0, người chơi lần đầu tiên có thể trực tiếp nhập vai một Đại Tướng (~50.000 HP, giới hạn tối đa 1 Tướng hiện diện trên sân) điều khiển tự do theo "
        "bốn hướng W/A/S/D trên toàn bản đồ, kích hoạt bộ 3 kỹ năng chủ động qua các phím số [1], [2], [3] và chủ động lùi vào bên trong Thành Nội Tây để kích hoạt hào quang "
        "Thánh điện hồi phục tốc độ cao 3% Max HP mỗi giây."
    )
    b.table(
        ["Vị Tướng Lãnh đạo (General Roster)", "Ngoại hình & Phe Gốc", "Vai trò Chiến thuật & Phong cách Kỹ năng [1][2][3]", "Mốc Mở khóa Chuẩn"],
        [
            ["Empress Xuan Yu (Cải tà Quy chính)", "Áo Đạo giáo Trắng Ngà - Lam Ngọc (Ivory-Sapphire)", "Kiểm soát Thái Cực, bắn tia khí công & hồi phục vùng rộng", "Vượt Stage 4-20 / Bắt đầu Act V (5-1)"],
            ["Sir Galahad (Paladin Marshal)", "Giáp Thánh Hiệp sĩ Hoàng gia & Trọng kiếm", "Xung kích hất văng, dựng khiên bất khuất bảo vệ bộ binh", "Tiến trình Act V (tinh chỉnh tại 0.7.0)"],
            ["Lady Zephyr (Arcane Ranger)", "Cung thủ Tinh linh / Tốc độ cao", "Mưa tên xuyên giáp, lướt lui giữ khoảng cách thả diều", "Tiến trình Act V"],
            ["Captain Lyra (Valkyrie Vanguard)", "Nữ chiến binh Cánh sắt & Thương dài", "Đâm xuyên đội hình, hào quang tăng tốc đánh xung quanh", "Tiến trình Act V"],
            ["High Commander Dave / Grim Ironbeard", "Chỉ huy Thiết giáp & Búa tạ Dwarf", "Đập đất gây choáng diện rộng & tăng giáp cực đại", "Mở khóa chuỗi Tướng Act V"],
        ],
        [4.0, 3.8, 5.4, 3.6],
    )
    b.p(
        "Về mặt nghệ thuật kể chuyện (narrative design), việc chuyển đổi phục trang của Nữ hoàng Huyền Vũ từ sắc Đen-Đỏ Đạo giáo tà thuật sang bộ trường bào Trắng Ngà – Lam Ngọc "
        "(Ivory-Sapphire Kingdom robes) cùng 8 Lính Chuyên gia mới (Arbalestier, Halberdier, TempestMage, Shieldbreaker, SunCleric, Ballista, SentinelWarden, Valkyrie) "
        "tạo nên một tập hợp phản công hoàn hảo trước đội quân Ma cà rồng Act V."
    )

    b.h1("6.9C. Cuộc Thanh lọc Powercreep: Gỡ bỏ Hoàn toàn Thang Trang bị Tier 1–40 (MTD6)")
    b.p(
        "Từ Beta 0.1.0 đến 0.5.0, hệ thống trang bị Tier 1–40 cũ hoạt động theo phép nhân chỉ số tuyến tính/lũy thừa thô thiển khiến một Knight mang đồ Tier 30–40 "
        "có thể một chém bay hàng trăm quái mà không cần bất kỳ phối hợp chiến thuật hay khắc chế nào. Beta 0.0.15 mạnh tay thực hiện ca phẫu thuật xóa bỏ hoàn toàn "
        "hệ Tier 1–40 dưới chuẩn lưu trữ MTD6, trả sức mạnh về đúng bản chất khắc chế vai trò:"
    )
    b.bullet(
        "Khắc chế Giáp Nặng (Anti-Armor)",
        "Chỉ Royal Arbalestier (xuyên 65% giáp) và Iron Shieldbreaker mới xử lý hiệu quả 3 gã khổng lồ Heavy Armor Juggernauts (5.000 HP / 2.000 Armor).",
    )
    b.bullet(
        "Khắc chế Ma cà rồng & Khống chế Đám đông",
        "Dawn Sun Cleric (+80% sát thương trước Vampire) và Tempest Mage (sét lan gây choáng) trở thành lựa chọn bắt buộc thay vì spam bừa một loại lính Tier 40.",
    )

    b.h1("6.9D. Hệ thống 5 Cấp Độ khó & Phần thưởng Huy chương Tinh thông Vĩnh viễn (Mastery Medals)")
    b.p(
        "Khi xóa bỏ sức mạnh ảo của Tier 1–40, trò chơi bổ sung động lực cày cuốc bền vững mới cho 100 màn Campaign thông qua 5 cấp Độ khó từ Normal tới Ultimate. "
        "Mỗi khi hoàn thành một màn ở độ khó cao hơn, mọi loại quân tham gia đều nhận được các cột mốc Huy chương Tinh thông (Mastery Medals) cộng dồn vĩnh viễn "
        "vào chỉ số gốc và giảm giá triệu hồi trên sân:"
    )
    b.table(
        ["Cấp Độ khó (GameDifficulty)", "Hệ số HP Địch", "Hệ số DMG Địch", "Hệ số Số lượng (Horde)", "Thưởng Mastery Vĩnh viễn Khi Chinh phục"],
        [
            ["1. Normal (Chuẩn)", "1.0x", "1.0x", "1.00x", "Mở khóa đường tiến độ chuẩn & học cơ chế từng Act"],
            ["2. Hard (Khó)", "1.2x", "1.8x", "1.00x+", "+10% Sát thương tấn công (ATK) vĩnh viễn cho đơn vị"],
            ["3. Very Hard (Rất Khó)", "1.5x", "2.7x", "Mở rộng đàn", "-15% Giá triệu hồi Gold trong trận (Deploy Cost)"],
            ["4. Nightmare (Ác Mộng)", "2.1x", "4.0x", "Tăng mật độ Elite", "+25% Máu tối đa (Max HP) vĩnh viễn"],
            ["5. Ultimate (Tối Thượng)", "2.5x", "6.0x", "2.85x Horde", "+45% Tốc độ Đánh (Attack Speed) & +20% Miner Gather Speed"],
        ],
        [3.4, 2.2, 2.2, 3.0, 6.0],
    )

    b.h1("6.9E. Tuyến Đường Bộ Khô Tuyệt đối (No-Water-Walk) & Mở rộng Hành quân Về Thành Tây")
    b.p(
        "Trong quá trình tích hợp lệnh kéo quân rút lui và Tướng lái WASD tự do di chuyển về Thành Nội Tây hồi máu, một lỗi vật lý từng xảy ra là quân lính đi đường chim bay "
        "bước thẳng lên mặt nước con hào bảo vệ quanh thành. Beta 0.0.16 bổ sung bộ đôi hàm bảo vệ không gian trong GameManager.hpp: snapToDryLand() và getBridgeAwareTarget()."
    )
    b.code_block(
        "Thuật toán Điều hướng Hai Miền Tránh Hào Nước (GameManager.hpp)",
        [
            "Vec3 getBridgeAwareTarget(const Vec3& curPos, const Vec3& finalDest) {",
            "    bool curInWestCity  = (curPos.x < MOAT_WEST_X);",
            "    bool destInWestCity = (finalDest.x < MOAT_WEST_X);",
            "    if (curInWestCity != destInWestCity) {",
            "        // Bắt buộc dẫn quân qua tâm cầu gỗ sồi gần nhất (Z=0 ở Act I; Z=±120 ở Act II+)",
            "        float bridgeZ = selectNearestGateZ(curPos.z, finalDest.z);",
            "        return Vec3(GATEHOUSE_CENTER_X, 0.0f, bridgeZ);",
            "    }",
            "    return snapToDryLand(finalDest); // Kẹp tọa độ ra khỏi dải nước hào",
            "}",
        ],
    )

    b.h1("6.9F. Hệ thống 120 Skin Vũ khí (6 Nhóm x 20 Mẫu), 9 VFX Hào quang & Lưu trữ MTDA")
    b.p(
        "SkinManager.hpp và SkinShop.hpp trong Beta 0.6.0 đạt tới quy mô showroom đồ sộ với 120 mẫu vũ khí 3D điêu khắc riêng biệt chia đều cho 6 nhóm (Sword & Blade, "
        "Hammer & Axe, Spear & Lance, Bow & Xbow, Staff & Orb, Shield & Aegis), xếp hạng qua 4 bậc hiếm (Common -> Legendary) kèm 9 hiệu ứng hào quang hạt phát sáng "
        "trực tiếp trên lưỡi vũ khí ngoài chiến trường thông qua hàm drawSkinVfxAura (từ tia lửa rực, ánh băng, sấm sét tới tinh vân tím). "
        "Để lưu trữ an toàn 120 skin cộng đồ mặc định, tệp save nâng lên chuẩn MTDA (0x4D544441) dùng mảng 3 thanh ghi 64-bit uint64_t fullSkinOwned[3] (192 bit độc lập)."
    )

    b.h1("6.9G. Đại điển Hoàng gia Liber Royalis (6 Chương Bách khoa) & Màn ảnh Rộng 2.39:1")
    b.p(
        "Thay thế danh sách tra cứu đơn sơ ban đầu, TomeOfLore.hpp mở ra dạng sách cổ hai trang lật mượt (Illuminated Open Book) mang tên Liber Royalis gồm 6 chương lớn: "
        "History of the Realm, Kingdom Armory, Aerial Forces, Undead Menace, Battle Tactics và War Chronicles. Cùng lúc đó, tính năng StoryDialogue.hpp được nâng tầm điện ảnh "
        "với hai thanh đen tỷ lệ rạp chiếu phim 2.39:1, các góc máy quay trượt cần cẩu (crane shots) và qua vai (over-the-shoulder), sân khấu Thái Cực Ngọc Lục Bảo (Taiji Jade Rift) "
        "cũng như sân khấu Huyết Nguyệt (Blood Moon Arena)."
    )

    b.h1("6.9H. Hồ sơ Chi tiết 8 Chuyên gia Chiến thuật Mới (Specialist Roster 0.0.15)")
    b.p(
        "Để lấp đầy khoảng trống sức mạnh sau khi gỡ bỏ hoàn toàn thang trang bị Tier 1–40 (MTD6), Beta 0.6.0 bổ sung 8 đơn vị chuyên gia tinh nhuệ đóng vai trò 'khắc chế cứng' "
        "(hard-counter) cho từng loại đội hình địch ở Acts II–V. Bảng dưới đây trình bày chi tiết cơ chế kỹ thuật và vị trí chiến thuật của từng chuyên gia:"
    )
    b.table(
        ["Chuyên gia Mới (0.0.15)", "Vai trò Đặc nhiệm", "Chỉ số / Cơ chế Xuyên phá", "Mục tiêu Khắc chế Trọng tâm"],
        [
            ["Royal Arbalestier", "Xạ thủ Nỏ Hạng nặng", "Bắn đạn nỏ xuyên thủng 65% chỉ số Armor", "Heavy Armor Juggernauts (2.000 Armor)"],
            ["Citadel Halberdier", "Thương binh Trường kích", "Tầm đánh dài + Sát thương cộng thêm chống Kỵ binh", "SkeletonCavalry & Headless Horseman"],
            ["Tempest Mage", "Pháp sư Sấm sét", "Đánh lan tia sét giữa các mục tiêu kèm Stun ngắn", "Đàn 22+ Undead chen chúc & VampireThrall"],
            ["Iron Shieldbreaker", "Chiến binh Chùy Phá giáp", "Mỗi đòn đánh bào mòn và đập vỡ khiên/giáp nặng", "Shielded Undead Elites từ Stage 1-11+"],
            ["Dawn Sun Cleric", "Tu sĩ Ánh sáng Bình minh", "+80% Sát thương Thánh Quang lên Phe Ma cà rồng", "Vampire Dominion toàn bộ Act V (5-1..5-20)"],
            ["Repeater Ballista", "Cỗ máy Nỏ Liên thanh", "Bắn loạt tên lớn cố định góc, áp chế hành lang", "Hành lang Cổng Bắc/Nam Act II & Act III"],
            ["Sentinel Warden", "Vệ binh Khiên Thép", "Đứng chốt bảo vệ tuyến sau, giảm sát thương lan", "Chặn VampireBatStalker áp sát Support"],
            ["Winged Valkyrie", "Nữ Chiến thần Không chiến", "Chiến đấu trên cao Y = 24u, miễn nhiễm cận chiến", "Không chiến dọn Necromancer & BloodMage"],
        ],
        [3.6, 3.4, 4.8, 5.0],
    )

    b.h1("6.9I. Phân tích 30 Biến thể Undead Mới & Sự kiện Kỵ sĩ Không đầu (Headless Horseman)")
    b.p(
        "Nhằm ngăn kịch bản người chơi chỉ cần dùng một công thức đội hình cho 100 màn, phe Xác sống được bổ sung tới 30 lớp quân mới (từ UndeadRisenMilitia tới UndeadHeadlessHorseman) "
        "cùng 15 lớp Tinh nhuệ (Elites) bắt đầu tràn vào từ Stage 1-11. Đặc biệt, Headless Horseman (2.600 HP) mang kỹ năng Hellfire Burn gây thiêu đốt liên tục theo phần trăm thời gian "
        "lên hàng Knight tiền tuyến, buộc người chơi phải luôn giữ Chaplain hoặc Dawn Sun Cleric ở hậu tuyến để giải hiệu ứng xấu."
    )
    b.p(
        "Song song với đó, thuật toán định vị sinh quái miền Đông getEnemySpawnX() khắc phục triệt để lỗi 'bức tường tàng hình' (nơi quái bị kẹt ngoài rìa X trước khi kịp bước vào vùng "
        "ngắm của cung thủ tường thành), bảo đảm 100% quân địch sinh ra đều hành quân mượt mà vào tầm giao tranh."
    )

    b.h1("6.9J. Kiến trúc Trình diễn Phim Cắt cảnh 2.39:1 & Slider Tốc độ 0.5x–5.0x")
    b.p(
        "StoryDialogue.hpp ở Beta 0.6.0 áp dụng khung màn ảnh rộng 2.39:1 Anamorphic Widescreen bằng hai dải đen (letterbox bars) trên dưới màn hình mỗi khi bắt đầu hội thoại quan trọng, "
        "kết hợp điều khiển góc máy trượt cần cẩu (crane pan) và góc quay qua vai (over-the-shoulder) đặt các tướng đối mặt tại Sân khấu Taiji Jade Rift hoặc Blood Moon Arena. "
        "Phím tắt [A] bật chế độ Auto-Advance tự động lật lời thoại, đồng bộ trọn vẹn toàn bộ 100 màn chiến dịch."
    )
    b.p(
        "Trong lúc chiến đấu, thanh trượt tốc độ 0.5x đến 5.0x trên góc HUD giải phóng người chơi khỏi sự chờ đợi ở các màn dài như Act IV (lên tới 40 Elite Waves): chế độ 0.5x "
        "hỗ trợ vi mô né vòng Nova của Boss, còn chế độ 5.0x rút ngắn thời gian hoàn thành một ải 40 wave xuống còn vài phút — tiền đề cho công nghệ sub-stepped 10.0x ở Beta 0.10.0."
    )

    b.h1("6.9K. Tổng quan Tác động Cân bằng Sau Khi Cài đặt 5 Độ khó + Mastery + 120 Skins")
    b.table(
        ["Trục Kiểm chứng Beta 0.6.0", "Thay đổi Thực thi Chính", "Hiệu quả Kinh tế & Meta Đạt được"],
        [
            ["Xóa Tier 1–40 (MTD6)", "Loại bỏ hoàn toàn trang bị tăng chỉ số tuyến tính cũ", "Chấm dứt kỷ nguyên 1 Knight cân cả map; tôn vinh Counter-play"],
            ["5 Độ khó + Mastery Medals", "Tăng 1.2x->2.5x HP, 1.8x->6.0x DMG + Thưởng chỉ số vĩnh viễn", "Tạo giá trị cày lại 100 màn ở mức Nightmare/Ultimate"],
            ["Tướng WASD & Sanctuary 3%", "Điều khiển tay 50.000 HP + 3 chiêu + lùi vào thành hồi máu", "Thêm yếu tố Action-RPG trực tiếp giữa game Chiến thuật"],
            ["120 Skin Vũ khí & Liber Royalis", "20 mẫu x 6 nhóm + 9 VFX + 6 Chương Codex + Check x-5/20", "Gắn kết thẩm mỹ vũ khí thật với tiến trình chinh phục ải"],
        ],
        [4.0, 5.8, 7.0],
    )

    b.h1("6.10. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-6.01", "Tướng WASD & Sanctuary Heal", "Thả Huyền Vũ 5-1, bấm W/A/S/D đi lại và lùi vào trong tường", "Tướng di chuyển mượt không vướng camera; hồi đúng 3% HP/s trong thành"],
            ["QA-6.02", "Xóa Tier 1–40 & MTD6 Save", "Mở UpgradeMenu / Shop kiểm tra trang bị tăng chỉ số cũ", "Toàn bộ Tier 1–40 bị loại bỏ; save cũ đọc nâng cấp sạch lên MTD6"],
            ["QA-6.03", "8 Chuyên gia & Mốc x-5/20", "Vượt Stage 1-5 và một màn thường Act II", "Màn x-5 thưởng vật phẩm Boutique; màn thường mở Lính Chuyên gia"],
            ["QA-6.04", "5 Độ khó & Huy chương Mastery", "Thắng 1-1 trên Hard -> mở lại Normal xem chỉ số Knight", "Knight nhận vĩnh viễn +10% ATK Mastery khi qua màn độ khó Hard"],
            ["QA-6.05", "30 Undead & Headless Horseman", "Mở Liber Royalis Tab IV và gặp Kỵ sĩ Không đầu", "Đủ 30 biến thể mới; Headless Horseman có 2.600 HP & Hellfire Burn"],
            ["QA-6.06", "No-Water-Walk & City Patrol", "Cho Knight + Miner + Tướng đi xuyên cổng về Thành Tây", "Đi qua cổng mở mượt về X=-800; tuyệt đối không bước lên mặt nước hào"],
            ["QA-6.07", "0.5x–5.0x Speed Slider", "Kéo thanh tốc độ lên 5.0x trong khi pháo bắn và lính đánh", "Tốc độ trận nhanh gấp 5 nhưng đạn đạo không xuyên mục tiêu"],
            ["QA-6.08", "120 Weapon Skins & 9 VFX Aura", "Mở Showroom SkinShop đổi qua 6 nhóm vũ khí & VFX", "Thấy đủ 20 skin mỗi nhóm (120 skin) cùng tia lửa/băng/sét 3D thật"],
            ["QA-6.09", "MTDA 192-bit Skin Save", "Mua 1 skin thuộc nhóm thứ 6 (Shield) rồi khởi động lại", "Dữ liệu lưu chính xác qua 3 biến uint64_t của chuẩn MTDA"],
            ["QA-6.10", "2.39:1 Cinema Cutscene & Auto", "Bắt đầu Stage 1-1 / 1-5 và bấm phím [A]", "Hiện thanh đen 2.39:1, nhân vật đi vào cảnh và tự động chạy thoại"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("6.10B. Phân tích Kiến trúc Điều khiển Tướng WASD: Sự Pha trộn Giữa TD và Action-RPG")
    b.p(
        "Việc đưa vào hệ thống Tướng điều khiển trực tiếp WASD ở Beta 0.6.0 là một bước ngoặt về nhịp độ tương tác. Trong chế độ thủ thành thuần túy, người chơi đóng vai trò "
        "người quan sát từ trên cao (commander view), thao tác chủ yếu bằng chuột. Khi triệu hồi một trong năm Đại Tướng (~50.000 HP, giới hạn tối đa 1 vị trên sân), bàn phím WASD "
        "lập tức kiểm soát trực tiếp vector di chuyển của Tướng kết hợp ba kỹ năng chủ động [1], [2], [3]."
    )
    b.p(
        "Cơ chế Sanctuary Heal (hồi phục 3% Max HP mỗi giây khi bước vào bên trong vùng tường thành Tây) biến bức tường thành không chỉ là điểm phòng thủ cuối cùng mà còn là "
        "trạm tiếp tế sinh lực chiến thuật: người chơi chủ động xông pha cùng Tướng Huyền Vũ hoặc Sir Galahad ra tiền tuyến tung chiêu khống chế đám đông, rồi lùi qua cầu đá "
        "về sau thành để hồi đầy 50.000 HP chỉ trong ~33 giây trước khi tái xuất trận."
    )

    b.h1("6.10C. Toán học Nhân Lũy tiến Của 5 Cấp Độ khó & Huy chương Mastery Vĩnh viễn")
    b.p(
        "Để hiểu rõ mức độ khắc nghiệt từ Normal lên Ultimate sau khi gỡ bỏ hệ Tier 1–40 (MTD6), hãy xét cùng một con Heavy Undead cơ sở có 500 HP và 40 DMG. Ở mức Ultimate "
        "(2.5x HP, 6.0x DMG, 2.85x Horde), mỗi cá thể đó trở thành một con quái 1.250 HP, đánh 240 DMG và đi theo đàn đông gần gấp ba lần. Nếu không có cơ chế Huy chương Mastery "
        "tích lũy dần qua các màn (tối đa +10% ATK, -15% Cost, +25% HP, +45% ASPD & Miner +20% Gather Speed), người chơi gần như không thể vượt qua mật độ quân ở Acts III–V."
    )
    b.table(
        ["Huy chương Mastery Đạt được", "Điều kiện Mở khóa", "Hệ số Cộng dồn Lên Đơn vị", "Chiến thuật Khai thác Tối ưu"],
        [
            ["Huy chương Hard (+10% ATK)", "Thắng màn ở Độ khó Hard trở lên", "Nhân 1.10x vào sát thương gốc", "Ưu tiên mở sớm cho Cung thủ & Arbalestier"],
            ["Huy chương Very Hard (-15% Cost)", "Thắng màn ở Very Hard trở lên", "Giảm 15% giá Gold triệu hồi trên sân", "Biến HeavyKnight & Support thành đội hình giá rẻ"],
            ["Huy chương Nightmare (+25% HP)", "Thắng màn ở Nightmare trở lên", "Tăng 1.25x tổng máu tối đa", "Giúp tiền tuyến sống sót qua cú đập của Juggernaut"],
            ["Huy chương Ultimate (+45% ASPD)", "Chinh phục cấp Ultimate tối thượng", "+45% tốc đánh & +20% tốc đào Miner", "Mở khóa nhịp xả sát thương đỉnh cao của cả đội hình"],
        ],
        [4.0, 3.8, 4.4, 4.6],
    )

    b.h1("6.10D. Kiến trúc Emissive VFX 9 Loại & Quản lý 120 Skin Vũ khí (SkinManager.hpp)")
    b.p(
        "Thay vì chỉ thay đổi màu sắc phẳng đơn điệu, SkinManager.hpp (872 dòng) phối hợp cùng SkinShop.hpp xây dựng thư viện 120 vũ khí phân thành 6 nhóm (20 skin/nhóm) "
        "và trang bị cho các cấp hiếm cao bộ tạo hạt hào quang phát sáng thời gian thực qua hàm drawSkinVfxAura. Hiệu ứng này tận dụng độ pha trộn cộng tính (Additive Blending: "
        "glBlendFunc(GL_SRC_ALPHA, GL_ONE)) để tạo quầng lửa bập bùng, tinh thể băng bay quanh mũi thương, tia chớp xanh uốn lượn dọc thân kiếm hoặc vòng xoáy hư không "
        "ngay trong lúc quân lính đang chém trên chiến trường."
    )
    b.code_block(
        "Lưu trữ 192-bit Sở hữu Skin & Thanh ghi Mở rộng Tại Chuẩn MTDA (UpgradeManager.hpp)",
        [
            "// Chuẩn lưu trữ Beta 0.6.0 (MTDA - 0x4D544441):",
            "uint64_t fullSkinOwned[3] = {0, 0, 0}; // Hỗ trợ 192 Skin ID độc lập (6 nhóm x 20 = 120 + mặc định)",
            "int loadedEqWeapon[6];                 // Vũ khí đang trang bị cho từng trong 6 WeaponGroup",
            "int loadedEqCat[4];                    // Trang phục Áo giáp, Tường thành, Không quân, Hỗ trợ đang dùng",
            "void unlockSkin(int id) { if (id >= 0 && id < 192) fullSkinOwned[id >> 6] |= (1ULL << (id & 63)); }",
        ],
    )

    b.h1("6.10E. Sách Bách khoa Liber Royalis (6 Chương) & Đồng bộ Cửa hàng Cột mốc x-5/20")
    b.p(
        "Sách Liber Royalis (TomeOfLore.hpp) giải quyết hai vấn đề về UX của người chơi: thứ nhất là hệ thống hóa kiến thức 6 chương có thanh đánh dấu chương trực quan bên lề sách mở "
        "hai trang (History, Armory, Aerial, Undead Menace, Tactics, War Chronicles); thứ hai là liên kết chặt chẽ phần thưởng theo màn (x-5, x-10, x-15, x-20) với giao diện cửa hàng "
        "và thẻ bài, giúp người chơi luôn nắm rõ tại sao mình vừa mở được một Skin hay Tướng mới sau mỗi trận đánh trùm."
    )

    b.h1("6.10F. Đánh giá Chi tiết Tác động Của Điều hướng Dry-Land & Vượt Cầu Đá (CITY_MIN_X = -892)")
    b.p(
        "Bằng việc mở thông vòm cổng thành Tây và cho phép quân lính lẫn Tướng WASD di chuyển sâu tới X = -892 bên trong thành phố 50+ nhà Tudor (hậu phương Beta 0.3.0), "
        "hai nửa không gian của trò chơi thực sự hợp nhất thành một thế giới liền mạch. Hàm snapToDryLand() đảm bảo dù người chơi dùng chuột phải RTS kéo hộp quân xuyên qua góc chéo "
        "bờ hào nước, quỹ đạo di chuyển vẫn tự động bẻ góc đi vòng lên ván cầu gỗ sồi 56u một cách tự nhiên."
    )

    b.h1("6.10G. Phân tích Trải nghiệm Cốt truyện Mới & Sửa Mâu thuẫn Kịch bản 100 Màn")
    b.p(
        "Việc mở rộng quy mô từ 20 lên 100 màn ở Beta 0.5.0 từng để lại một số lời thoại cũ nhắc sai số màn mở khóa (ví dụ nhắc nhầm màn mở Miner hoặc Barrel từ bản beta đầu). "
        "Beta 0.6.0 hiệu đính toàn bộ tệp StoryDialogue.hpp (1.421 dòng), khớp 100% chuỗi hội thoại theo đúng tiến độ thực tế: 1-1 giới thiệu Knight, 1-2 mở Miner, 1-4 mở "
        "Explosive Barrel, 1-5 chạm mặt Huyền Vũ bản bất tử, 4-20 đại chiến giải lời nguyền và 5-1 chào đón Daoist Empress Xuan Yu trong bộ trường bào Trắng Ngà – Lam Ngọc "
        "chính thức đứng về phía Vương quốc Nhân loại."
    )
    b.table(
        ["Cột mốc Kịch bản (StoryDialogue.hpp)", "Nhân vật Tham gia & Sân khấu 3D", "Sự kiện Trọng tâm Đã Khớp Thực tế", "Giá trị Dẫn chuyện (Lore Sync)"],
        [
            ["Stage 1-1 -> 1-4", "Hoàng đế, Sir Galahad & Quân sư", "Mở khóa lần lượt Knight, Miner, HeavyKnight, Barrel", "Khớp tuyệt đối tiến trình tặng quân màn đầu"],
            ["Stage 1-5 -> 4-20", "Empress Xuan Yu (Áo Đen-Đỏ Đạo gia)", "Từ bất tử thử thách tới quyết chiến Phàm Thai 250k HP", "Xây dựng cung phản diện xuyên suốt 80 màn"],
            ["Stage 5-1 (Chuyển phe)", "Huyền Vũ (Ivory-Sapphire) & Hội đồng", "Gia nhập phe Người thành Tướng WASD đầu tiên Act V", "Phần thưởng cảm xúc xứng đáng cho công vượt 4-20"],
            ["Stage 5-20 (Vladrik)", "Lord Vladrik trên Blood Moon Arena", "Đối đầu Huyết tộc Ma cà rồng & kết thúc Act V", "Mở đường tiến vào Làng Ngô Gia Acts 6–7 sau này"],
        ],
        [3.2, 4.2, 5.2, 4.2],
    )

    b.h1("6.10H. Kiểm chứng Kiến trúc Cân bằng Heavy Armor Juggernauts (2.000 Armor)")
    b.p(
        "Ba con quái giáp nặng Juggernauts (5.000 HP / 2.000 Armor) xuất hiện có định mức từ Act II–IV (3–4 con ở Act II, 10 con ở Act III, 16–25 con ở Act IV) là bài kiểm tra "
        "trực diện chứng minh tác dụng của cuộc thanh lọc Tier 1–40 (MTD6). Với công thức giảm sát thương vật lý theo Armor chuẩn, đòn đánh thường 50 DMG của Knight cơ bản "
        "bị giáp 2.000 trừ xuống mức sát thương tối thiểu cực thấp, không thể giết nổi trước khi hết thời gian; người chơi buộc phải triển khai Royal Arbalestier (xuyên 65% Armor) "
        "hoặc Iron Shieldbreaker đập vỡ giáp — thực sự biến mỗi trận đấu thành bài toán khắc chế đội hình."
    )

    b.h1("6.10I. Đánh giá Tác động Lâu dài Của Bộ 120 Skin & Slider Tốc độ 0.5x–5.0x")
    b.p(
        "Kết hợp 120 Skin Vũ khí (20 mẫu x 6 nhóm, 9 VFX Emissive Aura, lưu trong 192-bit fullSkinOwned[3] của MTDA) với thanh trượt tốc độ trận đấu 0.5x–5.0x tạo ra hai trụ cột "
        "giữ chân người chơi: vừa có động lực cày Độ khó cao lấy Huy chương Mastery và mở Skin đẹp mắt, vừa không bị mệt mỏi chờ đợi qua hàng chục wave ở Acts III–IV. "
        "Tuy nhiên, việc đẩy tốc độ lên 5.0x cũng bắt đầu bộc lộ nhu cầu phải cải tiến thuật toán va chạm O(N^2) sang lưới Spatial Hash O(N) — nhiệm vụ trọng tâm ngay tại Chương 7 (Beta 0.7.0)."
    )

    b.h1("6.10J. Giải phẫu Quy trình Tạo Hào quang Emissive Vũ khí (drawSkinVfxAura)")
    b.p(
        "Một yếu tố tạo cảm hứng sưu tầm cực mạnh trong Beta 0.6.0 là 120 Skin Vũ khí chia 6 WeaponGroup không chỉ khác hình dáng thép/gỗ mà còn sở hữu 9 phong cách hào quang "
        "phát sáng thật ngoài chiến trường thông qua hàm drawSkinVfxAura() trong SkinManager.hpp & Models.hpp. Khác với vật liệu khuếch tán thông thường chịu ảnh hưởng của 5 nguồn sáng "
        "tối/sáng trên sân, lớp VFX Aura tạm thời vô hiệu hóa tính toán đèn OpenGL (`glDisable(GL_LIGHTING)`), bật chế độ hòa trộn cộng sáng (`glBlendFunc(GL_SRC_ALPHA, GL_ONE)`) "
        "và kết xuất các dải hạt lửa, tinh thể băng, tia sét chữ chi hoặc quầng tinh vân xoay quanh mũi vũ khí theo thời gian thực."
    )
    b.table(
        ["Phong cách VFX Emissive (9 Loại)", "Nhóm Vũ khí Tương thích", "Kỹ thuật Render OpenGL", "Giá trị Phản hồi Chiến trận"],
        [
            ["Flame / Hellfire Sparks", "Sword, Hammer, Spear", "Additive GL_QUADS bay lên theo gia tốc nhiệt", "Nổi bật đòn chém trọng kích giữa đám đông xương"],
            ["Glacial Frost / Ice Shards", "Staff, Bow, Spear", "Tinh thể lục giác xoay quanh đầu gậy/cung", "Đồng bộ hiệu ứng làm chậm băng giá trực quan"],
            ["Storm Lightning Arcs", "Tempest Staff, Spear, Sword", "GL_LINE_STRIP gãy khúc ngẫu nhiên dọc lưỡi kiếm", "Tạo cảm giác tốc đánh +45% Ultimate uy lực"],
            ["Celestial Sunburst / Void Nebula", "Skin Huyền thoại (Legendary)", "Vòng xoay hai lớp đồng tâm ánh vàng/tím", "Khẳng định đẳng cấp vũ khí hiếm trong Showroom & Sân đấu"],
        ],
        [4.0, 3.6, 4.8, 4.4],
    )

    b.h1("6.10K. Kiểm kê Đường đi Khô Tuyệt đối & Vượt Cầu Đá Giữa Hai Vùng Đông – Tây")
    b.p(
        "Hàm snapToDryLand() và getBridgeAwareTarget() trong GameManager.hpp không chỉ giải quyết lỗi quân bước lên mặt nước hào quanh thành, mà còn hỗ trợ cơ chế "
        "'Sanctuary Retreat' của Tướng WASD và đội tuần tra thành phố CITY_MIN_X = -892. Khi người chơi chọn một cụm lính đứng ở tọa độ X = +350 (bên Đông) và ra lệnh rút lui "
        "về Quảng trường Tây (X = -650), thuật toán tự động chèn điểm trung chuyển qua cửa cổng Z = 0 (hoặc Z = ±120 ở Act II) trên ván cầu 56u, đưa toàn bộ tiểu đội băng qua hào nước "
        "an toàn rồi mới rẽ vào giữa các ngôi nhà Tudor để dưỡng thương."
    )

    b.h1("6.10L. Tổng kết Chỉ số Kiểm định ISO/IEC 25010 Tại Mốc Kết thúc Beta 0.6.0")
    b.table(
        ["Trục Đánh giá Chất lượng", "Bước Nhảy Tại Beta 0.6.0", "Điểm Tham chiếu", "Nhận xét Kỹ thuật"],
        [
            ["Strategic Depth & Balance", "Xóa Tier 1–40 (MTD6); 5 Độ khó; 8 Specialists", "8.9 / 10", "Loại bỏ hoàn toàn powercreep thô, tôn vinh chiến thuật khắc chế"],
            ["Action Interaction", "Tướng WASD (~50k HP) + Sanctuary 3% + Slider 0.5–5.0x", "8.7 / 10", "Kết hợp mượt mà chỉ huy tổng thể và nhập vai trực tiếp"],
            ["Cosmetics & Lore Cohesion", "120 Skins MTDA (192-bit) + Liber Royalis 6 Chapters + 2.39:1", "9.0 / 10", "Gắn kết thưởng thắng ải với bộ sưu tập vũ khí và cốt truyện"],
            ["Runtime Scaling Performance", "Tăng 30 Undead + VFX + Tốc độ 5.0x", "7.4 / 10", "Đòi hỏi khẩn cấp Spatial Hash O(N) & WaveOut Audio ở Beta 0.7.0"],
        ],
        [3.8, 5.2, 2.2, 5.6],
    )

    b.h1("6.10M. Giải phẫu Hệ thống Tương khắc Giáp Nặng & 30 Undead Act II–IV")
    b.p(
        "Điểm thành công lớn nhất của cuộc thanh lọc Tier 1–40 (`MTD6`) trong Beta 0.6.0 là ép buộc người chơi nhìn thẳng vào cấu trúc chỉ số của kẻ địch thay vì áp đảo bằng cấp độ ảo. "
        "Sự hiện diện của 30 biến thể Undead mới (`UndeadRisenMilitia` tới `UndeadHeadlessHorseman` 2.600 HP có Hellfire Burn), 15 Elites xuất hiện từ Stage 1-11+ và đặc biệt "
        "là định mức Heavy Armor Juggernauts (5.000 HP / 2.000 Armor) ở Acts II–IV tạo nên một hệ sinh thái đối kháng chặt chẽ:"
    )
    b.table(
        ["Mối Đe dọa Địch (Beta 0.6.0)", "Thông số Chốt chặn", "Đơn vị Khắc chế Độc quyền (0.0.15)", "Hiệu quả Giải quyết Bài toán"],
        [
            ["Heavy Armor Juggernauts (Acts 2–4)", "5.000 HP / 2.000 Armor (~66.7% giảm sát thương)", "Royal Arbalestier (65% Pierce) & Iron Shieldbreaker", "Rút ngắn thời gian tiêu diệt từ vô hạn xuống vài nhịp bắn"],
            ["UndeadHeadlessHorseman", "2.600 HP + Hellfire Burn DoT", "Citadel Halberdier (+DMG vs Kỵ) + Chaplain Cleanse", "Chặn đà lao xuyên tuyến & dập lửa thiêu đốt Knight"],
            ["Kẻ thù Ma cà rồng Act V (5-1..5-20)", "20%–30% Hút máu Lifesteal", "Dawn Sun Cleric (+80% Thánh Quang) + Sentinel Warden", "Ép chết nguồn hồi phục trước khi BloodMage kịp buff"],
            ["Quân Địch Đóng Đàn / Xạ thủ Xa", "Đứng chụm sau lớp khiên xương", "Tempest Mage (Sét lan + Stun) & Winged Valkyrie (Y=24u)", "Phá vỡ đội hình nhiều tầng mà không mất hàng cận chiến"],
        ],
        [4.0, 4.2, 4.4, 4.2],
    )

    b.h1("6.10N. Kiểm chứng Hành vi Tướng WASD Trong Không gian Thành Nội & Sanctuary 3%/s")
    b.p(
        "Kết hợp Tướng điều khiển trực tiếp W/A/S/D (~50.000 HP, tối đa 1 Tướng hiện diện, 3 chiêu [1][2][3]) cùng tính năng mở thông vòm cổng Tây (`CITY_MIN_X = -892`) "
        "và định tuyến `snapToDryLand()` / `getBridgeAwareTarget()`, chiến trường không còn bị đóng khung bên ngoài con hào nước. Khi Tướng Huyền Vũ hay Sir Galahad tụt xuống "
        "dưới 25% máu trước hàng chục Juggernauts của Stage 4-15, người chơi trực tiếp điều khiển Tướng chạy xuyên qua cầu gỗ 56u tiến sâu vào quảng trường thành phố để hưởng "
        "hào quang hồi phục 3% Max HP/giây — cảm giác nhập vai kết hợp chiến thuật giữ thành đạt độ mượt cao nhất trong nửa đầu chuỗi phiên bản."
    )

    b.h1("6.10O. Khảo sát Cân bằng Thanh Trượt Tốc độ 0.5x–5.0x Với Vòng lặp Cutscene 2.39:1")
    b.p(
        "Dù thanh trượt 0.5x–5.0x cho phép tăng tốc gấp 5 lần qua các màn có 40 Elite Waves ở Act IV, phần cốt truyện điện ảnh `StoryDialogue.hpp` (khung hình 2.39:1 Anamorphic, "
        "góc máy cần cẩu/qua vai tại Taiji Jade Rift & Blood Moon Arena, nút `[A]` Auto-Advance) vẫn giữ đúng tốc độ diễn xuất chuẩn 1.0x để bảo toàn trọng lượng kịch bản "
        "và tránh làm rối nhịp đọc chữ của người chơi trước các màn quyết đấu lớn."
    )

    b.h1("6.10P. Phân tích Hệ Sinh thái Kinh tế Mở Khóa Theo Cột mốc x-5 / x-10 / x-15 / x-20")
    b.p(
        "Đi đôi với việc gỡ bỏ hoàn toàn thang trang bị Tier 1–40 (`MTD6`), Beta 0.6.0 tái thiết kế nhịp thưởng ngoại trận xoay quanh bốn mốc trọng yếu của mỗi Act (x-5, x-10, x-15, x-20) "
        "và đồng bộ hóa chặt chẽ giữa Chiến dịch với Bách khoa `Liber Royalis` / `Royal Skin Boutique`. Thay vì tích CR một cách vô hồn để cộng chỉ số phẳng, mỗi lần người chơi "
        "chinh phục thành công một màn cột mốc sẽ mở khóa trực tiếp vật phẩm ngoại trang mới, một trong 8 Lính Chuyên gia hoặc quyền chiêu mộ Tướng WASD."
    )
    b.table(
        ["Loại Phần thưởng Mốc (0.6.0)", "Cơ chế Liên kết Giữa Campaign & Shop/Codex", "Hiệu quả Tâm lý Người chơi"],
        [
            ["Mốc x-5 / x-15 (Boutique Items)", "Mở khóa vật phẩm trang trí & Skin trong Showroom 120 mẫu", "Tạo mục tiêu làm đẹp đội hình rõ rệt sau mỗi 5 màn"],
            ["Mốc Thường & x-10/20 (Specialists)", "Mở khóa Arbalestier, Shieldbreaker, SunCleric, Valkyrie...", "Mở rộng công cụ chiến thuật giải quyết đúng Act tiếp theo"],
            ["Chinh phục Hard -> Ultimate", "Gắn Huy chương Mastery vĩnh viễn (+10% ATK..+45% ASPD)", "Biến toàn bộ 100 màn cũ thành nội dung thử thách endgame"],
            ["Lưu trữ MTDA (192-bit Skin Owned)", "3 x uint64_t giữ trọn 120 Weapon Skins + Default + Armor/Air", "Không mất dữ liệu sở hữu khi tiếp tục nâng cấp sang 0.7–0.10"],
        ],
        [4.2, 6.2, 6.4],
    )

    b.h1("6.10Q. Đánh giá Chi tiết Vai trò Của 5 Đại Tướng WASD Trong Việc Gánh Đội Ở Chế độ Ultimate")
    b.p(
        "Trên cấp độ khó tối thượng Ultimate (nơi kẻ thù có `2.5x HP`, `6.0x DMG` và `2.85x Horde`), bức tường thành và lính cấp thấp rất dễ bị vỡ vụn nếu chỉ phòng thủ thụ động. "
        "Lúc này, khả năng điều khiển trực tiếp Tướng WASD (~50.000 HP: Huyền Vũ, Sir Galahad, Lady Zephyr, Captain Lyra, High Commander Dave/Grim) đóng vai trò van điều áp sống còn: "
        "người chơi liên tục luân chuyển Tướng giữa tiền tuyến và Thành Nội Tây (`Sanctuary 3%/s`), dùng 3 chiêu `[1][2][3]` cắt ngang đợt xung kích của Headless Horseman "
        "hoặc tiêu diệt nhanh các pháp sư VampireBloodMage ở tuyến sau trước khi toàn đội bị tràn qua cầu."
    )

    b.h1("6.10R. Cầu nối Kiến trúc Từ Beta 0.6.0 Sang Đợt Tối ưu Hóa Lõi Chương 7 (Beta 0.7.0)")
    b.p(
        "Kết thúc Chương 6, khối lượng nội dung gameplay đã đạt quy mô đồ sộ gồm 100 màn, 5 Độ khó, Tướng WASD, 30 Undead mới, 120 Skin Vũ khí có Aura và Đại điển Liber Royalis. "
        "Tuy nhiên, mật độ quái `2.85x Horde` ở cấp Ultimate cộng với thanh tốc độ `5.0x` đã đẩy thuật toán tìm kiếm va chạm O(N^2) và luồng âm thanh cũ tới giới hạn trần — "
        "tạo điều kiện cho bước nhảy hiệu năng Spatial Hash O(N) + Dual Bridge 1520x880 + Gear-Lift + WaveOut 44.1 kHz tại Chương 7 (Beta 0.7.0)."
    )

    b.h1("6.10S. Phân tích Chi tiết Cấu trúc Sách `Liber Royalis` (6 Chương) & Lọc Nhãn Trang")
    b.p(
        "Với sự ra đời của `TomeOfLore.hpp` phiên bản Sách Mở Hai Trang (Illuminated Open Book) trong Beta 0.6.0, toàn bộ lịch sử thế giới, bảng chỉ số 8 Chuyên gia mới, "
        "30 Undead Act II–IV và nhật ký chiến công đều được hệ thống hóa gọn gàng thành 6 Chương có nút đánh dấu bên lề: (1) History of the Realm; (2) Kingdom Armory; "
        "(3) Aerial Forces; (4) Undead Menace; (5) Battle Tactics; và (6) War Chronicles. Cơ chế đồng bộ hóa `x-5 / x-10 / x-15 / x-20` cho phép người chơi kiểm tra ngay lập tức "
        "vật phẩm nào đã mở, vật phẩm nào đang khóa `[CLASSIFIED]` và cần vượt màn nào để sở hữu."
    )
    b.table(
        ["Chương Sách (Liber Royalis)", "Phạm vi Dữ liệu Trình bày", "Tương tác Kỹ thuật Hỗ trợ"],
        [
            ["I. History of the Realm", "Biên niên sử Chiến tranh Nhân – Xác sống & Huyền Vũ", "Chuyển trang lật sách 2 mặt kèm hình minh họa huy hiệu"],
            ["II. Kingdom Armory", "Hồ sơ Knight, HeavyKnight, 10 Support & 8 Specialists", "Xoay mô hình 3D 360° + Zoom con lăn tới 3.20x"],
            ["III. Aerial Forces", "SkyRider, Winged Valkyrie, Dragonhawk (Y = 24.0u)", "Hiển thị độ cao miễn nhiễm cận chiến & tương khắc xạ thủ"],
            ["IV. Undead Menace", "Malakor, Vaelgor, 30 Undead Mới & Headless Horseman", "Hiển thị cảnh báo [LOCK] cho các Boss chưa từng gặp"],
            ["V–VI. Tactics & Chronicles", "Cẩm nang 5 Độ khó (Normal..Ultimate) & Mastery Medals", "Tổng hợp mốc thưởng +10% ATK / -15% Cost / +25% HP / +45% ASPD"],
        ],
        [4.0, 6.2, 6.6],
    )

    b.h1("6.10T. Đánh giá Độ An toàn Lưu trữ Bitmask 192-bit `MTDA` Với 120 Skin Vũ khí")
    b.p(
        "Chuẩn lưu trữ `MTDA` (`0x4D544441`) sử dụng mảng `uint64_t fullSkinOwned[3]` (192 bit độc lập) cùng `loadedEqWeapon[6]` và `loadedEqCat[4]` cho phép mở rộng "
        "liên tục lên 200 Skins ở Beta 0.9.0 mà vẫn bảo toàn nguyên trạng dữ liệu 120 Weapon Skins của Beta 0.6.0. Đồng thời, kiến trúc lưu nhánh đọc tuần tự từ `MTD2..MTD9 -> MTDA` "
        "đảm bảo 0% rủi ro mất tiến trình khi nâng cấp bản cập nhật mới."
    )

    if tune.extra_level >= 1:
        b.h1("6.11. Phụ lục Đặc tả A: Định mức Heavy Armor Juggernauts & Phân bổ Sóng Theo Act")
        b.p(
            "Từ góc độ quản trị độ khó Campaign, Beta 0.0.16 thiết lập hai hàm định lượng chuẩn: phân bổ số wave theo từng Act và định mức xuất hiện 3 gã khổng lồ "
            "siêu giáp (5.000 HP / 2.000 Armor — tương đương ~66.7% giảm sát thương vật lý nếu không có xuyên giáp của Arbalestier hoặc Shieldbreaker):"
        )
        b.table(
            ["Khu vực Act", "Tổng Số Wave (0.0.16)", "Số Juggernaut (5k HP / 2k ARM)", "Tỷ trọng Elite & Chiến thuật Bắt buộc"],
            [
                ["Act I (1-1..1-20)", "10 Waves (1-11+ có Elites)", "0 (Chưa xuất hiện)", "Làm quen Knights, Miners, Supports & Overlord"],
                ["Act II (2-1..2-20)", "20 Waves (2x Act I)", "3–4 Juggernauts / màn", "Bắt buộc mở cổng dùng Arbalestier xuyên 65% giáp"],
                ["Act III (3-1..3-20)", "28 Waves (1.4x Act II)", "10 Juggernauts / màn", "Phối hợp Shieldbreaker phá giáp + Tempest Mage stun"],
                ["Act IV (4-1..4-20)", "Tới 84 -> 40 Elite Waves", "16–25 Juggernauts / màn", "Chuyển sang chiến tranh tiêu hao trước Huyền Vũ 4-20"],
                ["Act V (5-1..5-20)", "28 -> 20 Vampire Waves", "10+ & Đội hình Không chiến", "Dùng Dawn Sun Cleric (+80% vs Vampire) + Tướng WASD"],
            ],
            [3.2, 3.8, 4.2, 5.6],
        )

    if tune.extra_level >= 2:
        b.h1("6.12. Phụ lục Đặc tả B: Bảng 6 Nhóm Vũ khí & 9 Phong cách VFX Emissive (MTDA)")
        b.p(
            "Để tối ưu hóa cả tính tùy biến lẫn sự thống nhất giữa nhân vật cầm vũ khí và trang phục boutique, SkinManager.hpp ánh xạ trực tiếp 6 nhóm vũ khí tới từng lớp lính:"
        )
        b.table(
            ["WeaponGroup", "20 Skin Mẫu / Tạo hình Hạt nhân", "Đơn vị Sở hữu Trên Chiến trường"],
            [
                ["Sword & Blade", "Falchion, Flamberge, Claymore, Twin Daggers", "Knight, Assassin, AegisKnight, Sir Galahad, Dave"],
                ["Hammer & Axe", "Warhammer, Greataxe, Quarry Pickaxe", "HeavyKnight, Paladin, Shieldbreaker, Miner"],
                ["Spear & Lance", "Jousting Lance, Dragon Halberd, Trident", "MountedKnight, Halberdier, SkyRider, Valkyrie"],
                ["Bow & Xbow", "Longbow, Heavy Arbalest, Arcane Bow", "Rampart Archers, Crossbowman, Sniper, Lady Zephyr"],
                ["Staff & Orb", "Censer, Taiji Wand, Glacial Scepter", "IceMage, Pyromancer, TempestMage, SunCleric, Priest"],
                ["Shield & Aegis", "Curved Heater, Crusader Tower Pavise", "Knight, HeavyKnight, ShieldSmith, SentinelWarden"],
            ],
            [3.4, 6.2, 7.2],
        )

    if tune.extra_level >= 3:
        b.h1("6.13. Phụ lục Đặc tả C: Kiểm chứng Tọa độ Vật cản Thành Tây & Đường đi Qua Cầu Sồi")
        b.p(
            "Hàm getBridgeAwareTarget(pos, dest) trong GameManager.hpp giải quyết bài toán điều hướng 2 miền (West Citadel <-> East Battlefield) khi tồn tại con hào nước rộng ở giữa: "
            "nếu điểm đầu ở bên Tây tường thành và điểm cuối ở bên Đông (hoặc ngược lại), thuật toán tự động chèn điểm trung chuyển (waypoint) tại chính tâm cổng thành gần nhất "
            "Z = 0 (Act I) hoặc Z = ±120 (Act II) nhằm dẫn quân đi thẳng qua ván cầu gỗ sồi 56u trước khi rẽ tới mục tiêu cuối cùng."
        )

    if tune.extra_level >= 4:
        b.h1("6.14. Phụ lục Đặc tả D: Chuẩn Lưu trữ Bitmask 192-bit MTDA & Tính Tương thích Ngược")
        b.p(
            "Với 120 skin vũ khí cộng 8 skin mặc định và các skin Áo giáp, Tường thành, Không quân, Hỗ trợ, vượt quá giới hạn 64-bit và 128-bit của các thế hệ save cũ. "
            "Beta 0.0.16 nâng định dạng lưu lên MTDA (0x4D544441), sử dụng mảng uint64_t fullSkinOwned[3] (192 bit độc lập) kèm 6 biến nguyên int loadedEqWeapon[6] "
            "và 4 biến int loadedEqCat[4], vẫn giữ nguyên nhánh đọc tuần tự từ MTD2..MTD9 để không mất một bit dữ liệu nào của người chơi cũ."
        )

    if tune.extra_level >= 5:
        b.h1("6.15. Phụ lục Đặc tả E: Danh sách Lời thoại Điện ảnh Mở rộng Stage 1-1 đến 5-20")
        b.p(
            "Kho kịch bản hội thoại trong StoryDialogue.hpp được hiệu đính hoàn chỉnh để ăn khớp tuyệt đối với quân số và mốc thưởng thực tế: 1-1 giới thiệu Knights và hứa hẹn "
            "mở khóa Miners ở 1-2; 1-4 mở ExplosiveBarrels; 1-5 đối đầu 2 phút Ngọc Lục Bảo Huyền Vũ; cho tới Stage 5-20 đối diện Chúa tể Ma cà rồng Vladrik. Hệ thống lọc lời thoại "
            "loại bỏ toàn bộ mâu thuẫn cốt truyện từng xuất hiện trong các bản nháp sớm."
        )

    if tune.extra_level >= 6:
        b.h1("6.16. Phụ lục Đặc tả F: Kết nối Tiến hóa Từ Beta 0.6.0 sang Beta 0.7.0")
        b.p(
            "Đạt tới ngưỡng quy mô nội dung đồ sộ với 5 Acts, 5 Độ khó, Tướng WASD và 120 Skin Vũ khí ở Beta 0.6.0, bước tiếp theo ở Chương 7 (Beta 0.7.0) buộc phải "
            "giải quyết hai bài toán mang tính sống còn: mở rộng chiều rộng mặt trận + cầu đá để chứa đội hình 9 quân cùng Thang nâng vàng Gear-Lift, đồng thời chuyển Boids "
            "sang lưới Spatial Hash O(N) + bộ trộn âm thanh 44.1 kHz đa kênh waveOut + hệ thống lưu tự động mỗi 15 giây."
        )

    b.end_chapter(6, "Kết thúc Chương 6 — Thẩm định toàn diện Beta 0.6.0 (hợp nhất 0.0.15 – 0.0.16)")
