# -*- coding: utf-8 -*-
"""Chương 10: BETA 0.10.0 (Hợp nhất Beta 0.0.23 – 0.0.24 & Co-op/Engine Suite) — Chuyên khảo 24 trang."""


def build_chapter_10(b, tune):
    b.start_chapter(
        10,
        "CHƯƠNG 10  |  HỢP NHẤT BETA 0.0.23 – 0.0.24 & ENGINE SUITE",
        "BETA 0.10.0 — GACHA 5 CẤP RƯƠNG & 75-PITY, TÁI CÂN BẰNG A–SSS, 20 NỮ TƯỚNG, CO-OP 10 NGƯỜI & TỐI ƯU ENGINE",
        "5 Cấp Rương Novice..Sovereign + 11 bậc Common..Celestial + Hard Pity 75 lượt (MTDO), Cân bằng Tier A–SSS & Kẹp trần buff 2.5x/2x/300, Ngô Gia 100% gốc lên SS/SSS, 20 Nữ tướng màn phụ (19 Support + 1 Eco), Rework Cyclops 65K AoE, MTDP 640 Slots, LoadingScreen, Co-op LAN 10 người, x10 Speed, s_unitBoxDL Display List, AvatarLoader & OST Nhật Bản.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH ĐỈNH CAO BETA 0.10.0 (HỢP NHẤT 0.0.23, 0.0.24 & CO-OP / ENGINE SUITE)",
        [
            "• Hệ thống Gacha 5 Cấp Rương & Bảo hiểm 75 Lượt (MTDO): Mở rộng 3 -> 5 Cấp Rương (500C..75.000C), mỗi rương phủ cửa sổ 7 bậc hiếm RPG chuẩn (Common..Celestial), đạt 75 lượt chắc chắn nổ Vị trí 4..7 theo tỷ lệ 40% / 35% / 15% / 10%.",
            "• Cân bằng Toàn cục & Ngô Gia Tối tôn (MTDP 640 Slots): Hạ powercreep A–SSS, kẹp trần DMG <= 2.5x, SPD <= 2.0x, ARM <= 300; bảo toàn 100% chỉ số gốc & đẩy toàn bộ 32 thành viên Ngô Gia lên Tier SS & SSS; thêm 20 Nữ tướng màn phụ Acts 6–7 (19 Support + 1 Eco) và Rework Cyclops 65K AoE + War Roar.",
            "• Multiplayer Co-op 10 Người & Hiện đại hóa Engine: Màn hình Loading 0->100%, Phòng Co-op Wi-Fi/LAN 10 người (UDP Beacon 27460 + TCP 27450..27459), Tốc độ x10 (12 sub-steps), Display List s_unitBoxDL + Frustum Culling, GDI+ AvatarLoader, Siege Friendly Fire 45–50%, Thùng nổ 2.500 / 10% Max HP, Nhạc Giao hưởng Nhật 48 ô nhịp & Discord Rich Presence.",
        ],
        theme="gold",
    )

    b.h1("10.1. Mở rộng Hệ thống Gacha Lên 5 Cấp Rương, 11 Tên RPG Chuẩn & Cửa sổ 7 Bậc")
    b.p(
        "Sau khi người chơi sở hữu nguồn thu Coins lớn từ Điểm danh 7 ngày ở Beta 0.9.0, bộ 3 rương cũ trở nên quá chật hẹp. Beta 0.10.0 mở rộng bảng Gacha trong GearSystem.hpp "
        "và SkinShop.hpp lên đúng 5 Cấp Rương Độc lập (Levels 1..5), mỗi rương được lập trình theo quy luật Cửa sổ Trượt 7 Bậc (7-Tier Rolling Window) qua tổng số 11 cấp độ hiếm "
        "chuẩn RPG quốc tế (thay thế hoàn toàn tên màu Black..Rainbow trên UI dù vẫn giữ alias tương thích ngược trong C++):"
    )
    b.p(
        "Mười một bậc hiếm chính thức từ thấp đến cao gồm: Tier 0 COMMON (COM), Tier 1 UNCOMMON (UNC), Tier 2 REFINED (REF), Tier 3 RARE (RAR* — nơi bắt đầu mở khóa Set Bonus), "
        "Tier 4 ELITE (ELT*), Tier 5 EPIC (EPC*), Tier 6 LEGENDARY (LGD*), Tier 7 MYTHIC (MYT*), Tier 8 ANCIENT (ANC*), Tier 9 DIVINE (DIV*) và đỉnh cao Tier 10 CELESTIAL (CLS*). "
        "Giao diện GachaLayout tự động nhận diện độ rộng cửa sổ: trên màn rộng (>= 1150px) dựng cả 5 rương song song; trên màn nhỏ (< 1150px) hiển thị 3 rương kèm nút trượt < / >."
    )
    b.table(
        ["Cấp Rương Gacha", "Giá 1 Lượt (Coins)", "Cửa sổ 7 Bậc Hoạt động", "Tổng Tỷ lệ Vị trí 4..7", "Chi tiết Phân bố Trọng số (Basis Points / 10.000)"],
        [
            ["Lv.1 Novice Chest", "500 Coins", "Tier 0..6 (Common -> Legendary)", "5.00% (1.20% + 0.02% đỉnh)", "COM 48%, UNC 32%, REF 15%, RAR 3.8%, ELT 1%, EPC 0.18%, LGD 0.02%"],
            ["Lv.2 Apprentice Chest", "2.000 Coins", "Tier 1..7 (Uncommon -> Mythic)", "8.00%", "UNC 42%, REF 32%, RAR 18%, ELT 5.6%, EPC 1.8%, LGD 0.52%, MYT 0.08%"],
            ["Lv.3 Veteran Chest", "8.000 Coins", "Tier 2..8 (Refined -> Ancient)", "12.00%", "REF 36%, RAR 32%, ELT 20%, EPC 8%, LGD 3%, MYT 0.85%, ANC 0.15%"],
            ["Lv.4 Warlord Chest", "25.000 Coins", "Tier 3..9 (Rare -> Divine)", "15.00%", "RAR 32%, ELT 31%, EPC 22%, LGD 10%, MYT 3.8%, ANC 1%, DIV 0.2%"],
            ["Lv.5 Sovereign Chest", "75.000 Coins", "Tier 4..10 (Elite -> Celestial)", "20.00% (Cao nhất)", "ELT 26%, EPC 29%, LGD 25%, MYT 13%, ANC 5.2%, DIV 1.4%, CLS 0.4%"],
        ],
        [3.2, 2.4, 3.6, 2.6, 5.0],
    )

    b.h1("10.2. Cơ chế Bảo hiểm Cứng 75 Lượt (Hard Pity System) & Save MTDO (0x4D54444F)")
    b.p(
        "Điểm công bằng được mong chờ nhất trong RollSingleGachaGear là bộ đếm Bảo hiểm Hard Pity 75 lượt (gachaPityCounter[5]) lưu trữ bền vững cho từng cấp rương riêng biệt "
        "trong định dạng Save MTDO (0x4D54444F). Mỗi lần quay trượt vào Vị trí 1–3, biến đếm của cấp rương đó tăng lên 1; nếu may mắn nổ tự nhiên một món đồ ở Vị trí 4..7, "
        "bộ đếm tự động đặt lại về 0. Giao diện Shop luôn hiển thị bộ đếm trực tiếp 'PITY: X / 75' kèm màu vàng/cam nổi bật từ lượt thứ 70."
    )
    b.p(
        "Khi người chơi chạm đúng ngưỡng lượt thứ 75 mà chưa có đồ cao cấp, hệ thống kích hoạt Pity Trigger ép vật phẩm rơi vào nhóm Vị trí 4..7 theo tỷ lệ chia chính xác "
        "mà người dùng yêu cầu: Vị trí thứ 4 chiếm 40.0%, Vị trí thứ 5 chiếm 35.0%, Vị trí thứ 6 chiếm 15.0% và Vị trí thứ 7 chiếm 10.0% (gồm 5% nền + 5% jackpot). "
        "Ví dụ ở Lv.5 Sovereign Chest (bắt đầu tại Elite Tier 4), Pity 75 đảm bảo ra tối thiểu Mythic (Pos 4 = 40%), Ancient (Pos 5 = 35%), Divine (Pos 6 = 15%) hoặc Celestial (Pos 7 = 10%)."
    )
    b.code_block(
        "Thuật toán Hard Pity 75 Lượt & Kẹp Trần Buff Chiến đấu (GearSystem.hpp / GameManager.hpp)",
        [
            "if (pPityCounter && ++(*pPityCounter) >= 75) {",
            "    *pPityCounter = 0; int r = rand() % 1000;",
            "    int chosenPos = (r < 400) ? 4 : (r < 750) ? 5 : (r < 900) ? 6 : 7; // 40% / 35% / 15% / 10%",
            "    rar = static_cast<uint8_t>(startTier + (chosenPos - 1));",
            "}",
            "// Anti-Powercreep Clamping trong GameManager.hpp:",
            "u->bonusDamageBuff = std::min(u->bonusDamageBuff, 2.5f); // Max +150% ATK",
            "u->bonusSpeedBuff  = std::min(u->bonusSpeedBuff, 2.0f);  // Max +100% SPD",
            "u->bonusArmorBuff  = std::min(u->bonusArmorBuff, 300.0f); // Max +300 flat ARM",
        ],
    )

    b.h1("10.3. Tái cân bằng Lính Tier A–SSS Hai Phe & Nâng Hạng Toàn bộ Ngô Gia lên SS/SSS")
    b.p(
        "Trong Beta 0.0.24, tình trạng lạm phát sức mạnh ở nhóm quân cuối game (Tier A đến SSS của cả phe Nhân loại lẫn Undead/Vampire) được hiệu chỉnh toàn diện để trả lại "
        "chiều sâu chiến thuật. Các lính Shop muộn và quân mở màn cuối (như ShopCelestialArchangel, ShopVoidStarWeaver, StageTroop100+) được điều chỉnh sát thương từ ngưỡng "
        "~1.080 xuống dải hợp lý ~580–640 cùng máu cân đối ~4.800–5.100 HP. Đồng thời, GameManager.hpp thiết lập trần cứng (Hard Buff Caps) chống cộng dồn hào quang vô hạn: "
        "bonusDamageBuff <= 2.5x (+150%), bonusSpeedBuff <= 2.0x (+100%) và bonusArmorBuff <= 300.0."
    )
    b.p(
        "Riêng đối với 32 thành viên Làng Ngô Gia (Ngô Gia Thôn — kWuRoster[32], Acts 6–7), tuân thủ tuyệt đối bản sắc lore ngôi làng ẩn sĩ tối cường: toàn bộ 32 chiến binh "
        "được GIỮ NGUYÊN 100% CHỈ SỐ CHIẾN ĐẤU GỐC (HP, Armor, Damage, ASPD, Pierce, AoE) mà không bị giảm sức mạnh chút nào, đồng thời được thăng hạng vĩnh viễn lên "
        "Tier SS (16 thành viên đầu: WuElderBao đến WuWitchQian) và Tier SSS (16 cao thủ cuối: WuDaoistHao đến WuGrandAncestor) xuyên suốt mọi pha Early/Mid/Endgame."
    )

    b.h1("10.4. 20 Nữ tướng Màn Phụ (Acts 6–7), Rework Titan Cyclops & Save MTDP (640 Slots)")
    b.p(
        "Hệ thống quân đội Acts 6–7 chào đón thêm 20 Nữ chiến binh Màn phụ hoàn toàn mới (SubMaiden01 đến SubMaiden20) nhận được khi vượt qua 20 màn phụ từ 6-1S đến 7-19S "
        "(10 màn tại Act 6 và 10 màn tại Act 7), buộc giới hạn lưu trữ phải mở rộng từ 512 lên 640 ô (UNIT_SLOT_CAP = 640 trong định dạng nhị phân mới nhất MTDP — 0x4D544450 "
        "với mảng mặt nạ 10 phần tử uint64_t purchasedTroopsMask[10]). Toàn bộ 20 nhân vật đều là nữ (isFemale = true) sử dụng vũ khí Trượng (GearWeaponKind::Staff) chia đúng tỷ lệ:"
    )
    b.bullet("19 Nữ tướng Hỗ trợ Chiến đấu (SubMaiden01 – SubMaiden19)", "Cung cấp hồi máu chủ động (+160 HP), giải hiệu ứng khống chế (xóa choáng và làm chậm) và hộ thuẫn (+25 Giáp & +20% Attack Damage).")
    b.bullet("Đúng 1 Nữ tướng Kinh tế Độc tôn (SubMaiden20 — Daoist Treasury Alchemist Maiden)", "Luyện đan hóa vàng +135G Gold mỗi 12.5 giây (đã giảm ở Beta 0.0.11 để chống lạm phát tiền bị động) kèm hào quang +25% Tốc độ & Sản lượng Tài nguyên.")
    b.p(
        "Song song với 20 Nữ tướng, lỗi cơ chế cực đoan của ColossusCyclops từ Beta 0.7.0 (đòn 10 tỷ sát thương gây choáng và hất lùi chính quân đồng đội tới 85u) được sửa dứt điểm: "
        "loại bỏ 10B one-hit và xóa sạch knockback/stun lên phe ta; thay bằng đòn nện động đất cân bằng 65.000 AoE DMG (+35% sát thương lên Boss/Mini-Boss, phá 75% Giáp và choáng địch 2.5s) "
        "kết hợp tiếng gầm Inspiring War Roar ban cho đồng minh +40% Attack Damage và +25% Move Speed trong 6.0s ở mốc chỉ số 85.000 HP / 700 Armor (hạng S+)."
    )

    b.h1("10.5. Màn hình Khởi động LoadingScreen, Phòng Co-op Wi-Fi/LAN 10 Người & Tốc độ x10")
    b.p(
        "Hoàn thiện diện mạo kỹ thuật hiện đại trong Beta 0.10.0 là nhóm tính năng Multiplayer và Tối ưu Engine được kiểm chứng trực tiếp trong main.cpp, CoopManager.hpp, "
        "AvatarLoader.hpp, Renderer3D.hpp, Audio.hpp và DiscordPresence.hpp:"
    )
    b.bullet(
        "Progressive LoadingScreen (0% -> 100%)",
        "Xóa bỏ màn hình đen khi khởi chạy: vừa mở app sẽ vào ngay màn hình tải lâu đài tiến trình từng bước qua nạp Config/Save, tổng hợp OST Nhật Bản, biên dịch OpenGL Display List, lập chỉ mục Codex/Tier và khởi tạo Winsock/Discord.",
    )
    b.bullet(
        "10-Player Wi-Fi/LAN Co-op War Rooms (CoopManager.hpp)",
        "Hệ thống mạng Winsock2 phi chặn dùng UDP Discovery Beacon (cổng 27460, magic 0x48565542 'HVUB') tự tìm phòng trên mạng Wi-Fi/LAN kết hợp máy chủ TCP (cổng 27450–27459, magic 'HVUC'). Cho phép 1 Host + tối đa 9 Guests (MAX_COOP_PLAYERS = 10) vào chung phòng bằng mã Room Code 6 ký tự, chia sẻ cùng một ngân quỹ Gold đồng đội, trong khi Host giữ quyền chọn màn, độ khó và tốc độ.",
    )
    b.bullet(
        "x10 Sub-Stepped Speed, s_unitBoxDL Display List & GDI+ AvatarLoader",
        "Nâng trần tốc độ trận đấu lên 10.0x (12 bước sub-steps/frame trong GameManager::update); đóng gói Renderer3D::drawBox vào Display List phần cứng s_unitBoxDL kết hợp Frustum Culling cho lính và hạt GL_QUADS; đồng thời AvatarLoader.hpp nạp trực tiếp 48 ảnh chân dung chất lượng cao (.jpg) từ đĩa cứng qua Windows GDI+ thành OpenGL RGBA Texture.",
    )
    b.bullet(
        "Siege Friendly Fire, Powder Keg 2.500 DMG & Nhạc Giao hưởng Nhật Bản 48 Ô nhịp",
        "Pháo thành ArtilleryShots gây thêm 45–50% sát thương lan lên đồng minh đứng quá gần tâm nổ; Thùng thuốc nổ nâng sát thương nền lên 2.500 DMG và rút ít nhất 10% Max HP của quái > 5.000 HP; Nhạc nền medieval_menu_jp.wav (48 bars Miyako-bushi) và medieval_battle_jp.wav (48 bars Hirajoshi Taiko/Shamisen) kèm âm thanh Hover/Click và kết nối Discord Rich Presence qua named pipe.",
    )

    b.table(
        ["Phân hệ Hiện đại hóa (Beta 0.10.0)", "Thông số / Giao thức Thực thi", "Tệp Nguồn Chính", "Giá trị Vận hành Thực tế"],
        [
            ["5 Chest Levels + 75 Hard Pity", "Novice 500C..Sovereign 75kC; Pos 4–7: 40/35/15/10%", "GearSystem.hpp / UpgradeManager", "Đảm bảo không bao giờ lỗ vốn Gacha vô tận"],
            ["Wu Clan SS/SSS & 20 Sub-Maidens", "32 Wu giữ 100% stat lên SS/SSS; 19 Sup + 1 Eco Staff", "Common.hpp / Unit.hpp / MTDP", "Hoàn thiện tuyến Acts 6–7 & 640 Unit Slots"],
            ["Cyclops Rework (Tier S+)", "85.000 HP, 700 ARM, 65k AoE, War Roar +40% ATK/+25% SPD", "Unit.hpp / GameManager.hpp", "Xóa lỗi one-hit 10B & stun đồng đội"],
            ["10-Player Co-op Room Engine", "UDP 27460 Discovery + TCP 27450..59, Room Code 6 ký tự", "CoopManager.hpp / MainMenu", "Chơi mạng nội bộ tới 10 chỉ huy cùng lúc"],
            ["s_unitBoxDL & Frustum Culling", "glCallList(s_unitBoxDL) + Cắt tỉa góc nhìn X/Z", "Renderer3D.hpp / GameManager", "Giảm đáng kể lời gọi glVertex vẽ khối hộp 3D"],
            ["x10 Speed & Siege/Barrel Balance", "12 sub-steps/frame; Artillery 45–50% FF; Barrel 10% MaxHP", "GameManager.hpp / Common.hpp", "Cày nhanh màn dễ ở x10; cân não đặt pháo/thùng"],
            ["GDI+ AvatarLoader & Japanese OST", "48 ảnh JPG assets/avatars + 48-bar Miyako/Hirajoshi WAV", "AvatarLoader.hpp / Audio.hpp", "Nâng tầm mỹ thuật chân dung & âm thanh dài hơi"],
        ],
        [3.8, 5.2, 3.8, 4.0],
    )

    b.h1("10.6. Tổng kết Chuỗi Tiến hóa Định dạng Save (MTD3 -> MTDP) Qua 10 Đại Phiên bản")
    b.p(
        "Một minh chứng rõ ràng nhất cho tốc độ mở rộng tính năng liên tục của Human vs Undead là lịch sử tiến hóa gồm 14 đời mã nhận dạng nhị phân trong UpgradeManager.hpp. "
        "Cấu trúc đọc nối đuôi có kiểm tra điều kiện magic >= 0x... cho phép người chơi giữ tệp medieval_save.dat từ các phiên bản rất cũ mà vẫn nâng cấp trơn tru lên phiên bản "
        "mới nhất MTDP (640 slots) mà không mất tiến độ."
    )
    b.table(
        ["Magic Header (Hex)", "Phiên bản Giới thiệu", "Dữ liệu Mở rộng Bổ sung vào Sổ cái Nhị phân"],
        [
            ["MTD3 (0x4D544433)", "Beta 0.3.0 (0.0.7)", "Lưu maxUnlockedStage (tiến độ mở khóa bản đồ 1-1..)"],
            ["MTD6 – MTDA (0x4D544441)", "Beta 0.6.0 (0.0.15–16)", "Xóa Tier 1–40 (MTD6); Mastery theo 4 độ khó; Bitmask 192-bit 120 Weapon Skins (MTDA)"],
            ["MTDB – MTDG (0x4D544447)", "Beta 0.7.0 (0.0.17–18)", "wallArcherLevel + 128 deployCounts (MTDB); Ultimates (MTDD); Auto-Save timestamp (MTDG)"],
            ["MTDH – MTDM (0x4D54444D)", "Beta 0.8.0–0.9.0 (0.0.19–22)", "384 slots (MTDH); Gear Inventory (MTDJ); 512 slots + 5 Deals (MTDL); 3 Skills + Mail + CheckIn + Cfg (MTDM)"],
            ["MTDN -> MTDO (0x4D54444F)", "Beta 0.10.0 (0.0.23)", "gachaPityCounter[3] (MTDN) nâng lên gachaPityCounter[5] cho 5 Cấp Rương"],
            ["MTDP (0x4D544450)", "Beta 0.10.0 (0.0.24)", "UNIT_SLOT_CAP = 640 (purchasedTroopsMask[10], unitDiffMasteryMask[4][10], Gear/Skill slots 512..639)"],
        ],
        [3.6, 3.8, 9.4],
    )

    b.h1("10.7. Đánh giá Chất lượng Tổng thể Phiên bản Beta 0.10.0 & Giao điểm Chương 11")
    b.p(
        "Beta 0.10.0 đưa Human vs Undead trở thành một sản phẩm 3D Tower Defense / RTS hoàn chỉnh đáng kinh ngạc nếu xét trên xuất phát điểm một tệp exe C++17 thuần không engine: "
        "640 ô đơn vị qua 12 Acts, Hệ thống Co-op LAN 10 người, FPS Gunsmith 30 khẩu súng, 6 game Casino, Xưởng Trang bị + 3 Kỹ năng Phi tuyến, 5 Cấp Rương Gacha 75-Pity và "
        "nhạc giao hưởng Nhật Bản tự tổng hợp. Tuy nhiên, chính quy mô phình to lên 50.765 dòng mã nguồn header-only trong một môi trường biên dịch đơn khối đã tích tụ "
        "nhiều nhược điểm kỹ thuật, bảo mật, đồ họa, mạng và cân bằng game — toàn bộ các nhược điểm thực tại này sẽ được mổ xẻ thẳng thắn và không che giấu tại Chương 11."
    )

    b.p(
        "Các mục 10.7B đến 10.7H dưới đây bóc tách kỹ thuật chi tiết các trụ cột của Beta 0.10.0: Rương 5 cấp & Bảo hiểm 75 lượt (MTDO), Cân bằng A–SSS & Kẹp Trần Buff, "
        "Đặc quyền Làng Ngô Gia SS/SSS, 20 Nữ tướng Màn phụ, Rework Cyclops 65K, Giao thức Co-op 10 Người (TCP/UDP) và Tối ưu hóa Render x10."
    )

    b.h1("10.7B. Kiến trúc Gacha 5 Cấp Rương, 11 Tầng RPG & Toán học Bảo hiểm 75 Lượt (MTDO)")
    b.p(
        "Tại Beta 0.9.0, hệ thống chỉ có 3 loại rương với cửa sổ độ hiếm hẹp khiến người chơi khó tiếp cận trang bị cao cấp một cách công bằng. Beta 0.10.0 tái thiết kế toàn bộ "
        "GearSystem.hpp (547 dòng) lên 5 Cấp Rương Gacha (Level 1 Novice 500 Coins -> Level 5 Sovereign 75.000 Coins), mỗi rương phủ đúng một cửa sổ trượt 7 tầng trong tổng số "
        "11 tầng độ hiếm chuẩn RPG: Common (0), Uncommon (1), Refined (2), Rare (3), Elite (4), Epic (5), Legendary (6), Mythic (7), Ancient (8), Divine (9) và Celestial (10)."
    )
    b.code_block(
        "Thuật toán Hard Pity 75 Lượt Độc lập Theo Cấp Rương (GearSystem.hpp / UpgradeManager.hpp)",
        [
            "// Lưu trữ bền vững trong MTDO (0x4D54444F): int gachaPityCounter[5];",
            "gachaPityCounter[chestIdx]++;",
            "if (gachaPityCounter[chestIdx] >= 75) {",
            "    // Kích hoạt Bảo hiểm Cứng: Ép rơi vào Vị trí 4..7 của cửa sổ 7-tier thuộc rương đó",
            "    // Phân bổ trọng số chính xác: Pos 4 (40%) | Pos 5 (35%) | Pos 6 (15%) | Pos 7 (10%)",
            "    int r = rng % 100;",
            "    int localPos = (r < 40) ? 3 : (r < 75) ? 4 : (r < 90) ? 5 : 6;",
            "    outRarity = clampRarity(baseTierOfChest + localPos);",
            "    gachaPityCounter[chestIdx] = 0; // Reset bộ đếm rương này ngay sau khi nổ",
            "}",
        ],
    )
    b.p(
        "Trong hiển thị giao diện (GachaLayout), màn hình thích ứng tự động theo chiều rộng viewport: từ >= 1150px bày trọn cả 5 rương song song trên cùng một hàng để người chơi "
        "dễ so sánh mức giá 500–75.000 Coins và tiến độ 'PITY: X / 75' (đổi sang màu vàng cam hổ phách từ mốc 70+); dưới 1150px (như 1024x600) tự chuyển thành cụm 3 rương kèm mũi tên < / >."
    )

    b.h1("10.7C. Cân bằng Chống Powercreep Tier A–SSS & Giữ Nguyên Sức mạnh Ngô Gia SS/SSS")
    b.p(
        "Qua thực nghiệm từ Beta 0.8.0–0.9.0, các đơn vị cuối game (Tier A tới SSS ở cả phe Nhân loại lẫn phe Undead/Vampires) như ShopCelestialArchangel, ShopVoidStarWeaver "
        "hay StageTroop100+ từng đạt ngưỡng ~1.080 ATK, kết hợp với việc cộng dồn vô hạn aura từ WarDrummer, Bannerman và Support gây ra lạm phát sát thương mất kiểm soát. "
        "Beta 0.10.0 áp đặt hai biện pháp kỹ thuật song hành trong Common.hpp và GameManager.hpp:"
    )
    b.table(
        ["Đối tượng Điều chỉnh (Beta 0.10.0)", "Thông số Trước Cân bằng", "Thông số Sau Cân bằng", "Nguyên tắc Bảo vệ / Mục tiêu"],
        [
            ["Nhóm A–SSS Nhân & Quái thường", "Tới ~1.080 ATK, cộng dồn không giới hạn", "Điều tiết về ~580–640 ATK / 4.8k–5.1k HP", "Kéo dài nhịp giao tranh chiến thuật, tránh one-shot"],
            ["Kẹp Trần Buff Đội hình (Clamping)", "Không giới hạn tổng cộng hưởng aura", "DMG <= 2.5x (+150%), SPD <= 2.0x, ARM <= 300", "Chặn lỗi nhân buff quá mức khi xếp 10 Support"],
            ["32 Huyền thoại Làng Ngô Gia (kWuRoster)", "Hạng A+..SS, giữ bộ 9 skill + Zero-Buff", "100% STAT GỐC GIỮ NGUYÊN; Thăng SS & SSS", "16 vị đầu SS, 16 vị cuối SSS — tôn vinh truyền thuyết"],
            ["Colossus Cyclops (Stage 5-1+)", "Lỗi 10 Tỷ DMG + Hất văng đồng đội 85u", "65.000 AoE (+35% vs Boss, 75% Armor Shred, 2.5s Stun)", "Bỏ friendly knockback; thêm War Roar +40% ATK đồng minh"],
        ],
        [4.0, 4.0, 4.8, 4.0],
    )

    b.h1("10.7D. Đội ngũ 20 Nữ tướng Màn phụ (Acts 6–7): 19 Support & 1 Economy Alchemist")
    b.p(
        "Để lấp đầy 20 màn phụ tách nhánh từ Stage 6-1S đến 7-19S (lưu mở khóa an toàn trong chuẩn MTDP 640 slots — 0x4D544450), trò chơi giới thiệu 20 nữ tướng mới "
        "(SubMaiden01 đến SubMaiden20), toàn bộ có cờ isFemale = true và sử dụng chung khung khóa vũ khí GearWeaponKind::Staff để tái sử dụng hiệu quả hệ thống trang bị hiện hành. "
        "Phân công chức năng được khóa chặt đúng 19:1: 19 nữ tướng đầu (SubMaiden01..19) giữ vai trò Support chiến đấu (hồi +160 HP, giải choáng/chậm Cleanse, cộng +25 Armor "
        "và +20% ATK), riêng nữ tướng cuối cùng SubMaiden20 (Daoist Treasury Alchemist Maiden) giữ vai trò Kinh tế (ECO) độc nhất tạo +320 Gold mỗi 5.0 giây kèm hào quang +25% Speed."
    )

    b.h1("10.7E. Kiến trúc Mạng Co-op Wi-Fi/LAN 10 Người (CoopManager.hpp — 908 Dòng)")
    b.p(
        "Điểm nhấn kỹ thuật đột phá nhất biến HvU từ game chơi đơn sang trải nghiệm đồng đội là CoopManager.hpp: vận hành theo mô hình Host-Authoritative qua Winsock2 TCP "
        "(10 cổng 27450–27459 phục vụ 1 Host + tối đa 9 Guests) kết hợp giao thức dò tìm phòng LAN UDP Broadcast (cổng 27460, magic 0x48565542 'HVUB' phát mỗi 0.40s). "
        "Host đóng vai trò máy chủ mô phỏng thực tế toàn bộ VA CHẠM, Wave, Vàng chung (sharedGold) và tốc độ game Speed, sau đó đóng gói gói tin CoopStateSync & CoopUnitBatch "
        "(magic 0x48565543 'HVUC', #pragma pack(1)) truyền cho 9 máy khách hiển thị mượt mà; mọi thao tác thả quân từ Khách gửi ngược về Host qua gói CoopDeployReq."
    )

    b.h1("10.7F. Đường ống Khởi động LoadingScreen, Display List s_unitBoxDL, Tốc độ 10.0x & OST Nhật")
    b.p(
        "Ở tầng Engine lõi (Renderer3D.hpp, Audio.hpp, AvatarLoader.hpp, DiscordPresence.hpp, main.cpp), Beta 0.10.0 hoàn tất bốn mảnh ghép tối ưu hóa: "
        "(1) GameScreen::LoadingScreen hiển thị thanh tiến trình 0%->100% tuần tự hóa việc đọc MTDP, tổng hợp nhạc nền Nhật Bản 48 ô nhịp (Miyako-bushi Menu & Hirajoshi Battle), "
        "biên dịch s_unitBoxDL và kết nối Named Pipe \\\\.\\pipe\\discord-ipc-0; (2) Cache khối hộp drawBox vào Display List OpenGL s_unitBoxDL kèm Frustum Culling cắt tỉa "
        "hạt/lính ngoài màn hình; (3) Mở khóa thanh tốc độ lên 10.0x bằng thuật toán chia nhỏ bước thời gian cố định (12 sub-steps/frame) chống xuyên va chạm; "
        "(4) Chỉnh sửa Siege Artillery gây 45–50% Friendly Fire, nâng Explosive Barrel lên 2.500 DMG (>= 10% Max HP lên Boss > 5.000 HP) và nạp ảnh GDI+ JPEG cho 48 đơn vị chủ chốt."
    )

    b.h1("10.7G. Phân tích Kinh tế Học 5 Cấp Rương Gacha & Xác suất Kỳ vọng (Expected Value)")
    b.p(
        "Việc nâng từ 3 rương (500 / 2.5k / 10k Coins) ở Beta 0.9.0 lên 5 cấp rương phủ trọn 11 tầng phẩm chất (Common..Celestial) tại Beta 0.10.0 giải quyết triệt để cảm giác 'tụt hẫng' "
        "khi chuyển từ đầu game sang endgame. Dưới đây là mô hình toán học phân rã cửa sổ 7-tier của từng rương cùng chi phí tối đa trong kịch bản xui nhất chạm mốc Bảo hiểm 75 (Hard Pity):"
    )
    b.table(
        ["Cấp Rương (Chest Level)", "Giá 1 Lượt Quay", "Cửa sổ 7 Tier Phủ Sóng", "Tổng Tỷ lệ Pos 4–7 Tự nhiên", "Chi phí Chạm Trần 75 Pity"],
        [
            ["Lv.1: Novice Chest", "500 Coins", "Tier 0..6 (Common -> Legendary)", "5.00% (RAR 3.8..LGD 0.02%)", "37.500 Coins (tối đa 75 lượt)"],
            ["Lv.2: Apprentice Chest", "2.000 Coins", "Tier 1..7 (Uncommon -> Mythic)", "8.00% (ELT 5.6..MYT 0.08%)", "150.000 Coins (tối đa 75 lượt)"],
            ["Lv.3: Veteran Chest", "8.000 Coins", "Tier 2..8 (Refined -> Ancient)", "12.00% (EPC 8.0..ANC 0.15%)", "600.000 Coins (tối đa 75 lượt)"],
            ["Lv.4: Warlord Chest", "25.000 Coins", "Tier 3..9 (Rare -> Divine)", "15.00% (LGD 10..DIV 0.20%)", "1.875.000 Coins (tối đa 75 lượt)"],
            ["Lv.5: Sovereign Chest", "75.000 Coins", "Tier 4..10 (Elite -> Celestial)", "20.00% (MYT 13..CLS 0.40%)", "5.625.000 Coins (tối đa 75 lượt)"],
        ],
        [3.4, 2.6, 4.0, 3.6, 3.2],
    )
    b.p(
        "Công thức phân chia khi nổ Pity tại lượt 75 tuân thủ chính xác tỷ lệ 40% (Vị trí 4), 35% (Vị trí 5), 15% (Vị trí 6) và 10% (Vị trí 7 — gồm 5% nền cộng 5% jackpot dồn từ tổng 100%). "
        "Như vậy, ngay cả người chơi thiếu may mắn nhất khi mở Sovereign Chest ở lượt 75 vẫn chắc chắn nhận được ít nhất đồ Mythic (40%), Ancient (35%), Divine (15%) hoặc Celestial (10%)."
    )

    b.h1("10.7H. Thẩm định Đội hình 20 Nữ tướng Màn phụ (6-1S..7-19S) & Tái thiết kế Cyclops")
    b.p(
        "Hai mươi nữ tướng SubMaiden01..20 mở rộng cấu trúc chiến dịch Acts 6–7 theo chiều ngang (optional branching sub-stages): người chơi không bắt buộc phải qua toàn bộ 20 màn phụ "
        "để mở 8-1, nhưng mỗi màn phụ thắng sẽ thưởng trực tiếp một nữ chiến binh pháp trượng (GearWeaponKind::Staff). Cơ cấu 19 Support + 1 Economy (SubMaiden20) bảo đảm đội hình chính "
        "có đủ nguồn hồi máu (+160 HP), thanh tẩy choáng/làm chậm của Cương thi & Ma cà rồng, cộng +25 Giáp và +20% ATK (bị kẹp trần ở 2.5x tổng hợp) — trong khi SubMaiden20 đúc +320G/5s "
        "nhằm giảm gánh nặng cho Miner ở các màn không có mỏ quặng gần cổng."
    )
    b.p(
        "Cùng lúc đó, ColossusCyclops được gỡ bỏ hoàn toàn lỗi cũ (đòn đánh 10 tỷ DMG gây lỗi cân bằng và shockwave hất văng quân ta). Phiên bản mới mang thông số chuẩn mực của hạng S+: "
        "85.000 HP, 700 Giáp, đòn dậm đất 65.000 AoE (+35% sát thương lên Boss/Mini-Boss, xé 75% Giáp địch và choáng 2.5s) kết hợp Tiếng Gầm Khích Lệ (Inspiring War Roar) cộng +40% ATK "
        "và +25% Tốc chạy trong 6.0 giây cho đồng đội đứng cạnh thay vì hất văng họ."
    )

    b.h1("10.7I. Phân tích Luồng Mạng Co-op 10 Người (Host-Authoritative Winsock2) & Sub-stepping x10")
    b.p(
        "Cấu trúc mạng trong CoopManager.hpp (908 dòng) lựa chọn kiến trúc tập trung vào máy Host (Host-Authoritative Simulation) thay vì mô hình Lockstep P2P truyền thống vốn rất dễ "
        "mất đồng bộ (desync) khi tồn tại phép chia dấu phẩy động hay rand(). Toàn bộ 10 máy trong phòng dùng chung một quỹ Vàng (sharedGold) kích thích sự phối hợp chặt chẽ: "
        "một số người chơi chuyên đặt Miner/Mint kiếm vàng, số khác chuyên cầm Tướng WASD hoặc thả HeavyKnight & Hỗ trợ giữ hai cánh cổng."
    )
    b.code_block(
        "Chu kỳ Đồng bộ Sub-stepping 10.0x & Replication Co-op Trong main.cpp / GameManager.hpp",
        [
            "// 1. Giới hạn dt tối đa để tránh nhảy xuyên vật thể khi tốc độ đẩy lên 10.0x:",
            "float scaledDt = rawDt * battleSpeedScale; // battleSpeedScale in [0.5f .. 10.0f]",
            "int subSteps = (scaledDt > 0.08f) ? 12 : std::max(1, (int)std::ceil(scaledDt / 0.016f));",
            "float stepDt = scaledDt / (float)subSteps;",
            "for (int s = 0; s < subSteps; ++s) stepSimulation(stepDt);",
            "// 2. Mạng Co-op 10 Người: UDP Broadcast cổng 27460 (0x48565542) + TCP cổng 27450..27459 (0x48565543)",
        ],
    )
    b.p(
        "Kết hợp với việc đưa vòng lặp hộp 3D drawBox vào Display List s_unitBoxDL, kích hoạt GL_NORMALIZE và cắt tỉa Frustum Culling các vật thể nằm ngoài khung nhìn camera, "
        "Beta 0.10.0 cho phép đẩy tốc độ trận đấu lên gấp 10 lần (10.0x) mà đạn pháo vẫn va chạm chuẩn và CPU không bị ngập lụt bởi hàng chục nghìn lệnh glBegin/glVertex3f rời rạc."
    )

    b.h1("10.8. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-10.01", "5 Cấp Rương & GachaLayout", "Mở Tab Gear Chests tại 1920x1080 và 1024x600", "Hiện đủ 5 rương ở 1080p; hiện 3 rương kèm nút < / > ở 600p"],
            ["QA-10.02", "Hard Pity 75 Lượt & Tỷ lệ Chia", "Quay đủ 75 lượt trên Lv.5 Sovereign Chest (trường hợp xui)", "Lượt 75 nổ chắc chắn Pos 4..7 (Mythic..Celestial) theo 40/35/15/10%"],
            ["QA-10.03", "RPG Tier Naming (Common..Celestial)", "Mở mọi cấp rương và kiểm tra nhãn thẻ + bảng rate", "Hiển thị đúng COM, UNC, REF, RAR*, ELT*, EPC*, LGD*, MYT*, ANC*, DIV*, CLS*"],
            ["QA-10.04", "Clamping Buff 2.5x / 2.0x / 300", "Chồng WarDrummer + Bannerman + Cyclops War Roar + Maidens", "bonusDamageBuff kẹp ở 2.5x; bonusSpeedBuff kẹp ở 2.0x; Armor <= 300"],
            ["QA-10.05", "Wu Clan 100% Stat & SS/SSS", "Kiểm tra Tier List (ALL/EARLY/MID/END) cho 32 Ngô Gia", "16 quân đầu hạng SS, 16 quân cuối hạng SSS; thông số gốc giữ 100%"],
            ["QA-10.06", "20 Sub-Stage Maidens (6-1S..7-19S)", "Kiểm tra SubMaiden01..19 (Support) và SubMaiden20 (Eco)", "Đều là nữ cầm Staff; 19 Support hồi/cleanse; SubMaiden20 đúc +320G/5s"],
            ["QA-10.07", "Cyclops Rework 65K & War Roar", "Triệu hồi Cyclops cạnh 10 Knight đang giao tranh", "Địch ăn 65k AoE & choáng 2.5s; đồng đội KHÔNG bị văng, nhận +40% ATK"],
            ["QA-10.08", "Save MTDP 640 Slots Backward", "Nạp file save MTDO cũ lên bản Beta 0.10.0 rồi lưu lại", "Giữ nguyên Pity/Đồ/Vàng cũ và mở rộng chuẩn xác lên MTDP 640 slots"],
            ["QA-10.09", "Co-op 10-Player LAN & Room Code", "Host mở phòng 6 ký tự trên LAN; 2–9 Guests nhập mã vào", "UDP Beacon thấy phòng; sai mã/đầy 10 bị từ chối; Gold chia sẻ chung"],
            ["QA-10.10", "x10 Speed & s_unitBoxDL Culling", "Kéo speed lên 10.0x ở màn Act 6 đông quân", "12 sub-steps chạy ổn định; Frustum culling cắt các hạt/lính ngoài tầm"],
            ["QA-10.11", "Siege FF & Barrel 10% Max HP", "Bắn pháo gần Knight và ném Thùng vào Boss > 5.000 HP", "Pháo gây 45–50% splash lên ta; Thùng rút >=10% Max HP Boss"],
            ["QA-10.12", "LoadingScreen & GDI+ Avatars", "Khởi chạy HvU.exe từ đầu và mở Deck/TomeOfLore", "Thanh tải chạy 0->100%; 48 ảnh .jpg GDI+ hiển thị sắc nét"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("10.8B. Giải phẫu Bộ 11 Tầng Hiếm RPG & Tương thích Ngược Enum Black..Rainbow")
    b.p(
        "Trong quá trình nâng cấp hệ thống Gacha từ Beta 0.9.0 lên Beta 0.10.0, một thách thức kỹ thuật quan trọng là làm sao đổi toàn bộ nhãn phẩm chất hiển thị "
        "sang chuẩn RPG hiện đại (Common, Uncommon, Refined, Rare, Elite, Epic, Legendary, Mythic, Ancient, Divine, Celestial) mà không phá vỡ hàng trăm dòng code "
        "vẽ màu sắc, lọc trang bị và đọc save cũ MTDJ..MTDN vốn sử dụng enum màu cũ (Black..Rainbow). Giải pháp trong GearSystem.hpp cực kỳ gọn gàng: giữ nguyên "
        "các định danh giá trị số học cũ làm enum alias song song với bảng chuỗi chuẩn hóa 11 tên mới và nhãn rút gọn (COM..CLS*)."
    )
    b.table(
        ["Bậc Rarity (0..10)", "Tên Chuẩn RPG (0.10.0)", "Nhãn Thẻ UI", "Alias Cũ (0.9.0)", "Phạm vi Rương Mở Được"],
        [
            ["Tier 0 – 2", "Common / Uncommon / Refined", "COM / UNC / REF", "Black..Blue aliases", "Rương Lv.1 Novice -> Lv.3 Veteran"],
            ["Tier 3 – 5", "Rare / Elite / Epic", "RAR* / ELT* / EPC*", "Purple..Gold aliases", "Rương Lv.1 -> Lv.5 Sovereign (vị trí nền)"],
            ["Tier 6 – 8", "Legendary / Mythic / Ancient", "LGD* / MYT* / ANC*", "Red..Crimson aliases", "Rương Lv.1 (pos 7) -> Lv.5 (pos 3–5); Pity Pos 4–6"],
            ["Tier 9 – 10", "Divine / Celestial", "DIV* / CLS*", "Prismatic / Rainbow", "Chỉ nổ tại Pos 7 (Lv.4 Warlord) & Pos 6–7 (Lv.5 Sovereign)"],
        ],
        [2.4, 4.0, 3.2, 3.2, 4.0],
    )

    b.h1("10.8C. Kiến trúc Nạp Ảnh GDI+ (AvatarLoader.hpp) & Display List s_unitBoxDL (Renderer3D.hpp)")
    b.p(
        "Để giảm tải cho quá trình kết xuất OpenGL 1.x trên các máy tính văn phòng/laptop phổ thông khi chạy ở tốc độ 10.0x hoặc khi hiển thị hàng chục thẻ bài "
        "cùng lúc trên màn hình Tier List / Shop, Beta 0.10.0 hoàn thiện cặp đôi tối ưu hóa phần cứng: (1) AvatarLoader.hpp sử dụng Windows GDI+ (Gdiplus::Bitmap) "
        "giải mã trực tiếp các tệp .jpg độ phân giải cao trong assets/avatars/, lật trục dọc phù hợp chuẩn glTexCoord2f của OpenGL và đẩy thẳng lên VRAM cho 48 đơn vị "
        "chủ lực (ZombieQueen, Knight, HeavyKnight, 5 Tướng WASD...); (2) Renderer3D.hpp đóng gói hình học hộp đơn vị chuẩn (drawBox) vào Display List biên dịch sẵn "
        "trên driver GPU mang tên s_unitBoxDL kết hợp glEnable(GL_NORMALIZE) và View-Box Frustum Culling."
    )

    b.h1("10.8D. Điều chỉnh Giao chiến Siege Friendly Fire (45–50%) & Thùng Thuốc Nổ 2.500 / 10% HP")
    b.p(
        "Bên cạnh sức mạnh của 20 Nữ tướng Màn phụ và 32 Ngô Gia SS/SSS, Beta 0.10.0 khôi phục chiều sâu chiến thuật vị trí thông qua hai chỉnh sửa sát thương diện rộng: "
        "đạn Pháo cối Tường thành (ArtilleryShot) nay gây 45%–50% sát thương lan lên chính quân ta nếu người chơi ném bừa vào giữa đám cận chiến — ép người chơi phải chọn góc "
        "bắn vào lưng đội hình địch thay vì nã đại bác thẳng đầu Knight; đồng thời Explosive Barrel được tăng sát thương cơ bản lên 2.500 DMG và luôn rút ít nhất 10% tổng máu tối đa "
        "(maxHp) đối với mọi Boss/Quái > 5.000 HP, biến Thùng thuốc nổ thành công cụ phá giáp mở giao tranh đầy uy lực."
    )

    b.h1("10.8E. Hệ thống Nhạc Giao hưởng Nhật Bản 48 Ô Nhịp & Tích hợp Discord Rich Presence")
    b.p(
        "Thay vì chỉ lặp vòng nhạc Trung cổ ngắn, Audio.hpp mở rộng tổng hợp giai điệu lên chuẩn 48 ô nhịp (48 bars) lấy cảm hứng âm hưởng Á Đông cho bối cảnh Làng Ngô Gia "
        "và Bách khoa Cương thi: Sảnh chính dùng âm giai Miyako-bushi du dương (`medieval_menu_jp.wav`), còn Chiến trường dùng âm giai Hirajoshi kết hợp bộ gõ trống Taiko "
        "và đàn gảy Shamisen (`medieval_battle_jp.wav`), đi kèm bộ lọc chống spam âm thanh Hover (SfxId::Hover debounce) và âm thanh bấm nút SfxId::UiClick. Song song đó, "
        "DiscordPresence.hpp (236 dòng) kết nối tới Named Pipe cục bộ `\\\\.\\pipe\\discord-ipc-0` giúp hiển thị trạng thái màn đang chơi, độ khó và phòng Co-op lên hồ sơ Discord."
    )

    b.h1("10.8F. Phân tích Kỹ thuật Định dạng Save MTDO -> MTDP (640 Slots) & Tương thích Ngược")
    b.p(
        "Trong giai đoạn Beta 0.10.0, hệ thống lưu trữ tại UpgradeManager.hpp trải qua hai lần nâng cấp then chốt liên hoàn để hỗ trợ trọn vẹn 5 Cấp Rương Pity 75 và mở rộng kho đơn vị "
        "lên mức trần 640 slots (phủ kín 12 Acts, 40 Shop Units cũ, 21 Shop Eco Units mới, 32 Ngô Gia và 20 Nữ tướng Màn phụ):"
    )
    b.table(
        ["Phiên bản Save", "Dung lượng & Cấu trúc Dữ liệu Mới", "Cơ chế Bảo vệ Khi Đọc File Cũ (MTD3..MTDN)"],
        [
            ["MTDO (0x4D54444F)", "Mảng int gachaPityCounter[5] lưu độc lập bộ đếm 0..74 của cả 5 Cấp Rương", "Nếu nạp file MTDN cũ (3 rương), 3 bộ đếm đầu được kế thừa sang Rương 1–3; Rương 4–5 khởi tạo 0"],
            ["MTDP (0x4D544450)", "Mở rộng UNIT_SLOT_CAP = 640 (purchasedTroopsMask[10], unitDiffMasteryMask[4][10], skill/gear 512..639)", "Vòng lặp giải mã đọc chính xác số word cũ của 512 slots (8 uint64_t) rồi nối tiếp không ghi đè vùng mới"],
        ],
        [3.4, 6.8, 6.6],
    )

    b.h1("10.8G. Kiểm toán Luồng Khởi tạo LoadingScreen & Đồng bộ 5 Thành phần Khởi động")
    b.p(
        "Việc bổ sung hàng trăm đơn vị, hai bản nhạc Nhật Bản 48 ô nhịp (Miyako-bushi & Hirajoshi), 48 ảnh chân dung GDI+ (.jpg) và biên dịch Display List s_unitBoxDL khiến thời gian "
        "chuẩn bị trước khi vào Main Menu kéo dài hơn so với các bản beta đầu. GameScreen::LoadingScreen giải quyết điểm nghẽn UX này bằng một màn hình nạp trực quan chạy từ 0% tới 100%, "
        "thông báo rõ ràng từng pha nạp: đọc hvu_settings.cfg & MTDP -> tổng hợp WAV PCM -> biên dịch Display List -> nạp 48 texture GDI+ AvatarLoader -> khởi động Winsock2 & Discord Pipe."
    )

    b.h1("10.8H. Đối chiếu Tổng thể Sự Cân bằng Của Hệ sinh thái 640 Đơn vị Tại Đỉnh Beta 0.10.0")
    b.p(
        "Ở góc độ thiết kế cân bằng meta cuối kỳ, Beta 0.10.0 tạo được một 'tam giác sức mạnh' hợp lý hiếm thấy sau khi sửa lỗi Cyclops và làm phẳng nhóm Tier A–SSS thường: "
        "(1) Lính thường và Tinh nhuệ (được hỗ trợ bởi 19 Nữ tướng Support + Buff kẹp trần <= 2.5x DMG / <= 2.0x SPD / <= 300 ARM + Đồ 6 món & 3 Kỹ năng) giữ vai trò xương sống "
        "rẻ, đông đảo ở mọi màn Campaign; (2) 32 Huyền thoại Làng Ngô Gia (bảo toàn 100% stat gốc và đẩy lên SS/SSS) đóng vai trò át chủ bài cô độc miễn buff ngoại lai ở Acts 6–7+; "
        "và (3) 5 Đại Tướng WASD + Colossus Cyclops (65K AoE + War Roar +40% ATK) cùng Tường thành/Pháo cối Friendly Fire (45–50%) & Thùng 2.500/10% Max HP đòi hỏi người chơi "
        "điều khiển chiến thuật thực sự chứ không thể treo máy thụ động."
    )

    b.h1("10.8I. Phân tích Chi tiết Giao thức Mạng Co-op 10 Người (`CoopManager.hpp`)")
    b.p(
        "Một trong những bước tiến kỹ nghệ ấn tượng nhất ở Beta 0.10.0 là kiến trúc Co-op không phụ thuộc máy chủ trung tâm bên ngoài (Zero-Server LAN Architecture) trong CoopManager.hpp (908 dòng). "
        "Hệ thống chia làm hai kênh Winsock2 song song chạy non-blocking trên vòng lặp chính:"
    )
    b.table(
        ["Thành phần Mạng (`CoopManager.hpp`)", "Cổng & Giao thức", "Định dạng Gói tin (#pragma pack(1))", "Cơ chế Vận hành & Xử lý Lỗi"],
        [
            ["Phát Hiện Phòng Tự động (Discovery)", "UDP Broadcast Port 27460", "CoopDiscoveryBeacon (Magic 0x48565542 'HVUB')", "Host phát tín hiệu phòng kèm Room Code 6 ký tự mỗi 0.40s trên LAN/Wi-Fi"],
            ["Kết nối & Tham gia Phòng", "TCP Ports 27450 – 27459", "CoopJoinReq / JoinAck (Magic 0x48565543 'HVUC')", "Kiểm tra khớp Room Code 6 chữ số & giới hạn trần MAX_COOP_PLAYERS = 10"],
            ["Đồng bộ Hàng đợi & Vào Trận", "TCP Host -> 9 Guests", "CoopRosterSync / MatchStart", "Host quyết định Stage, Độ khó, Speed 0.5–10.0x; khóa danh sách tối đa 10 ô"],
            ["Thả Quân Qua Mạng (Deploy RPC)", "TCP Guest -> Host", "CoopDeployReq (unitTypeId, x, z, slot)", "Host kiểm tra sharedGold chung; nếu đủ mới gọi quân thật để chống trùng lặp"],
            ["Truyền Tải Trạng thái Sân đấu", "TCP Host -> 9 Guests", "CoopStateSync + CoopUnitBatch[]", "Gửi tọa độ X/Z, HP, trạng thái animation & sharedGold đồng bộ 10 màn hình"],
        ],
        [3.8, 3.0, 4.6, 5.4],
    )

    b.h1("10.8J. Kiểm toán Cơ chế Sub-stepping Tốc độ 10.0x & Cắt Tỉa Frustum (`Renderer3D`)")
    b.p(
        "Trong các game chiến thuật viết bằng C++, việc nhân trực tiếp biến `dt` lên 10.0 lần (`gameSpeed = 10.0f`) thường gây ra thảm họa vật lý: mũi tên bay xuyên qua người lính "
        "trong một khung hình, lực đẩy Boids văng quân ra ngoài bản đồ hoặc bộ đếm tấn công bỏ qua một chu kỳ. Beta 0.10.0 áp đặt vòng lặp chia nhỏ bước thời gian (Fixed Sub-stepping) "
        "tối đa 12 bước phụ mỗi khung hình trong `GameManager::update`, bảo đảm bước thời gian vật lý nội bộ `stepDt` không bao giờ vượt ngưỡng nguy hiểm."
    )
    b.p(
        "Song song với sub-stepping CPU, đường ống đồ họa 3D áp dụng Display List biên dịch sẵn (`s_unitBoxDL` kết hợp `glEnable(GL_NORMALIZE)`) cho hàng nghìn hình hộp kiến trúc "
        "và thân nhân vật, đồng thời kích hoạt kiểm tra cắt tỉa vùng nhìn (View-Box Frustum Culling) đối với hạt hiệu ứng và đơn vị nằm ngoài khung camera — giúp giữ ổn định "
        "hiệu năng ngay cả khi người chơi đẩy tốc độ 10.0x trong những màn đông quân Act VI–XII."
    )

    b.h1("10.8K. Hồ sơ Chiến thuật Bộ Đôi Thay đổi Lớn: 20 Nữ tướng Màn phụ & Cyclops Rework")
    b.table(
        ["Thực thể / Nhóm Mới Beta 0.10.0", "Nguồn Mở khóa & Số lượng", "Chỉ số / Kỹ năng Đã Xác minh Trong Code", "Tác động Meta Cuối kỳ"],
        [
            ["19 Support Maidens (SubMaiden01..19)", "Các màn phụ 6-1S..7-17S (Acts 6–7)", "Staff lock, isFemale=true; Hồi +160 HP, Cleanse, +25 ARM, +20% ATK", "Giúp giữ đội hình trước trạng thái Stun/Hạn hán của Cương thi"],
            ["1 Economy Maiden (SubMaiden20)", "Màn phụ 7-19S (Treasury Alchemist)", "Staff lock, isFemale=true; Đúc +320G/5.0s + Aura +25% Speed/Resource", "Nguồn kinh tế độc lập không phụ thuộc vị trí mỏ quặng"],
            ["Colossus Cyclops Rework (Tier S+)", "Mở khóa Act V+ (85k HP / 700 ARM)", "65.000 AoE (+35% vs Boss, 75% Armor Shred, 2.5s Stun) + War Roar +40% ATK", "Bỏ lỗi 10 tỷ DMG & hất văng quân ta; thành Thủ lĩnh Tác chiến mẫu mực"],
            ["32 Wu Clan Legends (Elevation)", "Acts 6–7 (StageTroop017..048)", "100% stat gốc nguyên vẹn; Nâng cấp Tier List lên 16 SS & 16 SSS", "Khẳng định vị thế đỉnh cao võ học phương Đông bên cạnh buff 2.5x/2.0x"],
        ],
        [4.0, 3.4, 5.2, 4.2],
    )

    b.h1("10.8L. Khảo sát Cân bằng Chung Tại Điểm Đỉnh Beta 0.10.0 Trước Khi Phản biện Chương 11")
    b.p(
        "Với sự hoàn thiện của MTDP 640 slots, 5 Cấp Rương Hard Pity 75 lượt (MTDO), Kẹp Trần Buff (2.5x DMG / 2.0x SPD / 300 ARM), 20 Nữ tướng Màn phụ, Co-op LAN 10 Người "
        "và bản nhạc giao hưởng Nhật Bản 48 ô nhịp, Beta 0.10.0 đại diện cho trạng thái hoàn chỉnh nhất về mặt tính năng của dự án HvU. Tuy nhiên, như mọi hệ thống phần mềm "
        "mở rộng nhanh qua nhiều thế hệ bản vá, càng nhiều tính năng tích hợp trên một kiến trúc nền tảng cũ càng bộc lộ nhiều vấn đề kỹ thuật cần thẳng thắn đối diện — "
        "tất cả 12 nhóm nhược điểm thực tế đó sẽ được kiểm toán không khoan nhượng tại Chương 11."
    )

    b.h1("10.8M. Phân tích Chi tiết Luật Cân bằng Làng Ngô Gia (SS/SSS) & Buff Clamping")
    b.p(
        "Cuộc tái cân bằng tại Beta 0.10.0 giải quyết cùng lúc hai cực đối lập của hệ sinh thái 640 đơn vị: một mặt hạ nhiệt sức mạnh cơ bản và hiệu ứng chồng buff của nhóm Tier A–SSS "
        "thông thường (chặn trần `bonusDamageBuff <= 2.5x`, `bonusSpeedBuff <= 2.0x`, `bonusArmorBuff <= 300.0` trong `GameManager.hpp`, hạ nhóm ~1.080 ATK xuống ~580–640 ATK); "
        "mặt khác thực hiện đúng cam kết lore với 32 Huyền thoại Làng Ngô Gia (`kWuRoster[32]`): giữ nguyên 100% thông số gốc và bộ 9 kỹ năng cô độc Zero-Buff, đồng thời nâng "
        "hạng chính thức trên Bảng Xếp hạng `GetUnitTierRank` / `GetUnitTierRankForPhase` lên bậc `SS` (16 thành viên đầu) và `SSS` (16 thành viên sau)."
    )
    b.table(
        ["Trục Cân bằng Beta 0.10.0", "Ngưỡng Kiểm soát Mới", "Cơ chế Bảo vệ Cân bằng Trong Trận"],
        [
            ["Trần Sát thương Đồng minh", "bonusDamageBuff <= 2.5x (+150%)", "Ngăn cộng dồn vô hạn từ WarDrummer + Bannerman + Cyclops War Roar + Maidens"],
            ["Trần Tốc độ Đánh / Chạy", "bonusSpeedBuff <= 2.0x (+100%)", "Giữ animation bước chân & chu kỳ tấn công không vượt tần số sub-stepping"],
            ["Trần Giáp Cộng thêm", "bonusArmorBuff <= 300.0", "Đảm bảo Boss Act VI–XII & Cương thi Kim Giáp vẫn gây được áp lực sát thương"],
            ["Đặc quyền Làng Ngô Gia", "100% Stat gốc; 16 SS + 16 SSS", "Chỉ cho phép Max 1 active trên sân & miễn mọi hào quang ngoại lai"],
        ],
        [4.2, 4.4, 8.2],
    )

    b.h1("10.8N. Thẩm định Kinh nghiệm Mạng Co-op 10 Người & Đường ống Tài sản GDI+")
    b.p(
        "Sự phối hợp giữa Phòng Co-op 10 người (`CoopManager.hpp`: 1 Host mô phỏng + 9 Guests kết nối qua TCP `27450–27459` và dò phòng UDP Broadcast `27460`), GDI+ `AvatarLoader` "
        "(nạp trực tiếp 48 chân dung JPEG rõ nét ngay tại `LoadingScreen`) và bản nhạc giao hưởng Nhật Bản 48 ô nhịp (Miyako-bushi & Hirajoshi) biến Beta 0.10.0 trở thành phiên bản "
        "hoàn thiện nhất cả về gameplay đồng đội lẫn trình diễn nghe nhìn. Toàn bộ dữ liệu tiến trình mới mở khóa 640 slots (`MTDP`) và 5 bộ đếm Pity (`MTDO`) đều duy trì tương thích ngược "
        "tuyệt đối với mọi tệp save cũ từ `MTD3` trở lên."
    )

    b.h1("10.8O. Ma trận Kiểm chứng Tổng thể Năm Trụ cột Beta 0.10.0")
    b.p(
        "Tổng hợp toàn bộ bốn luồng nâng cấp của Beta 0.10.0 (`0.0.23`, `0.0.24`, Co-op 10P & Engine Optimization), hệ thống đạt sự cân bằng cao nhất giữa chiều sâu RPG, "
        "trải nghiệm đồng đội và tốc độ xử lý so với bất kỳ bản beta nào trước đó. Bảng dưới đây tóm tắt vai trò và kiểm chứng tương tác chéo giữa năm trụ cột:"
    )
    b.table(
        ["Trụ cột Kỹ thuật Beta 0.10.0", "Tệp Trọng tâm & Cấu trúc Mới", "Kết quả Kiểm định Đạt chuẩn"],
        [
            ["1. Gacha 5 Cấp Rương + 75-Pity", "GearSystem.hpp + MTDO (`gachaPityCounter[5]`)", "Phủ trọn 11 bậc Common..Celestial; Pos 4–7 40/35/15/10% chuẩn xác"],
            ["2. Cân bằng A–SSS & Buff Clamping", "Common.hpp + GameManager.hpp", "Kẹp DMG <= 2.5x, SPD <= 2.0x, ARM <= 300; Cyclops 65K + War Roar +40%"],
            ["3. Ngô Gia SS/SSS & 20 Nữ tướng", "Unit.hpp + CampaignMap.hpp + MTDP (640 slots)", "100% stat gốc Ngô Gia lên SS/SSS; 19 Support + 1 Eco Staff Maidens"],
            ["4. Phòng Co-op Wi-Fi/LAN 10 Người", "CoopManager.hpp (UDP 27460 / TCP 27450–27459)", "1 Host + 9 Guests, Room Code 6 ký tự, sharedGold & CoopNetUnit sync"],
            ["5. Engine x10 + s_unitBoxDL + GDI+/OST", "Renderer3D.hpp + AvatarLoader.hpp + Audio.hpp", "12 sub-steps/frame, Culling, 48 ảnh JPEG GDI+ & 48-bar Japanese OST"],
        ],
        [4.2, 5.2, 7.4],
    )

    b.h1("10.8P. Kết nối Dữ liệu Tương tác Cho Quá trình Phản biện Ở Chương 11")
    b.p(
        "Dù đạt tới mức độ hoàn thiện ấn tượng như vậy, sự tích tụ 50.765 dòng mã qua 22 tệp trong một tiến trình phát triển liên tục từ Beta 0.1.0 đến Beta 0.10.0 đã tạo ra "
        "những giới hạn mang tính hệ thống về kiến trúc đơn khối, chữ viết ANSI_CHARSET, an toàn file save MTDP, sai số rand() và cân bằng kinh tế Check-In 1M Coins. "
        "Toàn bộ bức tranh hai mặt đó sẽ được phân tích trung thực tuyệt đối ở ngay Chương 11 tiếp theo."
    )

    b.h1("10.8Q. Phân tích Chi tiết Quy chuẩn GachaLayout Đa Độ phân giải & Trải nghiệm 5 Rương")
    b.p(
        "Màn hình Quay Trang bị (`Gear Chests` trong `SkinShop.hpp` / `UpgradeMenu.hpp`) tại Beta 0.10.0 là ví dụ điển hình về thiết kế UI thích ứng (Adaptive Viewport Layout) "
        "trên nền OpenGL thuần C++: khi bề rộng cửa sổ >= 1150px (như 1280x720, 1600x900, 1920x1080), cả 5 Cấp Rương (`Lv.1 Novice 500` -> `Lv.5 Sovereign 75.000`) được bày ngang "
        "trực quan với huy hiệu phẩm chất từ `COM` tới `CLS*` và thanh đếm riêng biệt `PITY: X / 75` chuyển sắc vàng rực từ mốc 70/75 trở lên. Ở màn hình nhỏ hơn (`1024x600`), "
        "`GachaLayout` tự động co về cụm 3 rương rộng rãi kèm hai mũi tên điều hướng `<` / `>`, giữ trọn độ rõ chữ cho bảng tỷ lệ Pos 1–Pos 7."
    )
    b.table(
        ["Kịch bản Quay Rương Lv.5 Sovereign", "Xác suất Tự nhiên", "Bộ Đếm gachaPityCounter[4]", "Phân bổ Kết quả Thực tế"],
        [
            ["Lượt 1 – 74 (May mắn nổ Pos 4–7)", "20.00% mỗi lượt (13% MYT..0.4% CLS)", "Lập tức đặt lại về 0 / 75", "Nhận Mythic / Ancient / Divine / Celestial và reset Pity"],
            ["Lượt 1 – 74 (Chỉ ra Pos 1–3)", "80.00% (26% ELT, 29% EPC, 25% LGD)", "Tăng dần +1 mỗi lượt (lưu vào MTDO)", "Hiển thị đếm tiến gần ngưỡng vàng 70+ / 75"],
            ["Lượt thứ 75 (Hard Pity Trigger)", "100.00% Bảo hiểm Pos 4–7", "Chạm mốc 75 -> Nổ & Reset về 0", "Mythic 40% | Ancient 35% | Divine 15% | Celestial 10%"],
        ],
        [4.0, 4.0, 4.0, 4.8],
    )

    b.h1("10.8R. Kiểm chứng Tác động Của GDI+ AvatarLoader & Nhật ký 48 Ô Nhịp Lên Chất lượng Ấn tượng")
    b.p(
        "Sự kết hợp giữa màn hình nạp `LoadingScreen` mượt mà từ 0%–100%, 48 bức chân dung GDI+ JPEG sắc nét cho các đơn vị chủ lực (từ Knight tới 5 Tướng WASD) "
        "cùng hai bản nhạc Nhật Bản 48 ô nhịp (Miyako-bushi Sảnh chính và Hirajoshi Taiko/Shamisen Chiến trường) tạo nên diện mạo hoàn chỉnh cho phiên bản Beta 0.10.0 — "
        "khép lại trọn vẹn hành trình tiến hóa 10 Đại Phiên bản trước khi bước vào phần kiểm toán phản biện tại Chương 11."
    )

    if tune.extra_level >= 1:
        b.h1("10.9. Phụ lục Đặc tả A: Bảng Phân rã Xác suất Tuyệt đối 5 Cấp Rương (Basis Points)")
        b.p(
            "Ma trận xác suất gốc trong GetChestRarityBps(chestTier) (GearSystem.hpp dòng 345–353) đảm bảo tính minh bạch tuyệt đối của hệ thống Gacha theo thang điểm "
            "10.000 basis points (= 100.00%):"
        )
        b.table(
            ["Cấp Rương", "Pos 1", "Pos 2", "Pos 3", "Pos 4", "Pos 5", "Pos 6", "Pos 7 (Đỉnh)"],
            [
                ["1: Novice (0..6)", "COM 48.0%", "UNC 32.0%", "REF 15.0%", "RAR 3.80%", "ELT 1.00%", "EPC 0.18%", "LGD 0.02%"],
                ["2: Apprentice (1..7)", "UNC 42.0%", "REF 32.0%", "RAR 18.0%", "ELT 5.60%", "EPC 1.80%", "LGD 0.52%", "MYT 0.08%"],
                ["3: Veteran (2..8)", "REF 36.0%", "RAR 32.0%", "ELT 20.0%", "EPC 8.00%", "LGD 3.00%", "MYT 0.85%", "ANC 0.15%"],
                ["4: Warlord (3..9)", "RAR 32.0%", "ELT 31.0%", "EPC 22.0%", "LGD 10.0%", "MYT 3.80%", "ANC 1.00%", "DIV 0.20%"],
                ["5: Sovereign (4..10)", "ELT 26.0%", "EPC 29.0%", "LGD 25.0%", "MYT 13.0%", "ANC 5.20%", "DIV 1.40%", "CLS 0.40%"],
            ],
            [3.2, 1.9, 1.9, 1.9, 1.9, 2.0, 2.0, 2.0],
        )

    if tune.extra_level >= 2:
        b.h1("10.10. Phụ lục Đặc tả B: Giao thức Gói tin Nhị phân Co-op Multiplayer (CoopManager.hpp)")
        b.table(
            ["Tên Struct / Packet Type", "Cổng & Giao thức", "Kích thước / Trường Chính", "Chức năng Trong Phiên Co-op"],
            [
                ["CoopDiscoveryBeacon (HVUB)", "UDP Broadcast 27460", "roomCode[8], hostName[24], stageIdx, playerCount/max", "Quảng bá phòng mở trên mạng Wi-Fi/LAN mỗi 0.40s"],
                ["CoopJoinReq / JoinAck", "TCP 27450–27459", "Kiểm tra Room Code 6 ký tự & giới hạn < 10 người", "Xác thực vào phòng hoặc từ chối khi đầy/sai mã"],
                ["CoopRosterSync / MatchStart", "TCP Host -> Guests", "occupiedMask[10], names[10][24], deploys[10], gameSpeed", "Đồng bộ danh sách 10 người & lệnh vào trận của Host"],
                ["CoopDeployReq (Guest->Host)", "TCP Guest -> Host", "unitTypeId, x, z, senderSlot", "Khách yêu cầu Host thả quân trừ vào quỹ Gold chung"],
                ["CoopStateSync & UnitBatch", "TCP Host -> Guests", "sharedGold, castleHp, wave, CoopNetUnit[]", "Host mô phỏng thật rồi phát ảnh chụp tọa độ cho 9 Guest"],
            ],
            [4.0, 3.2, 4.8, 4.8],
        )

    if tune.extra_level >= 3:
        b.h1("10.11. Phụ lục Đặc tả C: Thống kê Nguồn Mở khóa 20 Nữ tướng Màn Phụ (SubMaiden01..20)")
        b.p(
            "Hai mươi nữ tướng mới được rải đều qua 10 màn phụ của Act 6 (6-1S đến 6-19S) và 10 màn phụ của Act 7 (7-1S đến 7-19S), tạo phần thưởng khuyến khích người chơi "
            "khám phá các nhánh bản đồ phụ ngoài tuyến chính Làng Ngô Gia:"
        )
        b.table(
            ["Phân nhóm Nữ tướng", "Phạm vi ID & Màn Mở khóa", "Vũ khí Khóa", "Hiệu ứng Độc bản Trên Chiến trường"],
            [
                ["19 Support Maidens", "SubMaiden01..19 (6-1S..7-17S)", "GearWeaponKind::Staff", "Hồi +160 HP chủ động, Cleanse Stun/Slow, +25 Armor & +20% ATK"],
                ["1 Economy Maiden", "SubMaiden20 (7-19S Treasury Alchemist)", "GearWeaponKind::Staff", "Luyện +320G Gold mỗi 5.0s + Aura +25% Speed & Resource quanh mình"],
            ],
            [3.6, 4.4, 3.2, 5.6],
        )

    if tune.extra_level >= 4:
        b.h1("10.12. Phụ lục Đặc tả D: Tác động của GDI+ AvatarLoader & Nhật ký Âm nhạc 48 Ô Nhịp")
        b.p(
            "Lớp AvatarLoader trong AvatarLoader.hpp sử dụng Windows GDI+ chuyển đổi trực tiếp tệp ảnh nén JPEG thành mảng pixel RGBA lật dọc phù hợp quy ước glTexCoord "
            "của OpenGL cho 48 đơn vị cốt lõi (từ ZombieQueen, Knight đến 5 Tướng Act V), giải phóng đáng kể áp lực render offscreen khi mở Battle Deck. Song song đó, "
            "bộ nhạc Nhật Bản 48 ô nhịp (Miyako-bushi và Hirajoshi) kết hợp Taiko/Shamisen khắc phục nhược điểm lặp vòng quá ngắn ở các phiên bản trước."
        )

    if tune.extra_level >= 5:
        b.h1("10.13. Phụ lục Đặc tả E: Danh sách Hạn chế Được Nhận Diện Tại Điểm Đỉnh Beta 0.10.0")
        b.p(
            "Mặc dù Beta 0.10.0 đạt tới mức độ phong phú chưa từng có về tính năng, việc mở rộng liên tục qua 10 đại phiên bản trên một nền tảng C++17 single-TU header-only "
            "cũng làm bộc lộ rõ hàng loạt món nợ kỹ thuật (Technical Debt), rào cản bảo mật dữ liệu lưu trữ, giới hạn phần cứng Fixed-Function OpenGL và sự lạm phát tài nguyên. "
            "Những nhược điểm này sẽ không bị né tránh mà được phân tích sòng phẳng dựa trên mã nguồn thực tế trong Chương 11."
        )

    if tune.extra_level >= 6:
        b.h1("10.14. Phụ lục Đặc tả F: Ma trận Xác minh Tương thích Giữa Beta 0.9.0 và Beta 0.10.0")
        b.table(
            ["Cơ chế Giao thoa", "Trạng thái Beta 0.9.0", "Trạng thái Beta 0.10.0", "Đảm bảo Tương thích Ngược"],
            [
                ["Hệ thống Rương Gacha", "3 Rương (500 / 2.5k / 10k), không Pity", "5 Rương (500..75k) + 75-Roll Pity MTDO", "Đọc mảng 3 phần tử từ MTDN tự động sang 5 của MTDO"],
                ["Sức mạnh Ngô Gia", "Hạng A+..SS (0.0.20)", "100% stat gốc đẩy hết lên SS & SSS", "Giữ toàn bộ 9 kỹ năng & luật Zero-Buff"],
                ["Lưu trữ Ô Đơn vị", "UNIT_SLOT_CAP = 512 (MTDL/MTDM)", "UNIT_SLOT_CAP = 640 (MTDP)", "Đọc tuần tự mọi tệp MTD3..MTDO an toàn 100%"],
                ["Mục tiêu Tốc độ & FPS", "5.0x Speed + O(N) Grid", "10.0x Speed + s_unitBoxDL + Frustum Culling", "Đảm bảo ổn định mô phỏng tại 12 sub-steps/frame"],
            ],
            [3.6, 4.0, 4.4, 4.8],
        )

    b.end_chapter(10, "Kết thúc Chương 10 — Thẩm định toàn diện Beta 0.10.0 (hợp nhất 0.0.23–0.0.24 & Co-op/Engine)")
