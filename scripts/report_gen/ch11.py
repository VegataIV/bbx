# -*- coding: utf-8 -*-
"""Chương 11: BẢN MỞ RỘNG BETA 0.0.11 — TÀI KHOẢN MẬT KHẨU, CÂN BẰNG KINH TẾ PHI-MỎ, 125 QUÁI THÔI MIÊN, 43 BOSS & ĐẠI TU MODEL .GLB ANIME — Chuyên khảo 24 trang."""


def build_chapter_11(b, tune):
    b.start_chapter(
        11,
        "CHƯƠNG 11  |  BẢN MỞ RỘNG CHUYÊN SÂU — BETA 0.0.11 (22–24/11/2026)",
        "BẢN MỞ RỘNG BETA 0.0.11: TÀI KHOẢN HVUA, KINH TẾ PHI-MỎ, 125 THÔI MIÊN, 44 BOSS, 11-SLOT VRM BIỂU CẢM & TƯỚNG THỎ NENE / VLADNENE 12-20",
        "Hồ sơ thẩm định chuyên biệt tách chương cho đợt nâng cấp Beta 0.0.11 (cập nhật tới 24/11/2026): Hệ thống Tài khoản Mật khẩu HVUA và Sửa lỗi Reset Save MTD2..MTDS (704 slot); "
        "Tái cân bằng Vàng Bị động Không Đụng Mỏ; Hệ sinh thái 55 Undead + 70 Ma cà rồng Thôi miên; Quần thể 44 Boss (Vladrik XII triệu hồi 41 Undead Boss trừ Nữ vương + Form II VladNeneBoss); "
        "Bộ nạp .glb & 11-Slot LBS VRM có BlendShapes biểu cảm, tóc/áo choàng vật lý gió & giải thuật Leg-Capsule chống xuyên váy sau; Tướng Thỏ Chrono Sovereign E (200M Coins, Bunny Gacha, 12 tệp lồng tiếng WAV, NeneChronicleLore 10.188 từ); "
        "cùng cơ chế Vladrik chiếm hữu Nene trên sân làm biến mất khỏi Shop tới khi giải cứu tại Màn 12-20 và giao diện Codex tương phản tối chuẩn xác chủng tộc.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHẠM VI & VỊ TRÍ CHIẾN LƯỢC CỦA BẢN MỞ RỘNG BETA 0.0.11",
        [
            "• Cấu trúc Chương Độc lập: Toàn bộ cụm nâng cấp Beta 0.0.11 (bao gồm phần mở rộng 22–24/11/2026) được tổ chức thành Chương 11 riêng biệt, giữ Chương 12 & Chương 13 làm hai chương đánh giá cuối cố định.",
            "• Quy mô Mã nguồn Hiện hành (55.202 Dòng C++ qua 26 Tệp): Tích hợp AccountManager.hpp (675 dòng), GlbCharacterLoader.hpp (1.909 dòng), AnimeModels.hpp (1.068 dòng), NeneChronicleLore.hpp (496 dòng) cùng mở rộng sâu Models.hpp, GameManager.hpp, TomeOfLore.hpp và StoryDialogue.hpp.",
            "• 8 Trụ cột Thực thi Trọng tâm: (1) Tài khoản HVUA + Save MTD2..MTDS (704 slot); (2) Kìm hãm vàng thụ động phi-mỏ; (3) Ngô Gia SS/SSS + 20 Màn phụ; (4) 125 Quái Thôi miên; (5) 44 Boss & Vladrik 12-20; (6) Đại tu 100% quân `.glb` + 11-Slot LBS VRM biểu cảm, vật lý tóc/áo gió & Leg-Capsule chống xuyên váy; (7) Chiến trường/Kinh thành 2x + 40 Dân làng `.glb` + Hội thoại Trước/Sau trận; (8) Tướng Thỏ Chrono Nene (200M Coins, Bunny Gacha, 12 Voice WAV), Boss Form II VladNeneBoss chiếm hữu trên sân – biến mất Shop – giải cứu 12-20 & Codex nền tối.",
        ],
        theme="navy",
    )

    b.h1("11.1. Bối cảnh Kỹ thuật & Nguyên tắc Kiến trúc Tách Chương Phiên bản Mở rộng")
    b.p(
        "Sau chặng đường 10 Đại Phiên bản từ `Beta 0.1.0` tới `Beta 0.10.0` (trình bày từ Chương 1 đến Chương 10), hệ sinh thái **Human vs Undead** đã sở hữu đầy đủ các phân hệ gameplay từ "
        "Thủ thành 3D, điều khiển RTS theo cụm, FPS Gunsmith 30 khẩu súng, Casino 6 trò chơi, Gacha 5 Rương Hard Pity 75, tới Co-op mạng LAN 10 người. Tuy nhiên, quá trình kiểm định thực tế "
        "trước phát hành cho thấy dự án cần một đợt gia cố nền tảng toàn diện nhằm giải quyết đồng thời các bất cập về **bảo toàn dữ liệu lưu trữ**, **xác thực người chơi**, "
        "**lạm phát kinh tế thụ động**, **chiều sâu khống chế của phe địch ở nửa sau chiến dịch (Acts 6–12)**, và **đồng bộ mỹ thuật nhân vật 3D** thay thế khối hình hộp sơ khai."
    )
    b.p(
        "Gói nâng cấp **Beta 0.0.11** (tăng thêm hơn **4.437 dòng C++17** thuần so với mốc 50.765 dòng trước đó, đưa tổng kho mã nguồn thực thi lên **55.202 dòng** qua 26 tệp) không đi theo hướng "
        "cộng dồn cơ học, mà chạm vào những mạch máu nhạy cảm nhất của kiến trúc phần mềm: mở rộng chuỗi magic `MTD2..MTDS` (`704` slot), tách biệt dữ liệu định danh sang định dạng "
        "`\"HVUA\"`, hỗ trợ cả giải mã glTF 2.0 lẫn Linear Blend Skinning VRM có BlendShapes và vật lý va chạm chân/tóc/váy theo khung hình thực, và hoàn chỉnh vòng lặp chiếm hữu – giải cứu Nene tại màn `12-20`."
    )
    b.p(
        "Từ góc độ quản trị tài liệu kỹ thuật, việc tách Beta 0.0.11 thành **Chương 11 độc lập** (thay vì nhồi nén vào Chương 4 hay Chương 10) giúp giữ vững chuẩn mực phân trang **24 trang/chương**, "
        "đồng thời biến Chương 12 (Nhược điểm Toàn diện) và Chương 13 (Kết luận ISO/IEC 25010 & Lộ trình) thành hai chương 'neo động' luôn lùi xuống cuối mỗi khi có bản cập nhật mới."
    )

    b.h1("11.2. Hệ thống Tài khoản Mật khẩu (`AccountManager.hpp`) & Khắc phục Lỗi Reset Save")
    b.h2("11.2.1. Giải phẫu Lỗi Tự Reset Hồ sơ Trong `UpgradeManager::loadGame()`")
    b.p(
        "Ở các bản dựng cũ, mỗi khi trò chơi phát triển thêm trường dữ liệu mới (từ `MTD2`, `MTD3` cho tới `MTDO`, `MTDP`, `MTDQ`), tiền đề của `UpgradeManager::loadGame()` tại dòng `1317` là gọi "
        "`resetToFreshProfile()` trước khi mở luồng nhị phân `medieval_save.dat`. Hệ lụy chí mạng xảy ra khi chuỗi điều kiện kiểm tra magic 4-byte đầu tệp thiếu mất thế hệ header vừa nâng cấp: "
        "hàm lập tức nhảy vào nhánh lỗi định dạng, thoát hàm với trạng thái `fresh profile`, rồi khi người chơi bấm thoát game hoặc Auto-Save kích hoạt sau 15 giây, toàn bộ Coins, cấp tường thành, "
        "chỉ số Pity 75 rương và đội hình đã cày cuốc bị ghi đè mất trắng."
    )
    b.p(
        "Beta 0.0.11 vá triệt để lỗ hổng này bằng cách chuẩn hóa trọn vẹn chuỗi chấp nhận tất cả 27 đời chữ ký magic liên tiếp từ `0x4D544432` (`MTD2`) tới `0x4D544453` (`MTDS`), "
        "kết hợp cơ chế tách bạch bộ đếm Pity rương (`pityCounters[5]`) và cờ mở khóa binh chủng cửa hàng. Nhờ vậy, khi tài khoản mới được tạo ở trạng thái khởi thủy (`resetToFreshProfile`), "
        "người chơi mới **không bị dính sẵn các lính Shop chưa mua** như lỗi tràn trạng thái cũ, còn tài khoản cũ giữ nguyên 100% tài sản sau mọi lần tắt/mở ứng dụng."
    )

    b.h2("11.2.2. Thiết kế `AccountManager.hpp` (675 Dòng) & Định dạng Nhị phân `HVUA`")
    b.p(
        "Để đáp ứng yêu cầu đăng ký tài khoản có mật khẩu, duy trì phiên đăng nhập khi vào lại game, hỗ trợ đăng xuất sạch sẽ nhưng tuyệt đối không xóa tài khoản đã lưu, "
        "Beta 0.0.11 đưa vào mô-đun mới `src_cpp/AccountManager.hpp` (**675 dòng**). Toàn bộ danh sách tài khoản được quản lý độc lập trong tệp `medieval_accounts.dat` với hằng số nhận diện "
        "`ACCOUNTS_MAGIC = 0x48565541u` (`\"HVUA\"`) và `ACCOUNTS_VER = 1u`."
    )
    b.code_block(
        "Cấu trúc Bản ghi AccountRecord & Hàm Băm Salted 128-bit (AccountManager.hpp:12-21, 94-125)",
        [
            "struct AccountRecord {",
            "    std::string username;       // Tên đăng nhập 3..20 ký tự [A-Za-z0-9_-.]",
            "    std::string saveFile;       // Tệp save chiến dịch/kho đồ cô lập theo user",
            "    std::string battleSaveFile; // Tệp Auto-Save 15s trận đánh riêng của user",
            "    uint64_t salt = 0;          // Entropy từ time() ^ TickCount64 ^ QPC ^ PID",
            "    uint64_t hashHi = 0;        // Nửa cao 64-bit kết quả băm sau 4096 vòng",
            "    uint64_t hashLo = 0;        // Nửa thấp 64-bit chống va chạm mật khẩu",
            "    int64_t createdAt = 0, lastLoginAt = 0;",
            "};",
        ],
    )
    b.p(
        "Quy trình đăng ký `registerAccount(rawUser, pass, confirm)` thực thi nghiêm ngặt 5 lớp kiểm duyệt đầu vào: cắt khoảng trắng hai đầu username, kiểm tra độ dài từ `3` đến `20` ký tự, "
        "chỉ cho phép tập ký tự an toàn (`isalnum`, `'_'`, `'-'`, `'.'`), từ chối trùng tên không phân biệt hoa thường qua `findAccountByUsername()` (`toLowerAscii`), và yêu cầu mật khẩu từ `4` đến `32` ký tự "
        "khớp hoàn toàn với ô xác nhận `confirm`."
    )
    b.p(
        "Khi người chơi nhấn **Đăng nhập**, trò chơi tái tính toán cặp `hashPassword(pass, rec.salt, calcHi, calcLo)` qua `4.096` vòng trộn phi tuyến `SplitMix64` kết hợp hằng số FNV-1a "
        "`0xCBF29CE484222325ULL`, đối chiếu đồng thời cả `calcHi == rec.hashHi` lẫn `calcLo == rec.hashLo`. Thành công sẽ ghi nhận `activeUsername` vào đầu tệp `medieval_accounts.dat` để lần khởi động kế tiếp "
        "tự động khôi phục trạng thái `authenticated = true` (bỏ qua bước gõ lại mật khẩu). Nếu người chơi chủ động bấm **Đăng xuất (Logout)**, game chỉ xóa `activeUsername` trên bộ nhớ phiên "
        "và trả về màn hình Đăng nhập — toàn bộ bản ghi `accounts[]` cùng file save riêng của tài khoản đó vẫn được bảo tồn nguyên vẹn trên đĩa."
    )

    b.table(
        ["Tình huống Vòng đời Phiên", "Trạng thái `medieval_accounts.dat`", "Trạng thái Tệp Save Riêng", "Hành vi UI Khởi động Lần Sau"],
        [
            ["Chưa có tài khoản nào (`accounts.empty()`)", "Chưa có `AccountRecord` hợp lệ", "Chưa cho phép vào Sảnh/Trận", "Mở thẳng tab `REGISTER` ép tạo tài khoản mới"],
            ["Đăng ký thành công lần đầu", "Ghi thêm `AccountRecord` + `activeUsername`", "Khởi tạo profile sạch, 0 lính Shop lậu", "Vào thẳng Game ở trạng thái đã đăng nhập"],
            ["Tắt game đột ngột khi đang Login", "Giữ nguyên `activeUsername` & `AccountRecord`", "Nạp đúng magic `MTD2..MTDQ` không reset", "Tự động đăng nhập lại đúng tài khoản cũ"],
            ["Bấm nút Đăng xuất (`Logout`)", "Lưu lại toàn bộ `accounts[]`, xóa cờ active", "Lưu sạch trước khi đổi màn hình auth", "Hiện màn hình Login với tên user gợi ý sẵn"],
            ["Đăng nhập sai mật khẩu / Trùng tên", "Không thay đổi tệp trên ổ đĩa", "Không chạm vào save người khác", "Hiện thông báo đỏ (`statusIsError = true`), giữ nguyên dữ liệu"],
        ],
        [4.0, 4.4, 4.2, 4.2],
    )

    b.h1("11.3. Kiến trúc Tái cân bằng Kinh tế Phi-Mỏ & Phục hưng Vị thế Ngô Gia Thôn")
    b.h2("11.3.1. Siết chặt Vàng Bị động Không Đụng Tới Mỏ Khoáng (Anti-Powercreep Economy)")
    b.p(
        "Một nhược điểm lớn từng khiến nhịp độ Campaign mất cân đối là hiệu ứng 'quả cầu tuyết' từ các đơn vị đẻ vàng tại chỗ không cần cử xe ra mỏ (`SupplyQuartermaster`, `TreasuryMint`, "
        "`ShopEco13..21` và `SubMaiden20`). Do không phải chịu thời gian di chuyển hai chiều trên bản đồ dài `1.520u` và miễn nhiễm với các đợt phục kích của kỵ binh undead ngoài tiền tuyến, "
        "lượng vàng chảy vào quỹ mỗi giây tăng theo cấp số nhân chỉ bằng cách xếp đầy lính hậu phương sau tường thành."
    )
    b.p(
        "Trong Beta 0.0.11, nhánh mô phỏng kinh tế trong `GameManager.hpp` (`4594–4650`) và bảng giá trị `GetShopEcoGoldValue()` trong `Common.hpp` (`418–429`) thực hiện cuộc cắt giảm kép "
        "lên toàn bộ nhóm phi-mỏ: **vừa hạ lượng vàng nhả ra mỗi lần kích hoạt, vừa kéo giãn thời gian hồi chiêu lên `9.0 – 15.0 giây`**, đồng thời bảo toàn hoàn toàn sản lượng cao cho "
        "12 đơn vị vận tải mỏ (`ShopEco01..12`, dao động từ `+110G` tới `+2.800G` mỗi chuyến quặng thực tế)."
    )

    b.table(
        ["Phân nhóm Kinh tế", "Đơn vị Đại diện", "Sản lượng / Chu kỳ Beta 0.0.11", "Tốc độ Bền vững (G/s) & Vai trò Chiến thuật"],
        [
            ["Hậu cần Tiếp tế", "`SupplyQuartermaster`", "`+18G` / `15.0 giây` (+75 HP)", "`1.20 G/s` — Trọng tâm chuyển sang hồi máu diện rộng bán kính 65u"],
            ["Đúc tiền Hoàng gia", "`TreasuryMint`", "`+40G` / `13.5 giây`", "`2.96 G/s` — Giá trị cốt lõi là hào quang +35% tốc chạy cho phu mỏ (220u)"],
            ["Đúc tiền Shop Bậc 1–3", "`ShopEco13 .. ShopEco15`", "`35G / 55G / 80G` (`9.0–13.5s`)", "Tiền khởi động bổ trợ nhẹ, không còn tự thay thế hoàn toàn đội Miner"],
            ["Đúc tiền Shop Bậc 4–6", "`ShopEco16 .. ShopEco18`", "`115G / 165G / 240G` (`9.0–13.5s`)", "Phải kết hợp giữ tuyến đầu 60–90 giây mới hòa vốn triển khai"],
            ["Đúc tiền Shop Bậc 7–9", "`ShopEco19 .. ShopEco21`", "`340G / 480G / 680G` (`9.0–13.5s`)", "Kìm hãm trần `kMint[9]` chặt chẽ chống lạm phát spam quân Tier SSS"],
            ["Đan Sư Màn Phụ 7-19S", "`SubMaiden20` (`TRSMDN`)", "`+135G` / `12.5 giây` (+25% Spd)", "`10.80 G/s` — Phần thưởng kinh tế tối thượng cuối Act 7 vẫn giữ ngưỡng an toàn"],
            ["Xe Vận tải Mỏ (Chủ lực)", "`ShopEco01 .. ShopEco12`", "`110G .. 2.800G` / chuyến mỏ", "Lợi nhuận cao nhất nhưng đòi hỏi kiểm soát bản đồ và bảo vệ mỏ khoáng"],
        ],
        [3.3, 3.6, 4.3, 5.6],
    )

    b.h2("11.3.2. Đặc quyền Tier SS–SSS Ngô Gia Thôn & Tuyến 20 Màn Phụ `6-1S..7-19S`")
    b.p(
        "Đi kèm với kỷ luật kinh tế là sự phân tầng rành mạch về sức mạnh giữa các phe: các đơn vị ngoài Ngô Gia Thôn được ghìm ngưỡng hợp lý để không lấn át danh tướng chủ lực, "
        "trong khi khối **Ngô Gia Thôn chiếm trọn phân khúc Tier SS đến SSS** cả về chỉ số gốc, độ kháng thôi miên (`hDur * 0.45f`), lẫn hệ số phụ bản. Song song đó, dải **20 màn phụ `6-1S` đến `7-19S`** "
        "(`GetSubStageHostStageNum` tại `Common.hpp:1795`) phân bố xen kẽ dọc Acts VI–VII cho phép người chơi chiêu mộ đầy đủ 20 Nữ tướng Hỗ trợ (`SubMaiden01..20`) và cày quỹ Coins phát triển thôn: "
        "`GetSubStageVillageCoinReward(idx, firstClear)` trả thưởng lũy tiến từ **`18.000` Coins** ở `6-1S` lên tới **`44.600` Coins** ở `7-19S` cho lần vượt đầu (và `65%` khi đánh lại)."
    )

    b.h1("11.4. Hệ sinh thái 125 Biến thể Quái Thôi miên (55 Undead + 70 Ma cà rồng)")
    b.h2("11.4.1. Cấu trúc Đăng ký `UndeadHypno01..55` & `VampireHypno01..70`")
    b.p(
        "Để biến giai đoạn Acts 5–12 thành bài toán chiến thuật đòi hỏi điều quân linh hoạt thay vì chỉ đứng một chỗ xả sát thương, `Common.hpp` (`369–384`) bổ sung đồng loạt **55 biến thể "
        "Undead Thôi miên (`UndeadHypno01`..`55`)** và **70 biến thể Ma cà rồng Thôi miên (`VampireHypno01`..`70`)** — tổng cộng **125 loại kẻ địch sở hữu quyền năng thao túng tâm trí**."
    )
    b.p(
        "Mỗi thực thể trong nhóm 125 quái này được định nghĩa riêng thông qua hai cấu trúc mô tả `ExtraUndeadSpec` và `ExtraVampireSpec` (bao gồm `minStage`, HP cơ sở, tốc độ, kiểu tấn công cận chiến hoặc phép, "
        "`hypnoKind`, `hypnoDuration` và `modelVariant`), đảm bảo sự phân hóa rõ rệt từ quái tiên phong Act 5–6 tới những vũ công huyết tộc và phù thủy xương cấp cao ở Act 11–12."
    )

    b.h2("11.4.2. Cơ chế Kích hoạt 6 Trạng thái Khống chế Trong `applyHypnosisToDefender()`")
    b.p(
        "Bất kỳ đòn đánh tay hoặc đạn ma thuật nào xuất phát từ `IsHypnoUndeadType(t)` hay `IsHypnoVampireType(t)` khi chạm vào lính phòng thủ (trừ thùng thuốc nổ `ExplosiveBarrel`) "
        "đều kích hoạt `GameManager::applyHypnosisToDefender()` (`GameManager.hpp:3271–3324`). Hệ thống áp đặt tối đa thời lượng `std::max(target->hypnoTimer, dur)` và rẽ nhánh thành 6 hiệu ứng chiến trường rõ rệt:"
    )

    b.table(
        ["Mã `hypnoKind`", "Tên Cơ chế & Nhãn HUD", "Tác động Trực tiếp Lên Thực thể `Unit* target`", "Thách thức Chiến thuật Đối với Người chơi"],
        [
            ["`case 1`", "Mind-Control Betrayal (`MIND CONTROL!`)", "Đặt `hypnoTimer`; đảo mục tiêu trong loop AI đánh sang đồng minh lân cận", "Các DPS cận chiến Tier S/SS bị thôi miên có thể tự quét sạch dàn pháp sư tuyến sau"],
            ["`case 2`", "Sleep Trance (`SLEEP TRANCE!`)", "`stunTimer = std::max(stunTimer, dur)` — đóng băng hành động hoàn toàn", "Đục thủng hàng rào chống chịu nếu không có Support giải hiệu ứng hoặc khống chế từ xa"],
            ["`case 3`", "Confusion Reverse (`CONFUSION!`)", "Xóa `hasCommandOrder = false`, buộc lính quay đầu hành quân ngược về phía Tây", "Phá vỡ đội hình tập kết vừa kéo marquee, tạo lỗ hổng trước cổng thành"],
            ["`case 4`", "Puppeteer Skill-Seal (`SKILL SEALED!`)", "`abilityTimer = 0.0f` + `slowRatio = 0.45f` (`slowTimer = max(..., dur)`)", "Khóa cứng chu kỳ tung chiêu của Chaplain, SunCleric và các Hỗ trợ hồi máu"],
            ["`case 5`", "Armor-Shatter Trance (`TRANCE SHATTER!`)", "`armor = std::max(0.0f, armor - 18.0f)` + làm chậm `slowRatio = 0.55f`", "Lột sạch giáp vật lý vĩnh viễn của HeavyKnight/Paladin, tăng vọt sát thương nhận vào"],
            ["`case 6`", "Phantasm Nightmare (`NIGHTMARE HEX!`)", "`burnTimer = max(..., dur)` (rút máu xuyên 75% giáp mỗi 0.5s) + chậm `0.60f`", "Vừa đốt máu chuẩn theo thời gian vừa làm tê liệt tốc độ truy đuổi của đội kỵ binh"],
        ],
        [2.3, 3.8, 5.4, 5.3],
    )

    b.p(
        "Điểm tinh tế trong thiết kế cân bằng là hàm `applyHypnosisToDefender()` không áp cùng một mức trừng phạt lên mọi quân chủng: tại dòng `3286`, `float dur = IsWuVillageUnit(target->type) ? (hDur * 0.45f) : hDur;` "
        "giúp toàn bộ tướng và binh sĩ thuộc **Ngô Gia Thôn tự động kháng giảm 55% thời lượng mọi hiệu ứng thôi miên**, biến họ thành tuyến đầu không thể thay thế trong những đợt sóng quái `Hypno` dày đặc."
    )

    b.h1("11.5. Mở rộng Hệ thống Boss Lên 43 Thực thể & Cơn Ác mộng Màn 12-20 Vladrik XII")
    b.h2("11.5.1. Lịch Xuất hiện Calamity Mini-Boss Mỗi 5 Màn Từ Act 6 Đến Act 12")
    b.p(
        "Cùng với bản cập nhật 55+70 quái thôi miên, nhịp độ chiến dịch từ Act VI đến Act XII (`stageNum1Based` từ `105` tới `240`, tức `6-5` đến `12-20`) được gia tăng áp lực có chu kỳ bằng hàm "
        "`GetCampaignMiniBossForStage()` (`Common.hpp:1755–1792`). Cứ đúng **mỗi 5 màn chơi (`stage % 5 == 0`)**, chiến trường tung ra một trong 5 Đại Calamity Mini-Boss phiên bản Huyết Nguyệt Hậu kỳ: "
        "`CRIMSON GRAVE EMPEROR TITAN`, `BLOODMOON ABYSSAL BUTCHER DUKE`, `NOSFERATU DREAD REVENANT MARSHAL`, `SANGUINE BLIGHT BEHEMOTH OVERLORD` và `PROGENITOR NETHER VOID COLOSSUS`."
    )

    b.h2("11.5.2. Quần thể 43 Boss & Bể Triệu hồi `GetAllNonQueenUndeadBossPool()` (41 Boss Trừ Nữ vương)")
    b.p(
        "Để phục vụ cả chế độ phân cấp late-game lẫn trận chung kết tối thượng tại **Màn 12-20**, hệ thống Boss được nâng cấp quy mô lớn bằng việc thêm mới **35 Undead Boss riêng biệt (`BossUndead01` .. `BossUndead35`)**, "
        "nâng tổng số Boss toàn trò chơi lên **43 con** (`OverlordBoss`, `5 Calamity Mini-Bosses`, `35 BossUndead01..35`, `ZombieQueen` và `VampireLordBoss` Vladrik). "
        "Hàm `GetAllNonQueenUndeadBossPool()` (`Common.hpp:1717–1733`) xây dựng mảng tĩnh `kPool` chứa chính xác **41 Undead Boss** và chủ đích **loại trừ hoàn toàn `UnitType::ZombieQueen`**."
    )
    b.p(
        "Tại trận **Stage 12-20 Grand Finale**, Vua Ma cà rồng **Supreme Vampire Emperor Vladrik XII** (`48.000.000 HP`, gấp 150 lần phiên bản 5-20) kích hoạt đồng thời chuỗi cơ chế gây ức chế cực đại: "
        "(1) `Emperor Eclipse Nerf` giảm `28%` sát thương và `50%` tốc độ đánh của toàn bộ phe Human; "
        "(2) `Supreme Blood Pact Buff` bơm `+3.500 HP` và `+30% DMG` cho mọi undead đồng minh; và "
        "(3) `summonSupremeEmperorBossCohort()` (`GameManager.hpp:2398`) liên tục triệu hồi theo cặp xoay vòng (`cohortCount = 2`, dùng con trỏ `s_bossCohortCursor + rand()`) từ toàn bộ **41 Undead Boss** "
        "được khuếch đại máu tối thiểu `>= 38.000 + bossPhase * 14.000 HP` và `damage *= 1.45f`, kèm chốt bảo vệ `if (bt == UnitType::ZombieQueen) continue;`."
    )

    b.h1("11.6. Đại tu Đồ họa Nhân vật Bằng 2 File `.glb` Anime (`GlbCharacterLoader.hpp`)")
    b.h2("11.6.1. Giải mã Binary glTF 2.0 Trực tiếp & Căn chỉnh Giải phẫu Không gian Game")
    b.p(
        "Trước Beta 0.0.11, dù hệ thống đã có khớp xoay người/ngựa nhưng hình thể lõi của các nhân vật vẫn được dựng thủ công từ các khối hộp, hình trụ và mặt cầu thô bằng OpenGL (`glBegin`/`glutSolid...`), "
        "tạo cảm giác góc cạnh và lặp lại giữa hàng trăm đơn vị. Giải quyết triệt để vấn đề này, Beta 0.0.11 đọc trực tiếp hai tệp lưới 3D anime `.glb` chuẩn do tác giả đưa vào thư mục `assets/`: "
        "`anime_boy_male_model_t-pose_base_basic_free.glb` (**696.416 bytes**) cho nam giới và `anime_girl_model_t-pose_base_free.glb` (**329.696 bytes**) cho nữ giới."
    )
    b.p(
        "Thay vì tích hợp bộ SDK bên thứ ba nặng hàng chục megabyte, `GlbCharacterLoader.hpp` (**559 dòng**) tự cài đặt bộ phân tích nhị phân glTF 2.0 gọn nhẹ: "
        "xác nhận magic 12-byte `0x46546C67` (`\"glTF\"`), tách JSON Chunk (`0x4E4F534A`) để trích xuất offset của `POSITION`, `NORMAL`, `indices` qua `readJsonInt()`, đọc thẳng khối nhị phân BIN Chunk (`0x004E4942`), "
        "tự tính pháp tuyến mặt nếu lưới thiếu normal, rồi chuẩn hóa tọa độ T-pose về chiều cao quy ước (`16.0u` Nam / `15.6u` Nữ) với hệ trục `+X Forward, +Y Up, +Z Right`."
    )

    b.h2("11.6.2. Chia 10 Bộ phận Khớp Động & Tối ưu Hóa Mesh Watertight LOD1")
    b.p(
        "Do tệp `.glb` cơ sở ở tư thế dang tay chữ T (`T-pose`) là một khối lưới liền mạch, bộ nạp sử dụng hàm cắt ngưỡng tỷ lệ giải phẫu (`cu = (cy - minY) / H`, `cx`) ở các dòng `517–545` "
        "để tách chính xác từng tam giác vào **10 nhóm bộ phận khớp xoay (`enum class AnimeBodyPart`)**: `Torso`, `Head`, `ArmLU`, `ArmLF`, `ArmRU`, `ArmRF`, `LegLU`, `LegLL`, `LegRU`, `LegRL`. "
        "Mỗi đỉnh tam giác được trừ đi tọa độ gốc khớp cha (`gp - piv`) để khi vẽ chỉ cần `glTranslatef(piv) -> glRotatef(angle) -> glCallList(dl)` — giúp hai mô hình `.glb` anime kế thừa toàn bộ "
        "hệ thống hoạt ảnh chiến đấu, vung kiếm, giương cung, gù lưng xác sống (`hipHunch`) và dáng cưỡi ngựa (`seatedOnMount`) có sẵn của engine."
    )
    b.code_block(
        "Thuật toán Giảm Lưới Kín Khít Watertight Vertex-Clustered LOD1 (GlbCharacterLoader.hpp:222-285)",
        [
            "static void buildWatertightLOD1(const std::vector<TriVertex>& src, std::vector<TriVertex>& out, float cellSize) {",
            "    float inv = 1.0f / std::max(0.05f, cellSize); // 0.24u cho Head/Torso, 0.28u cho Tay/Chan",
            "    // 1. Luong tu hoa dinh vao luoi lap phuong 3D QuantKey{floor(px*inv), floor(py*inv), floor(pz*inv)}",
            "    // 2. Gom trung binh vi tri (px,py,pz) va vector phap tuyen (nx,ny,nz) trong moi o clusters[cid]",
            "    // 3. Tai tao tam giac khi 3 dinh da gop khac nhau (i0 != i1 && i1 != i2 && i0 != i2) de giu luoi kin khit",
            "}",
        ],
    )
    b.p(
        "Cả hai lưới LOD0 (`13.200` đỉnh / `22.628` tam giác với Nam và `6.521` đỉnh / `12.184` tam giác với Nữ) lẫn lưới rút gọn LOD1 (~30% số tam giác) đều được biên dịch thành OpenGL Display List "
        "(`dlLOD0`, `dlLOD1`) đúng một lần khi nạp ngữ cảnh đồ họa, bảo toàn tốc độ khung hình ổn định ngay cả khi hàng trăm binh sĩ anime xuất trận đồng thời."
    )

    b.h1("11.7. Hệ Tổ hợp Thời trang `AnimeModels.hpp` (952 Dòng) & Giữ Nguyên Môi trường")
    b.h2("11.7.1. Ma trận Đa dạng Hóa 1.075.200 Hình thái Không Gian Màu & Trang bị")
    b.p(
        "Sử dụng chung 2 base mesh `.glb` đòi hỏi một bộ phối đồ thông minh để chiến trường 200+ lính và 43 Boss không bị trùng lặp khuôn mẫu. "
        "`src_cpp/AnimeModels.hpp` (**952 dòng**) triển khai bộ sinh biến thể `AnimeCharacterComposer::makeDiverseVariant()` (`lines 89–169`). Dựa vào `uniqueId` kết hợp ba hàm băm tuyến tính Avalanche "
        "`hashMix` (`0x7feb352du`, `0x846ca68bu`), mỗi nhân vật nhận một cấu trúc `AnimeAppearance` độc bản rút ra từ **6 trục hình học độc lập**:"
    )
    b.table(
        ["Trục Biến thể Hình học", "Số lượng Mẫu", "Phân bố Thẩm mỹ & Quy tắc Ngăn Trùng lặp", "Ứng dụng Thực tế Trên Quần thể Game"],
        [
            ["Kiểu Tóc 3D (`hairStyle`)", "16 kiểu (`0..15`)", "12 bảng màu tóc anime + pha ngọn `hairTipCol` theo `trim`", "Phân biệt lính cấp thấp, pháp sư, huyết tộc tóc bạc (`h1 % 3 == 0`)"],
            ["Mũ Giáp & Vương miện (`headgear`)", "14 kiểu (`0..13`)", "Từ mũ hiệp sĩ, mũ phù thủy, mão quan võ đến vương miện gương `12`", "Nhấn mạnh cấp bậc Boss, Đô đốc, Hoàng đế & Nô lệ Thôi miên"],
            ["Trang phục Thân (`outfitStyle`)", "12 kiểu (`0..11`)", "Phân nhánh `armorMetal`, áo choàng, Hán phục/Huyền giáp Ngô Gia", "Tách biệt rõ khối Phong kiến Châu Âu và Ngô Gia Thôn Trung Hoa"],
            ["Giáp Vai & Cổ (`pauldronStyle`)", "8 kiểu (`0..7`)", "Vai đinh tán, vai lông thú, tua rua lụa, cầu vai giáp hoàng gia", "Tăng độ bề thế silhouette cho Tướng SS/SSS & Mini-Boss khổng lồ"],
            ["Phụ kiện Lưng (`backProp`)", "10 kiểu (`0..9`)", "Khóa thông minh: cánh bay chỉ mở nhiều cho unit `isFlying`/`isBoss`", "Cánh dơi gothic, cánh thiên thần, đĩa Bát Quái, ô giấy, quan tài gai"],
            ["Biểu cảm Mắt (`eyeStyle`)", "5 kiểu (`0..4`)", "`0` Hero, `1` Mystic, `2` Undead, `3` Nanh Vampire, `4` Xoáy Hypno", "Giúp người chơi nhìn phát biết ngay unit bị Thôi miên từ khoảng cách xa"],
        ],
        [3.6, 2.3, 5.5, 5.4],
    )

    b.h2("11.7.2. Phủ Kín Toàn bộ Quân đoàn Nhưng Bảo toàn Tuyệt đối Model Môi trường")
    b.p(
        "Tại tệp `Models.hpp` (**8.754 dòng**), toàn bộ nhánh vẽ nhân vật — bao gồm Tướng WASD, 50 Lính Cửa hàng, 32+ thành viên Ngô Gia Thôn phong cách Trung Hoa, 20 Nữ tướng màn phụ, "
        "Kỵ binh cưỡi ngựa (`seatedOnMount = true`), Kỵ sĩ Không đầu (`hideHead = true`), Cyclops, AscendedKnight, 5 Mini-Boss Calamity, 9 Cương thi, 55 Undead Thôi miên, 70 Ma cà rồng Thôi miên và "
        "43 Boss — đều được nối thẳng qua bộ dựng `.glb` + `AnimeCharacterComposer`. Trong khi đó, theo đúng nguyên tắc thiết kế không đụng model môi trường, toàn bộ pháo đài đá, cổng thành, "
        "đô thị 50+ nhà Tudor, cầu gỗ, đầm lầy và địa hình vẫn giữ nguyên khối hình học sắc nét ban đầu."
    )

    b.h1("11.8. Kiểm định Biên dịch Thực thi & Độ Tin cậy Toàn Hệ thống Sau Beta 0.0.11")
    b.p(
        "Mọi cải tiến trong Beta 0.0.11 đều được kiểm chứng bằng quá trình biên dịch thực và bộ test tự động trên mã nguồn hiện hành, không chỉ dừng ở thiết kế lý thuyết:"
    )
    b.table(
        ["Đối tượng Kiểm thử", "Phương pháp / Lệnh Thực thi", "Phạm vi Bao phủ Kiểm tra", "Kết quả Thực tế Quan sát"],
        [
            ["Nhị phân Chính `HvU.exe`", "`cmd /c build.bat nopause` (`MinGW g++ -O2 -s --gc-sections -std=c++17`)", "Toàn bộ 26 tệp C++ (`55.202` dòng) + Win32/GL/GDI+/WinMM/WS2", "`[SUCCESS] HvU.exe built successfully!` (đã lược bỏ RTTI/Exceptions & section thừa)"],
            ["Ngữ cảnh `.glb` & Tổ hợp Ngoại hình", "`verify_glb_models.exe` (OpenGL context thật)", "Nạp 2 tệp `.glb`, tạo Display List, kiểm `glGetError()`, đếm va chạm ngoại hình", "`glGetError=0`; `40/40` Boss, `128/128` quân, `55/55` Undead, `70/70` Vamp, `35/35` Ngô Gia duy nhất"],
            ["Logic Tính năng Beta 0.0.11", "`test_v11_expansion.exe` (Unit & Integration Suite)", "Đăng ký/đăng nhập/lưu acc HVUA, nerf vàng phi-mỏ, 6 mode Thôi miên, Vladrik pool 41 Boss", "`ALL_V11_EXPANSION_CHECKS_PASSED` (không ca nào fail hay skip)"],
            ["Chính quy Hóa Changelog", "Rà soát cây thư mục gốc và `docs/CHANGELOG.md`", "Xác nhận chỉ tồn tại 1 file changelog duy nhất ở `docs/`", "Đã xóa bản trùng ở gốc (`NO_ROOT_CHANGELOG`); `docs/CHANGELOG.md` dài `40.431` bytes"],
        ],
        [3.6, 4.2, 4.5, 4.5],
    )

    b.h1("11.9. So sánh Trước – Sau Beta 0.0.11 & Ảnh hưởng Tới Chuẩn Đo ISO/IEC 25010")
    b.p(
        "Nếu đối chiếu trực tiếp sản phẩm trước và sau gói mở rộng Beta 0.0.11, có thể thấy rõ bước nhảy vọt ở bốn trục chất lượng trọng yếu: "
        "**Độ Tin cậy Lưu trữ (Reliability)** tăng mạnh nhờ chấm dứt bug mất save và tách sổ cái `HVUA`; **Cân bằng Kinh tế (Game Economy)** thoát khỏi bẫy đẻ vàng đứng yên; "
        "**Chiều sâu Đối kháng (Combat Depth)** bùng nổ với `125` biến thể thôi miên + `41` Boss pool màn 12-20; và **Thẩm mỹ Nhân vật (Visual Fidelity)** bước sang kỷ nguyên lưới anime glTF 2.0 "
        "với hơn 1 triệu biến thể trang bị. Bốn nâng cấp này là dữ kiện trực tiếp làm căn cứ hiệu chỉnh các nhận định khuyết tật ở Chương 12 và tổng kết ISO/IEC 25010 ở Chương 13."
    )

    if tune.extra_level >= 1:
        b.h1("11.10. Phụ lục Chuyên đề A: Đặc tả Nhị phân `medieval_accounts.dat` & Vòng đời Bảo toàn Tài khoản")
        b.p(
            "Bảng cấu trúc tuần tự hóa dưới đây ghi lại từng byte trường dữ liệu được hàm `AccountManager::saveAccounts()` ghi xuống `medieval_accounts.dat` (như tệp `126 bytes` đã tạo thực tế trong kho), "
            "giúp bảo vệ danh tính người chơi ngay cả khi tệp save trận đánh bị reset chủ động:"
        )
        b.table(
            ["Thứ tự Trường", "Kiểu Dữ liệu C++", "Tên Biến / Hằng số Chính xác", "Cơ chế Bảo vệ & Ràng buộc Dữ liệu"],
            [
                ["Bytes 0..3", "`uint32_t`", "`ACCOUNTS_MAGIC = 0x48565541` (`HVUA`)", "Hủy nạp an toàn nếu đầu tệp không khớp chữ ký"],
                ["Bytes 4..7", "`uint32_t`", "`ACCOUNTS_VER = 1u`", "Chốt phiên bản cấu trúc bản ghi tài khoản"],
                ["Bytes 8..11", "`uint32_t`", "`cnt` (Số bản ghi `accounts.size()`)", "Cấp phát tuần tự có kiểm tra đọc đủ EOF"],
                ["Session Slot", "`uint16_t + chars`", "`savedActive` (`activeUsername` nếu chưa Logout)", "Tự khôi phục đăng nhập khi bật lại game nếu `authenticated` còn giữ"],
                ["Record[i].paths", "3 × `readStr()`", "`username`, `saveFile`, `battleSaveFile`", "Kẹp chiều dài từng chuỗi `<= 1024` ký tự, chặn lỗi cấp phát tràn RAM"],
                ["Record[i].crypto", "3 × `uint64_t`", "`salt`, `hashHi`, `hashLo`", "4.096 vòng SplitMix64 + FNV-1a đảm bảo zero plaintext password trên đĩa"],
                ["Record[i].audit", "2 × `int64_t`", "`createdAt`, `lastLoginAt`", "Lưu dấu thời gian tạo và lần đăng nhập gần nhất"],
            ],
            [2.6, 3.0, 5.2, 6.0],
        )

    if tune.extra_level >= 2:
        b.h1("11.11. Phụ lục Chuyên đề B: Phân loại 16 Phong cách Thiết kế Cho 125 Quái Thôi miên")
        b.p(
            "Nhằm bảo đảm 55 Undead Thôi miên (`UndeadHypno01..55`) và 70 Ma cà rồng Thôi miên (`VampireHypno01..70`) không chỉ khác nhau về tham số `hypnoKind` mà còn nhận diện được từ xa, "
            "`Models.hpp` và `AnimeModels.hpp` phân bổ 16 nhóm đạo cụ/phục trang mới gắn kèm hào quang tím `Color4(0.86f, 0.25f, 0.98f)` và mắt xoáy `eyeStyle = 4`:"
        )
        b.table(
            ["Phân nhóm Hình thái", "Dải Enum `UnitType`", "Tạo hình & Đạo cụ 3D Đặc trưng Mới", "Khuynh hướng Kỹ năng Khống chế"],
            [
                ["Quý tộc Ô Gothic & Nhà hát", "`VampireHypno01..25`", "Ô che nắng ren tối, áo đuôi tôm quý tộc, mặt nạ hóa trang, mũ chóp", "`Mind-Control (1)` & `Confusion (3)`"],
                ["Nhạc công Huyết Cầm & Đèn chùm", "`VampireHypno26..50`", "Đàn lyre phát quang, đèn chùm pha lê treo nổi, cánh bướm đêm", "`Sleep Trance (2)` & `Skill-Seal (4)`"],
                ["Huyết Quỷ Gương & Song quạt", "`VampireHypno51..70`", "Vương miện gương soi (`headgear 12`), song quạt lụa, quan tài gai lưng", "`Armor-Shatter (5)` & `Nightmare Hex (6)`"],
                ["Tàn binh Ám ảnh Lăng mộ", "`UndeadHypno01..30`", "Khớp vai gù `hipHunch = 4..14°`, da xác xám rêu, lư hương sọ, mũ gãy", "`Sleep Trance (2)` & `Confusion (3)`"],
                ["Pháp sư Xương & Quả lắc Mê hồn", "`UndeadHypno31..55`", "Trượng con lắc thôi miên, dải bùa chú phất phơ, hốc mắt xoáy tím", "Bao phủ đủ cả 6 trạng thái `1..6` theo Act"],
            ],
            [3.8, 3.4, 5.8, 3.8],
        )

    if tune.extra_level >= 3:
        b.h1("11.12. Phụ lục Chuyên đề C: Cơ chế Phân cắt 10 Khớp Xương Từ T-Pose `.glb` Trong `GlbCharacterLoader.hpp`")
        b.p(
            "Do lưới nhân vật đầu vào là file `.glb` T-pose hợp nhất chưa tách sẵn danh sách mesh theo từng xương, `GlbCharacterLoader::loadModel()` (`lines 485–555`) chiếu mọi đỉnh về "
            "tọa độ chuẩn hóa theo chiều cao `H` (`cu = (cy - minY) / H`) để chia sạch tam giác vào **10 cấu trúc `GlbTriMeshPart`** trong hệ quy chiếu cục bộ của từng khớp xoay (`gp - piv`):"
        )
        b.table(
            ["Bộ phận (`AnimeBodyPart`)", "Điều kiện Tách Tam giác Trong Không gian T-Pose", "Khớp Xoay Gốc (`pivotGame`)", "Truyền Góc Chuyển động Runtime"],
            [
                ["`Head` (Đầu)", "`cu >= yNeckU` (từ cổ trở lên đỉnh đầu)", "`M.neckPivot` (`Y=13.6u` Nam)", "Xoay cổ nhìn mục tiêu, gật đầu, ẩn hoàn toàn cho Headless Horseman"],
                ["`Torso` (Thân mình)", "Tam giác vùng ngực/bụng/hông còn lại", "`Vec3(0, 0, 0)` (Pelvis)", "Nghiêng người `torsoLean`, vặn eo `torsoTwist`, gù lưng `hipHunch`"],
                ["`ArmLU` / `ArmRU`", "`cu >= minArmU` và `|cx| > xShU * H`", "`M.shPivotL` / `M.shPivotR`", "Đánh tay khi hành quân, vung bả vai chém kiếm hoặc giơ cung"],
                ["`ArmLF` / `ArmRF`", "`cu >= minArmU` và `|cx| > xElU * H`", "`elL` / `elR` (Khuỷu tay)", "Gập khuỷu `elbL/R`, đồng bộ gắn điểm cầm 18 loại vũ khí/khiên"],
                ["`LegLU` / `LegRU`", "`cu < yHipU` và `cu >= yKneeU` (vùng đùi)", "`M.hipPivotL` / `M.hipPivotR`", "Đánh đùi khi chạy `hipL/R`, mở góc ngồi yên ngựa khi `seatedOnMount`"],
                ["`LegLL` / `LegRL`", "`cu < yKneeU` (từ đầu gối xuống bàn chân)", "`kneeL` / `kneeR`", "Gập cẳng chân `kneeL/R` khớp nhịp bước chạy hoặc quỳ gục khi tử trận"],
            ],
            [3.2, 4.8, 3.6, 5.2],
        )

    if tune.extra_level >= 4:
        b.h1("11.13. Phụ lục Chuyên đề D: Phối cảnh Mỹ thuật Trung Hoa Cho Ngô Gia Thôn & Họa tiết Á Đông")
        b.p(
            "Một nâng cấp trực quan gắn liền với đại tu `.glb` của Beta 0.0.11 là trả lại đúng bản sắc **kiếm hiệp / cổ phong Trung Hoa** cho toàn bộ phe **Ngô Gia Thôn** (từ 32+ thành viên chính Act 6–7 "
            "đến 20 Nữ tướng Màn phụ `6-1S..7-19S`). Trước đây, nhiều danh tướng Ngô Gia dùng chung giáp vai tấm và mũ trụ hiệp sĩ châu Âu do tái sử dụng khung hình hộp chung. "
            "Trong `AnimeModels.hpp`, cờ `app.isWuVillage = true` kích hoạt tổ hợp phục trang chuyên biệt: vạt Hán phục dài xếp lớp, đai ngọc, huyền giáp vảy cá cổ điển, búi tóc cài trâm ngọc hoặc mão quan, "
            "phối hợp cùng đĩa Bát Quái Thái Cực xoay nhẹ sau lưng — tạo sự tương phản văn hóa cực kỳ sắc nét khi chiến đấu cạnh Kỵ sĩ Thập tự và Pháo thủ phương Tây."
        )
        b.callout(
            "NGUYÊN TẮC CÁCH LY MÔI TRƯỜNG KHI NÂNG CẤP MODEL (ENVIRONMENT PRESERVATION)",
            [
                "• Đối tượng ĐƯỢC thay sang .glb Anime + AnimeCharacterComposer: Toàn bộ nhân vật hữu cơ hai chân, kỵ sĩ cưỡi ngựa, Support, Shop Units, Ngô Gia, 20 Nữ tướng, 125 Quái Thôi miên, 9 Cương thi và 43 Boss.",
                "• Đối tượng GIỮ NGUYÊN 100% hình học gốc: Pháo đài Hoàng gia, cổng thành, cầu gỗ bắc qua hào, 50+ công trình Đô thị Tudor, tháp pháo Sunfire, cây cối, đá và thảm địa hình chiến trường.",
            ],
            theme="emerald",
        )

    if tune.extra_level >= 5:
        b.h1("11.14. Phụ lục Chuyên đề E: Đối chiếu Bảng Cân bằng 41 Undead Boss Trong Bể Triệu hồi Vladrik 12-20")
        b.p(
            "Để làm rõ quy mô đa dạng của trận trùm cuối 12-20, bảng dưới phân nhóm toàn bộ **43 thực thể Boss** hiện diện trong mã nguồn `Common.hpp` và chỉ ra vai trò riêng của từng nhóm khi "
            "`Vladrik XII` kích hoạt `summonSupremeEmperorBossCohort()`:"
        )
        b.table(
            ["Nhóm Boss Trong Mã nguồn", "Số lượng", "Định danh `UnitType` / Tên Gọi", "Quyền Triệu hồi Tại Trận 12-20"],
            [
                ["Calamity Mini-Boss Ngũ Đại Họa", "5 Boss", "`MiniBossGraveTitan..NetherColossus`", "CÓ — Nằm trong `GetAllNonQueenUndeadBossPool()`, máu `>= 38k + 14k*phase`"],
                ["Lãnh chúa Tử linh Cổ đại", "1 Boss", "`OverlordBoss` (`DREAD OVERLORD MALAKOR`)", "CÓ — Xếp vị trí đầu tiên trong mảng tĩnh `kPool` 41 phần tử"],
                ["35 Tân Chủ Tể Undead Beta 0.0.11", "35 Boss", "`BossUndead01 .. BossUndead35`", "CÓ — Triệu hồi xoay vòng ngẫu nhiên kèm ngoại hình `.glb` độc bản"],
                ["Nữ vương Hư không Huyền Vũ", "1 Boss", "`ZombieQueen` (Act IV Finale & WASD Hero)", "KHÔNG — Bị loại khỏi pool & có chốt `if (bt == ZombieQueen) continue;`"],
                ["Hoàng đế Ma cà rồng Tối thượng", "1 Boss", "`VampireLordBoss` (`Vladrik XII`, 48M HP)", "CHỦ THỂ — Boss trung tâm điều phối 5 pha & phóng hào quang nerf/buff"],
            ],
            [4.2, 1.8, 5.2, 5.6],
        )

    if tune.extra_level >= 6:
        b.h1("11.15. Phụ lục Chuyên đề F: Khung Tương thích Mở rộng Cho Các Phiên bản Tiếp theo (Chương 12+)")
        b.p(
            "Việc hoàn thiện Chương 11 cho Beta 0.0.11 xác lập một kiến trúc báo cáo co giãn bền vững cho toàn dự án: bất cứ khi nào phát hành thêm `Beta 0.0.12` hoặc các đại phiên bản mới, "
            "đội ngũ kỹ thuật chỉ cần bổ sung tệp `chXX.py`, đăng ký một dòng mới vào `VERSION_ROWS` trước hai chương cuối trong `generate_report.py`, và chạy lại `calibrate_24.py`. "
            "Mọi tiêu đề mở đầu (`style_engine.py`), chỉ mục đánh số chương Word COM (`measure_docx.ps1`), và hai chương phản biện tổng kết (hiện nay là **Chương 12: Nhược điểm Toàn diện** và "
            "**Chương 13: Kết luận ISO/IEC 25010 & Lộ trình Tương lai**) sẽ tự động đồng bộ chính xác 24 trang mỗi chương mà không cần chỉnh sửa thủ công lại từ đầu."
        )

    b.h1("11.16. Giải phẫu Giao diện Xác thực Tương tác (`AuthLayout`) & Quy tắc Nhập liệu")
    b.p(
        "Màn hình Đăng nhập / Đăng ký của `AccountManager.hpp` không sử dụng hộp thoại Windows thô cứng (`MessageBox`/`DialogBox`) làm gián đoạn ngữ cảnh OpenGL, mà dựng toàn bộ thẻ giao diện `AuthLayout` "
        "trực tiếp trên canvas đồ họa game gồm hai thẻ chuyển chế độ (`tabLogin`, `tabRegister`), ba trường nhập liệu (`fieldUser`, `fieldPass`, `fieldConfirm`), nút ẩn/hiện mật khẩu (`btnShowPass`), "
        "nút xác nhận (`btnSubmit`), nút thoát (`btnExit`) và danh sách tài khoản đã lưu (`savedListY`) cho phép nhấp chuột chọn nhanh tên đăng nhập."
    )
    b.table(
        ["Thành phần `AuthLayout`", "Chức năng & Trạng thái Tương tác", "Kiểm soát Bảo mật & Chống Nhập sai"],
        [
            ["`tabLogin` / `tabRegister`", "Chuyển đổi tức thời giữa Đăng nhập và Tạo tài khoản mới", "Tự động ép `registerMode = true` khi `accounts.empty()` lúc khởi đầu"],
            ["`fieldUser` (0)", "Nhận 3–20 ký tự `[A-Za-z0-9_-.]`, hỗ trợ chọn từ `savedListY`", "Cắt khoảng trắng thừa hai đầu, đối chiếu không phân biệt hoa thường"],
            ["`fieldPass` (1) & `btnShowPass`", "Nhập mật khẩu 4–32 ký tự, mặc định che dấu `*` khi `showPassword == false`", "Cho phép người chơi bật/tắt hiển thị khi gõ xác nhận trên máy cá nhân"],
            ["`fieldConfirm` (2)", "Chỉ hiện ở chế độ Đăng ký để nhập lại mật khẩu kiểm tra chéo", "Từ chối ghi đĩa nếu `pass != confirm`, giữ nguyên focus sửa lỗi"],
            ["`btnSubmit` / `Logout`", "Đăng nhập kiểm băm 4096 vòng; Đăng xuất lưu save rồi thoát phiên", "Tuyệt đối không xóa `AccountRecord` khỏi `medieval_accounts.dat` khi Logout"],
        ],
        [4.2, 6.2, 6.4],
    )

    b.h1("11.17. Phân tích Toán học Thời gian Hoàn vốn (ROI) Kinh tế Mỏ vs Phi-Mỏ")
    b.p(
        "Một trong những thành công rõ rệt nhất của Beta 0.0.11 là khôi phục kỷ luật toán học trong bài toán hoàn vốn (Return on Investment — ROI) giữa nhóm quân khai khoáng ngoài tiền tuyến và nhóm đúc tiền hậu phương. "
        "Theo hằng số chiêu mộ trong `Common.hpp` (`1211`, `1232`), `SupplyQuartermaster` có giá `140 Gold` còn `TreasuryMint` có giá `260 Gold`. Sau khi điều chỉnh xuống `+18G / 15.0s` (`1.20 G/s`) "
        "và `+40G / 13.5s` (`2.96 G/s`), chỉ riêng thời gian thu hồi vốn gốc của một `SupplyQuartermaster` tăng lên tới **`116,7 giây` (~2 phút chiến đấu)**, và của `TreasuryMint` là **`87,8 giây`** "
        "(chưa tính thời gian chờ hồi thẻ triển khai `16.0–16.5s`)."
    )
    b.p(
        "Điều này triệt tiêu hoàn toàn chiến thuật 'mua 10 quân đúc tiền đứng trong sân rồi đợi vô hạn vàng trước wave 3'. Người chơi bắt buộc phải đầu tư vào `Miner` hoặc chuỗi vận tải `ShopEco01..12` "
        "(`110G` tới `2.800G` mỗi chuyến xe quặng) — đồng thời giữ vững khu vực giữa bản đồ để đoàn xe khai khoáng không bị bọn Undead Thôi miên tiêu diệt dọc đường."
    )

    b.h1("11.18. Cơ chế Chồng lấn Hiệu ứng & Vòng lặp Cập nhật Trạng thái (`applyUnitStatusTick`)")
    b.p(
        "Khi bước sang các Act 8–12, hàng chục `UndeadHypno01..55` và `VampireHypno01..70` thường tấn công hội đồng vào cùng một tuyến tiên phong. Trong `GameManager::applyHypnosisToDefender()`, "
        "việc gán `target->hypnoTimer = std::max(target->hypnoTimer, dur)` thay vì cộng dồn tuyến tính giúp tránh tình trạng một lính bị cộng dồn thời gian mê sảng vô hạn lên vài phút, "
        "nhưng vẫn cho phép nhiều loại `hypnoKind` khác nhau kích hoạt nối tiếp: vừa bị `Armor-Shatter` lột `-18` giáp, vừa dính `Skill-Seal` mất khả năng hồi máu, rồi lĩnh `Nightmare Hex` đốt `22 HP / 0.5s` xuyên 75% giáp."
    )
    b.p(
        "Ngược lại, tại `applyUnitStatusTick()` (`GameManager.hpp:3327`), mỗi khung hình đều giảm trừ `hypnoTimer`, kiểm tra cờ tử trận `isDead`, giải phóng đơn vị ngay khi `hypnoTimer <= 0.0f` và gắn hào quang tím xoay "
        "giúp người chơi nhìn rõ quân mình đang bị khống chế để kịp tung phép giải vây hoặc điều khiển trực tiếp Tướng WASD cắt ngang đội hình."
    )

    b.h1("11.19. Chiến thuật Công phá Giai đoạn & Kiểm soát Đám đông Tại Màn 12-20 (`Vladrik XII`)")
    b.p(
        "Trận chiến cuối cùng của Chiến dịch 240 màn tại **Stage 12-20** là bài kiểm tra tổng hợp khắt khe nhất đối với mọi nâng cấp của Beta 0.0.11. Với bể máu **`48.000.000 HP`** trải dài 5 pha chuyển giai đoạn, "
        "`Supreme Vampire Emperor Vladrik XII` không cho phép lối đánh 'cắm máy' vì cứ mỗi nhịp chuyển pha, `summonSupremeEmperorBossCohort()` thả thêm 2 Undead Boss ngẫu nhiên từ tập **41 trùm không phải Nữ vương** "
        "với ngưỡng máu tối thiểu **`38.000 + bossPhase * 14.000 HP`** (lên tới `108.000+ HP` mỗi trùm triệu hồi ở Pha 5) và hệ số sát thương **`1.45x`**."
    )
    b.table(
        ["Áp lực Chiến trường 12-20", "Thông số Cưỡng bức Trong `GameManager.hpp`", "Biện pháp Ứng phó Chuẩn Mực Cho Người chơi"],
        [
            ["`Emperor Eclipse Nerf`", "Giảm `-28% DMG` & `-50% Attack Speed` phe Human", "Ưu tiên dồn Tướng Ngô Gia Tier SS/SSS có sát thương kỹ năng gốc cực đại"],
            ["`Supreme Blood Pact Buff`", "Bơm `+3.500 HP` & `+30% DMG` cho mọi Undead hiện diện", "Dùng pháo Sunfire / Hào Phản công & chiêu diện rộng dọn sạch quái rác trước khi nổ buff"],
            ["Triệu hồi 41 Undead Boss", "2 Boss xoay vòng / lượt (`maxHp >= 38k + 14k*phase`, `1.45x DMG`)", "Giữ `ZombieQueen` (Huyền Vũ) + Đội 20 Nữ tướng tuyến sau cắt đứt làn trùm tiếp viện"],
            ["Làn Quái Thôi miên Hộ tống", "Phối hợp `VampireHypno` & `UndeadHypno` đa cơ chế `1..6`", "Xếp Ngô Gia Thôn làm lá chắn trước để tận dụng kháng `0.45x` thời lượng Thôi miên"],
        ],
        [4.2, 5.8, 6.8],
    )

    b.h1("11.20. Pipeline Dựng Lưới Từ Bộ nhớ Đệm `.glb` Tới OpenGL Display Lists")
    b.p(
        "Để hai mô hình anime `.glb` (`13.200` đỉnh Nam và `6.521` đỉnh Nữ) chạy mượt ở tốc độ khung hình cao mà không làm tăng dung lượng bộ cài đặt hay tạo nghẽn I/O trong lúc chiến đấu, "
        "`GlbCharacterRegistry::ensureLoaded()` chỉ nạp đĩa đúng một lần khi khởi động phiên đồ họa đầu tiên. Quá trình dựng bộ nhớ đệm trải qua bốn chặng rõ rệt:"
    )
    b.bullet("Chặng 1 — Giải mã Chunk glTF 2.0: ", "Đọc phần đầu 12-byte kiểm `0x46546C67`, tách chuỗi JSON mô tả `bufferViews` / `accessors` và mảng byte nhị phân `BIN`, đọc `componentType` & `byteStride`.")
    b.bullet("Chặng 2 — Chuẩn hóa Hệ Tọa độ & Pháp tuyến: ", "Đưa gốc chân về `(0, 0, 0)`, scale trục Y về `16.0u` (Nam) và `15.6u` (Nữ), xoay hướng mặt chuẩn sang `+X Forward`, tự tính pháp tuyến tam giác khi cần.")
    b.bullet("Chặng 3 — Phân hoạch Khớp & Tạo Watertight LOD1: ", "Chia tam giác vào 10 mảng `vertsLOD0` theo tọa độ giải phẫu; nén song song ra `vertsLOD1` bằng bảng băm ô lập phương `0.24u–0.28u` (~30% tam giác).")
    b.bullet("Chặng 4 — Biên dịch Display Lists GPU: ", "Trong ngữ cảnh OpenGL hợp lệ, biên dịch toàn bộ 10 bộ phận × 2 mức chi tiết (`20 Display Lists` mỗi giới tính) để lời gọi vẽ chỉ còn `glCallList()`.")

    b.h1("11.21. Kiến trúc Sinh Ngoại hình Độc nhất (`hashMix` + `paletteFromHue`) Chống Đụng Hàng")
    b.p(
        "Điểm then chốt khiến quân đoàn hàng trăm người trong Beta 0.0.11 không bị giống nhau hàng loạt nằm ở ba hạt giống băm Avalanche 32-bit tách biệt trong `AnimeCharacterComposer::makeDiverseVariant()`: "
        "`h1 = hashMix(id * 7919 + 131)`, `h2 = hashMix(id * 15485863 + 997)` và `h3 = hashMix(id * 32452843 + 4999)`. Do dùng ba số nguyên tố lớn độc lập kết hợp biến đổi trộn bit `0x7feb352du` và `0x846ca68bu`, "
        "ngay cả hai đơn vị đứng kế tiếp nhau (`uniqueId = 101` và `102`) cũng nhận giá trị hoàn toàn khác nhau cho `hairStyle (0..15)`, `headgear (0..13)`, `outfitStyle (0..11)`, `pauldronStyle (0..7)`, `backProp (0..9)` và màu tóc ngọn `hairTipCol`."
    )
    b.code_block(
        "Hàm Sinh Bảng Màu Phong phú & Điều phối Khả năng Xuất hiện Cánh Bay (AnimeModels.hpp:70-87, 162-166)",
        [
            "static Color4 paletteFromHue(uint32_t h, float satMin = 0.55f, float valMin = 0.48f) {",
            "    float hue = (float)(h % 360) / 60.0f;",
            "    float sat = satMin + 0.35f * (float)((h >> 9) % 10) / 9.0f;",
            "    float val = valMin + 0.42f * (float)((h >> 13) % 10) / 9.0f;",
            "    // Chuyển đổi HSV -> RGB sạch giúp mỗi unit không bị xám xịt hay bệt màu",
            "}",
            "app.backProp = isFlying ? ((isVampire || isUndead) ? 3 : 2) : (int)(h3 % 10);",
            "if (!isFlying && app.backProp == 2 && !isBoss && (h3 % 3 != 0))",
            "    app.backProp = (int)((h3 >> 3) % 7); // Hạn chế cánh thiên thần trên bộ binh thường",
        ],
    )
    b.p(
        "Kết quả kiểm định thực nghiệm bằng công cụ `verify_glb_models.exe` cho thấy **tỷ lệ trùng lặp bằng 0%** trên toàn bộ các tập quân lớn đã kiểm tra: "
        "`40/40` Boss, `128/128` chiến binh chiến dịch, `20/20` Nữ tướng màn phụ, `55/55` Undead Thôi miên, `70/70` Ma cà rồng Thôi miên và `35/35` thành viên Ngô Gia Thôn đều sở hữu bộ tham số hiển thị độc nhất."
    )

    b.h1("11.22. Quy trình Kiểm định Hồi quy Khép kín Cho Các Bản Nâng cấp Tiếp theo")
    b.p(
        "Kinh nghiệm triển khai Beta 0.0.11 cũng thiết lập chuẩn mực kiểm thử hai tầng cho giai đoạn phát triển tiếp sau: (1) tầng kiểm chứng đồ họa ngoại tuyến (`verify_glb_models.exe`) "
        "tạo cửa sổ Win32/WGL thật để xác nhận biên dịch Display List không dính mã lỗi OpenGL (`glGetError() == 0`), và (2) tầng kiểm chứng logic gameplay (`test_v11_expansion.exe`) "
        "độc lập xác minh toàn bộ luật kinh tế phi-mỏ, Pity 75, đăng nhập/đăng xuất `AccountManager`, 6 hiệu ứng thôi miên và danh sách triệu hồi 41 Boss trừ `ZombieQueen`."
    )
    b.p(
        "Nhờ kết hợp quy trình hai tầng này với cấu trúc tài liệu hợp nhất gồm duy nhất một tệp `docs/CHANGELOG.md` và cấu trúc báo cáo tự động mở chương (`CH11 -> CH12..`), "
        "dự án đã sẵn sàng bước vào cuộc mổ xẻ phản biện thẳng thắn 12 nhóm nhược điểm ở **Chương 12** và lộ trình nâng cấp lên phiên bản `v1.0.0` tại **Chương 13**."
    )

    b.h1("11.23. So sánh Đường cong Cấp bậc Ngô Gia (Tier SS–SSS) vs Đội hình Chuẩn Pháo đài")
    b.p(
        "Một trong những điều chỉnh mang tính hệ thống của Beta 0.0.11 là thiết lập ranh giới rõ rệt giữa khối binh chủng pháo đài thường trực, nhóm lính Cửa hàng và phe **Ngô Gia Thôn (Wu Village)**. "
        "Để tránh tình trạng các đơn vị ngoài Ngô Gia sở hữu chỉ số áp đảo vô lý làm lu mờ dàn danh tướng trung tâm của cốt truyện Acts VI–VII, các hệ số tăng trưởng và đặc quyền kháng khống chế "
        "đã được chuẩn hóa thành tầng bậc minh bạch:"
    )
    b.table(
        ["Phân nhóm Binh chủng", "Phân hạng Mục tiêu", "Hệ số Kháng Thôi miên & Vai trò Đặc thù", "Kênh Mở khóa Hợp lệ"],
        [
            ["Ngô Gia Chủ lực (32+ Tướng)", "`Tier SS – SSS`", "Chịu `0.45x` thời lượng Thôi miên; ngoại hình Hán phục/Bát Quái", "Chiến dịch Acts VI–VII & Gacha/Cửa hàng chuẩn"],
            ["20 Nữ tướng Hỗ trợ Thôn", "`Tier S+ – SS`", "Cung cấp hồi máu, buff tốc, đan dược vàng (`SubMaiden20 +135G/12.5s`)", "Hoàn thành 20 Màn phụ `6-1S..7-19S` (`18k..44.6k Coins`)"],
            ["Lính Pháo đài & Shop (`ShopUnit01..50`)", "`Tier A – S`", "Chịu `100%` thời lượng Thôi miên; đóng vai trò tuyến lấp ô và khắc chế cục bộ", "Vượt ải mở khóa hoặc mua tại Shop — không tự có ở save mới"],
            ["Bộ đẻ vàng Phi-Mỏ (`TreasuryMint`, `ShopEco13..21`)", "`Tier B – S` (Eco)", "Sản lượng giới hạn theo chu kỳ `9.0–15.0s`; không thể thay thế Miner/Hauler", "Triển khai bổ trợ hào quang (`+35%` tốc Miner / `+75 HP`)"],
        ],
        [4.0, 2.8, 5.4, 4.6],
    )

    b.h1("11.24. Mở rộng Chiến trường Acts 1–12 Gấp 2 Lần, Kinh thành Hậu phương Gấp 2 Lần (`1160×990u`), 40 Dân làng `.glb` & Hội thoại Trước/Sau Trận")
    b.p(
        "Đợt hoàn thiện cuối cùng của Beta 0.0.11 giải quyết triệt để bài toán không gian chiến thuật (cân chỉnh vừa vặn gấp 2 lần thay vì 5 lần gây loãng đội hình), lỗi va chạm Boids tại cổng thành và chiều sâu tự sự qua bốn cải tiến đồng bộ trong `Common.hpp`, `GameManager.hpp`, `Models.hpp`, `Renderer3D.hpp`, `StoryDialogue.hpp` và `main.cpp`:"
    )
    b.bullet("Chiến trường Acts 1–12 Rộng Gấp 2 Lần & Chống Kẹt Lính Sau Tường Thành: ", "Tăng kích thước chiến trường phía Đông tường thành gấp 2 lần (`FIELD_MAX_X = 2380u` ở Act I [dài `2.720u`, ngang `Z = ±720u`] và `2820u` ở Acts II–XII [dài `3.160u`, ngang `Z = ±880u`]; lưới băm không gian `PEER_NX=56×24`, `SEP_NX=70×30`, `zFar=8500u` và zoom `0.50x–7.5x`). Dời điểm xuất quân `getSpawnGate()` hẳn ra mặt Đông tường thành (`WALL_EAST_X + 18.0f = -296.0f`), mở rộng hành lang cổng (`GATE_SAFE_HALF_Z = 68u`) và cầu gỗ (`162u`), kết hợp chốt chặn một chiều `pos.x >= WALL_EAST_X + 6.0f` trong `enforceDryLandPosition()` giúp lính chạy ra không bao giờ bị kẹt hay bị lực tách Boids đẩy chui ngược vào sau tường thành.")
    b.bullet("Kinh thành Sau Tường Thành Gấp 2 Lần (`1160×990u`) & 40 Dân làng `.glb` Đi Lại Rõ Nét: ", "Tinh chỉnh nền đá cuội kinh thành về mốc cân đối `X = -340..-1480.0f` và hai cánh Bắc/Nam `Z = ±490.0f` (giảm một nửa so với bản thử nghiệm 4x) với 8 đại lộ Đông–Tây, 9 trục phố Bắc–Nam, 5 đài phun nước và hơn 120 ngôi nhà Tudor. Thay thế 4 hình nộm khối hộp sơ sài trong `drawCityBehindWallDynamic()` bằng **40 cư dân `.glb` Anime phân khớp sắc nét (`LOD0`, `scale = 1.18–1.24x`)** gồm Thương nhân xách giỏ trái cây/bánh mì, Quý tộc khoác áo choàng nhung, Học giả cầm cuộn thư, Thị nữ cầm đèn lồng phát sáng và Vệ binh tuần tra dọc các đại lộ ngay sau tường thành.")
    b.bullet("Hội thoại Trước Trận Dài Hơn (8–10 Cảnh) & Hội thoại Tổng kết Bắt buộc Sau Khi Thắng (6 Cảnh): ", "Nâng cấp `StoryDialogueView` trong `StoryDialogue.hpp` để toàn bộ 240 màn chính và 20 màn phụ `6-1S..7-19S` đều có kịch bản hội thoại bàn chiến thuật dài 8–10 lượt thoại trước khi vào trận. Đồng thời bổ sung chế độ `isPostBattle = true` kích hoạt tự động ngay khi `g_game.isStageWon` bật lên: các tướng lĩnh, cư dân Ngô Gia Thôn và trùm bại trận sẽ trò chuyện tổng kết chiến thắng qua 6 lượt thoại rồi mới chuyển sang màn hình `GameScreen::StageClear` nhận thưởng và hoàn tất màn chơi.")

    b.h1("11.25. Cụm Nâng cấp 22–24/11/2026: 11-Slot VRM Biểu cảm, Tướng Thỏ Chrono Nene, Boss `VladNeneBoss` & Giải cứu Màn `12-20`")
    b.p(
        "Giai đoạn hoàn thiện từ ngày **22/11 đến 24/11/2026** bổ sung lớp nhân vật hero/boss chuẩn **VRM có da xương (LBS) + biểu cảm BlendShapes**, tướng mới **Chrono Sovereign E (`HeroChronoTraveler`)**, "
        "trạng thái Boss Pha 6 **Eclipse Succubus Nene (`VladNeneBoss`)**, lồng tiếng WAV và cuộc đại tu Codex chống chói mắt:"
    )
    b.bullet(
        "Hệ thống 11 Slot `.vrm` Có BlendShapes & Vật lý Va chạm Tóc/Váy (`GlbCharacterLoader.hpp` — 1.909 dòng): ",
        "Tích hợp **11 mô hình `.vrm`** (`KarakuriNene`/`AvatarSample_E`, `EmpressXuanYu`, `EmpressXuanYuAllied` mang vòng cổ chân trước/sau, `VladForm1`, `VladForm2`, `VladNene`, `SirGalahad`, `LadyZephyr`, `CaptainLyra` với cánh thiên thần sửa mới & xăm ngực, `GrimIronbeard`, `LordDave`) cùng `Ex01.vrm`. Thay tóc Display List tĩnh thành lưới tóc động có `clothWind`, va chạm cầu Đầu/Cổ/Vai/Thân cho toàn bộ Tướng `.vrm`, giải thuật **Leg-Capsule Anti-Clipping (`pushBehindLegSeg`)** đẩy tà váy sau ra khỏi bắp chân/ủng theo từng khung hình, và tư thế chờ sinh động bỏ hoàn toàn dáng đứng T-pose cho Nữ vương, Zephyr, Lyra và VladNene.",
    )
    b.bullet(
        "Tướng Mới `HeroChronoTraveler` (`RABBIT-KIN` — 200M Coins), Bunny Gacha & 12 File Lồng tiếng (`Audio.hpp`, `GameManager.hpp`, `NeneChronicleLore.hpp`): ",
        "Mở rộng `UNIT_SLOT_CAP = 704` (`MTDS` `0x4D544453`), ra mắt Tướng Thỏ Nene (`200.000.000 Coins` tại Shop, `1.200G`, né pha `10%`, tự hồi `0.6% MaxHP/s`, giữ `SHIFT` bay hóa thẻ bài), bộ 3 chiêu WASD (`Spatial Rift Collapse`, `Chrono Stasis & Rewind`, `Paradox Horizon`), nội tại `40–70s Bunny Gacha Summon` (`N/R/SR/SSR BunnyGiftBox`, `Bunny Soldier`, `Bunny Miner`), **12 tệp WAV lồng tiếng** (`nene_*.wav`, `xuanyu_intro.wav`, `vlad_intro.wav`, `vlad_phase2.wav`), biên niên sử **`10.188` từ (`NeneChronicleLore.hpp`)** và hoạt cảnh chờ Codex `180s` (`CARROT/JUGGLE/BALANCE/PORTAL`).",
    )
    b.bullet(
        "Boss Pha 6 `VladNeneBoss`, Luật Chiếm hữu Trên Sân, Mất khỏi Shop & Giải cứu Ở Màn `12-20` (`UpgradeManager.hpp`, `UpgradeMenu.hpp`, `main.cpp`): ",
        "Tạo hình riêng `VladNene.vrm` (`25,16 MB`) với mắt xẻ đỏ, hoa văn corrupt má trái, răng nanh hướng xuống, áo hở bụng lộ hình xăm Succubus, cánh dơi khớp động, áo choàng ngắn ngang eo, váy sau xòe dài và bốt cao tới đùi; tăng cường `1.55x MaxHP` (`>= 480.000 HP`), `45%` hút máu và bộ 4 chiêu gây ức chế (`Succubus Corrupt Charm`, `Paradox Heal-Curse`, `Eclipse Mirror Cocoon`, `Shadow-Wing Bat Flank`). Tại màn `5-20..11-20`, Vladrik **chỉ chiếm hữu được khi Nene đang có mặt trên sân**, tiêu biến Nene và ghi cờ `isNenePossessed` vào save `MTDS` — khiến cô **biến mất hoàn toàn khỏi Shop & đội hình** cho tới khi người chơi đánh bại Boss ở **Màn `12-20`** để giải cứu và nhận lại.",
    )
    b.bullet(
        "Đại tu Codex Nền Tối Tương phản Cao & Chuẩn hóa Chủng tộc (`TomeOfLore.hpp`, `Common.hpp`): ",
        "Loại bỏ bảng chỉ số giấy da gây chói mắt, thay bằng thẻ đá phiến tối `Color4(0.12, 0.15, 0.21)` dễ đọc kèm thanh cuộn tiểu sử và hàm `GetUnitRaceLabel()` ghi chính xác chủng tộc cho đồng minh không phải loài người (`RABBIT-KIN`, `JIANGSHI`, `ANGEL`, `DWARF`, `CYCLOPS`); xếp `VladNeneBoss` thành số thứ tự mới cuối danh mục Boss.",
    )

    b.h1("11.26. Kiểm kê Tính Toàn vẹn Tệp Sản phẩm & Kết nối Liên chương Sang Chương 12–13")
    b.callout(
        "BIÊN BẢN ĐÓNG CHƯƠNG 11 — SẴN SÀNG TÍCH HỢP LỘ TRÌNH CHƯƠNG 12 & 13",
        [
            "• Hiện trạng Xác nhận: Toàn bộ 8 nhóm nâng cấp Beta 0.0.11 (tính tới hết đợt cập nhật 22–24/11/2026: 11-Slot VRM, Tướng Thỏ Chrono Nene, Boss VladNeneBoss chiếm hữu trên sân – biến mất Shop – giải cứu 12-20, 12 Voice WAV & Codex tương phản tối) đã biên dịch sạch thành HvU.exe qua build.bat.",
            "• Nhất quán Tài liệu: Mọi chi tiết kỹ thuật trong Chương 11 khớp 1-1 với tệp changelog duy nhất tại docs/CHANGELOG.md (không còn bản trùng lặp ngoài thư mục gốc).",
            "• Bước tiếp theo Trong Báo cáo: Từ nền tảng sau Beta 0.0.11, Chương 12 sẽ thẩm định thẳng thắn 12 Nhược điểm C++ còn tồn đọng và Chương 13 khép lại bằng điểm ISO/IEC 25010 cùng Lộ trình 4 Pha lên v1.0.0.",
        ],
        theme="gold",
    )

    b.end_chapter(11, "Kết thúc Chương 11 — Bản Mở rộng Beta 0.0.11 (HVUA, Kinh tế, 125 Thôi miên, 44 Boss, 11-Slot VRM, Tướng Thỏ Nene & Giải cứu VladNene 12-20)")
