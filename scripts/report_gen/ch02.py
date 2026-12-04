# -*- coding: utf-8 -*-
"""Chương 2: BETA 0.2.0 (Hợp nhất Beta 0.0.4 – 0.0.6) — Chuyên khảo 24 trang."""


def build_chapter_02(b, tune):
    b.start_chapter(
        2,
        "CHƯƠNG 2  |  HỢP NHẤT BETA 0.0.4 – 0.0.6",
        "BETA 0.2.0 — KHÔNG QUÂN CHIẾN THUẬT, CHẾ ĐỘ ENDLESS SURVIVAL & 5 TIỂU BOSS CALAMITY",
        "Zoom chiến thuật 10x và điều hướng bản đồ AoE, đạn đạo vật lý theo góc tiếp tuyến, Phi đội Không chiến SkyRider, Chế độ Endless kèm Lều tiền đồn tự nổ 4.000 AoE, 10 Đơn vị Hỗ trợ và 5 Tiểu Boss Calamity phá đội hình.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.2.0 (HỢP NHẤT BETA 0.0.4, 0.0.5 & 0.0.6)",
        [
            "• Mở rộng Trục Tác chiến Không gian: Đưa lực lượng Không quân (SkyRider, Valkyrie, Dragonhawk) lên cao độ Y = 24.0u miễn nhiễm cận chiến, kết hợp vật lý đạn đạo xoay góc tiếp tuyến thực tế.",
            "• Khai sinh Chế độ Endless Survival: Vòng lặp Ngày/Đêm vô tận, phục hồi bình minh 25–65%, Doanh trại Lều Tiền đồn (Outpost Military Tent) sinh quân mỗi 10s và phát nổ 4.000 AoE khi sập.",
            "• Đa dạng Hóa Bộ binh Hỗ trợ & Thử thách Endgame: Bổ sung đủ 10 lớp Support chuyên biệt (Priest..SupportThrower), Bottom Deck 5 tab phân loại, quy luật tăng tiến +100 HP / +10 DMG mỗi ngày và 5 Calamity Mini-Bosses cứ mỗi 5 ngày.",
        ],
        theme="navy",
    )

    b.h1("2.1. Camera Zoom Chiến thuật (1.0x–10.0x) & Điều hướng Bản đồ Kéo AoE (Beta 0.0.4)")
    b.p(
        "Khi mật độ đơn vị tăng lên và các pha giao tranh trải dài từ hào thành Tây sang cổng nghĩa địa Đông, góc nhìn cố định của Beta 0.1.0 không còn đủ linh hoạt "
        "cho cả tác chiến vi mô lẫn quan sát tổng thể. Beta 0.2.0 trang bị hệ thống Camera Zoom đa cấp từ 1.0x đến 10.0x kết hợp cơ chế kéo bản đồ theo chuẩn Age of Empires. "
        "Người chơi lăn con lăn chuột để phóng to thẳng vào vị trí mặt đất nằm ngay dưới con trỏ (cursor-targeted zoom), giữ nét cận cảnh từng nhát chém mà không làm "
        "trôi mục tiêu ra khỏi tâm màn hình."
    )
    b.p(
        "Để điều hướng ngang dọc mượt mà, hệ thống hỗ trợ đồng thời 4 phương thức: giữ nút chuột giữa (MMB drag), kéo nút chuột phải (RMB drag với ngưỡng phân biệt kéo > 6px "
        "để không xung đột với cú nhấp RMB ra lệnh quân), rê chuột vào mép màn hình (Screen Edge Scrolling) và bấm phím W/A/S/D hoặc các phím mũi tên. Khi đang kéo, một "
        "la bàn chỉ hướng 4 chiều bán trong suốt hiện ra ngay cạnh biểu ngữ hướng dẫn trên HUD; và bất kỳ lúc nào người chơi nhấn phím 'C', 'R', Home hoặc nút RESET [C], "
        "camera lập tức đưa góc nhìn về tâm chuẩn của chiến trường trong khi vẫn bị kẹp biên an toàn chống trượt ra ngoài địa hình."
    )
    b.table(
        ["Chế độ Điều hướng Camera", "Phím / Chuột Kích hoạt", "Logic Toán học & Ngưỡng Xử lý", "Lợi ích Chiến thuật"],
        [
            ["Cursor-Targeted Zoom", "Cuộn Mouse Wheel (1.0x–10.0x)", "Dịch targetX/Z tỷ lệ theo chênh lệch raycast chuột", "Soi cận cảnh Boss / Mỏ quặng không mất dấu"],
            ["MMB / RMB Drag Panning", "Giữ MMB hoặc kéo RMB > 6px", "Cập nhật pan theo dx/dy chuẩn hóa theo độ cao camera", "Lướt nhanh dọc mặt trận dài hàng trăm đơn vị"],
            ["Screen Edge Scrolling", "Đưa chuột vào viền 18px bốn cạnh", "Vận tốc dịch chuyển đều theo effectiveDt", "Rảnh tay điều khiển quân vẫn quét được bản đồ"],
            ["Keyboard Panning & Reset", "WASD / Mũi tên; Reset: C / R / Home", "Kẹp ClampCameraTarget() trong phạm vi bản đồ", "Đưa góc nhìn về bức tường thành trong tích tắc"],
        ],
        [4.0, 3.8, 5.2, 3.8],
    )

    b.h1("2.2. Vật lý Đạn đạo Thực tế & Góc Xoay Tiếp tuyến Quỹ đạo Bay")
    b.p(
        "Thay thế cơ chế đạn bay tức thời phi vật lý trước đây, Beta 0.2.0 thiết lập bộ thông số tốc độ bay thực tế cho toàn bộ đường đạn trong struct ActiveProjectile "
        "(GameManager.hpp): tên cung thủ bay với vận tốc xấp xỉ ~175 u/s, đạn phép thuật bay ~135 u/s, trong khi bom thùng thuốc nổ và đá công thành di chuyển theo đường cong "
        "parabol rõ rệt tùy thuộc vào khoảng cách ngang giữa xạ thủ và mục tiêu."
    )
    b.p(
        "Quan trọng hơn về mặt thị giác 3D, hướng mũi nhọn của từng mũi tên hoặc ngọn lao không chiến không nằm ngang cứng nhắc mà xoay liên tục theo vector vận tốc "
        "tức thời thông qua công thức theta = -atan2(v_y, v_xz). Trong nửa đầu quỹ đạo (khi tiến độ progress < 0.5), mũi tên ngẩng lên bám theo đường parabol tăng dần; "
        "qua đỉnh cao peakY, mũi tên chúc xuống cắm thẳng vào đội hình Undead kèm vệt hạt lửa/băng nguyên tố bay theo sau đuôi."
    )
    b.code_block(
        "Tính toán Quỹ đạo Parabol & Góc Tiếp tuyến Đạn đạo (GameManager.hpp)",
        [
            "// Đạo hàm tung độ theo tiến độ t trong [0, 1] cho parabol 4 * peakY * t * (1 - t):",
            "float vy = 4.0f * proj.peakY * (1.0f - 2.0f * proj.progress) / std::max(0.05f, proj.duration);",
            "float vxz = horizDist / std::max(0.05f, proj.duration);",
            "float pitchDeg = -std::atan2(vy, vxz) * (180.0f / 3.14159265f);",
            "glRotatef(yawDeg, 0, 1, 0); glRotatef(pitchDeg, 0, 0, 1); // Mũi tên chúc theo hướng bay thực",
        ],
    )

    b.h1("2.3. Phi đội Không chiến Boutique (Flying Troops) & Luật Miễn nhiễm Cận chiến")
    b.p(
        "Nhằm phá vỡ cấu trúc chiến đấu một mặt phẳng ở Beta 0.1.0, Beta 0.0.4 mở ra tab 'FLYING TROOPS' trong Cửa hàng Mỹ phẩm (SkinShop) gồm 3 đơn vị không chiến "
        "hùng mạnh: Sky Griffin Rider, Celestial Valkyrie và Dragonhawk Raider. Khi xuất kích, các đơn vị mang cờ isFlying = true giữ cao độ ổn định tại Y = 24.0 đơn vị, "
        "sải cánh bay lượn phía trên đầu bộ binh và ném xuống mặt đất những ngọn lao/mũi tên chính xác, đồng thời in bóng elip đậm rõ nét trên nền đất bên dưới."
    )
    b.p(
        "Luật tương tác trục độ cao (Y-Axis Immunity Logic) được thực thi nghiêm ngặt: mọi xác sống cận chiến dưới mặt đất hoàn toàn bất lực trước không quân và "
        "không thể chọn mục tiêu lên Y = 24.0; chỉ có Xạ thủ Xương (ZombieArcher, ZombieSniper) và Pháp sư/Boss (ZombieWarlock, Necromancer, OverlordBoss) mới sở hữu "
        "năng lực ngắm bắn lên không trung. Cơ chế này tạo ra bài toán khắc chế hai chiều mới mẻ dù ở giai đoạn đầu Act 1 dễ làm người chơi áp đảo nếu đối phương thiếu cung thủ."
    )

    b.h1("2.4. Boss Overlord Malakor Stage 1-10: 5 Pha Bất tử & Chiêu Thức Apocalyptic Nova")
    b.p(
        "Trùm cuối Act I tại Stage 1-10 — Overlord Malakor (20.000 Max HP) — được nâng cấp từ một con quái nhiều máu thành trận đấu trùm 5 Pha có cấu trúc chặt chẽ. "
        "Cứ mỗi khi lượng máu của Malakor sụt giảm đúng 4.000 HP, Boss chuyển pha ngay lập tức và kích hoạt lá chắn bất tử kéo dài 7.0 giây (isInvulnerable = true). "
        "Trong lúc gồng năng lượng, hành vi chiến đấu của Overlord biến đổi qua từng pha từ bắn loạt cầu bóng tối, triệu hồi cung thủ xương, gọi kỵ sĩ tử thần tới mưa hủy diệt."
    )
    b.p(
        "Khi đồng hồ 7 giây kết thúc, Malakor giải phóng vụ nổ Apocalyptic Nova trong bán kính 10–12 mét (30 tọa độ thế giới) gây sát thương chí tử 999.999 DMG, "
        "quét sạch mọi Hiệp sĩ hay Thiết giáp đang áp sát. Ngoại lệ duy nhất trên toàn chiến trường là Sát thủ (UnitType::Assassin): khi gặp Nova, Assassin kích hoạt "
        "trạng thái lướt né bóng tối (isShadowDodging) phóng ngược về sau thoát chết ngoạn mục, đồng thời nhận hiệu ứng cuồng nộ +75 sát thương cộng thêm và tăng tốc độ đánh. "
        "Kể từ Pha 4, Boss còn bật khả năng tự hồi 1% Max HP (200 HP) mỗi 25 giây kèm hiệu ứng hạt ngọc lục bảo để trừng phạt đội hình thiếu sát thương dứt điểm."
    )

    b.table(
        ["Pha Overlord Malakor", "Ngưỡng HP Kích hoạt", "Thời gian Miễn nhiễm", "Kỹ năng & Triệu hồi Đặc trưng", "Đối sách Khắc chế Chuẩn"],
        [
            ["Phase 1 (Khởi đầu)", "20.000 -> 16.000 HP", "Không", "Đánh cận chiến + Cầu bóng tối cơ bản", "Dùng HeavyKnight giữ chân, Cung thủ thành bắn rỉa"],
            ["Phase 2 (80% HP)", "16.000 -> 12.000 HP", "7.0s -> Nova 999k", "Triệu hồi Skeleton Archers + Tăng nhịp bắn", "Rút cụm bộ binh lùi khỏi bán kính 30u trước giây thứ 7"],
            ["Phase 3 (60% HP)", "12.000 -> 8.000 HP", "7.0s -> Nova 999k", "Triệu hồi Death Knight Chargers bọc cánh", "Để Assassin ở lại né bóng tối ăn buff +75 ATK"],
            ["Phase 4 (40% HP)", "8.000 -> 4.000 HP", "7.0s -> Nova + Regen", "Bắt đầu tự hồi 1% Max HP (200 HP) mỗi 25s", "Dồn IceMage/Pyromancer + WarDrummer đốt DPS"],
            ["Phase 5 (20% HP)", "4.000 -> 0 HP", "7.0s -> Cataclysm", "Mưa đạn bóng tối liên hoàn tốc độ cực đại", "Tung nốt Thùng nổ + Pháo công thành dứt điểm"],
        ],
        [3.2, 3.2, 3.0, 4.0, 3.4],
    )

    b.h1("2.5. Chế độ Sinh tồn Vô tận (Endless Survival) & Chu kỳ Phục hồi Bình minh (Beta 0.0.5)")
    b.p(
        "Để giải bài toán giá trị chơi lại sau khi kết thúc 10 màn đầu, Beta 0.0.5 giới thiệu chế độ Endless Survival hoạt động theo chu kỳ Ngày/Đêm liên hoàn "
        "(DAY 1, DAY 2, DAY 3...) không có hồi kết. Mỗi khi phòng tuyến đứng vững tới bình minh ngày mới, hệ thống kích hoạt pha tái thiết Citadel Dawn Reinforcement: "
        "tất cả quân lính sống sót được hồi ngẫu nhiên từ 25% đến 65% lượng máu tối đa và tự động hành quân quay về vị trí đóng chốt ban đầu (guardPos) bảo vệ cổng thành."
    )
    b.p(
        "Nhằm duy trì nguồn lực dài hạn cho các trận chiến kéo dài hàng chục ngày, bản đồ Endless đặt sẵn hai mỏ khoáng sản vĩnh cửu không bao giờ cạn kiệt cho đội quân "
        "Gold Miner khai thác song song với mật độ quái vật Undead tăng tiến liên tục: từ Titan Giáp nặng, Necromancer triệu hồi xác sống tới Kỵ sĩ Tử thần và cung thủ."
    )

    b.h1("2.6. Doanh trại Lều Tiền đồn Tự trị & Cơ chế Nổ Cảm tử 4.000 AoE")
    b.p(
        "Một trong những sáng tạo cơ học thú vị nhất của Beta 0.2.0 là cơ chế Lều Quân sự Tiền đồn (Outpost Military Tent) cho phép biến những chiến binh dạn dày kinh nghiệm "
        "thành điểm tựa tiến công giữa đồng không mông quạnh. Khi các đơn vị được triển khai ngoài chiến trường trụ vững từ 60 giây trở lên trong trạng thái có ít nhất 2 đồng đội "
        "đứng gần bên cạnh, họ tự động dựng lên một doanh trại dã chiến mang cờ hiệu Hoàng gia."
    )
    b.p(
        "Lều Tiền đồn đảm nhiệm hai chức năng kép cực kỳ lợi hại: (1) Hoạt động như doanh trại tiền phương tự động chiêu mộ và thả thêm quân tiếp viện ra chiến trường mỗi 10 giây "
        "mà không tốn vàng của người chơi; (2) Đóng vai trò nam châm thu hút và cạm bẫy nổ cảm tử: các đợt sóng Undead bị thu hút tấn công phá lều, và ngay khoảnh khắc lều bị "
        "đánh sập, kho đạn dự trữ bên trong phát nổ giải phóng 4.000 sát thương diện rộng trong bán kính 85 đơn vị, quét sạch hàng chục quái vật xung quanh chỉ trong tích tắc."
    )

    b.h1("2.7. Tuyển tập 10 Đơn vị Hỗ trợ Chuyên biệt (Priest .. SupportThrower)")
    b.p(
        "Bản cập nhật Beta 0.0.5 mở rộng chiều sâu xây dựng đội hình gấp bội bằng việc bổ sung đồng loạt 10 đơn vị Hỗ trợ (Support Specialists) trong Common.hpp và Unit.hpp, "
        "kèm tab xem trước riêng 'SUPPORT TROOPS' trong cửa hàng. Mỗi đơn vị đảm nhận một mắt xích riêng biệt từ hồi máu đơn/đa mục tiêu, tạo khiên giảm nửa sát thương, "
        "tăng tốc độ đánh/chạy, xóa bỏ hiệu ứng đốt/làm chậm cho tới ném axit phá giáp và lựu đạn làm choáng."
    )
    b.table(
        ["Đơn vị Hỗ trợ (UnitType)", "Nhóm Tác chiến", "Thông số Kỹ năng Chính thức (Beta 0.2.0)", "Tình huống Sử dụng Tối ưu"],
        [
            ["Priest (Linh mục)", "Sustained Healer", "Cầu nguyện hồi liên tục +45 HP cho 3 đồng minh ít máu nhất", "Cắm tuyến hai sau hàng HeavyKnight"],
            ["BattleMedic (Bác sĩ)", "Triage Burst Heal", "Chạy áp sát đồng đội nguy kịch, hồi +110 HP & +25 Giáp tạm", "Cứu Tướng/Titan khi dính đòn chí mạng"],
            ["ShieldSmith (Thợ rèn)", "Armor Enchanter", "Đập búa Rune tặng +35 Armor trong bán kính 70u", "Bảo vệ đội hình đông Knight trước Archer"],
            ["WarDrummer (Cổ động)", "Offensive Aura", "Gõ trống trận tăng +30% Damage & +25% Speed (bán kính 80u)", "Khuếch đại DPS dồn Boss & Flag Wave"],
            ["AegisKnight (Hộ vệ)", "Damage Mitigation", "Tạo vòm Aegis giảm 50% mọi sát thương nhận & hồi +60 HP", "Chặn đòn nổ Calamity Mini-Boss"],
            ["Alchemist (Giả kim)", "Hybrid Vapor/Acid", "Ném hơi hồi +75 HP hoặc bình Axit gây 65 DMG & chậm 40%", "Làm mềm giáp cụm Bulwark đông đúc"],
            ["Bannerman (Hiệu kỳ)", "Mobility Aura", "Phát hào quang +20% Damage & +20% Move Speed quanh cờ", "Giúp kỵ binh áp sát cung thủ xương nhanh"],
            ["Chaplain (Tuyên úy)", "Debuff Cleanse", "Xóa hiệu ứng Slow & Burn cho đồng đội +25 Armor & +50 HP", "Khắc chế Blight Behemoth & Pháp sư lửa"],
            ["SupplyQuartermaster", "Logistics Reset", "Rải hòm tiếp tế hồi +55 HP và đặt lại bộ đếm cooldown đánh", "Giúp HeavyKnight đánh dồn liên tục"],
            ["SupportThrower", "Crowd Control", "Ném lựu đạn ánh sáng gây 60 AoE DMG, stun 2.0s & +25% Speed", "Ngắt nhịp xung phong của ZombieSprint"],
        ],
        [3.6, 3.0, 5.8, 4.4],
    )

    b.h1("2.8. Cải tổ Thanh Chọn Quân Đáy Màn hình (Bottom Deck), 5 Bộ lọc & Phân trang")
    b.p(
        "Sự bổ sung 10 lính Support cùng Không quân khiến thanh chọn quân dọc bên trái màn hình cũ bị quá tải hoàn toàn. Beta 0.0.5 chuyển toàn bộ thanh thẻ bài xuống vùng "
        "trung tâm phía dưới màn hình (Bottom Selection Dock), giải phóng 100% góc nhìn cánh trái cho Đô thị và cổng thành. Trên thanh Dock mới xuất hiện 5 tab phân loại "
        "tức thì: [ALL], [MELEE], [RANGED], [SUPPORT] và [SIEGE], giúp chỉ huy lọc đúng lớp quân cần thả chỉ bằng một cú nhấp chuột."
    )
    b.p(
        "Mỗi thẻ bài được thiết kế nhỏ gọn với dải màu phân biệt vai trò, biểu trưng chữ viết tắt rõ ràng ([PRS], [MED], [SWD], [BMB]...), nhãn giá vàng, lớp phủ quét "
        "thời gian hồi chiêu (cooldown sweep overlay) và hai nút lật trang [◀ PREV] / [NEXT ▶] kèm chỉ số PAGE X/Y. Đồng thời, các huy hiệu chọn quân RTS và banner hướng dẫn "
        "được đẩy lên nằm gọn ngay phía trên thanh Dock nhằm loại bỏ tuyệt đối tình trạng các phần tử HUD đè lên nhau."
    )

    b.h1("2.9. Quy luật Tăng tiến Hàng ngày & Bộ 5 Tiểu Boss Calamity Phá Đội hình (Beta 0.0.6)")
    b.p(
        "Phiên bản hợp nhất 0.0.6 hoàn thiện vòng lặp Endless bằng hai cơ chế gây áp lực trực tiếp lên kết cấu đội hình người chơi: thứ nhất là quy luật tăng chỉ số quái "
        "theo từng ngày: mỗi khi mặt trời mọc sang ngày mới, mọi Undead đang tồn tại trên sân lẫn lính mới sinh đều được cộng thêm (Day - 1) * 100 HP, (Day - 1) * 10 DMG "
        "và +2.5 Armor, kèm tia lửa đỏ báo hiệu trên thân và thanh theo dõi trực tiếp trên đỉnh HUD (ví dụ: DAY 4 [HORDE: +300 HP/+30 DMG] - BOSS IN 1 DAYS)."
    )
    b.p(
        "Thứ hai, cứ đúng chu kỳ 5 ngày một lần (Ngày 5, 10, 15, 20, 25, 30...), tiếng kèn cảnh báo thảm họa vang lên triệu hồi một trong 5 Tiểu Boss Calamity khổng lồ "
        "(tất cả đều có Kháng Nổ 70% Blast Resistance và thưởng nóng +300 Gold khi bị tiêu diệt). Khác với lính thường, cả 5 Tiểu Boss được lập trình chuyên biệt để "
        "phá vỡ đội hình co cụm (Anti-Deathball Formation-Breakers):"
    )
    b.table(
        ["Ngày Xuất hiện", "Tiểu Boss Calamity", "Chỉ số Gốc (+Scale/Ngày)", "Chiêu thức Phá Đội hình & Chu kỳ", "Tác động lên Bố trí Quân"],
        [
            ["Ngày 5, 30, 55...", "Grave Titan Golem", "7.500 HP | 75 ARM | 110 DMG", "Seismic Quake Stomp (8s): 85 DMG, hất lùi 48u, stun 1.8s", "Ép xạ thủ đứng lùi xa khỏi tiền tuyến"],
            ["Ngày 10, 35, 60...", "Abyssal Juggernaut Butcher", "8.800 HP | 80 ARM | 130 DMG", "Bulldozer Cleave Charge (8.5s): húc hất ngang ±45u", "Xé toạc chính diện; lộ sườn cho kỵ binh"],
            ["Ngày 15, 40, 65...", "Dread Revenant Warlord", "7.000 HP | 85 ARM | 105 DMG", "Blade Tempest (7.5s): xoáy lốc đẩy 55u & reset đánh", "Làm giảm mạnh DPS cận chiến co cụm"],
            ["Ngày 20, 45, 70...", "Blight Behemoth Abomination", "9.500 HP | 70 ARM | 100 DMG", "Caustic Slime Eruption (8s): đẩy 42u + bùn độc làm chậm", "Bắt buộc dùng Chaplain giải độc/slow"],
            ["Ngày 25, 50, 75...", "Nether Void Colossus", "11.000 HP | 90 ARM | 145 DMG", "Singularity Cataclysm (9s): hút tâm rồi nổ văng 360°", "Phá hoàn toàn trật tự Support/Archer hậu tuyến"],
        ],
        [2.6, 3.8, 3.4, 4.0, 3.0],
    )

    b.h1("2.10. Phân tích Toán học Điểm Bão Hòa Endless & Rủi ro Time-To-React")
    b.p(
        "Kiểm định cân bằng bằng mô hình đạo hàm tăng trưởng tại Beta 0.2.0 phát hiện ra một giới hạn thú vị trong công thức +100 HP / +10 DMG mỗi ngày của Beta 0.0.6: "
        "vì tốc độ tăng sức mạnh của quái là hàm tuyến tính bậc nhất f(D) = Base + 100*(D-1), trong khi tổng lượng hồi máu (HPS) và cộng hưởng sát thương của người chơi "
        "khi ghép đủ 10 lớp Support + Lều Tiền đồn + Không quân lại tạo thành chuỗi tăng theo thời gian sống, một đội hình hoàn chỉnh thường vượt qua ngưỡng cân bằng "
        "khoảng Ngày 10–14 và rơi vào trạng thái 'bất tử cục bộ' (stalemate). Phát hiện toán học này giải thích chính xác vì sao đến Beta 0.5.0 công thức Endless phải được "
        "đổi thành hàm mũ std::pow(1.75f, day - 1) và cho phép quái tấn công phá hủy Lều Tiền đồn."
    )
    b.p(
        "Đồng thời, ở Stage 1-10, vụ nổ 999.999 DMG của Malakor ở thời điểm Beta 0.0.4 mới chỉ báo hiệu qua trạng thái bất tử 7s của Boss mà chưa vẽ vòng đỏ cảnh báo bán kính "
        "30u dưới mặt đất (Ground Telegraph Circle), khiến người chơi mới khó căn chính xác mép an toàn 10–12m để lùi quân ngoài việc dùng Assassin."
    )

    b.h1("2.11. Bảng Đối chiếu Mở rộng Nội dung Giữa Beta 0.1.0 và Beta 0.2.0")
    b.table(
        ["Hạng mục Hệ thống", "Beta 0.1.0 (Nền tảng)", "Beta 0.2.0 (Không quân & Endless)", "Tỷ lệ Tăng trưởng / Đột phá"],
        [
            ["Điều khiển Camera", "Cố định góc nhìn đẳng cự", "Zoom 1.0x–10.0x, MMB/RMB Drag, Edge Scroll, Reset [C]", "Tự do quan sát toàn mặt trận 3D"],
            ["Chiều cao Chiến trường", "Mặt phẳng bộ binh Y = 0", "Không quân Y = 24.0u miễn nhiễm cận chiến + Bóng đổ", "Mở chiều trục thứ ba trong khắc chế"],
            ["Vật lý Đường đạn", "Bay gần như tức thời", "Tên 175 u/s, Phép 135 u/s, Xoay góc -atan2(vy,vxz)", "Nâng cao trực quan và tính toán đón đầu"],
            ["Số lượng Quân Hỗ trợ", "0 (chỉ Knight, Heavy, Miner)", "10 Support Specialists + 3 Flying Troops Boutique", "Tăng gấp 3x số lượng lựa chọn đội hình"],
            ["Chế độ Sinh tồn", "Chưa có (chỉ Campaign)", "Endless Survival (Day/Night) + Outpost Tents 4.000 AoE", "Mở vòng lặp Endgame vô tận"],
            ["Thử thách Boss", "Empress bất tử 1-5", "Overlord Malakor 5 Pha + 5 Calamity Mini-Bosses", "Đòi hỏi micro lùi quân né Nova & phá đội hình"],
        ],
        [3.6, 3.8, 5.4, 4.0],
    )

    b.h1("2.12. Ma trận Rủi ro FMEA & Điểm nghẽn Phát sinh ở Beta 0.2.0")
    b.table(
        ["ID FMEA", "Vấn đề / Điểm yếu Kỹ thuật", "Tác động Gameplay / Hệ thống", "Mức Rủi ro", "Kế hoạch Vá ở Bản Sau"],
        [
            ["FMEA-2.01", "Hàm tăng tiến Endless +100 HP tuyến tính quá hiền", "Người chơi đủ combo 10 Support đứng bất tử vô hạn", "240 (Cao)", "Beta 0.5.0: Đổi thành 1.75^(Day-1) & Phá Lều"],
            ["FMEA-2.02", "Thiếu vòng đỏ báo vùng nổ 999k Nova của Malakor", "Người chơi mới chết sạch tuyến đầu khó căn mép 30u", "196 (TB)", "Beta 0.4.0: drawGroundTelegraphCircle 60u"],
            ["FMEA-2.03", "Nhiều đơn vị mới dùng khối hình hộp thẳng chưa uốn khớp", "10 Support & Mini-Boss trông thô cứng hoặc xoay ngang", "180 (TB)", "Beta 0.4.0: Skeletal Joint Hierarchy & +X Facing"],
            ["FMEA-2.04", "Chưa khóa 4 Support đầu qua hợp đồng tiền tệ CR", "Người chơi có sẵn bài giải sớm nếu thiếu phân tầng", "135 (Thấp)", "Beta 0.3.0: Support Contracts & Minigame Locks"],
            ["FMEA-2.05", "Tệp nhạc vẫn dùng file PopCap bên ngoài chưa tự chủ", "Rủi ro bản quyền IP âm thanh & phong cách thiếu đồng bộ", "210 (Cao)", "Beta 0.3.0: Tổng hợp 100% Medieval WAV OST"],
        ],
        [2.0, 4.8, 4.4, 2.0, 3.6],
    )

    b.h1("2.13. Bộ Ca Kiểm thử Hồi quy & Xác minh Hành vi (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Đạt Chuẩn"],
        [
            ["QA-2.01", "Zoom 1.0x–10.0x dưới Con trỏ", "Đưa chuột vào mỏ quặng và lăn bánh xe lên 10.0x", "Camera phóng thẳng vào mỏ quặng mà tâm điểm chuột không lệch"],
            ["QA-2.02", "Phân biệt RMB Drag vs Click", "Rê RMB 20px rồi nhấp nhanh RMB xuống đất", "Rê > 6px chỉ kéo camera; nhấp nhanh < 6px ra lệnh cho tiểu đội"],
            ["QA-2.03", "Góc tiếp tuyến Đạn đạo", "Cho 5 cung thủ và Pyromancer cùng bắn ở tầm 250u", "Mũi tên ngẩng lên nửa đầu parabol và chúc xuống chính xác nửa sau"],
            ["QA-2.04", "SkyRider Melee Immunity", "Cho SkyRider bay ngang qua cụm ZombieStandard & Sprint", "Zombie mặt đất không thể chém trúng Y=24; chỉ Archer/Warlock bắn được"],
            ["QA-2.05", "Malakor Nova & Assassin Dodge", "Đưa Assassin + Knight đánh Malakor xuống mốc 16.000 HP", "Knight chết do 999.999 DMG sau 7s; Assassin lướt bóng né & nhận +75 ATK"],
            ["QA-2.06", "Endless Dawn Heal & GuardPos", "Kéo quân ra X=450 và sống sót hết Ngày 1", "Khi sang Ngày 2 quân hồi 25–65% HP và tự đi về guardPos"],
            ["QA-2.07", "Outpost Tent 60s & 4k AoE", "Giữ 3 quân ngoài sân >= 60s rồi cho Zombie đánh sập Lều", "Lều dựng tự động, đẻ quân mỗi 10s và nổ 4.000 DMG bán kính 85u khi sập"],
            ["QA-2.08", "10 Support Synergy Stack", "Triển khai đủ Priest, ShieldSmith, WarDrummer, Chaplain", "Các tia hồi máu, giáp +35, tốc đánh +30% và cleanse hoạt động đồng thời"],
            ["QA-2.09", "Bottom Deck Filter & Page", "Chuyển qua 5 tab [ALL..SIEGE] và nhấn [NEXT ▶]", "Lọc chính xác theo vai trò; lật trang mượt mà không đè badge RTS"],
            ["QA-2.10", "Calamity Mini-Boss Day 5–25", "Chơi Endless tới Ngày 5, 10, 15, 20, 25", "Mỗi mốc 5 ngày xuất hiện đúng Mini-Boss phá đội hình + thưởng 300G"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("2.14. Phân tích Cộng hưởng Hồi máu & Tương khắc Support tại Beta 0.2.0")
    b.p(
        "Sự góp mặt đồng thời của 10 chuyên gia hỗ trợ biến bài toán phối hợp đội hình thành một đồ thị cộng hưởng có trọng số: Priest đảm bảo hồi máu nền liên tục (+45 HP x 3 mục tiêu), "
        "BattleMedic xử lý sốc sát thương (+110 HP + 25 Armor), ShieldSmith + AegisKnight dựng tầng giảm sát thương kép (+35 Giáp cộng với giảm 50% sát thương vào), trong khi "
        "WarDrummer + Bannerman + SupplyQuartermaster cộng hưởng tốc độ và sát thương đầu ra khiến HeavyKnight có thể giữ vững tiền tuyến trước hàng chục quái vật. "
        "Điều đáng khen trong thiết kế là SupportThrower và Alchemist vừa mang tính hỗ trợ vừa góp phần kiểm soát đám đông (stun 2.0s / slow 40% / trừ giáp), tránh tình trạng "
        "quân hỗ trợ đứng im vô dụng khi không ai mất máu."
    )

    b.h1("2.14B. Toán học Chiếu Ngược Con trỏ (Cursor-Targeted Zoom) & Raycast Mặt đất")
    b.p(
        "Để lăn chuột phóng to 1.0x–10.0x ngay tại vị trí mỏ vàng hay tiểu đội mà không bị lệch tâm khung hình, hệ thống camera thực hiện hai bước giải tọa độ qua gluUnProject "
        "tại mặt phẳng chiến trường Y = 0 trước và sau khi thay đổi biến zoomFactor. Độ dịch chuyển sai lệch (deltaX, deltaZ) giữa điểm mặt đất cũ và điểm mặt đất mới dưới cùng "
        "tọa độ pixel con trỏ lập tức được cộng bù vào (camTargetX, camTargetZ), tạo cảm giác điểm đang trỏ dính chặt vào đầu chuột."
    )
    b.code_block(
        "Logic Thu phóng Bám Con trỏ & Phân biệt Rê RMB vs Lệnh Di chuyển (Renderer3D.hpp / main.cpp)",
        [
            "Vec3 beforeGround = unprojectMouseToPlaneY0(mouseX, mouseY);",
            "cameraZoom = std::clamp(cameraZoom * zoomStep, 1.0f, 10.0f);",
            "Vec3 afterGround  = unprojectMouseToPlaneY0(mouseX, mouseY);",
            "camTargetX += (beforeGround.x - afterGround.x);",
            "camTargetZ += (beforeGround.z - afterGround.z);",
            "clampCameraTargetToBattlefield(); // Chống trượt camera ra ngoài biên bản đồ",
            "// Rê chuột phải vượt ngưỡng 6px chuyển sang Panning thay vì lệnh di chuyển quân RTS:",
            "if (rmbHeld && hypot(curX - rmbDownX, curY - rmbDownY) > 6.0f) isPanningCamera = true;",
        ],
    )
    b.p(
        "Cơ chế tách ngưỡng 6px là một quyết định UX then chốt: nếu người chơi bấm thả chuột phải nhanh trong bán kính <= 6px, trình xử lý xem đó là cú nhấp ra lệnh cho "
        "nhóm quân đang được chọn di chuyển hoặc tập kích; ngược lại, khi biên độ kéo vượt quá 6px, cờ isPanningCamera được bật để lướt màn hình mà không làm xáo trộn "
        "đội hình chiến đấu hiện tại."
    )

    b.h1("2.14C. Động học Đạn đạo 3D Theo Góc Tiếp tuyến & Vận tốc Thực")
    b.p(
        "Trước Beta 0.2.0, mũi tên và cầu phép thường bay ngang cứng hoặc lao quá nhanh khó quan sát quỹ đạo. Phiên bản này hiệu chỉnh lại vận tốc thực tế cho Arrow (175.0 u/s) "
        "và MagicBolt (135.0 u/s), đồng thời tính toán đạo hàm tức thời theo thời gian của quỹ đạo parabol y(t) để xoay mũi tên theo đúng vector vận tốc tiếp tuyến."
    )
    b.table(
        ["Thành phần Vector Đạn đạo", "Biểu thức Toán học (t in [0, duration])", "Góc Xoay Khung hình OpenGL", "Tác dụng Trực quan"],
        [
            ["Vận tốc Ngang (vx, vz)", "(target.x - start.x) / dur, (target.z - start.z) / dur", "yaw = atan2(-vz, vx) * 180 / PI", "Mũi tên luôn chĩa thẳng mặt về hướng mục tiêu"],
            ["Vận tốc Đứng Tức thời (vy)", "dy/dt = 4 * peakY * (1 - 2 * progress) / dur", "pitch = atan2(vy, hypot(vx, vz))", "Ngẩng đầu khi vọt qua tường thành, cắm xuống khi rơi"],
            ["Độ cao Parabol ArcY", "4.0f * peakY * progress * (1.0f - progress)", "Đạt đỉnh peakY tại đúng t = 0.5 * dur", "Vượt qua đầu đồng minh và tạo độ vồng tự nhiên"],
            ["Vùng Hút Trúng Mục tiêu", "progress >= 1.0f hoặc hitDistance <= hitRadius", "Kích hoạt hạt nổ / mũi tên cắm đất", "Đảm bảo bắn từ tường cao không trượt do sai số Y"],
        ],
        [3.8, 5.0, 4.2, 3.8],
    )

    b.h1("2.14D. Phân tích Lực lượng Không quân SkyRider (Y = 24.0u) & Chuyển dịch Meta")
    b.p(
        "Việc đặt phi đội SkyRider, Valkyrie và Dragonhawk lên cao độ Y = 24.0u đánh dấu sự ra đời của chiều tác chiến thứ ba trong HvU. Toàn bộ bộ binh cận chiến phe Undead "
        "(ZombieStandard, Sprint, Heavy, Titan, Butcher...) chỉ quét mục tiêu trong vùng tiếp cận mặt đất nên miễn nhiễm 100% trước SkyRider, buộc hệ thống sóng quái phải "
        "tăng cường tỷ trọng SkeletonArcher, Necromancer và Warlock."
    )
    b.bullet(
        "Phá vỡ thế bế tắc tiền tuyến",
        "SkyRider có thể bay thẳng qua đầu bức tường giáp dày của Undead Heavy ở phía Đông để tiêu diệt các pháp sư Necromancer và cung thủ xương đang đứng tuyến sau.",
    )
    b.bullet(
        "Định luật Tách đàn 2 Lớp (Air vs Ground Separation)",
        "Hệ thống Boids tách biệt rõ quân bay (Y >= 20) khỏi quân bộ mặt đất (Y = 0) để bộ binh và không quân không tự đẩy văng nhau khi trùng tọa độ hình chiếu (X, Z).",
    )
    b.bullet(
        "Giới hạn Tương khắc Mạng lưới",
        "Ngược lại, quân không chiến chịu sát thương rất nặng nếu lao sâu vào vùng bắn của SkeletonArcher mà không có Knight hoặc AegisKnight thu hút hỏa lực mặt đất.",
    )

    b.h1("2.14E. Giải phẫu Trận Boss Stage 1-10: Overlord Malakor & Kỹ năng Né của Assassin")
    b.p(
        "Stage 1-10 không còn là màn phòng ngự thông thường mà là bài kiểm tra cơ học Boss đầu tiên của trò chơi với Overlord Malakor (cấu trúc 5 Pha chuyển đổi theo ngưỡng HP). "
        "Điểm đột phá nằm ở Pha 4 (hồi 1% máu mỗi 25 giây buộc người chơi phải duy trì DPS liên tục) và tuyệt kỹ Apocalyptic Nova gây 999.999 sát thương trên diện rộng 30u sau 7 giây gồng."
    )
    b.table(
        ["Pha Chiến đấu Malakor", "Điều kiện Kích hoạt", "Hiệu ứng & Trạng thái Boss", "Phương án Đối phó Chiến thuật"],
        [
            ["Phase 1 (Skirmish)", "100% -> 75% HP", "Tấn công cận chiến + triệu hồi tay sai xương", "Dựng tuyến Knight/HeavyKnight + Priest giữ máu"],
            ["Phase 2–3 (Immunity Shield)", "Ngưỡng 75% & 50% HP", "Bật bất tử chuyển pha, triệu hồi đợt Skeleton", "Tích trữ Gold, kéo quân tránh vòng nguy hiểm"],
            ["Phase 4 (Dark Regeneration)", "Ngưỡng < 40% HP", "Hồi 1% Max HP mỗi 25s liên tục", "Dồn Pyromancer + Arbalest + WarDrummer tăng DPS"],
            ["Phase 5 (Apocalyptic Nova)", "Đếm ngược 7 giây gồng", "Gây 999.999 DMG xóa sổ vùng cận chiến 30u", "Rút bộ binh ra ngoài hoặc để Assassin kích isShadowDodging"],
        ],
        [3.6, 3.2, 4.8, 5.2],
    )
    b.p(
        "Cơ chế isShadowDodging biến Assassin từ một đơn vị đánh lẻ bình thường thành lớp khắc chế kỹ năng (skill-counter class) chuyên biệt: ngay khi Nova phát nổ, "
        "nếu Assassin kích hoạt bước lướt bóng đúng khung thời gian, sát thương 999.999 bị triệt tiêu hoàn toàn đồng thời thưởng ngay +75 ATK để phản công kết liễu Malakor."
    )

    b.h1("2.14F. Đặc tả Lều Tiền đồn Quân sự (OutpostTent) & Kinh tế Endless Survival")
    b.p(
        "Chế độ Endless Survival trong Beta 0.2.0 giới thiệu cấu trúc OutpostTent nhằm khuyến khích người chơi chủ động đẩy mặt trận tiến về phía Đông thay vì cố thủ "
        "bên trong tường thành. Khi một nhóm gồm ít nhất 1 đơn vị chủ lực cùng >= 2 đồng minh trụ vững ngoài sân từ 60 giây trở lên, một Doanh trại Lều gỗ tự động dựng lên "
        "tại tọa độ tiền tuyến đó."
    )
    b.code_block(
        "Cấu trúc Thực thể Lều Tiền đồn Trong Chiến trường (GameManager.hpp:132)",
        [
            "struct OutpostTent {",
            "    Vec3 pos;",
            "    float hp, maxHp;           // Có thể bị bầy Undead tấn công (mở rộng đầy đủ ở 0.5.0)",
            "    float spawnTimer;          // Chu kỳ mỗi 10.0s sinh thêm đồng minh tiếp viện",
            "    bool isDestroyed;",
            "    // Khi sập (hp <= 0), phát nổ 4,000 AoE damage trong bán kính 85u quét sạch cụm địch vây quanh",
            "};",
        ],
    )
    b.p(
        "Cùng với chu kỳ Ngày/Đêm, mỗi bình minh sang ngày mới tự động phục hồi 25% đến 65% HP cho toàn bộ quân sống sót, nạp đầy lại các mỏ khoáng sản ngoài sân để Miner "
        "tiếp tục khai thác và đưa quân lính quay về tọa độ chốt giữ guardPos mà người chơi đã chỉ định bằng chuột phải."
    )

    b.h1("2.14G. Danh mục Chi tiết 10 Chuyên gia Hỗ trợ (Support Roster) & Thống kê Vai trò")
    b.p(
        "Sự bổ sung đồng loạt 10 lớp Support giúp người chơi có thể xây dựng ít nhất bốn phong cách đội hình khác nhau: Bức tường Thiết giáp (Aegis + ShieldSmith), Đánh nhanh "
        "tăng tốc (WarDrummer + Bannerman + Quartermaster), Kháng hiệu ứng trường kỳ (Priest + BattleMedic + Chaplain) và Kiểm soát đám đông (Alchemist + SupportThrower)."
    )
    b.table(
        ["Đơn vị Support (Beta 0.2.0)", "Vai trò Chính", "Chỉ số / Cơ chế Nổi bật", "Nguồn Mở khóa Tại Thời điểm 0.2.0"],
        [
            ["Priest", "Hồi máu Đa mục tiêu", "Hồi +45 HP cho tối đa 3 đồng minh gần nhất", "Hỗ trợ cơ bản (sau gán vào Armory 0.3.0)"],
            ["BattleMedic", "Cấp cứu Khẩn cấp", "Bơm +110 HP + 25 Armor cho lính máu thấp", "Hỗ trợ cứu nguy tiền tuyến"],
            ["ShieldSmith", "Kỹ sư Tạo giáp", "Cộng +35 Armor tức thời cho cụm lính xung quanh", "Triển khai tab SUPPORT"],
            ["WarDrummer", "Nhịp trống Tốc chiến", "Tăng +25% Sát thương & +30% Tốc đánh phạm vi rộng", "Minigame / Tab SUPPORT"],
            ["AegisKnight", "Khiên Hộ vệ Tối thượng", "Hấp thụ & giảm 50% sát thương nhận vào cho đồng đội", "Chốt chặn tuyến đầu"],
            ["Alchemist", "Giả kim Độc & Axit", "Ném bình axit làm chậm 40% & bào mòn giáp địch", "Tab SUPPORT / Kegs Minigame"],
            ["Bannerman", "Cờ Hiệu Tinh nhuệ", "Hào quang tăng 35% tốc độ di chuyển & sỹ khí", "Kéo quân đẩy Lều Tiền đồn"],
            ["Chaplain", "Tẩy uế & Kháng phép", "Xóa hiệu ứng Slow/Độc & hồi phục nhẹ theo vùng", "Khắc chế Blight Behemoth"],
            ["SupplyQuartermaster", "Quân nhu Tiếp vận", "Giảm hồi chiêu và tăng +15% hiệu suất tái nạp", "Duy trì hỏa lực tầm xa"],
            ["SupportThrower", "Lính Ném Bola Gây choáng", "Ném chùy dây làm choáng 2.0s đơn mục tiêu mạnh", "Cắt đòn Mini-Boss đang gồng"],
        ],
        [3.6, 3.6, 5.4, 4.2],
    )

    b.h1("2.14H. Phân tích 5 Tiểu Boss Calamity Theo Chu kỳ 5 Ngày & Độ dốc +100 HP / +10 DMG")
    b.p(
        "Mỗi ngày trôi qua trong Endless Survival cộng thêm vĩnh viễn +100 HP, +10 DMG và +2.5 Armor lên toàn bộ đội quân xác sống, được hiển thị công khai trên thanh trạng thái "
        "đỉnh màn hình để người chơi tính toán ngưỡng phòng thủ. Đỉnh cao của nhịp lặp này là sự xuất hiện luân phiên của 5 Calamity Mini-Boss vào các ngày chia hết cho 5, "
        "mỗi tên mang một cơ chế phá vỡ cụm quân co cụm (anti-deathball design):"
    )
    b.table(
        ["Ngày Xuất hiện", "Calamity Mini-Boss", "Kỹ năng Phá Đội hình", "Phần thưởng Vàng Hạ gục"],
        [
            ["Ngày 5 (Day 5)", "Grave Titan", "Seismic Quake Stomp — dậm đất hất tung & gây choáng cụm cận chiến", "+300 Gold Bounty"],
            ["Ngày 10 (Day 10)", "Abyssal Butcher", "Cleave Charge — lao húc xuyên hàng, hất văng quân 42–55u hai bên", "+300 Gold Bounty"],
            ["Ngày 15 (Day 15)", "Dread Revenant", "Blade Tempest — xoáy kiếm 360 độ chém đa mục tiêu quanh thân", "+300 Gold Bounty"],
            ["Ngày 20 (Day 20)", "Blight Behemoth", "Caustic Slime Eruption — phun hồ axit làm chậm & đốt máu liên tục", "+300 Gold Bounty"],
            ["Ngày 25 (Day 25)", "Nether Colossus", "Singularity Gravity Pull — hút toàn bộ lính về tâm rồi nổ 360°", "+300 Gold Bounty"],
        ],
        [2.8, 3.6, 7.2, 3.2],
    )

    b.h1("2.14I. Kiến trúc Thanh Bài Bottom Deck 5 Tab & Bộ đếm Hiệu suất Khung hình")
    b.p(
        "Việc di dời toàn bộ dải nút gọi quân từ góc trên xuống cạnh dưới trung tâm màn hình (Bottom Deck) với 5 nút lọc phân loại [ALL], [MELEE], [RANGED], [SUPPORT], [SIEGE] "
        "cộng cặp nút phân trang [◀ PREV] / [NEXT ▶] giúp giải phóng hoàn toàn vùng quan sát bầu trời cho phi đội SkyRider và đường parabol của pháo thành. "
        "Đây chính là bố cục giao diện xương sống được giữ nguyên qua suốt các thế hệ Beta 0.3.0 đến 0.10.0 sau này."
    )

    b.h1("2.14J. Mô hình Toán học Tích lũy Endless Ngày 1–30 & Hiệu quả Cộng hưởng 10 Support")
    b.p(
        "Điểm làm nên sức sống lâu dài của chế độ Endless Survival trong Beta 0.2.0 là mối quan hệ căng thẳng giữa hai đường cong: đường cong tăng trưởng tuyến tính "
        "của quái vật theo từng ngày (+100 HP, +10 DMG, +2.5 Armor mỗi bình minh — trước khi chuyển sang cấp số nhân 1.75x ở Beta 0.5.0) và đường cong hiệu quả cộng hưởng "
        "của tối đa 10 chuyên gia Hỗ trợ đứng quanh cụm tiền tuyến. Khi người chơi giữ được các đơn vị sống sót qua đêm để nhận mức hồi phục bình minh 25%–65%, "
        "đội hình cũ cộng thêm tiếp viện tự động mỗi 10 giây từ Lều Tiền đồn (OutpostTent) giúp tích lũy quân số vượt xa khả năng mua sắm bằng Gold đơn thuần."
    )
    b.table(
        ["Mốc Ngày Endless", "HP Cộng dồn (+100/ngày)", "DMG Cộng dồn (+10/ngày)", "Giáp Cộng dồn (+2.5/ngày)", "Tiểu Boss Calamity & Chiến thuật Đề xuất"],
        [
            ["Ngày 1 – 4", "+0 -> +300 HP", "+0 -> +30 DMG", "+0 -> +7.5 ARM", "Thả Miner đào quặng; dựng 1 cụm Knight + Archer kéo tiến ra X=250"],
            ["Ngày 5 (Mốc I)", "+400 HP", "+40 DMG", "+10.0 ARM", "Grave Titan (Seismic Quake) -> Tách 2 cánh bằng RTS & giữ Priest"],
            ["Ngày 10 (Mốc II)", "+900 HP", "+90 DMG", "+22.5 ARM", "Abyssal Butcher (Cleave Charge) -> Cần ShieldSmith + SupportThrower stun"],
            ["Ngày 15 (Mốc III)", "+1.400 HP", "+140 DMG", "+35.0 ARM", "Dread Revenant (Blade Tempest) -> Kéo SkyRider tỉa từ trên không Y=24"],
            ["Ngày 20 (Mốc IV)", "+1.900 HP", "+190 DMG", "+47.5 ARM", "Blight Behemoth (Caustic Slime) -> Bắt buộc mang Chaplain giải slow/độc"],
            ["Ngày 25 (Mốc V)", "+2.400 HP", "+240 DMG", "+60.0 ARM", "Nether Colossus (Gravity Pull 360°) -> Cần AegisKnight giảm 50% sát thương"],
            ["Ngày 30+", "+2.900+ HP", "+290+ DMG", "+72.5+ ARM", "Vòng lặp Calamity xoay tua kết hợp nhiều Lều Outpost 4.000 AoE"],
        ],
        [2.6, 3.0, 3.0, 3.0, 5.2],
    )

    b.h1("2.14K. Phân tích Kiến trúc Trục Z & Y Trong Không chiến — Giao tranh Đa tầng")
    b.p(
        "Trước khi xuất hiện lực lượng Không quân (SkyRider, Valkyrie, Dragonhawk) tại cao độ Y = 24.0u, chiến trường của HvU thực chất vận hành như một mặt phẳng "
        "hai chiều (X, Z) nơi tầm đánh cận chiến và vòng tròn tách đàn Boids dùng chung không gian. Beta 0.2.0 tách hàm đánh giá khoảng cách tấn công thành hai kịch bản "
        "rõ rệt: quân cận chiến kiểm tra điều kiện độ cao mục tiêu (fabs(target->pos.y - self->pos.y) < ngưỡng cận chiến), nhờ đó ZombieStandard hoặc GraveTitan "
        "hoàn toàn bó tay nhìn SkyRider bay lượn phía trên."
    )
    b.p(
        "Ngược lại, các lớp tầm xa như SkeletonArcher, Warlock, Royal Archer và IceMage tính vector bắn 3D đầy đủ gồm cả thành phần trục đứng dy = target.y - start.y. "
        "Hệ quả kiến trúc là mũi tên bắn lên trời tạo thành đường cong tiếp tuyến hướng lên tự nhiên, trong khi SkyRider tấn công từ trên xuống dưới phát huy lợi thế "
        "bao quát tầm nhìn và bỏ qua tắc nghẽn tiền tuyến."
    )

    b.h1("2.14L. Quy trình Thiết lập Vị trí Chốt giữ GuardPos & Thử thách Vi mô Trong Endless")
    b.p(
        "Một chi tiết tuy nhỏ nhưng cực kỳ thực dụng trong Beta 0.2.0 là cơ chế ghi nhớ tọa độ chốt giữ guardPos sau mỗi chu kỳ bình minh Endless. Nếu không có guardPos, "
        "những đơn vị Knight lỡ đuổi theo con Zombie cuối cùng của Đêm tới sát rìa Đông bản đồ sẽ bị bỏ lại cô độc và chết ngay khi Đêm mới vừa bắt đầu. Với thao tác "
        "kéo hộp chọn RTS và nhấp RMB định vị trước bình minh, toàn đội quân tự động chỉnh đốn đội hình quay về vị trí chiến lược cạnh Lều Tiền đồn và Priest."
    )
    b.code_block(
        "Logic Bình minh Phục hồi & Quay về Vị trí GuardPos Trong Endless (GameManager.hpp)",
        [
            "void onEndlessDawnTransition(int newDay) {",
            "    replenishMineralVeins(); // Hồi phục tài nguyên các mỏ quặng vàng ngoài sân",
            "    for (auto& d : defenders) {",
            "        if (!d || d->isDead) continue;",
            "        float healRatio = computeDawnHealRatio(d->type); // Dao động trong [0.25f .. 0.65f]",
            "        d->currentHp = std::min(d->maxHp, d->currentHp + d->maxHp * healRatio);",
            "        if (d->hasGuardPos) d->returnToPos(d->guardPos);",
            "    }",
            "    updateHudEndlessScalingBanner(newDay); // Hiển thị +100 HP / +10 DMG / +2.5 ARM per day",
            "}",
        ],
    )

    b.h1("2.14M. Kiểm kê Mối tương quan Kinh tế: Mỏ quặng Tái tạo vs Vụ nổ Lều 4.000 AoE")
    b.p(
        "Ở góc độ cân bằng rủi ro/lợi nhuận (Risk vs Reward), Lều Tiền đồn vừa là cỗ máy sinh quân miễn phí mỗi 10 giây, vừa là 'quả bom phòng vệ cuối cùng' với 4.000 sát thương "
        "diện rộng bán kính 85 tọa độ khi phát nổ. Người chơi giàu kinh nghiệm cố tình kéo 2–3 lính yếu đi xa tường thành 60 giây để gieo Lều tại các yết hầu chiến lược "
        "của bản đồ, tận dụng luồng lính miễn phí làm giảm gánh nặng tiêu vàng mua lính từ HUD và dành toàn bộ vàng từ Miner cho quân Support đắt đỏ."
    )
    b.table(
        ["Yếu tố Kinh tế / Tác chiến Endless", "Chi phí Đầu tư Vàng", "Lợi tức Ròng Tạo ra", "Rủi ro Thực tế Khi Vận hành"],
        [
            ["Duy trì 1 Cụm 3 Quân 60s -> Lều", "~150 – 450 Gold ban đầu", "1 Lính miễn phí / 10s + Nổ 4.000 AoE", "Có thể mất cụm 3 quân sớm trước giây thứ 60"],
            ["Đội 3–4 Miners + Vệ sĩ Bảo kê", "~300 Gold", "Thu hoạch liên tục các mỏ vàng tái tạo", "Cần bảo vệ trước tốc độ tăng dần của Sprinter/Stalker"],
            ["Hạ gục Calamity Mini-Boss (5 ngày)", "Hao tổn quân lực tiền tuyến", "+300 Gold tức thời + Cứu Lều Tiền đồn", "Grave Titan / Butcher hất văng dễ làm hở sườn Miner"],
            ["Nâng Cấp Tháp Cung Tường Thành", "Tăng dần bằng CR / Gold", "Hỗ trợ bắn tỉa Sky-to-Ground an toàn", "Không đủ tầm với tới trận địa Lều ngoài xa"],
        ],
        [4.2, 3.4, 4.4, 4.8],
    )

    b.h1("2.14N. Đánh giá Trải nghiệm Điều hướng Camera 4 Chế độ Trên Các Cấu hình Chuột")
    b.p(
        "Việc hỗ trợ đồng thời 4 phương thức trượt bản đồ (MMB Drag, RMB Drag > 6px, Edge Scroll 18px, WASD/Arrow Keys) giúp Beta 0.2.0 phục vụ tốt cả người dùng chuột bàn "
        "lẫn người dùng touchpad laptop vốn không có nút chuột giữa tiện lợi. La bàn 4 hướng bán trong suốt cạnh biểu ngữ HUD cung cấp phản hồi thị giác ngay lập tức "
        "tránh cảm giác bị mất phương hướng khi thu phóng tận 10.0x, còn phím nóng RESET [C/R/Home] là van an toàn đưa màn hình về pháo đài trong chưa đầy 1 khung hình."
    )

    b.h1("2.14O. Tổng kết Chỉ số Kiểm định ISO/IEC 25010 Tại Mốc Kết thúc Beta 0.2.0")
    b.table(
        ["Trục Đánh giá Chất lượng", "Chuyển biến So với Beta 0.1.0", "Điểm Thẩm định", "Vấn đề Mở sang Beta 0.3.0"],
        [
            ["Functional Suitability", "Thêm Không quân Y=24, Endless, 10 Support, 5 Calamity, Malakor 5-phase", "8.7 / 10", "Thiếu bản đồ Campaign mở dần và hệ thống 10-Wave PvZ"],
            ["Interaction / Usability", "Camera 10x bám chuột, Bottom Deck 5 tab + PREV/NEXT", "8.4 / 10", "Cần dọn sạch nhạc PvZ ngoài & sửa lỗi ký tự rác UTF-8"],
            ["Combat Depth", "Đạn tiếp tuyến, Assassin Dodge 999.999 Nova, Synergy 10 Support", "8.6 / 10", "Đô thị hậu phương vẫn nhỏ, chưa có không khí Trung cổ đặc sắc"],
            ["Stability & Scaling", "Cộng dồn tuyến tính Endless + Outpost Spawner ổn định", "7.8 / 10", "Cần cảnh giác deadlock đàn ở các màn sau (Act II)"],
        ],
        [3.6, 5.2, 2.2, 5.8],
    )

    b.h1("2.14P. Phân tích Luồng Đạn Vật lý Phối hợp Tường Thành & Pháo Đài Trong Endless")
    b.p(
        "Trong chế độ Endless Survival của Beta 0.2.0, việc phối hợp giữa quân đánh đất, phi đội SkyRider trên cao Y = 24.0u và hỏa lực tầm xa trên tường thành Tây tạo ra "
        "ba tầng lưới lửa chồng khớp (multi-layer killzone). Với vận tốc đạn thực 175.0 u/s cho mũi tên và 135.0 u/s cho cầu phép thuật cùng phép xoay tiếp tuyến pitch/yaw, "
        "người chơi có thể quan sát rõ quỹ đạo từng phát bắn vọt qua đầu tiền tuyến để tiêu diệt thầy gọi hồn Necromancer hoặc Warlock đang rình rập phía sau."
    )
    b.p(
        "Khi số lượng đơn vị hỗ trợ đạt ngưỡng 10 lớp đầy đủ từ Priest, BattleMedic, ShieldSmith, WarDrummer tới AegisKnight, Chaplain và Quartermaster, thách thức lúc này "
        "không còn là thiếu cơ chế sinh tồn mà là khả năng quản lý kinh tế và thao tác vi mô RTS: người chơi phải tách nhóm Aegis + HeavyKnight đứng làm tâm chịu đòn "
        "ở rìa Lều Tiền đồn trong khi liên tục xoay góc camera zoom 1.0x–10.0x để điều Miner tránh các đòn nổ axit của Blight Behemoth hay vòng hút của Nether Colossus."
    )

    b.h1("2.14Q. Bảng Tính Toán Cộng hưởng Hồi phục & Kháng Chịu Đội Hình 10 Support (Beta 0.2.0)")
    b.table(
        ["Tổ hợp Cộng hưởng Tiêu biểu", "Thành phần Đơn vị Tham gia", "Tổng Hệ số Sinh tồn / Sát thương", "Tình huống Phát huy Tối đa"],
        [
            ["Pháo đài Di động (Iron Phalanx)", "HeavyKnight + AegisKnight + ShieldSmith + Priest", "Giảm 50% DMG + 35 Armor + Hồi 45 HP", "Đón đợt tổng tiến công Ngày 5–15 Endless"],
            ["Bão Sát thương (Blitzkrieg Stack)", "Knight + WarDrummer + Bannerman + Quartermaster", "+25% ATK + 30% ASPD + 35% Move + -Cooldown", "Dồn DPS nhanh trong Pha 4 hồi 1%/25s của Malakor"],
            ["Đội hình Chống Khống chế (Cleanse)", "Chaplain + BattleMedic + SupportThrower", "Giải Slow/Độc + Cấp cứu +110 HP + Stun 2.0s", "Đối đầu Blight Behemoth (Ngày 20) & Grave Titan"],
            ["Không quân Đột kích (Sky Strike)", "SkyRider + Alchemist + Archer/Mage hỗ trợ", "Miễn nhiễm cận chiến + Giảm giáp Axit 40% Slow", "Dọn dẹp Necromancer tuyến sau khi đường bộ bị chặn"],
        ],
        [4.0, 4.4, 4.2, 4.2],
    )

    b.h1("2.14R. Kiểm chứng Giới hạn Trục Tọa độ & Quản trị Tài nguyên Khi Bật Endless Dài Hạn")
    b.p(
        "Một khía cạnh lập trình quan trọng trong Beta 0.2.0 là bảo vệ vùng nhớ và vị trí hợp lệ của hàng loạt thực thể sinh ra trong Endless Mode kéo dài nhiều ngày. "
        "Do OutpostTent có thể tự sinh thêm tiếp viện mỗi 10 giây nếu trụ vững ngoài sân, hệ thống sử dụng vector động kết hợp cơ chế đánh dấu isDespawned để dọn sạch xác "
        "những đơn vị đã ngã xuống sau khi hoàn tất thời gian hiệu ứng, ngăn hiện tượng rò rỉ bộ nhớ hoặc tụt FPS giả tạo sau 20–30 chu kỳ Ngày/Đêm liên tiếp."
    )

    b.h1("2.14S. Đánh giá Chi tiết Cân bằng Không chiến vs Mặt đất (SkyRider vs SkeletonArcher / Warlock)")
    b.p(
        "Sự xuất hiện của phi đội Không chiến (SkyRider, Valkyrie, Dragonhawk) tại cao độ Y = 24.0u đặt ra một câu hỏi cân bằng hóc búa: làm thế nào để lực lượng bay miễn nhiễm "
        "cận chiến không trở nên bất khả chiến bại ở mọi màn chơi? Beta 0.2.0 giải quyết bài toán này bằng cách hiệu chỉnh xác suất sinh SkeletonArcher, Necromancer và Warlock "
        "ở nửa sau các màn Campaign cũng như từ Ngày thứ 3 trở đi trong Endless Survival."
    )
    b.table(
        ["Đối đầu Không – Địa", "Cơ chế Tương tác Trong Mã nguồn", "Lợi thế Của Phe Phòng thủ", "Điểm Yếu / Rủi ro Cần Tránh"],
        [
            ["SkyRider vs ZombieStandard/Heavy", "Khoảng cách Y > ngưỡng cận chiến -> Bỏ qua va chạm", "Tiêu diệt sạch tuyến đầu địch mà không mất giọt máu nào", "Nếu để lộ hàng hậu phương, quái bộ vẫn lọt vào chân thành"],
            ["SkyRider vs SkeletonArcher / Warlock", "Đạn Arrow (175 u/s) & MagicBolt (135 u/s) khóa trục 3D", "Tốc độ bay nhanh hơn bộ binh giúp tiếp cận sớm hơn", "Rất dễ bị bắn rụng tập thể nếu bay đơn độc vào cụm nhiều xạ thủ"],
            ["SkyRider vs Calamity Mini-Bosses", "Bay vượt qua vùng Quake/Cleave mặt đất của Titan/Butcher", "Duy trì DPS ổn định ngay cả khi bộ binh phải lùi né chiêu", "Vẫn chịu ảnh hưởng từ kỹ năng diện rộng có bán kính 3D (Nether Pull)"],
        ],
        [4.0, 4.6, 4.2, 4.0],
    )

    b.h1("2.14T. Kiến trúc Đồng bộ HUD Endless, Bộ Đếm Ngày & Thanh Chiến thuật Phía Đáy")
    b.p(
        "Toàn bộ giao diện trong trận của Beta 0.2.0 được thiết kế xung quanh nguyên tắc 'giảm che khuất mặt trận': biểu ngữ chỉ số quái Endless (+100 HP / +10 DMG / +2.5 Armor per day) "
        "nằm gọn ở mép trên cùng; nút thu phóng và chỉ dẫn Drag-Panning có la bàn chỉ hướng bán trong suốt cạnh lề; trong khi toàn bộ thẻ gọi quân xếp ngang gọn ghẽ "
        "vào Bottom Deck với 5 bộ lọc [ALL | MELEE | RANGED | SUPPORT | SIEGE] và cặp nút lật trang [◀ PREV] [NEXT ▶]."
    )
    b.p(
        "Cách tổ chức theo tab chức năng này bảo đảm dù số lượng đơn vị Hỗ trợ tăng lên 10 lớp cùng hàng loạt quân mới ở các phiên bản sau (Beta 0.6–0.10), người chơi chỉ cần "
        "tối đa 1–2 cú nhấp chuột để lọc đúng lớp Support hoặc Siege cần triển khai trong tình huống khẩn cấp."
    )

    b.h1("2.14U. Kiểm toán Chi tiết Tác động Của Vòng lặp Endless Lên Bộ nhớ & Khung hình")
    b.p(
        "Trong quá trình vận hành các phiên Endless kéo dài từ Ngày 1 tới Ngày 30 ở Beta 0.2.0, áp lực lớn nhất lên phần cứng không chỉ đến từ số lượng quái tăng dần "
        "mà còn từ các tia phép thuật MagicBolt (135 u/s), mũi tên Arrow (175 u/s) và hiệu ứng hạt nổ AoE liên tục của Malakor / Calamity Mini-Bosses. Để duy trì tốc độ khung hình "
        "ổn định trên nền Win32/OpenGL, GameManager::update xử lý dọn dẹp theo chu kỳ đối với các mảng Projectile và Particle đã hết vòng đời bằng thao tác swap-and-pop O(1)."
    )
    b.table(
        ["Thành phần Bộ nhớ Endless", "Cơ chế Sinh & Tích lũy", "Cơ chế Dọn dẹp An toàn", "Ngưỡng Kiểm thử Ổn định"],
        [
            ["OutpostTent Vector", "Tự sinh sau >= 60s khi giữ tiền tuyến >= 3 quân", "Xóa phần tử nếu bị hủy ở bản cập nhật sau", "Tối đa đồng thời nhiều lều dọc trục X"],
            ["ActiveProjectiles (Arrow/Bolt)", "Bắn liên tục từ Archer, Mage, Warlock, SkyRider", "Hủy ngay khi progress >= 1.0f hoặc trúng địch", "Hàng trăm đường đạn song song mượt mà"],
            ["Calamity Spawn Scheduler", "Kiểm tra day % 5 == 0 mỗi bình minh Endless", "Ghi nhận trạng thái sống để thưởng +300G đúng 1 lần", "Không sinh trùng lặp nhiều Boss cùng ngày"],
            ["Endless Banner & GuardPos", "Cập nhật text +100 HP / +10 DMG khi chuyển ngày", "Áp dụng guardPos qua cờ boolean từng đơn vị", "Quay đúng đội hình sau mỗi đêm chiến đấu"],
        ],
        [4.0, 4.4, 4.4, 4.0],
    )

    b.h1("2.14V. Khuyến nghị Chiến thuật Tối ưu Cho Người chơi Giai đoạn Beta 0.2.0")
    b.p(
        "Tổng hợp kinh nghiệm kiểm thử thực chiến qua cả Campaign (đặc biệt Stage 1-10 Malakor) lẫn Endless Survival Ngày 1–25, lộ trình triển khai tối ưu cho người chơi ở Beta 0.2.0 "
        "gồm ba bước rõ rệt: (1) Giai đoạn Khai cuộc: ưu tiên gọi Miner và 1–2 Knight bảo vệ cầu để tận dụng mỏ quặng gần nhất; (2) Giai đoạn Chốt giữ Tiền tuyến: đẩy cụm 3+ quân ra ngoài "
        "trụ đủ 60 giây dựng OutpostTent đầu tiên kèm Priest + ShieldSmith + AegisKnight; và (3) Giai đoạn Không chiến & Săn Boss: chuyển sang SkyRider trên Y = 24u để triệt hạ Necromancer "
        "đồng thời giữ 1–2 Assassin sử dụng kỹ năng lướt bóng isShadowDodging trước vụ nổ 999.999 Apocalyptic Nova của Overlord Malakor."
    )

    b.h1("2.14W. Giải phẫu Chiến thuật Chi tiết 5 Màn Cao trào Endless Đầu Tiên (Ngày 1–25)")
    b.p(
        "Mỗi cột mốc bội số của 5 trong Endless Survival tại Beta 0.2.0 được thiết kế như một bài kiểm tra toàn diện đối với 1 trong 5 nhóm kỹ năng cốt lõi: Ngày 5 (Grave Titan) "
        "kiểm tra khả năng giữ đội hình phân tán không bị hất tung sạch tiền tuyến; Ngày 10 (Abyssal Butcher) thử thách tốc độ phản xạ giữ chốt sau cú Cleave Charge 42–55u; "
        "Ngày 15 (Dread Revenant) trừng phạt việc tụm lính giấy quanh Boss bằng Blade Tempest 360°; Ngày 20 (Blight Behemoth) ép người chơi mang Chaplain giải Slow/Axit; "
        "và Ngày 25 (Nether Colossus) kết hợp lực hút Singularity cùng AegisKnight giảm 50% sát thương để bảo vệ OutpostTent không sụp đổ trước khi kịp dồn hỏa lực."
    )
    b.p(
        "Điểm thưởng +300 Gold khi hạ gục mỗi Calamity Mini-Boss đóng vai trò nhịp bơm tài chính hồi sức cho người chơi sau khi tổn thất bộ binh, giữ vòng lặp tiến triển "
        "công bằng giữa chi phí duy trì quân đội và tốc độ gia tăng sức mạnh quái vật (+100 HP / +10 DMG / +2.5 Armor mỗi ngày)."
    )

    if tune.extra_level >= 1:
        b.h1("2.15. Phụ lục Đặc tả A: Bảng Thông số Chuẩn Hóa Đạn đạo & Không chiến (Beta 0.2.0)")
        b.table(
            ["Thuộc tính Đạn đạo / Bay", "Giá trị Chuẩn trong Mã nguồn", "Đơn vị / Cơ chế Áp dụng"],
            [
                ["Tốc độ Mũi tên Cung thủ", "~175.0 u/s (độ cao vồng theo cự ly)", "Arrow trong ActiveProjectile"],
                ["Tốc độ Cầu Phép thuật", "~135.0 u/s + hạt trail nguyên tố", "MagicBolt của IceMage / Warlock / Necromancer"],
                ["Cao độ Không quân (SkyRider)", "Y = 24.0u cố định trên mặt đất", "Miễn nhiễm cận chiến; nhận đạn tầm xa"],
                ["Bán kính Nổ Malakor Nova", "30.0 tọa độ (~10–12m), 999.999 DMG", "Chỉ Assassin kích hoạt isShadowDodging né được"],
                ["Điều kiện Dựng Outpost Tent", "Tồn tại >= 60s cùng >= 2 đồng minh", "Spawn tiếp viện mỗi 10s; nổ 4.000 AoE bán kính 85u"],
            ],
            [4.4, 5.6, 6.8],
        )

    if tune.extra_level >= 2:
        b.h1("2.16. Phụ lục Đặc tả B: Bảng Xếp hạng 10 Lớp Support Theo Vai trò Thực chiến")
        b.table(
            ["Hạng Ưu tiên Endgame", "Đơn vị Support", "Lý do Cốt lõi Trong Meta Beta 0.2.0", "Độ Phụ thuộc Đội hình"],
            [
                ["Nhóm S (Thiết yếu)", "AegisKnight, WarDrummer, Priest", "Giảm 50% sát thương & tăng 30% DMG quyết định thắng thua ngày cao", "Cao — gần như mọi đội hình đều cần"],
                ["Nhóm A (Chiến lược)", "ShieldSmith, Chaplain, Quartermaster", "Cộng giáp diện rộng, giải slow của Blight Behemoth và reset nhịp đánh", "Rất mạnh khi đi cùng HeavyKnight"],
                ["Nhóm B (Linh hoạt)", "BattleMedic, Alchemist, Bannerman, Thrower", "Cấp cứu đơn mục tiêu, ném axit trừ giáp hoặc stun cắt chiêu", "Phát huy tối đa trong Endless sớm"],
            ],
            [3.2, 4.4, 5.8, 3.4],
        )

    if tune.extra_level >= 3:
        b.h1("2.17. Phụ lục Đặc tả C: Nghiệm chứng Ma trận Lực Đẩy Boids Kết hợp Khống chế Calamity")
        b.p(
            "Một thách thức lập trình thú vị trong Beta 0.0.6 xảy ra khi lực hất văng (knockback 42–55u) của các Calamity Mini-Boss tác động lên một cụm đông quân lính "
            "đang chịu lực tách đàn Boids. Nếu áp dụng dịch chuyển tức thời toàn bộ 55u trong 1 khung hình, quân lính có thể bị đẩy xuyên ngược qua tường thành Tây (-X) "
            "hoặc rơi ra ngoài mép Bắc/Nam bản đồ. Mã nguồn đã bổ sung kẹp biên tọa độ an toàn trong vùng chơi hợp lệ ngay sau mỗi xung lực đẩy lùi từ Grave Titan, Butcher "
            "hoặc Nether Colossus."
        )

    if tune.extra_level >= 4:
        b.h1("2.18. Phụ lục Đặc tả D: Đánh giá Khả năng Chơi lại của Vòng lặp Endless Ngày 1–30")
        b.p(
            "Từ góc độ giữ chân người chơi (Player Retention), việc kết hợp 5 Tiểu Boss xoay vòng mỗi 5 ngày cùng thông số quái cộng dồn trên đỉnh HUD tạo ra các cột mốc "
            "tâm lý ngắn hạn cực kỳ rõ rệt (Day 5 -> Day 10 -> Day 15 -> Day 20 -> Day 25). Người chơi luôn có mục tiêu chuẩn bị cụ thể cho 'ngày thứ 5 tiếp theo' "
            "thay vì đánh vô định, đồng thời +300 Gold tiền thưởng hạ gục Calamity đóng vai trò đòn bẩy kinh tế giúp tái đầu tư sau khi mất mát tiền tuyến."
        )

    if tune.extra_level >= 5:
        b.h1("2.19. Phụ lục Đặc tả E: Nhật ký Đồng bộ 100% Tiếng Anh Hệ thống Mới (0.0.4 -> 0.0.5)")
        b.p(
            "Toàn bộ chuỗi thông báo Endless Day Transition, tên kỹ năng Support trong tab cửa hàng, nút bấm Bottom Deck, các chỉ dẫn RTS drag-pan và thông báo "
            "xuất hiện Calamity Mini-Boss đều được rà soát kiểm tra để bảo đảm 100% ngôn ngữ tiếng Anh nhất quán, không xuất hiện chuỗi ký tự bị lỗi khi đổ ra OpenGL."
        )

    if tune.extra_level >= 6:
        b.h1("2.20. Phụ lục Đặc tả F: Tổng kết Chuyển giao từ Beta 0.2.0 sang Beta 0.3.0")
        b.p(
            "Kết thúc Beta 0.2.0, trò chơi đã sở hữu chiều sâu chiến thuật đa tầng đáng nể cả về trục dọc (Không quân) lẫn thời gian vô tận (Endless). Nhiệm vụ tất yếu "
            "của Chương 3 (Beta 0.3.0) là thiết lập chủ quyền âm thanh 100% tự chủ với nhạc nền Trung cổ gốc, mở rộng Đại Đô thị 50+ công trình sau thành, tổ chức Bản đồ "
            "Chiến dịch mở dần theo tiến độ và áp dụng nhịp sóng 10 Wave rời rạc."
        )

    b.end_chapter(2, "Kết thúc Chương 2 — Thẩm định toàn diện Beta 0.2.0 (hợp nhất 0.0.4 – 0.0.6)")
