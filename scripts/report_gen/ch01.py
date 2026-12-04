# -*- coding: utf-8 -*-
"""Chương 1: BETA 0.1.0 (Hợp nhất Beta 0.0.1 – 0.0.3) — Chuyên khảo 24 trang."""


def build_chapter_01(b, tune):
    b.start_chapter(
        1,
        "CHƯƠNG 1  |  HỢP NHẤT BETA 0.0.1 – 0.0.3",
        "BETA 0.1.0 — NỀN TẢNG THÀNH TRÌ 3D OPENGL, HỆ THỐNG RTS & TỔ HỢP SÒNG BẠC HOÀNG GIA",
        "Kiến tạo engine Win32/OpenGL 3D bản địa không phụ thuộc engine thương mại, pháo kích tường thành, kinh tế cống nạp vàng, tổ hợp 6 trò chơi Royal Casino, tách đàn Boids, điều khiển RTS kiểu Age of Empires và chuẩn hóa 100% tiếng Anh.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.1.0 (HỢP NHẤT BETA 0.0.1, 0.0.2 & 0.0.3 MILESTONES A/B/C)",
        [
            "• Sứ mệnh Kiến trúc: Xây dựng một trò chơi thủ thành 3D kết hợp chiến thuật thời gian thực (Tower Defense + AoE RTS) bằng C++17 thuần trên Win32 API và OpenGL cổ điển, đóng gói thành tệp thực thi duy nhất HvU.exe.",
            "• Ba Mốc Hợp nhất: (0.0.1) Pháo đài công thành & cống nạp 25G/5s; (0.0.2) Tổ hợp 6 game Royal Casino + địa hình 3D sương mù/bóng tiếp xúc; (0.0.3 Milestones A–C) Chu kỳ 25s, Đột phá Sunfire Lv.10, Kinh tế khắc khổ Tier 1–40, Liar's Den Poker, Ngựa 3D giải phẫu, Boids chống kẹt và Marquee Box-Select.",
            "• Tệp nguồn Trọng tâm: main.cpp, build.bat, resource.rc, Common.hpp, Renderer3D.hpp, Models.hpp, Unit.hpp, GameManager.hpp, Casino.hpp, UpgradeManager.hpp, UI.hpp.",
        ],
        theme="gold",
    )

    b.h1("1.1. Bối cảnh Ra đời & Triết lý Kỹ thuật Thuần Bản địa (Zero-Dependency Native Engine)")
    b.p(
        "Phiên bản Beta 0.1.0 đánh dấu bước hình thành toàn diện của dự án Human vs Undead từ những dòng mã thử nghiệm đầu tiên ở Beta 0.0.1 đến lúc định hình rõ "
        "ba lớp trò chơi (Gameplay Loop — Meta Economy — 3D World Engine) tại Beta 0.0.3 Milestone C. Quyết định mang tính nền tảng của toàn dự án là từ bỏ "
        "các game engine thương mại như Unity hoặc Unreal để xây dựng trực tiếp trên Win32 API và OpenGL cố định (Fixed-Function Pipeline qua opengl32.dll và glu32.dll). "
        "Lựa chọn này mang lại hai lợi thế tức thì: dung lượng bản phân phối siêu nhẹ chỉ vài megabyte từ một file HvU.exe duy nhất và toàn quyền kiểm soát từng chu kỳ "
        "vòng lặp vật lý, bộ nhớ heap, lẫn lời gọi vẽ phần cứng mà không bị lớp garbage collector hay runtime ngoài can thiệp."
    )
    b.p(
        "Ở bản sơ khai Beta 0.0.1, bài toán trọng tâm là thiết lập vòng phản hồi cơ bản giữa một pháo đài đứng trấn phía Tây và làn sóng Xác sống tràn từ phía Đông. "
        "Người chơi tương tác qua súng cối phòng thành bắn đạn cầu vồng và triệu hồi bộ binh phòng ngự dựa trên nguồn vàng cống nạp cố định 25 Gold mỗi 5 giây cùng "
        "tiền thưởng hạ gục mục tiêu. Dù tạo được cảm giác thủ thành nhanh gọn, mô hình thử nghiệm 0.0.1 bộc lộ ngay tính đơn điệu do sân chơi phẳng, lính đánh nhau "
        "xếp chồng lên cùng một tọa độ và nền kinh tế nhanh chóng bão hòa sau vài phút giao tranh."
    )
    b.p(
        "Chính từ những quan sát thực nghiệm đó, Beta 0.0.2 và ba cột mốc liên tiếp A–B–C của Beta 0.0.3 đã được triển khai để chuyển hóa trò chơi: nâng cấp mặt trận "
        "thành chiến trường 3D giàu chiều sâu thị giác, đưa Đô thị Trung cổ làm hậu phương bảo vệ, nhúng sòng bạc Hoàng gia 6 trò chơi làm nguồn thu CR phụ trợ, "
        "siết chặt kỷ luật kinh tế khai mỏ, tái tạo mô hình kỵ binh giải phẫu học và bổ sung bộ điều khiển vi mô RTS cho phép khoanh vùng chọn quân như Age of Empires."
    )

    b.h1("1.2. Kiến trúc Cửa sổ Win32, Vòng lặp Thời gian thực & Không gian Tọa độ 3D")
    b.p(
        "Bộ khung vận hành của Beta 0.1.0 khởi động từ điểm vào WinMain trong main.cpp. Thay vì sử dụng vòng lặp GetMessage() có tính chất chặn luồng (blocking) vốn phù hợp "
        "cho phần mềm văn phòng, game triển khai vòng lặp PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) chạy liên tục ở tốc độ khung hình tối đa được điều tiết bằng bước "
        "thời gian dt = min(rawDt, 0.05f) nhằm chống hiện tượng nhảy bước vật lý (tunneling) nếu cửa sổ bị kéo giữ hoặc giật lag hệ điều hành."
    )
    b.p(
        "Ngay từ Beta 0.0.2, thủ tục tạo cửa sổ ưu tiên chế độ Borderless Fullscreen theo kích thước màn hình desktop truy xuất qua GetSystemMetrics(SM_CXSCREEN) và "
        "GetSystemMetrics(SM_CYSCREEN), xóa bỏ viền WS_CAPTION khi ở chế độ toàn màn hình nhưng vẫn hỗ trợ Alt+F11 để chuyển đổi qua lại sang chế độ cửa sổ khi cần. "
        "Ngữ cảnh OpenGL được khởi tạo qua PIXELFORMATDESCRIPTOR chuẩn 32-bit màu, 24-bit Depth Buffer (bắt buộc cho z-buffering 3D không bị z-fighting) và Double Buffering "
        "(PFD_DOUBLEBUFFER) với lệnh SwapBuffers(hDC) cuối mỗi khung hình."
    )
    b.p(
        "Một chi tiết kỹ thuật quan trọng trong cấu hình biên dịch build.bat là bộ cờ tối ưu hóa g++: -Os -s -fno-rtti -fno-exceptions -mwindows -std=c++17. "
        "Việc tắt RTTI và C++ Exceptions không chỉ thu nhỏ đáng kể kích thước nhị phân của tệp HvU.exe mà còn ép toàn bộ kiến trúc phải dựa vào kiểm tra biên tường minh "
        "(explicit bounds clamping như std::clamp) và các struct POD/vector thay cho cây kế thừa đa hình phức tạp vốn tốn vtable lookup trong vòng lặp mô phỏng."
    )
    b.code_block(
        "Kiến trúc Vector 3D, Màu sắc & Chiếu Tọa độ Chiến trường (Common.hpp / main.cpp)",
        [
            "struct Vec3 {",
            "    float x, y, z;",
            "    Vec3() : x(0), y(0), z(0) {}",
            "    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}",
            "    float lengthSq() const { return x*x + y*y + z*z; }",
            "    float length() const { return std::sqrt(lengthSq()); }",
            "    Vec3 normalized() const { float l = length(); return (l > 0.0001f) ? Vec3(x/l, y/l, z/l) : Vec3(0,0,0); }",
            "    static float distance(const Vec3& a, const Vec3& b) { return (a - b).length(); }",
            "};",
            "// Dự phóng chữ sát thương 3D nổi trực tiếp trên đầu mục tiêu bị đánh (Beta 0.0.3C):",
            "gluProject(ft.worldPos.x, ft.worldPos.y, ft.worldPos.z, modelview, projection, viewport, &winX, &winY, &winZ);",
            "float screenY = (float)g_windowHeight - (float)winY;",
        ],
    )
    b.p(
        "Về quy ước trục tọa độ thế giới (World Space): gốc tọa độ theo trục X đặt xung quanh khu vực hào thành và tường thành Dave; nửa âm (-X) chứa Tường thành "
        "và toàn bộ Đô thị Trung cổ phương Tây; nửa dương (+X) trải dài về phía Đông là khu bãi chiến trường bùn đất nơi đặt mỏ vàng, làn hành quân và cổng sinh quái. "
        "Trục Y thẳng đứng biểu thị độ cao công trình, tầm vươn đạn pháo cầu vồng và độ nảy khi chiến đấu, còn trục Z biểu thị bề rộng chiến tuyến Bắc (-Z) đến Nam (+Z)."
    )

    b.h1("1.3. Đường ống Kết xuất OpenGL 3D, Ánh sáng Vật liệu & Sương mù Khí quyển")
    b.p(
        "Phân hệ Renderer3D trong src_cpp/Renderer3D.hpp đóng vai trò cầu nối trực tiếp với OpenGL Fixed-Function Pipeline. Mỗi khung hình được phân chia rạch ròi thành "
        "hai pha kết xuất nối tiếp: Pha 1 thiết lập chiếu phối cảnh 3D qua Renderer3D::setup3DProjection(w, h, 44.0f) với zNear = 2.0f, bật kiểm tra độ sâu GL_LEQUAL, "
        "bật chuẩn hóa vector pháp tuyến GL_NORMALIZE (bắt buộc vì các khối hộp và hình trụ được co giãn phi đồng nhất qua glScalef) và chế độ nội suy ánh sáng mượt GL_SMOOTH; "
        "Pha 2 tắt GL_DEPTH_TEST, tắt ánh sáng và chuyển ma trận sang chiếu trực giao 2D glOrtho(0, w, h, 0, -1, 1) qua setup2DProjection để vẽ HUD, thanh tiến độ và Menu."
    )
    b.p(
        "Điểm đột phá thị giác từ Beta 0.0.2 là chuyển chiến trường từ mặt phẳng đơn sắc sang địa hình bùn đất 3D nhấp nhô nhẹ kết hợp bóng đổ tiếp xúc dưới chân đơn vị "
        "(contact shadows) và sương mù tuyến tính GL_FOG_MODE = GL_LINEAR màu lam xám {0.08f, 0.11f, 0.16f}. Phối hợp với nguồn sáng hướng mặt trời GL_LIGHT0 và "
        "ánh sáng điểm lập lòe theo hàm sin(g_globalTime * 12) tại hai ngọn đuốc cổng thành, bề mặt giáp sắt và vàng ròng trên giáp trụ tạo được độ tương phản specular "
        "rõ rệt ngay cả khi không sử dụng pixel shader hiện đại."
    )
    b.p(
        "Ngoài ra, hệ thống còn xây dựng bộ đệm tra cứu lượng giác đơn vị (getUnitCircle) lưu trữ sẵn bảng cos/sin cho tối đa 32 phân đoạn (MAX_CACHED_SEGS = 32), "
        "tránh hoàn toàn việc gọi std::cos và std::sin hàng nghìn lần bên trong vòng lặp dựng hình trụ, hình nón và vòng tròn hiệu ứng mỗi khung hình."
    )

    b.table(
        ["Thành phần Pipeline 3D", "Tham số OpenGL Thực thi", "Tệp / Phương thức", "Hiệu quả Thị giác & Giới hạn"],
        [
            ["Ma trận Phối cảnh", "glFrustum theo aspect = w/h, fov = 44°–45°, zNear = 2.0f", "Renderer3D::setup3DProjection", "Bảo toàn tỷ lệ khối hộp 3D ở mọi độ phân giải màn hình"],
            ["Chiếu Trực giao 2D (HUD)", "glOrtho(0, w, h, 0, -1, 1), tắt Depth & Lighting", "Renderer3D::setup2DProjection", "Cho phép vẽ nút bấm, thẻ quân và thanh HP chính xác từng pixel"],
            ["Mô hình Ánh sáng Nền", "GL_LIGHT_MODEL_AMBIENT {0.28, 0.30, 0.35} + LOCAL_VIEWER", "Renderer3D::setup3DProjection", "Tăng tính chính xác của điểm lóe sáng specular theo góc nhìn"],
            ["Sương mù Khí quyển", "GL_LINEAR, GL_FOG_HINT = GL_FASTEST, màu lam xám tối", "Renderer3D::enableAtmosphericFog", "Tạo cảm giác chiến địa u ám và che mờ đường chân trời xa"],
            ["Vật liệu Màu trực tiếp", "GL_COLOR_MATERIAL (GL_AMBIENT_AND_DIFFUSE)", "Renderer3D::setup3DProjection", "Giảm số lần gọi glMaterialfv bằng cách dùng glColor trực tiếp"],
            ["Bảng Tra Cứu Hình tròn", "Mảng tĩnh cos/sin tối đa 32 phân đoạn mỗi vòng tròn", "Renderer3D::getUnitCircle", "Triệt tiêu hàm lượng giác trong đường ống dựng hình 3D"],
            ["Font Bitmap WGL", "CreateFontA (Segoe UI) + wglUseFontBitmapsA(32..126)", "UIRenderer::initFonts", "Rất nhanh nhưng chỉ hỗ trợ bảng mã ANSI ASCII, không có tiếng Việt"],
        ],
        [3.8, 4.8, 3.8, 4.4],
    )

    b.h1("1.4. Hệ thống Phòng thủ Pháo đài, 5 Cung thủ Tường thành & Đột phá Sunfire Lv.10")
    b.p(
        "Trong triết lý thiết kế của Human vs Undead, Bức tường thành của Dave không phải một thanh máu thụ động chờ bị phá như nhiều game thủ thành khác, mà là "
        "một pháo đài hỏa lực đa tầng. Ở Beta 0.0.1, tường thành trang bị súng cối công thành bắn đạn đá nổ cầu vồng (ArtilleryShot) vào cụm quân địch. Đến Milestone A "
        "của Beta 0.0.3, lớp phòng ngự tường thành được mở rộng toàn diện trên ba phương diện: hỏa lực bắn tỉa tự động, vật phẩm ném tức thì và cơ chế thăng hoa pháo đài."
    )
    b.bullet(
        "5 Cung thủ Hoàng gia Thường trực (Permanent Rampart Archers)",
        "Ngay từ Cấp độ 0, mặt thành bố trí cố định 5 cung thủ đứng dọc lan can đá, tự động ngắm bắn mọi Undead tiến vào tầm 40–50m với sát thương gốc 30 DMG. "
        "Mỗi khi nâng cấp Tường thành trong Citadel Exchange, số mũi tên bắn mỗi loạt của mỗi cung thủ tăng từ 1 lên tối đa 5 mũi, cho phép giải phóng đồng loạt "
        "tối đa 25 mũi tên trong một chu kỳ công kích phủ rộng các làn tiếp cận.",
    )
    b.bullet(
        "Thùng Thuốc nổ Phát nổ Tức thì (Instant Barrel Detonation)",
        "Thay đổi quan trọng ở Beta 0.0.3A: các thùng thuốc nổ ném từ trên thành (ThrownBarrel) không còn nằm im chờ xác sống dẫm phải nữa mà phát nổ ngay khoảnh khắc "
        "tiếp đất, tung ra vụ nổ 1.800 sát thương diện rộng (AoE) kèm vòng xung kích lửa. Điều này biến Barrel thành công cụ phản ứng nhanh cực kỳ sắc bén để chặt đứt "
        "những mũi xung phong nguy hiểm nhất.",
    )
    b.bullet(
        "Đột phá Pháo đài Mặt trời Cấp 10 (Celestial Sunfire Bastion Breakthrough)",
        "Trần nâng cấp Tường thành nâng lên Level 10. Khi chạm mốc Lv.10, người chơi mở khóa nút Đột phá Thần thánh biến bức tường đá xám thành Pháo đài Ánh sáng Sunfire: "
        "cộng vĩnh viễn +6.000 Castle Max HP, +160 Giáp và nâng cấp vũ khí cho toàn bộ 5 cung thủ thành Cung Thánh quang bắn tên xuyên giáp 100 sát thương.",
    )

    b.table(
        ["Thành phần Thành trì", "Cấp độ Cơ bản (Lv.0)", "Khi Nâng cấp Dần (Lv.1..9)", "Đột phá Sunfire Bastion (Lv.10)"],
        [
            ["Sinh lực Tường thành", "CASTLE_MAX_HP gốc", "+650 Max HP mỗi cấp tường", "Cộng thêm +6.000 Max HP cố định"],
            ["Giáp Tường thành", "0 Armor", "+24 Armor mỗi cấp tường", "Cộng thêm +160 Armor cố định"],
            ["Số lượng Cung thủ", "5 Cung thủ đứng lan can", "5 Cung thủ thường trực", "5 Cung thủ Thánh quang (Holy Sunfire Bow)"],
            ["Số Tên mỗi Loạt", "1 mũi / cung thủ (tổng 5)", "Tăng dần lên 5 mũi / người (tổng 25)", "Bắn tên ánh sáng xuyên giáp 100 DMG"],
            ["Súng cối & Thùng nổ", "Ném đá + Thùng mìn trễ", "Nổ 1.800 AoE tức thì khi chạm đất", "Phối hợp giữ cổng cực hiệu quả trước Tank"],
        ],
        [3.6, 3.8, 4.6, 4.8],
    )

    b.h1("1.5. Tổ hợp Sòng bạc Hoàng gia (Royal Casino Suite) & Tâm lý học Liar's Den")
    b.p(
        "Beta 0.0.2 đưa vào trò chơi một phân hệ phụ trợ hiếm thấy trong dòng game Tower Defense: Tổ hợp Sòng bạc Hoàng gia (src_cpp/Casino.hpp), được mở rộng thêm "
        "trò thứ 6 tại Beta 0.0.3A. Bên cạnh chức năng thư giãn giữa các trận đánh căng thẳng, Casino đóng vai trò máy khuếch đại rủi ro tài chính cho đơn vị tiền tệ meta (CR)."
    )
    b.p(
        "Sáu trò chơi được xây dựng đầy đủ quy tắc toán học và giao diện đồ họa OpenGL 2D/3D riêng biệt gồm: (1) Royal 3D Slots — máy quay 3 guồng biểu tượng Hoàng gia; "
        "(2) Blackjack 21 — đánh bài rút lá đọ điểm với chủ sòng Dave; (3) European Roulette — vòng quay 37 ô số từ 0 đến 36 hỗ trợ cược đơn, đỏ/đen, chẵn/lẻ và hàng; "
        "(4) Craps Dice — gieo hai con xúc xắc vật lý kiểm tra Come-Out 7/11 và chu kỳ Point; (5) Trebuchet Crash — biểu đồ bội số căng dây máy bắn đá tăng dần trước điểm đứt "
        "ngẫu nhiên; và (6) The Liar's Den — bàn Texas Hold'em Poker 10 vòng căng não."
    )
    b.p(
        "Cơ chế đặc biệt của The Liar's Den nằm ở đường cong xác suất phi đối xứng: 3 vòng đầu (Rounds 1–3) có tỷ lệ chia bài thuận giúp người chơi dễ dàng thắng liên hoàn "
        "và dồn chip; nhưng kể từ Vòng 4 đến Vòng 10 tranh hũ 50.000 CR, ba đối thủ thế giới ngầm kích hoạt hành vi thông đồng và tráo bài dưới bàn, ép xác suất chiến thắng "
        "của người chơi xuống gần bằng 0. Thiết kế này mang hàm ý châm biếm tâm lý 'càng ăn sớm càng lún sâu' trong cờ bạc. Đồng thời, tính năng gửi tiết kiệm tại Ngân hàng "
        "ban đầu trả lãi kép 5% mỗi trận thắng (0.0.2) đã gây ra sai lệch kinh tế nghiêm trọng buộc Milestone B phải cải tổ."
    )

    b.table(
        ["Trò chơi Casino", "Thuật toán & Trạng thái C++", "Cơ cấu Thưởng", "Vấn đề Kinh tế Phát sinh (0.0.2 -> 0.0.3B)"],
        [
            ["Royal 3D Slots", "3 trục quay độc lập, dừng theo pha thời gian", "x2 -> x25 tiền cược", "Dễ farm không giới hạn nếu không kẹp trần cược"],
            ["Blackjack 21", "Bộ bài chuẩn 52 lá xáo bằng std::shuffle / rand()", "1:1 thường; 3:2 Blackjack", "Có thể hủy/reset ván khi thua sâu ở bản đầu"],
            ["European Roulette", "37 ô (0 xanh lá, 1–36 xen kẽ đỏ/đen)", "35:1 số đơn; 1:1 đỏ/đen", "Biến động vốn cực lớn, kích thích người chơi gỡ gạc"],
            ["Craps Dice", "Mô phỏng góc quay & nảy của 2 khối xí ngầu 3D", "Trả theo bảng Come-Out/Point", "Tỷ lệ nhà cái thấp ~1.4% ở cược Pass Line"],
            ["Trebuchet Crash", "Sinh điểm gãy (crash point) nghịch đảo phân phối mũ", "Rút trước khi đứt nhân hệ số", "Bẫy auto-rút non an toàn ở mức 1.05x"],
            ["The Liar's Den Hold'em", "4 tụ, đánh giá 5/7 lá; Round 4–10 kích hoạt AI bịp", "Jackpot 50.000 CR (Round 10)", "Khắc họa bẫy tâm lý cờ bạc; gần như bất khả thắng Vòng 10"],
            ["Royal Bank Savings", "Tính cổ tức mỗi lần chiến thắng màn Campaign", "Ban đầu 5% không trần -> O(1.05^n)", "Hạ gấp xuống 1.5% có trần +45 CR/trận ở Beta 0.0.3B"],
        ],
        [3.6, 4.8, 3.6, 4.8],
    )

    b.h1("1.6. Kỷ luật Kinh tế Khắc khổ (Economic Austerity) & Hệ 40 Bậc Trang bị (Milestone B)")
    b.p(
        "Milestone B của Beta 0.0.3 ra đời như một liều thuốc giải độc trực diện cho tình trạng dư thừa tài nguyên ở 0.0.1–0.0.2. Trong chiến trận, vàng khởi tạo bị hạ từ "
        "mức dư dả xuống còn 100 Gold (+15 theo chỉ số màn) và vàng cống nạp giảm một nửa xuống 15 Gold mỗi 6 giây (2.5 G/s). Kết hợp với việc Undead tăng +8% HP lũy tiến "
        "mỗi màn chơi kế tiếp, người chơi không còn khả năng spam vô tội vạ hiệp sĩ mà phải coi Royal Gold Miner là xương sống kinh tế."
    )
    b.p(
        "Ở kinh tế meta (CR), thù lao vượt ải được chuẩn hóa sát với ngân sách quân sự thực tế (Stage 1-1 trả 180 CR tăng dần tới Stage 1-5 trả 440 CR); vàng thừa "
        "cuối trận chỉ được quy đổi ở tỷ lệ 50% thay vì 100%; tiệm cầm đồ trang bị áp mức khấu hao 50% (Pawnshop Depreciation) khiến mỗi quyết định mua sắm đều có cái giá phải trả. "
        "Đặc biệt, hệ thống Vũ khí và Áo giáp được mở rộng tới 40 bậc leo thang giá theo cấp số nhân từ 428 CR (Tier 1) lên tới 10.000.000 CR cho thần binh Excalibur (Tier 40)."
    )
    b.p(
        "Về mặt phân tích kỹ thuật, mặc dù bảng giá 10.000.000 CR cho Tier 40 tạo cảm giác quy mô hoành tráng như các game nhập vai kỳ ảo, công thức cộng thẳng "
        "HP và ATK theo bậc Tier 1–40 đã tạo ra hiện tượng khuếch đại sức mạnh hiệu dụng EHP = HP * (1 + ARM / K) tăng theo bậc hai O(T^2). Hệ quả là người chơi sở hữu "
        "trang bị Tier 20+ dễ dàng nghiền nát các màn đầu không cần chiến thuật — một khuyết điểm thiết kế sẽ được sửa chữa triệt để bằng cách xóa bỏ toàn bộ Tier 1–40 ở Beta 0.6.0."
    )

    b.table(
        ["Khung Bậc Trang bị (0.0.3B)", "Khoảng Giá Mua (CR)", "Tên Gọi Định danh Đại diện", "Đánh giá Cân bằng Dài hạn"],
        [
            ["Tiers 1 – 10", "428 CR -> 5.180 CR", "Recruit & Castle Steel", "Hợp lý cho giai đoạn đầu Act 1; tiến độ mở mượt"],
            ["Tiers 11 – 20", "10.960 CR -> 74.500 CR", "Crusader & Cobalt Regalia", "Tăng nhanh đột biến, tạo động lực thắng nhiều màn"],
            ["Tiers 21 – 30", "138.200 CR -> 860.000 CR", "Runic Celestial & Dragonbone", "Chỉ số HP & ATK cộng hưởng đẩy EHP vượt xa quái thường"],
            ["Tiers 31 – 40", "1.594.000 CR -> 10.000.000 CR", "Apocalyptic Godly & Excalibur", "Phá vỡ hoàn toàn thử thách Act 1–3 -> bị loại bỏ ở 0.6.0"],
        ],
        [3.6, 3.8, 4.4, 5.0],
    )

    b.h1("1.7. Nhịp điệu Trận đấu 25 Giây, Sự kiện Huyền Vũ (1-5) & Mở khóa Tuyến tính")
    b.p(
        "Milestone A thiết lập cấu trúc nhịp điệu chuẩn mực cho mọi trận chiến qua ba công cụ trực quan: Thanh Tiến trình Thời gian thực (Battle Progress Bar) trên đầu màn hình "
        "cho biết vị trí các đợt sóng và tỷ lệ hoàn thành; Pha Dàn trận Chiến lược 25 giây đầu màn (Strategic Formation Phase) giữ chân Undead phía Đông để người chơi "
        "quan sát mỏ vàng, điều Miner đi đào quặng và bố trí đội hình; cùng Luật Mở khóa Chặt chẽ 1 Thẻ/Màn (Strict 1-Unit Unlock Progression): Stage 1-1 mở Knight, "
        "1-2 mở Royal Gold Miner, 1-3 mở HeavyKnight, 1-4 mở ExplosiveBarrel và 1-5 mở Artillery Cannon."
    )
    b.p(
        "Khoảnh khắc chuyển giao kịch bản đầu tiên diễn ra tại mốc 50% của Stage 1-5 với màn giáng lâm của Đạo sĩ Nữ hoàng Xác sống (Daoist Empress Xuan Yu). "
        "Mang trên mình Bất tử Kim Thân (Immortal Golden Body — toàn bộ đòn đánh gây 0 sát thương), bà lơ lửng ở hậu tuyến địch liên tiếp triệu hồi 3 biến thể "
        "đột biến gây 100 sát thương gồm Bulwark Titan 2.000 HP, Phantom Sprinter tốc độ cao và Cursed Bone Sniper trong trận tử thủ kéo dài 5 phút trước khi thi triển "
        "phép thuật rút lui về phương Đông. Cấu trúc kịch bản này tạo tiền đề cho tuyến cốt truyện xuyên suốt 5 Acts sau này."
    )

    b.h1("1.8. Đội hình Lính Phổ thông Đầu tiên & Chỉ số Cơ bản (Beta 0.1.0 Roster)")
    b.p(
        "Trong giai đoạn Beta 0.1.0, bộ khung chiến đấu xoay quanh các quân chủng nền tảng đóng vai trò cốt lõi cho toàn bộ hệ sinh thái về sau. "
        "Standard Knight là lính tuyến đầu cân bằng với 500 HP, 100 Giáp (10% giảm sát thương), 45 ATK và chu kỳ vung kiếm 1.8 giây. Heavy Knight là bức tường thép "
        "đạt 10.000 HP và 500 Giáp (50% giảm sát thương) chuyên chặn mũi công của quái khổng lồ với tốc độ di chuyển chậm 15.0 u/s và nhát bổ rìu mỗi 2.4 giây. "
        "Cùng với hai lực lượng chủ công đó là Royal Gold Miner chuyên khai thác khoáng sản, Thùng thuốc nổ ExplosiveBarrel và Pháo đài Artillery Cannon."
    )
    b.table(
        ["Đơn vị / Công cụ (Beta 0.1.0)", "Mở khóa tại", "HP / Giáp Cơ bản", "Sát thương & Nhịp độ", "Vai trò Chiến trường"],
        [
            ["Standard Knight", "Mặc định (Stage 1-1)", "500 HP / 100 ARM", "45 ATK / 1.8s vung kiếm", "Bộ binh chủ lực giữ tuyến đầu giá rẻ"],
            ["Royal Gold Miner", "Thắng Stage 1-2", "Thấp / 10.0 u/s bước nặng", "Không tham chiến chính", "Đào mỏ vàng phía Đông, vận chuyển về kho"],
            ["Heavy Knight", "Thắng Stage 1-3", "10.000 HP / 500 ARM", "90 ATK / 2.4s bổ rìu", "Bức tường thịt cản bước Bulwark & Boss"],
            ["Explosive Barrel", "Thắng Stage 1-4", "Vật thể ném tức thời", "1.800 AoE tức thì chạm đất", "Xóa sổ cụm quái đông áp sát cổng thành"],
            ["Artillery Cannon", "Thắng Stage 1-5", "Pháo gắn tường thành", "Đạn đá cầu vồng AoE", "Bắn phá cụm quái từ tầm xa hậu tuyến"],
            ["Empress Xuan Yu (1-5 Boss)", "Mốc 50% Stage 1-5", "Bất tử Kim Thân (0 DMG)", "Triệu hồi 3 đột biến 100 DMG", "Thử thách sinh tồn 5 phút trước khi rút lui"],
        ],
        [3.8, 2.8, 3.2, 3.4, 3.6],
    )

    b.h1("1.9. Thuật toán Tách đàn Boids & Điều khiển Vi mô RTS Kiểu Age of Empires")
    b.p(
        "Ở mặt trận hành vi AI và tương tác chuột, Milestone C của Beta 0.0.3 giải quyết hai điểm yếu lớn nhất của Beta 0.0.1–0.0.2: hiện tượng chồng lấn tọa độ đơn vị "
        "và sự thụ động của người chơi sau khi nhấn thả quân. Thuật toán tách đàn Boids (Unit-to-Unit Soft & Hard Collision Separation) duyệt qua các cặp đơn vị để tác dụng "
        "vector đẩy giãn cách khi khoảng cách giữa chúng nhỏ hơn tổng bán kính va chạm, triệt tiêu hoàn toàn lỗi hai ba kỵ sĩ chui vào cùng một khối hình học."
    )
    b.p(
        "Đồng thời, cơ chế điều khiển RTS kiểu Age of Empires biến người chơi từ người thả thẻ thụ động thành vị tổng tư lệnh thực thụ: kéo chuột trái (LMB) vẽ khung "
        "Marquee màu xanh lá để chọn một tiểu đội nhiều binh chủng; dưới chân mỗi quân được chọn hiện vòng sáng la bàn xoay tròn kèm huy hiệu trạng thái trên HUD. "
        "Sau đó, nhấp chuột phải (RMB) xuống khoảng đất trống để phát lệnh hành quân theo đội hình dàn hàng ngang tránh dồn cục, hoặc nhấp RMB thẳng vào một đơn vị Undead "
        "cụ thể để tập trung hỏa lực hạ sát mục tiêu ưu tiên."
    )

    b.code_block(
        "Nguyên lý Lực đẩy Boids Toàn cặp & Lệnh Điều khiển RTS (GameManager.hpp — Beta 0.0.3C)",
        [
            "// Vòng lặp tách đàn O(N^2) ban đầu tại Beta 0.1.0 (sau tối ưu thành O(N) Grid ở Beta 0.7.0):",
            "for (size_t i = 0; i < units.size(); ++i) {",
            "    for (size_t j = i + 1; j < units.size(); ++j) {",
            "        Vec3 delta = units[i]->pos - units[j]->pos;",
            "        float dSq = delta.x * delta.x + delta.z * delta.z;",
            "        if (dSq < minSep * minSep && dSq > 0.0001f) {",
            "            Vec3 push = delta.normalized() * ((minSep - std::sqrt(dSq)) * 0.5f);",
            "            units[i]->pos += push; units[j]->pos -= push;",
            "        }",
            "    }",
            "}",
        ],
    )

    b.table(
        ["Chức năng Điều khiển / Vật lý", "Thao tác Người chơi / Thuật toán", "Hành vi Thực thi trong Engine", "Giá trị Chiến thuật"],
        [
            ["LMB Marquee Box-Select", "Nhấn giữ & kéo chuột trái quét vùng", "Chiếu tọa độ 3D các đơn vị vào hình chữ nhật 2D trên màn hình", "Chọn nhanh cụm 5–20 quân để điều phối"],
            ["RMB Tactical Move Order", "Nhấp chuột phải xuống mặt sân", "Gán commandTargetPos theo vị trí slot giãn cách đội hình", "Lùi quân né AoE hoặc đảo cánh Bắc–Nam"],
            ["RMB Focus Fire Target", "Nhấp chuột phải trúng Zombie/Boss", "Gán focusEnemyTarget ép tiểu đội bỏ quái lẻ để dồn Boss", "Dứt điểm nhanh Necromancer hoặc Warlock"],
            ["Boids Hard/Soft Separation", "Duyệt cặp đơn vị kiểm tra d < R_min", "Đẩy ngược vector pháp tuyến theo trọng số va chạm mềm/cứng", "Xóa lỗi đè hình; tạo đội hình phalanx tự nhiên"],
            ["Deliberate Attack Tempo", "Chu kỳ vung kiếm 1.8s – 2.4s", "Đồng bộ attackSwingTimer với pha gây sát thương đỉnh", "Tăng cảm giác lực nặng trong từng nhát chém"],
        ],
        [3.8, 3.8, 5.2, 4.0],
    )

    b.h1("1.10. Toàn cảnh Đô thị Trung cổ Sau Thành & Ngựa chiến 3D Giải phẫu học")
    b.p(
        "Điểm nhấn thẩm mỹ của Milestone C là việc biến khu vực phía sau bức tường thành (-X) từ một khoảng sân trống trải thành một Đô thị Trung cổ sầm uất "
        "(Citadel Metropolis Panorama) hoàn chỉnh: Cung điện Hoàng gia với tháp nhọn mạ vàng, Nhà thờ Gothic có gác chuông và thánh giá lớn, Cối xay gió cánh quay theo "
        "biến thời gian thực, dãy nhà nửa gỗ Tudor có ống khói tỏa khói, khu chợ mái sọc đỏ trắng, xe ngựa chở hàng và hàng cột đèn lồng sắt dọc Đại lộ Hoàng gia."
    )
    b.p(
        "Cùng lúc đó, hai mô hình đắt giá bậc nhất chiến trường là Kỵ binh Hoàng gia (Mounted Knight) và Kỵ sĩ Xác sống (Zombie Mounted) được đập bỏ hoàn toàn kiến trúc "
        "khối trụ dựng đứng thô sơ cũ để tái tạo theo cấu trúc giải phẫu ngựa chiến nằm ngang: lồng ngực thoracic barrel uốn khối, phần mông croup tròn chắc, cổ ngựa "
        "cong cơ bắp, hộp sọ có tai dựng và giáp đầu chamfron, yên da kèm bàn đạp và dây cương nối tay kỵ sĩ, cùng 4 chân phi có khớp cổ chân gập ngược (backward-angled "
        "hock joints) và móng sắt. Riêng chiến mã địa ngục của Undead để lộ khung xương sườn bốc cháy linh hồn đỏ rực dưới kỵ sĩ cầm đại kiếm dài 24 đơn vị."
    )

    b.table(
        ["Công trình / Mô hình 3D", "Vị trí & Thành phần Hình học", "Chuyển động / Vật liệu", "Ý nghĩa Tường thuật & Không gian"],
        [
            ["Palace Keep (Cung điện)", "Thành Tây (-X), tháp nhọn mạ vàng cao", "Tĩnh; phản chiếu kim loại vàng", "Biểu tượng quyền lực vương quốc của Lord Dave"],
            ["Gothic Cathedral (Nhà thờ)", "Trung tâm Đô thị, gác chuông & thánh giá", "Ánh sáng cửa sổ ấm áp", "Hậu phương tinh thần bảo vệ lực lượng Thánh quang"],
            ["Windmill (Cối xay gió)", "Cánh quạt 4 lá xoay theo g_globalTime", "Quay liên tục tốc độ đều", "Tạo sức sống động cho cảnh quan thành phố"],
            ["Tudor Houses & Market", "Nhà nửa gỗ ống khói khói bay + sạp sọc", "Hạt khói nhẹ tỏa lên cao", "Làm rõ cái giá phải trả nếu thành thất thủ"],
            ["Mounted Knight & Zombie Steed", "Khối ngang thoracic + hock joints ngược", "Khớp chân xoay sin(); hỏa ngục đỏ", "Bước tiến nhảy vọt từ hình khối sơ khai lên giải phẫu"],
        ],
        [4.0, 4.4, 4.0, 4.4],
    )

    b.h1("1.11. Tính Di động Tệp Lưu trữ Tương đối & Chuẩn hóa Ngôn ngữ 100% Tiếng Anh")
    b.p(
        "Để đảm bảo trò chơi có thể sao chép linh hoạt giữa các máy tính Windows mà không vấp lỗi đường dẫn tuyệt đối, Beta 0.0.3B thiết lập nguyên tắc Lưu trữ Tương đối "
        "100% (100% Relative Persistence): tệp sổ cái nhị phân medieval_save.dat luôn được đọc và ghi ngay trong thư mục chứa tệp thực thi HvU.exe thông qua hàm GetExeFilePath. "
        "Dù người dùng đổi tên thư mục ngoài hoặc mang toàn bộ thư mục qua USB, dữ liệu tiến độ và quỹ CR vẫn tải lên chuẩn xác. Toàn bộ văn bản UI, Codex, thông báo, "
        "hướng dẫn và bảng Patch Notes cuộn dọc mượt mới đều được viết lại đồng nhất 100% bằng tiếng Anh."
    )
    b.p(
        "Việc lưu trữ nhị phân trực tiếp bằng fopen/fwrite/fread giúp tốc độ nạp/ghi gần như tức thời (< 1 ms) và không đòi hỏi nhúng thư viện JSON hay SQLite ngoài. "
        "Tuy nhiên, cách thiết kế nối đuôi trường nhị phân không kèm checksum CRC32 cũng đặt ra bài toán bảo mật dữ liệu (sẽ phân tích kỹ ở Chương 11)."
    )

    b.h1("1.12. Bảng Đối chiếu Tiến hóa Thông số Qua 3 Giai đoạn Nội bộ Beta 0.1.0")
    b.table(
        ["Tham số Hệ thống", "Beta 0.0.1 (Khởi thủy)", "Beta 0.0.2 (Casino & 3D)", "Beta 0.0.3 A–C (Hoàn chỉnh 0.1.0)"],
        [
            ["Thu nhập Cống nạp (Tribute)", "25 Gold / 5.0 giây (5.0 G/s)", "25 Gold / 5.0 giây", "15 Gold / 6.0 giây (2.5 G/s) + Bắt buộc Miner"],
            ["Vàng Khởi đầu Màn", "Dư dả ban đầu", "Dư dả + Cổ tức Ngân hàng", "100 Gold + 15 * stageIdx (Siết chặt đầu trận)"],
            ["Đột phá Tường thành", "Chưa có (Pháo kích đơn)", "Pháo kích + Tường cơ bản", "Lv.10 Celestial Sunfire Bastion (+6k HP, +160 ARM)"],
            ["Cung thủ Tường thành", "Không có / thô sơ", "Bắn hỗ trợ hạn chế", "5 Cung thủ thường trực -> tới 25 mũi tên/loạt"],
            ["Tổ hợp Royal Casino", "Chưa có", "5 game (Slots..Crash) + Lãi 5%", "6 game (+ Liar's Den Hold'em 10 vòng) + Lãi 1.5% (+45)"],
            ["Điều khiển Đơn vị", "Chỉ thả quân tự chạy", "Thả quân trên sân 3D", "Marquee LMB Box-Select + RMB Move/Focus + Boids"],
            ["Tạo hình Kỵ binh", "Khối trụ thô sơ", "Khối đơn giản có bóng đổ", "Ngựa giải phẫu nằm ngang, khớp hock, lồng ngực xương"],
            ["Nhân vật Phản diện Boss", "Zombie thường tiến cổng", "Đợt quái đông dần", "Nữ hoàng Huyền Vũ xuất hiện ở mốc 50% Stage 1-5"],
        ],
        [3.8, 3.6, 4.0, 5.4],
    )

    b.h1("1.13. Phân tích Toán học Kinh tế & Cân bằng Độ khó Beta 0.1.0")
    b.p(
        "Từ góc độ mô hình hóa kinh tế trò chơi (GDC Economy Modeling), bước chuyển từ Beta 0.0.1 sang Beta 0.0.3B là bài học kinh điển về kiểm soát nguồn vào (Faucets) "
        "và điểm thoát tài nguyên (Sinks). Trong giai đoạn 0.0.1, dòng tiền vào là R_in = 5.0 G/s thụ động cộng thưởng giết quái không giới hạn, tạo ra điểm cân bằng "
        "bền vững tuyệt đối khi mật độ quân bảo vệ vượt ngưỡng DPS của sóng quái. Khi Milestone B cắt R_in còn 2.5 G/s và nâng máu Undead thêm 8% theo cấp số "
        "mỗi màn, người chơi bị đẩy vào trạng thái thâm hụt ngân sách nhẹ nếu không bảo vệ thành công Miner qua ít nhất 2 chuyến khai khoáng."
    )
    b.p(
        "Ở tầng kinh tế Meta (CR), phương trình lãi kép ngân hàng được chuyển từ dãy phân kỳ C_n = C_0 * 1.05^n (tăng gần 10 lần sau 47 màn thắng) sang dãy chặn trên "
        "C_n = C_{n-1} + min(45, 0.015 * C_{n-1}). Độ dốc tăng trưởng tuyến tính tối đa 45 CR/trận giúp bảo vệ giá trị phần thưởng trực tiếp từ hợp đồng chiến thắng "
        "(180 -> 440 CR) và giữ cho việc chinh phục các trò chơi Casino mang tính rủi ro giải trí thay vì cỗ máy in tiền vô hạn."
    )
    b.callout(
        "PHƯƠNG TRÌNH KIỂM CHỨNG HIỆU NĂNG VA CHẠM & KINH TẾ TẠI BETA 0.1.0",
        [
            "• Chi phí CPU Boids toàn cặp: C(N) = N * (N - 1) / 2 phép tính khoảng cách. Ở N = 80: 3.160 cặp/frame (189k cặp/s @ 60 FPS); ở N = 220: 24.090 cặp/frame (1.445M cặp/s).",
            "• Sai số lũy tiến EHP của Tier 1–40: EHP(T) = BaseHP * (1 + k_hp * T) * (1 + Armor(T) / 1000) tăng theo đa thức bậc hai O(T^2), đẩy Tier 40 lên ngưỡng phi thực tế.",
            "• Khống chế Lạm phát Ngân hàng: Cổ tức(k) = min(45.0, BankBalance * 0.015) thay cho hàm mũ 1.05^k, triệt tiêu kịch bản farm tiền qua Stage 1-1.",
        ],
        theme="crimson",
    )

    b.h1("1.14. Phân tích Ngân sách Khung hình CPU/GPU & Rủi ro Kiến trúc Sơ khai")
    b.p(
        "Đánh giá hiệu năng thực thi trên kiến trúc Beta 0.1.0 cho thấy trò chơi đạt tốc độ ổn định 60 FPS với số quân dưới 80 đơn vị, nhưng bắt đầu xuất hiện "
        "hai nút thắt phần cứng tiềm ẩn: (1) Vẽ toàn bộ 50+ tòa nhà Đô thị Tây và từng khối giáp của lính bằng glBegin/glEnd trực tiếp mỗi khung hình đẩy số lượng "
        "gọi hàm OpenGL lên mức hàng chục nghìn lời gọi/giây; (2) Vòng lặp O(N^2) của tách đàn Boids chạy cùng luồng chính với xử lý cửa sổ Win32."
    )
    b.table(
        ["Pha Xử lý Khung hình (60 FPS = 16.67 ms)", "Thời gian Ước tính", "Tài nguyên Tiêu thụ", "Nhận định Tối ưu Hóa"],
        [
            ["Win32 PeekMessage & Input Mouse", "~0.4 ms (2.4%)", "CPU Main Thread", "Độ trễ cực thấp; không cấp phát heap"],
            ["GameManager::update (80 units, Boids)", "~2.6 ms (15.6%)", "CPU + FPU sqrt()", "Nhanh ở N=80; tăng gấp 7.6x khi N=220"],
            ["Render Đô thị Tây & Mặt đất 3D", "~5.5 ms (33.0%)", "CPU->GPU Immediate Mode", "Chiếm dụng lớn vì chưa đóng gói Display List"],
            ["Render Kỵ sĩ, Lính & Pháo đạn đạo", "~4.8 ms (28.8%)", "Matrix Stack + Lighting", "Cần tối ưu bằng s_unitBoxDL ở bản sau"],
            ["UIRenderer 2D HUD & gluProject", "~1.4 ms (8.4%)", "WGL Display Lists ASCII", "Nhanh; giới hạn chưa hỗ trợ font Unicode"],
        ],
        [5.2, 3.0, 4.0, 4.6],
    )

    b.h1("1.15. Ma trận Rủi ro FMEA & Phương án Triệt tiêu Kỹ thuật (Beta 0.1.0)")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi & Biểu hiện", "Nguyên nhân Kỹ thuật", "Mức Rủi ro", "Mốc Phiên bản Xử lý"],
        [
            ["FMEA-1.01", "Tụt FPS xuống < 25 khi tổng quân N > 180", "Vòng lặp va chạm Boids O(N^2) + sqrt liên tục", "288 (Cao)", "Beta 0.7.0 (Spatial Hash Grid 58x26 O(N))"],
            ["FMEA-1.02", "Vỡ cân bằng độ khó ở màn đầu khi mua Tier 20+", "Công thức EHP = HP*(1+ARM/K) phình O(T^2)", "252 (Cao)", "Beta 0.6.0 (Xóa Tier 1–40) & 0.9.0 (Gear có trần)"],
            ["FMEA-1.03", "Lính kẹt đứng im gần vạch xuất phát cổng", "Lực đẩy Boids triệt tiêu vector hành quân ở cổng hẹp", "210 (Cao)", "Beta 0.4.0 (De-Stuck 0.7s + 2 Cổng Bắc Nam)"],
            ["FMEA-1.04", "Draw call CPU–GPU quá tải khi dựng Đô thị Tây", "Vẽ Immediate Mode lặp lại khối hộp tĩnh mỗi frame", "168 (TB)", "Beta 0.10.0 (Display List s_unitBoxDL + Frustum Cull)"],
            ["FMEA-1.05", "Lỗi vỡ chữ khi đưa chuỗi UTF-8 vào UI", "wglUseFontBitmapsA không hỗ trợ đa byte UTF-8", "140 (TB)", "Beta 0.3.0 (sanitizeAscii); hoàn thiện ở Lộ trình"],
            ["FMEA-1.06", "Thiếu mục tiêu sau khi qua Stage 1-5/1-10", "Chưa có chế độ Endless và chiến dịch đa Act", "126 (TB)", "Beta 0.2.0 (Endless) & Beta 0.5.0 (100 Stages)"],
        ],
        [2.0, 4.4, 4.4, 2.0, 4.0],
    )

    b.h1("1.16. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Điều kiện & Thao tác Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-1.01", "Khởi động Borderless Fullscreen", "Chạy HvU.exe trên Windows 10/11 độ phân giải 1080p", "Tự động mở Fullscreen không viền, nhấn Alt+F11 về Windowed sạch sẽ"],
            ["QA-1.02", "Pháo kích ArtilleryShot", "Triển khai Artillery vào cụm 6 Zombie ở X = 350", "Đạn đá bay parabol có peakY, nổ đúng tâm với rung chấn và damage"],
            ["QA-1.03", "Thùng Thuốc nổ Instant Blast", "Ném Thùng nổ từ tường thành xuống mặt đất", "Nổ ngay khi chạm Y=0 gây đúng 1.800 AoE DMG, không nằm chờ"],
            ["QA-1.04", "Cống nạp & Miner (0.0.3B)", "Chờ 6s đầu trận rồi triệu hồi Miner tại Stage 1-2", "Cộng đúng +15G/6s; Miner bước 10.0 u/s ra mỏ đào vàng mang về kho"],
            ["QA-1.05", "Cung thủ & Đột phá Lv.10", "Nâng tường Lv.10 và kích hoạt Sunfire Breakthrough", "+6.000 HP, +160 Armor, 5 cung thủ bắn tối đa 25 mũi tên ánh sáng 100 DMG"],
            ["QA-1.06", "Stage 1-5 Nữ hoàng Huyền Vũ", "Chơi Stage 1-5 đạt mốc 50% thanh tiến độ", "Huyền Vũ bất tử xuất hiện, gọi 3 quái 100 DMG trong 5p rồi rút lui"],
            ["QA-1.07", "RTS Marquee Box-Select", "Kéo khung xanh lá qua 10 Knight rồi RMB ra bờ đông", "Cả 10 Knight sáng vòng la bàn dưới chân và hành quân dàn đội hình"],
            ["QA-1.08", "Boids Separation", "Spawn dồn 15 Knight tại cùng 1 cửa ra", "Các chiến binh tự tách giãn cách, không lồng mô hình vào nhau"],
            ["QA-1.09", "Chữ Sát thương gluProject", "Đánh quái đồng thời rê camera qua lại", "Số sát thương nảy đúng vị trí 3D đầu quái trên mặt phẳng 2D"],
            ["QA-1.10", "Liar's Den 10-Round Poker", "Chơi trọn 10 vòng với cược tăng dần", "Vòng 1–3 dễ thắng; Vòng 4–10 nhà cái thông đồng bảo vệ Jackpot 50k CR"],
            ["QA-1.11", "Cổ tức Ngân hàng & Cầm đồ", "Gửi CR vào Ngân hàng, thắng 1 màn và bán 1 trang bị", "Lãi cộng tối đa +45 CR (1.5%); bán đồ thu hồi đúng 50% giá mua gốc"],
            ["QA-1.12", "Relative Persistence Ledger", "Đổi tên thư mục chứa game và khởi chạy lại", "Đọc đúng medieval_save.dat cục bộ mà không mất dữ liệu hay lỗi đường dẫn"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("1.17. Đánh giá Tổng quan Kiến trúc theo Thang Điểm Chuẩn & Giao tiếp Sang Beta 0.2.0")
    b.p(
        "Tổng kết quá trình thẩm định Beta 0.1.0, hệ thống đạt sự trưởng thành vượt bậc so với một đồ án/sản phẩm C++ thuần: giao diện thống nhất 100% tiếng Anh, "
        "trải nghiệm thị giác có chiều sâu nhờ Đô thị Tây thành và mô hình kỵ binh giải phẫu chuẩn mực, nhịp chơi có cấu trúc 25 giây khởi đầu kèm điều khiển RTS linh hoạt. "
        "Mọi hạn chế được phát hiện ở Chương 1 — cụ thể là thiếu không chiến trục Y, thiếu chế độ sinh tồn vô tận và cần đa dạng hóa lớp hỗ trợ — chính là mục tiêu giải quyết "
        "của đợt tiến hóa tiếp theo: Beta 0.2.0."
    )
    b.table(
        ["Trục Đánh giá ISO/IEC 25010", "Chỉ số Đo đạc Thực tế", "Điểm Thẩm định", "Ghi chú Kiến trúc"],
        [
            ["Functional Suitability (Phù hợp Chức năng)", "Đủ loop TD + RTS + 6 Casino + Sunfire Lv.10", "8.4 / 10", "Đa dạng nhưng thiếu Endless & Không quân"],
            ["Performance Efficiency (Hiệu năng)", "60 FPS ổn định tại N <= 80; Boids O(N^2)", "6.2 / 10", "Cần Grid Hash và Display List khi quân đông"],
            ["Reliability & Portability (Khả chuyển)", "Relative save 100%; không phụ thuộc DLL ngoài", "9.0 / 10", "Chạy trực tiếp mọi máy Windows qua HvU.exe"],
            ["Usability (Khả năng Sử dụng)", "100% English, Marquee RTS, Patch Notes cuộn mượt", "8.0 / 10", "Cần thêm lọc phân loại thẻ quân ở đáy màn"],
        ],
        [4.4, 5.0, 2.6, 4.8],
    )

    b.callout(
        "ĐIỂM NHẤN THÀNH TỰU VÀ ĐỊNH HƯỚNG PHÁT TRIỂN TỪ BETA 0.1.0 SANG BETA 0.2.0",
        [
            "• Thành công Xác thực: Hoàn thiện vòng lặp thủ thành tường cao 3D không phụ thuộc thư viện game thương mại, tích hợp RTS Marquee Selection kiểu AoE, tách đàn Boids, Kỵ binh giải phẫu học, Tổ hợp 6 game Sòng bạc và sổ cái lưu trữ tương đối.",
            "• Giới hạn Tồn đọng Đã Khoanh vùng: Thuật toán va chạm toàn cặp O(N^2), thang giá và sức mạnh Tier 1–40 gây lạm phát bậc hai, thiếu chiều cao không chiến Y > 0 và thiếu chế độ sinh tồn vô tận Endless Survival.",
            "• Cầu nối Phiên bản Tiếp theo: Toàn bộ lực lượng không chiến SkyRider, đạn đạo xoay góc tiếp tuyến, chế độ Endless Survival, Lều tiền đồn 4.000 AoE, 10 Lính hỗ trợ và 5 Calamity Mini-Boss sẽ được giải quyết ở Chương 2 (Beta 0.2.0).",
        ],
        theme="emerald",
    )

    b.h1("1.18. Phân tích Sâu Hệ thống Hạt Bụi, Đổ bóng Tiếp xúc & Phản hồi Thị giác Tác chiến")
    b.p(
        "Trong một tựa game chiến thuật thời gian thực 3D sử dụng OpenGL cố định không có shadow map động, việc giữ cho người chơi cảm nhận chính xác vị trí đứng "
        "của đơn vị trên nền địa hình bùn đất đóng vai trò tối quan trọng. Beta 0.1.0 giải quyết triệt để vấn đề 'nhân vật lơ lửng' (floating illusion) bằng hai kỹ thuật "
        "kết xuất nhẹ nhưng hiệu quả cao: đĩa bóng đổ tiếp xúc bán trong suốt (alpha-blended contact shadow disk) bám sát tọa độ Y = 0.05 ngay dưới đế chân mọi đơn vị, "
        "và hệ thống Particle bụi đất / tia lửa / mảnh vỡ gỗ văng ra theo trọng lực giả lập khi pháo thành hoặc thùng thuốc nổ va chạm mặt đất."
    )
    b.p(
        "Khi người chơi khoanh vùng chọn tiểu đội qua khung xanh lá, mỗi đơn vị được chọn đồng thời kích hoạt vòng sáng la bàn xoay tròn dưới mặt đất cùng vạch xanh "
        "biểu thị hướng lệnh RMB. Sự kết hợp giữa bóng đổ tiếp xúc, tia lửa va chạm và con số sát thương bay lên qua gluProject tạo thành vòng phản hồi cảm giác tay "
        "(combat game-feel) rõ rệt ngay từ giai đoạn sớm nhất của dự án."
    )
    b.table(
        ["Hiệu ứng Thị giác Chiến trường", "Kỹ thuật OpenGL Áp dụng", "Tham số Vòng đời / Màu sắc", "Tác dụng Định vị & Cảm giác Đánh"],
        [
            ["Bóng đổ Tiếp xúc (Contact Shadow)", "Đa giác quạt tròn alpha 0.42 tại Y=0.05", "Tỷ lệ bán kính theo thân đơn vị", "Khẳng định điểm chạm chân lên mặt bùn đất"],
            ["Vòng Chọn RTS Rotating Brackets", "GL_LINE_LOOP + cung góc quay theo time", "Xanh ngọc (0.25, 0.95, 0.45)", "Phân biệt tức thì lính đang nhận lệnh điều khiển"],
            ["Tia lửa & Khói Đạn Pháo", "Struct Particle với vận tốc vel & trọng lực", "maxLife 0.35s – 0.90s, cam/xám", "Tăng lực va đập cho Mortar và Thùng nổ"],
            ["Chữ Sát thương Không gian", "Struct FloatingText chiếu bằng gluProject", "Trôi lên +Y màn hình, tản X ngẫu nhiên", "Phản hồi chính xác đòn đánh trúng đích 3D"],
        ],
        [4.2, 4.4, 4.0, 4.2],
    )

    b.h1("1.19. Đặc tả Cấu trúc Dữ liệu Cốt lõi: Lớp Unit & Hàng đợi Phóng Đạn ban đầu")
    b.p(
        "Thiết kế hướng thực thể trong Unit.hpp và GameManager.hpp tại Beta 0.1.0 ưu tiên cấu trúc phẳng (flat struct layout) để dễ dàng duyệt tuần tự trong bộ nhớ "
        "máy tính. Mỗi cá thể Unit nắm giữ vị trí hiện tại (pos), vị trí mục tiêu (targetPos), góc xoay trục đứng (rotationY), nhóm chỉ số sinh tồn (maxHp, currentHp, armor), "
        "nhóm thông số tấn công (damage, attackSpeed, visionRange, meleeRange, moveSpeed), máy trạng thái hành vi (UnitState::Idle/Move/Attack/Dead) và bộ cờ điều khiển RTS "
        "(isSelected, hasCommandOrder, commandTargetPos, focusEnemyTarget)."
    )
    b.code_block(
        "Cấu trúc Thực thể Chiến trường & Đường đạn Công thành (Unit.hpp / GameManager.hpp)",
        [
            "struct ArtilleryShot {",
            "    Vec3 startPos, targetPos; float peakY, progress, duration, damage, aoeRadius; bool isDetonated;",
            "};",
            "struct ThrownBarrel {",
            "    Vec3 startPos, targetPos; float peakY, progress, duration, rollAngle, pitchAngle; bool isLanded;",
            "};",
            "// Chu kỳ cập nhật tọa độ parabol chuẩn cho đạn công thành & thùng thuốc nổ:",
            "float arcY = 4.0f * peakY * progress * (1.0f - progress);",
            "Vec3 curPos = Vec3::lerp(startPos, targetPos, progress); curPos.y += arcY;",
        ],
    )

    b.h1("1.20. Phân tích Độ ổn định Bộ nhớ & Cơ chế Thu gom Xác chết (Memory & GC Discipline)")
    b.p(
        "Trong một tựa game chiến thuật thời gian thực chạy vòng lặp dài liên tục, việc rò rỉ bộ nhớ (memory leak) từ các hạt hiệu ứng, đạn đạo và xác chết là nguyên nhân "
        "hàng đầu gây sập ứng dụng. Beta 0.1.0 xử lý bài toán này bằng chiến lược xóa đổi chỗ (swap-and-pop) độ phức tạp O(1) cho mảng FloatingText và Particle, kết hợp "
        "bộ đếm deathTimer sau khi đơn vị ngã xuống: xác chết nằm trên chiến trường trong một khoảng thời gian ngắn để giữ không khí chiến trận khốc liệt rồi chuyển cờ "
        "isDespawned = true nhằm giải phóng con trỏ an toàn khỏi vector defenders và zombies của GameManager."
    )
    b.p(
        "Song song với đó, toàn bộ danh sách lựa chọn thẻ quân trong Battle Deck, dữ liệu nâng cấp trong UpgradeManager và tài nguyên Casino đều cấp phát tĩnh hoặc tái sử dụng "
        "trên cùng bộ nhớ xuyên suốt phiên chạy, đảm bảo mức tiêu thụ RAM của tiến trình HvU.exe duy trì ổn định dưới ngưỡng ~60–90 MB trong suốt các phiên chơi kéo dài."
    )

    b.h1("1.20B. Phân tích Kiến trúc 6 Trò chơi Sòng bạc Hoàng gia (Casino.hpp)")
    b.p(
        "Một nét độc đáo giúp Human vs Undead giữ nhịp giải trí đa dạng giữa các màn thủ thành căng thẳng là phân hệ Royal Casino tích hợp trực tiếp ngay trong "
        "tệp Casino.hpp (enum class CasinoGame, struct PlayingCard, lớp CasinoView). Toàn bộ sáu trò chơi đều dùng đồ họa OpenGL dựng tại chỗ không cần trình duyệt hay DLL ngoài, "
        "cho phép người chơi dùng tiền tệ hợp đồng (CR ở bản đầu, sau chuyển sang COINS ở Beta 0.7.0) đặt cược qua bàn sáu cửa:"
    )
    b.table(
        ["Trò chơi Casino (CasinoGame)", "Cơ chế Luật Chơi & Xác suất", "Vốn Cược / Phần thưởng Đặc thù", "Mục đích Cân bằng Trong Beta 0.1.0"],
        [
            ["1. Royal 3D Slots", "Quay 3 trục biểu tượng Kiếm, Khiên, Vương miện, Rồng", "Nhân hệ số 2x–15x tiền đặt", "Tạo nhịp quay nhanh giải tỏa giữa hai trận đấu"],
            ["2. Royal Blackjack 21", "Đọ điểm 21 lá với Nhà cái; hỗ trợ Hit/Stand/Double", "Thắng 1:1; Blackjack tự nhiên trả 3:2", "Kiểm soát rủi ro qua xác suất đếm bài cơ bản"],
            ["3. European Roulette", "Bàn 37 ô (0–36), cược Đỏ/Đen, Chẵn/Lẻ, Từng số", "Trả 1:1 (nhóm) tới 35:1 (trúng số đơn)", "Mô phỏng bánh xe quay góc mượt theo quán tính"],
            ["4. Royal Craps (Xúc xắc 2 viên)", "Pass Line / Come-Out Roll với hai viên xí ngầu 3D", "Tỷ lệ trả theo điểm Point 4–10", "Thể hiện vật lý nảy xúc xắc khối lập phương 3D"],
            ["5. Trebuchet Crash", "Máy bắn đá phóng cầu lửa tăng hệ số 1.0x -> sập", "Rút tiền trước khi đạn nổ nhận đúng hệ số", "Kịch tính thời gian thực đòi hỏi phản xạ bấm dừng"],
            ["6. The Liar's Den (Hold'em 10 Vòng)", "Texas Hold'em 10 vòng đấu trí với Đối thủ Ảo", "Hũ độc đắc 50.000 (10-round showdown)", "Thử thách Bluff/All-in trước AI đọc tay bài"],
        ],
        [4.0, 4.6, 3.8, 4.4],
    )
    b.p(
        "Điểm đáng ghi nhận ở Milestone B/C là việc kiểm soát lạm phát sớm: thay vì để sòng bạc biến thành cỗ máy in tiền vô hạn làm hỏng tiến trình Campaign, kết quả thắng "
        "từ Ngân hàng (1.5%/trận, trần +45) và Casino được điều tiết chặt chẽ song song với việc nâng giá phòng thủ tường thành và hạ Gold Tribute xuống 15G/6s."
    )

    b.h1("1.20C. Khung Dây Vòng lặp Chính Win32 & Đường ống Chiếu 2D/3D (main.cpp)")
    b.p(
        "Mọi khung hình của Beta 0.1.0 đi qua chu trình WndProc -> PeekMessageW/A -> ComputeDt -> GameManager::update -> RenderScene3D -> RenderHUD2D trong main.cpp. "
        "Sau khi kết xuất xong thế giới 3D bằng gluPerspective và ma trận camera isometric (Eye -90, 460, 440), ma trận chiếu được chuyển sang glOrtho(0, screenW, screenH, 0, -1, 1) "
        "với trục Y hướng xuống theo quy ước cửa sổ Windows để vẽ thanh máu đơn vị, khung chọn xanh Marquee, văn bản FloatingText từ gluProject và bảng Patch Notes cuộn dọc."
    )
    b.code_block(
        "Chu trình Chiếu Tọa độ Không gian 3D Lên Màn hình 2D (main.cpp / GameManager.hpp)",
        [
            "GLdouble modelM[16], projM[16]; GLint viewM[4];",
            "glGetDoublev(GL_MODELVIEW_MATRIX, modelM); glGetDoublev(GL_PROJECTION_MATRIX, projM);",
            "glGetIntegerv(GL_VIEWPORT, viewM);",
            "double sx, sy, sz;",
            "gluProject(worldPos.x, worldPos.y + headHeight, worldPos.z, modelM, projM, viewM, &sx, &sy, &sz);",
            "float uiY = (float)(viewM[3] - sy); // Lật trục Y OpenGL (gốc dưới) về HUD 2D (gốc trên)",
        ],
    )

    b.h1("1.20D. Đánh giá Chi tiết Tác động của Sunfire Bastion (Lv.10) & Khúc dạo Huyền Vũ 1-5")
    b.p(
        "Cột mốc Phòng thủ Tường thành Cấp 10 (Sunfire Bastion Breakthrough) là bước chuyển trạng thái thị giác lẫn hỏa lực đầu tiên cho người chơi ở Act I: "
        "ngoài +6.000 HP và +160 Armor gia cố trực tiếp cho bức tường thành Tây, 5 đến 25 Cung thủ trên mặt tường chuyển từ tên gỗ thường sang tia sáng Mặt Trời "
        "(piercing light arrows), biến tuyến tường thành một tháp pháo tự vệ có khả năng xuyên thủng hàng đầu của làn sóng Xác sống. Kết hợp với Pháo cối (ArtilleryShot) "
        "và Thùng thuốc nổ (Explosive Barrel 1.800 AoE nổ ngay khi tiếp đất), người chơi phải học cách điều phối giữa hỏa lực từ trên tường và dàn chắn bộ binh bên dưới."
    )
    b.table(
        ["Thành phần Pháo đài Beta 0.1.0", "Chỉ số / Quy mô Khởi đầu", "Đỉnh Cao Tại Cột mốc Beta 0.1.0", "Ý nghĩa Lối chơi Cốt lõi"],
        [
            ["Cung thủ Mặt tường (Rampart)", "5 Cung thủ bắn mũi tên thường", "Tối đa 25 phát bắn đồng thời + Sunfire Lv.10", "Tạo hỏa lực áp chế liên tục cho 30s đầu trận"],
            ["Gia cố Pháo đài Sunfire Bastion", "Tường đá xám cơ bản", "+6.000 HP + 160 Armor + Tên ánh sáng xuyên", "Mục tiêu đầu tư CR trung hạn đầu tiên của tân thủ"],
            ["Pháo Cối Thành Nội (ArtilleryShot)", "Nạp chậm, độ cao vồng parabol", "Gây sát thương AoE cụm Zombie hành quân", "Khắc chế đội hình xương tập trung mật độ cao"],
            ["Thùng Thuốc Nổ (ThrownBarrel)", "Ném theo parabol lăn góc pitch/roll", "1.800 AoE nổ ngay khi chạm đất", "Công cụ dọn đợt lớn khẩn cấp khi thủng tuyến"],
            ["Stage 1-5 Empress Arrival", "Xuất hiện tại 50% Progress", "5 phút bất tử + triệu hồi 3 đột biến 100 DMG", "Giới thiệu nhân vật phản diện xuyên suốt Acts I–IV"],
        ],
        [4.0, 3.6, 4.4, 4.8],
    )

    b.h1("1.20E. Phân tích Quy chuẩn Tọa độ Thế giới & Đường cong Sinh tồn Theo Màn 1-1..1-5")
    b.p(
        "Tổng hợp các cột mốc định lượng nền tảng của Beta 0.1.0 cho thấy cấu trúc màn chơi được kiểm soát nghiêm ngặt bằng hàm tịnh tiến tuyến tính kết hợp bước nhảy "
        "theo độ khó từng ải (+8% máu xác sống mỗi màn và hệ số khởi đầu vàng 100G + 15G * stageIdx). Nhờ giới hạn mỗi màn đầu chỉ mở khóa đúng một công cụ chủ lực mới "
        "(1-1 Knight -> 1-2 Miner -> 1-3 HeavyKnight -> 1-4 Explosive Barrel -> 1-5 Pháo thành & Huyền Vũ), đường cong học tập (learning curve) đạt độ mượt cao nhất trong 3 bản đầu."
    )
    b.table(
        ["Màn Chiến dịch", "Đơn vị / Công cụ Mở khóa", "Áp lực Tiến công Đặc thù", "Mục tiêu Tài nguyên Đề xuất"],
        [
            ["Stage 1-1", "Knight (Kiếm sĩ Hoàng gia)", "Wave ZombieStandard mở màn nhẹ", "Gọi 2–3 Knights giữ nhịp đầu, tích lũy CR qua màn"],
            ["Stage 1-2", "Miner (Thợ mỏ Khai thác Quặng)", "Cầu hẹp đòi hỏi vừa thủ vừa đào vàng", "Chuyển từ thụ động chờ 15G/6s sang kinh tế Miner"],
            ["Stage 1-3", "HeavyKnight (Kỵ sĩ Trọng giáp)", "Undead tốc độ cao & giáp tăng +8%/màn", "Dựng tuyến chắn HeavyKnight trước cầu"],
            ["Stage 1-4", "Explosive Barrel (1.800 AoE)", "Tụm đông bầy xác sống trung lộ", "Luyện kỹ năng ném thùng nổ tức thời ngay khi chạm đất"],
            ["Stage 1-5", "Castle Artillery + Huyền Vũ 50%", "Nữ hoàng bất tử 5 phút + 3 đột biến 100 DMG", "Cầm cự chiến thuật và đầu tư nâng tường Sunfire Lv.10"],
        ],
        [2.4, 4.2, 4.8, 5.4],
    )

    # Modular extra blocks for exact 24-page Word calibration
    if tune.extra_level >= 1:
        b.h1("1.21. Phụ lục Đặc tả A: Hợp đồng Giao diện & Chuỗi Dữ liệu Mở rộng Beta 0.1.0")
        b.p(
            "Phần phụ lục kỹ thuật này ghi nhận chi tiết ánh xạ giữa các lớp quản lý (Managers) trong mã nguồn C++ và vùng nhớ tương tác người dùng ở mốc Beta 0.1.0. "
            "Cơ chế singleton tĩnh toàn cục giúp mọi màn hình từ MainMenu, CampaignMap đến Casino và Battlefield có thể truy vấn trực tiếp quỹ CR và trạng thái pháo đài "
            "của UpgradeManager mà không phải truyền con trỏ qua nhiều tầng hàm."
        )
        b.table(
            ["Cấu trúc / Biến Toàn cục", "Tệp Khai báo", "Phạm vi Dữ liệu Nắm giữ", "Tần suất Truy cập"],
            [
                ["g_game (GameManager)", "main.cpp / GameManager.hpp", "Vector quân lính, đạn, sương mù, wave progress, gold", "Mỗi frame (60 Hz) trong trận"],
                ["g_upgrades (UpgradeManager)", "main.cpp / UpgradeManager.hpp", "Quỹ CR, cấp Tường thành, Tier 1–40, Bank balance", "Mở màn / Chiến thắng / Cửa hàng"],
                ["g_casino (CasinoView)", "main.cpp / Casino.hpp", "Trạng thái 6 game sòng bạc, bộ bài Hold'em 10 vòng", "Mỗi frame khi mở màn Casino"],
                ["ModelDrawer (Static)", "Models.hpp", "Toàn bộ hàm dựng hình khối Đô thị, Ngựa, Hiệp sĩ, Boss", "Mỗi frame 3D RenderScene()"],
                ["UIRenderer (Static)", "UI.hpp", "Display list 4 cỡ font Segoe UI, nút bấm, thanh tiến độ", "Mỗi frame pha 2D HUD"],
            ],
            [4.0, 3.8, 5.6, 3.4],
        )

    if tune.extra_level >= 2:
        b.h1("1.22. Phụ lục Đặc tả B: Bảng Tham số Các Bậc Kinh tế & Giá trị Hoàn trả (0.0.3B)")
        b.p(
            "Nhằm minh bạch hóa toàn bộ bài toán cân bằng trong Milestone B (Beta 0.0.3), bảng dưới đây đối chiếu ngưỡng chi phí và lợi ích ròng của từng nguồn thu chi "
            "trong giai đoạn 10 màn chiến dịch đầu tiên. Dữ liệu xác nhận rõ chủ đích của nhà thiết kế: buộc người chơi chuyển dịch từ lối chơi thụ động sang quản lý tài nguyên."
        )
        b.table(
            ["Kênh Thu / Chi Tài nguyên", "Công thức tại Beta 0.1.0", "Ngưỡng Tối đa / Chặn trên", "Mục tiêu Cân bằng Gameplay"],
            [
                ["Gold Tribute Tường thành", "15 Gold mỗi 6.0 giây (2.5 G/s)", "Không đổi theo thời gian", "Chỉ đủ duy trì phòng ngự cơ bản, không đủ gọi quân đắt"],
                ["Victory CR Contract", "180 CR (1-1) -> 440 CR (1-5)", "Tăng tuyến tính theo ải", "Cần thắng ~3 màn để tích đủ mua trang bị trung cấp"],
                ["Surplus Battle Gold Remittance", "50% lượng Gold dư cuối màn -> CR", "Phụ thuộc vàng giữ lại", "Ngăn tích trữ vàng vô ích để đổi CR hàng loạt"],
                ["Pawnshop Gear Resale", "50% giá mua gốc khi bán lại đồ", "Chịu lỗ cố định 50%", "Tăng sức nặng cho quyết định đầu tư vũ khí/giáp"],
                ["Royal Bank Compound Yield", "1.5% tổng gửi sau mỗi trận thắng", "Trần cứng +45 CR/trận", "Chặn đứng tăng trưởng hàm mũ từ Beta 0.0.2"],
            ],
            [4.2, 4.4, 3.8, 4.4],
        )

    if tune.extra_level >= 3:
        b.h1("1.23. Phụ lục Đặc tả C: Phân tích Thẩm mỹ Học Môi trường Đô thị & Phối màu Vật liệu")
        b.p(
            "Bảng màu (Color Palette) được ModelDrawer thiết lập trong Beta 0.1.0 tạo ra sự phân tách thị giác tức thì giữa phe Bảo vệ và phe Xác sống ngay cả khi thu nhỏ "
            "camera ra xa: tường đá thành trì dùng tông xám lạnh colStone (0.38, 0.40, 0.44), áo choàng hiệp sĩ dùng xanh hải quân Hoàng gia colKnightCloth (0.12, 0.32, 0.65) "
            "kèm điểm nhấn vàng ròng colGold (0.98, 0.80, 0.22), trong khi phe Undead dùng màu thịt thối rữa colZombieFlesh (0.30, 0.44, 0.28), xương khô colBone (0.88, 0.86, 0.78) "
            "và sắc đỏ máu colBlood (0.58, 0.06, 0.06). Phía hậu phương, mái ngói đất nung colRoofTile (0.70, 0.28, 0.16) và ánh đèn cửa sổ colWarmWindow (1.0, 0.85, 0.35) "
            "làm nổi bật sự ấm áp của thành phố cần bảo vệ."
        )
        b.table(
            ["Hằng số Màu ModelDrawer", "Giá trị RGB Chuẩn hóa", "Đối tượng Áp dụng", "Mục đích Tương phản Thị giác"],
            [
                ["colStone / colStoneDark", "(0.38,0.40,0.44) / (0.22,0.23,0.26)", "Tường thành, Tháp canh", "Làm nền trung tính nổi bật giáp sáng"],
                ["colKnightCloth / colGold", "(0.12,0.32,0.65) / (0.98,0.80,0.22)", "Kỵ sĩ, Cung thủ, Biểu trưng", "Nhận diện nhanh quân Hoàng gia bên trái"],
                ["colZombieFlesh / colBlood", "(0.30,0.44,0.28) / (0.58,0.06,0.06)", "Binh đoàn Xác sống & Chiến mã", "Tách biệt rõ ràng đối phương từ phía Đông"],
                ["colPlaster / colRoofTile", "(0.85,0.82,0.74) / (0.70,0.28,0.16)", "Nhà Tudor Đô thị phía Tây", "Tạo sự ấm cúng tương phản chiến trường u ám"],
            ],
            [4.0, 4.4, 4.0, 4.4],
        )

    if tune.extra_level >= 4:
        b.h1("1.24. Phụ lục Đặc tả D: Trình tự Kiểm chứng Biên dịch & Đóng gói HvU.exe")
        b.p(
            "Quy trình biên dịch khép kín của Beta 0.1.0 qua build.bat thực hiện hai bước chuẩn: bước 1 dùng trình biên dịch tài nguyên windres biên dịch tệp resource.rc thành "
            "mã đối tượng COFF (resource.o); bước 2 gọi MinGW g++ liên kết mã nguồn C++17 cùng resource.o với các thư viện hệ thống (-lopengl32 -lglu32 -lgdi32 -luser32 "
            "-lkernel32 -lwinmm) và tối ưu hóa cắt bỏ dead-code qua --gc-sections, --strip-all. Toàn bộ quy trình cho phép phát hành nóng bản vá mới chỉ trong vài giây."
        )
        b.p(
            "Cơ chế biên dịch đơn khối (single translation unit) giúp trình tối ưu liên hàm (interprocedural optimization) nội suy trực tiếp các hàm toán học Vec3 và "
            "hàm vẽ OpenGL, đổi lại thời gian biên dịch toàn phần tỷ lệ thuận với tổng số dòng mã nguồn header."
        )

    if tune.extra_level >= 5:
        b.h1("1.25. Phụ lục Đặc tả E: Nhật ký Thay đổi Giao diện & Chuỗi Xử lý Văn bản Patch Notes")
        b.p(
            "Thanh thông báo Patch Notes trong Menu chính tại Beta 0.0.3 đã chuyển từ văn bản tĩnh ngắn sang bảng cuộn dọc liên tục hỗ trợ bánh xe chuột (mouse wheel) và "
            "thanh kéo (drag-and-drop scrollbar), đặt nền tảng cho việc hiển thị đầy đủ lịch sử tiến hóa các bản cập nhật ngay bên trong ứng dụng C++ mà không cần "
            "mở trình duyệt web ngoài. Các thẻ lọc danh mục giúp người chơi tra cứu nhanh thay đổi về Gameplay, Graphics hay Economy ngay trước khi vào trận."
        )

    if tune.extra_level >= 6:
        b.h1("1.26. Phụ lục Đặc tả F: Tổng hợp Biến số Hằng số Cân bằng Nền tảng (Beta 0.1.0 Baseline)")
        b.table(
            ["Hằng số / Tham số Cốt lõi", "Giá trị tại Beta 0.1.0", "Ý nghĩa Điều khiển Trận đấu"],
            [
                ["Gold Tribute (0.0.1 -> 0.0.3B)", "25G / 5s -> 15G / 6s", "Chuyển từ thu nhập dư dả sang ép buộc khai thác quặng Miner"],
                ["Initial Battle Gold", "100G + 15G * stageIdx", "Khởi tạo vừa đủ 2 Knight hoặc 1 Miner + 1 Knight bảo vệ"],
                ["Strategic Prep Timer", "25.0 giây", "Thời gian dàn đội hình đầu màn trước đợt Undead thứ nhất"],
                ["Explosive Barrel Blast", "1.800 AoE Damage", "Phát nổ ngay khi chạm đất thay vì đợi kích hoạt như mìn"],
                ["Stage 1-5 Empress Arrival", "50% Progress, 5 phút duel", "Giới thiệu Boss bất tử triệu hồi 3 đột biến 100 DMG"],
                ["Undead Stage HP Scaling", "+8% HP / mỗi stage", "Buộc nâng cấp pháo đài và mở rộng đội hình theo từng ải"],
            ],
            [4.5, 4.0, 8.3],
        )

    b.end_chapter(1, "Kết thúc Chương 1 — Thẩm định toàn diện Beta 0.1.0 (hợp nhất 0.0.1 – 0.0.3)")
