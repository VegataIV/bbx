# -*- coding: utf-8 -*-
"""
Chapters 1..3 (Beta 0.1.0, Beta 0.2.0, Beta 0.3.0)
Mỗi chương được biên soạn chuyên sâu ~24 trang theo chuẩn kỹ thuật C++ / Win32 / OpenGL & Game Design.
"""

def build_chapter_01(b, tune):
    b.start_chapter(
        1,
        "CHƯƠNG 1  |  HỢP NHẤT BETA 0.0.1 – 0.0.3",
        "BETA 0.1.0 — NỀN TẢNG THÀNH TRÌ 3D OPENGL, HỆ THỐNG RTS & TỔ HỢP SÒNG BẠC HOÀNG GIA",
        "Khởi tạo vòng lặp Win32/OpenGL 3D, pháo kích tường thành, kinh tế cống nạp vàng, tổ hợp 6 game Casino, tách đàn Boids, điều khiển RTS kiểu AoE và chuẩn hóa 100% tiếng Anh.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.1.0 (HỢP NHẤT 0.0.1 – 0.0.3)",
        [
            "• Mục tiêu cốt lõi: Dựng nền tảng engine đồ họa 3D thuần C++17 không phụ thuộc Unity/Unreal, kết hợp cơ chế thủ thành tường cao (Castle Siege) với vi điều khiển quân đội thời gian thực (Marquee Box-Select & Right-Click Order).",
            "• Ba trụ cột chức năng: (1) Chiến trường 3D đổ bóng tiếp xúc + Đô thị Trung cổ phía sau tường thành; (2) Tổ hợp 6 trò chơi Royal Casino + Ngân hàng + Chợ cầm đồ; (3) Hệ thống Boids chống dồn cục, Đột phá Pháo đài Sunfire Lv.10 và Ngựa chiến 3D giải phẫu học.",
            "• Các mô-đun tham chiếu: main.cpp, Common.hpp, Renderer3D.hpp, Models.hpp, Unit.hpp, GameManager.hpp, Casino.hpp, UpgradeManager.hpp, UI.hpp.",
        ],
        theme="gold",
    )

    b.h1("1.1. Kiến trúc Khởi thủy Win32 API & Đường ống OpenGL Cố định (0.0.1 – 0.0.2)")
    b.p(
        "Trong giai đoạn khởi lập (Beta 0.0.1 đến 0.0.2), đội ngũ kỹ thuật đã lựa chọn giải pháp thuần bản địa Windows: sử dụng trực tiếp "
        "Win32 Window Procedure (WndProc) kết hợp ngữ cảnh OpenGL 1.1/2.1 qua WGL để loại bỏ hoàn toàn gánh nặng runtime của các engine bên thứ ba. "
        "Kiến trúc này cho phép tệp thực thi duy nhất giao tiếp thẳng với GDI, opengl32.dll và glu32.dll ở độ trễ cực thấp, tự động ưu tiên chế độ "
        "Borderless Fullscreen ngay khi khởi động để tối đa hóa không gian quan sát mặt trận."
    )
    b.p(
        "Khác với các game Tower Defense 2D truyền thống vốn vẽ sprite tĩnh trên lưới ô vuông, mặt trận trong Beta 0.1.0 được mô hình hóa "
        "trong không gian tọa độ liên tục 3 chiều (Vec3: trục X hướng Đông từ tường thành ra cổng sinh quái, trục Y biểu thị độ cao bay và độ vồng đạn đạo, "
        "trục Z biểu thị chiều rộng hành lang Bắc–Nam). Hệ chiếu phối cảnh được thiết lập tại Renderer3D::setup3DProjection với góc nhìn FOV 44–45 độ, "
        "mặt cắt gần zNear = 2.0f và mặt cắt xa được hiệu chỉnh phù hợp sương mù tuyến tính (GL_FOG_MODE = GL_LINEAR)."
    )
    b.bullet(
        "Pháo kích Thành trì & Thùng thuốc nổ sơ khai (Beta 0.0.1)",
        "Triển khai hệ thống súng cối/máy bắn đá công thành gắn trên tường thành (ArtilleryShot), bắn đạn parabol góc cao xuống cụm Undead dày đặc. "
        "Cùng lúc đó, thùng thuốc nổ ném từ tường thành (ThrownBarrel) được nâng cấp trong mốc A của 0.0.3 thành cơ chế phát nổ tức thì ngay khi chạm đất, "
        "gây 1.800 sát thương diện rộng mà không cần đợi quái giẫm lên.",
    )
    b.bullet(
        "Kinh tế Cống nạp & Tỉa chặt Bội chi (Beta 0.0.1 -> 0.0.3B)",
        "Thu nhập thụ động khởi điểm đặt ở mức 25 Gold mỗi 5 giây cùng tiền thưởng tiêu diệt quái, nhưng đến Milestone B của Beta 0.0.3 được siết chặt kỷ luật "
        "xuống 100 Gold khởi tạo (+15 theo chỉ số màn) và 15 Gold mỗi 6 giây cống nạp. Điều này buộc người chơi phải khai thác mỏ vàng bằng Royal Gold Miner "
        "(mở khóa tại Stage 1-2) thay vì thụ động chờ vàng tự tăng.",
    )

    b.table(
        ["Thành phần Hệ thống", "Tham số Kỹ thuật (0.0.1 -> 0.0.3)", "Tệp nguồn Phụ trách", "Tác động Gameplay"],
        [
            ["Cổng Thành & 5 Cung thủ Tường", "5 cung thủ cố định từ Lv.0, tầm 40–50m, tối đa 5 mũi/người (25 mũi/loạt)", "GameManager.hpp / Models.hpp", "Giữ tuyến đầu chống tràn trong lúc tích vàng gọi quân"],
            ["Đột phá Sunfire Bastion Lv.10", "+6.000 Castle Max HP, +160 Armor, tên ánh sáng 100 DMG xuyên giáp", "UpgradeManager.hpp / Models.hpp", "Tạo mục tiêu nâng cấp cuối Act 1 cho pháo đài"],
            ["Royal Gold Miner (Stage 1-2)", "Tốc độ di chuyển 10.0 u/s, ba lô nặng khai thác quặng mang về kho", "Unit.hpp / GameManager.hpp", "Buộc bảo vệ tuyến hậu cần khai khoáng trước quái đột kích"],
            ["Camera Toàn cảnh Đẳng cự", "Eye (-90, 460, 440) nhìn (-90, 0, -20) bao quát cả Đô thị phía Tây", "main.cpp", "Tạo bản sắc thị giác bảo vệ thành phố sau lưng thay vì chỉ 1 bức tường"],
            ["Tốc độ Đánh Có Trọng lượng", "Knight 1.8s, Heavy Knight 2.4s, Zombie 1.9s, Rampart 2.2s", "Unit.hpp", "Loại bỏ cảm giác vung vũ khí spam vô hồn, tăng độ đầm"],
        ],
        [4.0, 5.2, 3.8, 3.8],
    )

    b.h1("1.2. Mở rộng Chiến trường, Tiến trình Tuyến tính & Sự xuất hiện của Huyền Vũ (Milestone A)")
    b.p(
        "Trước Milestone A của Beta 0.0.3, nhịp độ trận đấu thiếu cấu trúc thời gian rõ ràng khiến người chơi khó căn chỉnh thời điểm mua quân kinh tế "
        "so với quân chiến đấu. Bản cập nhật đã đưa vào Thanh Tiến trình Thời gian thực (Real-Time Battle Progress Bar) ở mép trên HUD, kết hợp "
        "Pha Chuẩn bị Chiến lược 25 giây đầu trận (Strategic Formation Phase). Trong 25 giây này, binh đoàn Undead hoãn xuất kích, nhường không gian cho "
        "chỉ huy khảo sát các mạch quặng, điều động Miner và dàn hàng tiền vệ Knight."
    )
    b.p(
        "Tại Stage 1-5, nhân vật phản diện trung tâm là Đạo sĩ Nữ hoàng Xác sống (Daoist Empress Xuan Yu) lần đầu tiên xuất hiện ở mốc 50% tiến trình trận. "
        "Thiết kế cố ý gán cho bà trạng thái Bất tử Kim Thân (Immortal Golden Body — miễn nhiễm hoàn toàn sát thương ở Stage 1-5) nhằm thiết lập vai trò tường thuật: "
        "bà lơ lửng ở tuyến sau phe địch, liên tiếp triệu hồi 3 biến thể đột biến gây 100 sát thương (Bulwark Titan 2.000 HP, Phantom Sprinter tốc độ cao và "
        "Cursed Bone Sniper) trong 5 phút giao tranh trước khi thi triển phép rút lui về phương Đông và hẹn ngày tái đấu."
    )
    b.p(
        "Đồng thời, hệ thống mở khóa đơn vị được quy chuẩn hóa thành quy tắc 1-Đơn vị mỗi Màn (Strict 1-Unit Unlock Progression): Stage 1-1 cấp Standard Knight, "
        "Stage 1-2 cấp Royal Gold Miner, Stage 1-3 cấp HeavyKnight, Stage 1-4 cấp ExplosiveBarrel và Stage 1-5 cấp Artillery Cannon. Mạch tiến trình này giúp người chơi "
        "làm quen tuần tự từng công cụ chiến thuật thay vì bị ngợp bởi hàng chục thẻ bài ngay từ màn đầu tiên."
    )

    b.code_block(
        "Cấu trúc Toán học Vector3D & Chiếu Sát thương 3D->2D (Common.hpp / UI.hpp)",
        [
            "struct Vec3 { float x, y, z; float length() const { return std::sqrt(x*x + y*y + z*z); } };",
            "// Floating Combat Text su dung gluProject tu khong gian 3D sang Screen-Space 2D:",
            "gluProject(ft.worldPos.x, ft.worldPos.y, ft.worldPos.z, modelview, projection, viewport, &winX, &winY, &winZ);",
            "float screenY = (float)windowHeight - (float)winY; // Dao truc Y tu OpenGL Bottom-Up sang UI Top-Down",
        ],
    )

    b.h1("1.3. Tổ hợp Sòng bạc Hoàng gia (Royal Casino Suite) & Liar's Den Poker")
    b.p(
        "Một điểm nhấn độc đáo của HvU ngay từ Beta 0.0.2–0.0.3 là sự hiện diện của Tổ hợp Sòng bạc Hoàng gia (Casino.hpp) đóng vai trò kênh giải trí và "
        "kiếm vốn phụ trợ giữa các màn chiến dịch. Hệ thống bao gồm 6 trò chơi hoàn chỉnh hoạt động độc lập trong vòng lặp UI: Royal 3D Slots, Blackjack 21, "
        "European Roulette 37 ô (0–36), Craps Dice, Trebuchet Crash (hệ số nhân tăng dần trước khi đứt dây máy bắn đá), và đỉnh cao là The Liar's Den: "
        "bàn Texas Hold'em Poker 10 vòng với 3 đối thủ thế giới ngầm."
    )
    b.p(
        "Trong The Liar's Den, đường cong tâm lý người chơi được thiết kế có chủ đích: ở 3 vòng đầu (Rounds 1–3), tỷ lệ chia bài thuận lợi giúp người chơi dễ thắng "
        "để xây dựng lượng chip tự tin; nhưng từ Round 4 trở đi, các đối thủ kích hoạt cơ chế thông đồng dưới bàn (under-the-table collusion), đẩy xác suất thắng "
        "của người chơi xuống ngưỡng cực nhỏ ở Round 10 tranh giải độc đắc 50.000 CR. Hệ thống gửi tiền vào Ngân hàng Hoàng gia ban đầu trả lãi suất kép 5%/trận thắng, "
        "gây ra lỗ hổng lạm phát hàm mũ O(1.05^n) buộc Milestone B phải hạ khẩn cấp xuống 1.5% có trần +45 CR/trận."
    )

    b.table(
        ["Trò chơi Casino", "Cơ chế Luật & Biến số Trạng thái", "Mức thưởng / Jackpot", "Điểm Kiểm soát Rủi ro Kinh tế"],
        [
            ["Royal 3D Slots", "3 trục quay 3D ánh sáng vàng, khớp biểu tượng vương miện/kiếm/khiên", "Nhân theo bảng biểu tượng", "Dễ farm nhanh nếu không giới hạn trần cược"],
            ["Blackjack 21", "Bộ bài 52 lá xáo trộn, tùy chọn Hit / Stand / Double Down vs Dave", "Thắng 1:1, Blackjack 3:2", "Lỗ hổng đếm xác suất nếu reset bàn liên tục"],
            ["European Roulette", "Bánh xe 37 ô (0 xanh, 1–36 đỏ/đen), đặt cược số đơn, chẵn/lẻ, màu", "Tối đa 35:1 cho số đơn", "Độ lệch chuẩn cao ở cược số lẻ"],
            ["Craps Dice", "Tung 2 xúc xắc 3D vật lý nảy bàn, kiểm tra Come-Out 7/11 và Point", "Cược Pass Line / Field", "Phụ thuộc PRNG rand() cục bộ"],
            ["Trebuchet Crash", "Hệ số nhân tăng từ 1.00x cho đến điểm nổ ngẫu nhiên", "Rút trước khi nổ nhân X", "Cần chặn auto-cashout 1.01x lạm dụng"],
            ["Liar's Den Hold'em", "Poker 4 người 10 vòng; Round 1–3 dễ, Round 4–10 nhà cái thông đồng", "50.000 CR Jackpot Vòng 10", "Giáo dục rủi ro cờ bạc qua hành vi AI gian lận"],
        ],
        [3.3, 5.5, 3.8, 4.2],
    )

    b.h1("1.4. Kỷ luật Kinh tế Khắc khổ & Sổ cái Lưu trữ Tương đối (Milestone B)")
    b.p(
        "Milestone B của Beta 0.0.3 thực hiện đợt tái cấu trúc kinh tế vĩ mô sâu rộng nhất giai đoạn đầu. Đầu tiên là việc chuyển đổi công thức nâng cấp từ tuyến tính "
        "sang đường cong bậc hai (quadratic cost scaling), khiến các cấp độ đầu dễ tiếp cận nhưng cấp cuối yêu cầu tính toán phân bổ ngân sách chặt chẽ giữa Tường thành "
        "và Lính. Thứ hai, tiệm cầm đồ trang bị (Gear Pawnshop) chỉ hoàn lại 50% giá mua gốc, loại bỏ chiến thuật mua đi bán lại trang bị không rủi ro."
    )
    b.p(
        "Thứ ba, hệ thống 40 bậc trang bị (Tiers 1–40) được định giá leo thang theo 4 khung bậc logarit từ 428 CR lên tới 10.000.000 CR cho Tier 40 (Apocalyptic Godly Artifacts). "
        "Dù về mặt kinh tế con số 10 triệu CR tạo động lực cày cuốc dài hạn, nhưng việc cộng dồn tuyến tính sát thương và HP ở Tier 1–40 lại vô tình gieo mầm cho bài toán "
        "powercreep bậc O(T^2) mà mãi đến Beta 0.6.0 mới bị triệt tiêu hoàn toàn. Về mặt lưu trữ, game áp dụng Sổ cái nhị phân cục bộ medieval_save.dat dùng đường dẫn "
        "tương đối với thư mục chạy exe, đảm bảo người chơi đổi tên hay di chuyển thư mục vẫn không mất dữ liệu."
    )

    b.h1("1.5. Tách đàn Boids, Điều khiển RTS Marquee & Giải phẫu Ngựa chiến 3D (Milestone C)")
    b.p(
        "Trên chiến trường thời gian thực, vấn đề nghiêm trọng nhất của Beta 0.0.1–0.0.2 là các lính đi bộ thường xuyên bị chồng lấn (overlap) vào cùng một tọa độ hoặc "
        "kẹt cứng vào nhau khi đụng độ Undead. Milestone C triển khai thuật toán tách đàn Boids dựa trên lực đẩy mềm và cứng (unit-to-unit soft & hard collision separation): "
        "mọi đơn vị liên tục tác dụng vector đẩy giãn cách lẫn nhau, kết hợp với vòng chọn xanh lá kiểu Age of Empires (LMB Marquee Box Selection). Người chơi kéo chuột trái "
        "để khoanh vùng một tiểu đội Knight và nhấp chuột phải (RMB) xuống mặt đất để phát lệnh hành quân theo đội hình giãn cách thay vì dồn cục vào một điểm."
    )
    b.p(
        "Về mặt tạo hình, toàn bộ mô hình Kỵ binh Hoàng gia (Mounted Knight) và Kỵ sĩ Xác sống (Zombie Mounted) được đập đi xây lại từ các khối trụ dựng đứng thô kệch sang "
        "cấu trúc giải phẫu ngựa chiến nằm ngang chuẩn xác: khung lồng ngực thoracic barrel, mông croup, cổ uốn cong cơ bắp, đầu ngựa có tai và giáp mũi chamfron, "
        "yên da bàn đạp, dây cương và 4 chân phi khớp ngược góc hock đặc trưng của loài ngựa. Chiến mã Undead còn được tạo hình lộ khung xương sườn bốc hỏa linh hồn đỏ rực."
    )

    b.h1("1.6. Đô thị Trung cổ phía sau Thành & Chuẩn hóa 100% Tiếng Anh")
    b.p(
        "Để xóa bỏ khoảng trống hư vô phía Tây (sau lưng bức tường thành của Dave), Beta 0.0.3 mở rộng cảnh quan đô thị Trung cổ sống động bao gồm Tháp Cung điện Gilded Spire, "
        "Nhà thờ Gothic có tháp chuông và thánh giá vàng, Cối xay gió cánh quay, Khu dân cư Tudor nửa gỗ ống khói bốc khói, Chợ mái sọc và Đèn lồng sắt dọc Đại lộ Hoàng gia. "
        "Cùng với đó, toàn bộ giao diện, lời thoại, bảng hướng dẫn và hệ thống Patch Notes cuộn dọc (Smooth Vertical Scrollable Board) được thống nhất 100% tiếng Anh sạch sẽ, "
        "giải quyết lỗi hiển thị ký tự rác khi raster hóa bitmap font WGL."
    )

    b.h1("1.7. Kiểm chứng Hiệu năng, Rủi ro & Kết nối Tiến hóa sang Beta 0.2.0")
    b.p(
        "Phân tích kiến trúc Beta 0.1.0 cho thấy hai rủi ro kỹ thuật lớn cần giải quyết ở các phiên bản kế tiếp: (1) Vòng lặp kiểm tra va chạm Boids theo cặp toàn bộ N(N-1)/2 "
        "chỉ ổn định khi số quân N <= 80; nếu lượng quái vượt mốc 200 ở các màn cao, chi phí CPU O(N^2) sẽ làm tụt FPS xuống dưới 30 FPS ngay trên luồng chính; "
        "(2) Lỗi thiết kế Tier 1–40 cộng hưởng với Casino lãi kép 5% làm biến dạng động lực chơi Tower Defense cốt lõi. Dù vậy, Beta 0.1.0 đã chứng minh xuất sắc tính khả thi "
        "của một game 3D RTS/TD tự xây hoàn toàn trên Win32 + OpenGL thuần."
    )

    b.table(
        ["ID Rủi ro", "Hiện tượng / Nguyên nhân Gốc (Beta 0.1.0)", "Mức độ", "Biện pháp Xử lý ở Phiên bản Sau"],
        [
            ["R-01.1", "Tách đàn Boids toàn cặp O(N^2) ngốn CPU khi đám đông > 150 quân", "Cao", "Chuyển sang Spatial Hash Grid 58x26 ở Beta 0.7.0"],
            ["R-01.2", "Lãi suất Casino 5% tạo tăng trưởng hàm mũ ngoài Combat Loop", "Cao", "Hạ xuống 1.5% (0.0.3B) rồi thay thế bằng Coins + giới hạn 3 lượt may mắn (0.7.0)"],
            ["R-01.3", "Trang bị Tier 1–40 làm mất cân bằng EHP = HP * (1 + ARM/K)", "Nghiêm trọng", "Loại bỏ hoàn toàn Tier 1–40 ở Beta 0.6.0, thay bằng Bộ Đồ 6 món ở Beta 0.9.0"],
            ["R-01.4", "Đơn vị mới chỉ chiến đấu trên mặt đất, thiếu chiều sâu không chiến", "Trung bình", "Bổ sung SkyRider và Aerial Squadron ở Beta 0.2.0"],
            ["R-01.5", "Chế độ Campaign ngắn, thiếu chế độ Endless giữ chân người chơi", "Trung bình", "Ra mắt Endless Survival + Outpost Tents + 5 Calamity ở Beta 0.2.0"],
        ],
        [2.0, 6.2, 2.4, 6.2],
    )

    if tune.extra_level >= 1:
        b.h1("1.8. Phụ lục Chuyên sâu: Danh mục Kiểm thử Đơn vị & Hợp đồng Giao diện (Beta 0.1.0)")
        b.p(
            "Để bảo đảm độ tin cậy của nền tảng Win32/OpenGL trong giai đoạn Beta 0.1.0, các kịch bản kiểm thử hồi quy tập trung vào 4 miền trọng yếu: "
            "(a) Vòng đời Cửa sổ Win32 & Ngữ cảnh GL (WM_SIZE, Alt+F11 Borderless Fullscreen không làm mất font WGL Display Lists); "
            "(b) Độ chính xác phép chiếu ngược tia chuột (Ray-Plane Intersection Y=0) khi khoanh vùng Marquee Box-Select trên độ cao camera nghiêng 45 độ; "
            "(c) Tính nguyên vẹn của luồng ghi/đọc tệp nhị phân medieval_save.dat khi thư mục chứa dấu cách hoặc ký tự đặc biệt; "
            "(d) Kiểm định công thức khấu hao cầm đồ 50% và trần cổ tức ngân hàng +45 CR nhằm khóa chặt lỗ hổng nhân tiền vô hạn."
        )
        b.table(
            ["Mã Test", "Hạng mục Kiểm định", "Điều kiện Đầu vào", "Kết quả Kỳ vọng & Khẳng định"],
            [
                ["TC-01.01", "Borderless Fullscreen Boot", "Khởi chạy HvU.exe trên màn 1920x1080", "Cửa sổ tự khớp tràn viền, glViewport đồng bộ tỷ lệ 16:9 không méo FOV"],
                ["TC-01.02", "Marquee Selection & Order", "Quét khung LMB qua 6 Knight rồi RMB tại (240, 0)", "Đủ 6 Knight nhận lệnh và xếp hàng giãn cách 16u quanh tâm điểm đến"],
                ["TC-01.03", "Boids Collision Separation", "Triển khai 12 HeavyKnight sát cổng thành", "Các mô hình tự đẩy giãn cách bán kính cứng, không kẹt dính vào 1 pixel"],
                ["TC-01.04", "Stage 1-5 Empress Event", "Đạt 50% thanh tiến trình Stage 1-5", "Xuan Yu xuất hiện miễn nhiễm sát thương, triệu hồi 3 đột biến rồi rút lui sau 5 phút"],
                ["TC-01.05", "Sunfire Bastion Lv.10", "Nâng tường Lv.10 và kích hoạt Breakthrough", "+6.000 Max HP, +160 Armor, 5 cung thủ bắn tên ánh sáng 100 DMG xuyên giáp"],
                ["TC-01.06", "Liar's Den Round 4+ Bias", "Đặt cược Poker tại Round 4..10", "Tỷ lệ bài mạnh AI tăng vọt theo cơ chế thông đồng, Jackpot 50.000 CR được khóa an toàn"],
                ["TC-01.07", "Portable Relative Save", "Đổi tên thư mục cha rồi mở lại game", "Đọc đúng medieval_save.dat cùng toàn bộ CR, màn mở và nâng cấp"],
            ],
            [2.1, 3.8, 4.8, 6.1],
        )

    if tune.extra_level >= 2:
        b.h1("1.9. Phân tích Ngân sách Khung hình & Chu trình Vẽ Đô thị Trung cổ")
        b.p(
            "Do Beta 0.1.0 sử dụng OpenGL Immediate Mode (glBegin/glEnd), mỗi khung hình phải gửi tuần tự hàng nghìn đỉnh hình học cho khung cảnh thành phố phía Tây "
            "cùng các thực thể chiến đấu ở phía Đông. Khi camera đặt ở góc cao (-90, 460, 440), toàn bộ 100% khung thành phố lẫn chiến trường đều lọt vào thể tích "
            "quan sát (view frustum). Bảng dưới đây phân tách chi phí dự toán trên CPU/GPU cho một cảnh điển hình có 40 đơn vị giao tranh tại ngưỡng 60 FPS (16.67 ms/frame)."
        )
        b.table(
            ["Pha Xử lý Khung hình", "Tỷ trọng Thời gian", "Lệnh API Chính", "Điểm nghẽn Tiềm ẩn"],
            [
                ["Win32 Message Pump & Input", "0.4 ms (~2.4%)", "PeekMessage / GetCursorPos / gluUnProject", "Thấp; ổn định trên mọi tần số quét chuột"],
                ["GameManager::update (Boids + AI)", "3.8 ms (~22.8%)", "Vòng lặp lồng N x N tính vector đẩy + target", "Tăng bậc hai khi N > 120 lính/quái cùng lúc"],
                ["Render Đô thị & Địa hình Tây-Đông", "5.4 ms (~32.4%)", "drawBox / drawCone / drawCylinder (Immediate Mode)", "Số lần gọi glBegin/glEnd cao do chưa đóng gói Display List"],
                ["Render 40 Đơn vị 3D + Bóng tiếp xúc", "4.9 ms (~29.4%)", "glPushMatrix / glPopMatrix + màu vật liệu", "Nhiều thay đổi ma trận trạng thái cho chi và vũ khí"],
                ["UIRenderer 2D HUD & gluProject Text", "1.5 ms (~9.0%)", "glCallLists (wglUseFontBitmapsA) + glOrtho", "Không hỗ trợ Unicode UTF-8; giới hạn bảng mã ANSI"],
            ],
            [4.5, 3.0, 4.8, 4.5],
        )

    if tune.extra_level >= 3:
        b.h1("1.10. Tổng kết Thẩm định Kiến trúc Chương 1 (Beta 0.1.0)")
        b.p(
            "Nhìn tổng thể, Beta 0.1.0 đặt viên gạch nền móng vững chắc cho cả dòng phát triển về sau của Human vs Undead: thiết lập ngôn ngữ hình ảnh 3D Medieval "
            "độc lập hoàn toàn với các tài nguyên có sẵn từ engine thương mại, xác lập bản sắc điều khiển lai giữa Tower Defense và AoE RTS, đồng thời hình thành "
            "vòng lặp kinh tế kết hợp giữa tích lũy trong trận và hoạt động side-economy tại Casino Hoàng gia."
        )

    b.end_chapter(1, "Hoàn tất thẩm định Beta 0.1.0 (hợp nhất 0.0.1 – 0.0.3)")


def build_chapter_02(b, tune):
    b.start_chapter(
        2,
        "CHƯƠNG 2  |  HỢP NHẤT BETA 0.0.4 – 0.0.6",
        "BETA 0.2.0 — KHÔNG QUÂN CHIẾN THUẬT, CHẾ ĐỘ ENDLESS SURVIVAL & 5 TIỂU BOSS CALAMITY",
        "Zoom chiến thuật 10x, Không quân SkyRider miễn nhiễm cận chiến, Vật lý đạn đạo thực, Chế độ Endless, Lều tiền đồn 4.000 AoE, 10 Lính hỗ trợ & 5 Calamity.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.2.0 (HỢP NHẤT 0.0.4 – 0.0.6)",
        [
            "• Bước nhảy Chiều sâu Chiến thuật: Đưa chiến trường từ mặt phẳng 2.5D lên không gian đa tầng thực thụ với SkyRider ở cao độ Y = 24.0u và đạn đạo xoay theo vector tiếp tuyến.",
            "• Vòng lặp Giá trị Dài hạn (Endgame Loop): Khai sinh chế độ Endless Survival theo chu kỳ Ngày/Đêm, kết hợp cơ chế dựng Lều Tiền đồn (Outpost Tent) tự sinh quân và phát nổ 4.000 AoE.",
            "• Đa dạng Hóa Vai trò Hỗ trợ & Phá đội hình: Bổ sung 10 đơn vị Support chuyên biệt (Priest..SupportThrower), Bottom Selection Dock 5 tab lọc, và 5 Tiểu Boss Calamity xuất hiện mỗi 5 ngày.",
        ],
        theme="navy",
    )

    b.h1("2.1. Hệ thống Zoom Chiến thuật 10x & Điều khiển Kéo Bản đồ AoE (Beta 0.0.4)")
    b.p(
        "Với chiến trường được kéo dài về phía Đông, một góc nhìn cố định không thể vừa đáp ứng quan sát toàn cục vừa phục vụ vi điều khiển chính xác từng cụm quân "
        "khi Boss tung kỹ năng. Beta 0.2.0 bổ sung cơ chế Tactical Zoom từ 1.0x đến 10.0x kết hợp hệ điều hướng RTS hoàn chỉnh: cuộn con lăn chuột phóng to thẳng vào tọa độ "
        "dưới con trỏ chuột (cursor-targeted zoom), giữ chuột giữa (MMB) hoặc rê chuột phải (RMB > 6px) để kéo lướt mặt trận mượt mà, trong khi nhấp nhanh RMB vẫn "
        "giữ nguyên chức năng phát lệnh tấn công/di chuyển cho đội quân."
    )
    b.p(
        "Ngoài ra, người chơi có thể di chuyển camera bằng rìa màn hình (Edge Scrolling), phím W/A/S/D hoặc phím mũi tên, đi kèm la bàn kéo 4 hướng trực quan trên HUD "
        "và phím tắt 'C' / 'R' / Home (nút RESET [C]) để trả camera về tâm chiến trường tức thì. Cơ chế kẹp biên giới hạn camera (ClampCameraTarget) đảm bảo khung nhìn "
        "không bao giờ trượt ra ngoài khoảng không vô định."
    )

    b.h1("2.2. Đạn đạo Vật lý Thực, Phản xạ Overlord Boss & Đội hình Không quân")
    b.p(
        "Trong Beta 0.1.0, đạn bắn ra gần như chạm mục tiêu tức thời gây cảm giác thiếu chân thực. Beta 0.2.0 áp dụng mô hình động học đạn đạo thực tế trong "
        "ActiveProjectile: mũi tên cung thủ bay ở tốc độ ~175 u/s, cầu phép thuật bay ở ~135 u/s theo quỹ đạo parabol có đỉnh cao peakY, và góc chúc/ngẩng của mũi tên "
        "được tính liên tục theo đạo hàm vận tốc tức thời theta = -atan2(v_y, v_xz). Nhờ vậy, từng loạt 25 mũi tên từ tường thành vẽ nên những đường cong đạn đạo sắc nét."
    )
    b.p(
        "Về mặt tương tác trên cao độ, các đơn vị Không quân mua từ Boutique (Sky Griffin Rider, Celestial Valkyrie, Dragonhawk Raider) hoạt động ở cao độ bay "
        "Y = 24.0u kèm bóng đổ tiếp xúc dưới mặt đất. Quy tắc miễn nhiễm cận chiến (Melee Immunity) khiến Zombie đi bộ không thể nhắm đánh SkyRider; chỉ các xạ thủ "
        "(ZombieArcher, ZombieSniper) và pháp sư địch (ZombieWarlock, Necromancer, OverlordBoss) mới có thể bắn hạ không quân. Tuy nhiên, đây cũng tạo ra một lỗ hổng "
        "chiến thuật ở các màn sớm khi đội hình địch có rất ít đơn vị đánh xa."
    )
    b.p(
        "Tại Stage 1-10, Boss Overlord Malakor (20.000 HP) được tái thiết kế thành trận đánh 5 Pha kịch tính: mỗi khi mất 4.000 HP, Boss tiến vào trạng thái "
        "bất tử nạp năng lượng 7 giây trước khi kích hoạt Apocalyptic Nova (bán kính 30u, sát thương 999.999 DMG thổi bay toàn bộ đơn vị thông thường). "
        "Chỉ có Sát thủ (Assassin) mới sở hữu cơ chế lướt né bóng tối (isShadowDodging) giúp sống sót qua đòn Nova và phản công với +75 sát thương cộng thêm. "
        "Từ Pha 4 trở đi, Malakor tự hồi 1% Max HP (200 HP) mỗi 25 giây để ép buộc người chơi dồn sát thương kết liễu."
    )

    b.table(
        ["Loại Đạn đạo (ProjectileKind)", "Vận tốc / Quỹ đạo", "Hiệu ứng & Tính chất Vật lý", "Phân hệ Tác xạ"],
        [
            ["Arrow (Tên/Lao không chiến)", "~175 u/s, Parabol vồng", "Xoay góc tiếp tuyến -atan2(vy, vxz), lông vũ & đầu sắt 3D", "Rampart Archers, Crossbow, SkyRider"],
            ["MagicBolt (Đạn Băng/Hỏa/Hư không)", "~135 u/s, Parabol nhẹ", "Ánh sáng lăng kính mana + vệt hạt nguyên tố đi kèm", "IceMage, Pyromancer, Warlock, Lich"],
            ["Bomb (Thùng thuốc nổ ném)", "Ném cầu vồng + tự lăn", "Nổ tức thì 1.800–2.000 AoE khi chạm mặt đất", "Castle Loader -> ThrownBarrel"],
            ["Rock (Đá công thành Trebuchet)", "Quỹ đạo cao ~850+ DMG", "Khối đá granite nặng 200kg gây choáng & hất văng", "ArtilleryShot (Tường thành)"],
        ],
        [4.2, 3.6, 5.2, 3.8],
    )

    b.h1("2.3. Chế độ Endless Survival & Cơ chế Lều Quân sự Tự Nổ 4.000 DMG (Beta 0.0.5)")
    b.p(
        "Chế độ Endless Survival giải phóng người chơi khỏi giới hạn 10 màn đầu bằng chu kỳ Phòng thủ Ngày/Đêm liên hoàn (DAY 1, DAY 2, DAY 3...). Mỗi khi sống sót "
        "qua một ngày để đón bình minh mới, toàn bộ quân phòng thủ còn sống nhận lượng hồi máu ngẫu nhiên 25%–65% Max HP và tự động rút về vị trí gác cổng ban đầu "
        "(guardPos). Hai mỏ khoáng sản tái tạo vô tận cung cấp nguồn tài nguyên liên tục cho đội quân thợ mỏ mở rộng quân số."
    )
    b.p(
        "Điểm sáng tạo nhất của Endless Mode là cơ chế Lều Quân sự Tiền đồn (Outpost Military Tent): khi các đơn vị được triển khai giữ vững trận địa ngoài thành "
        "từ 60 giây trở lên cùng ít nhất 2 đồng đội bên cạnh, họ tự dựng nên một doanh trại tiền đồn. Lều tự động chiêu mộ và sinh quân tiếp viện mỗi 10 giây, đồng thời "
        "trở thành mục tiêu ưu tiên bị bầy Undead lao vào phá hủy. Khi bị đánh sập, Lều kích nổ một vụ nổ cảm tử gây 4.000 sát thương AoE trong bán kính 85 đơn vị, "
        "quét sạch lớp quái vây quanh như một tấm bẫy chiến lược."
    )

    b.h1("2.4. 10 Đơn vị Hỗ trợ Chuyên biệt & Bố cục Bottom Deck Phân loại")
    b.p(
        "Để đối phó với mật độ quái tăng cao của Endless Mode, Beta 0.2.0 đưa vào bộ 10 lính Hỗ trợ (Support Specialists) đầy đủ vai trò từ hồi máu mục tiêu, "
        "tạo giáp rune, buff tốc độ đánh đến giải hiệu ứng xấu và ném lựu đạn thánh thủy. Sự bổ sung này nâng tổng quân số khả dụng lên vượt ngưỡng 20 loại thẻ bài, "
        "khiến thanh chọn quân dọc bên trái trước đây bị quá tải. Đội ngũ phát triển đã di chuyển toàn bộ thanh Deck xuống đáy màn hình theo phong cách Bottom Selection Dock, "
        "tích hợp 5 tab lọc tức thời ([ALL], [MELEE], [RANGED], [SUPPORT], [SIEGE]) và nút lật trang [◀ PREV] / [NEXT ▶]."
    )

    b.table(
        ["Tên Đơn vị (UnitType)", "Vai trò Chính", "Chỉ số Kỹ năng Đặc trưng", "Tương tác Cộng hưởng"],
        [
            ["Priest (Linh mục Thánh quang)", "Hồi máu đa mục tiêu", "Hồi +45 HP liên tục cho 3 đồng minh thấp máu nhất", "Duy trì máu tuyến đầu HeavyKnight"],
            ["BattleMedic (Bác sĩ Chiến trường)", "Cấp cứu khẩn cấp", "Chạy tới đồng đội nguy kịch, hồi +110 HP & +25 Giáp tạm", "Chống sốc sát thương từ Boss"],
            ["ShieldSmith (Thợ rèn Cổ ngữ)", "Bơm Giáp Diện rộng", "Đập búa Rune tặng +35 Armor cho đồng minh bán kính 70u", "Tăng mạnh EHP cho quân số đông"],
            ["WarDrummer (Cổ động Chiến trống)", "Tăng Tốc & Sát thương", "Đánh trống buff +30% DMG và +25% Speed (bán kính 80u)", "Nhân DPS cho cụm xạ thủ/kỵ sĩ"],
            ["AegisKnight (Hộ vệ Aegis)", "Giảm Sát thương", "Dựng khiên Aegis giảm 50% sát thương nhận & hồi +60 HP", "Khắc chế chiêu AoE cường độ cao"],
            ["Alchemist (Đại Thuật giả kim)", "Hồi máu + Phá Giáp", "Ném bình hơi hồi +75 HP hoặc Axit gây 65 DMG & chậm 40%", "Mở khóa qua Minigame 1"],
            ["Bannerman (Hiệu kỳ Hành quân)", "Hào quang Tốc độ", "Buff liên tục +20% DMG và +20% Move Speed quanh cờ", "Giúp quân phản ứng nhanh giữa 2 cánh"],
            ["Chaplain (Tuyên úy Thanh tẩy)", "Giải Hiệu ứng (Cleanse)", "Xóa hiệu ứng Slow & Burn, thêm +25 Giáp & +50 HP", "Khắc chế Đầm độc & Cầu lửa"],
            ["SupplyQuartermaster", "Tiếp tế & Reset Đánh", "Rải thùng tiếp tế hồi +55 HP & reset hồi chiêu đánh", "Tăng nhịp đánh cho HeavyKnight"],
            ["SupportThrower (Lính Lựu đạn)", "Khống chế & Tăng tốc", "Ném lựu đạn choáng 60 AoE DMG, stun 2.0s & +25% Speed", "Ngắt chiêu dồn quân cận chiến"],
        ],
        [4.0, 3.3, 5.5, 4.0],
    )

    b.h1("2.5. Quy luật Tăng tiến Theo Ngày & 5 Tiểu Boss Calamity Phá Đội hình (Beta 0.0.6)")
    b.p(
        "Trong phiên bản hợp nhất 0.0.6, chế độ Endless đạt đến độ hoàn thiện chiến thuật nhờ hai trụ cột mới: (1) Cơ chế tăng tiến đồng bộ mỗi bình minh: toàn bộ quái "
        "đang sống và mới sinh nhận thêm +100 HP, +10 Damage và +2.5 Armor mỗi ngày vượt qua ((Day - 1) * 100 HP), hiển thị trực tiếp trên thanh HUD đầu màn hình "
        "(ví dụ: DAY 4 [HORDE: +300 HP/+30 DMG] - BOSS IN 1 DAYS); (2) Hệ thống 5 Tiểu Boss Calamity thay phiên nhau xuất kích mỗi 5 ngày (Ngày 5, 10, 15, 20, 25...)."
    )
    b.p(
        "Khác với quái thông thường chỉ lao thẳng vào đánh cận chiến, cả 5 Tiểu Boss Calamity đều được lập trình như những cỗ máy phá vỡ đội hình (Formation-Breakers) "
        "có khả năng kháng thuốc nổ (Blast Resistance) và ép người chơi phải dàn quân phân tán thay vì gom một cục:"
    )
    b.bullet("Ngày 5 — Grave Titan Golem (7.500 HP, 75 ARM, 110 DMG)", "Dậm Seismic Quake Stomp mỗi 8s gây 85 DMG, hất văng quân cận chiến lùi 48u về thành và làm choáng 1.8s.")
    b.bullet("Ngày 10 — Abyssal Juggernaut Butcher (8.800 HP, 80 ARM, 130 DMG)", "Húc Cleave Charge mỗi 8.5s xé toạc chính diện và hất văng tuyến đầu dạt sang hai bên cánh ±45u.")
    b.bullet("Ngày 15 — Dread Revenant Warlord (7.000 HP, 85 ARM, 105 DMG)", "Xoay Blade Tempest mỗi 7.5s đẩy lùi đồng minh 55u và đặt lại thời gian vung vũ khí của họ.")
    b.bullet("Ngày 20 — Blight Behemoth Abomination (9.500 HP, 70 ARM, 100 DMG)", "Phun Caustic Slime Eruption mỗi 8s đẩy lùi 42u đồng thời rải độc làm chậm và rút máu liên tục.")
    b.bullet("Ngày 25 — Nether Void Colossus (11.000 HP, 90 ARM, 145 DMG)", "Hút quân lại bằng hố trọng lực mỗi 9s trước khi kích nổ Cataclysm hất văng 360 độ toàn đội hình.")

    b.h1("2.6. Phân tích Đường cong Cân bằng & Hệ quả Cộng hưởng Support")
    b.p(
        "Kiểm định toán học đối với Beta 0.2.0 phát hiện hai hiện tượng cân bằng thú vị: thứ nhất, do tốc độ tăng chỉ số Endless theo ngày ở Beta 0.0.6 mới là "
        "tuyến tính (+100 HP/ngày, dHP/dt = const), trong khi tổng sát thương của đội quân có 10 loại Support (WarDrummer +30% DMG, Bannerman +20% DMG, "
        "Quartermaster reset cooldown, Priest + Aegis bảo kê) tăng theo tích lũy, các người chơi giỏi thường đạt ngưỡng 'bão hòa hồi máu' (HPS > Enemy DPS) từ Ngày 10 trở đi. "
        "Chính phát hiện này là tiền đề để đến Beta 0.5.0 hệ số tăng trưởng Endless phải được nâng cấp lên cấp số nhân 1.75^day."
    )
    b.p(
        "Thứ hai, đòn Nova 999.999 DMG của Overlord Malakor ở Stage 1-10 có vùng nổ sát thương chết ngay lập tức nhưng ở Beta 0.0.4 chưa có vòng cảnh báo trên mặt đất đủ rõ, "
        "gây ức chế cho người chơi không kịp rút quân ngoài Assassin (lỗ hổng Time-To-React chỉ được vá dứt điểm bằng drawGroundTelegraphCircle tại Beta 0.4.0)."
    )

    b.h1("2.7. Ma trận Rủi ro & Kế hoạch Cải tiến từ Beta 0.2.0")
    b.table(
        ["Hạng mục Kiểm định", "Thực trạng ở Beta 0.2.0", "Đánh giá Chỉ số", "Hướng Khắc phục Tiếp nối"],
        [
            ["Độ khó Endless dài hạn", "Tăng tuyến tính +100 HP / +10 DMG mỗi ngày", "Dễ bão hòa sau Day 12", "Chuyển sang 1.75^(Day-1) & phá Lều Outpost ở 0.5.0"],
            ["Phản xạ Né chiêu Boss", "Nova 999k DMG thiếu vòng báo mặt đất 3D", "TTR quá ngắn cho người chơi", "Thêm Ground Telegraph 60u & 1.4s wind-up ở 0.4.0"],
            ["Khắc chế Không quân", "Undead đầu game ít đơn vị đánh xa hạ SkyRider", "Bất đối xứng trục Y", "Mở rộng Vampire bay & Skeleton Archer dày hơn ở 0.5.0+"],
            ["Chống Spam Bottom Deck", "Tối ưu bố cục nút lọc & lật trang dễ bấm", "Tốt, trực quan", "Mở rộng thêm Tab ULTIMATE và 2-row scroll ở 0.6.0–0.7.0"],
        ],
        [3.6, 5.2, 3.2, 4.8],
    )

    if tune.extra_level >= 1:
        b.h1("2.8. Phụ lục Kỹ thuật: Mô phỏng Toán học Tác chiến & Thông số Tiểu Boss")
        b.p(
            "Bảng tổng hợp định lượng dưới đây ghi nhận phương trình cân bằng áp dụng cho toàn bộ 5 Tiểu Boss Calamity và mô hình hồi phục cộng gộp của cụm Support "
            "khi triển khai theo đội hình tam giác (1 Tank + 2 Support + 2 Ranged)."
        )
        b.table(
            ["Chu kỳ Ngày Endless", "Hệ số Cộng HP", "Hệ số Cộng DMG", "Tổng Giáp", "Tiểu Boss Xuất hiện & Chiến thuật Khắc chế"],
            [
                ["Ngày 1 – 4", "+0 .. +300", "+0 .. +30", "+0 .. +7.5", "Khởi tạo Outpost Tent sớm; tích 2 Miner tại mỏ"],
                ["Ngày 5", "+400", "+40", "+10.0", "Grave Titan (7.900 HP) — Giữ cung thủ xa bán kính 48u"],
                ["Ngày 10", "+900", "+90", "+22.5", "Abyssal Butcher (9.700 HP) — Dùng HeavyKnight chặn mũi"],
                ["Ngày 15", "+1.400", "+140", "+35.0", "Dread Revenant (8.400 HP) — Tách nhóm để tránh Whirlwind"],
                ["Ngày 20", "+1.900", "+190", "+47.5", "Blight Behemoth (11.400 HP) — Mang Chaplain giải Slow/Poison"],
                ["Ngày 25", "+2.400", "+240", "+60.0", "Nether Colossus (13.400 HP) — Dùng AegisKnight giảm 50% sốc nổ"],
            ],
            [2.6, 2.4, 2.4, 2.0, 7.4],
        )

    if tune.extra_level >= 2:
        b.h1("2.9. Kiểm tra Tương thích Bộ điều khiển Camera 10x & Vùng an toàn Đạn đạo")
        b.p(
            "Khi người chơi phóng to tối đa 10.0x tại mép chiến trường Đông (X ~ 660), ma trận chiếu phối cảnh giữ nguyên zNear = 2.0f giúp không bị xén mất mô hình "
            "lính cận cảnh. Tuy nhiên, nếu vừa giữ RMB kéo camera vừa nhấp nhanh phát lệnh RTS, ngưỡng phân biệt kéo/click được chốt tại khoảng cách chuột > 6px "
            "(dragging threshold) trong main.cpp để triệt tiêu hoàn toàn lệnh đi nhầm khi xoay góc nhìn."
        )

    if tune.extra_level >= 3:
        b.h1("2.10. Tổng kết Đánh giá Chương 2 (Beta 0.2.0)")
        b.p(
            "Beta 0.2.0 chuyển hóa thành công trò chơi từ một nguyên mẫu thủ thành ngắn hạn thành hệ thống sinh tồn đa biến với Không quân, Đạn đạo vật lý, 10 lớp "
            "Support chuyên sâu và bộ 5 Tiểu Boss phá đội hình đầy tính thử thách."
        )

    b.end_chapter(2, "Hoàn tất thẩm định Beta 0.2.0 (hợp nhất 0.0.4 – 0.0.6)")


def build_chapter_03(b, tune):
    b.start_chapter(
        3,
        "CHƯƠNG 3  |  HỢP NHẤT BETA 0.0.7 – 0.0.9",
        "BETA 0.3.0 — MỞ RỘNG ĐÔ THỊ, ĐỘNG CƠ WAVE PVZ & BẢN GIAO HƯỞNG ÂM THANH TRUNG CỔ",
        "Đô thị 50+ công trình, Lọc UTF-8 trong UIRenderer, Bản đồ chiến dịch MTD3, Hợp đồng Hỗ trợ & Minigame, Realm 2-X, 10-Wave PvZ & Nhạc nền WAV 16-bit gốc.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.3.0 (HỢP NHẤT 0.0.7 – 0.0.9)",
        [
            "• Dựng Bản sắc Độc lập (IP & Aesthetic Independence): Tẩy sạch hoàn toàn nhạc nền MP3 và các banner thông báo kiểu PopCap PvZ, thay bằng nhạc giao hưởng WAV 16-bit gốc (*The King's Hearth* và *March of the Iron Crusaders*) kèm kèn tù và chiến trận.",
            "• Mở rộng Kiến trúc Đô thị & Tiến trình: Đại đô thị 620x560 với 50+ ngôi nhà Tudor phía sau tường thành, Bản đồ chiến dịch mở dần lãnh thổ (MTD3) và cổng chuyển sang Act 2 (Realm 2-X).",
            "• Hợp đồng Quân sự & Hệ 10 Wave Rời rạc: Cân đối luồng mở khóa qua Royal Armory Support Contracts + 2 Minigame thưởng quân, đồng thời chuẩn hóa chiến dịch theo cấu trúc 10 đợt quái rõ rệt.",
        ],
        theme="emerald",
    )

    b.h1("3.1. Đại Đô thị Trung cổ & Làm sạch Render Văn bản UI (Beta 0.0.7)")
    b.p(
        "Một cải tiến kỹ thuật quan trọng trong Beta 0.3.0 đến từ lớp UIRenderer (UI.hpp): trước đây, các chuỗi văn bản chứa ký tự UTF-8 nhiều byte như thanh kiếm chéo "
        "hay dấu gạch ngang dài (em-dash) bị hàm wglUseFontBitmapsA diễn giải sai thành chuỗi rác '::4' trên giao diện. Đội ngũ kỹ thuật đã bổ sung bộ lọc "
        "UIRenderer::sanitizeAscii thực thi quy đổi an toàn các chuỗi byte đặc biệt (em-dash -> '-', ký hiệu độ -> ' deg') và loại bỏ byte ngoài dải ASCII 32..126, "
        "cộng với hàm drawStringCentered giúp tên màn chơi dài trên Bản đồ Chiến dịch hiển thị tròn trịa trong khung 136px mà không bị cắt cụt dấu chấm lửng."
    )
    b.p(
        "Về mặt cảnh quan 3D, khu vực phía Tây tường thành được mở rộng từ 330u lên 620x560u (X = -340..-920, Z = -270..+270), hình thành 3 phân khu rõ rệt: "
        "Khu Cổng Đông, Khu Chợ & Tu viện Trung tâm, và Khu Quý tộc Thành Tây với hơn 50 ngôi nhà Tudor nửa gỗ mái ngói rực rỡ, đèn cửa sổ hắt sáng, ống khói "
        "tỏa khói, vườn cây sồi/thông và tường bao quanh có 9 tháp canh chóp nhọn. Hai bên hành lang chiến trận (Z = ±190..240 và Z = ±105) được phủ thảm thực vật "
        "xanh thẫm tự nhiên mà không che khuất khu vực thả quân."
    )

    b.h1("3.2. Bản đồ Chiến dịch Tương tác & Định dạng Lưu trữ MTD3")
    b.p(
        "CampaignMap.hpp được viết lại theo cơ chế mở khóa tuần tự: người chơi bắt đầu từ Stage 1-1; các màn kế tiếp bị khóa bằng huy hiệu sắt tối màu [LOCKED] cùng "
        "đường hành quân nét đứt, trong khi màn tiên phong (Frontier Stage) phát sáng vòng xung vàng rực rỡ để dẫn dắt thị giác. Toàn bộ tiến độ chiến dịch được ghi vào "
        "cấu trúc save nhị phân định dạng MTD3 (0x4D544433), đồng thời thanh Header của Bản đồ Chiến dịch được căn chỉnh toán học chính xác (tiêu đề ở chính giữa, "
        "< MAIN MENU bên trái, ROYAL MINIGAMES / ENDLESS SURVIVAL bên phải) triệt tiêu lỗi đè chữ ở mọi độ phân giải."
    )

    b.h1("3.3. Hợp đồng Hỗ trợ, Phần thưởng Minigame & Chuyển giao Realm 2-X (Beta 0.0.8)")
    b.p(
        "Thay vì mở sẵn toàn bộ 10 đơn vị Support ngay từ đầu, Beta 0.3.0 buộc người chơi phải ký Hợp đồng Quân sự tại Royal Armory (UpgradeMenu.hpp) bằng điểm CR "
        "tích lũy: Holy Priest (450 CR), Shield Smith (600 CR), Aegis Knight (850 CR) và Divine Chaplain (1.100 CR). Độc đáo hơn, hai đơn vị chiến lược là Alchemist "
        "và War Drummer được gắn làm phần thưởng độc quyền khi hoàn thành Minigame 1 (Rolling Powder Kegs) và Minigame 2 (Bone Sniper Drill), qua đó biến các "
        "minigame thành mắt xích có giá trị thực dụng trong tiến trình phát triển sức mạnh."
    )
    b.p(
        "Trên thanh Deck chiến đấu, các thẻ chưa mở khóa hiển thị nhãn trạng thái rõ ràng ([SHOP], [MINI 1], [MINI 2]) kèm cảnh báo hướng dẫn nếu bấm nhầm. "
        "Khi chinh phục thành công Stage 1-10 (đánh bại Overlord Malakor), màn hình chiến thắng mở nút chuyển tiếp chuyên biệt [PROCEED TO REALM 2-X (THE SHADOW REALM) ->], "
        "đưa chiến dịch sang Act 2 với luật 'Awakening Rule' ở Stage 2-1: tung ra Flag Wave ngay ở Đợt 1 gồm 22 chiến binh giáp nặng thay vì đợi tới giữa trận."
    )

    b.h1("3.4. Động cơ Wave Rời rạc kiểu PvZ & Ngưỡng Dọn Quái 70%")
    b.p(
        "Trước Beta 0.0.8, Undead sinh ra liên tục theo dòng chảy đều đặn khiến nhịp trận thiếu các cao trào. Động cơ Wave Engine mới chia mỗi màn chơi thành 10 đợt "
        "rời rạc (Discrete Waves): hệ thống kích hoạt đồng hồ đếm ngược 5.0 giây chuẩn bị đợt kế tiếp ngay khi 70% số quái trong đợt hiện tại bị tiêu diệt (hoặc hết thời lượng wave). "
        "Trên đỉnh màn hình là thanh Tiến độ Cờ Phất (Flag Progress Bar) chạy từ phải sang trái: Stage 1-1..1-4 có 1 Cờ tại Wave 10, còn từ Stage 1-5 trở đi có 2 Cờ tại "
        "Wave 5 và Wave 10, đánh dấu những làn sóng tổng tiến công quy mô lớn."
    )

    b.h1("3.5. Bộ Tổng hợp Âm thanh PCM Tự thân & Bản Giao hưởng Trung cổ (Beta 0.0.9)")
    b.p(
        "Bước ngoặt lớn về bản sắc của Beta 0.3.0 là việc gỡ bỏ hoàn toàn các tệp âm thanh vay mượn (chooseyourseeds.mp3, day.mp3, crazydave.mp3, loonboon.mp3, battle_music.mp3) "
        "cùng dòng thông báo hoạt hình 'A HUGE WAVE OF UNDEAD IS APPROACHING!'. Thay vào đó, lớp SoundSynthesizer trong Audio.hpp tự tổng hợp hai bản nhạc nền 16-bit PCM "
        "mang âm hưởng Trung cổ thuần khiết:"
    )
    b.bullet(
        "Bản nhạc 1 — 'The King's Hearth' (Chủ đề Menu & Đô thị — medieval_menu.wav)",
        "Soạn ở điệu thức D Dorian trang nghiêm, phối khí bằng hợp âm rải đàn Lute/Gittern Trung cổ, giai điệu sáo gỗ Recorder, âm nền trầm Organ Bourdon (D2 + A2) "
        "và trống tabor cung đình nhẹ nhàng.",
    )
    b.bullet(
        "Bản nhạc 2 — 'March of the Iron Crusaders' (Chủ đề Chiến trường — medieval_battle.wav)",
        "Soạn ở giọng Rê thứ (D minor) dồn dập với trống trận Thập tự chinh, hồi timpani quân hành, bè trầm cello/viol móc kép 16th-note, tiếng đe sắt nện thép "
        "và hồi kèn đồng chiến thắng vang dội.",
    )
    b.bullet(
        "Hiệu ứng Dự phòng Tổng hợp Tự động & Kèn Tù và (Procedural Synthesis Fallback)",
        "Audio.hpp tích hợp bộ tổng hợp sóng trực tiếp trên RAM nếu tệp WAV thiếu trên đĩa cứng; đồng thời mọi đợt Flag Wave đều được báo hiệu bằng tiếng kèn đồng "
        "SoundSynthesizer::playWarHorn kết hợp cờ đỏ rung trên thanh tiến độ thay vì chữ nhấp nháy.",
    )

    b.table(
        ["Thành tố Âm thanh / Nhịp trận", "Thông số Kỹ thuật (Beta 0.3.0)", "Tác nhân Kích hoạt", "Giá trị Trải nghiệm"],
        [
            ["The King's Hearth", "16-bit PCM WAV, D Dorian (Lute, Flute, Organ, Tabor)", "MainMenu, Map, Armory, Casino, Codex", "Xây dựng không khí cung đình Trung cổ uy nghi"],
            ["March of the Iron Crusaders", "16-bit PCM WAV, D Minor (War Drums, Cello, Horn)", "Battlefield & Minigames", "Tăng nhịp tim chiến đấu, tách biệt hoàn toàn IP gốc"],
            ["SoundSynthesizer::playWarHorn", "Sóng tổng hợp đồng cộng hưởng tần số thấp", "Đầu mỗi Flag Wave (Wave 5 / 10)", "Thay thế banner chữ gây rối mắt trên giao diện"],
            ["PvZ 10-Wave Kill Threshold", "Kích wave mới sau 5.0s khi giết >= 70% quái đợt", "GameManager::update()", "Tạo khoảng nghỉ thu hoạch vàng cho Miner trước cờ lớn"],
            ["Stage 2-1 Awakening Swarm", "Wave 1 Flag tung 22 Armored Undead ngay đầu màn", "Bắt đầu Stage 2-1 (Realm 2-X)", "Tạo cú sốc độ khó đầu Act 2 buộc phòng ngự chủ động"],
        ],
        [4.0, 4.8, 3.8, 4.2],
    )

    b.h1("3.6. Hệ quả Kỹ thuật: Cảnh báo về Khóa chết Đàn Va chạm (Unit Deadlock) tại Cầu hẹp")
    b.p(
        "Mặc dù Beta 0.3.0 nâng tầm thẩm mỹ và nhịp độ trận đấu vượt bậc, việc tăng mật độ quái lên 22 đơn vị giáp nặng ở Stage 2-1 và gia tăng độ đông của 50+ công trình "
        "đô thị đã bộc lộ hai điểm nghẽn: (1) Ở phía Tây, vẽ hơn 50 ngôi nhà qua Immediate Mode ngốn đáng kể chu kỳ giao tiếp driver CPU-GPU; (2) Khi 10–15 quân phòng thủ "
        "của người chơi cùng tiến ra cổng hẹp gặp đàn 22 quái tràn vào, tổng vector lực đẩy Boids cộng dồn vô tình triệt tiêu đúng bằng vận tốc hành quân, dẫn tới trạng thái "
        "'đóng băng giả tĩnh' (unit march deadlock) khiến lính đứng im dậm chân gần vạch xuất phát. Vấn đề này trở thành động lực trực tiếp cho cơ chế De-Stuck ở Beta 0.4.0."
    )

    b.table(
        ["Hạng mục Đánh giá", "Trạng thái Hoàn thiện ở Beta 0.3.0", "Chỉ số Rủi ro", "Kế hoạch Nâng cấp Tiếp theo"],
        [
            ["Chủ quyền Âm thanh (Audio IP)", "100% WAV & Synthesizer tự xây, xóa sạch MP3 cũ", "Thấp", "Nâng cấp lên bộ trộn đa kênh waveOut 44.1 kHz (0.7.0) và OST Nhật (0.10.0)"],
            ["Hiển thị Chữ UI (ANSI Raster)", "Loại bỏ rác UTF-8 qua sanitizeAscii()", "Trung bình", "Vẫn không vẽ được tiếng Việt/Unicode; ghi nhận ở Chương 11"],
            ["Độ mượt Tách đàn Đám đông", "Xuất hiện kẹt marching deadlock ở cửa ải đông quân", "Cao", "Bổ sung bộ đếm marchStuckTimer 0.7s và mở 2 cổng Act 2 ở Beta 0.4.0"],
            ["Cân bằng Kinh tế Hỗ trợ", "Khóa 4 Support bằng CR + 2 Support bằng Minigame", "Thấp", "Chuyển sang Silver Coins & mở theo màn ở Beta 0.7.0"],
        ],
        [3.6, 5.2, 2.6, 5.4],
    )

    if tune.extra_level >= 1:
        b.h1("3.7. Phụ lục Kiểm chứng Chuyên sâu: Danh sách Hợp đồng & Lịch trình Wave Beta 0.3.0")
        b.p(
            "Bảng kiểm kê chi tiết dưới đây đối chiếu toàn bộ cấu trúc định danh (enum/fields) trong UpgradeManager.hpp và CampaignMap.hpp ở mốc phát hành Beta 0.3.0, "
            "làm rõ ranh giới mở khóa bằng tiến độ màn chơi so với mở khóa bằng điểm thưởng CR."
        )
        b.table(
            ["Thực thể / Mốc Chiến dịch", "Điều kiện Mở khóa (Beta 0.3.0)", "Biến Trạng thái C++", "Vai trò Chiến thuật Trọng yếu"],
            [
                ["Holy Priest", "Royal Armory: 450 CR", "isPriestPurchased", "Hồi máu liên tục 3 mục tiêu yếu nhất"],
                ["Shield Smith", "Royal Armory: 600 CR", "isShieldSmithPurchased", "Tạo vùng +35 Giáp cố định bán kính 70u"],
                ["Aegis Knight", "Royal Armory: 850 CR", "isAegisKnightPurchased", "Giảm 50% sát thương nhận cho đồng minh"],
                ["Divine Chaplain", "Royal Armory: 1.100 CR", "isChaplainPurchased", "Giải hiệu ứng bất lợi & đẩy lùi Undead"],
                ["Grand Alchemist", "Thắng Minigame 1: Powder Kegs", "isAlchemistUnlocked", "Vừa hồi máu đội mình vừa ném axit trừ giáp địch"],
                ["Royal War Drummer", "Thắng Minigame 2: Bone Sniper", "isWarDrummerUnlocked", "Tăng +45% DMG và +35% tốc đánh cụm chủ lực"],
                ["Realm 2-X (Stage 2-1..2-10)", "Chinh phục Stage 1-10 Overlord", "maxUnlockedStage >= 10", "Mở bản đồ Shadow Realm với Wave 1 Flag 22 quái"],
            ],
            [3.6, 4.4, 3.8, 5.0],
        )

    if tune.extra_level >= 2:
        b.h1("3.8. Phân tích Nhịp Sóng Tâm lý Học Giữa 70% Kill Threshold & Chu kỳ Khai khoáng")
        b.p(
            "Con số ngưỡng 70% (waveKilledUndead >= 0.7 * waveTotalUndead) được chọn nhằm tránh hai thái cực gây ức chế: nếu đặt ngưỡng 100%, một con Zombie Archer đứng kẹt xa "
            "có thể làm treo vĩnh viễn thời gian chờ đợt mới; ngược lại, nếu sinh quái theo đồng hồ cứng mà không xét tiến độ tiêu diệt, người chơi chậm tay sẽ bị hai đợt dồn đè "
            "chỉ trong vài giây. Nhờ ngưỡng 70% kèm bộ đếm trễ 5.0 giây, nhịp trận luôn giữ được biên độ thở đủ để thợ mỏ hoàn thành chu trình quay về kho vàng."
        )

    if tune.extra_level >= 3:
        b.h1("3.9. Kết nối Kiến trúc từ Beta 0.3.0 sang Beta 0.4.0")
        b.p(
            "Từ nền tảng bản đồ và âm thanh độc lập của Beta 0.3.0, mọi mảnh ghép còn thiếu để trò chơi đạt chuẩn hành động 3D mượt mà đều nằm ở khâu động học khớp xương, "
            "ánh sáng nổi khối và hệ thống mở rộng Act 2 — những bài toán được giải quyết triệt để trong Chương 4 (Beta 0.4.0)."
        )

    b.end_chapter(3, "Hoàn tất thẩm định Beta 0.3.0 (hợp nhất 0.0.7 – 0.0.9)")
