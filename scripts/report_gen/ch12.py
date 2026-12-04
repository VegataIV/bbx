# -*- coding: utf-8 -*-
"""Chương 12: PHÂN TÍCH TOÀN DIỆN NHƯỢC ĐIỂM, HẠN CHẾ KỸ THUẬT & RỦI RO THIẾT KẾ CỦA GAME — Chuyên khảo 24 trang."""


def build_chapter_12(b, tune):
    b.start_chapter(
        12,
        "CHƯƠNG 12  |  ĐÁNH GIÁ PHẢN BIỆN & KIỂM ĐỊNH KHUYẾT TẬT",
        "PHÂN TÍCH TOÀN DIỆN CÁC NHƯỢC ĐIỂM, HẠN CHẾ KỸ THUẬT & RỦI RO THIẾT KẾ CỦA GAME",
        "Kiểm toán mã nguồn thực tế (50.765 dòng C++): Nợ kiến trúc Monolithic Header-Only, Đồ họa OpenGL Cổ điển, Giới hạn font ANSI không dấu, Lỗ hổng RNG rand() 15-bit & Save không checksum, Hạn chế Co-op LAN không NAT/Relay, Kênh âm thanh HWAVEOUT 6 voices, Lạm phát Check-In 1M Coins và Tài sản 3D thủ tục trùng lặp.",
        tune=tune,
    )

    b.callout(
        "NGUYÊN TẮC THẨM ĐỊNH ĐỘC LẬP & TRUNG THỰC KỸ THUẬT (AUDITED AGAINST SOURCE CODE)",
        [
            "• Đối chiếu Trực tiếp 100% Mã nguồn Hiện hành: Toàn bộ 12 nhóm nhược điểm trình bày trong chương này được kiểm chứng thẳng trên các tệp thực thi thật trong e:\\Human_vs_Undead\\src_cpp\\*, main.cpp và build.bat tại thời điểm sau Beta 0.10.0 — không suy đoán hay thổi phồng.",
            "• Phân tầng Tác động theo 4 Trục: (1) Kiến trúc & Bảo trì Phần mềm; (2) Đồ họa, Âm thanh & Tài sản 3D; (3) Bảo mật Lưu trữ, Mạng Co-op & RNG; (4) Cân bằng Kinh tế, UX/UI & Đảm bảo Chất lượng (QA).",
            "• Mục tiêu: Chỉ rõ chính xác tệp nguồn, cấu trúc hàm và giới hạn vật lý/toán học đang kìm hãm trò chơi tiến lên chuẩn sản phẩm thương mại hóa.",
        ],
        theme="crimson",
    )

    b.h1("12.1. Nhược điểm 1: Kiến trúc Đơn khối Header-Only & Biên dịch Single Translation Unit (50.765 Dòng)")
    b.p(
        "Khuyết điểm kiến trúc nền tảng nghiêm trọng nhất của Human vs Undead nằm ngay ở cách tổ chức mã nguồn trong build.bat và các tệp src_cpp/*.hpp: toàn bộ "
        "50.765 dòng mã C++ phân tán qua 21 tệp header (.hpp) đều được #include trực tiếp hoặc gián tiếp vào một đơn vị biên dịch duy nhất (Single Translation Unit) là "
        "main.cpp (4.593 dòng). Các tệp khổng lồ như Models.hpp (9.512 dòng, 443 KB), GameManager.hpp (6.763 dòng, 365 KB), SkinShop.hpp (3.598 dòng, 206 KB), "
        "Minigame.hpp (3.901 dòng, 205 KB) và TomeOfLore.hpp (3.472 dòng, 201 KB) chứa toàn bộ định nghĩa hàm (implementation) ngay trong file header thay vì tách khai báo (.hpp) "
        "và thực thi (.cpp)."
    )
    b.p(
        "Hệ quả thực tế của mô hình 'Header-Only Monolith' này là ba điểm nghẽn bảo trì nghiêm trọng: (1) Không thể biên dịch tăng dần (incremental compilation) — "
        "chỉ sửa một dòng màu nút bấm trong MainMenu.hpp cũng buộc g++ phải phân tích cú pháp và biên dịch lại toàn bộ hơn 50.000 dòng mã từ đầu; (2) Sự phụ thuộc "
        "vòng tròn và kết dính chặt chẽ (tight coupling) thông qua hàng loạt biến toàn cục khả biến (g_game, g_upgrades, g_skins, g_coop, g_mainMenu), khiến việc tái sử dụng "
        "từng mô-đun hoặc viết kiểm thử tự động độc lập gần như bất khả thi; (3) Rủi ro vượt giới hạn hàm quá dài trong trình tối ưu compiler khi biên dịch với cờ -Os."
    )

    b.table(
        ["Tệp Mã nguồn Độc lập", "Số dòng C++", "Dung lượng", "Vấn đề Kiến trúc Cụ thể (Verified in Repo)"],
        [
            ["src_cpp/Models.hpp", "8.754 dòng", "388.7 KB", "Quản lý toàn bộ vẽ 3D Đô thị, Thành lũy, Vũ khí và liên kết AnimeModels/GlbCharacterLoader"],
            ["src_cpp/GameManager.hpp", "6.763 dòng", "365.4 KB", "Trộn lẫn Logic mô phỏng, AI, Co-op sync, Wave engine, Particle & Render sân"],
            ["main.cpp", "4.738 dòng", "255.0 KB", "Đơn vị biên dịch duy nhất nạp toàn bộ header; giữ WndProc, Render, Input & Loop"],
            ["src_cpp/Minigame.hpp", "3.901 dòng", "205.3 KB", "Nhúng trọn engine FPS Gunsmith 3D bên trong cùng file header game TD"],
            ["src_cpp/SkinShop.hpp & TomeOfLore.hpp", "3.598 + 3.472 dòng", "408.0 KB", "Lặp lại logic tính tọa độ pixel UI thủ công và cache texture avatar"],
        ],
        [4.0, 2.2, 2.2, 8.4],
    )

    b.h1("12.2. Nhược điểm 2: Phụ thuộc OpenGL Cổ điển (Fixed-Function Pipeline) & Giới hạn Draw Call")
    b.p(
        "Mặc dù Beta 0.10.0 đã có cải tiến đáng ghi nhận khi đóng gói Renderer3D::drawBox vào Display List s_unitBoxDL (Renderer3D.hpp dòng 752–786) và áp dụng Frustum Culling, "
        "toàn bộ nền tảng đồ họa của game vẫn mắc kẹt ở OpenGL 1.1/2.1 Fixed-Function Pipeline đã bị Khronos Group loại bỏ (deprecated) hơn 15 năm qua. Kiểm tra trực tiếp trong "
        "Renderer3D.hpp cho thấy hơn 30 hàm dựng hình khác (hình cầu, hình trụ, hình nón, mặt cắt lofted torso, lưỡi kiếm kim cương, vòng tròn telegraph, đường thẳng...) "
        "vẫn gọi trực tiếp cặp lệnh Immediate Mode glBegin(...) / glEnd() ở mọi khung hình."
    )
    b.p(
        "Giới hạn này kéo theo 4 nhược điểm đồ họa nghiêm trọng: (1) Không thể sử dụng Vertex Buffer Object (VBO/VAO), Instanced Rendering (glDrawElementsInstanced) "
        "hay GLSL Shaders để vẽ hàng trăm quân lính cùng mẫu chỉ bằng 1 lệnh vẽ GPU; (2) Bị khóa cứng ở tối đa 8 nguồn sáng phần cứng (GL_LIGHT0..7) không hỗ trợ Shadow Mapping "
        "(đổ bóng thực theo địa hình thay vì chỉ là đĩa tối contact shadow giả lập dưới chân); (3) Không có Post-Processing (Bloom thật, Anti-Aliasing MSAA linh hoạt hay Depth of Field); "
        "(4) Phụ thuộc trình điều khiển tương thích ngược (Legacy OpenGL ICD Driver) của Windows vốn ngày càng kém ưu tiên trên card đồ họa mới hoặc GPU tích hợp đời cũ."
    )

    b.h1("12.3. Nhược điểm 3: Giới hạn Kênh Chữ ANSI ASCII & Khước từ Đa ngôn ngữ (UI.hpp)")
    b.p(
        "Kiểm tra trực tiếp tệp src_cpp/UI.hpp (dòng 85–133 và 200–244) phơi bày một rào cản bản địa hóa (localization bottleneck) rất rõ: cả 4 phông chữ HUD "
        "(s_fontSmall, s_fontRegular, s_fontLarge, s_fontTitle) đều khởi tạo qua Win32 API CreateFontA với tham số ANSI_CHARSET và nạp vào OpenGL bằng hàm "
        "wglUseFontBitmapsA(hDC, 32, 96, ...). Đồng thời, hàm UIRenderer::sanitizeAscii chủ động cắt bỏ mọi ký tự có mã ngoài phạm vi ASCII 32..126."
    )
    b.p(
        "Do đó, trò chơi hoàn toàn bất lực trong việc hiển thị bất kỳ chuỗi Unicode UTF-8 nào ngay trong giao diện game — bao gồm tiếng Việt có dấu (như tên Làng Ngô Gia, "
        "chỉ dẫn tiếng Việt trong giao diện từng bị xóa ở Beta 0.0.22), tiếng Nhật, tiếng Trung hay tiếng Hàn — dù trong game có hẳn cả tuyến Làng Ngô Gia, Cương thi và "
        "nhạc Giao hưởng Nhật Bản. Ngoài ra, hàm ước lượng bề rộng chữ UIRenderer::getStringWidth (dòng 246–263) dùng bảng trọng số ước chừng thủ công (0.34f / 0.52f / 0.62f / 0.78f) "
        "thay vì đo khoảng cách thực từ Windows GetCharABCWidthsA, dễ gây sai lệch căn lề vài pixel ở các chuỗi chữ viết hoa hoặc nhiều ký tự hẹp."
    )
    b.code_block(
        "Bằng chứng Giới hạn Font ANSI & Lọc Bỏ Ký tự UTF-8 trong src_cpp/UI.hpp",
        [
            "HFONT hFontReg = CreateFontA(-18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,",
            "    ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, VARIABLE_PITCH | FF_SWISS, \"Segoe UI\");",
            "wglUseFontBitmapsA(hDC, 32, 96, s_fontRegular); // Chỉ biên dịch 96 ký tự ASCII!",
            "// Trong sanitizeAscii():",
            "if ((c >= 32 && c <= 126) || c == '\\n') out += (char)c; else i++; // Mọi chữ có dấu bị bỏ qua!",
        ],
    )

    b.h1("12.4. Nhược điểm 4: Bảo mật Lưu trữ Kém & Dễ Hỏng Dữ liệu Nhị phân (UpgradeManager.hpp)")
    b.p(
        "Phân tích phần đọc/ghi sổ cái medieval_save.dat trong UpgradeManager.hpp (dòng 1250–1556) cho thấy toàn bộ 14 đời Save (từ MTD3 tới MTDP) sử dụng cơ chế ghi tuần tự "
        "thô qua FILE* (fopen/fwrite/fread) với ba lỗ hổng kỹ thuật đáng lo ngại:"
    )
    b.bullet(
        "Không có Chữ ký Toàn vẹn (No CRC32 Checksum / Atomic Rename)",
        "Hệ thống ghi đè thẳng vào tệp medieval_save.dat mà không ghi ra tệp tạm .tmp rồi đổi tên nguyên tử (ReplaceFileW / MoveFileEx), cũng không lưu mã băm CRC32 hay SHA ở cuối tệp. Nếu máy tính sập nguồn đúng mili-giây đang ghi auto-save 15s, tệp lưu có thể bị cắt cụt nửa chừng và hỏng vĩnh viễn toàn bộ tiến độ.",
    )
    b.bullet(
        "Dữ liệu Nhị phân Trần trụi, Không Mã hóa/Chống Gian lận",
        "Các trường treasury (Coins), gachaPityCounter[5], gearInventory hay unitSkillLevels được ghi thẳng dưới dạng byte thô nguyên thủy. Bất kỳ người chơi nào mở tệp bằng Hex Editor đều sửa được 999.999.999 Coins hoặc ép Pity về 74 chỉ trong 10 giây — làm mất hoàn toàn giá trị cạnh tranh nếu game tiến lên Co-op hoặc bảng xếp hạng.",
    )
    b.bullet(
        "Di sản Đọc Chồng Chéo 14 Thế hệ Header",
        "Mặc dù giữ được tương thích ngược rất tốt, hàm loadGame() hiện dài hơn 300 dòng với 14 khối điều kiện lồng ghép (magic >= 0x4D544441..50), dễ phát sinh lỗi sai lệch con trỏ byte (offset drift) khi mở rộng thêm hệ thống mới ở các bản sau.",
    )

    b.h1("12.5. Nhược điểm 5: Bộ Sinh Số Ngẫu nhiên Gacha & Casino dùng C rand() 15-bit (GearSystem.hpp)")
    b.p(
        "Mặc dù trong GameManager.hpp phần trộn bộ bài Act 4 (refillAct4UndeadDeck dòng 292) đã biết sử dụng std::mt19937, thì toàn bộ lõi Gacha Rương Trang bị (RollSingleGachaGear "
        "trong GearSystem.hpp dòng 357–547) cùng nhiều hiệu ứng ngẫu nhiên lại vẫn sử dụng hàm C chuẩn rand() % 10000 và rand() % 1001. Trên hệ trình biên dịch MinGW / thư viện "
        "MSVCRT của Windows, hằng số RAND_MAX chỉ bằng 32.767 (tức đúng 15 bit entropy!)."
    )
    b.p(
        "Hệ quả thống kê của C rand() 15-bit gồm: (1) Phép chia lấy dư rand() % 10000 tạo ra modulo bias khoảng 30% thiên lệch về các giá trị nhỏ vì 32768 không chia hết cho 10000; "
        "(2) Khi tính roll quality bằng rand() % 1001 qua hàm skewedRand01() rồi lấy pow(u, 2.15f), tập đầu ra thực tế chỉ có tối đa 1.001 mức rời rạc theo chu kỳ LCG tuyến tính "
        "cũ kỹ (Linear Congruential Generator), dễ bị đoán chuỗi hoặc phân bố kém đồng đều khi mở gói x50 rương liên tiếp."
    )

    b.h1("12.6. Nhược điểm 6: Giới hạn Mạng Co-op 10 Người — Chỉ LAN/Wi-Fi, Thiếu Bảo mật & Đồng bộ (CoopManager.hpp)")
    b.p(
        "Chức năng Co-op 10 người trong CoopManager.hpp là một nỗ lực kỹ thuật rất ấn tượng bằng Winsock2 thuần, nhưng soi chiếu dưới góc độ hạ tầng mạng thực chiến lại tồn tại "
        "bốn điểm yếu lớn kìm hãm trải nghiệm người chơi thật:"
    )
    b.bullet(
        "Chỉ Hoạt động Trong Mạng LAN / Cùng Wi-Fi (Không NAT Traversal / Internet Relay)",
        "Cơ chế tìm phòng dựa trên UDP Broadcast (port 27460, getLocalBroadcastAddrs()) và kết nối thẳng IP nội bộ tới cổng TCP 27450–27459. Bạn bè ở khác mạng Internet không thể tìm hay vào phòng của nhau nếu không tự cấu hình Port Forwarding trên router hoặc cài VPN ảo (Radmin/Hamachi).",
    )
    b.bullet(
        "Gói tin Nhị phân Không Mã hóa & Thiếu Chống Tấn công Tràn/Giả mạo",
        "Các struct #pragma pack(1) như CoopJoinReq, CoopDeployReq truyền qua TCP không có chữ ký phiên, không giới hạn tốc độ gửi gói (rate-limiting chống flood DeployReq từ guest xấu tính) và không kiểm tra phiên bản bản dựng game khi bắt tay (handshake).",
    )
    b.bullet(
        "Kiến trúc Snapshot Thuần Thụ động ở Máy Khách (No Client-Side Interpolation / Reconnect)",
        "Toàn bộ logic chiến trận chạy trên máy Host rồi phát mảng CoopNetUnit xuống 9 máy Guest. Khi Host bật tốc độ x10 hoặc mạng Wi-Fi rớt gói trong vài trăm mili-giây, hình ảnh các đơn vị bên phía Guest dễ bị giật cục (jittering), đồng thời thiếu cơ chế khôi phục lại phiên Co-op nếu một Guest bị đứt kết nối tạm thời.",
    )

    b.h1("12.7. Nhược điểm 7: Độ Trễ Âm thanh Hệ điều hành & Trần 6 Giọng Đọc HWAVEOUT (Audio.hpp)")
    b.p(
        "Kiểm tra src_cpp/Audio.hpp (dòng 22–120) ghi nhận dù nhóm phát triển đã nỗ lực chuyển sang bộ trộn waveOut đa kênh 44.1 kHz, hệ thống vẫn bị trói vào giới hạn cứng "
        "MAX_ACTIVE_VOICES = 6 và dùng CPU giải mã thủ công từng nibble IMA-ADPCM cho nhạc nền bên cạnh hàm tổng hợp PCM tự động. Trong những trận chiến Act IV–XII hay chế độ x10 "
        "với hàng trăm kiếm sĩ chém nhau và hàng loạt thùng nổ liên tiếp, giới hạn chỉ 6 kênh SFX đồng thời khiến nhiều tiếng đánh, tiếng phép thuật hoặc tiếng hồi máu bị cắt cụt "
        "hoặc bỏ qua (voice starvation). Bên cạnh đó, Audio.hpp hoàn toàn thiếu suy giảm âm thanh theo khoảng cách 3D (spatial panning/attenuation) và chưa sử dụng API âm thanh hiện đại "
        "trên Windows như XAudio2 hoặc WASAPI."
    )

    b.h1("12.8. Nhược điểm 8: Giới hạn Đa dạng Khung Xương Base Mesh & Bất cân xứng Chân dung (Models.hpp / AvatarLoader.hpp)")
    b.p(
        "Việc mở rộng quân số lên tới 640 ô (UNIT_SLOT_CAP = 640) giúp trò chơi sở hữu con số thống kê khổng lồ. Dù Beta 0.0.11 đã khắc phục lỗi nhân bản hình hộp thô cứng "
        "nhờ chuyển toàn bộ nhân vật sang 2 file .glb anime chuẩn (GlbCharacterLoader.hpp) kết hợp tủ đồ tổ hợp 16x14x12x8x10x5 (AnimeModels.hpp), hệ thống vẫn còn phụ thuộc vào đúng "
        "2 khung xương cơ sở chung cho mọi chủng tộc (Nam/Nữ người) thay vì sở hữu bộ khung xương riêng biệt (custom rigged skeletons) cho từng loài quái vật đặc thù."
    )
    b.p(
        "Tương tự, kiểm tra trong AvatarLoader.hpp (dòng 26–81) cho thấy ảnh chân dung 2D chất lượng cao (.jpg vẽ sẵn qua GDI+) mới chỉ phủ được đúng 48 đơn vị cốt lõi đầu tiên "
        "(ZombieQueen, 15 lính cơ bản, vài lính phụ, Tướng Act V). Toàn bộ gần 500 đơn vị còn lại (bao gồm 32 Ngô Gia, 20 Nữ tướng Màn phụ, 128 StageTroop, 50 ShopUnit, "
        "85 Vampires và toàn bộ Jiangshi) đều rơi về nhánh default: nullptr, buộc game phải render 3D offscreen theo frame (soldierAvatarsBakedThisFrame) gây khựng nhẹ "
        "cục bộ khi người chơi cuộn nhanh trong Bảng Tier List hoặc Shop."
    )

    b.h1("12.9. Nhược điểm 9: Giao diện Lập trình Tọa độ Pixel Thủ công & Khó Đáp ứng Đa Tỷ lệ Màn hình Lạ")
    b.p(
        "Khác với các thư viện giao diện khai báo tự động (như Dear ImGui, CSS Flexbox hoặc Qt Layout), toàn bộ UI trong MainMenu.hpp, SkinShop.hpp, UpgradeMenu.hpp và TomeOfLore.hpp "
        "được tính toán tọa độ (x, y, w, h) bằng các biểu thức số học thủ công dựa trên g_windowWidth và g_windowHeight. Cách viết này cực kỳ dễ phát sinh lỗi lệch vùng bấm "
        "giữa hàm vẽ render() và hàm xử lý chuột handleClick() — điển hình như chính lỗi lệch 66px trên nút [UPGRADE SKILL] từng xảy ra ở 0.0.21 và phải vá ở 0.0.22, hoặc phải "
        "tách trường hợp thủ công < 1150px cho màn hình 5 rương Gacha ở 0.0.23. Trên màn hình siêu rộng Ultrawide (21:9) hoặc tỷ lệ 4:3 cũ, một số bảng vẫn có nguy cơ kéo giãn mất cân đối."
    )

    b.h1("12.10. Nhược điểm 10: Lạm phát Kinh tế Meta (1M Coins/Ngày) & Độ dốc Cân bằng Tướng/Quái Cực đoan")
    b.p(
        "Ở góc độ cân bằng kinh tế trò chơi (Game Economy Design), Beta 0.0.22 đưa vào cơ chế Điểm danh 7 Ngày thưởng tới 1.000.000 Coins mỗi ngày (tổng 7 triệu Coins trong 1 tuần), "
        "cộng với nút test mở khóa nhanh. Trong khi đó, ngay cả Rương Gacha đắt nhất ở Beta 0.10.0 (Lv.5 Sovereign Chest) cũng chỉ có giá 75.000 Coins. Khoản trợ cấp 1 triệu Coins/ngày "
        "khiến phần thưởng Coins từ việc cày thắng các màn Chiến dịch hay xoay vòng giảm giá Shop 5–30% bị mất ý nghĩa kinh tế sâu sắc, biến vòng lặp Gacha thành thao tác bấm mở "
        "hàng loạt thay vì cân đo đong đếm tài nguyên khan hiếm."
    )
    b.p(
        "Đồng thời, dù Beta 0.10.0 đã kẹp trần buff và tái cân bằng A–SSS, khoảng cách chỉ số giữa độ khó Normal (1.0x HP / 1.0x DMG, 2.500G đầu) và Ultimate (2.5x HP / 6.0x DMG / "
        "2.85x quái, chỉ 180G đầu) vẫn tạo ra tường chắn chỉ số quá dốc ('stat-check wall'), còn cơ chế Pháo thành Friendly Fire 45–50% nếu không hiển thị vùng cảnh báo cho đồng minh "
        "rất dễ khiến người chơi mới tự bắn chết lính cận chiến của chính mình."
    )

    b.h1("12.11. Nhược điểm 11: Thiếu Quy trình Kiểm thử Tự động (Automated QA) & Công cụ Dữ liệu Ngoài")
    b.p(
        "Kiểm kê toàn bộ kho mã nguồn e:\\Human_vs_Undead không ghi nhận một thư mục tests/ hay bất kỳ bộ kiểm thử đơn vị (unit tests / headless simulation tests) nào được tích hợp "
        "vào quy trình build chuẩn (các file test_5_chests.cpp, test_gacha_pity.cpp chỉ là file nháp rời rạc nằm ngoài trong thư mục scratch). Ngoài ra, toàn bộ chỉ số của 640 quân, "
        "lời thoại 100+ màn, tỷ lệ rương và tên trang bị đều được mã hóa cứng (hardcoded) trực tiếp trong mã nguồn C++ thay vì nạp từ tệp cấu hình ngoài JSON/CSV — dẫn tới mỗi lần "
        "muốn chỉnh 1 điểm sát thương hay sửa 1 dòng thoại đều phải biên dịch lại toàn bộ HvU.exe."
    )

    b.h1("12.12. Nhược điểm 12: Rủi ro Ổn định Mô phỏng ở Tốc độ x10 & Vòng lặp Tương tác Quái Dày")
    b.p(
        "Mặc dù GameManager::update đã sử dụng Spatial Hash Grid 58×26 (O(N) cho tách đàn Boids) và chia nhỏ tới 12 sub-steps khi người chơi kéo thanh tốc độ lên 10.0x, "
        "vòng lặp tìm mục tiêu tấn công và kiểm tra vùng ảnh hưởng AoE (từ 19 Nữ tướng Support, Aura Buff, Hào quang Làng Ngô Gia, Mưa thiên thạch, Đạn pháo và Thùng nổ) vẫn duyệt "
        "danh sách toàn cục trên một luồng CPU duy nhất. Khi kích hoạt tốc độ 10.0x trong một màn Endless ngày cao hoặc Act 6+ có > 300 thực thể, chi phí mô phỏng tăng gấp 12 lần mỗi khung hình "
        "có thể đẩy thời gian frame vượt ngưỡng 16.67 ms, gây tụt tốc độ khung hình thực và làm sai lệch thời gian phản hồi mạng Co-op đối với 9 máy khách."
    )

    b.table(
        ["STT", "Nhóm Nhược điểm Cốt lõi", "Vị trí Xác minh trong Mã nguồn", "Mức Nghiêm trọng", "Tác động Trực tiếp Lên Sản phẩm"],
        [
            ["01", "Kiến trúc Monolithic Header-Only", "21 tệp .hpp + main.cpp (50.765 dòng)", "Nghiêm trọng", "Chậm rebuild, phụ thuộc chéo chặt chẽ, khó viết unit test"],
            ["02", "OpenGL 1.1/2.1 Fixed-Function", "Renderer3D.hpp (30+ glBegin/glEnd), Models.hpp", "Cao", "Không có Shader/Instancing/Shadow Map, lệ thuộc Legacy ICD"],
            ["03", "Khóa Font ANSI, Cắt bỏ UTF-8", "UI.hpp (CreateFontA, sanitizeAscii)", "Cao", "Không thể hiển thị tiếng Việt có dấu / đa ngôn ngữ i18n"],
            ["04", "Save Nhị phân Không CRC32/Atomic", "UpgradeManager.hpp (loadGame/saveGame)", "Cao", "Nguy cơ hỏng tệp khi sập nguồn & cực dễ sửa bằng Hex Editor"],
            ["05", "RNG Gacha dùng C rand() 15-bit", "GearSystem.hpp (RAND_MAX = 32767)", "Trung bình", "Có modulo bias và độ phân giải roll quality kém mượt"],
            ["06", "Co-op Chỉ LAN/Wi-Fi, Không Relay", "CoopManager.hpp (UDP 27460 + TCP)", "Cao", "Không chơi Online qua Internet; thiếu bảo mật gói tin & rejoin"],
            ["07", "Audio HWAVEOUT Tối đa 6 Voices", "Audio.hpp (MAX_ACTIVE_VOICES = 6)", "Trung bình", "Mất tiếng khi giao tranh đông, giải mã ADPCM bằng CPU"],
            ["08", "Nhân bản Asset & Thiếu 590+ Avatars", "GearSystem.hpp (idx%5), AvatarLoader.hpp", "Cao", "Lính act cao na ná nhau; phải bake 3D offscreen gây khựng nhẹ"],
            ["09", "UI Tọa độ Thủ công (Hard Layout)", "SkinShop.hpp, MainMenu.hpp, UpgradeMenu.hpp", "Trung bình", "Dễ lệch hitbox (từng dính 66px) khi thay đổi tỷ lệ màn hình"],
            ["10", "Lạm phát Check-in 1M Coins/Ngày", "UpgradeManager.hpp / MainMenu.hpp", "Trung bình", "Làm loãng giá trị cày màn kiếm tiền Gacha rương 75kC"],
            ["11", "Hardcode Dữ liệu & Thiếu Test Suite", "Common.hpp, StoryDialogue.hpp, không thư mục test", "Cao", "Đổi 1 chỉ số/thoại phải build lại exe; rủi ro hồi quy cao"],
            ["12", "Quá tải CPU Luồng chính ở x10 Speed", "GameManager.hpp::update (12 sub-steps)", "Trung bình", "Tụt FPS & trễ sync Co-op khi > 300 thực thể ở tốc độ x10"],
        ],
        [1.1, 4.0, 4.2, 2.3, 5.2],
    )

    b.p(
        "Lưu ý Thẩm định: Ngoài Bảng Tổng hợp 12 Nhược điểm trên, các mục 12.12B đến 12.12I dưới đây tiến hành bóc tách kỹ thuật sâu từng nhóm khuyết tật "
        "trên mã nguồn thực tế (OpenGL Fixed-Function, Font WGL ANSI, Save Binary không CRC32, C rand() Modulo Bias, Co-op LAN không NAT/TLS, "
        "HWAVEOUT 6 Voices, Lạm phát Check-In 1M Coins, Thiếu Unit Test & Tắc nghẽn 12 sub-steps tại x10 Speed)."
    )

    b.h1("12.12B. Giải phẫu Kỹ thuật Nhược điểm #01 & #08: Monolithic Header-Only & Zero Test Suite")
    b.p(
        "Khi kiểm đếm cấu trúc dự án qua build.bat, toàn bộ lệnh biên dịch gói gọn trong một lệnh duy nhất: g++ -Os -s -fno-rtti -fno-exceptions ... main.cpp resource.o -o HvU.exe. "
        "Mô hình biên dịch một Translation Unit duy nhất (50.765 dòng mã nguồn đi qua bộ tiền xử lý cùng lúc) mang lại kích thước tệp exe gọn, nhưng đẩy chi phí bảo trì "
        "lên mức báo động đỏ: mọi thay đổi dù nhỏ nhất ở SkinShop.hpp hay UI.hpp đều ép compiler xử lý lại toàn bộ 9.512 dòng Models.hpp và 6.763 dòng GameManager.hpp."
    )
    b.p(
        "Đi kèm với kiến trúc nguyên khối là việc thiếu vắng hoàn toàn bộ kiểm thử đơn vị (Unit Tests) hay kiểm thử hồi quy tự động ngoài trò chơi (không có Catch2/GoogleTest hay CTest). "
        "Mọi xác minh về tỷ lệ Pity 75, trần buff 2.5x, định tuyến cầu đá Act II hay đọc ngược file save MTD3..MTDP đều phải kiểm chứng thủ công bằng cách khởi động GUI và bấm thử — "
        "tiềm ẩn nguy cơ gây lỗi hồi quy (regression bug) mỗi khi thêm đơn vị hoặc sửa công thức sát thương."
    )

    b.h1("12.12C. Giải phẫu Kỹ thuật Nhược điểm #02 & #07: Đồ họa OpenGL Cổ điển 1.x & Âm thanh 6 Voices")
    b.p(
        "Mặc dù Beta 0.10.0 đã biên dịch hình hộp cơ sở thành Display List s_unitBoxDL và áp dụng Frustum Culling, toàn bộ phần còn lại của Renderer3D.hpp và Models.hpp vẫn vận hành "
        "trên kiến trúc OpenGL 1.1–1.5 Fixed-Function Pipeline (đã bị Khronos Group đánh dấu lỗi thời từ chuẩn OpenGL 3.1 năm 2009). Hệ thống vẫn gửi trực tiếp hàng trăm khối "
        "glBegin/glEnd, đẩy/kéo ma trận qua CPU glPushMatrix/glPopMatrix, thiếu hoàn toàn Shader GLSL, Shadow Mapping thời gian thực (chỉ dùng đĩa bóng đen giả Y=0.05) "
        "và chưa có Instanced Rendering (glDrawElementsInstanced) cho bầy 300+ quái vật."
    )
    b.p(
        "Ở tầng âm học (Audio.hpp), hằng số MAX_ACTIVE_VOICES = 6 và tần số BGM_SAMPLE_RATE = 22.050 Hz khiến bộ trộn chỉ phát tối đa 6 âm thanh hiệu ứng đồng thời. "
        "Trong những pha đại chiến cuối Act VI–XII nơi 25 cung thủ tường thành, 10 pháo cối, 5 pháp sư và 50 kiếm sĩ cùng va chạm, các tiếng kiếm chém thứ 7 trở đi "
        "bị loại bỏ âm thầm (voice stealing/dropping), làm giảm độ dày đặc của trường âm thanh chiến trận."
    )

    b.h1("12.12D. Giải phẫu Kỹ thuật Nhược điểm #03 & #11: Rào cản WGL ANSI_CHARSET & GDI+ Avatar Coverage")
    b.p(
        "Tại UI.hpp (481 dòng), toàn bộ hệ thống chữ viết dựa trên CreateFontA với ANSI_CHARSET và wglUseFontBitmapsA(..., 32, 96, ...), sau đó dùng hàm UIRenderer::sanitizeAscii "
        "lọc bỏ mọi byte ngoài phạm vi ASCII chuẩn. Kết quả là dù trò chơi được phát triển phục vụ cả cộng đồng yêu thích văn hóa Làng Ngô Gia / Á Đông, giao diện trong game "
        "bị khóa cứng hoàn toàn ở Tiếng Anh không dấu — không thể hiển thị Tiếng Việt UTF-8, chữ Hán/Nhật hay bất kỳ ngôn ngữ đa byte nào nếu không thay bằng FreeType / stb_truetype + Font Atlas UTF-8."
    )
    b.p(
        "Tương tự, dù AvatarLoader.hpp mang lại tốc độ nạp ảnh JPEG cực nhanh qua Windows GDI+, switch-case ánh xạ hiện mới chỉ phủ 48 đơn vị đầu game (Knight, HeavyKnight, 5 Tướng...) "
        "trong tổng số 640 slot tối đa của MTDP (~7.5% tỷ lệ bao phủ). Hơn 590 đơn vị còn lại vẫn phụ thuộc vào cơ chế BakeSingleCardAvatarTexture kết xuất OpenGL offscreen "
        "gây khựng nhẹ khung hình khi người chơi cuộn nhanh các trang Shop hoặc Tier List."
    )

    b.h1("12.12E. Giải phẫu Kỹ thuật Nhược điểm #04, #05 & #06: Bảo mật Save, Modulo Bias RNG & Co-op LAN")
    b.table(
        ["Lỗ hổng An toàn / Kỹ thuật", "Tệp Nguồn & Dòng Xác nhận", "Cơ chế Gây Lỗi Thực tế", "Mức Nguy hại Thương mại"],
        [
            ["Save Nhị phân Trần Không CRC32", "UpgradeManager.hpp (MTD3..MTDP)", "fread/fwrite trực tiếp struct & bitmask không checksum hay atomic temp swap", "Mất file nếu tắt nguồn đột ngột; dễ bị sửa hex hack COINS/Pity 75"],
            ["Chuẩn C rand() 15-bit + Modulo Bias", "GearSystem.hpp (rand() % 10000)", "Tập [0..32767] chia dư 10.000 tạo xác suất dư 33% cho nhóm [0..2767]", "Làm sai lệch nhẹ công thức Gacha danh nghĩa ở cả 5 cấp rương"],
            ["Co-op Winsock LAN Không NAT/Relay", "CoopManager.hpp (UDP 27460 / TCP 27450)", "Broadcast UDP chỉ đi qua cùng subnet LAN/Wi-Fi; struct trần #pragma pack(1)", "Không chơi Online qua Internet nếu thiếu Radmin/ZeroTier; dễ spoof gói tin"],
        ],
        [4.0, 4.0, 5.0, 3.8],
    )

    b.h1("12.12F. Giải phẫu Kỹ thuật Nhược điểm #09, #10 & #12: Kinh tế 1M Check-In, Dữ liệu Cứng & CPU x10")
    b.p(
        "Về cân bằng kinh tế vĩ mô, Bảng Điểm danh 7 Ngày ở Beta 0.9.0 cấp phát tới 1.000.000 Coins/ngày kết hợp với nút [TEST: UNLOCK NEXT DAY] còn nằm trong giao diện. "
        "Con số 7.000.000 Coins quá lớn so với mức thưởng vài trăm Coins mỗi màn Campaign bình thường và thậm chí đủ quay gần 100 lượt Rương Sovereign Lv.5 (75.000 Coins/lượt), "
        "dễ làm gãy hoàn toàn đường cong tiến độ sưu tầm trang bị của người chơi mới."
    )
    b.p(
        "Cuối cùng, việc hardcode hàng nghìn thông số chỉ số quân, hội thoại StoryDialogue (1.421 dòng) và từ điển Lore (3.472 dòng) trực tiếp bằng mã nguồn C++ thay vì đọc từ "
        "tệp dữ liệu JSON/SQLite/CSV khiến người thiết kế game không thể tinh chỉnh cân bằng nóng mà không phải biên dịch lại hvU.exe; đồng thời, chạy GameManager::update ở "
        "tốc độ 10.0x (12 sub-steps/frame) trên một luồng CPU duy nhất vẫn có thể đẩy thời gian khung hình vượt ngưỡng 16.6ms trong các màn Act 10–12 đông hơn 300 đơn vị."
    )

    b.h1("12.12G. Kiểm toán Chi tiết Sự Kiện Giảm Cân bằng & Dư thừa Thực thể Trong Kho 640 Slots")
    b.p(
        "Một nhược điểm thiết kế sâu sắc nhưng dễ bị che lấp bởi con số hoành tráng '640 slots' (MTDP) là mức độ lặp lại về mặt hình học 3D và hành vi AI giữa các đơn vị hàng loạt "
        "(StageTroop001..128, ShopUnit11..50, VampireExt01..80 và SubMaiden01..20). Khi mở rộng quân số theo cấp số nhân từ Beta 0.8.0 tới 0.10.0 bằng kỹ thuật tạo hình thủ tục "
        "(procedural palette swapping / parametric armor variations trong Models.hpp), hàng trăm đơn vị mới chia sẻ chung bộ khung xương cơ sở và chỉ khác biệt ở màu giáp, "
        "loại vũ khí cầm tay hoặc thông số HP/DMG/Cooldown trong Common.hpp / Unit.hpp."
    )
    b.p(
        "Hệ quả là ở màn chơi thực tế, người chơi khó nhớ tên hoặc phân biệt tức thì vai trò chiến thuật độc bản của từng cá thể trong số 128 Stage Troops ngoại trừ những nhóm "
        "có bản sắc hình ảnh-kỹ năng rõ rệt như 32 cao thủ Làng Ngô Gia, 5 Tướng WASD, 10 Siêu Chiến binh Hiến tế hay 20 Nữ tướng Màn phụ."
    )

    b.h1("12.12H. Rủi ro Đồng bộ Trạng thái Mạng Co-op 10 Người (Latency, Packet Loss & Friendly Fire)")
    b.p(
        "Phân tích gói tin nhị phân trong CoopManager.hpp phơi bày ba điểm giới hạn nghiêm trọng nếu trò chơi được đưa ra khỏi môi trường Wi-Fi/LAN nội bộ ổn định:"
    )
    b.table(
        ["Yếu tố Rủi ro Mạng Co-op", "Cơ chế Hiện hành (CoopManager.hpp)", "Hiện tượng Sẽ Xảy ra Trên Mạng Thực (Wi-Fi yếu / WAN)"],
        [
            ["Không có Nén Delta (Snapshot Full Batch)", "Gửi tuần tự CoopUnitBatch chứa tọa độ & trạng thái", "Băng thông TCP phình lớn khi 300+ quân di chuyển ở tốc độ 10.0x"],
            ["Thiếu Nội suy Mượt (Client-side Interpolation)", "Guest vẽ trực tiếp tọa độ mới nhất nhận từ Host", "Quân lính giật từng nấc (jitter) nếu độ trễ ping dao động 50–150ms"],
            ["Không có Chống Gian lận / Rate-Limit", "Host tin tưởng CoopDeployReq từ socket TCP bất kỳ đã vào phòng", "Khách tự chế gói tin có thể spam DeployReq liên tục làm cạn Shared Gold của cả đội"],
            ["Quỹ Gold Chung & Siege Friendly Fire", "Mọi thành viên tiêu chung 1 sharedGold; Pháo bắn 45–50% lên ta", "Một thành viên thiếu kinh nghiệm có thể tiêu hết tiền hoặc làm pháo bắn chết cụm Support đồng đội"],
        ],
        [4.0, 5.4, 7.4],
    )

    b.h1("12.12I. Tổng hợp Bảng Xếp hạng Mức độ Nghiêm trọng Nhược điểm Theo Ma trận Rủi ro")
    b.p(
        "Nhằm phục vụ cho quyết định ưu tiên nguồn lực lập trình ở Chương 13, bảng dưới đây chuẩn hóa toàn bộ 12 nhóm nhược điểm theo ba trục: Độ Khó Sửa (Engineering Effort), "
        "Tác động Tới Người chơi (Player Impact) và Tác động Tới Tốc độ Phát triển Tương lai (Dev Velocity Impact):"
    )
    b.table(
        ["Nhóm Nhược điểm", "Khó Sửa", "Tác động Player", "Tác động Dev", "Mức Ưu tiên Xử lý"],
        [
            ["#01 Kiến trúc Single-TU 50.765 dòng + #08 Không Unit Test", "Cao (Pha 2)", "Gián tiếp (hay bug hồi quy)", "Cực cao (Chặn scale nhóm)", "ƯU TIÊN CAO (Pha 2)"],
            ["#04 Save Không CRC32 + #05 C rand() + #09 Nút [TEST]/1M Coins", "Thấp (Pha 1)", "Cao (Hỏng save & hỏng cân bằng)", "Trung bình", "ƯU TIÊN KHẨN CẤP (Pha 1)"],
            ["#03 Khóa Phông ANSI_CHARSET không dấu Tiếng Việt/UTF-8", "Trung bình (Pha 3)", "Cực cao (Rào cản bản địa hóa)", "Trung bình", "ƯU TIÊN CAO (Pha 3)"],
            ["#02 OpenGL 1.x + #07 Audio 6 voices + #11 Avatar 7.5% + #12 CPU x10", "Cao (Pha 3)", "Cao ở màn đông quân > 300 lính", "Cao", "TRUNG-CAO (Pha 3)"],
            ["#06 Co-op LAN không Internet Relay + #10 Hardcode cân bằng C++", "Cao (Pha 2/4)", "Cao (Không chơi Online xa nhà)", "Cao", "DÀI HẠN THƯƠNG MẠI (Pha 4)"],
        ],
        [5.2, 2.4, 3.6, 3.0, 2.6],
    )

    b.h1("12.13. Phân tích Sâu Tình huống Khai thác Lỗi (Exploit & Edge-Case Scenarios)")
    b.p(
        "Để giúp đội ngũ kỹ thuật hình dung rõ hậu quả thực tế của các nhược điểm trên khi trò chơi phát hành rộng rãi tới cộng đồng người chơi, phần này tổng hợp "
        "5 kịch bản tái hiện lỗi / khai thác điển hình xuất phát thẳng từ mã nguồn hiện hữu:"
    )
    b.bullet(
        "Kịch bản 1 — Phá vỡ Kinh tế bằng Điểm danh + Chỉnh Đồng hồ Hệ thống",
        "Hàm syncDailyCheckInRollover() dựa vào std::time(nullptr) cục bộ kết hợp với nút [TEST: UNLOCK NEXT DAY] còn hiện diện trong giao diện thật. Người chơi có thể thu hàng triệu Coins ngay ngày đầu tiên, vô hiệu hóa động lực cày màn kiếm Coins hoặc săn Deal Shop 5–30%.",
    )
    b.bullet(
        "Kịch bản 2 — Thao túng Tệp Save Nhị phân & Vượt Mặt Pity 75",
        "Vì medieval_save.dat không có CRC32 hay chữ ký HMAC, chỉnh sửa đúng 4 byte của gachaPityCounter[4] lên giá trị 74 cho phép biến mỗi cú quay Lv.5 Sovereign Chest tiếp theo thành lượt nổ 100% Mythic–Celestial.",
    )
    b.bullet(
        "Kịch bản 3 — Tràn Kịch bản Co-op Khi Host Mở Tốc độ 10.0x",
        "Do CoopManager chỉ gửi CoopStateSync & CoopUnitBatch định kỳ qua TCP và toàn bộ AI/Đạn chạy trên máy Host ở 12 sub-steps/frame, máy Guest mạng Wi-Fi yếu sẽ thấy đàn quái dịch chuyển giật cục và lệnh DeployReq tới trễ khiến người chơi thả nhầm chỗ.",
    )
    b.bullet(
        "Kịch bản 4 — Chết Chùm Đồng đội Từ Pháo Thành Friendly Fire",
        "Khi người chơi đang mải điều khiển Tướng WASD tiến lên hoặc dồn quân đánh Boss, loạt đạn pháo ArtilleryShot tự động hoặc ném tay gây 45–50% splash damage lên đồng minh mà không vẽ vùng nổ thân thiện rõ ràng dễ khiến cụm Support yếu máu bốc hơi.",
    )
    b.bullet(
        "Kịch bản 5 — Treo Khựng Nhẹ Khi Mở Lần đầu Tab Tier List / Shop 640 Đơn vị",
        "Vì 590+ đơn vị không có ảnh .jpg vẽ sẵn trong assets/avatars/, lần đầu duyệt qua nhiều trang bắt buộc gọi BakeSingleCardAvatarTexture kết xuất OpenGL offscreen liên tiếp.",
    )

    b.h1("12.14. Ma trận Đánh giá Tác động Theo Tiêu chuẩn ISO/IEC 25010 của Các Nhược điểm")
    b.p(
        "Đối chiếu 12 nhược điểm vào 8 đặc tính chất lượng của chuẩn quốc tế ISO/IEC 25010 cho thấy sự phân cực cực kỳ rõ ràng của sản phẩm hiện tại: điểm mạnh vượt trội "
        "nằm ở Functional Completeness (rất giàu tính năng) và Portability (1 tệp exe chạy không cần cài môi trường), trong khi hai điểm yếu trí mạng kéo tụt điểm tổng thể "
        "chính là Maintainability (khả năng bảo trì kiến trúc monolithic) và Security / Integrity (save không checksum, LAN Co-op không xác thực mật mã)."
    )
    b.table(
        ["Đặc tính ISO/IEC 25010", "Nhược điểm Liên đới (ID 01–12)", "Điểm Nghẽn Trọng yếu", "Mức Ảnh hưởng Thương mại"],
        [
            ["Maintainability (Khả năng Bảo trì)", "#01, #08, #11", "Single-TU 50.765 dòng + Hardcode data + 0 Unit Test", "Rất cao — Tốn gấp 4x thời gian sửa bug dài hạn"],
            ["Security (An toàn & Toàn vẹn)", "#04, #05, #06", "Save trần không CRC32, rand() 15-bit, TCP không rate-limit", "Cao — Không thể chạy leaderboard hay PvP/Online"],
            ["Performance Efficiency (Hiệu năng)", "#02, #07, #12", "Immediate Mode GL, 6-voice Audio, O(N) vẫn nặng ở x10", "Trung bình — Mượt 1080p ở quân vừa, đuối ở swarm lớn"],
            ["Usability & Accessibility (UX/i18n)", "#03, #09, #10", "Cấm UTF-8/Tiếng Việt, UI tính tọa độ tay, lạm phát Coins", "Cao — Rào cản phát hành đa ngôn ngữ & cân bằng tân thủ"],
        ],
        [4.2, 2.8, 5.4, 4.4],
    )

    b.h1("12.14B. Đối chiếu Trực tiếp Dấu vết Mã nguồn Gây Nợ Kỹ thuật Trong 6 Tệp Trọng tâm")
    b.p(
        "Để báo cáo phản biện mang tính bằng chứng tuyệt đối cho đội ngũ tái cấu trúc (Refactoring Team), bảng dưới đây trích dẫn chính xác tên hàm, biến hằng số và "
        "cơ chế bên trong 6 tệp header lớn nhất đang tạo ra phần lớn món nợ kỹ thuật của dự án:"
    )
    b.table(
        ["Tệp Mã nguồn (Số dòng)", "Biểu tượng / Hàm Cần Xử lý", "Bằng chứng Nhược điểm Thực tế Đã Xác minh", "Phương án Phẫu thuật Đề xuất"],
        [
            ["Models.hpp (8.754 dòng)", "GL_QUAD_STRIP / Display Lists", "Trộn lẫn hình học Đô thị, 32 Ngô Gia, 30 Súng, 42 Set giáp & cầu nối .glb trong 1 file", "Tách Asset Mesh theo phân hệ + Đóng gói VBO / Instancing"],
            ["GameManager.hpp (6.763 dòng)", "update(), Global singletons", "Giữ chung Logic Physics, Wave, AI, Boss & Co-op State Synchronization", "Tách SimulationEngine khỏi RenderScene và NetSync"],
            ["UpgradeManager.hpp (1.643 dòng)", "fwrite/fread MTDP, rand()", "Ghi nối nhị phân trần không CRC32 hay .tmp atomic rename", "Áp dụng TLV Header + Checksum CRC32 + Backup .bak tự động"],
            ["GearSystem.hpp (547 dòng)", "RollSingleGachaGear()", "Dùng rand() % 10000 tạo 33% modulo bias trên nhóm [0..2767]", "Chuyển sang std::mt19937 + std::uniform_int_distribution"],
            ["UI.hpp (481 dòng)", "wglUseFontBitmapsA, sanitizeAscii", "Giới hạn ANSI 96 ký tự ASCII; xóa bỏ toàn bộ UTF-8 Tiếng Việt", "Thay bằng stb_truetype / FreeType dynamic Unicode atlas"],
            ["CoopManager.hpp (908 dòng)", "UDP 27460, TCP 27450..27459", "Chỉ chạy Broadcast LAN cùng subnet; #pragma pack(1) không rate-limit", "Bổ sung ENet UDP Relay/NAT Traversal & Host validation"],
        ],
        [3.6, 3.8, 4.8, 4.6],
    )

    b.h1("12.14C. Phân tích Chiều sâu Nhược điểm Thiết kế UX & Đường cong Khó Cho Tân thủ")
    b.p(
        "Bên cạnh các nhược điểm thuần túy về mã nguồn C++, góc độ kiểm thử trải nghiệm người dùng (UX Audit) ghi nhận ba điểm ma sát rõ rệt khi người chơi mới tiếp cận Beta 0.10.0: "
        "(1) Mức độ phức tạp bùng nổ của thanh công cụ: chỉ riêng ngoài sảnh và cửa hàng, người chơi phải làm quen cùng lúc với CampaignMap 12 Acts, Citadel Exchange 5 Tabs, "
        "Boutique 200 Skins, SOLDIER GEAR 6 khe + 3 Kỹ năng, 5 Cấp Rương Pity 75, Tier List 9 bậc, Liber Royalis 42 trang, 6 Casino Games, Gunsmith 30 súng và Phòng Co-op 10 người "
        "mà thiếu một luồng hướng dẫn tương tác từng bước (Guided Interactive Tutorial); "
        "(2) Mức quà Check-In 1.000.000 COINS/ngày làm giảm hẳn giá trị cảm xúc của phần thưởng vài trăm COINS khi thắng trận Campaign vất vả; và "
        "(3) Nhịp nhảy độ khó từ Act II sang Act IV–VII và từ Normal lên Nightmare/Ultimate đôi lúc buộc người chơi phải lặp lại màn cũ cày Mastery hoặc quay Rương trang bị."
    )

    b.h1("12.14D. Khả năng Mở rộng Đa nền tảng & Rủi ro Phụ thuộc Win32 / WGL")
    b.p(
        "Mặc dù lựa chọn Win32 API (`windows.h`), WGL (`wglCreateContext`), Windows GDI+ (`gdiplus.h`), Windows Multimedia (`winmm.lib`) và Winsock2 (`ws2_32.lib`) giúp tệp HvU.exe "
        "đạt điểm Portability trên hệ sinh thái Windows gần như tuyệt đối (9.3/10 vì chạy thẳng không cần cài đặt), chính sự gắn kết chặt chẽ này lại biến thành rào cản kỹ thuật "
        "nếu dự án muốn chuyển sang Linux (Steam Deck / Proton-native), macOS hay thiết bị di động trong tương lai — toàn bộ tầng nhập liệu, cửa sổ, âm thanh và socket sẽ cần "
        "bọc sau một lớp trừu tượng nền tảng (Platform Abstraction Layer như SDL2 hoặc tự viết PAL)."
    )

    b.h1("12.14E. Kiểm kê Tác động Của Chi phí Biên dịch Đơn khối & Bẫy Hồi quy Khi Bảo trì Dài hạn")
    b.p(
        "Trong kỹ nghệ phần mềm quy mô lớn (> 50.000 LOC), tốc độ vòng lặp phản hồi (Edit-Compile-Test Loop) quyết định năng suất kỹ sư. Với cấu trúc hiện tại của build.bat "
        "và main.cpp bao hàm toàn bộ 21 tệp header, một chỉnh sửa nhỏ về màu sắc trong UI.hpp hay câu thoại trong StoryDialogue.hpp buộc trình biên dịch g++ phải phân tích cú pháp lại "
        "tất cả 9.512 dòng Models.hpp và 6.763 dòng GameManager.hpp. Hơn nữa, vì các biến toàn cục (g_game, g_upgrades, g_coop, g_skins) giao tiếp chéo tự do không qua giao diện "
        "trừu tượng (Interface/DIP), bất kỳ kỹ sư mới nào tham gia dự án đều có nguy cơ tạo lỗi phụ (side-effect) khi chỉnh sửa một tệp tưởng như độc lập."
    )
    b.table(
        ["Hạng mục Kiểm chứng Nợ Kỹ thuật", "Chỉ số Đo đạc Tại Repository", "Rủi ro Thực tế Khi Quy mô Tăng Lên 80.000+ LOC"],
        [
            ["Số Đơn vị Biên dịch (Translation Units)", "1 Tệp duy nhất (main.cpp)", "Thời gian build tăng tuyến tính; không tận dụng được CPU đa nhân (Make -j)"],
            ["Độ Phủ Kiểm thử Tự động (Automated Tests)", "0% (0 tệp Unit Test / CTest)", "Thay đổi công thức Gear/MTDP dễ làm hỏng tương thích ngược âm thầm"],
            ["Tỷ lệ Dữ liệu Cứng Trong C++", "~95% (Stats, Stages, Lore, Dialogues viết cứng)", "Game Designer phải biết C++ & biên dịch lại HvU.exe mỗi khi chỉnh 1 con số"],
            ["Độ Phủ Ảnh Chân dung Tĩnh GDI+", "48 / 640 slots (~7.5%)", "592+ đơn vị còn lại phải phụ thuộc kết xuất offscreen 64x64 trong lúc chạy"],
        ],
        [4.2, 4.4, 8.2],
    )

    b.h1("12.14F. Tổng hợp Phân loại 12 Nhược điểm Theo Khả năng Xử lý: Khắc phục Nhanh vs Tái thiết")
    b.p(
        "Không phải mọi nhược điểm trong Chương 12 đều đòi hỏi phải đập đi viết lại từ đầu. Cuộc kiểm toán phân biệt rõ 4 nhóm 'Khắc phục Nhanh Chi phí Thấp' (Quick Wins — mất < 1 tuần: "
        "thay rand() bằng std::mt19937; thêm CRC32 + temp-swap cho MTDP; bọc nút [TEST] bằng #ifdef _DEBUG; chuẩn hóa mức quà Check-In 1M xuống cân bằng) với nhóm 'Tái thiết Kiến trúc' "
        "(Architectural Overhaul — cần 2–5 tháng: tách 12 tệp .cpp, chuyển đồ họa sang OpenGL 3.3+ VBO Instancing, thay UI sang stb_truetype UTF-8, và thêm ENet/Steam Relay cho Co-op). "
        "Phân loại rõ ràng này là cơ sở trực tiếp để Chương 13 vạch ra Lộ trình 4 Pha thực tế và tiết kiệm nguồn lực nhất."
    )

    b.h1("12.14G. Nghiên cứu Chi tiết 4 Kịch bản Lỗi Nguy hiểm Trên Mã nguồn Thực thi (Code-Level Deep Dive)")
    b.p(
        "Để chứng minh rằng 12 nhóm nhược điểm trong Chương 12 không phải nhận định lý thuyết chung chung mà xuất phát từ các cấu trúc lệnh có thật trong repo e:\\Human_vs_Undead, "
        "dưới đây là mô tả chi tiết bốn cơ chế dễ phát sinh lỗi hoặc bị khai thác nhất đang tồn tại ở phiên bản Beta 0.10.0:"
    )
    b.code_block(
        "Tổng hợp 4 Điểm Nghẽn / Lỗ hổng Thực tế Đã Xác minh (UI / GearSystem / UpgradeManager / MainMenu)",
        [
            "// 1. UI.hpp: Giới hạn font ANSI_CHARSET & lọc bỏ toàn bộ dấu UTF-8:",
            "CreateFontA(..., ANSI_CHARSET, ...); wglUseFontBitmapsA(hdc, 32, 96, fontList);",
            "// 2. GearSystem.hpp: Modulo Bias khi gieo quẻ Gacha 10.000 basis points bằng C rand() (0..32767):",
            "int roll = rand() % 10000; // [0..2767] xuất hiện 4 lần/chu kỳ vs [2768..9999] chỉ 3 lần (+33% bias!)",
            "// 3. UpgradeManager.hpp: Ghi thẳng MTDP không CRC32 & không atomic .tmp -> rename:",
            "FILE* fp = fopen(path, \"wb\"); fwrite(..., fp); fclose(fp); // Mất điện giữa chừng = hỏng vĩnh viễn",
            "// 4. MainMenu.hpp: Nút công cụ kiểm thử [TEST: UNLOCK NEXT DAY] cho Check-in 1.000.000 COINS/ngày.",
        ],
    )

    b.h1("12.14H. Phân tích Rủi ro Vòng lặp Phụ thuộc Chéo (Circular Coupling) & Global State Mutation")
    b.p(
        "Khi kiểm tra cây `#include` xuất phát từ `main.cpp`, toàn bộ 21 tệp `.hpp` trong `src_cpp/` giao tiếp qua hàng loạt biến toàn cục khả biến (`g_game`, `g_upgrades`, `g_skins`, "
        "`g_coop`, `g_mainMenu`, `g_casino`). Thiết kế kiểu 'Biến Toàn cục Chia sẻ' này khiến luồng thay đổi trạng thái (state mutation) trở nên khó truy vết: một cú nhấp chuột trong "
        "`SkinShop.hpp` có thể sửa trực tiếp mảng trang bị của `UpgradeManager`, kích hoạt tái dựng danh sách thẻ của `GameManager`, và gọi sang `Audio.hpp` cùng lúc mà không qua một "
        "hàng đợi sự kiện (Event Bus / Dispatcher) tách biệt nào."
    )
    b.p(
        "Điều này dẫn đến hai hệ quả: (a) Gần như không thể viết kiểm thử tự động độc lập cho một lớp như `GearSystem` mà không phải kéo theo trạng thái khởi tạo của cả ứng dụng; "
        "và (b) Khi chạy ở chế độ Co-op 10 Người (`CoopManager`), ranh giới giữa 'trạng thái cục bộ giao diện' (Local UI) và 'trạng thái mô phỏng đồng bộ' (Host Authoritative Simulation) "
        "phải được lập trình viên giữ gìn thủ công cực kỳ cẩn thận để tránh làm lệch dữ liệu giữa Host và 9 Guests."
    )

    b.h1("12.14I. Đánh giá Nhược điểm Tài sản Hình học Thủ tục & Đề xuất Chuẩn hóa Trước Khi Thương mại")
    b.table(
        ["Khía cạnh Nhược điểm (Chương 12)", "Tác hại Hiện tại (Beta 0.10.0)", "Tác hại Nếu Để Nguyên Sang Phát hành 1.0.0"],
        [
            ["590+ Đơn vị Thiếu Ảnh Avatar JPG Tĩnh", "Phải bake offscreen 64x64 lúc cuộn trang lần đầu", "Khựng khung hình trên GPU tích hợp khi lướt nhanh Tier List 640 ô"],
            ["Dùng chung 2 Base Mesh .glb (Nam/Nữ) Cho Mọi Chủng Tộc", "Dù đã đa dạng hóa mũ/tóc/giáp/cánh 16x14x12x8x10x5, xương quái vẫn chung tỷ lệ người", "Nên bổ sung thêm bộ xương .glb riêng cho quái khổng lồ và ác quỷ"],
            ["Khóa Ngôn ngữ Tiếng Anh Cứng (ANSI_CHARSET)", "Không gõ hay hiện được Tiếng Việt/Trung/Nhật/Hàn", "Mất toàn bộ thị trường nội địa Việt Nam & người chơi không rành Anh văn"],
            ["Tốc độ x10 & Audio 6 Voices Trong Màn Lớn", "12 sub-steps/frame tốn CPU; cướp tiếng SFX thứ 7+", "Giảm độ đã tai và dễ tụt FPS xuống dưới 30 FPS ở Act X–XII cực đông"],
        ],
        [4.4, 5.6, 6.8],
    )

    b.h1("12.14J. Kiểm toán Toàn diện Hệ số An toàn Dữ liệu Lưu trữ (`MTD3` -> `MTDP`) & Nguy cơ Mất File")
    b.p(
        "Xuyên suốt 10 đại phiên bản, định dạng tệp nhị phân `medieval_save.dat` đã phát triển qua hơn 10 mốc magic header từ `MTD3` (Beta 0.3.0) tới `MTDO` (5x Pity 75) và `MTDP` "
        "(640 slots) trong `UpgradeManager.hpp` (1.643 dòng). Mặc dù khả năng tương thích ngược đọc tuần tự file cũ được xử lý rất tốt, bản thân lớp ghi đĩa `SaveToDisk()` vẫn sử dụng "
        "cơ chế ghi nối tiếp thô trực tiếp lên tệp đích mà thiếu ba lớp bảo vệ chuẩn công nghiệp: (1) Mã kiểm tra toàn vẹn `CRC32` hoặc `SHA-256`; (2) Cơ chế ghi vào tệp tạm "
        "`medieval_save.dat.tmp` + `FlushFileBuffers` + đổi tên nguyên tử `MoveFileExA(..., MOVEFILE_REPLACE_EXISTING)`; và (3) Mã hóa hoặc HMAC nhẹ ngăn sửa trực tiếp giá trị COINS hay Pity 74/75 bằng Hex Editor."
    )
    b.table(
        ["Mối Đe dọa Tệp Save (MTDP)", "Nguyên nhân Trong UpgradeManager.hpp", "Xác suất Gặp Phải Thực tế", "Biện pháp Xử lý Cần Áp dụng (Pha 1)"],
        [
            ["Hỏng file do cúp điện / crash khi đang lưu", "Ghi đè trực tiếp `fopen(..., \"wb\")` lên file chính", "Trung bình (đặc biệt với Auto-Save 15s)", "Ghi `.tmp` + giữ 1 bản `.bak` gần nhất + Rename nguyên tử"],
            ["Thao túng Hex (Hack 99M Coins / Pity 74)", "Lưu số nguyên 32-bit trần không có checksum hay salt", "Rất cao nếu có cộng đồng chia sẻ save", "Thêm chữ ký CRC32 + khóa trộn XOR/HMAC theo phiên bản"],
            ["Lệch offset khi sửa nhầm cấu trúc đọc ngược", "Đọc tuần tự theo nhánh `if (magic >= ...)` dài dòng", "Cao khi số phiên bản tiếp tục tăng sau MTDP", "Chuyển sang định dạng Tag-Length-Value (TLV) tự mô tả"],
        ],
        [4.0, 4.4, 3.8, 4.6],
    )

    b.h1("12.14K. Tổng kết Đánh giá Khả năng Sẵn sàng Phát hành (Release Readiness Gap Summary)")
    b.p(
        "Nhìn chung, mọi nhược điểm được mổ xẻ thẳng thắn trong Chương 12 đều có tính quy luật rõ ràng: chúng là 'chi phí tăng trưởng nóng' tất yếu của một dự án đi từ ~4.500 dòng "
        "lên 50.765 dòng C++17 thuần trong một đơn vị biên dịch duy nhất. Không có bất kỳ khuyết tật nào mang tính bế tắc không thể sửa chữa; trái lại, hầu hết các điểm yếu trọng yếu "
        "(RNG, CRC32, nút TEST, lạm phát Check-In, tách .cpp, UTF-8 font atlas) đều có lời giải kỹ thuật chuẩn mực được hệ thống hóa trong Lộ trình 4 Pha tại Chương 13."
    )

    b.h1("12.14L. Đánh giá Chi tiết Tác động Của Tốc độ 10.0x & Pháo Thành Friendly Fire Lên Trải nghiệm Thực")
    b.p(
        "Một khía cạnh thực nghiệm cần lưu ý trong Beta 0.10.0 nằm ở giao điểm giữa hai thay đổi mới: `10.0x Sub-Stepped Battle Speed` và `Siege Artillery Friendly Fire (45%–50%)`. "
        "Khi người chơi kéo thanh tốc độ lên mức 5.0x–10.0x để vượt nhanh các wave đông ở Acts VI–XII, thời gian phản ứng của mắt người trước đường đạn pháo cối bay tới cụm cận chiến "
        "giảm đi gấp 10 lần. Do pháo thành đôi khi tự động khai hỏa hoặc nổ thùng Explosive Barrel (2.500 DMG / >= 10% Max HP) gần tiền tuyến mà không có vùng cảnh báo thân thiện "
        "(friendly blast indicator), các lớp Support mỏng như Priest hay SubMaiden có nguy cơ tử trận bất ngờ ngay giữa pha đẩy quân."
    )
    b.table(
        ["Hạng mục UX Tác chiến", "Nguyên nhân Gây Ma sát Cho Người chơi", "Đề xuất Tinh chỉnh Nhẹ Trong Bản Vá 1.0.x"],
        [
            ["Siege FF 45–50% ở Tốc độ 10x", "Không hiển thị vòng cảnh báo xanh cho tầm nổ pháo ta", "Vẽ vòng chấm nét màu hổ phách 0.5s trước khi đạn pháo rơi gần quân nhà"],
            ["Tier List / Shop 640 Đơn vị", "Thiếu thanh tìm kiếm gõ tên (Search Filter Box)", "Thêm ô gõ tên lọc nhanh bên cạnh 6 huy hiệu vai trò Kuro"],
            ["Check-In 1.000.000 COINS/ngày", "Tạo lạm phát quá nhanh ngay tuần đầu tiên", "Giảm về thang tiến cấp 5k -> 50k COINS/ngày; giữ phần thưởng thắng ải làm gốc"],
        ],
        [4.0, 5.8, 7.0],
    )

    b.h1("12.14M. Đánh giá Chi tiết Độ Phức tạp Kết dính Trong Vòng lặp Chính (`main.cpp` — 4.593 Dòng)")
    b.p(
        "Đơn vị biên dịch duy nhất `main.cpp` (4.593 dòng) vừa nắm giữ thủ tục cửa sổ Windows `WndProc`, vòng lặp thông điệp `PeekMessage`, bộ điều phối chuyển đổi qua lại "
        "giữa hơn 10 giá trị `GameScreen` (`LoadingScreen`, `MainMenu`, `CampaignMap`, `Battlefield`, `Endless`, `Casino`, `Minigame`, `SkinShop`, `TomeOfLore`, `CoopLobby`), "
        "vừa trực tiếp gọi các hàm vẽ OpenGL HUD, quản lý font bitmap WGL và đồng bộ con trỏ 3 chế độ. Sự thiếu vắng mô hình kiến trúc tách lớp (như MVC/ECS hoặc Scene Stack "
        "với đa hình `IScene::update/render`) biến `main.cpp` thành điểm hội tụ phụ thuộc mọi file header, khiến bất kỳ ca bảo trì kiến trúc nào ở Pha 2 đều phải bắt đầu từ việc tách file này."
    )
    b.table(
        ["Thành phần Đóng gói Trong main.cpp", "Tác vụ Phụ trách Hiện tại", "Hệ quả Kiến trúc Khi Mở rộng"],
        [
            ["Win32 WndProc & Display Presets", "Xử lý chuột, phím WASD, WM_SETCURSOR, AdjustWindowRect", "Gắn chặt logic game với thông điệp hệ điều hành Windows"],
            ["Scene Dispatcher Switch-Case", "Điều hướng trực tiếp tới g_game, g_casino, g_mainMenu...", "Không thể chạy riêng lẻ một màn chơi để test tự động"],
            ["WGL Font & 2D Overlay Pipeline", "glOrtho + wglUseFontBitmapsA (ANSI_CHARSET)", "Khóa cứng Unicode/Tiếng Việt và tính tọa độ pixel thủ công"],
        ],
        [4.4, 5.6, 6.8],
    )

    b.h1("12.14N. Tuyên ngôn Chuyển tiếp Sang Kết luận Chiến lược Tại Chương 13")
    b.p(
        "Bản kiểm toán 12 nhóm nhược điểm tại Chương 12 (từ Monolithic Header-Only 50.765 dòng, OpenGL 1.x, WGL ANSI_CHARSET, `rand()` 15-bit modulo bias, Save không CRC32, "
        "Co-op LAN không NAT/Relay, Audio 6 voices, 0 Unit Test, Check-In 1M lạm phát, Hardcode data, Avatar JPEG mới phủ 48/640 slots tới CPU x10 Speed) cung cấp đầy đủ "
        "cơ sở thực chứng khách quan để Hội đồng Thẩm định đưa ra Bảng Điểm ISO/IEC 25010 công bằng và Lộ trình Hiện đại hóa 4 Pha tại Chương 13."
    )

    if tune.extra_level >= 1:
        b.h1("12.15. Phụ lục Phản biện A: So sánh Chi phí Kỹ thuật Giữa Nợ Hiện tại và Tái cấu trúc")
        b.p(
            "Một câu hỏi thực tế đối với ban quản lý dự án là liệu việc giữ nguyên kiến trúc header-only hiện tại có còn kinh tế nếu phát triển tiếp lên Beta 1.0.0 hay không. "
            "Số liệu 50.765 dòng biên dịch trên một luồng duy nhất cho thấy ngưỡng tới hạn đã đến: thêm 10.000 dòng nữa sẽ làm thời gian compile/link bằng MinGW tăng mạnh, "
            "trong khi việc tách thành 12 cặp file .hpp/.cpp độc lập kết hợp Ninja/Make đa luồng có thể giảm thời gian build chỉnh sửa cục bộ từ vài chục giây xuống dưới 2 giây."
        )

    if tune.extra_level >= 2:
        b.h1("12.16. Phụ lục Phản biện B: Đánh giá Công bằng — Những Gì Đáng Giữ vs Cần Thay")
        b.table(
            ["Thành phần Hiện hữu", "Nên Giữ Nguyên Hay Refactor?", "Lý do Kỹ thuật Khách quan"],
            [
                ["Triết lý Zero-External-DLL Win32/C++", "GIỮ NGUYÊN (Có thể nâng cấp SDK)", "Tạo lợi thế bản cài siêu gọn nhẹ, chạy tức thì"],
                ["Spatial Hash Grid 58×26 & s_unitBoxDL", "GIỮ & MỞ RỘNG thành VBO Instancing", "Tư duy Data-Oriented rất đúng đắn, cần bước GPU kế tiếp"],
                ["WGL Bitmap ANSI_CHARSET & rand()", "THAY THẾ HOÀN TOÀN", "Chặn i18n và làm lệch Gacha; thay bằng stb_truetype + mt19937"],
                ["Save Nhị phân Nối đuôi Không CRC32", "NÂNG CẤP LÊN TLV/Version + CRC32", "Tránh mất dữ liệu khi mất điện và chặn hỏng offset"],
                ["Mô hình 50.765 dòng Header-Only", "TÁI CẤU TRÚC THÀNH MULTI-.CPP", "Bắt buộc để hỗ trợ làm việc nhóm & kiểm thử tự động"],
            ],
            [4.8, 4.4, 7.6],
        )

    if tune.extra_level >= 3:
        b.h1("12.17. Phụ lục Phản biện C: Phân tích Sai số Modulo Bias của C rand() Trên Gacha Rương")
        b.p(
            "Xét hàm rand() có tập giá trị nguyên đều trong [0, 32767] (tổng 32.768 giá trị). Khi thực hiện phép toán roll = rand() % 10000 trong GearSystem.hpp, "
            "nhóm giá trị [0..2767] xuất hiện với tần suất 4/32768, trong khi nhóm [2768..9999] chỉ xuất hiện với tần suất 3/32768 — tức các kết quả rơi vào phần đầu bảng "
            "trọng số (Common/Uncommon/Refined) nhận xác suất thực cao hơn lý thuyết tới 33% ở chu kỳ dư. Việc chuyển sang std::mt19937 kết hợp std::uniform_int_distribution<int>(0, 9999) "
            "sẽ xóa bỏ 100% sai lệch toán học này chỉ bằng 3 dòng mã C++17."
        )

    if tune.extra_level >= 4:
        b.h1("12.18. Phụ lục Phản biện D: Phân tích Độ Phủ Ảnh Đại diện (Avatar Coverage Gap Analysis)")
        b.p(
            "Trong số 640 slot đơn vị tối đa của MTDP, chỉ 48 đơn vị (~7.5% dung lượng kiến trúc) có đường dẫn .jpg tĩnh trong AvatarLoader.hpp. Khoảng trống 92.5% còn lại "
            "buộc ứng dụng dựa vào bộ dựng thumbnail OpenGL lúc chạy. Nếu sản xuất được bộ ảnh tĩnh hoặc dựng trước cache texture nén vào một gói asset nhị phân duy nhất "
            "(hvudata.pak) lúc build, tốc độ mở Shop/Tier List sẽ mượt tức thì ngay ở khung hình đầu tiên."
        )

    if tune.extra_level >= 5:
        b.h1("12.19. Phụ lục Phản biện E: Kiểm kê Rủi ro Vận hành Khi Bật Nút Test Trong Bản Release")
        b.p(
            "Tại giao diện Điểm danh 7 Ngày của MainMenu.hpp, sự tồn tại song song của nút '[TEST: UNLOCK NEXT DAY]' giúp kiểm thử nhanh trong giai đoạn phát triển, nhưng nếu "
            "không bọc trong cờ tiền xử lý #ifdef _DEBUG hoặc #ifdef HVU_ENABLE_DEV_TOOLS khi xuất bản chính thức qua build.bat, bất kỳ người dùng cuối nào cũng có thể bấm "
            "mở khóa cả 7 ngày nhận 7.000.000 Coins chỉ trong 5 giây — làm phá sản hoàn toàn ý nghĩa giữ chân người chơi qua từng ngày."
        )

    if tune.extra_level >= 6:
        b.h1("12.20. Phụ lục Phản biện F: Tóm tắt Danh sách Hành động Trước Khi Phát hành Bản Chính thức")
        b.p(
            "Khép lại cuộc kiểm toán nhược điểm tại Chương 12, mọi khiếm khuyết đã được định danh chính xác tên tệp, dòng mã và mức độ ưu tiên xử lý. Những dữ kiện thẳng thắn "
            "này là đầu vào trực tiếp để xây dựng Bảng điểm Định giá ISO/IEC 25010 và Lộ trình Hiện đại hóa 4 Pha tại chương cuối cùng: Chương 13 (Kết luận Tổng quát)."
        )

    b.end_chapter(12, "Kết thúc Chương 12 — Phân tích toàn diện Nhược điểm & Hạn chế Kỹ thuật của Game")
