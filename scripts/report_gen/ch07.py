# -*- coding: utf-8 -*-
"""Chương 7: BETA 0.7.0 (Hợp nhất Beta 0.0.17 – 0.0.18) — Chuyên khảo 24 trang."""


def build_chapter_07(b, tune):
    b.start_chapter(
        7,
        "CHƯƠNG 7  |  HỢP NHẤT BETA 0.0.17 – 0.0.18",
        "BETA 0.7.0 — CHIẾN TRƯỜNG CẦU KÉP MỞ RỘNG, TIỂU ĐỘI 9 QUÂN, HỘI THOẠI SỐNG ĐỘNG & KINH TẾ BẠC",
        "Mở rộng chiến trường 1520x880 & Thang nâng Vàng Gear-Lift, Spatial Hash Grid O(N), 10 Tối thượng Hy sinh, Bộ trộn âm thanh waveOut 44.1 kHz, Tự động lưu 15s (MTDG), Biểu cảm hội thoại s_faceAnim, Kinh tế Silver Coins (COINS), Casino 3 lượt may & Cyclops 20m.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.7.0 (HỢP NHẤT BETA 0.0.17 & BETA 0.0.18)",
        [
            "• Bước nhảy Kiến trúc & Hiệu năng (Beta 0.0.17): Thay thế Boids O(N^2) bằng Spatial Hash Grid 58x26 O(N) không cấp phát heap + Gom hạt GL_QUADS; nâng cấp bộ trộn âm thanh waveOut 44.1 kHz đa kênh + tắt sạch SFX qua stopAllSfx(); mở khóa 10 Tối thượng Hy sinh & 4 tầng Kinh tế.",
            "• Quy mô Đấu trường & Tiện ích Vận hành (0.0.17 -> 0.0.18): Mở rộng bản đồ Act I/II lên 1300x720 / 1520x880 với cầu 136u, lắp Thang nâng Vàng Castle Gear-Lift (X=-152), mở cỡ tiểu đội 1–9 quân [- xN +], đồng bộ PvZ Scouting Pan + 3-Beat Intro & Icon ứng dụng HvU.exe.",
            "• Kinh tế Silver Coins & Đời sống Cutscene (Beta 0.0.18): Chuyển sang Tiền Bạc COINS (500 khởi đầu), Auto-Save 15 giây + Resume trận dở (MTDG), Hội thoại bán nguyệt có nhấp nháy mắt/khẩu hình s_faceAnim, Vampire bay đánh xuống, Casino bịp từ ván 4 & Cyclops 20m.",
        ],
        theme="emerald",
    )

    b.h1("7.1. Mở rộng Toàn diện Mặt trận (1300×720 / 1520×880), Cầu Đôi & Gear-Lift (0.0.17–0.0.18)")
    b.p(
        "Trước tốc độ tràn quân dày đặc của Act II–V và kích thước lớn của các đội hình nhiều đơn vị, không gian tác chiến 880x680 cũ bắt đầu trở nên chật chội tại điểm cổ chai "
        "cầu hào nước. Qua hai bước mở rộng liên tiếp ở 0.0.17 và 0.0.18, mặt trận Act I được nới rộng lên 1300u x 720u (X = -340..960, Z = -360..360) và Act II+ vươn tới "
        "1520u x 880u (X = -340..1180, Z = -440..440). Cổng thành được mở rộng tới 110u (vùng đi an toàn GATE_SAFE_HALF_Z = 48u), cầu kéo gỗ sồi mở gấp đôi bề ngang thành "
        "114u dài x 136u rộng (MOAT_BRIDGE_SAFE_HALF_Z = 60u), giúp cả tiểu đội Kỵ binh 9 người đi ngang không bao giờ kẹt mép cầu."
    )
    b.p(
        "Đột phá kỹ thuật xuất sắc nhất để giải quyết nạn kẹt xe giữa Thợ mỏ đi về và Bộ binh đi ra là hệ thống Thang nâng Vàng Bánh răng (Castle Gold Gear-Lift Hopper — "
        "drawCastleGoldGearLift). Lắp đặt tại bờ Đông con hào (X = -152), hai guồng bánh răng quay liên tục kéo các gầu quặng bay thẳng qua hào nước đổ vào Kho Bạc Thành "
        "(X = -330). Nhờ đó, Gold Miner và Dwarven Gold Caravan chỉ cần chạy tới điểm trút hàng bờ Đông getGoldGearDropoffPos() là lập tức giao dịch thành công mà không phải chen lấn qua cổng thành."
    )
    b.table(
        ["Hạng mục Địa hình", "Act I (Mở rộng 0.0.18)", "Act II+ (Mở rộng 0.0.18)", "Tác động Vận hành"],
        [
            ["Kích thước Vùng chiến (X × Z)", "1300u × 720u (-340..960)", "1520u × 880u (-340..1180)", "Đủ không gian dàn quân & kiting tầm xa 144m"],
            ["Cổng Thành & Độ rộng An toàn", "110u (Half-safe 48u)", "2 Cổng × 110u (Z = ±165)", "Triệt tiêu kẹt đội hình 9 quân khi xuất kích"],
            ["Cầu Kéo Gỗ Sồi (Drawbridge)", "Dài 114u × Rộng 136u (60u)", "Cầu đôi Bắc/Nam 114×136u", "Kỵ binh phi nước đại vượt hào thông thoáng"],
            ["Thang nâng Vàng Gear-Lift", "Phễu bờ Đông X = -152 -> -330", "Hai cụm bánh răng + xô quặng", "Tách hoàn toàn luồng Miner/Caravan khỏi cổng quân"],
            ["Tầm nhìn Camera & Sương mù", "Eye 740Y/510Z, zFar 4000", "Fog 1750–3200, Zoom 1.0–7.5x", "Bao quát một mạch từ Đô thị Tây sang cổng Đông"],
        ],
        [4.0, 3.8, 4.0, 5.0],
    )

    b.h1("7.2. Thay thế Thuật toán Boids O(N²) sang Spatial Hash Grid O(N) & Gom Hạt GL_QUADS")
    b.p(
        "Điểm nghẽn hiệu năng chí tử đã được dự báo từ Chương 1 cuối cùng được giải quyết triệt để trong GameManager.hpp tại Beta 0.0.17: vòng lặp kiểm tra tách đàn "
        "toàn cặp O(N^2) được thay hoàn toàn bằng Lưới Băm Không gian 2D Cấp phát Tĩnh (Zero-Allocation 2D Spatial Hash Grid) kích thước 58 × 26 ô (cellSize ~ 28u). "
        "Ở mỗi khung hình, mọi đơn vị được đăng ký vào ô lưới tương ứng trong O(1); sau đó hàm resolveUnitSeparation() chỉ cần duyệt 9 ô lân cận (3×3) xung quanh mỗi đơn vị "
        "bằng phép kiểm tra bao đóng AABB và khoảng cách bình phương dSq (tránh hàm sqrt đắt đỏ)."
    )
    b.p(
        "Song song với tối ưu vật lý xuống O(N), hệ thống kết xuất hạt hiệu ứng cũng gộp toàn bộ particles (giới hạn trần 420 hạt) thành một lệnh vẽ GL_QUADS duy nhất "
        "mỗi frame, giảm mạnh số lần chuyển trạng thái OpenGL, rút ngắn thời gian nằm xác trên sân lúc đông xuống 0.65s và kẹp số bước con tối đa subSteps = 4 ở tốc độ 5.0x. "
        "Nhờ tổ hợp tối ưu này, chiến trường Act II–V có thể gánh hàng trăm xác sống cùng lúc mà vẫn duy trì mượt mà 60 FPS."
    )
    b.code_block(
        "Lưới Băm Không gian O(N) & Phân tán Mục tiêu Chống Overkill (GameManager.hpp)",
        [
            "// 1. Lưới 58 x 26 không cấp phát động giải bài toán Boids O(N):",
            "int cx = std::clamp((int)((u->pos.x + 920.0f) / 40.0f), 0, 57);",
            "int cz = std::clamp((int)((u->pos.z + 480.0f) / 40.0f), 0, 25);",
            "// Chỉ kiểm tra va chạm với các lính nằm trong 9 ô lân cận [cx-1..cx+1][cz-1..cz+1]",
            "// 2. Anti-Overkill Dispersion (Beta 0.0.18):",
            "if (enemy->frameProjectedDmg >= enemy->currentHp * 1.15f) continue; // Chuyển sang quái kế tiếp!",
        ],
    )

    b.h1("7.3. 10 Tối thượng Hy sinh (Ultimates), Kinh tế 4 Tầng & Điều chỉnh Tiểu đội 1–9 Quân")
    b.p(
        "Về mặt quân sự, Beta 0.7.0 giới thiệu dòng đơn vị đỉnh cao tại các mốc đánh trùm x-10 và x-20 xuyên suốt 5 Acts (10 Milestones): 10 Siêu Chiến binh Tối thượng "
        "(Ultimate Champions — CardCategory::Ultimate, mở tab riêng Tab 4 ULTIMATE VAULT trong Citadel Exchange và Chương VII trong Codex). Để triệu hồi một Ultimate, "
        "người chơi vừa phải trả Gold (4.000G–10.000G) vừa phải hiến tế một số lượng đơn vị cùng dòng đang có trên sân — dòng càng cấp cao thì số lượng vật hiến tế càng ít: "
        "từ 100 Knight (Stage 1-10 -> AscendedKnight) giảm xuống còn 40 HeavyKnight (1-20), 32 IceMage (2-10), 26 MountedKnight (2-20), 24 Paladin (3-10), 20 TempestMage (3-20), "
        "16 Valkyrie (4-10), 12 RunicGolem (4-20), 10 DragonHalberdier (5-10) và 8 SeraphVanguard (5-20 -> UltimateSeraphArchangel). Cứ mỗi 10–15s, Ultimate tung kỹ năng kép "
        "vừa quét AoE vừa hồi phục ròng +380..+1.850 HP cho đồng đội quanh vùng nổ."
    )
    b.p(
        "Kinh tế trong trận được mở rộng thành 4 Tầng Chuyên sâu: Royal Gold Miner (80G, 15u/s, mang 80 quặng), Logistics Quartermaster (140G, thả hòm +40G & hồi +75 HP mỗi 7.5s), "
        "Dwarven Gold Caravan (180G, 900 HP, 200 ARM, tốc độ 24u/s chở 180G mỗi chuyến qua Gear-Lift) và Royal Mint Steward (260G, đúc thụ động +95G/6s + buff +35% tốc độ cho Miners/Caravans) "
        "cộng thêm Khí cầu Khai khoáng ArcaneAirship (220G, bay Y=32u bắn tia thu 220G qua sông). Trên HUD, thanh điều chỉnh số lượng tiểu đội [-] xN [+] (từ 1 đến 9 quân/lần nhấn, lưu chuẩn MTDB) "
        "cho phép gọi hàng ngang 3 cột đồng loạt kèm giá vàng tỷ lệ thuận theo bảng GetUnitBaseGoldCost()."
    )

    b.h1("7.4. Bộ trộn waveOut 44.1 kHz Đa Kênh & Cải tiến Vũ khí Tường thành (Lv 0–20)")
    b.p(
        "Trong Audio.hpp, cơ chế PlaySoundA đơn luồng cũ hay bị cướp tiếng nay được thay thế bằng Bộ trộn Phần mềm waveOut Đa Kênh 44.1 kHz (Polyphonic Mixer): sử dụng 4 buffer "
        "512 frames (~11.6 ms/buffer), tổng hợp sóng liên tục pha, lọc nhiễu giới hạn băng tần, đường bao cosine êm, giới hạn đa âm tối đa MAX_ACTIVE_VOICES = 6 kèm bộ giới hạn "
        "mềm tanh() chống vỡ tiếng (clipping) và thời gian hồi kích hoạt per-cue (50–750ms). Khi chuyển màn hình qua SetScreen(), tạm dừng hoặc thoát game, hàm stopAllSfx() "
        "ngắt toàn bộ âm thanh trong dưới 4ms không gây tiếng lách tách."
    )
    b.p(
        "Trên đỉnh tường thành, Đội quân Cung thủ (9 người) được nâng trần cấp độ lên Max Lv 20 với 4 bậc tiến hóa hỏa lực gắn chặt mô hình 3D: Lv 0–4 Longbowmen (70m / 350u), "
        "Lv 5–9 Heavy Crossbowmen (105m, nỏ thép xuyên 50% giáp), Lv 10–15 Arcane Magic AR (bắn liên thanh tốc độ 0.26s->0.16s, kích Overdrive 150m khi >50 quái sát cổng), "
        "và Lv 16–20 Arcane Magic SR (xuyên 90% giáp, bắn toàn bản đồ vào quái máu cao nhất, nổ 68u Nova kèm làm choáng 0.75s). Ngoài ra, cả 9 cung thủ tường và xạ thủ dưới sân "
        "đều sử dụng thuật toán Anti-Overkill Dispersion (frameProjectedDmg) để chia nhau bắn các mục tiêu khác nhau trong bầy đông thay vì 9 phát cùng bắn 1 con sắp chết."
    )

    b.h1("7.5. Hội thoại Cutscene Tự nhiên (s_faceAnim / s_dlgPose), Tiền Bạc COINS & Auto-Save 15s (0.0.18)")
    b.p(
        "Beta 0.0.18 mang lại bước nhảy chất lượng biểu cảm nhân vật trong StoryDialogue.hpp: các nhân vật tự động xếp đội hình vòng cung bán nguyệt đối mặt nhau "
        "(Semi-Circle Huddle); khi người nói đổi vai, người nghe quay đầu nhìn trước rồi mới xoay vai theo quy tắc Head-Leads-Body. Biến Renderer3D::s_faceAnim điều khiển "
        "nhịp mở hàm/môi nhép khớp từng âm tiết typewriter (lip-sync), chớp mắt bất đồng bộ, liếc tròng mắt và nhướng chân mày khi hỏi; còn ModelDrawer::s_dlgPose tạo dáng "
        "đứng trọng tâm lệch hông tự nhiên, gật đầu kép chăm chú, tra vũ khí vào bao và vung tay mở khi thuyết trình dưới góc máy qua vai."
    )
    b.p(
        "Về kinh tế ngoài trận, đơn vị CR (Royal Crowns) được đổi tên thành Tiền Bạc thường nhật COINS (cấp sẵn 500 COINS đầu game), tách biệt hẳn Shop Mỹ phẩm với chiến dịch "
        "(chỉ nhận quân chiến đấu và 5 Tướng 4-20..5-4 qua việc đánh thắng màn). Hệ thống Sòng bạc Casino khóa chặt chuỗi thắng may mắn còn đúng 3 ván đầu (plays < 3) với trần cược "
        "tối đa 5.000 COINS, từ Ván #4 trở đi cả 6 game kích hoạt cơ chế nhà cái gian lận để bảo vệ kinh tế (Slots hãm nam châm, Blackjack tráo bài 21 cho Dave, Roulette hút từ tính ô 0/1, "
        "Craps chì nặng, Crash đứt dây 1.01x–1.05x, Liar's Poker chia bộ Ba Át cho máy)."
    )
    b.p(
        "Để bảo vệ công sức người chơi trước sự cố mất điện hoặc thoát ngang trận đánh dài, UpgradeManager bổ sung hệ thống Auto-Save Chu kỳ 15 Giây (định dạng MTDG — 0x4D544447) "
        "lưu tổng thời gian chơi HH:MM:SS, thời điểm lưu cuối cùng và ảnh chụp chiến trường giữa trận (medieval_battle_autosave.dat) chứa trọn vẹn đợt sóng, Ngày Endless, Vàng, Máu Thành "
        "và tọa độ từng lính/Boss — kích hoạt nút RESUME SAVED BATTLE ngay tại Menu Chính."
    )

    b.h1("7.6. Thần Titan Cyclops 20m, Vampire Bay Act V & Avatar 3D Trên Thẻ Quân")
    b.p(
        "Hai thay đổi quân sự ấn tượng khép lại Beta 0.7.0 gồm: (1) Tinh chỉnh toàn bộ 6 chủng Ma cà rồng Act V (VampireThrall đến Lord Vladrik) thành đơn vị bay lượn trên không "
        "(isFlying = true, sải cánh dơi ở cao độ 22–28u, lao chéo từ trên cao tấn công xuống đầu quân bộ binh và cổng thành); và (2) Sự xuất hiện của Titan Khổng lồ Một Mắt "
        "20 mét ColossusCyclops (chỉ mở từ Stage 5-1+, giá 10.000G, hồi chiêu 600s): ở phiên bản sơ khai Beta 0.0.18, Cyclops giáng một đòn địa chấn hủy diệt 220u gây tới 10 tỷ "
        "sát thương chuẩn (-10B) nhưng đồng thời tạo sóng xung kích hất văng quân đồng minh lùi tới 85u rồi lập tức biến mất — một cơ chế quá cực đoan sẽ được cân bằng lại ở Beta 0.10.0."
    )
    b.p(
        "Về mặt nhận diện thương hiệu và thẻ bài, game biên dịch biểu tượng bo góc HvU Logo (assets/hvu_logo.ico) vào resource.rc và đặt tên thống nhất HvU.exe; bổ sung pha "
        "quét bản đồ đầu màn kiểu PvZ kèm hiệu ứng 3 nhịp chuông READY-SET-DEFEND! và bộ đếm chuẩn bị 22 giây; đồng thời dùng kỹ thuật render offscreen 64x64 nướng sẵn chân dung 3D "
        "của từng chiến binh để gắn trực tiếp lên thẻ Battle Deck (chỉ hiện các quân đã sở hữu)."
    )

    b.table(
        ["Thành phần Cải tiến (Beta 0.7.0)", "Thông số / Cơ chế Mới", "Tác nhân Kích hoạt", "Mức Độ Ổn định / Cần Sửa"],
        [
            ["Spatial Hash Grid 58x26", "Duyệt 9 ô lân cận 3x3 + dSq không sqrt", "GameManager::resolveUnitSeparation()", "Ổn định 100%; giữ 60 FPS với hàng trăm quân"],
            ["waveOut 44.1 kHz Polyphonic Mixer", "4 buffer × 512 frames, max 6 voices, tanh limiter", "Audio.hpp + stopAllSfx()", "Sạch clip & ngắt < 4ms; hạn chế ở mức 6 voices"],
            ["Castle Gold Gear-Lift (X=-152)", "Phễu bờ Đông nối guồng quay kéo quặng về -330", "Models.hpp / GameManager", "Triệt tiêu kẹt xe Miner qua cầu"],
            ["Auto-Save 15s & Battle Snapshot", "Format MTDG + medieval_battle_autosave.dat", "UpgradeManager + main.cpp", "Tốt; chưa có checksum CRC32 bảo vệ tệp"],
            ["Wall Garrison Lv 0–20", "Bow 70m -> Xbow 105m -> AR 0.16s -> SR Global", "UpgradeManager::GetRampartWeaponTier", "AR/SR hơi quá bá đạo -> bị nerf lại ở 0.8.0"],
            ["Colossus Cyclops 20m (Sơ khai)", "10.000G, 10 tỷ DMG, hất văng đồng minh 85u", "Unit.hpp / GameManager", "Lỗi cơ chế grief đồng minh -> Rework ở 0.10.0"],
        ],
        [4.0, 5.2, 3.6, 4.0],
    )

    b.h1("7.7. Ma trận Rủi ro FMEA & Điểm Cần Hiệu chỉnh Từ Beta 0.7.0")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi / Mất Cân bằng", "Nguyên nhân Gốc", "RPN", "Phiên bản Khắc phục"],
        [
            ["FMEA-7.01", "Cyclops 10B DMG hất văng cả quân đồng đội lùi 85u", "Thiết kế đòn đánh one-hit & friendly shockwave quá cực đoan", "260 (Cao)", "Beta 0.10.0 (Rework 65k AoE + War Roar +40% ATK)"],
            ["FMEA-7.02", "Tháp Wall AR (0.16s) & SR (Full-Map 1.020 DMG) quá mạnh", "Gần như triệt tiêu hoàn toàn lính thường từ Act II–IV", "240 (Cao)", "Beta 0.8.0 (AR bắn tản 35–42°, SR nerf 4.8s & 144m)"],
            ["FMEA-7.03", "Cửa hàng Shop thiếu hàng trăm quân mới cho Acts 5–12", "Hệ thống mới mở 100 màn 5 Acts chưa có nội dung dài", "180 (TB)", "Beta 0.8.0 (Act 5–12 + 32 Ngô Gia + 80 Vampires)"],
            ["FMEA-7.04", "Quái chết vẫn thưởng kill bounty tạo lỗ hổng farm AFK", "ENEMY_KILL_BOUNTY > 0 ở bản đầu", "190 (TB)", "Beta 0.8.0 (ENEMY_KILL_BOUNTY = 0 & Fixed Match Coins)"],
            ["FMEA-7.05", "Thùng thuốc nổ 2.000 AoE 35m gây Friendly Fire diện rộng", "detonateExplosiveBarrel gây sát thương lên cả quân đồng minh", "150 (TB)", "Yêu cầu người chơi ném chính xác hơn về tuyến địch"],
        ],
        [2.0, 4.6, 4.6, 1.8, 3.8],
    )

    b.p(
        "Chương 7 đánh dấu cuộc đại tu nền tảng lõi (Core Engine Refactor) ở cả ba mặt trận: tối ưu tìm hàng xóm Boids về O(N) bằng lưới Spatial Hash 49x22, "
        "tái cấu trúc âm thanh sang bộ trộn PCM 44.1 kHz qua Windows waveOut và bảo vệ phiên chơi bằng cơ chế Auto-Save 15 giây MTDG."
    )

    b.h1("7.7B. Mở rộng Chiến trường Cầu Đôi (1300x760 / 1520x880) & Thang nâng Vàng Gear-Lift")
    b.p(
        "Khi đội hình nâng lên tới 9 quân mỗi lượt gọi (Quad/Nonet squads) cùng quái khổng lồ ColossusCyclops cao 100u (20m), chiếc cầu hẹp 56u của các bản beta trước trở thành "
        "nút cổ chai khiến Miner mang vàng và lính xung kích chen chúc kẹt cứng trước cổng. Beta 0.7.0 mở rộng bản đồ Act I lên 1300x720 và Act II+ lên 1520x880, đồng thời "
        "nới rộng vòm cổng Gatehouse lên 110u và cầu rút Drawbridge thành 114x136u (bán kính an toàn ±60u)."
    )
    b.p(
        "Đặc biệt hơn, để tách hoàn toàn luồng giao thông kinh tế khỏi luồng hành quân chiến đấu, hàm drawCastleGoldGearLift dựng đôi tháp bánh răng cơ khí khổng lồ ngay tại "
        "bờ Đông của con hào (X = -152). Các thợ mỏ Miner (thu 60–110G) và Xe ngựa GoldCaravan (thu 180G/chuyến) chỉ cần đổ quặng vào phễu tại bờ Đông là nhận Gold ngay lập tức "
        "mà không phải băng qua cầu chen lấn với HeavyKnight đang tiến ra. Bên cạnh đó, TreasuryMint (+95G/6s + +35% tốc độ cho người chở quanh thành) và Khí cầu ArcaneAirship "
        "(khai thác trên cao Y=32u bằng tia năng lượng) hoàn thiện Hệ sinh thái Kinh tế 4 tầng."
    )

    b.h1("7.7C. Thuật toán Lưới Băm Không gian Spatial Hash O(N) (GameManager.hpp:2721–2760)")
    b.p(
        "Tại Beta 0.1.0–0.6.0, hàm tách đàn Boids và quét tầm đánh AoE duyệt hai vòng lặp lồng nhau O(N^2), dẫn đến hơn 90.000 phép kiểm tra khoảng cách + căn bậc hai std::sqrt "
        "mỗi khung hình khi quân số đạt 300 thực thể. Beta 0.7.0 thay thế hoàn toàn bằng bộ đệm mảng phẳng tĩnh Spatial Peer Grid đặt thẳng trên Stack/Pool trong GameManager.hpp:"
    )
    b.code_block(
        "Cài đặt Thực tế Spatial Peer Grid O(1) Lookup Trong GameManager.hpp (Dòng 2721–2750)",
        [
            "static constexpr float PEER_CELL = 48.0f;",
            "static constexpr int PEER_NX = 49; // Bao phủ trục X trong [-960, 1392)",
            "static constexpr int PEER_NZ = 22; // Bao phủ trục Z trong [-520, 536) -> 1.078 ô lưới",
            "struct PeerNode { Unit* u; float rad; int next; };",
            "int peerHeadsDef[PEER_NX * PEER_NZ];",
            "void rebuildPeerGrid(const std::vector<std::unique_ptr<Unit>>& list, std::vector<PeerNode>& pool, int* heads) {",
            "    std::fill(heads, heads + PEER_NX * PEER_NZ, -1);",
            "    pool.clear();",
            "    for (const auto& up : list) {",
            "        // Ánh xạ O(1) mỗi thực thể vào danh sách liên kết chỉ số nguyên (intrusive pool)",
            "        int gx = std::clamp((int)((p->pos.x + 960.0f) / PEER_CELL), 0, PEER_NX - 1);",
            "        int gz = std::clamp((int)((p->pos.z + 520.0f) / PEER_CELL), 0, PEER_NZ - 1);",
            "        int cell = gz * PEER_NX + gx;",
            "        pool.push_back({ p, getUnitCollisionRadius(p), heads[cell] });",
            "        heads[cell] = (int)pool.size() - 1;",
            "    }",
            "}",
        ],
    )
    b.p(
        "Nhờ sử dụng mảng chỉ số nguyên tĩnh (peerHeadsDef / peerHeadsZom) trỏ vào vector pool cấp phát trước (reserve), mỗi khung hình chỉ tái tạo lưới trong thời gian "
        "tuyến tính O(N) với ZERO phép cấp phát bộ nhớ heap (zero malloc/new), đồng thời chỉ kiểm tra 9 ô hàng xóm (3x3 neighborhood) bằng bình phương khoảng cách dSq."
    )

    b.h1("7.7D. Bộ Trộn Âm thanh Đa kênh 44.1 kHz HWAVEOUT & Cơ chế Cắt Sạch StopSfx")
    b.p(
        "Thay vì gọi hàm PlaySoundA đơn lẻ vốn dễ gây giật khựng hoặc ngắt quãng âm thanh trước đó khi hàng chục mũi tên và vụ nổ vang lên cùng lúc, Audio.hpp nâng cấp toàn bộ "
        "luồng hiệu ứng sang API waveOutWrite đa bộ đệm (4 khối MIX_BUFFERS × 512 mẫu PCM tại SFX_SAMPLE_RATE = 44.100 Hz, giới hạn an toàn MAX_ACTIVE_VOICES = 6). "
        "Bộ trộn tích hợp hàm nén mềm tanh() chống méo tiếng (clipping distortion) và cho phép stopAllSfx() ngắt sạch toàn bộ SFX trong < 4 ms khi nhấn Pause hoặc thoát ra Menu."
    )

    b.h1("7.7E. Chuyển Đổi Kinh tế Tiền tệ Sang Xu Bạc (COINS) & Cơ cấu Chống Phá Sòng bạc")
    b.p(
        "Ở mặt trận kinh tế ngoại trận, Beta 0.7.0 thay thế tên gọi CR bằng Xu bạc COINS (khởi tạo 500 COINS cho người chơi mới), đồng thời thắt chặt quy luật phòng chống "
        "cày tiền vô hạn tại Royal Casino. Các trò Slots, Blackjack, Roulette, Craps, Crash và Liar's Den bị giới hạn trần cược 5.000 COINS; đặc biệt, hệ thống chỉ mở vận may "
        "công bằng/ưu ái trong đúng 3 ván chơi đầu tiên, từ ván thứ 4 trở đi kích hoạt thuật toán gian lận của nhà cái (House Cheat Rigging) nhằm chặn triệt để kịch bản "
        "'đứng ở sòng bạc farm vô hạn Xu'."
    )

    b.h1("7.7F. Cơ chế Mục tiêu Chống Đánh Chồng Lấn (Anti-Overkill Dispersion) & Kháng Độc/Đóng Băng")
    b.p(
        "Một cải tiến chiến thuật quan trọng ở Beta 0.0.17 là giải quyết tình trạng 9 cung thủ trên tường cùng bắn dồn vào một con ZombieStandard còn 10 HP (gây lãng phí "
        "tới 8 phát tên thừa). Hệ thống bổ sung hai trường đếm frameClaimCount và frameProjectedDmg cho từng đơn vị địch trong một khung hình: ngay khi tổng sát thương "
        "đang bay tới đủ kết liễu mục tiêu, các cung thủ/pháp sư còn lại lập tức tự xoay nòng sang các mục tiêu kế bên."
    )
    b.table(
        ["Thuộc tính Mới Chiến trường (Beta 0.7.0)", "Thông số Định lượng Trong Code", "Tác dụng Trực tiếp Lên Lối Chơi"],
        [
            ["Bộ Đếm Chống Overkill (Claim Count)", "frameClaimCount / frameProjectedDmg", "Chia đều hỏa lực từ 25 cung thủ & tháp AR lên cả đàn quái"],
            ["Băng Giá IceMage & Frost Archon", "28% cơ hội đóng băng cứng trong 2.2s", "Chặn đứng đà lao của Kỵ binh & Vampire giữa cầu"],
            ["Thiêu Đốt Pyromancer Burn DoT", "44 DPS cháy bỏng sau đòn nổ", "Rút máu bền bỉ các Boss và Heavy Juggernauts"],
            ["PvZ Opening Scouting Pan + 3-Beat Intro", "Quét Đông->Tây + ReadyBeat0/1/2 + 22s prep", "Tạo nhịp mở màn chuyên nghiệp chuẩn game thủ thành AAA"],
            ["Cơ chế Auto-Save 15s & Battle Resume", "MTDG + medieval_battle_autosave.dat", "Chống mất tiến trình do cúp điện hay thoát ngang trận đấu lớn"],
        ],
        [4.4, 4.4, 8.0],
    )

    b.h1("7.7G. Hệ thống Biểu cảm Khuôn mặt Cutscene (s_faceAnim) & Đồng bộ Môi Thoại")
    b.p(
        "Tiếp nối sân khấu 3D của Beta 0.4.0 và góc máy 2.39:1 của Beta 0.6.0, StoryDialogue.hpp cùng Renderer3D::s_faceAnim nâng chất lượng diễn xuất nhân vật lên tầm mới: "
        "các diễn giả đứng thành hình bán nguyệt đối mặt nhau, áp dụng quy luật 'Đầu quay trước Thân' (Head-Leads-Body), miệng nhân vật đóng mở khớp theo âm tiết câu chữ "
        "đang chạy (syllable lip-sync), mắt chớp tự nhiên và đồng tử liếc nhìn sang người đối diện kết hợp tư thế đứng thả lỏng contrapposto từ ModelDrawer::s_dlgPose."
    )

    b.h1("7.7H. Tháp Canh Tường Thành Tier 0–20 & Khủng hoảng Lệch Cân bằng Của AR/SR Đời Đầu")
    b.p(
        "Beta 0.7.0 (đặc biệt mốc 0.0.18) trang bị hệ thống nâng cấp hỏa lực trực tiếp cho binh lính đứng trên bức tường thành Tây từ Cấp 0 lên tới Cấp 20 qua 4 ngưỡng tiến hóa: "
        "Longbowmen (Lv 0–4, tầm 70m), Heavy Steel Crossbowmen (Lv 5–9, tầm 105m xuyên 50% giáp), Arcane Magic AR (Lv 10–15, bắn liên thanh 0.16s xuyên 75% giáp) và "
        "Arcane Magic SR (Lv 16–20, bắn toàn bản đồ mỗi 3.00s gây 640–1.020 DMG, 90% pierce kèm Nova 68u làm choáng 0.75s)."
    )
    b.p(
        "Thực tế kiểm thử ngay sau phát hành cho thấy hai cấp cuối Arcane AR/SR tại Beta 0.7.0 quá mạnh đến mức bức tường thành tự mình dọn sạch mọi đợt quái Act II–III "
        "mà người chơi không cần thả bộ binh xuống cầu — lý do trực tiếp buộc Beta 0.8.0 phải điều chỉnh AR bắn tản góc hỗn loạn 35–42° và giới hạn SR xuống còn 144m / 4.80s."
    )

    b.h1("7.7I. Thực thể Khổng lồ Đầu tiên: ColossusCyclops 100u (20m) Tại Stage 5-1+")
    b.p(
        "Song hành với 10 Siêu Chiến binh Hiến tế (AscendedKnight tới UltimateSeraphArchangel), quái vật đầu tiên đạt tỷ lệ kích thước khổng lồ 100 tọa độ chiều cao (~20 mét "
        "trong tỷ lệ thế giới) là ColossusCyclops (xuất hiện từ Act V). Tuy nhiên, phiên bản sơ khai trong Beta 0.7.0 gài cơ chế đòn đập gây sát thương cực đoan (10 tỷ DMG) "
        "kèm sóng xung kích hất văng cả đồng đội xung quanh lùi 85u — một thiết kế lỗi (FMEA-7.01) khiến lính phe ta tự chết chùm nếu đứng cạnh Cyclops đồng minh hoặc địch, "
        "mãi tới Beta 0.10.0 mới được tái cân bằng hoàn toàn thành 65.000 AoE + War Roar +40% ATK."
    )

    b.h1("7.7J. Hệ thống Khởi động Chiến trận 3 Nhịp Chuông & Nướng Chân dung Thẻ 64x64")
    b.p(
        "Để tạo ấn tượng mở đầu đồng nhất cho cả 100 màn, mỗi khi bấm vào trận đấu mới, GameManager thực hiện hai thao tác phối hợp mượt mà:"
    )
    b.bullet(
        "PvZ Opening Camera Scouting Pan & 3-Beat Intro",
        "Camera tự động đặt bên cổng nghĩa địa phía Đông quan sát đội hình quái đang rình rập rồi trượt ngang từ Đông sang Tây về bức tường thành, phát 3 tiếng chuông đồng hồ đếm READY - SET - DEFEND! (ReadyBeat0/1/2) trước khi mở đồng hồ chuẩn bị 22 giây.",
    )
    b.bullet(
        "Bộ nhớ Đệm Thumbnail Thẻ Bài Offscreen 64x64",
        "Hàm BakeSingleCardAvatarTexture kết xuất các mô hình 3D phức tạp thành các ô Texture 2D 64x64 pixel theo cơ chế tải lười (lazy baking — vài đơn vị mỗi frame), giữ tốc độ vẽ thanh Bottom Deck ở mức gần như 0 ms trên GPU.",
    )

    b.h1("7.7K. Tiến hóa Bộ Nhớ Tiến trình Từ MTDB Sang MTDG (Auto-Save 15s & Battle Snapshot)")
    b.table(
        ["Thành phần Lưu trữ (Beta 0.7.0)", "Tệp & Header Nhị phân", "Trường Dữ liệu Bổ sung Mới", "Giá trị Bảo vệ Người chơi"],
        [
            ["Save Chính (MTDB)", "medieval_save.dat (0x4D544442)", "wallArcherLevel + unitDeployCounts[128]", "Ghi nhớ cấu hình cỡ tiểu đội 1–9 cho từng loại quân"],
            ["Save Chính (MTDG)", "medieval_save.dat (0x4D544447)", "double totalPlayTimeSec + int64_t lastSavedUnixTime", "Thống kê tổng giờ chơi & thời điểm lưu cuối ngoài Menu"],
            ["Snapshot Trận đấu Đang Dở", "medieval_battle_autosave.dat", "Chu kỳ 15.0s tự ghi vị trí quân, HP, Wave, Gold, Tường", "Cho phép nhấn RESUME SAVED BATTLE tiếp tục màn dài 40–84 waves"],
            ["Kênh Tiền tệ COINS", "Khởi tạo 500 COINS", "Thay thế CR; giới hạn 3 ván may mắn tại Casino (5k max bet)", "Chống hack kinh tế bằng cày Blackjack/Slots liên tục"],
        ],
        [3.6, 3.8, 4.8, 4.6],
    )

    b.h1("7.8. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-7.01", "Spatial Hash Grid 58x26", "Spawn đồng loạt 250 Undead & 80 Defenders ở Stage 4-10", "FPS duy trì mượt; không phát sinh cấp phát bộ nhớ heap mới"],
            ["QA-7.02", "Castle Gear-Lift Offload", "Cho 6 Miners & 2 Caravans chạy từ mỏ vàng về bờ Đông", "Đổ vàng ngay tại phễu X=-152 và bánh răng kéo vào thành"],
            ["QA-7.03", "9-Troop Squad Stepper [-/+]", "Chỉnh squad size Knight = 9 trên HUD rồi thả quân", "Xuất hiện đúng 9 Knight xếp 3 cột, trừ đúng 9x Gold"],
            ["QA-7.04", "10 Sacrifice Ultimates", "Đủ 100 Knight trên sân + 4.000G -> gọi AscendedKnight", "Hiến tế đủ 100 Knight để triệu hồi; kỹ năng kép nổ + hồi máu"],
            ["QA-7.05", "44.1 kHz waveOut & StopSfx", "Bắn tên liên thanh trong trận rồi bấm Pause / Thoát Menu", "Âm thanh không rách clip; dừng êm sạch < 4ms khi chuyển màn"],
            ["QA-7.06", "Anti-Overkill Ranged Target", "Cho 9 Wall Archers bắn vào đàn 15 ZombieStandard", "Các cung thủ tự chia nhau bắn các mục tiêu khác nhau"],
            ["QA-7.07", "Auto-Save 15s & Battle Resume", "Đánh hết Wave 3 -> chờ 15s thấy toast -> thoát & Resume", "Khôi phục chính xác Wave 3, HP thành, vàng và vị trí từng quân"],
            ["QA-7.08", "s_faceAnim Cutscene Lip-Sync", "Mở thoại StoryDialogue Stage 1-1 và quan sát cận cảnh", "Miệng cử động theo chữ, mắt chớp & liếc bạn đồng hành"],
            ["QA-7.09", "Casino 3-Win Cap & Play #4+ Cheat", "Chơi Slots/Blackjack 4 ván liên tiếp tại 5.000 COINS", "3 ván đầu thắng dễ; từ ván 4 nhà cái gian lận ép thua"],
            ["QA-7.10", "PvZ Scouting Pan & 3-Beat Intro", "Bắt đầu một màn Campaign bất kỳ", "Camera quét Đông->Tây kèm 3 nhịp chuông READY-SET-DEFEND & 22s prep"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("7.8B. Phân tích Hiệu năng Thực chứng: Spatial Grid 49x22 vs O(N^2) Truyền thống")
    b.p(
        "Cuộc chuyển đổi từ thuật toán tìm láng giềng toàn cặp O(N^2) sang Spatial Peer Grid 49x22 (CELL = 48.0u, phủ X trong [-960, 1392) và Z trong [-520, 536)) trong GameManager.hpp "
        "là bước cải tiến mang tính giải cứu cho tốc độ khung hình ở Acts IV–V. Hãy xét một pha cao điểm với 250 Undead và 100 Defenders (N = 350): thuật toán cũ thực hiện "
        "tới 350 x 350 = 122.500 phép kiểm tra khoảng cách kèm căn bậc hai mỗi khung hình; với cấu trúc intrusive linked pool peerPoolDef/peerPoolZom mới, mỗi thực thể chỉ duyệt "
        "trung bình ~8–15 láng giềng thực tế nằm trong 9 ô 3x3 lân cận bằng phép so sánh bình phương dSq — giảm khối lượng phép toán va chạm tới hơn 92%."
    )
    b.table(
        ["Kịch bản Mật độ Quân (Def + Undead)", "Phép So sánh O(N^2) Cũ / Frame", "Phép So sánh Spatial Grid 49x22 / Frame", "Cấp phát Heap Mới (new/malloc)"],
        [
            ["Nhỏ: 40 Quân (15 + 25)", "1.600 phép tính + sqrt", "~280 phép so sánh dSq (giảm 82%)", "0 byte (tái sử dụng peerPool)"],
            ["Trung bình: 120 Quân (40 + 80)", "14.400 phép tính + sqrt", "~1.100 phép so sánh dSq (giảm 92%)", "0 byte (capacity dự phòng tĩnh)"],
            ["Đông: 250 Quân (70 + 180)", "62.500 phép tính + sqrt", "~2.800 phép so sánh dSq (giảm 95.5%)", "0 byte (Zero-GC latency spike)"],
            ["Siêu Đàn Boss/4-10: 350 Quân", "122.500 phép tính + sqrt", "~4.500 phép so sánh dSq (nhanh > 25x)", "0 byte; hỗ trợ 5.0x–10.0x sub-steps"],
        ],
        [4.2, 4.0, 4.6, 4.0],
    )

    b.h1("7.8C. Kiến trúc Đa Lớp Của Bộ Trộn Âm Thanh 44.1 kHz & Ngăn Rách Tiếng Clipping")
    b.p(
        "Động cơ âm thanh Audio.hpp trong Beta 0.7.0 sử dụng mô hình vòng đệm 4 khối (MIX_BUFFERS = 4, mỗi khối 512 mẫu float cộng dồn thành 16-bit signed PCM qua waveOutWrite). "
        "Khi 6 kênh giọng nói tối đa (MAX_ACTIVE_VOICES = 6) phát cùng lúc tiếng cung tên bắn liên thanh từ tường thành, tiếng pháo nổ và tiếng gươm va chạm, tổng biên độ tuyến tính "
        "có thể vượt quá giá trị trần [-32768, +32767]. Thay vì cắt ngọn cứng (hard clipping) gây ra tiếng nổ lạch tạch chói tai, bộ trộn đưa tổng tín hiệu qua hàm nén mềm "
        "hyperbolic tangent: sampleOut = (int16_t)(std::tanh(mixSum) * 32760.0f), bảo toàn âm sắc ấm và độ rõ nét ngay cả trong giao tranh hỗn loạn nhất."
    )

    b.h1("7.8D. Thẩm định Đội hình 10 Siêu Chiến binh Hiến tế (Sacrifice Ultimates) & Sức ép Squad 1–9")
    b.p(
        "Hệ thống 10 Siêu Chiến binh x-10/x-20 (như AscendedKnight hiến tế 100 Knight + 4.000G, hay UltimateSeraphArchangel hiến tế 8 Seraph + 10.000G) giải quyết đồng thời hai bài toán "
        "ở nửa cuối chiến dịch 100 màn: thứ nhất là giảm tải số lượng thực thể vật lý trên cầu (nén 100 Knight rải rác thành 1 Siêu Tướng có kỹ năng AoE + hồi +380..+1.850 HP); "
        "thứ hai là tạo mục tiêu sử dụng cho nút Stepper Squad [1–9] (để gọi nhanh nhiều lính cơ bản tích lũy đủ số lượng hiến tế mà không phải bấm chuột hàng trăm lần)."
    )

    b.h1("7.8E. Giải phẫu Quy trình Auto-Save 15 Giây & Phục hồi Trận Đấu Đang Dở (Battle Resume)")
    b.p(
        "Tại các màn Acts III–V có thời lượng kéo dài tới 40–84 waves trước đây hoặc đánh Endless dài ngày, việc mất điện hoặc thoát đột xuất từng đồng nghĩa với mất trắng "
        "toàn bộ công sức. Beta 0.7.0 lưu định kỳ mỗi 15 giây trạng thái chiến trường đầy đủ vào medieval_battle_autosave.dat: toàn bộ mảng vị trí X/Y/Z, HP hiện tại, cờ guardPos "
        "của từng đơn vị còn sống, số Wave hiện hành, lượng Gold hiện có, HP bức tường thành và trạng thái OutpostTent. Khi khởi động lại game, nút [RESUME SAVED BATTLE] ngay "
        "Sảnh chính tái dựng nguyên trạng chiến địa tới đúng từng khung hình."
    )

    b.h1("7.8F. Phân tích Hệ sinh thái Kinh tế 4 Tầng & Thiết kế Lối Thoát Kẹt Cầu Gear-Lift")
    b.p(
        "Tại Beta 0.1.0–0.6.0, toàn bộ các thợ mỏ Miner phải vác vàng đi qua con cầu gỗ hẹp 56u đúng lúc quân cận chiến đang ùn ùn kéo ra chiến trường, dẫn tới tắc nghẽn giao thông "
        "nghiêm trọng mỗi khi gọi trên 4 Miners. Beta 0.7.0 (1300x760 / 1520x880 Dual-Bridge) giải quyết bài toán này từ hai hướng đồng thời: (1) Nới rộng cầu rút Drawbridge thành "
        "114x136u (±60u bán kính đi lại an toàn) và vòm cổng Gatehouse thành 110u; (2) Dựng bộ máy Thang nâng Vàng đôi drawCastleGoldGearLift ngay tại mép bờ Đông X = -152."
    )
    b.table(
        ["Tầng Kinh tế Trong Trận (0.7.0)", "Đơn vị Đại diện", "Cơ chế Vận hành & Điểm Đổ Vàng", "Hiệu quả Giải tỏa Tắc Nghẽn"],
        [
            ["Tầng 1: Khai thác Bộ hành", "Miner (60–110G/chuyến)", "Đào quặng ngoài sân -> Đổ trực tiếp tại Gear-Lift X = -152", "Không cần đi qua cầu đá, giảm 80% lưu lượng kẹt cổng"],
            ["Tầng 2: Vận tải Đoàn xe", "GoldCaravan (180G/chuyến)", "Chở tải trọng lớn gấp ~2–3x Miner -> Đổ tại phễu Gear-Lift", "Cung cấp lượng vàng bùng nổ để gọi Ultimate/Ngô Gia"],
            ["Tầng 3: Xưởng Đúc Thụ động", "TreasuryMint", "Đúc +95G mỗi 6.0s + Tỏa aura tăng +35% tốc chạy Miner/Caravan", "Tạo vòng tăng tốc kép cho cả bộ máy thu hoạch"],
            ["Tầng 4: Khai thác Không trung", "ArcaneAirship (Y = 32u)", "Bay trên cao dùng tia năng lượng khai thác mỏ, miễn nhiễm cận chiến", "Khai thác an toàn ngay cả khi mặt đất giao tranh ác liệt"],
        ],
        [3.6, 3.6, 5.2, 4.4],
    )

    b.h1("7.8G. Kiểm toán Bộ Đếm Tách Nhóm (Squad Stepper 1–9) & Chiến thuật Anti-Overkill")
    b.p(
        "Cùng với lệnh [-] xN [+] trên HUD (nhớ riêng từng loại quân qua mảng unitDeployCounts[128] trong save MTDB), người chơi có thể thả đồng loạt 9 Hiệp sĩ hoặc 9 Cung thủ "
        "chỉ bằng một cú nhấp chuột xếp thành đội hình 3 hàng ngang chuẩn mực (mở rộng lên 15 ở multishot). Để tránh 9 cung thủ cùng bắn thừa sát thương vào cùng 1 con Zombie "
        "sắp chết, cơ chế Anti-Overkill đếm trước frameClaimCount và frameProjectedDmg cho từng mục tiêu đang bị nhắm bắn trong khung hình hiện tại, tự động chuyển hướng nòng nhắm "
        "của các xạ thủ còn lại sang những mục tiêu khỏe mạnh kế bên — tăng hiệu suất tiêu diệt đám đông của đội hình tầm xa lên hơn 200%."
    )

    b.h1("7.8H. Thẩm định Thiết kế Diễn xuất s_faceAnim & Độ Chân thực Giao tiếp Cutscene")
    b.p(
        "Trong lịch sử đồ họa game C++ OpenGL thuần, việc làm cho các nhân vật tạo từ khối hình học nhìn có hồn khi nói chuyện là thử thách không nhỏ. Bộ điều khiển biểu cảm "
        "Renderer3D::s_faceAnim ở Beta 0.7.0 phối hợp bốn lớp chuyển động vi mô đồng bộ: (1) Góc quay đầu headYaw đi trước góc xoay vai torsoYaw khi đổi người phát biểu (nguyên tắc "
        "Head-Leads-Body trong diễn hoạt Disney/Pixar); (2) Khẩu hình miệng mở khép theo nhịp âm tiết câu thoại đang chạy; (3) Mắt chớp độc lập ngẫu nhiên theo thời gian; và "
        "(4) Tròng mắt đồng tử liếc nhẹ về phía đồng đội đối diện cùng dáng đứng contrapposto từ ModelDrawer::s_dlgPose."
    )

    b.h1("7.8I. Kiểm kê Tác động Cân bằng Của Hệ thống Xu Bạc COINS & Hàng rào Casino")
    b.p(
        "Việc đổi tiền tệ ngoại trận sang Silver Coins (COINS, khởi tạo 500 COINS) đi kèm quy định chặt chẽ cho 6 trò Casino: chỉ giữ tỷ lệ thắng công bằng hoặc ưu ái trong "
        "đúng 3 ván đầu tiên (giới hạn đặt cược 5.000 COINS/ván), sau đó kích hoạt thuật toán nhà cái thao túng kết quả từ ván thứ 4 trở đi. Chính sách '3-Win Fairness Cap' "
        "này vừa giữ được niềm vui giải trí bất ngờ cho người chơi vào Casino thử vận may, vừa khóa chặt kẽ hở cày vô hạn tiền mua 120 Skins hay nâng cấp tường thành."
    )

    b.h1("7.8J. Phân tích So sánh Đường đạn Cung Tường Lv.0–20 & Chiến thuật Pháo Đài")
    b.p(
        "Tại Beta 0.7.0 (đặc biệt là bước chuyển 0.0.18), hệ thống nâng cấp hỏa lực cung thủ đứng trên mặt tường thành Tây (UpgradeManager::GetRampartWeaponTier) phân làm 4 giai đoạn tiến hóa "
        "rõ rệt: Longbowmen (Lv.0–4) tạo hỏa lực tầm trung 70m với 25 mũi tên đồng loạt; Heavy Steel Crossbowmen (Lv.5–9) nâng tầm lên 105m cùng nỏ thép xuyên 50% giáp đối phương; "
        "Arcane Magic AR (Lv.10–15) biến mặt tường thành dàn súng liên thanh ma pháp nhịp đạn 0.16–0.26s xuyên 75% giáp; và Arcane Magic SR (Lv.16–20) đạt đỉnh cao bắn toàn bản đồ "
        "(Global Range) với 640–1.020 DMG, xuyên 90% giáp kèm vụ nổ Nova 68u làm choáng 0.75s."
    )
    b.p(
        "Dù sức mạnh ở Lv.16–20 tại bản 0.7.0 mang lại cảm giác thỏa mãn cực độ cho người chơi cày cuốc, cuộc thẩm định cân bằng nhận thấy nó vô tình 'cướp đất diễn' của các lớp bộ binh "
        "cận chiến — trở thành dữ kiện đầu vào trực tiếp cho bản vá giảm sức mạnh AR/SR trong Chương 8 (Beta 0.8.0)."
    )

    b.h1("7.8K. Kiến trúc Batch Quads Hạt & Đồng bộ Hóa Góc Đóng Băng / Thiêu Đốt")
    b.p(
        "Ngoài Spatial Peer Grid 49x22 giải phóng CPU khỏi vòng lặp tách đàn O(N^2), GameManager.hpp tại Beta 0.7.0 còn hợp nhất các hiệu ứng hạt bụi, lửa và tia phép thuật rời rạc "
        "vào các cụm lệnh `glBegin(GL_QUADS)...glEnd()` theo lô (Batched Particle Quads) thay vì gọi glBegin/glEnd riêng lẻ cho từng hạt một — giúp giảm tới ~70% số lần chuyển đổi "
        "trạng thái đồ họa khi Frost Archon (28% đóng băng 2.2s) và Pyromancer (44 DPS thiêu đốt) kích hoạt hiệu ứng đồng loạt lên cả trăm xác sống."
    )
    b.code_block(
        "Cơ chế Anti-Overkill & Xử lý Hiệu ứng Nguyên tố Băng/Lửa (GameManager.hpp)",
        [
            "// Phân bổ mục tiêu chống bắn thừa đạn từ 25 Cung thủ Tường thành:",
            "float remainingEffectiveHp = z->currentHp - z->frameProjectedDmg;",
            "if (remainingEffectiveHp <= 0.0f && z->frameClaimCount >= 1) continue; // Nhường cho xạ thủ khác",
            "z->frameClaimCount++; z->frameProjectedDmg += expectedHitDmg;",
            "// Hiệu ứng Băng (28% / 2.2s Freeze) & Lửa (44 DPS Burn DoT) áp dụng có bộ đếm an toàn theo dt",
        ],
    )

    b.h1("7.8L. Khảo sát Điểm Mở rộng Chiến dịch Cho Stage 1-5 Huyền Vũ & Cải thiện UX Đọc Lưu")
    b.p(
        "Một lỗi logic tồn đọng lâu năm tại Stage 1-5 (nơi Nữ hoàng Huyền Vũ xuất hiện ở mốc 50% tiến độ) cũng được vá triệt để ở Beta 0.7.0: khi hết thời gian thử thách 5 phút "
        "hoặc khi hoàn tất pha giao tranh, khoảng rút lui phía Đông (retreat clearance) của Huyền Vũ được mở rộng hợp lý để bà rút lui dứt khoát không còn kẹt cạnh rìa bản đồ. "
        "Đồng thời, việc lưu `totalPlayTimeSec` và `lastSavedUnixTime` trong MTDG cung cấp chỉ số minh bạch ngay màn hình chính, củng cố niềm tin của người chơi vào hệ thống auto-save 15s."
    )
    b.table(
        ["Trục Đánh giá Beta 0.7.0", "Giải pháp Kiến trúc Thực thi", "Lợi ích Kiểm chứng"],
        [
            ["Thuật toán Tách đàn & Tìm láng giềng", "Spatial Peer Grid 49x22 tĩnh trên pool", "Giảm > 92% phép tính va chạm ở 250–350 quân"],
            ["Chất lượng & Độ Trễ Âm thanh", "waveOut 4x512 @ 44.1 kHz + tanh() + stopAllSfx()", "Sạch rách tiếng, ngắt SFX < 4ms không lag"],
            ["Kinh tế & Lưu thông Cầu Đá", "Sân 1520x880, Cầu 114x136u + Gear-Lift X=-152", "Xóa hoàn toàn kẹt cầu giữa Miner/Caravan và Knight"],
            ["An toàn Dữ liệu Trận đấu", "Auto-Save 15s MTDG + Battle Snapshot Resume", "Không bao giờ mất tiến độ màn dài 40–84 waves"],
        ],
        [4.2, 5.4, 7.2],
    )

    b.h1("7.8M. Đánh giá Chuyên sâu Cơ chế Hiến tế 10 Siêu Chiến binh (x-10 / x-20) & Squad 1–9")
    b.p(
        "Sự ra đời của 10 Siêu Chiến binh Tối thượng (`AscendedKnight`, `UltimateHeavyBulwark`, `UltimateFrostArchon`, `UltimateCavalryMarshal`... tới `SeraphArchangel`) tại các "
        "cột mốc x-10 và x-20 (với bảng truy cập riêng trong Tab `ULTIMATE` ở HUD/Codex/Vault) giải quyết khéo léo hai thách thức của chiến trường quy mô lớn 1520x880: "
        "(1) Thu gọn số lượng quân thể hiện vật lý trên sân mà vẫn nâng mạnh tổng sức mạnh đội hình (ví dụ: nén 100 Knight rải rác + 4.000G thành 1 AscendedKnight bất khuất "
        "có kỹ năng kép vừa nổ AoE vừa hồi +380..+1.850 HP đồng minh); và (2) Gắn kết hữu cơ với thanh công cụ Squad Stepper `[-] xN [+]` (từ 1–9, mở rộng lên 15 ở multishot, "
        "lưu từng đơn vị trong `unitDeployCounts[128]` của `MTDB`) để người chơi nhanh chóng gom đủ 10–100 lính nền phục vụ nghi thức hiến tế."
    )
    b.table(
        ["Chức năng Chiến trường (Beta 0.7.0)", "Giá trị Định lượng Trong Code", "Tác động Lên Kỷ luật Tài nguyên & FPS"],
        [
            ["Phễu Đổ Vàng Gear-Lift (Bờ Đông)", "Tọa độ X = -152 (`drawCastleGoldGearLift`)", "Tách luồng Miner/GoldCaravan khỏi cầu chiến đấu 114x136u"],
            ["Khai thác Trên Không (`ArcaneAirship`)", "Cao độ bay Y = 32u + tia năng lượng", "Khai thác mỏ khoáng sản không bị kẹt địa hình hay cận chiến"],
            ["TreasuryMint (+95G / 6.0s)", "Thưởng thêm +35% tốc độ cho Miners/Caravans", "Trung tâm tăng tốc thu nhập ở phần sân sau tường thành"],
            ["Bầy 10 Ultimate Sacrifice Units", "Yêu cầu 100×..8× lính nền + 4.000G..10.000G", "Biến quân số dư thành Siêu Thủ lĩnh giảm tải số lượng Boids"],
        ],
        [4.2, 4.6, 8.0],
    )

    b.h1("7.8N. Thẩm định Độ Trễ & An toàn Luồng Âm thanh HWAVEOUT vs Trình chiếu Cutscene")
    b.p(
        "Trong mô hình 4 bộ đệm `MIX_BUFFERS = 4 x 512` mẫu ở tần số `44.100 Hz` của `Audio.hpp`, thời gian xử lý mỗi buffer chỉ đạt 11.6 ms (tổng pipeline ~46.4 ms). "
        "Kết hợp với `stopAllSfx()` triệt tiêu mọi tiếng ồn dư âm trong < 4 ms khi nhấn Pause hoặc thoát về Menu, chất lượng âm thanh sạch sẽ này phối hợp ăn ý cùng bộ biểu cảm "
        "khuôn mặt `Renderer3D::s_faceAnim` (lip-sync theo âm tiết, chớp mắt ngẫu nhiên, liếc mắt và `Head-Leads-Body` theo `ModelDrawer::s_dlgPose`) trong các cảnh hội thoại bán nguyệt."
    )

    b.h1("7.8O. Kiểm kê Lỗ hổng Tồn đọng Tại Điểm Đỉnh Beta 0.7.0 Chờ Vá Sang Beta 0.8.0")
    b.p(
        "Tổng kết toàn diện Chương 7 ghi nhận hai nhóm vấn đề cần xử lý ngay tại phiên bản tiếp theo (Beta 0.8.0): (1) Khẩu súng Arcane AR (bắn 0.16s chuẩn xác) và Arcane SR "
        "(Global Map 1.020 DMG) trên tường thành quá áp đảo, kết hợp `ENEMY_KILL_BOUNTY > 0` tạo cơ hội farm AFK; và (2) Sức mạnh cực đoan của ColossusCyclops (10 tỷ DMG & "
        "hất văng quân ta) cũng như nhu cầu mở rộng sang Acts VI–XII kèm kho vũ khí bắn tỉa 30 khẩu súng thật."
    )

    b.h1("7.8P. Giải phẫu So sánh Lưu thông Quân & Vàng Giữa Cầu Cũ (56u) vs Cầu Đôi Đá (114x136u)")
    b.p(
        "Thay đổi vật lý quan trọng nhất trên mặt đất của Beta 0.7.0 nằm ở phép tính bề rộng thông thủy tại cửa thành. Trên bản đồ cũ 880x680 (Beta 0.4–0.6), cây cầu gỗ "
        "rộng 56 tọa độ cho phép tối đa ~2–3 đơn vị giáp nặng đi song song, dẫn đến ùn ứ nghiêm trọng mỗi khi Miner quay đầu ngược chiều với đội hình HeavyKnight đang xông ra. "
        "Với cầu rút Drawbridge rộng `114x136u` (nửa chiều rộng an toàn ±60u) và cổng Gatehouse 110u kết hợp Thang nâng Vàng Gear-Lift tại bờ Đông `X = -152`, lưu lượng thông qua "
        "cổng tăng gấp hơn 3 lần mà xe ngựa GoldCaravan (180G/chuyến) không cần lọt vào trong thành."
    )
    b.table(
        ["Thông số Không gian Sân đấu (0.7.0)", "Act I (1300 x 720)", "Act II+ (1520 x 880)", "Lợi ích Cho Đội hình 9 Quân (Squad 1–9)"],
        [
            ["Chiều dài Trục Đông–Tây (X)", "X = -340 .. +960 (1.300u)", "X = -340 .. +1180 (1.520u)", "Đủ không gian dàn trận pháo đài, cầu đôi và tiền tuyến"],
            ["Bề rộng Bắc–Nam (Z)", "Z = -360 .. +360 (720u)", "Z = -440 .. +440 (880u)", "Cho phép 2–3 cụm tiểu đội 9 quân tạt cánh song song"],
            ["Vòm cổng & Cầu rút (Drawbridge)", "Gatehouse 110u; Cầu 114x136u", "2 Cổng Đôi 110u Bắc/Nam", "Xóa hoàn toàn điểm nghẽn nút cổ chai lúc tổng công kích"],
            ["Thông số Camera & Sương mù", "740Y / 510Z; Zoom 1.0–7.5x", "zFar = 4000; Fog 1750–3200", "Bao quát toàn bộ mặt trận siêu rộng mà không mất hậu cảnh"],
        ],
        [4.0, 3.6, 3.8, 5.4],
    )

    b.h1("7.8Q. Phân tích Toán học Chống Lạm phát Silver Coins & Chống Rigged Bot Casino")
    b.p(
        "Việc chuyển tên tệp kinh tế từ CR sang COINS (`500` khởi tạo) đi kèm hai hàng rào bảo vệ đồng tiền cực kỳ kỷ luật tại Beta 0.7.0: (1) Mọi đơn vị chiến dịch chỉ mở khóa "
        "nghiêm ngặt qua chiến thắng màn chơi (strictly behind campaign clears), không cho mua tắt bằng tiền sòng bạc; và (2) Sáu trò chơi Casino (Slots, Blackjack 21, European Roulette, "
        "Craps, Trebuchet Crash, Liar's Poker 10 Vòng) bị khóa trần cược `5.000 COINS` và giới hạn vận may 3 ván đầu, chuyển sang cơ chế House Cheat áp đảo nhà cái từ ván thứ 4 — "
        "ngăn chặn triệt để tình huống người chơi đứng cày Casino kiếm hàng triệu xu để phá nát cân bằng chiến dịch."
    )

    b.h1("7.8R. Kiểm chứng Chi tiết Quy trình Khôi phục Trận đấu (`medieval_battle_autosave.dat`)")
    b.p(
        "Để cơ chế Auto-Save mỗi 15 giây hoạt động trơn tru không làm khựng khung hình (frame hitch), cấu trúc snapshot chiến trường lưu tuần tự theo các khối dữ liệu phẳng "
        "(flat binary blocks): (a) Metadata trận (stageIdx, difficulty, currentWave, wallHp, gold, battleTime); (b) Danh sách các đơn vị Defenders & Undead đang sống kèm tọa độ X/Y/Z, "
        "HP hiện tại, `guardPos` và cờ RTS; (c) Trạng thái các Lều Tiền đồn `OutpostTent` và đường đạn đang bay. Nhờ vậy, chỉ với một cú nhấp `RESUME SAVED BATTLE`, người chơi tiếp tục "
        "ngay đúng khoảnh khắc trước khi thoát mà không phải đánh lại hàng chục wave đầu."
    )

    b.h1("7.8S. Phân tích Chi tiết Đường cong Sức mạnh 10 Siêu Chiến binh Hiến tế (x-10 / x-20)")
    b.p(
        "Bảng thống kê mở rộng cho thấy 10 Siêu Chiến binh Tối thượng không đơn thuần là những đơn vị có máu cao hơn mà sở hữu bộ kỹ năng kép (Active AoE Damage + Team Heal/Buff) "
        "kích hoạt mỗi 10–15 giây giúp đảo ngược cục diện giao tranh trong tích tắc. Việc yêu cầu vừa đủ quân số nền (`100× Knight` cho AscendedKnight ở 1-10, tới `8× Seraph` cho "
        "SeraphArchangel ở 5-20) vừa tốn lượng Gold lớn (`4.000G -> 10.000G`) tạo ra cơ chế tiêu thụ vàng cuối trận (Endgame Gold Sink) cực kỳ hợp lý sau khi Thang nâng Gear-Lift "
        "và TreasuryMint đi vào hoạt động ổn định."
    )
    b.table(
        ["Cặp Màn Mốc", "Siêu Chiến binh Ultimate", "Yêu cầu Hiến tế & Vàng", "Tác dụng Chiến thuật Trọng tâm"],
        [
            ["1-10 / 1-20", "AscendedKnight / UltimateHeavyBulwark", "100× Knight (4kG) / 40× Heavy (5.5kG)", "Nổ AoE + Hồi +380..1.850 HP hoặc +150 Armor cho tuyến đầu"],
            ["2-10 / 2-20", "UltimateFrostArchon / CavalryMarshal", "32× IceMage (5kG) / 26× Mounted (5.8kG)", "Đóng băng bão tuyết diện rộng hoặc Húc kỵ +35% ATK đồng đội"],
            ["3-10..4-20", "PaladinExarch .. RunicColossus", "24×..12× Đơn vị Nền (6k–7.5kG)", "Thanh tẩy hiệu ứng xấu & Gây choáng chống Juggernauts Act III–IV"],
            ["5-10 / 5-20", "DragonEmperor / SeraphArchangel", "10× Dragoon (8.5kG) / 8× Seraph (10kG)", "Thiêu rụi huyết tộc Vampire & Mega Heal giữ vững hàng quân Act V"],
        ],
        [2.4, 4.6, 4.4, 5.4],
    )

    b.h1("7.8T. Đánh giá Độ Phủ Tối ưu Bộ Đệm 64x64 Card Avatars & Tác động Lên Khởi tạo RAM")
    b.p(
        "Cơ chế `BakeSingleCardAvatarTexture` kết xuất mỗi khung hình một vài thẻ bài 64x64 pixel vào VRAM thông qua `glCopyTexImage2D` giúp thanh Bottom Deck có hàng chục đơn vị "
        "vẫn vẽ cực nhanh. Tổng dung lượng VRAM tiêu thụ cho 640 ô thẻ 64x64 RGBA8 tối đa chỉ vào khoảng `640 x 64 x 64 x 4 bytes = 10.48 MB` — cực kỳ nhẹ ngay cả với card đồ họa "
        "tích hợp Intel UHD phổ thông. Tuy nhiên, việc chỉ nướng khi người chơi lật tới trang thẻ bài mới cũng là nguyên nhân dẫn tới khựng nhẹ ở những trang có nhiều đơn vị nặng, "
        "tạo tiền đề cho `AvatarLoader` GDI+ JPEG ở Beta 0.10.0."
    )

    b.h1("7.8U. Tổng kết Giá trị Kiến trúc Core Engine Của Beta 0.7.0 Trong Chuỗi 10 Phiên bản")
    b.p(
        "Không quá lời khi khẳng định Beta 0.7.0 là nền móng kỹ thuật quan trọng nhất giúp dự án HvU chịu tải được các đợt mở rộng khổng lồ sau này: nhờ `Spatial Peer Grid 49x22`, "
        "bộ trộn `44.1 kHz waveOut`, cầu đôi `114x136u` + `Gear-Lift X=-152`, `Auto-Save 15s` (`MTDG`) và `Anti-Overkill`, toàn bộ hạ tầng cốt lõi đã sẵn sàng tiếp nhận Kho FPS 30 súng "
        "cùng 32 cao thủ Làng Ngô Gia Acts 6–7 tại Chương 8 (Beta 0.8.0)."
    )

    if tune.extra_level >= 1:
        b.h1("7.9. Phụ lục Đặc tả A: Bảng Công thức Hiến tế 10 Siêu Chiến binh Tối thượng (x-10 / x-20)")
        b.table(
            ["Mốc Màn", "Đơn vị Tối thượng (Ultimate)", "Đơn vị & Số lượng Hiến tế", "Phí Vàng", "Cơ chế Kỹ năng Kép (10–15s)"],
            [
                ["1-10", "AscendedKnight", "100× Knight", "4.000G", "AoE + Hồi +380..+1.850 HP đồng minh"],
                ["1-20", "UltimateHeavyBulwark", "40× HeavyKnight", "5.500G", "Khiên chấn + Cộng +150 ARM"],
                ["2-10", "UltimateFrostArchon", "32× IceMage", "5.000G", "Bão băng đóng băng + Hồi phục diện rộng"],
                ["2-20", "UltimateCavalryMarshal", "26× MountedKnight", "5.800G", "Xung kích kỵ binh + Tăng 35% ATK đồng đội"],
                ["3-10..4-20", "PaladinExarch..RunicColossus", "24×..12× Base Class", "6k–7.5kG", "Thanh tẩy + Chấn động diện rộng"],
                ["5-10 / 5-20", "DragonEmperor / SeraphArchangel", "10× Dragoon / 8× Seraph", "8.5k–10kG", "Hỏa long / Thánh thương hủy diệt + Mega Heal"],
            ],
            [2.0, 4.2, 3.6, 2.2, 4.8],
        )

    if tune.extra_level >= 2:
        b.h1("7.10. Phụ lục Đặc tả B: Bảng 4 Bậc Hỏa lực Cung thủ Tường thành (Beta 0.0.18 Raw Spec)")
        b.table(
            ["Cấp Độ (Lv)", "Chức danh Tường thành", "Tầm Bắn / Nhịp Đạn", "Xuyên Giáp & Hiệu ứng Đặc biệt"],
            [
                ["Lv 0 – 4", "Royal Longbowmen", "70m (350u) | 2.20s -> 1.56s", "Bắn cung vật lý chuẩn nhiều mũi tên"],
                ["Lv 5 – 9", "Heavy Steel Crossbowmen", "105m (525u) | 1.25s -> 0.85s", "Nỏ thép ngọc lục bảo xuyên 50% giáp"],
                ["Lv 10 – 15", "Arcane Magic AR", "110m (150m Overdrive) | 0.26–0.16s", "Liên thanh tự động + 75% pierce + tia 18u"],
                ["Lv 16 – 20", "Arcane Magic SR", "Toàn Bản đồ (Global) | 3.00s", "640–1.020 DMG, 90% pierce, 68u Nova + Stun 0.75s"],
            ],
            [2.4, 4.2, 4.6, 5.6],
        )

    if tune.extra_level >= 3:
        b.h1("7.11. Phụ lục Đặc tả C: Phân tích Bộ trộn Âm thanh 44.1 kHz & Độ Trễ Buffer")
        b.p(
            "Việc chia vòng đệm âm thanh waveOut thành 4 khối MIX_BUFFERS × 512 mẫu ở tần số 44.100 Hz cho độ trễ phần cứng mỗi khối xấp xỉ 512 / 44100 = 11.6 ms "
            "(tổng bộ đệm ~46.4 ms). Ngưỡng trễ này đủ nhỏ để âm thanh chém kiếm và nổ thùng đồng bộ sát khung hình 60 FPS (16.67 ms), đồng thời đủ lớn để luồng mixer "
            "không bị hụt dữ liệu (buffer underrun) khi CPU chính bận tính toán va chạm."
        )

    if tune.extra_level >= 4:
        b.h1("7.12. Phụ lục Đặc tả D: Định dạng Lưu trữ Nhị phân MTDB & MTDG (0.0.17 – 0.0.18)")
        b.p(
            "Hai phiên bản lưu trữ liên tiếp được bổ sung: MTDB (0x4D544442) lưu wallArcherLevel và mảng 128 phần tử unitDeployCounts[] phục vụ tính năng nhớ cỡ tiểu đội "
            "của từng loại quân; sau đó MTDG (0x4D544447) chèn thêm hai trường thời gian double totalPlayTimeSec và int64_t lastSavedUnixTime hiển thị ngay trên tiêu đề Menu Chính."
        )

    if tune.extra_level >= 5:
        b.h1("7.13. Phụ lục Đặc tả E: Quy trình Nướng Ảnh Chân dung 3D Thẻ Bài (64x64 Offscreen Baking)")
        b.p(
            "Để tránh phải vẽ toàn bộ mô hình 3D hàng chục nghìn đa giác của 15–20 thẻ bài dưới thanh Bottom Deck ở mọi khung hình (sẽ tiêu tốn ~10 ms GPU mỗi frame), "
            "main.cpp sử dụng cơ chế nướng lười biếng BakeSingleCardAvatarTexture: mỗi khung hình chỉ nướng tối đa một vài đơn vị nhìn thấy vào Texture 2D 64x64 qua glCopyTexImage2D, "
            "biến toàn bộ thẻ bài thành một tứ giác có texture siêu nhẹ."
        )

    if tune.extra_level >= 6:
        b.h1("7.14. Phụ lục Đặc tả F: Kết nối Tiến hóa Từ Beta 0.7.0 sang Beta 0.8.0")
        b.p(
            "Với hạ tầng Spatial Hash O(N), âm thanh 44.1 kHz, tự động lưu 15s và bản đồ rộng 1520x880 đã sẵn sàng ở Beta 0.7.0, trò chơi chính thức bước vào giai đoạn mở rộng "
            "nội dung bùng nổ ở Chương 8 (Beta 0.8.0): mở thêm chiến dịch tới Act 12 (128 lính mới + 40 Shop Troops), chế độ Tháp canh Bắn tỉa FPS 30 khẩu súng thật + 30 phụ kiện, "
            "Làng Ngô Gia 32 huyền thoại Acts 6–7 kèm bạo loạn thuế >=100k G, 9 bậc Cương thi Á Đông và 80 biến thể Ma cà rồng."
        )

    b.end_chapter(7, "Kết thúc Chương 7 — Thẩm định toàn diện Beta 0.7.0 (hợp nhất 0.0.17 – 0.0.18)")
