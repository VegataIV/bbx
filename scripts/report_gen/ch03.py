# -*- coding: utf-8 -*-
"""Chương 3: BETA 0.3.0 (Hợp nhất Beta 0.0.7 – 0.0.9) — Chuyên khảo 24 trang."""


def build_chapter_03(b, tune):
    b.start_chapter(
        3,
        "CHƯƠNG 3  |  HỢP NHẤT BETA 0.0.7 – 0.0.9",
        "BETA 0.3.0 — ĐÔ THỊ MỞ RỘNG, ĐỘNG CƠ WAVE PVZ & BẢN GIAO HƯỞNG ÂM THANH TRUNG CỔ",
        "Làm sạch văn bản ANSI UIRenderer, Bản đồ Chiến dịch MTD3, Đại đô thị 50+ nhà Tudor, Hợp đồng Hỗ trợ & Minigame Unlocks, Realm 2-X, Động cơ 10 Wave PvZ ngưỡng 70% và Nhạc nền 16-bit PCM Trung cổ tự tổng hợp.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.3.0 (HỢP NHẤT BETA 0.0.7, 0.0.8 & 0.0.9)",
        [
            "• Chủ quyền Bản sắc Nghệ thuật (100% Original Audio & Aesthetic): Gỡ bỏ hoàn toàn các tệp MP3 và banner chữ nhấp nháy kiểu PopCap; thay thế bằng 2 bản giao hưởng WAV 16-bit tự tổng hợp (*The King's Hearth* và *March of the Iron Crusaders*) kèm kèn đồng báo hiệu Flag Wave.",
            "• Đại Đô thị Hậu phương & Bản đồ Lãnh thổ (MTD3): Mở rộng thành phố phía Tây lên 620x560u với 50+ ngôi nhà Tudor; chuẩn hóa thanh tiêu đề Bản đồ Chiến dịch, vòng sáng Frontier Stage và cổng chuyển tiếp Act II Realm 2-X.",
            "• Cấu trúc Sóng Quân Rời rạc & Hợp đồng Quân sự: Triển khai 10 Wave mỗi màn theo ngưỡng dọn 70%, Stage 2-1 Awakening Swarm 22 quái, khóa 4 Support bằng Hợp đồng CR và 2 Support độc quyền qua Minigame.",
        ],
        theme="emerald",
    )

    b.h1("3.1. Bộ lọc Làm sạch Ký tự UIRenderer & Đại tu Bố cục Tiêu đề Chiến dịch (Beta 0.0.7)")
    b.p(
        "Ở giai đoạn đầu khi đưa các ký hiệu trang trí UTF-8 như thanh kiếm chéo '⚔' hay dấu gạch ngang dài '—' vào chuỗi giao diện, hàm wglUseFontBitmapsA của Win32/OpenGL "
        "do chỉ dựng bitmap cho bảng mã ANSI 32..126 đã hiển thị các chuỗi byte đa tầng thành ký tự rác kiểu '::4'. Beta 0.3.0 khắc phục tận gốc hiện tượng này bằng "
        "hàm tĩnh UIRenderer::sanitizeAscii(input) trong UI.hpp: quét từng byte đầu vào, quy đổi chính xác các tổ hợp UTF-8 phổ biến (em-dash E2 80 94 thành '-', "
        "ký hiệu độ C2 B0 thành ' deg', dấu cộng trừ C2 B1 thành '+/-', mũi tên lên/xuống thành '^'/'v') và loại bỏ an toàn mọi byte ngoài phạm vi hiển thị."
    )
    b.p(
        "Cùng lúc đó, thanh tiêu đề của Bản đồ Chiến dịch (CampaignMap.hpp) được tính toán lại tọa độ đối xứng theo công thức toán học chuẩn: dòng chữ 'REALM CAMPAIGN MAP' "
        "căn giữa tuyệt đối nhờ hàm UIRenderer::drawStringCentered, nút '< MAIN MENU' neo bên trái còn cụm 'ROYAL MINIGAMES' và 'ENDLESS SURVIVAL' gom gọn bên phải. "
        "Các biểu ngữ tên màn chơi (stage nodes) được nới rộng từ 120px lên 136px, giúp toàn bộ danh hiệu dài như 'VANGUARD MUSTER', 'IRON VEIN OUTPOST' hay "
        "'SANCTUARY OF LIGHT' hiển thị trọn vẹn không bị cắt cụt bằng dấu ba chấm."
    )
    b.code_block(
        "Bộ lọc Chuẩn hóa Chuỗi UTF-8 sang ANSI An toàn (UI.hpp — Beta 0.0.7)",
        [
            "static std::string sanitizeAscii(const std::string& input) {",
            "    std::string out; out.reserve(input.size());",
            "    for (size_t i = 0; i < input.size(); ) {",
            "        unsigned char c = (unsigned char)input[i];",
            "        if (c == 0xE2 && i + 2 < input.size()) {",
            "            if ((unsigned char)input[i+1]==0x80 && (unsigned char)input[i+2]==0x94) { out += '-'; i += 3; continue; }",
            "            if ((unsigned char)input[i+1]==0x9A && (unsigned char)input[i+2]==0x94) { i += 3; continue; }",
            "        }",
            "        if ((c >= 32 && c <= 126) || c == '\\n') out += (char)c;",
            "        i++;",
            "    }",
            "    return out;",
            "}",
        ],
    )

    b.h1("3.2. Bản đồ Tiến trình Chiến dịch Tương tác & Định dạng Lưu MTD3")
    b.p(
        "Beta 0.0.7 chuyển hóa Bản đồ Chiến dịch từ danh sách màn mở sẵn sang hệ thống chinh phục lãnh thổ theo trình tự (Progressive Territory Unlocks). "
        "Người chơi khởi đầu chỉ mở khóa Stage 1-1; các màn kế tiếp hiển thị ở trạng thái bị khóa với đĩa huy hiệu sắt tối màu, nhãn [LOCKED], đường hành quân nét đứt "
        "và thông báo hướng dẫn nếu nhấp chọn. Trong khi đó, màn tiên phong hiện tại (Frontier Stage) phát sáng một vòng hào quang xung vàng rực rỡ thu hút mọi sự chú ý."
    )
    b.p(
        "Toàn bộ trạng thái maxUnlockedStage được tuần tự hóa vào sổ cái medieval_save.dat dưới mã định danh phiên bản mới MTD3 (0x4D544433), đi kèm hàm kẹp giới hạn "
        "std::clamp(maxUnlockedStage, 0, TOTAL_CAMPAIGN_STAGES - 1) khi đọc tệp để ngăn lỗi tràn mảng nếu tệp lưu bị sửa sai cấu trúc."
    )

    b.h1("3.3. Đại Đô thị Trung cổ 620x560 & Hệ Thực vật Hành lang Mặt trận")
    b.p(
        "Để xóa sạch mảng trống hậu cảnh phía Tây thành trì, khu vực đô thị được mở rộng gấp đôi kích thước lên nền đá lát rộng 620x560 đơn vị (trải dài từ X = -340 "
        "tới X = -920 và Z = -270 tới +270), bao bọc bởi tường thành chu vi Bắc–Nam–Tây với 9 tháp canh tròn chóp nón đá phiến và Cổng Thành Tây đồ sộ (Grand Western Barbican Gate). "
        "Bên trong tường bao quy tụ hơn 50 ngôi nhà Tudor nửa gỗ mái ngói rực rỡ chia thành 3 khu phố: Khu Cổng Đông, Khu Tu viện & Chợ Trung tâm và Khu Quý tộc Thành Tây."
    )
    b.p(
        "Thiên nhiên cũng được đầu tư chi tiết dọc hành lang tiến quân phía Đông: hai rặng rừng thông và cây sồi tán rộng dày đặc chạy dọc cánh Bắc (Z = -190..-240) "
        "và cánh Nam (Z = +190..+240), xen kẽ các cụm cây ven đường tỏa bóng mát tại Z = ±105 giữa cổng thành và cổng dịch chuyển quái. Bố cục này vừa mang lại chiều sâu "
        "cảnh quan xanh tươi vừa đảm bảo lối đi thông thoáng không che mất vị trí thả quân của người chơi."
    )

    b.table(
        ["Phân khu Cảnh quan 3D (Beta 0.0.7)", "Tọa độ Không gian", "Cấu kiện Kiến trúc / Thực vật", "Vai trò Thị giác & Tối ưu"],
        [
            ["Thành Nội Tây (Grand Metropolis)", "X: -340..-920 | Z: -270..+270", "50+ nhà Tudor 3 kiểu, cửa sổ sáng đèn, ống khói", "Tạo chiều sâu hậu phương hoàng gia sầm uất"],
            ["Chu vi Tường Tây & 9 Tháp canh", "Rìa ngoài Đô thị Tây", "Tường đá, 9 chòi canh chóp đá phiến, Cổng Barbican", "Khép kín không gian thành trì, che đường chân trời Tây"],
            ["Vườn Nội thành & Tu viện", "Sân Nhà thờ, Cung điện, Cối xay", "Cây sồi tán rộng, thông trang trí, hàng rào xanh", "Mềm hóa các khối kiến trúc đá và gỗ cứng"],
            ["Rừng Hành lang Bắc & Nam", "Z: -190..-240 & +190..+240", "Dải cây thông Trung cổ + cây bụi dày đặc liên tục", "Đóng khung hai bên đường hành quân Undead"],
            ["Hàng cây Ven đường Giao tranh", "Z = ±105 dọc đường chính", "Cụm cây rải thưa dọc trục tiến quân", "Tạo tỷ lệ đo khoảng cách trực quan trên mặt đất"],
        ],
        [4.0, 3.6, 5.0, 4.2],
    )

    b.h1("3.4. Hợp đồng Hỗ trợ Quân sự & Phần thưởng Độc quyền Minigame (Beta 0.0.8)")
    b.p(
        "Trong Beta 0.2.0, toàn bộ 10 quân Hỗ trợ xuất hiện đồng loạt gây loãng cảm giác chinh phục. Beta 0.0.8 thiết lập lại cấu trúc kinh tế tiến trình bằng cách khóa 6/10 "
        "đơn vị Support chiến lược theo hai con đường tách biệt tại Royal Armory và Side Minigames: bốn vị trí thánh chức/phòng hộ cao cấp yêu cầu ký Hợp đồng Quân sự "
        "bằng tiền tệ CR (Holy Priest: 450 CR, Shield Smith: 600 CR, Aegis Knight: 850 CR, Divine Chaplain: 1.100 CR) thông qua tab chuyên biệt [SUPPORT CONTRACTS]."
    )
    b.p(
        "Hai chuyên gia còn lại — Grand Alchemist và Royal War Drummer — trở thành phần thưởng danh dự chỉ mở khóa sau khi chiến thắng hai trò chơi nhỏ tương ứng là "
        "Minigame 1: Rolling Powder Kegs và Minigame 2: Bone Sniper Drill. Trên thanh Battle Deck ở đáy màn hình, các ô bài chưa mở khóa không bị giấu đi gây khó hiểu "
        "mà hiển thị huy hiệu khóa rõ ràng ([SHOP], [MINI 1], [MINI 2]) kèm thông báo hướng dẫn đích danh nơi mở khóa khi người chơi nhấn nhầm."
    )

    b.table(
        ["Đơn vị Support bị Khóa", "Điều kiện Mở khóa (Beta 0.0.8)", "Huy hiệu trên Battle Deck", "Cờ Lưu trữ C++"],
        [
            ["Holy Priest", "Mua Hợp đồng tại Royal Armory: 450 CR", "[SHOP]", "isPriestPurchased"],
            ["Shield Smith", "Mua Hợp đồng tại Royal Armory: 600 CR", "[SHOP]", "isShieldSmithPurchased"],
            ["Aegis Knight", "Mua Hợp đồng tại Royal Armory: 850 CR", "[SHOP]", "isAegisKnightPurchased"],
            ["Divine Chaplain", "Mua Hợp đồng tại Royal Armory: 1.100 CR", "[SHOP]", "isChaplainPurchased"],
            ["Grand Alchemist", "Vượt qua Minigame 1 (Rolling Powder Kegs)", "[MINI 1]", "isAlchemistUnlocked"],
            ["Royal War Drummer", "Vượt qua Minigame 2 (Bone Sniper Drill)", "[MINI 2]", "isWarDrummerUnlocked"],
        ],
        [3.6, 5.2, 3.2, 4.8],
    )

    b.h1("3.5. Chuyển giao Act II (Realm 2-X) & Luật Thức tỉnh Stage 2-1")
    b.p(
        "Hoàn thành màn trùm Overlord Malakor tại Stage 1-10 mở ra bước ngoặt cốt truyện đầu tiên: màn hình chiến thắng xuất hiện nút hành động độc quyền "
        "[PROCEED TO REALM 2-X (THE SHADOW REALM) ->], đưa chỉ huy bước thẳng sang Act II (Stages 2-1 đến 2-10) với địa hình tối tăm hơn và đội hình quái hoàn toàn mới. "
        "Ngay tại màn mở màn Stage 2-1, luật chơi 'Awakening Rule' phá vỡ thói quen an toàn đầu trận của người chơi: thay vì đợi tới giữa hoặc cuối trận, "
        "Flag Wave đầu tiên nổ ra ngay ở Wave 1 tung ra một đại đội 22 xác sống bọc giáp hạng nặng ồ ạt tiến công, trong khi các đợt 2–9 sau đó chỉ đi theo tiểu đội nhỏ 4 quân."
    )

    b.h1("3.6. Động cơ Wave Rời rạc Kiểu PvZ, Ngưỡng 70% & Thanh Tiến độ Cờ Phất")
    b.p(
        "Điểm nâng cấp cốt lõi về nhịp điệu trong GameManager.hpp tại Beta 0.3.0 là chuyển từ dòng sinh quái liên tục sang Động cơ 10 Wave Rời rạc (Discrete Wave Engine). "
        "Mỗi màn đấu được phân tách thành 10 đợt rõ ràng; hệ thống theo dõi tỷ lệ tiêu diệt waveKilledUndead / waveTotalUndead và chỉ cần đạt ngưỡng 70% quái trong đợt "
        "bị hạ gục, đồng hồ đếm ngược 5.0 giây (break delay) tự động kích hoạt để chuẩn bị cho đợt tiếp theo, tạo khoảng trống quý giá cho thợ mỏ kịp về thành nộp vàng."
    )
    b.p(
        "Trên đỉnh HUD, Thanh Tiến độ kiểu PvZ chạy từ phải sang trái với biểu tượng Lâu đài bên trái, Hầm mộ nghĩa địa bên phải và đầu lâu trượt theo tỷ lệ phần trăm. "
        "Các màn 1-1 đến 1-4 cắm 1 Cờ tại Wave 10, còn từ Stage 1-5 đến 2-10 cắm đủ 2 Cờ tại Wave 5 và Wave 10. Ở thời điểm Beta 0.0.8, mỗi đợt cờ lớn còn đi kèm "
        "biểu ngữ đỏ nhấp nháy dòng chữ 'A HUGE WAVE OF UNDEAD IS APPROACHING!', nhưng chi tiết vay mượn phong cách hoạt hình này ngay lập tức được đánh giá lại ở Beta 0.0.9."
    )

    b.h1("3.7. Cuộc Cách mạng Bản sắc: Tẩy sạch PopCap & Bản Giao hưởng Trung cổ (Beta 0.0.9)")
    b.p(
        "Beta 0.0.9 tạo nên bản sắc âm thanh và thị giác thuần khiết cho Human vs Undead khi thực hiện hai quyết định táo bạo: thứ nhất, loại bỏ toàn bộ biểu ngữ văn bản "
        "hoạt hình kiểu PopCap trên màn hình, thay bằng dấu hiệu quân sự đúng chất Dark Fantasy Trung cổ — tiếng kèn tù và chiến trận (SoundSynthesizer::playWarHorn), "
        "cờ đỏ phất phới rung trên thanh tiến độ và chuyển động dồn dập của đại quân Undead phía chân trời."
    )
    b.p(
        "Thứ hai, gỡ bỏ hoàn toàn 5 tệp nhạc MP3 lấy từ Plants vs Zombies (chooseyourseeds.mp3, day.mp3, crazydave.mp3, loonboon.mp3, battle_music.mp3) để nhường chỗ cho "
        "hai bản phối giao hưởng 16-bit PCM hoàn toàn mới được tổng hợp bởi chính engine âm thanh trong src_cpp/Audio.hpp:"
    )
    b.bullet(
        "Track 1: 'The King's Hearth' (medieval_menu.wav — Menu, Bản đồ, Armory, Casino & Codex)",
        "Sáng tác trên điệu thức D Dorian trang trọng cổ kính: sử dụng hợp âm rải đàn Lute/Gittern Trung cổ, giai điệu ballad sáo gỗ Recorder, bè trầm đàn Organ Cathedral "
        "Bourdon (nốt nền D2 + A2 ngân vang) và nhịp trống tabor cung đình nhẹ nhàng.",
    )
    b.bullet(
        "Track 2: 'March of the Iron Crusaders' (medieval_battle.wav — Chiến trường & Minigame)",
        "Sáng tác ở giọng Rê thứ (D Minor) mang khí thế hành quân thiết giáp: kết hợp trống trận Thập tự chinh nặng nề, hồi timpani quân hành, chuỗi âm trầm cello/viol "
        "chạy nốt móc kép 16th-note dồn dập, tiếng búa nện đe sắt và hồi kèn đồng uy lực.",
    )
    b.bullet(
        "Bộ Tổng hợp Âm thanh Dự phòng Tự động (Self-Contained Audio Synthesizer)",
        "SoundSynthesizer trong Audio.hpp tích hợp sẵn mã sinh sóng WAV PCM ngay trên bộ nhớ nếu các tệp .wav bên ngoài vô tình bị xóa hoặc thất lạc khỏi thư mục game, "
        "bảo đảm trò chơi không bao giờ bị câm lặng trên máy người dùng.",
    )

    b.table(
        ["Tệp / Thành phần Âm thanh", "Nhạc cụ & Điệu thức Phối khí", "Định dạng Kỹ thuật", "Trạng thái Dự phòng (Fallback)"],
        [
            ["medieval_menu.wav (The King's Hearth)", "Lute/Gittern, Recorder Flute, Bourdon Organ (D2+A2), Tabor", "16-bit PCM WAV (D Dorian)", "Tự tổng hợp lại file nếu thiếu trên đĩa"],
            ["medieval_battle.wav (Iron Crusaders)", "Crusader Drums, Timpani, 16th-note Cello/Viol, Iron Anvil, Brass", "16-bit PCM WAV (D Minor)", "Tự tổng hợp lại file nếu thiếu trên đĩa"],
            ["SoundSynthesizer::playWarHorn", "Sóng tổng hợp cộng hưởng kèn đồng tần số trầm", "Tổng hợp trực tiếp PCM", "Kích hoạt ở mỗi Flag Wave thay banner chữ"],
            ["Legacy MP3 (chooseyourseeds..mp3)", "Toàn bộ nhạc PopCap PvZ cũ", "ĐÃ XÓA HOÀN TOÀN", "Tách bạch 100% quyền sở hữu trí tuệ (IP)"],
        ],
        [4.2, 5.6, 3.2, 3.8],
    )

    b.h1("3.8. Phân tích Hiệu năng Đô thị Mở rộng & Phát sinh Lỗi Khóa chết Đàn (Deadlock)")
    b.p(
        "Phân tích kỹ thuật sau khi tích hợp 50+ nhà Tudor, 9 tháp canh và đại đội Stage 2-1 (22 Armored Undead ở Wave 1) phơi bày hai hệ quả quan trọng trên đường ống "
        "CPU/GPU: về mặt đồ họa, lượng hình khối hộp và mái ngói trong Thành Nội Tây tăng vọt khiến chi phí gửi lệnh Immediate Mode glVertex3f tăng đáng kể; về mặt hành vi, "
        "khi quân phòng thủ tiến ra gặp đội hình 22 Undead áo giáp dày đặc ở lối hẹp, tổng vector đẩy kỵ nhau của Boids cân bằng đúng bằng vận tốc hành quân hướng Đông."
    )
    b.p(
        "Hệ quả của sự cân bằng lực giả tĩnh này là hiện tượng 'Unit March Deadlock' (lính kẹt đứng im hoặc dậm chân tại chỗ ngay gần vạch triển khai, không chịu áp sát "
        "của đợt tiến hóa tiếp theo: Chương 4 (Beta 0.4.0) sẽ đại tu khớp xương 3D, ánh sáng PBR và hai cổng Bắc–Nam."
    )
    b.p(
        "Ghi nhận: Trước khi bước sang kết cấu kiểm thử FMEA/QA, các mục 3.7B đến 3.7M dưới đây đi sâu giải phẫu kiến trúc âm học PCM, quy hoạch Đô thị Tây, "
        "bản đồ MTD3, bộ lọc sanitizeAscii, 10-Wave PvZ và sự cố nghẽn Boids Unit March Deadlock của Beta 0.3.0."
    )

    b.h1("3.7B. Phân tích Quy hoạch Đô thị Thành Nội Tây (620x560, X = -340..-920) & 50+ Công trình")
    b.p(
        "Ở Beta 0.1.0 và 0.2.0, khu vực phía Tây bức tường thành chỉ là một khoảng đất đơn sơ với vài khối kiến trúc minh họa. Beta 0.3.0 biến toàn bộ hậu phương "
        "thành một Đại Đô thị Trung cổ thực thụ trải rộng trên diện tích 620x560 tọa độ (từ mặt trong thành X = -340 kéo dài về phía Tây tới X = -920), "
        "chia thành ba quận chức năng rõ ràng với hơn 50 ngôi nhà khung gỗ vữa Tudor nhiều tầng, Cung điện Hoàng gia (Palace Keep), Đại Thánh đường mái nhọn (Cathedral), "
        "Cối xay gió (Windmill), Khu Chợ trung tâm (Market), Vườn đài phun nước và hệ thống 9 tháp canh vành đai."
    )
    b.table(
        ["Phân khu Thành Nội Tây", "Tọa độ & Quy mô Kiến trúc", "Các Công trình Đại diện", "Vai trò Thị giác & Gameplay"],
        [
            ["Quận Hoàng gia (Royal Core)", "X = -760..-920, Z = -120..+120", "Palace Keep cao tầng, Đại Thánh đường, Tháp Chuông", "Tạo đường chân trời (skyline) uy nghiêm phía hậu cảnh"],
            ["Quận Thủ công & Chợ (Guilds)", "X = -540..-760, Z = ±220", "Cối xay gió quay cánh, Xưởng rèn, Quán trọ, Sạp chợ", "Thể hiện sức sống kinh tế nuôi dưỡng bộ máy chiến tranh"],
            ["Quận Dân cư & Vườn (Housing)", "X = -380..-600 (30+ Nhà Tudor)", "Nhà mái ngói đất nung 2–3 tầng, Đài phun nước", "Tạo bối cảnh cần bảo vệ — mất thành là sụp đổ đô thị"],
            ["Vành đai 9 Tháp Canh & Rừng", "X = -340..-920, biên Z = ±280", "9 Tháp đá + Dải rừng rậm hai cánh Bắc/Nam", "Khung viền tự nhiên khóa tầm nhìn ra ngoài mặt đất"],
        ],
        [4.0, 4.0, 4.8, 4.0],
    )
    b.p(
        "Điểm tinh tế trong thiết kế cảnh quan của Models.hpp là sự lặp có biến thể (procedural variation): chiều cao mái ngói, góc xoay nhẹ của từng ống khói, "
        "tỷ lệ cửa sổ vàng ấm ban đêm (colWarmWindow) và màu vữa tường giúp hơn 50 căn nhà không tạo cảm giác nhân bản đơn điệu như bàn cờ, mặc dù vẫn dựa trên "
        "khối hộp cơ bản (drawBox)."
    )

    b.h1("3.7C. Kiến trúc Bản đồ Chiến dịch Tiến độ (CampaignMap.hpp) & Lưu trữ Nhị phân MTD3")
    b.p(
        "Trước khi có hệ thống CampaignMap mở khóa tuần tự, người chơi có thể nhảy vào bất kỳ màn nào mà không có cảm giác chinh phục lãnh thổ. Beta 0.3.0 khắc phục "
        "hoàn toàn điểm yếu này bằng sơ đồ nút liên kết lãnh thổ (Frontier Territory Progression): màn mở khóa mới nhất luôn phát sáng hào quang vàng rực (Golden Frontier Beacon), "
        "các màn đã hoàn thành mang dấu ấn chiến thắng rõ nét, trong khi các ải chưa tới bị khóa chặt bằng đĩa sắt [LOCKED]."
    )
    b.code_block(
        "Cấu trúc Chuỗi Nâng cấp Tương thích Ngược MTD3 (UpgradeManager.hpp)",
        [
            "// Header Save Binary Evolution:",
            "// Legacy Beta 0.1/0.2: Magic + CR + Wall Upgrades",
            "// Beta 0.3.0 (MTD3 - 0x4D544433): Bổ sung int maxUnlockedStage + Support Contracts",
            "if (magic == 0x4D544433) {",
            "    fread(&maxUnlockedStage, sizeof(int), 1, fp);",
            "    fread(supportContractsMask, sizeof(uint32_t), 1, fp);",
            "} else {",
            "    maxUnlockedStage = 0; // Khởi đầu tại Stage 1-1 cho người chơi mới hoặc file cũ",
            "}",
        ],
    )
    b.p(
        "Song song với bản đồ, hệ thống tiêu đề trên CampaignMap được tính toán căn giữa bằng hàm đo chính xác bề rộng chuỗi getStringWidth(), triệt tiêu hoàn toàn "
        "tình trạng chữ tiêu đề dài chạm vào hai nút điều hướng góc trên bên trái/phải khi đổi qua lại các tỷ lệ khung hình."
    )

    b.h1("3.7D. Bộ Lọc An Toàn Văn bản UIRenderer::sanitizeAscii & Giới hạn Phông chữ WGL")
    b.p(
        "Một lỗi hiển thị gây khó chịu trong các bản beta 0.1–0.2 là sự xuất hiện của các chuỗi rác kiểu '::4' hay ô vuông khi mã nguồn hoặc bảng dữ liệu lỡ chứa "
        "ký tự đa byte UTF-8 như dấu gạch ngang dài ('—'), ký hiệu độ ('°'), mũi tên hay biểu tượng thanh kiếm ('⚔'). Nguyên nhân gốc nằm ở hàm tạo phông "
        "wglUseFontBitmapsA(..., 32, 96, ...) của Windows OpenGL chỉ hỗ trợ 96 ký tự ASCII in được (từ mã 32 đến 126)."
    )
    b.table(
        ["Ký tự Đầu vào (UTF-8)", "Kết quả Trước sanitizeAscii", "Chuyển đổi Qua sanitizeAscii", "Lý do Kỹ thuật OpenGL WGL"],
        [
            ["Dấu gạch ngang dài '—' (E2 80 94)", "3 byte rác ký tự Latin mở rộng", "Ký tự ASCII '-' chuẩn", "Giữ mạch văn Patch Notes và Tooltip mượt"],
            ["Ký hiệu độ '°' (C2 B0)", "In hai ký tự lạ trước số góc", "Chuỗi ' deg' rõ nghĩa", "Hiển thị chính xác thông số góc quay trong Workshop"],
            ["Biểu tượng '⚔' / Bullet Unicode", "Ký tự rỗng hoặc ô vuông '::'", "'*' hoặc '-' hoặc bỏ an toàn", "Không làm sai lệch phép đo getStringWidth()"],
            ["Chuỗi Tiếng Việt có dấu UTF-8", "Biến dạng hoặc mất ký tự", "Bị loại byte > 127 (Hạn chế Chương 11)", "Ràng buộc ANSI_CHARSET buộc 100% UI dùng Tiếng Anh"],
        ],
        [4.2, 4.0, 4.0, 4.6],
    )

    b.h1("3.7E. Chủ quyền Âm thanh & Tổng hợp Nhạc nền PCM Trung cổ Thuần C++ (Audio.hpp)")
    b.p(
        "Beta 0.3.0 (cụ thể từ mốc Beta 0.0.9) thực hiện cuộc thanh lọc thẩm mỹ quan trọng nhất nửa đầu dự án: gỡ bỏ hoàn toàn 5 tệp MP3 ngoài mượn tạm từ Plants vs. Zombies "
        "cũng như mọi biểu ngữ phong cách hoạt hình PvZ, thay thế bằng hai bản nhạc nền 16-bit Signed PCM WAV tự tổng hợp hoàn toàn bằng thuật toán sóng toán học ngay trong Audio.hpp."
    )
    b.bullet(
        "Tác phẩm 1 — The King's Hearth (Nhạc Sảnh chính Menu)",
        "Sáng tác trên điệu thức D Dorian cổ điển, mô phỏng hợp âm rải đàn Lute, sáo Recorder flute ngân nhẹ và âm nền trầm ấm Organ Bourdon (dài ~52 giây lặp mượt).",
    )
    b.bullet(
        "Tác phẩm 2 — March of the Iron Crusaders (Nhạc Chiến trường)",
        "Chuyển sang điệu thức Rê thứ (D Minor) dồn dập với trống hành quân Crusader Drums, trống định âm Timpani, nét chạy 16th-note Cello ostinato, tiếng đe rèn sắt Iron Anvil và bộ kèn đồng Brass.",
    )
    b.bullet(
        "Hiệu ứng Kèn trận playWarHorn()",
        "Mỗi khi bước vào Wave có cờ phất lớn hoặc Boss xuất hiện, động cơ âm thanh phát chuỗi hợp âm kèn đồng (Brass fifth/octave chord) báo hiệu thời khắc tổng công kích.",
    )
    b.p(
        "Ưu điểm lớn của phương pháp 'Procedural WAV Synthesis' trong Audio.hpp là trò chơi hoàn toàn tự sinh lại tệp nhạc (.wav) nếu bị xóa hoặc thiếu trong thư mục chạy, "
        "không bao giờ gặp lỗi bản quyền âm thanh bên thứ ba và giữ dung lượng phân phối ở mức cực nhỏ."
    )

    b.h1("3.7F. Cơ cấu Kinh tế Royal Armory: Hợp đồng Hỗ trợ & Mở khóa Qua Minigame")
    b.p(
        "Nhằm gắn kết các chế độ chơi phụ với sức mạnh đội hình chính, Beta 0.3.0 tách nhóm Support thành hai kênh mở khóa song song: 4 Hợp đồng Hỗ trợ mua bằng CR "
        "trong Royal Armory (Priest 450 CR, ShieldSmith 600 CR, AegisKnight 850 CR, Chaplain 1.100 CR) và 2 Chiến binh Hỗ trợ độc quyền chỉ mở được khi thắng hai bài tập "
        "Minigame (Alchemist từ Explosive Kegs Roll; WarDrummer từ Bone Sniper Drill)."
    )
    b.p(
        "Trên thanh Bottom Deck, các thẻ bài chưa đủ điều kiện không bị giấu mất mà hiển thị trực quan nhãn khóa [SHOP], [MINI 1] hoặc [MINI 2] phủ lớp kính tối màu. "
        "Thiết kế minh bạch này đóng vai trò như một bảng hướng dẫn ngầm (diegetic progression signpost), thúc đẩy người chơi tò mò khám phá phần Minigames và Royal Armory."
    )

    b.h1("3.7G. Động cơ Nhịp Sóng 10-Wave PvZ & Đột phá Realm 2-X (Stage 2-1 Awakening)")
    b.p(
        "Để chấm dứt tình trạng quái tràn ra liên tục một màu khiến trận đấu thiếu cao trào, GameManager.hpp chuyển hóa mô hình sinh quái Campaign sang Cấu trúc 10 Đợt "
        "rời rạc (10-Wave Discrete Pacing Engine) lấy cảm hứng từ cấu trúc cờ của dòng game thủ thành kinh điển:"
    )
    b.table(
        ["Cơ chế Đợt Sóng (Wave Engine)", "Thông số Định lượng", "Điều kiện Kích hoạt Chuyển Đợt", "Ý nghĩa Nhịp điệu Trận đấu"],
        [
            ["Tổng Số Đợt Chuẩn", "10 Waves (Act I & II ban đầu)", "Tăng tuyến tính mật độ theo số thứ tự Wave", "Tạo đường cong độ khó hình răng cưa có điểm nghỉ"],
            ["Ngưỡng Kết thúc Sớm Wave", "70% lượng quái trong Wave bị hạ", "Mở bộ đếm ngược 5.0 giây ngay lập tức", "Tránh chờ đợi vô ích 1–2 con zombie bị kẹt xa"],
            ["Khoảng Nghỉ Giữa Sóng", "5.0 giây Wave Intermission", "Duy trì Miner đào vàng + Tường nạp đạn", "Cho phép người chơi tính toán thẻ bài tiếp theo"],
            ["Sóng Cờ Phất (Flag Waves)", "1 Cờ (1-1..1-4) / 2 Cờ (1-5..2-10)", "Kèn War Horn + Banner đỏ + Đợt đông gấp đôi", "Tạo đỉnh căng thẳng chiến thuật giữa và cuối màn"],
            ["Stage 2-1 Opening Swarm", "Wave 1 = 22 Armored Undead", "Xuất quân ồ ạt ngay sau khi qua 1-10 Malakor", "Khẳng định ngưỡng khó tăng vọt của Shadow Realm"],
        ],
        [4.0, 3.8, 4.6, 4.4],
    )

    b.h1("3.7H. Giải phẫu Sự cố 'Unit March Deadlock' & Dẫn chứng Thiết kế Sang Beta 0.4.0")
    b.p(
        "Khi đưa đội hình đông đảo đối đầu với bầy 22 Armored Undead ở Stage 2-1 trên bản đồ Act 2 đời đầu chỉ có một cửa thành và hành lang di chuyển hẹp, quá trình "
        "chạy thử nghiệm thực tế ghi nhận lỗi nghẽn nghiêm trọng: khi 10–15 Knight chạm mặt hàng ngũ xương dày đặc ở cửa ngõ, lực đẩy tách đàn Boids từ các đồng minh phía sau "
        "và phía hai bên cộng hưởng đúng bằng chiều ngược lại của vận tốc tiến quân."
    )
    b.code_block(
        "Mô tả Hiện tượng Triệt tiêu Vector Hành quân (Unit March Deadlock tại Beta 0.3.0)",
        [
            "// Tổng lực tác động lên đơn vị ở giữa hành lang hẹp:",
            "Vec3 desiredVel  = normalize(targetPos - unit->pos) * unit->moveSpeed; // Hướng +X",
            "Vec3 boidPushVel = computeBoidSeparation(unit, peers);                 // Hướng -X & ±Z từ đồng đội trước/sau",
            "Vec3 netStep     = (desiredVel + boidPushVel) * dt;",
            "// Khi |boidPushVel.x| == |desiredVel.x| và chưa lọt vào tầm meleeRange:",
            "// netStep.x ~ 0.0f -> Lính vung chân chạy tại chỗ (dậm chân deadlock) mãi mãi!",
        ],
    )
    b.p(
        "Sự cố này chứng minh rằng thuật toán tách đàn Boids thuần túy không có bộ giám sát chuyển vị (displacement monitor) và bán kính aggro break rộng sẽ sụp đổ "
        "khi mật độ thực thể trên một đơn vị diện tích vượt ngưỡng tới hạn — trở thành nguyên nhân trực tiếp khai sinh De-Stuck Engine 0.7s và Sân chơi 2 Cổng ở Beta 0.4.0."
    )

    b.h1("3.8B. Giải phẫu Bộ Tổng hợp Sóng Âm Audio.hpp — PCM 16-bit Không Phụ thuộc File Ngoài")
    b.p(
        "Trước Beta 0.3.0, trò chơi phải gánh một khuyết điểm lớn về mặt bản sắc nghệ thuật: sử dụng các tệp nhạc MP3 mượn từ thương hiệu Plants vs. Zombies cùng biểu ngữ "
        "phong cách hoạt hình hiện đại, tạo sự khập khiễng nghiêm trọng với mô hình hiệp sĩ, thành trì đá và cối xay gió thời Trung cổ. Với Beta 0.0.9, Audio.hpp thực hiện "
        "cuộc cách mạng tự chủ 100%: viết bộ tổng hợp âm thanh bằng toán học thuần C++ tạo trực tiếp các tệp sóng PCM RIFF/WAV 16-bit."
    )
    b.code_block(
        "Cấu trúc Tiêu chuẩn Tổng hợp Nhạc nền Trung cổ & Phát Âm Thanh (Audio.hpp)",
        [
            "// Hai bản nhạc gốc tự sinh từ hàm toán học (sin/triangle/pluck envelope + Schroeder reverb):",
            "// 1. medieval_menu.wav   — 'The King's Hearth' (Điệu thức D Dorian: Lute, Recorder, Organ Bourdon)",
            "// 2. medieval_battle.wav — 'March of the Iron Crusaders' (Điệu thức D Minor: Drums, Timpani, 16th Cello, Brass)",
            "struct WavHeader {",
            "    char riff[4] = {'R','I','F','F'}; uint32_t chunkSize;",
            "    char wave[4] = {'W','A','V','E'}; char fmt[4] = {'f','m','t',' '};",
            "    uint32_t subchunk1Size = 16; uint16_t audioFormat = 1; // Linear PCM 16-bit signed",
            "    uint16_t numChannels = 1; uint32_t sampleRate;       // 22050 Hz (BGM) / 44100 Hz (SFX)",
            "};",
        ],
    )
    b.p(
        "Nhờ cơ chế sinh tệp động nếu thiếu (Procedural Synthesis Fallback), ngay cả khi người dùng vô tình xóa toàn bộ thư mục âm thanh bên cạnh HvU.exe, "
        "ứng dụng vẫn tự tái tạo đầy đủ hai bản giao hưởng Trung cổ hoàn chỉnh trong tích tắc lúc khởi động mà không báo lỗi thiếu tài nguyên."
    )

    b.h1("3.8C. Kiến trúc Hình học 50+ Công trình Thành Nội Tây & Tỷ lệ Không gian 620x560")
    b.p(
        "Việc mở rộng hậu phương Tây từ vài căn nhà tượng trưng lên một thành phố khổng lồ 620x560 tọa độ (X = -340..-920) đặt ra yêu cầu cao về bố cục thị giác. "
        "Khu đô thị được quy hoạch theo trục đối xứng mềm dẫn hướng mắt người chơi từ Cung điện Hoàng gia cao nhất ở tận cùng phía Tây (-880) qua Quảng trường Chợ và Đại Thánh đường "
        "tới bức tường thành phòng thủ (-340). Chín tháp canh (9 Watchtowers) dựng dọc chu vi không chỉ tạo cảm giác kiên cố mà còn đóng vai trò mốc định vị khoảng cách "
        "khi người chơi kéo camera lùi về hậu phương."
    )
    b.table(
        ["Nhóm Kiến trúc Thành Nội Tây", "Kỹ thuật Tạo hình OpenGL", "Số lượng / Phân bố", "Chi phí Vẽ & Đặc điểm Mỹ thuật"],
        [
            ["Nhà dân Tudor (3 tầng vữa/gỗ)", "Thân hộp vữa trắng + dầm gỗ sẫm + mái tam giác ngói đỏ", "35–40 căn rải 3 quận", "Đan xen ánh cửa sổ vàng ấm ban đêm"],
            ["Cung điện Keep & Đại Thánh đường", "Đa tháp nối liền + chóp nhọn + cửa sổ vòm gothic", "2 Quần thể Trọng điểm Tây", "Điểm nhấn kiến trúc cao nhất thành phố"],
            ["Cối xay gió & Đài phun nước", "Cánh quạt gỗ quay theo biến globalTime + tia nước", "Cụm 3–4 công trình động", "Tạo chuyển động sống động phía sau chiến tuyến"],
            ["Tháp Canh Vành đai & Rừng hai cánh", "Tháp đá có lỗ châu mai + thân cây nâu tán đa giác", "9 Tháp + Rừng Z = ±280", "Khép kín viền chiến trường, che giới hạn mặt đất"],
        ],
        [4.0, 4.8, 3.6, 4.4],
    )

    b.h1("3.8D. Chi tiết Sơ đồ Mở khóa Chiến dịch MTD3 & Chuỗi Hợp đồng 6 Lính Support")
    b.p(
        "Ở Beta 0.3.0, người chơi cảm nhận rõ tính liên kết giữa ba màn hình lớn: CampaignMap -> Armory/Minigame -> Battlefield. Một bên là bản đồ MTD3 buộc phải thắng "
        "từng ải để tắt ổ khóa sắt [LOCKED] và thắp sáng hào quang Frontier trên ải kế tiếp (cho tới nút [PROCEED TO REALM 2-X ->] sau Stage 1-10 Malakor); bên còn lại "
        "là bảng giá trị CR yêu cầu đầu tư vào Royal Armory (Priest 450, ShieldSmith 600, AegisKnight 850, Chaplain 1.100) hoặc thử thách kỹ năng tay qua 2 bài tập Minigame "
        "để lấy Alchemist và WarDrummer."
    )
    b.table(
        ["Đơn vị Support / Chiến dịch", "Kênh Mở khóa Tại Beta 0.3.0", "Chi phí CR / Điều kiện", "Nhãn Khóa Trên Bottom Deck"],
        [
            ["Priest (Tu sĩ Hồi máu)", "Royal Armory -> Tab Support", "450 CR", "[SHOP] cho tới khi ký Hợp đồng"],
            ["ShieldSmith (Thợ Rèn Khiên)", "Royal Armory -> Tab Support", "600 CR", "[SHOP] cho tới khi ký Hợp đồng"],
            ["AegisKnight (Hiệp sĩ Aegis)", "Royal Armory -> Tab Support", "850 CR", "[SHOP] cho tới khi ký Hợp đồng"],
            ["Chaplain (Tuyên úy Thanh tẩy)", "Royal Armory -> Tab Support", "1.100 CR", "[SHOP] cho tới khi ký Hợp đồng"],
            ["Alchemist (Giả kim Axit)", "Minigame #1: Explosive Kegs Roll", "Thắng bài tập Lăn Thùng", "[MINI 1] hiển thị rõ trên thẻ bị khóa"],
            ["WarDrummer (Cổ động Tốc đánh)", "Minigame #2: Bone Sniper Drill", "Thắng bài tập Bắn Xạ thủ", "[MINI 2] hiển thị rõ trên thẻ bị khóa"],
        ],
        [4.0, 4.0, 3.8, 5.0],
    )

    b.h1("3.8E. Mô phỏng Hành vi Ngưỡng Chuyển Wave 70% & Kịch bản Đợt Mở Màn Stage 2-1")
    b.p(
        "Thuật toán 10-Wave Discrete Pacing Engine trong Beta 0.3.0 được tối ưu để giải quyết bài toán kinh điển của game RTS/TD: 'Con quái đi lạc cuối cùng'. "
        "Trong nhiều game thủ thành cũ, nếu một con quái bị kẹt hoặc đi chậm ở mép rừng, toàn bộ trận đấu phải đóng băng chờ nó chết mới sang Wave tiếp theo. "
        "Bằng cách kiểm tra tỷ lệ tiêu diệtWave >= 70%, hệ thống chủ động bắt đầu đồng hồ đếm ngược 5.0 giây chuyển Wave mới ngay khi đa số đội hình địch đã tan rã."
    )
    b.code_block(
        "Logic Kích hoạt Wave Sớm 70% & Kèn War Horn Cờ Phất (GameManager.hpp)",
        [
            "float clearedRatio = (float)waveKills / (float)std::max(1, waveTotalEnemies);",
            "if (clearedRatio >= 0.70f && !waveIntermissionActive) {",
            "    waveIntermissionActive = true;",
            "    waveIntermissionTimer  = 5.0f; // Nghỉ 5 giây chuẩn bị đội hình",
            "}",
            "if (waveIntermissionTimer <= 0.0f && currentWave < totalWaves) {",
            "    currentWave++;",
            "    if (isFlagWave(currentWave)) audio.playWarHorn(); // Thổi kèn đồng tổng tấn công",
            "    spawnWaveEntities(currentWave);",
            "}",
        ],
    )
    b.p(
        "Riêng ở Stage 2-1 (Màn đầu tiên của Shadow Realm sau khi đánh bại Malakor 1-10), nhà thiết kế cố tình phá vỡ quy luật mở đầu nhẹ nhàng: ngay tại Wave 1, "
        "22 Armored Undead tràn ra cùng lúc nhằm cảnh báo người chơi rằng chiến thuật spam bộ binh cấp thấp của Act I đã không còn đủ sức trước quân đoàn giáp nặng của Act II."
    )

    b.h1("3.8F. Vấn đề Căn lề Văn bản Đa Độ phân giải & Khảo sát Tác động Hiệu suất Đô thị")
    b.p(
        "Cùng với bộ lọc sanitizeAscii bảo vệ chuỗi ký tự, CampaignMap.hpp áp dụng phép đo chiều rộng chuỗi chính xác trước khi vẽ hộp tiêu đề: startX = screenW * 0.5f - textWidth * 0.5f, "
        "giúp nút '< MAIN MENU' và 'ENDLESS SURVIVAL' hai bên luôn có khoảng thở an toàn trên mọi màn hình từ 1024x600 tới 1920x1080. "
        "Tuy nhiên, việc kết xuất thêm hơn 50 ngôi nhà Tudor cùng 9 tháp canh bằng các lời gọi glVertex3f trực tiếp (Immediate Mode) làm tăng đáng kể khối lượng lệnh CPU->GPU mỗi khung hình — "
        "tín hiệu sớm báo trước sự cần thiết của Display List s_unitBoxDL và Frustum Culling mà sau này Beta 0.10.0 hoàn thiện."
    )

    b.h1("3.8G. Tổng hợp Bước Chuyển Chất lượng Từ Beta 0.2.0 Sang Beta 0.3.0")
    b.table(
        ["Chiều Đánh giá Kỹ thuật", "Hiện trạng Tại Beta 0.2.0", "Bước Tiến Đạt Được Ở Beta 0.3.0", "Mục tiêu Dành Cho Beta 0.4.0"],
        [
            ["Âm thanh & Nhạc nền", "Phụ thuộc 5 tệp MP3 ngoài kiểu PvZ", "Tự tổng hợp PCM WAV Trung cổ + Kèn War Horn", "Thêm Audio Mixer chỉnh % độc lập (0.5.0)"],
            ["Thẩm mỹ Hậu phương", "Vài công trình đá cơ bản", "Đô thị 620x560 với 50+ nhà Tudor & 9 tháp", "Mở rộng 2 cổng Act II & sân 880x680"],
            ["Quản trị Tiến độ", "Chưa khóa màn & thiếu Support Contract", "Bản đồ MTD3 + Hào quang Frontier + 4 Armory + 2 Mini", "Sân khấu 3D Story & Bestiary [LOCK]"],
            ["Động học Tiếp cận Địch", "Tách đàn Boids thuần túy", "Phát hiện lỗi Unit March Deadlock ở 22 Armored 2-1", "De-Stuck 0.7s + 22u Arrival + Khớp xương 3D"],
        ],
        [3.6, 3.8, 4.8, 4.6],
    )

    b.h1("3.9. So sánh Đánh giá Trải nghiệm")
    b.table(
        ["Phương diện Hệ thống", "Beta 0.2.0 (Trước đó)", "Beta 0.3.0 (Hợp nhất 0.0.7–0.0.9)", "Cải thiện Định lượng / Định tính"],
        [
            ["Chủ quyền Âm nhạc & Thẩm mỹ", "Dùng 5 file MP3 ngoài + Banner chữ PvZ", "100% nhạc PCM Trung cổ tự tổng hợp + Kèn đồng", "Tạo bản sắc độc bản hoàn toàn"],
            ["Cảnh quan Hậu phương", "Một số tòa nhà cơ bản", "Đô thị 620x560, 50+ nhà, 9 tháp, Rừng 2 cánh", "Tăng quy mô hình học cảnh quan ~4x"],
            ["Truyền tải Văn bản UI", "Lỗi rác UTF-8 ('::4') và cắt cụt chữ Map", "sanitizeAscii() + Căn giữa 136px sắc nét", "Sạch 100% lỗi hiển thị ký tự trên HUD"],
            ["Tiến trình Chiến dịch", "Chưa có khóa lãnh thổ liên hoàn", "Bản đồ MTD3 + Hào quang Frontier + Realm 2-X", "Rõ ràng mục tiêu từng màn 1-1 -> 2-10"],
            ["Nhịp độ Đợt Quái", "Quái ra liên tục khó phân nhịp", "10 Discrete Waves + Ngưỡng 70% + 5s nghỉ", "Thở tốt giữa wave để Miner thu vàng"],
        ],
        [3.8, 3.8, 5.2, 4.0],
    )

    b.h1("3.10. Ma trận Rủi ro FMEA & Phương hướng Xử lý Tiếp theo (Beta 0.3.0)")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi Hiện hữu", "Nguyên nhân Gốc rễ", "RPN", "Phiên bản Khắc phục"],
        [
            ["FMEA-3.01", "Lính dậm chân kẹt cứng gần điểm xuất phát", "Vector Boids triệt tiêu vận tốc tiến ở hành lang hẹp", "264 (Cao)", "Beta 0.4.0 (De-Stuck 0.7s + 2 Cổng Act 2)"],
            ["FMEA-3.02", "Vẫn thiếu bộ chỉnh âm lượng BGM/SFX độc lập", "PlaySoundA chỉ bật/tắt thô, không trượt slider 0–100%", "160 (TB)", "Beta 0.5.0 (Settings Audio Mixer) & 0.7.0 (waveOut)"],
            ["FMEA-3.03", "Immediate Mode vẽ 50+ nhà Tudor tốn draw calls", "Chưa đóng gói Display List cho hộp kiến trúc tĩnh", "180 (TB)", "Beta 0.10.0 (s_unitBoxDL + Frustum Culling)"],
            ["FMEA-3.04", "Bộ lọc sanitizeAscii xóa bỏ toàn bộ dấu Unicode", "Font bitmap wglUseFontBitmapsA dùng ANSI_CHARSET", "144 (TB)", "Ghi nhận hạn chế cố hữu tại Chương 11"],
            ["FMEA-3.05", "Khớp tay/chân bộ binh khi vung vũ khí còn cứng", "Chưa có phân cấp khớp vai->khuỷu & đùi->gối->cổ chân", "168 (TB)", "Beta 0.4.0 (Hierarchical Skeletal Kinematics)"],
        ],
        [2.0, 4.6, 4.4, 1.8, 4.0],
    )

    b.h1("3.11. Bộ Ca Kiểm thử Hồi quy & Xác minh Hành vi (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Điều kiện Thực thi", "Tiêu chí Đạt Chuẩn"],
        [
            ["QA-3.01", "Lọc chuỗi sanitizeAscii()", "Truyền chuỗi chứa '⚔', '—', '°' vào drawString", "Không ra ký tự rác; chuyển sạch về '-', ' deg' và căn giữa"],
            ["QA-3.02", "Căn giữa Header CampaignMap", "Đổi phân giải từ 1024x600 lên 1920x1080", "Tiêu đề nằm chính giữa, không chạm nút trái/phải"],
            ["QA-3.03", "Mở khóa Lãnh thổ MTD3", "Chơi từ 1-1 mới -> thắng 1-1 -> mở lại game", "1-1 mở, 1-2 phát sáng hào quang Frontier, 1-3+ khóa [LOCKED]"],
            ["QA-3.04", "Cảnh quan Đô thị Tây & Rừng", "Kéo camera sang X = -700 và hành lang Z = ±220", "Đủ 50+ nhà Tudor, 9 tháp canh, Cổng Tây và dải rừng hai cánh"],
            ["QA-3.05", "4 Support Contracts CR", "Kiểm tra Royal Armory tab [SUPPORT CONTRACTS]", "Đúng giá Priest 450, ShieldSmith 600, Aegis 850, Chaplain 1100"],
            ["QA-3.06", "2 Minigame Support Unlocks", "Thắng Kegs & Bone Sniper Drill, xem lại Deck", "Nhãn [MINI 1]/[MINI 2] biến mất; Alchemist & Drummer sẵn dùng"],
            ["QA-3.07", "Chuyển tiếp Realm 2-X", "Hạ Overlord Malakor tại Stage 1-10", "Hiện nút [PROCEED TO REALM 2-X ->], chuyển sang Act 2"],
            ["QA-3.08", "Wave Engine Ngưỡng 70%", "Giết 7/10 quái trong Wave 1 và quan sát HUD", "Kích hoạt đếm ngược 5.0s sang Wave 2 mà không đợi kẹt quái lẻ"],
            ["QA-3.09", "Stage 2-1 Awakening Swarm", "Bắt đầu Stage 2-1 ngay sau pha chuẩn bị", "Cờ Wave 1 tung 22 Armored Undead dồn áp lực ngay đầu trận"],
            ["QA-3.10", "Nhạc Nền WAV Tự tổng hợp", "Xóa thử medieval_menu.wav rồi khởi động game", "Audio.hpp tự tổng hợp lại file PCM hợp lệ, phát nhạc mượt mà"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("3.11B. Phân tích Lý thuyết Âm học & Quy trình Tạo Nhạc Sóng Sin/Triangle Trong Audio.hpp")
    b.p(
        "Đi sâu vào tầng tổng hợp âm thanh của Audio.hpp trong Beta 0.3.0, bộ tạo sóng viết sẵn các hàm bao âm lượng ADSR (Attack–Decay–Sustain–Release) riêng biệt cho "
        "từng loại nhạc cụ ảo: tiếng gảy đàn Lute dùng sóng tam giác pha hài bậc lẻ suy giảm mũ exp(-t * decayRate); sáo Recorder dùng sóng sin thuần kết hợp rung nhẹ vibrato 5.5 Hz; "
        "còn trống Timpani và Crusader Drums trộn xung sin trượt tần số (pitch envelope drop từ 140 Hz xuống 52 Hz) cùng nhiễu trắng lọc thông dải (band-pass filtered noise)."
    )
    b.table(
        ["Nhạc cụ Tổng hợp Trong Audio.hpp", "Phương trình Sóng & Bao Âm", "Tần số / Điệu thức Áp dụng", "Vai trò Khí chất Trong Game"],
        [
            ["Medieval Lute (Đàn Lute)", "Sóng Tam giác + Suy giảm mũ exp(-5.2*t)", "D Dorian (Menu: The King's Hearth)", "Tạo giai điệu rải hợp âm cổ kính ấm áp ở Sảnh chính"],
            ["Recorder Flute (Sáo Gỗ)", "Sóng Sin + Vibrato 5.5 Hz ở pha Sustain", "Giọng Rê & quãng 5 cổ điển", "Thổi hơi thở dân gian châu Âu vào bản nhạc sảnh"],
            ["16th-Note Cello Ostinato", "Sóng Răng cưa lọc thông thấp 900 Hz", "D Minor (Battle: Iron Crusaders)", "Giữ nhịp khẩn trương kích thích phản xạ điều quân"],
            ["Crusader Drums & Iron Anvil", "Pitch drop 140->52Hz + Xung kim loại phi hài", "Nhịp hành quân 4/4 dứt khoát", "Khẳng định không khí công thành & rèn binh khí"],
        ],
        [4.0, 4.4, 4.0, 4.4],
    )

    b.h1("3.11C. Thiết kế Ánh sáng Đêm Đô thị & Thuật toán Tán xạ Ngói/Ống khói 50+ Nhà Tudor")
    b.p(
        "Để thành phố hậu phương rộng 620x560 tọa độ (X = -340..-920) không gây nhàm chán khi quan sát liên tục suốt hàng chục giờ chơi, hàm vẽ đô thị trong Models.hpp áp dụng "
        "bộ sinh tất định (deterministic pseudo-random layout) dựa trên chỉ số lô đất: độ cao tầng (2 hay 3 tầng), hướng xoay mái ngói dọc/ngang, vị trí ống khói bốc khói "
        "và mật độ ô cửa sổ sáng đèn vàng ấm colWarmWindow (1.0, 0.85, 0.35). Toàn bộ 3 quận (Hoàng gia, Thủ công/Chợ, Dân cư) cùng 9 tháp canh vành đai hợp thành "
        "bức tường thành thị kiên cố nằm giữa thung lũng rừng thông hai bên sườn Z = ±280."
    )

    b.h1("3.11D. Kiểm chứng Cơ học Chiến dịch 10-Wave & Tính Liên hoàn Với Realm 2-X")
    b.p(
        "Cấu trúc 10 đợt rời rạc kết hợp thanh tiến độ có cờ đỏ (1 Flag ở 1-1..1-4; 2 Flags tại Wave 5 & 10 từ 1-5 trở đi) cộng ngưỡng kết thúc sớm 70% tạo ra vòng lặp tâm lý "
        "rõ rệt cho mỗi ván đấu: Wave 1–4 dùng để xây dựng lực lượng Miner và bộ binh chắn cầu; Wave 5 bùng nổ tiếng kèn War Horn thử thách đội hình giữa trận; Wave 6–9 tích trữ vàng; "
        "và Wave 10 tổng lực quyết định chiến thắng mở nút lãnh thổ vàng trên CampaignMap tiến tới nút [PROCEED TO REALM 2-X ->] sau khi hạ Overlord Malakor."
    )

    b.h1("3.11E. Phân tích Tương thích Ngược Của Tập Tin Save MTD3 & Quản lý Quyền Mở Khóa Support")
    b.p(
        "Mỗi khi trò chơi bước sang một cột mốc mở rộng nội dung, bảo toàn dữ liệu người chơi cũ là nguyên tắc bắt buộc. Định dạng MTD3 (0x4D544433) tại Beta 0.3.0 "
        "bổ sung trường số nguyên int maxUnlockedStage ngay sau quỹ CR và dữ liệu nâng cấp Pháo đài của Beta 0.1–0.2, đi kèm chuỗi bit xác nhận 4 Hợp đồng Hỗ trợ "
        "trong Royal Armory và 2 cờ mở khóa Minigame (Alchemist từ Explosive Kegs Roll, WarDrummer từ Bone Sniper Drill)."
    )
    b.table(
        ["Trường Lưu trữ MTD3", "Kiểu Dữ liệu / Giá trị", "Mục đích Điều khiển Trong Campaign & HUD"],
        [
            ["magicHeader", "uint32_t = 0x4D544433 ('MTD3')", "Nhận diện cấu trúc file save Beta 0.3.0 khi khởi chạy"],
            ["maxUnlockedStage", "int (0 = Stage 1-1 .. 19 = 2-10)", "Điều khiển phát sáng nút Frontier trên CampaignMap & khóa [LOCKED]"],
            ["supportContractMask", "Bitmask 4 hợp đồng Armory (450..1100 CR)", "Tắt nhãn [SHOP] trên Bottom Deck để cho phép gọi quân"],
            ["minigameSupportMask", "Cờ thắng Kegs Roll & Bone Sniper Drill", "Tắt nhãn [MINI 1] / [MINI 2] mở khóa Alchemist và WarDrummer"],
        ],
        [4.0, 4.6, 8.2],
    )

    b.h1("3.11F. Khảo sát Hiện tượng Bão hòa Tài nguyên & Đô thị 3D Immediate Mode Ở Cuối Beta 0.3.0")
    b.p(
        "Việc dựng toàn bộ Đô thị Tây (620x560) với hơn 50 ngôi nhà Tudor mái ngói, Cối xay gió quay cánh, Đại Thánh đường, Cung điện Hoàng gia và 9 tháp canh vành đai "
        "đã mang lại bản sắc Trung cổ rõ nét cho Human vs Undead. Tuy nhiên, phân tích sâu hiệu năng vẽ cho thấy mỗi ngôi nhà nhiều tầng tiêu tốn trung bình 18–30 hình hộp/mái vát "
        "glBegin(GL_QUADS)/glBegin(GL_TRIANGLES) trực tiếp mỗi khung hình — tổng cộng hơn 1.200 hình khối tĩnh bị gửi lại liên tục từ CPU qua bus GPU ở 60 Hz."
    )
    b.p(
        "Kết hợp với cuộc khủng hoảng 'Unit March Deadlock' khi 22 Armored Undead ở Stage 2-1 Wave 1 đụng độ trực diện đội hình Knight trên hành lang đơn hẹp, cuối Beta 0.3.0 "
        "đặt ra hai mệnh lệnh kỹ thuật rõ ràng: (1) Sửa triệt để tìm đường De-Stuck 0.7s + mở hai Cổng Bắc/Nam (Beta 0.4.0); và (2) Đóng gói hình hộp drawBox thành Display List "
        "s_unitBoxDL + Frustum Culling (hoàn tất ở Beta 0.10.0)."
    )

    b.h1("3.11G. Kiểm chứng Đường cong Trải nghiệm 20 Màn (1-1..2-10) Trên Hệ 10-Wave PvZ")
    b.p(
        "Khi chia thành công hai Act I và II thành 20 ải liên kết, mỗi ải 10 Waves với nhịp nghỉ 5.0 giây (kích hoạt ngay khi đạt ngưỡng 70% kill trong Wave), tổng thời lượng "
        "hoàn thành một trận đấu chuẩn được kiểm soát chặt trong khoảng 4 đến 7 phút — vừa đủ để xây dựng kinh tế Miner, trải nghiệm cao trào tiếng kèn War Horn ở Wave 5/10 "
        "mà không gây mệt mỏi kéo dài như chế độ Endless vô tận."
    )
    b.table(
        ["Phân đoạn Chiến dịch (0.3.0)", "Tâm điểm Kịch tính", "Yêu cầu Kỹ năng Tác chiến", "Phần thưởng Chuyển tiếp"],
        [
            ["Stages 1-1 .. 1-4", "1 Flag (Wave 10); Mở Knights, Miners, Barrels", "Quản lý kinh tế quặng & ném thùng dọn cụm xương", "Tích lũy CR mua Priest/ShieldSmith"],
            ["Stage 1-5 .. 1-9", "2 Flags (Wave 5 & 10); Xuất hiện Huyền Vũ", "Chịu đựng áp lực 5 phút & nâng tường Sunfire Lv.10", "Hoàn thiện bộ khung 4 Hợp đồng Support"],
            ["Stage 1-10 (Trùm Act I)", "Overlord Malakor 5 Pha + 999.999 Nova", "Né Nova hoặc dùng Assassin Dodge; dồn DPS Pha 4", "Nút [PROCEED TO REALM 2-X ->]"],
            ["Stage 2-1 .. 2-10", "Wave 1 = 22 Armored Undead; Áp lực cao liên tục", "Chống kẹt đội hình & dùng SkyRider / Alchemist", "Mở đường tới Shadow Realm Lich Vaelgor"],
        ],
        [3.6, 4.4, 4.8, 4.0],
    )

    b.h1("3.11H. Phẫu thuật Giao diện Royal Armory Tab Support & Luồng Gợi ý Thẻ Khóa")
    b.p(
        "Một điểm tinh tế về thiết kế thông tin trong Beta 0.3.0 nằm ở sự liên thông giữa Royal Armory (Menu Nâng cấp ngoài trận) và Bottom Deck (Thanh gọi quân trong trận). "
        "Khi người chơi mở màn chiến dịch Stage 1-1 lần đầu tiên, 6 ô Support nằm dưới thanh Bottom Deck không bị ẩn đi khiến họ lầm tưởng game thiếu nội dung, mà hiển thị "
        "khung tối có dấu ấn rõ ràng: Priest (450 CR), ShieldSmith (600 CR), AegisKnight (850 CR), Chaplain (1.100 CR) mang nhãn [SHOP], còn Alchemist và WarDrummer mang nhãn "
        "[MINI 1] / [MINI 2]. Cơ chế tự giải thích trực quan này rút ngắn thời gian tìm hiểu hệ thống mới xuống gần bằng không."
    )
    b.table(
        ["Nhãn Trực quan Trên Bottom Deck", "Đơn vị Liên kết", "Nguồn Truy cập & Thao tác Mở khóa", "Vai trò Chiến thuật Khi Mở Thành công"],
        [
            ["[SHOP] 450 CR", "Priest", "Royal Armory -> Tab Support Contracts -> Mua bằng CR", "Hồi +45 HP x 3 đồng minh giữ vững chốt cầu"],
            ["[SHOP] 600 CR", "ShieldSmith", "Royal Armory -> Tab Support Contracts -> Mua bằng CR", "Cộng +35 Armor tức thời cho cụm Knight"],
            ["[SHOP] 850 CR", "AegisKnight", "Royal Armory -> Tab Support Contracts -> Mua bằng CR", "Giảm 50% sát thương vào giúp trụ vững trước Stage 2-1"],
            ["[SHOP] 1.100 CR", "Chaplain", "Royal Armory -> Tab Support Contracts -> Mua bằng CR", "Giải Slow/Độc từ Blight Behemoth và quân phép"],
            ["[MINI 1]", "Alchemist", "Main Menu -> Minigames -> Explosive Kegs Roll", "Ném bình axit làm chậm 40% & giảm giáp Armored Undead"],
            ["[MINI 2]", "WarDrummer", "Main Menu -> Minigames -> Bone Sniper Drill", "Tăng +25% ATK & +30% tốc đánh dồn sát thương Wave cờ"],
        ],
        [3.4, 3.0, 5.2, 5.2],
    )

    b.h1("3.11I. Thẩm định Độ Sâu Âm học Của Kèn War Horn & Phân tách Kênh SFX vs BGM")
    b.p(
        "Trong giai đoạn Beta 0.3.0, việc kết hợp hai bản nhạc nền 16-bit PCM WAV tự tổng hợp (*The King's Hearth* D Dorian cho Sảnh chính và *March of the Iron Crusaders* "
        "D Minor cho Chiến trường) cùng tiếng kèn đồng War Horn báo hiệu Wave Cờ (playWarHorn()) đặt nền móng cho thiết kế âm thanh định hướng (spatial/cue audio). Người chơi "
        "không cần nhìn chằm chằm vào thanh tiến độ góc trên vẫn có thể nhận biết chính xác khoảnh khắc Wave 5 hay Wave 10 tổng tấn công vừa nổ ra chỉ bằng tín hiệu thính giác, "
        "kịp thời chuẩn bị Explosive Barrel hoặc tung Pháo thành chặn đánh."
    )

    b.h1("3.11J. Tổng kết Kiểm định Kiến trúc Theo Chuẩn ISO/IEC 25010 Tại Mốc Beta 0.3.0")
    b.p(
        "Đánh giá lại mốc Beta 0.3.0 trên bốn trụ cột chính: (1) Chủ quyền Văn hóa & Thẩm mỹ tăng vọt nhờ loại bỏ toàn bộ tệp MP3 ngoài và dựng Đô thị Tây 50+ nhà; "
        "(2) Tính Nhất quán Chuỗi Văn bản UI đạt 100% ASCII sạch sau sanitizeAscii(); (3) Nhịp điệu Trận đấu cân bằng hơn hẳn nhờ 10-Wave PvZ & ngưỡng kết thúc sớm 70%; "
        "và (4) Nhược điểm hiệu năng Immediate Mode cộng lỗi Unit March Deadlock được ghi nhận trung thực để xử lý triệt để ngay trong Chương 4 (Beta 0.4.0)."
    )

    b.h1("3.11K. Phân tích Chi tiết Cấu trúc Bố cục Thành Nội Tây 3 Quận & Tương phản Đô thị")
    b.p(
        "Ở mức phóng camera toàn cảnh nhìn về phía Tây tường thành (X = -340 đến -920, bề rộng Z từ -280 tới +280), Đô thị Hậu phương của Beta 0.3.0 tạo nên một bức tranh "
        "kiến trúc có chiều sâu tầng lớp rõ rệt: tiền cảnh sát chân tường thành là 9 Tháp canh Đá kết nối dãy tường bao; trung cảnh là Quận Dân cư với hơn 30 ngôi nhà khung gỗ "
        "vữa Tudor 2–3 tầng đan xen khu Chợ trung tâm và Cối xay gió đang quay; còn hậu cảnh cao nhất ở rìa Tây là Quần thể Cung điện Hoàng gia (Palace Keep) và Đại Thánh đường "
        "mái nhọn vươn lên trên nền trời hoàng hôn xám bạc."
    )
    b.p(
        "Chính sự hiện diện đầy sức nặng thị giác của 50+ công trình đô thị phía sau lưng khiến người chơi cảm nhận rõ ràng ý nghĩa phòng thủ bức tường thành: đằng sau những "
        "viên đá phòng tuyến không phải là khoảng không vô định, mà là cả một vương quốc sầm uất đang cần được che chở trước làn sóng Undead."
    )

    b.h1("3.11L. Ma trận Kiểm chứng Chuyển đổi Dữ liệu Từ Beta 0.2.0 Sang Beta 0.3.0 (MTD3)")
    b.table(
        ["Thành phần Hệ thống (0.2 -> 0.3)", "Cơ chế Trước Khi Chuyển đổi", "Cơ chế Sau Hợp nhất Beta 0.3.0", "Xác nhận Độ ổn định"],
        [
            ["Nhạc nền Sảnh & Trận", "Tệp .mp3 ngoài kiểu Plants vs. Zombies", "Sinh PCM WAV 16-bit tại Audio.hpp (D Dorian / D Minor)", "100% Độc lập, tự phục hồi nếu xóa file"],
            ["Bản đồ Chiến dịch", "Danh sách chọn màn phẳng không khóa", "Bản đồ MTD3 (0x4D544433) + Frontier Beacon", "Khóa chặt lộ trình 1-1 -> 2-10 an toàn"],
            ["Bộ lọc Văn bản & Banner", "Lỗi rác '::4' từ UTF-8 & Cắt chữ Map", "sanitizeAscii() + Căn giữa getStringWidth()", "Sạch 100% lỗi hiển thị ký tự ASCII"],
            ["Hệ thống Wave Chiến trận", "Spawn liên tục thiếu điểm nghỉ", "10 Discrete Waves + Ngưỡng 70% + 5.0s Break + Flags", "Rõ nhịp cao trào & Thở tốt để Miner đào"],
        ],
        [3.8, 4.0, 5.2, 3.8],
    )

    b.h1("3.11M. Phân tích Hiệu quả Kiến trúc 50+ Nhà Tudor & Dải Rừng Hai Cánh Dưới Góc Nhìn Thị giác")
    b.p(
        "Một giá trị kiến trúc thường bị đánh giá thấp ở Beta 0.3.0 là tác dụng định hướng tầm nhìn (visual framing) của dải rừng rậm hai cánh Z = ±280 kết hợp cùng 9 tháp canh "
        "vành đai và Đô thị Tây 50+ nhà Tudor. Bằng cách bao bọc hai bên sườn chiến trường bằng tán cây dày và kéo dài hậu phương tới X = -920, camera không còn để lộ các mép cắt "
        "đất trống trơn ở rìa bản đồ ngay cả khi người chơi dùng chuột kéo bản đồ AoE về phía Tây để chiêm ngưỡng Cung điện Hoàng gia hay Cối xay gió đang quay."
    )
    b.p(
        "Kết hợp cùng hệ thống 4 Hợp đồng Hỗ trợ trong Royal Armory (450..1.100 CR), 2 Chiến binh Hỗ trợ từ Minigame (Alchemist/WarDrummer) và bước chuyển tiếp [PROCEED TO REALM 2-X ->], "
        "Beta 0.3.0 đạt sự cân bằng rất tốt giữa chiều rộng không gian, chiều sâu kinh tế và chủ quyền âm nhạc Trung cổ gốc."
    )

    if tune.extra_level >= 1:
        b.h1("3.12. Phụ lục Đặc tả A: Lý thuyết Nhạc lý & Cấu trúc Tổng hợp Hai Bản Nhạc Gốc (Audio.hpp)")
        b.p(
            "Việc lựa chọn hai điệu thức tương phản cho Menu (D Dorian) và Chiến trường (D Minor tự nhiên) thể hiện sự đầu tư nghiêm túc về âm học trò chơi. "
            "Điệu thức Dorian với bậc 6 trưởng (nốt Si bình trên nền Rê) tạo âm hưởng sử thi cổ điển gợi nhớ tiếng đàn lute thời Trung cổ châu Âu; trong khi chuyển sang "
            "Rê thứ (có nốt Si giáng căng thẳng) ở nhịp 16th-note cello ostinato kích thích adrenaline chiến đấu và đồng bộ hoàn hảo với tiếng kèn đồng war horn báo cờ."
        )
        b.table(
            ["Thông số Âm thanh", "The King's Hearth (Menu)", "March of the Iron Crusaders (Battle)"],
            [
                ["Điệu thức & Giọng (Mode/Key)", "D Dorian (Cổ kính, Uy nghi)", "D Minor (Kịch tính, Quân hành)"],
                ["Nhạc cụ Tổng hợp Chính", "Lute Arpeggio, Recorder Flute, Organ Bourdon", "Crusader Drums, Timpani, 16th Cello, Iron Anvil, Brass"],
                ["Cấu trúc Lưu trữ Tệp", "16-bit Signed PCM WAV (22.05 / 44.1 kHz)", "16-bit Signed PCM WAV (22.05 / 44.1 kHz)"],
                ["Cơ chế Phát Win32", "MCI Streaming (open/play wait) + Loop", "MCI Streaming + playWarHorn() qua wave/SFX"],
            ],
            [4.2, 6.2, 6.4],
        )

    if tune.extra_level >= 2:
        b.h1("3.13. Phụ lục Đặc tả B: Bảng Phân bổ Cờ Phất (Flag Waves) Theo Cấu trúc 10-Wave")
        b.p(
            "Thanh Tiến trình PvZ trong Beta 0.3.0 quy chuẩn hóa nhịp cao trào cho toàn bộ 20 màn đầu của hai Act I và II dựa trên công thức vị trí cờ cố định:"
        )
        b.table(
            ["Phạm vi Màn chơi", "Số Cờ (Flags)", "Vị trí Wave Cắm Cờ", "Đặc điểm Đợt Tiến công"],
            [
                ["Stages 1-1 đến 1-4", "1 Cờ", "Wave 10 (Cuối trận)", "Dẫn nhập nhẹ nhàng, chỉ tổng công kích ở đợt chốt"],
                ["Stages 1-5 đến 1-10", "2 Cờ", "Wave 5 & Wave 10", "Tăng nhịp giữa trận kèm Boss Huyền Vũ (1-5) / Malakor (1-10)"],
                ["Stage 2-1 (Awakening)", "2+ Cờ", "Wave 1 (22 quái) -> Wave 5/10", "Cú hích tâm lý ngay giây đầu tiên vào Shadow Realm"],
                ["Stages 2-2 đến 2-10", "2 Cờ", "Wave 5 & Wave 10", "Mật độ giáp nặng cao hơn cùng sự dẫn đầu của Vaelgor ở 2-10"],
            ],
            [3.8, 2.4, 4.2, 6.4],
        )

    if tune.extra_level >= 3:
        b.h1("3.14. Phụ lục Đặc tả C: Kiểm chứng Tọa độ Banner & Tránh Đè Chữ Độ phân giải Thấp")
        b.p(
            "Tại độ phân giải tối thiểu 1024x600 (sau này được thêm làm preset chính thức ở Beta 0.5.0), không gian chiều ngang 1024px từng khiến nút '< MAIN MENU' bên trái "
            "và 'ENDLESS SURVIVAL' bên phải lấn vào tiêu đề trung tâm của Bản đồ Chiến dịch. Bằng cách đo trước chiều rộng chuỗi qua UIRenderer::getStringWidth() và co tỷ lệ "
            "phông chữ theo biến scale = min(w/1280, h/720), hệ thống bảo đảm khoảng đệm an toàn ít nhất 40px giữa mọi nút chức năng trên thanh tiêu đề."
        )

    if tune.extra_level >= 4:
        b.h1("3.15. Phụ lục Đặc tả D: Định dạng Lưu trữ Nhị phân MTD3 & Kiểm tra Biên Khôi phục")
        b.p(
            "Cấu trúc tệp save MTD3 (0x4D544433) bổ sung trường int maxUnlockedStage ngay sau số magic header và quỹ CR. Khi nâng cấp từ tệp save cũ của Beta 0.1.0/0.2.0 "
            "lên Beta 0.3.0, bộ nạp kiểm tra điều kiện magic == 0x4D544433 để quyết định đọc maxUnlockedStage hay gán mặc định bằng 0, đảm bảo tương thích ngược hoàn toàn "
            "mà không làm sập trình đọc nhị phân của người chơi cũ."
        )

    if tune.extra_level >= 5:
        b.h1("3.16. Phụ lục Đặc tả E: Quy trình Chuyển giao Từ Đô thị Hậu phương sang Động học 3D")
        b.p(
            "Với sự hoàn chỉnh của cả hai đầu không gian (Đô thị Tây sầm uất và Hệ thống 10 Wave Đông có nhạc Trung cổ độc lập), Beta 0.3.0 đóng lại chu kỳ xây dựng cảnh quan "
            "tổng thể để mở đường cho cuộc đại tu hình học nhân vật sâu nhất ở Chương 4 (Beta 0.4.0): đưa khớp xương phân cấp người/ngựa và 5 nguồn sáng PBR lên từng chiến binh."
        )

    b.end_chapter(3, "Kết thúc Chương 3 — Thẩm định toàn diện Beta 0.3.0 (hợp nhất 0.0.7 – 0.0.9)")
