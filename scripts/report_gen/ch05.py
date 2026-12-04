# -*- coding: utf-8 -*-
"""Chương 5: BETA 0.5.0 (Hợp nhất Beta 0.0.13 – 0.0.14) — Chuyên khảo 24 trang."""


def build_chapter_05(b, tune):
    b.start_chapter(
        5,
        "CHƯƠNG 5  |  HỢP NHẤT BETA 0.0.13 – 0.0.14",
        "BETA 0.5.0 — HỆ THỐNG CÀI ĐẶT ĐỘNG, CHIẾN DỊCH 100 MÀN (ACTS I–V) & ĐẾ CHẾ MA CÀ RỒNG",
        "Hộp thoại Game Settings (Master/BGM/SFX + 5 độ phân giải), Sửa hướng khiên/cung, Tóc lụa GL_QUAD_STRIP Huyền Vũ, Chiến dịch 5 Acts x 20 Màn (100 Stages), Trận tử chiến Huyền Vũ 4-20 (250k HP), Phe Vampire hút máu, Lều Endless phá hủy được, Nhân 1.75x/ngày và Kỷ luật RTS tuyệt đối.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.5.0 (HỢP NHẤT BETA 0.0.13 & BETA 0.0.14)",
        [
            "• Hoàn thiện Trải nghiệm Người dùng (Beta 0.0.13): Bổ sung Hộp thoại Cài đặt (Audio Mixer 3 kênh + Quick Mute + 5 mức độ phân giải), sửa triệt để hướng quay mặt khiên & tay cầm vũ khí trên hơn 11 đơn vị, tái tạo Huyền Vũ theo phong cách anime điêu khắc tóc lụa GL_QUAD_STRIP và mở zoom chuột 0.5x–3.2x trong Codex.",
            "• Mở rộng Chiến dịch Gấp 5 Lần (Beta 0.0.14): Nhảy vọt từ 20 màn lên 100 màn (5 Acts x 20 Màn), biến Huyền Vũ thành Boss đánh hạ được 5 Pha 250.000 HP tại Stage 4-20 và giới thiệu Phe Thứ 3 — Đế chế Ma cà rồng (Vampire Dominion) tại Act V.",
            "• Vá Lỗ hổng Endless & RTS: Cho phép quái phá nổ Lều Tiền đồn (4.000 DMG), đổi hàm tăng Endless thành 1.75^(Day-1), thêm 20 giây nghỉ bình minh và khóa lệnh RTS (hasPlayerHoldPos) tuyệt đối tuân lệnh.",
        ],
        theme="navy",
    )

    b.h1("5.1. Hộp thoại Cài đặt Âm thanh (Audio Mixer) & 5 Chuẩn Độ phân giải Màn hình (Beta 0.0.13)")
    b.p(
        "Một sản phẩm game hoàn chỉnh không thể ép người chơi chịu mức âm lượng mặc định hay duy nhất một kích thước cửa sổ. Beta 0.5.0 bổ sung nút GAME SETTINGS "
        "(VOLUME & SIZE) mang biểu tượng bánh răng cơ khí trên Menu chính cùng nút tắt/bật âm thanh nhanh Quick Mute (SOUND ON / MUTED) đặt ngay cạnh mục Patch Notes. "
        "Bên trong cửa sổ Settings là ba thanh trượt kéo mượt 0–100% hoạt động theo thời gian thực: Master Volume (âm lượng tổng), Music BGM (nhạc nền giao hưởng) và "
        "Sound Effects SFX (tiếng chém, nổ, kèn)."
    )
    b.p(
        "Về mặt kỹ thuật âm thanh trong Audio.hpp, việc kéo thanh trượt BGM lập tức gọi applyBgmVolumes() điều chỉnh trực tiếp hệ số khuếch đại qua lệnh Win32 MCI "
        "(setaudio volume), trong khi thanh trượt SFX gọi rebuildSfxWavs() tổng hợp lại bộ đệm PCM không phá hủy dữ liệu gốc. Song song đó, hệ thống cung cấp 5 nút chọn "
        "nhanh kích thước hiển thị (FULLSCREEN, 1920x1080, 1600x900, 1280x720, 1024x600) gọi hàm SetDisplayMode() để thay đổi kích thước vùng client và gọi lại glViewport "
        "tức thì mà vẫn giữ nguyên phím nóng Alt+F11."
    )

    b.h1("5.2. Đại tu Hướng Mặt Khiên, Tay cầm Vũ khí & Cung Xương Cong (Gear Orientation)")
    b.p(
        "Quá trình kiểm tra mô hình ở cự ly gần trong Beta 0.4.0 phát hiện hàng loạt lỗi định hướng hình học tinh vi: khiên của một số hiệp sĩ bị xoay ngược mặt hoa văn "
        "vào trong ngực, rìu/cuốc cầm bị nghiêng ngược về sau khi đánh, và cung của cung thủ xương vẫn là đoạn thẳng gãy khúc. Beta 0.0.13 giải quyết toàn diện trên "
        "11 đơn vị chủ lực gồm Knight, HeavyKnight, Paladin, AegisKnight, ShieldSmith, SkyRider, Miner, Assassin, FrostMage, Chaplain và Skeleton Archers."
    )
    b.p(
        "Hàm Renderer3D::drawCurvedHeaterShield được viết lại đối xứng toán học từ vành trên đến mũi nhọn phía dưới với lớp thép lót mặt trong (-Z), viền thép rèn bao quanh, "
        "chữ thập vàng dập nổi và núm đồng thau mặt ngoài, bảo đảm khi đơn vị đứng hay chém thì mặt ngoài huy hiệu luôn quay về phía kẻ thù (+X). Đồng thời, Skeleton Archers "
        "và Snipers được trang bị cung xương uốn cong (recurve bone bows) với mũi tên kẹp dây luôn chĩa thẳng hướng bắn."
    )

    b.h1("5.3. Điêu khắc Anime Nữ hoàng Huyền Vũ: Tóc Lụa GL_QUAD_STRIP & Cử chỉ Ấn Quyết")
    b.p(
        "Nhân vật trung tâm Daoist Empress Xuan Yu trải qua cuộc lột xác tạo hình công phu nhất dự án trong Beta 0.0.13: thay thế hoàn toàn các thanh tóc phân đoạn "
        "cứng nhắc bằng mái tóc rèm lụa hai lớp liên tục dùng dải tứ giác cong GL_QUAD_STRIP (drawXuanYuSilkHairCanopy), lọn tóc mai hai bên má kiểu Hime (drawXuanYuSideLock), "
        "tóc mái thưa vòm trán và chiếc vương miện quạt vàng Đạo giáo mở đỉnh để lộ phần tóc thật bên dưới (gỡ bỏ phần mũ chụp thô và vòng cổ dư thừa cũ)."
    )
    b.p(
        "Phần thân người được điêu khắc uốn lượn nữ tính qua drawXuanYuLoftedBody với dây áo yếm X-halter 3D vắt qua hai vai nối ra sau lưng, thắt lưng vàng, tà váy bùa chú "
        "uốn cong (drawXuanYuSkirtApron), gương mặt V-line sứ thanh tú với đôi mắt hổ phách sắc nét, dải lụa quấn chéo cánh tay và chuỗi hoạt ảnh chuyển đổi mượt giữa "
        "Thủ ấn Cầu nguyện (Prayer Mudra) và Ấn Thái Cực triệu hồi vòng bùa hộ mệnh (Taiji Seal Qi Invocation)."
    )

    b.h1("5.4. Mở rộng Bestiary Toàn Chiều cao, Zoom Chuột & Vá Lỗi Kẹt Địa hình (0.0.13)")
    b.p(
        "Bên trong TomeOfLore.hpp, lưới danh sách nhân vật được mở rộng hết chiều cao trang sách để hiển thị cùng lúc toàn bộ 21 Defenders và 16 Undead không cần cuộn "
        "thanh kéo danh sách; kèm tính năng cuộn con lăn chuột thu phóng mô hình 3D trực tiếp trong khung kính trưng bày từ 0.50x đến 3.20x với độ rọi 5 nguồn cân bằng. "
        "Ở bản đồ trận đấu, hàm bước tìm đường stepUnitTowardsTarget bổ sung góc lách tiếp tuyến (tangential sidestep unstuck steering), tách riêng va chạm không quân "
        "SkyRider khỏi bộ binh dưới đất, khắc phục lỗi dính tường thành hay kẹt mốc Boss Act 2 (680 so với 460) và kẹp sát giới hạn camera phía Đông để không lộ vùng trống."
    )

    b.table(
        ["Hạng mục Nâng cấp (Beta 0.0.13)", "Giải pháp Kỹ thuật Áp dụng", "Tệp Nguồn Thực thi", "Lợi ích Kiểm chứng"],
        [
            ["Audio Mixer (Master/BGM/SFX)", "MCI setaudio live + rebuildSfxWavs() không mất gốc", "Audio.hpp / MainMenu.hpp", "Chỉnh âm lượng tức thì ngay trong Menu"],
            ["5 Display Size Presets", "FULLSCREEN / 1080p / 900p / 720p / 600p qua SetDisplayMode", "MainMenu.hpp / main.cpp", "Tương thích mọi màn hình laptop và desktop"],
            ["Khiên & Tay Cầm Vũ Khí", "drawCurvedHeaterShield đối xứng + sửa trục xoay tay trái", "Models.hpp / Renderer3D", "Loại bỏ lỗi lính cầm ngược khiên trên 11 quân"],
            ["Tóc Lụa Huyền Vũ (Anime)", "GL_QUAD_STRIP 2 lớp + X-halter vai + Taiji Mandala", "Models.hpp / TomeOfLore", "Nhân vật Boss mang chất lượng điêu khắc cao"],
            ["Bestiary Full-Height & Zoom", "Hiển thị đủ 21/16 quân + Wheel Zoom 0.50x–3.20x", "TomeOfLore.hpp", "Soi chi tiết giáp/vũ khí cực thuận tiện"],
            ["Sidestep Pathing & Sky Layer", "Lách tiếp tuyến khi chạm vật cản + tách layer SkyRider", "GameManager.hpp", "Xóa lỗi kẹt tường đá & kẹt hành quân Act 2"],
        ],
        [4.0, 5.2, 3.6, 4.0],
    )

    b.h1("5.5. Đại Mở rộng Chiến dịch 100 Màn (5 Acts × 20 Màn) & Lịch Trình Mini-Boss (Beta 0.0.14)")
    b.p(
        "Nếu Beta 0.3.0 và 0.4.0 dừng lại ở 20 màn chơi thuộc hai Act đầu tiên, thì Beta 0.0.14 thực hiện cú nhảy vọt quy mô gấp 5 lần: mở rộng toàn bộ Campaign Mode thành "
        "100 màn chơi trải đều qua 5 Acts (mỗi Act gồm 20 màn, từ Stage 1-1 đến Stage 5-20). Bản đồ Chiến dịch (CampaignMap.hpp) được tái thiết kế với 5 tab chuyển Act, "
        "lộ trình các điểm màn uốn lượn hình rắn (serpentine stage nodes) và hệ thống hội thoại 3D mở rộng thêm Speaker ID 8 đại diện cho Chúa tể Ma cà rồng Vladrik."
    )
    b.p(
        "Để giữ nhịp cao trào xuyên suốt 60 màn đầu, 5 Tiểu Boss Calamity được bố trí theo lịch trình cố định tại các cột mốc bản lề: Stage 1-15, 1-20, 2-5, 2-10, 2-15, "
        "2-20, 3-5, 3-10, 3-15 và 3-20. Cách phân bổ này biến mỗi cụm 5 màn thành một chương hồi thu nhỏ có trận đánh trùm kết thúc rõ ràng."
    )

    b.h1("5.6. Act IV: Cuộc Đối đầu Hữu tử 250.000 HP với Đạo sĩ Nữ hoàng Huyền Vũ (4-1 đến 4-20)")
    b.p(
        "Tuyến truyện về Nữ hoàng Huyền Vũ kéo dài từ màn chào sân bất tử ở Stage 1-5 cuối cùng đi đến đỉnh điểm tại Act IV (Stages 4-1 đến 4-20). Tại các mốc kiểm tra "
        "4-5, 4-10 và 4-15, người chơi phải giao chiến với các phân thân tinh linh (astral projections) của bà trước khi phá vỡ điểm neo linh hồn ở màn chung kết Act IV: "
        "Stage 4-20. Tại đây, biến thể isMortalEmpress = true được kích hoạt biến Huyền Vũ thành Boss hữu tử 5 Pha với lượng máu khổng lồ 250.000 HP, đòi hỏi toàn bộ "
        "hỏa lực và khả năng giữ tuyến tối đa của vương quốc để đánh bại bà — mở đường cho bước ngoặt cải tà quy chính ở Act V sau này."
    )

    b.h1("5.7. Act V: Thế lực Thứ Ba — Đế chế Ma cà rồng (Vampire Dominion, 5-1 đến 5-20)")
    b.p(
        "Khép lại hành trình 100 màn là Act V (Stages 5-1 đến 5-20) giới thiệu chủng tộc phản diện thứ ba hoàn toàn tách biệt với Undead thông thường: Đế chế Ma cà rồng "
        "(Vampire Dominion) sở hữu cơ chế Hút máu (Lifesteal) hồi phục sinh lực theo phần trăm sát thương gây ra, được liệt kê trong tab mới Tab 3/5 VAMPIRES của Tome of Lore "
        "với 6 mô hình 3D khớp xương độc bản:"
    )
    b.table(
        ["Đơn vị Ma cà rồng (Act V)", "Phân loại & Chỉ số Đặc trưng", "Tỷ lệ Lifesteal / Kỹ năng", "Thử thách Khắc chế"],
        [
            ["Crimson Vampire Thrall", "Xung kích cận chiến tốc độ cao", "20% Hút máu mỗi đòn cắn", "Cần dứt điểm nhanh tránh kéo dài hồi HP"],
            ["Nightwing Bat Stalker", "Không quân có cánh bay lướt tốc độ cao", "25% Hút máu; lao xuyên tuyến", "Đòi hỏi Cung thủ/Pháp sư bảo vệ hậu phương"],
            ["Gothic Dusk Arbalester", "Xạ thủ nỏ liên thanh tầm xa 290px", "Bắn tỉa áp lực lên tuyến Support", "Tầm bắn 290px buộc dùng Kỵ binh áp sát"],
            ["Dread Nightmare Knight", "Kỵ sĩ cưỡi chiến mã ác mộng rực lửa", "20% Hút máu + Tốc độ lao cực mạnh", "Cần HeavyKnight hoặc Halberdier chặn mũi"],
            ["Sanguine Blood Countess", "Nữ Bá tước Huyết thuật tuyến sau", "Thi triển BLOOD MEND! hồi máu AoE phe địch", "Ưu tiên Focus Fire RTS triệt hạ sớm"],
            ["Lord Vladrik the Eternal", "Trùm cuối Stage 5-20 (60.000 HP)", "30% Lifesteal + 5 Pha Crimson Eclipse", "Kết hợp Tướng/Cung/Giảm hồi phục"],
        ],
        [4.0, 4.4, 4.4, 4.0],
    )

    b.h1("5.8. Đại tu Endless Survival: Phá Lều Tiền đồn, Hàm Mũ 1.75^d & 20s Bình minh")
    b.p(
        "Như đã phân tích ở Chương 2, hệ số tăng tuyến tính +100 HP/ngày ở Beta 0.2.0 dễ dẫn tới trạng thái bế tắc bất tử quanh Ngày 12. Beta 0.0.14 khắc phục triệt để "
        "bằng bộ ba chỉnh sửa cân bằng thép cho Endless Survival Mode: (1) Các Lều Quân sự Tiền đồn (outpostTents) nay chính thức trở thành mục tiêu có thể bị Undead "
        "đánh phá, khi sập vẫn kích hoạt vụ nổ 4.000 DMG nhưng người chơi không thể giữ vĩnh viễn hàng chục lều sống sót vô hạn ngoài sân; (2) Mỗi ngày mới bước sang, "
        "máu và sát thương của phe địch nhân theo lũy thừa std::pow(1.75f, day - 1) (Ngày 2 = 1.75x, Ngày 3 = 3.06x, Ngày 5 = 9.38x, Ngày 10 = 153.1x!); (3) Bổ sung "
        "khoảng nghỉ chuẩn bị bình minh 20.0 giây (isEndlessDayBreak) tạm dừng sinh quái và cho các Gold Miner nghỉ ngơi (Idle) trước khi bước vào ngày sinh tồn khắc nghiệt kế tiếp."
    )

    b.h1("5.9. Kỷ luật Vâng lệnh Tuyệt đối RTS (Strict RTS Unit Obedience)")
    b.p(
        "Ở khía cạnh vi điều khiển, các phiên bản 0.1.0–0.4.0 vẫn tồn tại một điểm gây khó chịu: khi người chơi dùng chuột chọn tiểu đội và ra lệnh rút lui giữ vị trí "
        "trước đòn Boss, nếu có một con Zombie đi ngang gần đó, AI tự động aggroEnemy đôi khi cướp quyền điều khiển khiến lính tự ý lao ngược ra đánh và chết oan. "
        "Beta 0.0.14 tái cấu trúc ưu tiên máy trạng thái AI với cặp cờ hasCommandOrder và hasPlayerHoldPos: một khi lính nhận lệnh di chuyển hoặc chỉ định mục tiêu bằng RMB, "
        "chúng tuyệt đối bỏ qua quái vật gây nhiễu xung quanh trên đường chạy tới đích và neo chặt tại vị trí giữ chốt (hasPlayerHoldPos) mà không tự trôi xuôi dòng hành quân. "
        "Khung quét Marquee cũng được nâng cấp để dò đồng thời tọa độ chân, thân và đầu nhân vật trên màn hình 2D nhằm chọn chính xác ngay cả với không quân hoặc kỵ sĩ cao lớn."
    )
    b.code_block(
        "Động cơ Nhân Lũy thừa Endless 1.75x & Thứ tự Ưu tiên Lệnh RTS (GameManager.hpp)",
        [
            "// Tăng trưởng lũy thừa bất khả bão hòa cho Endless Survival (Beta 0.0.14):",
            "float endlessScale = std::pow(1.75f, (float)std::max(0, endlessDay - 1));",
            "enemy->maxHp *= endlessScale; enemy->currentHp = enemy->maxHp; enemy->damage *= endlessScale;",
            "// Thứ tự Ưu tiên Lệnh RTS tuyệt đối cho Bộ binh:",
            "if (u->hasCommandOrder) { stepUnitTowardsTarget(u, u->commandTargetPos, dt); continue; }",
            "if (u->hasPlayerHoldPos) { /* Chỉ đánh mục tiêu trong meleeRange/aggro cận, không tự bỏ chốt */ }",
        ],
    )

    b.h1("5.10. Bảng Đối chiếu Nhảy vọt Quy mô Giữa Beta 0.4.0 và Beta 0.5.0")
    b.table(
        ["Thông số Hệ thống", "Beta 0.4.0 (2 Acts)", "Beta 0.5.0 (5 Acts & Vampires)", "Hệ số Tăng trưởng"],
        [
            ["Tổng số Màn Campaign", "20 Màn (Acts I–II)", "100 Màn (5 Acts × 20 Stages)", "Gấp 5.0 lần nội dung chiến dịch"],
            ["Chủng tộc Địch (Factions)", "1 Phe (Undead)", "2 Phe (Undead + Vampire Dominion Lifesteal)", "Thêm cơ chế Hút máu & Đánh chặn tầm xa"],
            ["Tùy chỉnh Game Settings", "Không có Mixer / Độ phân giải", "Master/BGM/SFX Sliders + Quick Mute + 5 Presets", "Chuẩn hóa UX đa cấu hình phần cứng"],
            ["Độ chuẩn Xác Mô hình 3D", "Khiên còn lệch; tóc dải rời", "Sửa hướng 11 đơn vị + Tóc lụa GL_QUAD_STRIP", "Nâng tầm thẩm mỹ cận cảnh Bestiary"],
            ["Cân bằng Endless Dài hạn", "+100 HP/ngày (bão hòa Ngày 12)", "1.75^(Day-1) + Lều có thể vỡ + 20s Dawn Break", "Khôi phục giới hạn sinh tồn chân thực"],
            ["Kỷ luật Lệnh Điều khiển RTS", "Dễ bị kéo aggro bỏ lệnh chạy", "hasCommandOrder + hasPlayerHoldPos tuyệt đối", "Điều phối né đòn Boss chuẩn xác 100%"],
        ],
        [3.8, 3.8, 5.4, 3.8],
    )

    b.p(
        "Chương 5 thẩm định trọn vẹn bước nhảy vọt quy mô từ 20 lên 100 màn chiến dịch qua 5 Acts cùng chủng tộc Ma cà rồng hút máu và đại tu nhân vật Huyền Vũ."
    )

    b.h1("5.10B. Phân hệ Cài đặt Âm thanh & 5 Preset Độ phân giải (MainMenu.hpp / Audio.hpp)")
    b.p(
        "Một phàn nàn lớn của người chơi ở bốn đại phiên bản đầu tiên là âm lượng nhạc nền và hiệu ứng chiến đấu chỉ có thể bật hoặc tắt cứng, đồng thời kích thước cửa sổ "
        "không hỗ trợ chuyển đổi trực tiếp giữa các tỷ lệ màn hình phổ biến. Beta 0.5.0 bổ sung Hộp thoại Settings Modal hoàn chỉnh với ba thanh trượt liên tục 0%–100% "
        "(Master Volume, BGM Volume, SFX Volume) kèm nút Quick Mute, phối hợp cùng bộ chọn 5 độ phân giải chuẩn: Fullscreen Borderless, 1920x1080, 1600x900, 1280x720 và 1024x600."
    )
    b.table(
        ["Thành phần Settings (Beta 0.5.0)", "Phạm vi Tham số", "Cơ chế Tác động Tức thời", "Giới hạn Lưu trữ Tại Thời điểm 0.5.0"],
        [
            ["Master / BGM / SFX Sliders", "0.0f – 1.0f (0% – 100%)", "Nhân hệ số vào lệnh âm lượng MCI & tạo lại buffer SFX không hủy dữ liệu", "Chưa tách file hvu_settings.cfg riêng (tới 0.9.0)"],
            ["Quick Mute Toggle", "Boolean true / false", "Ngắt ngay toàn bộ đầu ra nhạc nền & tiếng động chiến trường", "Đồng bộ biểu tượng loa trên thanh HUD"],
            ["5 Display Resolution Presets", "FS / 1080p / 900p / 720p / 1024x600", "Gọi SetWindowPos + glViewport + tính lại tỷ lệ scale giao diện", "Tự căn giữa cửa sổ trên màn hình Desktop"],
            ["Co giãn Hitbox UI Động", "scale = min(W/1280, H/720)", "Áp dụng cho CampaignMap, Armory, Bottom Deck và Popup", "Không bị cắt chữ khi chạy 1024x600"],
        ],
        [4.0, 3.6, 5.2, 4.0],
    )

    b.h1("5.10C. Chuẩn hóa Góc Xoay Vũ khí Tay trái & Tái tạo Khung lụa Huyền Vũ (GL_QUAD_STRIP)")
    b.p(
        "Beta 0.0.13 thực hiện cuộc rà soát hình học chi tiết trên 10 lớp chiến binh cầm khiên và xạ thủ: do quy ước hệ tọa độ OpenGL cánh tay trái ở các bản đầu bị ngược dấu "
        "trục Z/Y, toàn bộ khiên chắn từng quay mặt huy hiệu vào trong ngực lính và mũi cung xương bị xoay lệch. Hàm drawCurvedHeaterShield và recurve bone bow được dựng lại "
        "hai mặt đầy đủ với hướng pháp tuyến hướng thẳng ra trục +X."
    )
    b.p(
        "Đáng chú ý hơn, trùm Act IV Daoist Empress Xuan Yu được tái điêu khắc bằng lưới mặt cong liên tục: hai lớp tóc lụa vàng óng bằng GL_QUAD_STRIP thả mềm từ đỉnh đầu "
        "qua bờ vai, thân hình thon thả bằng drawXuanYuLoftedBody, hai dây đai X-halter ôm sát vai thực sự trong không gian 3D, vương miện quạt vàng Đạo giáo mở rộng và "
        "hai thế tay động chuyển tiếp giữa ấn kết Ấn Nguyện (Prayer Mudra) và Vòng tròn Thái Cực (Taiji Mandala). Bên cạnh đó, màn hình TomeOfLore bổ sung zoom con lăn chuột 0.50x–3.20x."
    )

    b.h1("5.10D. Kiến trúc Chiến dịch Đại mở rộng 100 Màn Chơi (5 Acts x 20 Stages)")
    b.p(
        "Việc nhân năm chiều dài chiến dịch từ 20 màn (Acts I–II) lên 100 màn hoàn chỉnh (1-1 đến 5-20) đòi hỏi phải tổ chức lại toàn bộ đồ thị tiến trình trong CampaignMap.hpp. "
        "Mỗi Act gồm 20 ải chia thành 4 cụm 5 màn; các cột mốc x-5, x-10, x-15, x-20 đóng vai trò chốt chặn có Mini-Boss Calamity hoặc Đại Boss chủ quản."
    )
    b.table(
        ["Chương Chiến dịch (Act)", "Phạm vi Màn", "Chủ đề Sinh thái & Ánh sáng Sân", "Trùm Cuối / Đột phá Cốt lõi"],
        [
            ["Act I: Citadel Outskirts", "Stages 1-1 -> 1-20", "Đồng bằng bùn đất xám vàng, 1 cổng thành", "1-10 Malakor -> 1-20 Thủ lĩnh Undead mở rộng"],
            ["Act II: Shadow Realm", "Stages 2-1 -> 2-20", "Đất tím âm u, sương mù dày, 2 cổng Z=±120", "2-10 Lich Lord Vaelgor & Đột kích Heavy Armor"],
            ["Act III: Iron Frontier", "Stages 3-1 -> 3-20", "Pháo đài tiền tiêu, sóng quái hỗn hợp không-bộ", "Xuyên giáp & khống chế cường độ cao qua 3-20"],
            ["Act IV: Daoist Abyss", "Stages 4-1 -> 4-20", "Kết giới Đạo giáo Thái Cực & Phân thân tinh linh", "4-20 Empress Xuan Yu (isMortalEmpress, 250.000 HP, 5 Pha)"],
            ["Act V: Vampire Dominion", "Stages 5-1 -> 5-20", "Lãnh địa Huyết nguyệt, Ma cà rồng hút máu", "5-20 Lord Vladrik the Eternal (60.000 HP, 30% Lifesteal)"],
        ],
        [3.6, 2.8, 5.2, 5.2],
    )

    b.h1("5.10E. Phân tích Trận Chiến Lịch sử Stage 4-20: Phàm Thai Nữ Hoàng Huyền Vũ (250.000 HP)")
    b.p(
        "Tại Stage 1-5 ở Beta 0.1.0, Huyền Vũ xuất hiện như một thực thể bất tử bất khả xâm phạm để gieo mầm tò mò cốt truyện. Đến cao trào Stage 4-20 ở Beta 0.5.0, "
        "cờ trạng thái isMortalEmpress = true gỡ bỏ lớp giáp bất tử, đưa vào trận đấu trùm phức tạp nhất game thời điểm bấy giờ với 250.000 HP chia làm 5 Pha chiến đấu liên hoàn."
    )
    b.bullet(
        "Cơ chế Chuyển pha & Làn sóng Crimson Qi",
        "Huyền Vũ liên tục phóng các đợt khí công đỏ (Crimson Qi Wave) dọc trục hành quân dài tới 165 tọa độ, buộc người chơi phải dùng thao tác kéo hộp RTS chia nhỏ đội hình né lên/xuống trục Z.",
    )
    b.bullet(
        "Ý nghĩa Cốt truyện Giải lời nguyền",
        "Đánh bại Huyền Vũ tại 4-20 không kết liễu bà mà phá tan ấn khống chế hắc ám, mở ra màn chuyển phe ngoạn mục khi bà gia nhập phe Nhân loại dưới dáng áo trắng-lam ngọc ở Beta 0.6.0.",
    )

    b.h1("5.10F. Chủng tộc Thứ Ba: Vampire Dominion & Cơ học Hút máu (Lifesteal Combat)")
    b.p(
        "Act V (5-1 đến 5-20) đưa vào phe Ma cà rồng — một bài toán cân bằng hoàn toàn khác so với Xác sống truyền thống. Nếu Undead dùng số lượng và giáp nặng để đè bẹp tiền tuyến, "
        "thì Ma cà rồng sở hữu tốc độ di chuyển nhanh, lượng sát thương sắc bén và cơ chế Hút máu (Lifesteal 20%–30% trên lượng sát thương thực gây ra), cộng hưởng cùng pháp sư "
        "Blood Countess (VampireBloodMage) liên tục niệm phép BLOOD MEND! hồi phục đồng đội."
    )
    b.table(
        ["Biến thể Ma cà rồng Act V", "Tỷ lệ Hút máu / Đặc tính", "Mối Đe dọa Chính Trên Sân", "Khắc chế Khuyến nghị"],
        [
            ["VampireThrall", "20% Lifesteal, tốc chạy cao", "Hút máu dai dẳng nếu đánh vào lính giáp thấp", "Đặt HeavyKnight giáp cao để triệt tiêu lượng máu hút"],
            ["VampireBatStalker", "25% Lifesteal + Đột kích nhanh", "Vượt mặt trận cắn lén hàng Priest/Cung thủ sau lưng", "Cắm quân đánh chặn hoặc SkyRider không chiến"],
            ["VampireCrossbow", "Bắn nỏ xuyên từ tuyến hai", "Gây sát thương tầm xa ổn định vào hàng Support", "Dùng Pháo thành Mortar hoặc Assassins áp sát"],
            ["VampireNightmare", "Kỵ binh Hắc ám bọc thép", "Xung kích xuyên phá hàng phòng ngự tiền tuyến", "Cắt đà bằng SupportThrower stun / IceMage slow"],
            ["VampireBloodMage", "Kỹ năng AoE BLOOD MEND!", "Hồi máu liên tục cho toàn bộ cụm Thrall/Nightmare", "Ưu tiên dồn hỏa lực tiêu diệt đầu tiên"],
            ["Lord Vladrik (Boss 5-20)", "60.000 HP, 30% Lifesteal, 5 Pha", "Sống cực dai nếu chém trúng số đông lính mỏng", "Giãn đội hình RTS + Giảm hồi máu / Dồn burst DPS"],
        ],
        [3.6, 3.6, 4.8, 4.8],
    )

    b.h1("5.10G. Toán học Cấp số Nhân 1.75^(Day-1) Trong Endless & Luật Tuân thủ Lệnh RTS Nghiêm ngặt")
    b.p(
        "Trong Beta 0.5.0, chế độ Endless được siết chặt hai khía cạnh: Lều Tiền đồn (OutpostTent) không còn bất tử mà có thanh HP để bị quái phá hủy (kích hoạt vụ nổ 4.000 AoE), "
        "và chỉ số quái tăng theo hàm mũ std::pow(1.75f, day - 1) xen kẽ khoảng nghỉ 20 giây bình minh (Miners vẫn nghỉ ở trạng thái Idle trong pha nghỉ)."
    )
    b.code_block(
        "Quy luật Tuân thủ Lệnh RTS Tuyệt đối & Scaling Mũ Endless (GameManager.hpp)",
        [
            "// 1. Tăng trưởng cấp số nhân Endless theo Ngày:",
            "float endlessScale = std::pow(1.75f, (float)(day - 1)); // Day 1: 1x | Day 5: 9.38x | Day 10: 153.1x",
            "// 2. Strict RTS Obedience: Lính được lệnh chạy tới điểm hẹn hoặc Hold Position không tự lao bừa:",
            "if (unit->hasCommandOrder) {",
            "    moveStrictlyToward(unit->commandTargetPos); // Chỉ đánh sau khi tới đích an toàn",
            "} else if (unit->hasPlayerHoldPos) {",
            "    holdAndAttackOnlyInRange();                 // Không tự bỏ chốt đuổi quái xa",
            "}",
        ],
    )

    b.h1("5.10H. Phân tích Hình học Tạo hình Lưới Mịn Cho Empress Xuan Yu (0.0.13)")
    b.p(
        "Cuộc đại tu đồ họa cho Daoist Empress Xuan Yu trong Beta 0.5.0 không chỉ dừng ở việc thay màu sắc mà tái lập trình toàn bộ giải phẫu 3D trong Models.hpp. "
        "Các dải tóc cứng cũ bị thay thế bởi hàm dựng lưới GL_QUAD_STRIP hai lớp xếp chồng liên tục (Outer Canopy và Inner Framing Strands) uốn cong theo phương trình sin "
        "khi bà chuyển động hoặc vung quạt phép. Kết hợp với thân thể đánh khối theo mặt cắt elip thay đổi bán kính drawXuanYuLoftedBody và hai quai áo X-halter quấn quanh vai thật "
        "(thay vì hình chữ nhật dán trên ngực), nhân vật này trở thành hình mẫu mỹ thuật cao nhất thời kỳ 5 Acts."
    )
    b.table(
        ["Thành phần Tạo hình Huyền Vũ", "Kỹ thuật OpenGL Áp dụng", "Tham số Động học & Thẩm mỹ", "Giá trị Đạt Được"],
        [
            ["Mái tóc Lụa Hai lớp", "GL_QUAD_STRIP liên tục nhiều lát cắt", "Độ võng mượt qua vai & dao động nhẹ theo gió", "Loại bỏ góc cạnh thô của khối hộp"],
            ["Thân thể Khối Hữu cơ", "drawXuanYuLoftedBody (vòng elip ghép nối)", "Tỷ lệ eo/vai cân đối theo phong cách anime-gothic", "Tách biệt hẳn với khung hình học lính nam"],
            ["Dây đai X-Halter & Quạt Đạo giáo", "Dựng 3D ôm sát bề mặt vai + Na quạt vàng", "Mở rộng tán quạt vàng óng trên đỉnh vương miện", "Nhấn mạnh địa vị Nữ hoàng Cổ đại Act IV"],
            ["Ấn Chú Chiến đấu Động", "Chuyển thế giữa Prayer Mudra & Taiji Mandala", "Xoay vòng Thái Cực âm dương trước khi phóng Crimson Qi", "Khẳng định phong cách võ học Đạo giáo đặc trưng"],
        ],
        [3.8, 4.4, 4.8, 3.8],
    )

    b.h1("5.10I. Hệ thống Âm thanh PCM Non-Destructive & Kiểm soát Độ phân giải")
    b.p(
        "Điểm đáng khen về kỹ thuật trong Audio.hpp ở Beta 0.5.0 là thiết kế bộ đệm 'Non-Destructive PCM Buffer Rebuild': mỗi khi người chơi kéo thanh trượt BGM hoặc SFX "
        "trong cửa sổ Settings Modal, hàm điều chỉnh lưu riêng mảng mẫu âm gốc (hoặc sinh lại dựa trên biên độ chuẩn) nhân với tích masterVol * sfxVol rồi ghi lại "
        "mà không gây hiện tượng méo nhiễu lượng tử do nhân dồn nhiều lần liên tiếp. Trong khi đó, 5 preset độ phân giải (Fullscreen, 1920x1080, 1600x900, 1280x720, 1024x600) "
        "tính toán ma trận co giãn đồng nhất giữ đúng tỷ lệ hình chiếu gluPerspective để lính 3D không bị bẹp ngang hay méo dọc."
    )

    b.h1("5.10J. Cân bằng Chiến dịch 100 Màn: Đường cong Máu Boss & Áp lực Vòng lặp Ma cà rồng")
    b.p(
        "Với 100 màn chia làm 5 Acts (1-1 đến 5-20), đường cong máu quái vật và trùm cuối nhảy vọt đáng kể: từ Malakor (1-10) -> Vaelgor (2-10, 30.000 HP) -> "
        "các thủ lĩnh sắt thép Act III -> Đỉnh cao Phàm Thai Nữ Hoàng Huyền Vũ 4-20 (250.000 HP, 5 pha, làn sóng Crimson Qi dài 165u) -> Chúa tể Ma cà rồng Vladrik 5-20 "
        "(60.000 HP, 30% Lifesteal). Điểm khác biệt tâm lý giữa 4-20 và 5-20 là: 4-20 kiểm tra kỹ năng né chiêu RTS quy mô lớn trước Boss siêu máu, còn 5-20 kiểm tra "
        "khả năng kiểm soát hồi phục (anti-lifesteal DPS) để Vladrik không hút đầy lại bình máu trên xác quân lính mỏng."
    )

    b.h1("5.10K. Cơ chế Endless Phiên bản 2: Phân tích Điểm Gãy Hàm Mũ 1.75^(d-1) & Chiến thuật Trụ Lều")
    b.p(
        "Với công thức std::pow(1.75f, day - 1), hệ số nhân quái vật tăng gấp gần 9.4 lần ở Ngày 5, 153 lần ở Ngày 10 và vượt 2.500 lần ở Ngày 15. Sự điều chỉnh quyết liệt này "
        "(kết hợp việc biến OutpostTent thành công trình có HP có thể bị phá hủy) biến Endless Mode từ chế độ 'treo máy qua ngày' ở Beta 0.2.0 thành thử thách sinh tồn ngắn hạn "
        "cực kỳ khốc liệt. Toàn bộ 20 giây Dawn Setup Break được thiết kế để người chơi nhanh chóng chi tiêu vàng, sắp xếp lại AegisKnight che chắn Lều trước khi đợt đêm ập xuống."
    )
    b.table(
        ["Hạng mục Kiểm toán Beta 0.5.0", "Chỉ số Định lượng Xác thực", "Ý nghĩa Lên Tổng thể Dự án"],
        [
            ["Tổng số Màn Chiến dịch", "100 Màn (Acts I–V, mỗi Act 20 màn)", "Gấp 5 lần quy mô chiến dịch của Beta 0.3.0–0.4.0"],
            ["Hệ số Độ khó Endless", "1.75^(day-1) + Outpost destructible + 20s Break", "Chấm dứt tình trạng sống vô hạn thụ động"],
            ["Chủng tộc Mới Phe Địch", "6 lớp Vampire Dominion + Hút máu 20%–30%", "Buộc nâng cấp giáp & ưu tiên diệt BloodMage"],
            ["Hệ thống Điều khiển Mới", "Settings Mixer + 5 Resolutions + Strict RTS Hold", "Nâng chuẩn tiện nghi UI lên tiệm cận game thương mại"],
        ],
        [4.4, 5.2, 7.2],
    )

    b.h1("5.11. Phân tích Rủi ro FMEA & Khiếm khuyết Còn Tồn đọng (Beta 0.5.0)")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi / Hạn chế", "Nguyên nhân Gốc", "RPN", "Phiên bản Khắc phục"],
        [
            ["FMEA-5.01", "Hệ số 1.75^(d-1) tăng quá gắt khiến sau Ngày 15 một hit bay tường", "Hàm mũ 1.75^10 ~ 270x đòi hỏi hỏa lực Tướng/Ult cực cao", "195 (Cao)", "Cân bằng thêm độ khó & Tướng WASD ở 0.6.0–0.7.0"],
            ["FMEA-5.02", "Chưa có bộ lưu bền vững Audio Mixer & Resolution qua cfg", "Cài đặt mới áp dụng trong phiên chạy chưa tách cfg riêng", "160 (TB)", "Beta 0.9.0 (hvu_settings.cfg + MTDM Save)"],
            ["FMEA-5.03", "100 màn dài nhưng chưa có Độ khó chọn (Normal..Ultimate)", "Mới chỉ có 1 đường cong độ khó duy nhất cho 100 màn", "175 (TB)", "Beta 0.6.0 (5 Difficulty Tiers + Mastery Medals)"],
            ["FMEA-5.04", "Hệ trang bị Tier 1–40 cũ vẫn còn dấu vết powercreep", "Chưa dỡ bỏ hoàn toàn thang nhân chỉ số đời đầu", "210 (Cao)", "Beta 0.6.0 (0.0.15 Anti-Powercreep Removal)"],
            ["FMEA-5.05", "Ở màn 5-1..5-20 người chơi chỉ có lính thả tự động, thiếu Tướng lái", "Chưa có lớp Unit Hero điều khiển trực tiếp WASD", "150 (TB)", "Beta 0.6.0 (Act V Playable WASD Generals)"],
        ],
        [2.0, 4.6, 4.6, 1.8, 3.8],
    )

    b.h1("5.12. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-5.01", "Audio Mixer Live Sliders", "Kéo Master/BGM/SFX về 0% rồi lên 100%, bấm Quick Mute", "Âm thanh giảm/tắt ngay lập tức không bị treo luồng MCI"],
            ["QA-5.02", "5 Display Resolution Presets", "Chuyển lần lượt từ Fullscreen -> 1280x720 -> 1024x600", "Tỷ lệ viewport & nút bấm co giãn khớp hoàn hảo"],
            ["QA-5.03", "Shield & Recurve Bow Orientation", "Soi cận cảnh HeavyKnight, AegisKnight & SkeletonArcher", "Mặt huy hiệu khiên quay ra +X; cung cong hướng mũi tên về phía trước"],
            ["QA-5.04", "Huyền Vũ Silk Hair & 4-20", "Mở Bestiary xem Huyền Vũ và đánh trận Stage 4-20", "Tóc lụa GL_QUAD_STRIP mượt; Boss 250.000 HP chuyển 5 pha đánh bại được"],
            ["QA-5.05", "TomeOfLore Wheel Zoom 3.2x", "Đưa chuột vào khung 3D Bestiary và cuộn con lăn", "Mô hình phóng to mượt từ 0.50x đến 3.20x không bị cắt đầu"],
            ["QA-5.06", "100-Stage Campaign 5 Acts", "Kiểm tra CampaignMap chuyển tab Act I đến Act V", "Mỗi Act chứa đủ 20 nút màn nối dây chuẩn; Mini-Boss đúng mốc x-5..20"],
            ["QA-5.07", "Act V Vampire Lifesteal", "Cho VampireThrall / Vladrik chém HeavyKnight", "HP của Vampire hồi lại đúng 20%–30% sát thương thực gây ra"],
            ["QA-5.08", "Blood Countess BLOOD MEND!", "Giữ VampireBloodMage sống sau lưng cụm Thrall bị thương", "Bá tước niệm chú hồi máu AoE cho đồng minh phe địch"],
            ["QA-5.09", "Endless Destructible Tent", "Để bầy Zombie đánh sập Lều Tiền đồn trong Endless", "Lều mất máu và phát nổ 4.000 DMG khi HP về 0"],
            ["QA-5.10", "Endless 1.75x & 20s Break", "Qua Ngày 1 sang Ngày 2 trong Endless Mode", "Phát 20s nghỉ (Miners Idle), quái Ngày 2 đúng 1.75x HP/DMG"],
            ["QA-5.11", "Strict RTS Hold Position", "Chọn cụm Knight, RMB lùi ra sau sát 1 Zombie lẻ", "Cả nhóm chạy thẳng về điểm hẹn rồi mới khóa chốt giữ vị trí"],
            ["QA-5.12", "Marquee Multi-Point Projection", "Quét khung chọn quanh cụm gồm SkyRider + Knight", "Cả kỵ sĩ trên không lẫn bộ binh mặt đất đều được chọn chính xác"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("5.12B. Kiến trúc Quản trị 100 Màn Chiến dịch (CampaignMapNode) & Cân bằng Theo 5 Acts")
    b.p(
        "Việc mở rộng quy mô từ 20 màn (Acts I–II) lên 100 màn (Acts I–V, 1-1 đến 5-20) đòi hỏi tái cấu trúc sơ đồ bản đồ thành năm khu vực chuyển tab mượt mà, mỗi Act chứa 20 nút "
        "địa danh liên kết bằng dây dẫn đường. Để tránh cảm giác lặp lại nhàm chán qua 100 trận đánh liên tiếp, nhịp độ mỗi Act được thiết kế theo mô hình sóng bốn đỉnh: "
        "các màn thường (x-1..x-4) giới thiệu cơ chế môi trường hoặc tổ hợp quái mới, các màn cột mốc (x-5, x-10, x-15) thả Calamity Mini-Boss hoặc Đột biến Huyền Vũ, "
        "và màn chốt hạ (x-20) là trận đánh trùm quy mô lớn với nhiều pha chuyển đổi."
    )
    b.table(
        ["Nhánh Phân kỳ Trong 100 Màn", "Màn Áp dụng Tiêu biểu", "Cấu trúc Quái & Sân đặc thù", "Kỹ năng Người chơi Phải Vận dụng"],
        [
            ["Nhánh Mở đầu & Phòng tuyến", "Stages 1-1 -> 1-20", "1 Cổng chính Tây-Đông; sương nhẹ", "Quản lý Miner thu vàng & Pháo đài tường"],
            ["Nhánh Bóng tối Hai Cổng", "Stages 2-1 -> 2-20", "2 Cổng Bắc/Nam Z=±120; Lich Vaelgor", "Điều quân RTS cơ động chia hai cánh"],
            ["Nhánh Tiền tiêu Bọc thép", "Stages 3-1 -> 3-20", "Tăng mạnh Heavy Armored Undead", "Phối hợp Boids + Tháp cung + Chống choáng"],
            ["Nhánh Thâm uyên Đạo giáo", "Stages 4-1 -> 4-20", "Phân thân Huyền Vũ -> Boss 250.000 HP", "Né làn sóng Crimson Qi 165u liên tục"],
            ["Nhánh Huyết tộc Ma cà rồng", "Stages 5-1 -> 5-20", "6 lớp Vampire Hút máu 20%–30% + Vladrik", "Cắt nguồn hồi máu BLOOD MEND! của BloodMage"],
        ],
        [4.0, 3.0, 4.8, 5.0],
    )

    b.h1("5.12C. Phân tích Toán học Cuộc chiến Hút máu (Lifesteal Feedback Loop) Ở Act V")
    b.p(
        "Phe Ma cà rồng (Vampire Dominion) ở Act V tạo ra một phương trình cân bằng hoàn toàn khác so với Xác sống: lượng máu hiệu dụng (EHP) của Ma cà rồng không phải là con số tĩnh "
        "mà tăng tỷ lệ thuận với lượng sát thương chúng gây ra lên đội hình quân ta (Effective Heal = DamageDealt * LifestealRate). Điều này tạo ra bẫy chiến thuật 'thả nhiều quân máu mỏng': "
        "nếu người chơi gọi hàng loạt lính yếu giáp thấp ra đứng trước VampireThrall hay Chúa tể Vladrik (30% Lifesteal), mỗi nhát chém trúng nhiều mục tiêu sẽ giúp Vladrik hồi phục "
        "nhanh hơn cả tốc độ bắn tên của bức tường thành."
    )
    b.code_block(
        "Cơ chế Tính toán Hút máu & Kỹ năng Hồi máu AoE Phe Địch Act V (GameManager.hpp)",
        [
            "float netDamage = computePostArmorDamage(attacker->damage, defender->armor);",
            "defender->currentHp -= netDamage;",
            "if (attacker->lifestealRatio > 0.0f && netDamage > 0.0f) {",
            "    attacker->currentHp = std::min(attacker->maxHp, attacker->currentHp + netDamage * attacker->lifestealRatio);",
            "}",
            "// Phép thuật VampireBloodMage ('BLOOD MEND!'): hồi phục diện rộng cho cụm Ma cà rồng bị thương xung quanh!",
        ],
    )
    b.p(
        "Chính phương trình này buộc người chơi phải chuyển sang dùng Knight/HeavyKnight giáp dày (làm giảm mạnh netDamage, từ đó triệt tiêu lượng máu hút của Vampire) "
        "và mở đường trực tiếp cho Dawn Sun Cleric (+80% sát thương khắc chế Ma cà rồng) trong Beta 0.6.0."
    )

    b.h1("5.12D. Kiểm định Đường cong Sức mạnh Endless 1.75^(d-1) & Chiến lược Phá Lều Chủ động")
    b.p(
        "Việc nâng cấp từ cộng tuyến tính (+100 HP / ngày) ở Beta 0.2.0 sang tăng trưởng hàm mũ std::pow(1.75f, day - 1) kết hợp việc OutpostTent có thể bị đánh sập phát nổ "
        "4.000 AoE khiến chế độ Endless trở thành bài toán tối ưu hóa 'ngưỡng gãy'. Ở những ngày đầu (Day 1–3), đội hình tập trung tận dụng 20 giây Dawn Setup Break để tích lũy "
        "Miner và Support; bước sang Day 5–8, Grave Titan và Butcher mang hệ số 9.38x–49.79x buộc người chơi phải chấp nhận hy sinh các Outpost Tent như những quả mìn chiến lược "
        "cầm chân bước tiến trước khi quái chạm tới chân tường thành Tây."
    )

    b.h1("5.12E. Đánh giá Chi tiết Tương tác Chống Lệch Hình Trên 5 Preset Độ phân giải (MainMenu.hpp)")
    b.p(
        "Trước đây, nhiều nút bấm trong MainMenu, Armory và Battle HUD gán tọa độ điểm ảnh cố định theo khung 1280x720, gây ra hiện tượng cắt mép khi chơi trên laptop màn hình "
        "1024x600 hoặc bị thu bé góc trên bên trái ở màn 1920x1080. Beta 0.5.0 hệ thống hóa hàm SetDisplayMode với hệ số quy đổi đồng bộ qua kích thước client thực tế, "
        "đảm bảo 100% cửa sổ từ 1024x600 tới Fullscreen giữ đúng vùng tương tác chuột (WM_LBUTTONDOWN / WM_MOUSEMOVE) mà không bị lệch hitbox."
    )

    b.h1("5.12F. Tổng hợp Ma trận Tiến hóa Từ Beta 0.4.0 Sang Beta 0.5.0")
    b.table(
        ["Tiêu chuẩn Kiểm định", "Beta 0.4.0", "Beta 0.5.0", "Ý nghĩa Lên Chuỗi Phát triển"],
        [
            ["Dung lượng Chiến dịch", "20 Màn (Acts I–II)", "100 Màn (Acts I–V, kết 4-20 & 5-20)", "Tạo kho nội dung đồ sộ trước khi ra Hệ 5 Độ khó"],
            ["Chủ thể Phản diện Mới", "Malakor & Lich Vaelgor", "Huyền Vũ Phàm Thai 250k + Vladrik 60k Lifesteal", "Mở lối chuyển phe cho Huyền Vũ vào đầu Beta 0.6.0"],
            ["Kiểm soát Âm thanh/Hình ảnh", "Không có slider; 1 cửa sổ cố định", "3 Sliders 0–100%, Mute & 5 Presets phân giải", "Chuẩn hóa tiện nghi cấu hình người dùng PC"],
            ["Mỹ thuật Nhân vật & Vũ khí", "Khiên tay trái ngược; tóc hộp", "Khiên +X chuẩn; tóc lụa GL_QUAD_STRIP & Bestiary 3.2x", "Khẳng định chất lượng đồ họa thủ công trên OpenGL"],
        ],
        [3.8, 3.6, 4.8, 4.6],
    )

    b.h1("5.12G. Phân tích Đấu pháp Chi tiết Trận Quyết chiến Stage 4-20 (250.000 HP) & 5 Pha Huyền Vũ")
    b.p(
        "Stage 4-20 là đỉnh điểm cao trào của nửa đầu chiến dịch 100 màn, nơi Daoist Empress Xuan Yu giải phóng hoàn toàn sức mạnh phàm thai (isMortalEmpress = true) với "
        "thanh máu khổng lồ 250.000 HP chia qua 5 giai đoạn biến hóa. Khác với Overlord Malakor (chỉ có Nova tĩnh), Huyền Vũ liên tục tung các làn sóng Crimson Qi dài 165u "
        "càn quét dọc hành quân trục X, buộc người chơi phải vừa phân chia cụm bộ binh lên/xuống hai cánh Bắc-Nam bằng chuột phải RTS vừa giữ vững hỏa lực tầm xa không ngừng."
    )
    b.table(
        ["Giai đoạn Stage 4-20", "Ngưỡng HP Kích hoạt", "Chiêu thức Chủ đạo Của Huyền Vũ", "Giải pháp Phản công Hiệu quả"],
        [
            ["Phase 1: Khai ấn Đạo gia", "100% -> 80% HP", "Phát Crimson Qi Wave 165u dọn trung lộ", "Chia 2 nhóm Knight bọc sườn ±Z, tránh đứng thẳng hàng"],
            ["Phase 2: Phân thân Thái Cực", "80% -> 60% HP", "Triệu hồi hộ vệ tinh linh & tăng tần suất Qi", "Bật Support Buff (WarDrummer + ShieldSmith) giữ tiền tuyến"],
            ["Phase 3: Huyết ấn Bạo phát", "60% -> 40% HP", "Chuyển thế Mudra -> Taiji Mandala đánh lan mạnh", "Gọi SkyRider đánh từ cao độ Y=24 né sát thương mặt đất"],
            ["Phase 4–5: Phá Lời nguyền", "40% -> 0% HP", "Dồn dập chiêu cuối tốc độ cao; mất cân bằng phòng ngự", "Thả Explosive Barrels + Pháo thành dồn burst 250k HP"],
        ],
        [3.6, 3.0, 5.2, 5.0],
    )

    b.h1("5.12H. Giải phẫu Cơ học Lính Tuần Thủ & Kỷ luật Di chuyển Strict RTS Obedience")
    b.p(
        "Một phàn nàn dài hơi từ Beta 0.1.0–0.4.0 đã được giải quyết tận gốc ở Beta 0.5.0 (Beta 0.0.14): hiện tượng 'quân tự ý bỏ lệnh chạy ngược về đánh quái lẻ'. "
        "Khi người chơi dùng hộp chọn Marquee ra lệnh cho một tiểu đội HeavyKnight rút lui khỏi vòng nổ hoặc đứng chốt giữ cầu (hasPlayerHoldPos), máy trạng thái trong "
        "GameManager.hpp nay kiểm tra chặt hai cờ ưu tiên hasCommandOrder và hasPlayerHoldPos trước mọi quyết định đuổi mục tiêu, bảo đảm đội hình kỷ luật tuyệt đối như các game RTS kinh điển."
    )

    b.h1("5.12I. Đánh giá Kinh tế Nâng cấp & Tính Liên hoàn Từ Beta 0.5.0 Sang Beta 0.6.0")
    b.p(
        "Sự bùng nổ quy mô lên 100 màn qua 5 Acts cùng chủng tộc Ma cà rồng tạo ra một vấn đề cấp bách mới ở cuối Beta 0.5.0: thang sức mạnh trang bị Tier 1–40 cũ trở nên quá chênh lệch "
        "khi đối đầu các màn cuối Act IV–V, đồng thời người chơi chỉ có 1 độ khó cố định và thiếu một đại tướng tự mình điều khiển để phản kháng 5 pha chiêu thức của Boss. "
        "Tất cả những nút thắt này lập tức được tháo gỡ ở Beta 0.6.0 với Tướng WASD Huyền Vũ cải tà quy chính, 5 Độ khó + Mastery, và sự xóa bỏ hoàn toàn hệ Tier 1–40."
    )
    b.table(
        ["Trục Kiểm chứng 0.5.0", "Mức Hoàn thiện Đạt được", "Giới hạn Chuyển sang Chương 6 (0.6.0)"],
        [
            ["Mạng lưới 100 Màn Campaign", "Hoàn thiện Acts I–V (1-1..5-20) rõ mốc x-5..20", "Cần thêm 5 Độ khó Normal..Ultimate & Huy chương Mastery"],
            ["Hệ thống Ma cà rồng Lifesteal", "6 biến thể + Vladrik 30% hút máu + Blood Mend", "Cần Dawn Sun Cleric (+80% vs Vampire) & 30 Undead mới"],
            ["Settings Audio & 5 Presets", "3 Sliders 0–100% + Mute + 5 độ phân giải PC", "Cần lưu ra file .cfg riêng giữa các lần tắt game (0.9.0)"],
            ["Diễn hoạt Cốt truyện & Tóc lụa", "GL_QUAD_STRIP hai lớp mượt + Zoom Bestiary 3.2x", "Mở rộng sang màn ảnh rộng 2.39:1 + Sách Liber Royalis"],
        ],
        [4.2, 6.2, 6.4],
    )

    b.h1("5.12J. Bảng Đối chiếu 5 Preset Độ phân giải & Toán học Scaling Giao diện Responsive")
    b.p(
        "Với sự bổ sung hộp thoại Settings Modal trong MainMenu.hpp, Beta 0.5.0 lần đầu tiên mang lại quyền tùy chỉnh tỷ lệ màn hình linh hoạt từ laptop màn nhỏ 1024x600 "
        "đến màn hình Desktop tiêu chuẩn 1920x1080 hoặc Borderless Fullscreen. Để giữ các nút bấm, khung văn bản và thẻ bài không bị chồng lấn hay thu nhỏ quá mức, "
        "toàn bộ hệ thống render 2D tính toán hệ số scaleFactor dựa trên chiều nhỏ hơn giữa bề rộng và chiều cao chuẩn tham chiếu 1280x720, đồng thời tự động căn tâm cửa sổ "
        "trên desktop Windows bằng hàm AdjustWindowRect kết hợp GetSystemMetrics."
    )
    b.table(
        ["Chế độ Hiển thị (SetDisplayMode)", "Tỷ lệ Khung hình (Aspect Ratio)", "Hệ số Co giãn Giao diện (UI Scale)", "Đặc điểm Trải nghiệm Thực tế"],
        [
            ["1. Fullscreen (Borderless)", "Theo độ phân giải Desktop gốc", "Tự động theo kích thước Desktop", "Trải nghiệm toàn màn hình chuyển Alt-Tab tức thời"],
            ["2. 1920 x 1080 (Full HD)", "16:9 Widescreen", "1.50x (sắc nét cho font lớn)", "Hiển thị rộng rãi thanh Deck, Đô thị Tây & Sân khấu 3D"],
            ["3. 1600 x 900 (HD+)", "16:9 Widescreen", "1.25x", "Tối ưu cho laptop 15.6 inch chạy song song nhiều cửa sổ"],
            ["4. 1280 x 720 (HD Base)", "16:9 Tỷ lệ Gốc Tham chiếu", "1.00x (Tỷ lệ 1:1 chuẩn thiết kế)", "Hiệu năng GPU tốt nhất cho máy cấu hình văn phòng"],
            ["5. 1024 x 600 (Netbook Compact)", "16:9.375 Compact Mode", "0.80x (kích hoạt padding nén an toàn)", "Bảo đảm nút CampaignMap không bị đè vào tiêu đề trung tâm"],
        ],
        [4.0, 3.4, 4.2, 5.2],
    )

    b.h1("5.12K. Kiểm toán Cơ chế Điều chỉnh Âm lượng Real-Time & Tránh Lag MCI Streaming")
    b.p(
        "Trong hệ thống âm thanh của Beta 0.5.0 (trước khi tách thành bộ trộn waveOut ở Beta 0.7.0), việc thay đổi âm lượng BGM thông qua Windows MCI (`setaudio volume to ...`) "
        "với thanh trượt 0%–100% đôi khi gặp hiện tượng khựng nhẹ nếu hàm dựng lại buffer SFX chạy đồng thời trên luồng chính. Audio.hpp đã tách gọn thao tác dựng lại sóng PCM "
        "theo cơ chế không hủy dữ liệu gốc (non-destructive scaling), chỉ cập nhật khi người dùng thả tay kéo thanh trượt hoặc nhấn nút Quick Mute, giữ cho khung hình 60 FPS mượt mà."
    )

    b.h1("5.12L. Phân tích Kịch bản Cân bằng 5 Act Sau Khi Xuất hiện Phe Vampire Dominion")
    b.p(
        "Tổng hợp dữ liệu từ Stage 1-1 đến 5-20 cho thấy bước chuyển độ khó rõ rệt giữa hai nửa chiến dịch: Acts I–III thiên về phòng ngự chống giáp nặng (Heavy Armor Undead) "
        "và phá vòng vây; Act IV là cuộc chiến né tránh kỹ năng diện rộng (Crimson Qi 165u & Phàm Thai Huyền Vũ 250.000 HP); trong khi Act V đòi hỏi người chơi phải quản lý "
        "nghiêm ngặt tỷ lệ giảm sát thương (Armor + AegisKnight) nhằm cắt nguồn hồi máu Lifesteal 20%–30% của VampireThrall, BatStalker và Chúa tể Vladrik."
    )
    b.table(
        ["Trục So sánh Acts I–IV vs Act V", "Đặc trưng Chiến đấu Acts I–IV", "Đặc trưng Chiến đấu Act V (Vampires)"],
        [
            ["Nhân tố Kẻ thù Trọng tâm", "Undead tiêu chuẩn, Armor dày, Malakor, Vaelgor, Huyền Vũ", "6 Huyết tộc Ma cà rồng hút máu + Lord Vladrik 60k HP"],
            ["Sai lầm Phổ biến Của Người chơi", "Đứng tụm quá đông vào vòng tròn Nova / làn Crimson Qi", "Thả nhiều lính giáp yếu làm mồi hút máu nuôi sống Boss"],
            ["Giải pháp Phản công Trọng yếu", "Marquee Box-Select né chiêu + Arbalest / Shieldbreaker", "HeavyKnight giáp cao + Diệt ưu tiên BloodMage (Blood Mend)"],
        ],
        [4.0, 6.4, 6.4],
    )

    b.h1("5.12M. Kiểm toán Cấu trúc Kẻ thù Phe Vampire Dominion & Tương tác Nhịp Đêm Act V")
    b.p(
        "Với sự góp mặt của 6 lớp Ma cà rồng từ Stage 5-1 đến Stage 5-20 (VampireThrall, VampireBatStalker, VampireCrossbow, VampireNightmare, VampireBloodMage và Chúa tể "
        "Lord Vladrik the Eternal ở 5-20), Beta 0.5.0 thay đổi hoàn toàn bộ quy tắc ưu tiên mục tiêu (target priority) của người chơi. Ở bốn Act đầu, mối nguy lớn nhất là "
        "những kẻ đi đầu giáp dày như Armored Undead hay Juggernaut; bước sang Act V, tâm điểm nguy hiểm lại nằm ở tuyến giữa và tuyến sau với VampireBloodMage liên tục "
        "thi triển phép thuật AoE hồi máu `BLOOD MEND!` cho đồng đội."
    )
    b.table(
        ["Thuộc tính Huyết tộc (Beta 0.5.0)", "Thông số Định lượng Trong Mã", "Cơ chế Tác động Giao tranh", "Phản ứng Đội hình Bắt buộc"],
        [
            ["Hút máu Cơ bản (Thrall/Stalker)", "20% – 25% Lifesteal trên netDMG", "Biến các đơn vị giáp giấy thành nguồn hồi máu cho địch", "Dùng HeavyKnight/ShieldSmith đẩy Armor vượt mức trừ sát thương"],
            ["Lord Vladrik (Boss 5-20)", "60.000 HP, 30% Lifesteal, 5 Pha", "Tự hồi lượng HP khổng lồ nếu chém lan trúng nhiều lính", "Kéo đội hình giãn cách theo trục Z bằng Strict RTS Hold"],
            ["VampireBloodMage", "Thi triển BLOOD MEND! AoE Heal", "Giữ toàn bộ bầy Ma cà rồng bất tử nếu không bị tiêu diệt sớm", "Thả SkyRider hoặc Pháo thành Mortar tiêu diệt ngay hàng sau"],
            ["Lều Endless & Hệ 1.75^(d-1)", "4.000 AoE khi sập; Ngày 10 = 153x", "Tăng dốc cực gắt đòi hỏi mic từng đợt 20s Dawn Break", "Xây cụm Support buff tốc đánh đẩy nhanh sát thương"],
        ],
        [4.0, 3.8, 4.4, 4.6],
    )

    b.h1("5.12N. Đánh giá Chi tiết Tác động Của Tóc Lụa GL_QUAD_STRIP & Bestiary Zoom 3.2x")
    b.p(
        "Trong lịch sử phát triển hình ảnh nhân vật nữ đầu tiên của dự án, bước chuyển đổi của Daoist Empress Xuan Yu tại Beta 0.0.13 trở thành cột mốc chuẩn mực: "
        "nhờ mái tóc hai lớp `GL_QUAD_STRIP` chảy mượt qua bờ vai, thân hình dựng bằng các lát cắt elip liên hoàn `drawXuanYuLoftedBody`, hai quai X-halter thực sự ôm ba chiều "
        "và chuyển động kết hợp giữa ấn kết Prayer Mudra với vòng quay Taiji Mandala, kết hợp cùng bánh xe thu phóng `0.50x–3.20x` trong Bestiary, người chơi lần đầu tiên có thể "
        "soi cận cảnh từng chi tiết giáp và vương miện quạt vàng mà không thấy các vết ghép hình hộp thô ráp — tạo cảm xúc gắn bó mạnh mẽ trước trận thư hùng 250.000 HP ở Stage 4-20."
    )

    b.h1("5.12O. Kết nối Dữ liệu & Kiểm chứng Yêu cầu Mở khóa Tướng WASD Ở Chương 6")
    b.p(
        "Dù đã đạt tới cột mốc đồ sộ 100 màn chơi và 3 chủng tộc, toàn bộ hệ thống nâng cấp trong Beta 0.5.0 vẫn gánh di sản thang Tier 1–40 cũ từ Beta 0.1.0 và chưa cho phép "
        "người chơi tự tay điều khiển vị tướng nào trên chiến địa. Việc đánh bại và phá lời nguyền cho Huyền Vũ ở cuối Stage 4-20 tại chương này chính là chìa khóa cốt truyện "
        "trực tiếp mở khóa tính năng Tướng lái WASD (khởi đầu với Huyền Vũ cải tà quy chính áo Trắng Ngà – Lam Ngọc), 5 Độ khó và cuộc thanh lọc Tier 1–40 ở Chương 6 (Beta 0.6.0)."
    )

    b.h1("5.12P. Phân tích Chi tiết Biểu đồ Sức mạnh Theo 5 Acts (1-1 đến 5-20) & Áp lực Wave")
    b.p(
        "Việc nhân năm chiều dài chiến dịch từ 20 màn lên 100 màn ở Beta 0.5.0 không chỉ là sao chép số liệu màn cũ mà phân tầng đường cong sinh tồn rõ nét qua năm vùng lãnh thổ. "
        "Ở Acts I–II, áp lực chủ yếu đến từ số lượng xác sống thường và sự xuất hiện đầu tiên của 2 Cổng Bắc/Nam (Lich Vaelgor 30.000 HP); sang Act III, mật độ Armored Undead "
        "và các cột mốc Mini-Boss Calamity đòi hỏi hỏa lực tầm xa ổn định; Act IV là bài kiểm tra vi mô RTS tránh làn Crimson Qi 165u liên tục tới trận chiến 250.000 HP; "
        "và Act V xoay trục sang chống hồi máu Lifesteal 20%–30% trước Chúa tể Vladrik."
    )
    b.table(
        ["Phân khu Chiến dịch 100 Màn", "Tỷ trọng Thử thách Trọng tâm", "Yêu cầu Nâng cấp Tối thiểu (0.5.0)", "Tâm điểm Cốt truyện / Boss"],
        [
            ["Act I (1-1..1-20)", "Làm quen kinh tế Miner & Pháo thành", "Tường Lv.5–10 + 4 Support Armory", "Huyền Vũ thử thách 1-5 & Malakor 1-10"],
            ["Act II (2-1..2-20)", "Quản lý 2 Cổng Z=±120 & Quái giáp", "SkyRider + Alchemist / WarDrummer", "Lich Lord Vaelgor (30.000 HP tại 2-10)"],
            ["Act III (3-1..3-20)", "Hỗn hợp Không-Bộ & Wave dày", "Hiệp sĩ Trọng giáp + Aegis + Chaplain", "Chuỗi Mini-Boss Calamity các mốc x-5..20"],
            ["Act IV (4-1..4-20)", "Sát thương diện rộng Đạo gia cường độ cao", "Tập trung DPS né Qi 165u bằng RTS Hold", "Empress Xuan Yu Phàm Thai (250.000 HP, 5 Pha)"],
            ["Act V (5-1..5-20)", "Huyết tộc Ma cà rồng Hút máu 20%–30%", "Đội hình giáp nặng triệt Lifesteal + Burst", "Lord Vladrik the Eternal (60.000 HP, 30% Lifesteal)"],
        ],
        [3.4, 4.4, 4.4, 4.6],
    )

    b.h1("5.12Q. Giải phẫu Độ Mượt Settings Modal, Sliders 0–100% & Strict RTS Obedience")
    b.p(
        "Trải nghiệm tương tác trong Beta 0.5.0 được hoàn thiện bằng ba mảnh ghép đồng bộ: (1) Bộ thanh trượt âm lượng Master/BGM/SFX kéo mượt từ 0% đến 100% kết hợp Quick Mute tức thời; "
        "(2) Năm độ phân giải cửa sổ từ Compact 1024x600 tới 1920x1080 & Fullscreen không bị cắt chữ nút bấm nhờ co giãn tỷ lệ; và (3) Luật tuân thủ lệnh RTS nghiêm ngặt "
        "(`hasCommandOrder` / `hasPlayerHoldPos`) kết hợp chiếu đa điểm hộp chọn Marquee giúp SkyRider bay trên cao Y = 24u và bộ binh mặt đất đều được quét chọn chuẩn xác trong một khung."
    )

    b.h1("5.12R. Tổng hợp Chỉ số Đánh giá Chất lượng ISO/IEC 25010 Tại Mốc Kết thúc Beta 0.5.0")
    b.p(
        "So với Beta 0.4.0, phiên bản Beta 0.5.0 nâng tầm trò chơi lên hạng mục chiến dịch quy mô lớn 100 màn chơi có phe Ma cà rồng độc đáo và nhân vật trùm được điêu khắc tinh xảo. "
        "Hai khoảng trống duy nhất còn sót lại (thiếu tùy chọn Độ khó cao hơn Normal và sức mạnh lệch pha của thang Tier 1–40) sẽ được khép lại ngay đầu Beta 0.6.0."
    )

    b.h1("5.12S. Đánh giá Chi tiết Tác động Của Tầm Nhìn Camera Bestiary 3.2x & Cân bằng Tỉ lệ Khiên/Cung")
    b.p(
        "Cuộc chỉnh sửa hình học tay trái cho 10 lớp chiến binh cầm khiên (`drawCurvedHeaterShield`) và xạ thủ cầm cung xương (`recurve bone bow`) tại Beta 0.0.13 tuy không thay đổi "
        "chỉ số sát thương trên giấy, nhưng tác động cực mạnh tới cảm nhận thẩm mỹ khi xoay con lăn chuột phóng đại tới `3.20x` trong Bách khoa TomeOfLore. Mặt huy hiệu khiên Hoàng gia "
        "hướng thẳng ra phía trước (`+X`) sẵn sàng đỡ đòn, còn thân cung xương uốn cong hai nhịp đối xứng đẹp mắt khi xạ thủ kéo dây."
    )
    b.p(
        "Kết hợp cùng 100 màn chơi xuyên suốt 5 Acts, cuộc chiến phàm thai 250.000 HP của Huyền Vũ tại 4-20 và sự xuất hiện của 6 huyết tộc Ma cà rồng Lifesteal tại Act V, "
        "Beta 0.5.0 thiết lập một nền móng chiến dịch vững chắc cho mọi tính năng nhập vai và độ khó mở rộng từ Beta 0.6.0 trở đi."
    )

    if tune.extra_level >= 1:
        b.h1("5.13. Phụ lục Đặc tả A: Bảng Phân bố Sức mạnh Theo Hệ số Mũ 1.75^(Day-1) trong Endless")
        b.p(
            "Bảng tính toán dưới đây minh họa độ dốc khắc nghiệt của công thức Endless 1.75^d vừa được áp dụng trong Beta 0.5.0, giải thích tại sao chiến thuật "
            "cắm lều phòng thủ thụ động hoàn toàn bị thay thế bởi lối đánh chủ động kết hợp Hỗ trợ và Siêu đơn vị:"
        )
        b.table(
            ["Ngày Endless (Day)", "Hệ số Nhân 1.75^(Day-1)", "HP ZombieStandard (Gốc 100)", "HP Grave Titan (Gốc 7.500)", "Ngưỡng Chiến thuật Tương ứng"],
            [
                ["Day 1", "1.00x", "100 HP", "—", "Khởi tạo Miner và bộ binh cơ bản"],
                ["Day 2", "1.75x", "175 HP", "—", "Tận dụng 20s Dawn Break rải thêm quân"],
                ["Day 4", "5.36x", "536 HP", "—", "Cần HeavyKnight và Support buff DPS"],
                ["Day 5", "9.38x", "938 HP", "70.350 HP", "Grave Titan đầu tiên đòi hỏi dồn hỏa lực mạnh"],
                ["Day 8", "49.79x", "4.979 HP", "—", "Mọi sai lầm bố trí Lều nổ gây vỡ tuyến tức thì"],
                ["Day 10", "153.1x", "15.310 HP", "1.347.000 HP (Butcher)", "Bức tường toán học ép người chơi tới giới hạn cuối"],
            ],
            [2.4, 3.4, 3.4, 3.8, 3.8],
        )

    if tune.extra_level >= 2:
        b.h1("5.14. Phụ lục Đặc tả B: Kịch bản Chuyển hóa Nhân vật Daoist Empress Xuan Yu (Act I -> Act V)")
        b.p(
            "Một điểm sáng kịch bản xuyên suốt 100 màn là cung phát triển nhân vật (character arc) của Huyền Vũ: xuất hiện ở Stage 1-5 như một thế lực bất khả xâm phạm "
            "(Immortal Golden Body), tới Act IV (4-5, 4-10, 4-15) bắt đầu bị bào mòn các phân thân tinh linh trước khi bước vào trận quyết chiến hữu tử 250.000 HP tại Stage 4-20. "
            "Chính thất bại tại 4-20 đã phá bỏ lời nguyền khống chế bà, đặt nền móng cho sự gia nhập phe Nhân loại với vai trò Tướng WASD đầu tiên ở ngay đầu Act V trong Beta 0.6.0."
        )

    if tune.extra_level >= 3:
        b.h1("5.15. Phụ lục Đặc tả C: Thuật toán Lách Vật cản Tiếp tuyến (Tangential Sidestep Unstuck)")
        b.p(
            "Bên cạnh sửa mô hình và thêm 100 màn, Beta 0.0.13 cũng củng cố hàm stepUnitTowardsTarget bằng vector tiếp tuyến vuông góc với pháp tuyến va chạm tường/đá. "
            "Khi một đơn vị lướt qua bờ tường hoặc góc đá Act 2 thay vì đâm vuông góc dừng hẳn, thành phần vận tốc dọc theo tiếp tuyến giúp lính trượt trơn tru qua khúc cua "
            "mà không kích hoạt lại bộ đếm kẹt một cách vô ích."
        )

    if tune.extra_level >= 4:
        b.h1("5.16. Phụ lục Đặc tả D: Đối chiếu Lưu lượng Bộ nhớ Tĩnh Khi Thêm 100 Màn & 6 Vampires")
        b.p(
            "Mỗi màn CampaignMap lưu trong StageMapNode chỉ chiếm khoảng vài trăm byte chuỗi mô tả và tọa độ chuẩn hóa [0..1] (100 nodes = ~40 KB RAM tĩnh). Việc thêm 6 "
            "chủng loại Ma cà rồng tái sử dụng khung xương ModelDrawer kèm bộ cánh dơi GL_TRIANGLES nên gần như không làm phình kích thước tệp HvU.exe trên đĩa."
        )

    if tune.extra_level >= 5:
        b.h1("5.17. Phụ lục Đặc tả E: Kiểm tra Tương thích Cửa sổ Đa Tỷ lệ Khi Kéo Resize")
        b.p(
            "Năm preset độ phân giải (Fullscreen, 1920x1080, 1600x900, 1280x720, 1024x600) kích hoạt hàm SetDisplayMode tính lại biên AdjustWindowRect và căn giữa màn hình "
            "desktop khi chạy dạng cửa sổ. Toàn bộ tọa độ chuột từ WM_MOUSEMOVE quy đổi trực tiếp theo kích thước client hiện hành giúp hit-test không bị lệch sau khi đổi size."
        )

    if tune.extra_level >= 6:
        b.h1("5.18. Phụ lục Đặc tả F: Kết nối Tiến hóa Từ Beta 0.5.0 sang Beta 0.6.0")
        b.p(
            "Sau khi thiết lập thành công quy mô 100 màn chơi và phe Ma cà rồng tại Beta 0.5.0, hai nhiệm vụ cấp bách tiếp theo ở Chương 6 (Beta 0.6.0) là trao quyền "
            "điều khiển trực tiếp Tướng bằng phím WASD (bắt đầu từ Huyền Vũ cải tà quy chính ở 5-1), xóa bỏ hoàn toàn thang trang bị Tier 1–40 gây powercreep, đồng thời "
            "ra mắt 5 cấp Độ khó, 120 Skin Vũ khí có hào quang và Đại điển mở 6 chương Liber Royalis."
        )

    b.end_chapter(5, "Kết thúc Chương 5 — Thẩm định toàn diện Beta 0.5.0 (hợp nhất 0.0.13 – 0.0.14)")
