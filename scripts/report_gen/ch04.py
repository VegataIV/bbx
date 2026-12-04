# -*- coding: utf-8 -*-
"""Chương 4: BETA 0.4.0 (Hợp nhất Beta 0.0.10 – 0.0.12) — Chuyên khảo 24 trang."""


def build_chapter_04(b, tune):
    b.start_chapter(
        4,
        "CHƯƠNG 4  |  HỢP NHẤT BETA 0.0.10 – 0.0.12",
        "BETA 0.4.0 — CỔNG KÉP STAGE 2-1, ĐỘNG HỌC XƯƠNG KHỚP 3D & CỐT TRUYỆN TƯƠNG TÁC",
        "Động cơ phá kẹt hành quân 0.7s, Mở rộng Act 2 với Cổng thành Bắc–Nam, Khớp xương phân cấp hip-knee-ankle và phi ngựa 4 nhịp, Ánh sáng 5 nguồn PBR, Trùm Lich Vaelgor 2-10, Bao kiếm hông và Hội thoại 3D.",
        tune=tune,
    )

    b.callout(
        "TỔNG QUAN PHÁT HÀNH BETA 0.4.0 (HỢP NHẤT BETA 0.0.10, 0.0.11 & 0.0.12)",
        [
            "• Cách mạng Di chuyển & Bản đồ Act 2 (Beta 0.0.10): Triệt tiêu lỗi lính kẹt tại chỗ bằng bộ đếm marchStuckTimer 0.7s, mở rộng bản đồ Stage 2-1+ ra 880x680 và dựng Hai Cổng thành Bắc–Nam (Z = ±120u).",
            "• Động học Xương khớp, Tài khoản, Thôi miên, 40+ Boss & Model .glb Anime (Beta 0.0.11): Thay khớp hộp cũ bằng 2 base mesh T-pose .glb Nam/Nữ (GlbCharacterLoader.hpp) + tổ hợp 16x14x12x8x10x5 chống trùng lặp (AnimeModels.hpp), hệ Tài khoản Mật khẩu (AccountManager.hpp), giảm vàng bị động, 125 quái Thôi miên & 43 Boss.",
            "• Đời sống Chiến thuật & Cốt truyện 3D (Beta 0.0.12): Rút/tra kiếm vào bao hông theo trạng thái quái sống, tạc tượng 3D Đạo sĩ Nữ hoàng Huyền Vũ, khóa mục tiêu [LOCK] trong Codex và dàn dựng Cốt truyện bằng mô hình 3D thật.",
        ],
        theme="gold",
    )

    b.h1("4.1. Động cơ Phá Kẹt Hành quân (De-Stuck Engine) & Mở rộng Tầm nhìn Cận chiến (Beta 0.0.10)")
    b.p(
        "Hiện tượng 'Unit March Deadlock' phát sinh ở cuối Beta 0.3.0 — nơi các tiểu đội hiệp sĩ dậm chân tại chỗ gần cổng thành vì bị lực tách đàn Boids đẩy bật lại — "
        "được xử lý dứt điểm trong Beta 0.0.10 bằng bốn lớp cơ chế phối hợp chặt chẽ trong GameManager.hpp và Unit.hpp. Trước hết, bán kính hoàn tất hành quân nhóm "
        "(group arrival radius) được nới từ 4.0u lên 22.0u, giúp cả tiểu đội xác nhận đến đích mượt mà ngay cả khi đang chịu lực đẩy giãn cách từ đồng đội xung quanh."
    )
    b.p(
        "Thứ hai, bộ phát hiện ùn tắc theo độ dịch chuyển thực (Displacement-Based Stuck Detection) giám sát biến marchStuckTimer: nếu một đơn vị đang hành quân nhưng "
        "không dịch chuyển đáng kể trong cửa sổ 0.7 giây do bị đồng đội chắn trước mặt, hệ thống tự động giải phóng trạng thái kẹt để đơn vị lách ngang tiến lên. "
        "Thứ ba, khi gặp kẻ địch trong bán kính 65.0u, đơn vị lập tức ngắt lệnh hành quân để chuyển sang AI cận chiến. Cuối cùng, tầm nhìn (visionRange) của các đơn vị "
        "cận chiến được mở rộng lên 180–220u (Knight = 200u, MountedKnight = 220u, HeavyKnight = 180u) kèm hành vi Autonomous Corridor Advance tự động tiến về phía Đông "
        "tìm diệt cung thủ xương thay vì đứng nhìn vô định, đồng thời khoảng cách slot đội hình RTS nới từ 16.0u lên 26.0u."
    )
    b.code_block(
        "Cơ chế Phát hiện Kẹt Hành quân 0.7s & Phá Vòng Vây (Unit.hpp / GameManager.hpp)",
        [
            "float marchStuckTimer = 0.0f; Vec3 lastStuckPos;",
            "// Kiểm tra độ dịch chuyển thực mỗi bước cập nhật:",
            "if (Vec3::distance(u->pos, u->lastStuckPos) < 1.8f * effectiveDt) {",
            "    u->marchStuckTimer += effectiveDt;",
            "    if (u->marchStuckTimer >= 0.70f) { u->isDeployingMarch = false; u->marchStuckTimer = 0.0f; }",
            "} else { u->marchStuckTimer = 0.0f; u->lastStuckPos = u->pos; }",
        ],
    )

    b.h1("4.2. Mở rộng Bản đồ Stage 2-1 & Kiến trúc Cổng thành Kép Bắc–Nam (Act II)")
    b.p(
        "Để phù hợp với quy mô 22 quái mở màn của Realm 2-X, kể từ Stage 2-1 (Act II), không gian chiến trường được mở rộng đáng kể cả về chiều dài lẫn chiều rộng: "
        "chiều dài trục X tăng từ 660.0 lên 880.0 đơn vị (điểm xuất quái lùi ra X = 880.0, giới hạn thả quân vươn tới X = 440.0), chiều rộng Bắc–Nam nới từ [-260, +260] "
        "lên [-340, +340], đi kèm khung giới hạn camera RTS mở rộng tới X ∈ [-300, 840] và Z ∈ [-310, 310]."
    )
    b.p(
        "Trên bức tường thành dài 680 đơn vị được gia cố 4 tháp canh hai cánh, kiến trúc Cổng thành Đơn được thay thế bằng hệ thống Hai Cổng Thành Chiến lược: "
        "North Gatehouse (Z = -120.0) và South Gatehouse (Z = +120.0). Mỗi cổng đều trang bị cửa gỗ sồi dày, khung lưới sắt gai portcullis, khẩu đại bác đồng hạng nặng "
        "và kho thuốc súng có lính nạp đạn bên cạnh, bao bọc Trung tâm Thành lũy Hoàng gia (Z = 0.0). Người chơi thả quân ở nửa Bắc (Z < 0) thì quân tự xuất kích qua Cổng Bắc; "
        "thả ở nửa Nam (Z >= 0) quân tự đi Cổng Nam theo hai con đường lát đá cuội song song ngăn cách bởi dải rừng tự nhiên ở giữa — buộc chỉ huy phải điều phối song song hai mặt trận."
    )

    b.table(
        ["Thông số Bản đồ", "Act I (Stages 1-1..1-10)", "Act II mở rộng (Beta 0.0.10+)", "Ý nghĩa Chiến thuật"],
        [
            ["Chiều dài Chiến trường X", "Tới X = 660.0u", "Mở rộng tới X = 880.0u", "Kéo dài thời gian tiếp cận của quái tốc độ cao"],
            ["Bề rộng Hành lang Z", "Z ∈ [-260.0, +260.0]", "Z ∈ [-340.0, +340.0] (680u)", "Đủ không gian tách làm 2 cánh giao tranh độc lập"],
            ["Giới hạn Thả quân (Deploy)", "Tới X = 260.0u", "Vươn tới X = 440.0u", "Cho phép đánh chặn xa khỏi cổng thành"],
            ["Cổng Xuất kích & Pháo", "1 Cổng giữa (Z = 0)", "2 Cổng Bắc (Z=-120) & Nam (Z=+120)", "Tự chọn cổng gần điểm tập kết để không nghẽn cầu"],
            ["Đường Hành quân & Rừng", "1 trục chính", "2 đại lộ đá cuội + rừng chia giữa", "Undead đánh 2 gọng kìm ép phân bổ Miner & Tank"],
        ],
        [3.8, 3.6, 4.4, 5.0],
    )

    b.h1("4.3. Động học Xương khớp Phân cấp (Hierarchical Skeletal Kinematics — Beta 0.0.11)")
    b.p(
        "Trước Beta 0.0.11, hoạt ảnh chân tay của bộ binh thường dùng các khối chữ nhật đặt tâm ở giữa và xoay quanh trục cố định, gây ra lỗi khớp vai hoặc háng "
        "trượt lệch khỏi thân người khi vung kiếm mạnh. Bản cập nhật Beta 0.0.11 thực hiện cuộc đại phẫu đồ họa 3D trong Models.hpp và Renderer3D.hpp bằng việc "
        "xây dựng chuỗi biến đổi khớp gốc gần (proximal joint-origin bone chains): đùi -> đầu gối -> cổ chân (hip -> knee -> ankle) và vai -> khuỷu tay -> cổ tay "
        "(shoulder -> elbow -> wrist) sử dụng các đoạn xương thuôn đầu drawBoneSegment và drawEllipticalBone."
    )
    b.p(
        "Hàm computeBipedalPose đồng bộ chặt chẽ trạng thái UnitState::Move vào nhịp bước chân để triệt tiêu hoàn toàn hiện tượng 'lính đứng im tại chỗ nhưng chân vẫn chạy' "
        "(moonwalking), đồng thời triển khai 3 pha vung vũ khí tự nhiên (windup -> strike -> recovery) kết hợp xoắn thân trên và vung tay ngược chiều. Đối với Kỵ binh Hoàng gia "
        "và Kỵ sĩ Xác sống, hàm computeEquineGallopPose và drawEquineSkeletonRig tái lập chính xác nhịp phi nước đại 4 pha của loài ngựa: hai chân trước gập ngược tại cổ tay "
        "carpus, hai chân sau nối liền qua đùi -> khớp gối stifle -> khuỷu sau hock hướng tới trước -> khớp cổ chân fetlock -> móng guốc, đi kèm nhịp nhấp nhô ngực và cổ."
    )
    b.p(
        "Cùng đợt nâng cấp này, toàn bộ lỗi xoay sai trục +Z khiến ZombieTank, ZombieSprint, ZombieSniper, cầu vai OverlordBoss, 10 lính Support (drawSupportHumanoidRig) "
        "và 5 Calamity Mini-Boss bị đi ngang hoặc quay lưng được sửa đồng bộ về hướng chuẩn +X nhìn thẳng đối thủ."
    )

    b.h1("4.4. Ánh sáng 5 Nguồn Kiểu PBR, Điêu khắc Khuôn mặt & Thân Giáp Đúc (Lofted Torso)")
    b.p(
        "Renderer3D::setupLighting được nâng cấp từ 3 nguồn sáng cơ bản lên dàn ánh sáng 5 nguồn chuẩn điện ảnh (5-Light Atmospheric Rig): bổ sung thêm nguồn sáng "
        "ánh trời mát từ trên xuống (GL_LIGHT3 sky-fill) và nguồn ánh sáng hắt từ mặt đất ấm phía sau (GL_LIGHT4 ground rim light) bên cạnh ánh sáng mặt trời chính GL_LIGHT0, "
        "ánh sáng nền môi trường và ngọn đuốc tường thành. Nhờ ánh sáng viền rim light, đường nét giáp thép tối màu của Heavy Knight hay Zombie Tank nổi bật sắc nét "
        "khỏi nền bùn đất tối."
    )
    b.p(
        "Trên từng thực thể, thân giáp không còn là hình hộp vuông góc mà dùng lồng ngực thuôn về eo drawLoftedTorso; khuôn mặt người và xác sống (drawHumanFace / drawUndeadFace) "
        "có hốc mắt, sống mũi, gò má, xương hàm và răng nanh; đi kèm 7 bộ cấu hình phản xạ vật liệu hiệu chuẩn riêng biệt (setSkinMaterial, setBoneMaterial, setMetalMaterial, "
        "setGoldMaterial, setCrystalMaterial, setLeatherMaterial) tái hiện độ bóng chân thực của da, xương, thép, vàng và pha lê."
    )

    b.table(
        ["Thành phần Đồ họa 3D (Beta 0.0.11)", "Hàm Xử lý C++", "Chi tiết Kỹ thuật / Giải phẫu", "Khác biệt So với Trước"],
        [
            ["Xương khớp Tay/Chân Phân cấp", "computeBipedalPose / drawBoneSegment", "Gốc xoay tại khớp; 3 pha vung đòn đánh", "Không còn bung khớp vai/háng khi xoay góc lớn"],
            ["Phi Ngựa 4 Nhịp Chuẩn", "computeEquineGallopPose", "Cẳng trước gập carpus; chân sau gập hock+fetlock", "Chân ngựa không xuyên qua mặt đất hay cứng đơ"],
            ["Dàn Ánh sáng 5 Nguồn", "Renderer3D::setupLighting (GL_LIGHT0..4)", "Sun Key + Torch + Ambient + Sky Fill + Rim Light", "Tạo viền sáng nổi khối trên giáp tối màu"],
            ["Mặt & Thân Giáp Thuôn", "drawHumanFace / drawLoftedTorso", "Gò má, sống mũi, hàm; lồng ngực vát dần xuống eo", "Thay hình hộp chữ nhật đơn giản ở 0.1.0–0.3.0"],
            ["Chuẩn hóa Trục +X Toàn quân", "ModelDrawer (Support, Tank, Boss)", "Gắn toàn bộ hướng nhìn/khiên về +X đối diện địch", "Khắc phục lỗi ZombieTank/Support chạy nghiêng"],
        ],
        [4.0, 4.2, 4.8, 3.8],
    )

    b.h1("4.5. Trùm Cuối Act II Lich Vaelgor (Stage 2-10) & Vòng Cảnh báo Telegraph 3D")
    b.p(
        "Bản đồ Realm 2-X trước Beta 0.0.11 thiếu một màn kết Act II đúng tầm cỡ. Beta 0.4.0 lấp đầy khoảng trống đó bằng Trùm cuối Stage 2-10: Primordial Lich Lord Vaelgor "
        "(30.000 HP, 220 DMG, 110 Armor, biến thể bossVariant == 1 mang tạo hình băng giá lạnh lẽo). Vaelgor sở hữu bộ chiêu thức khắc chế đội hình dày: bắn cầu băng làm chậm "
        "2.0 giây, gọi thiên thạch băng rơi xuống đầu cụm xạ thủ và để lại các vùng nguy hiểm băng giá trên mặt đất, kèm thanh máu Boss chuyên biệt ở đỉnh HUD tự nhận diện "
        "Malakor (Act I) hoặc Vaelgor (Act II) và báo trạng thái miễn nhiễm pha."
    )
    b.p(
        "Quan trọng không kém, bài học về đòn nổ thiếu cảnh báo từ Beta 0.2.0 được giải quyết triệt để qua hệ thống Vòng Cảnh báo Mặt đất 3D (drawGroundTelegraphCircle và "
        "drawGroundTelegraphLane). Trước khi tung Nova bán kính 60u (trên Malakor & Vaelgor) hoặc thả thiên thạch từ Pha 3+, một vòng đỏ hoặc xanh băng phát sáng dâng dần trên mặt đất "
        "trong 1.6 giây (hoặc suốt 7s bất tử chuyển pha) để người chơi chủ động dùng lệnh RTS rút lính ra ngoài. Năm Tiểu Boss Endless Calamity cũng có thêm pha gồng chiêu "
        "wind-up 1.3s–1.45s vẽ rõ làn đường húc của Butcher hoặc vòng hút của Nether Colossus, đi kèm thanh HP [MINI-BOSS] trực tiếp trên đỉnh màn hình."
    )

    b.h1("4.6. Cơ chế Bao kiếm Hông Chiến thuật (Scabbard Draw/Sheath — Beta 0.0.12)")
    b.p(
        "Nhằm thổi hồn chiến trận sống động vào hành vi của từng cá thể quân lính, Beta 0.0.12 bổ sung cơ chế Bao kiếm hông động (ModelDrawer::drawHipScabbard) gắn lên "
        "Knight, HeavyKnight, MountedKnight, Assassin, Paladin và AegisKnight. Khi chiến trường đang sạch bóng xác sống trong pha chuẩn bị đầu màn hoặc quãng nghỉ giữa đợt, "
        "cờ shouldDrawWeapon giữ giá trị false và biến nội suy weaponDrawBlend = 0.0: vũ khí nằm gọn trong bao đeo bên hông."
    )
    b.p(
        "Khoảnh khắc con Undead đầu tiên bước vào sân, shouldDrawWeapon bật true và weaponDrawBlend chuyển mượt từ 0.0 sang 1.0: toàn bộ kỵ sĩ đồng loạt rút gươm/búa/giáo "
        "ra tay cầm sẵn sàng nghênh chiến, giữ thép trần suốt giao tranh và chỉ tra kiếm vào bao khi con thây ma cuối cùng gục xuống. Cơ chế trạng thái thị giác này tạo nên "
        "cảm xúc kỷ luật quân đội cực cao mà chi phí tính toán gần như bằng 0."
    )

    b.h1("4.7. Tái tạo Tượng 3D Nữ hoàng Huyền Vũ & Đại điển Bestiary Có Khóa [LOCK]")
    b.p(
        "Trong Beta 0.0.12, nhân vật phản diện Daoist Empress Xuan Yu trải qua đợt tái điêu khắc hình học 3D đầu tiên (drawZombieQueen): vương miện quạt vàng Đạo giáo có răng cưa "
        "kèm bùa hộ mệnh treo giữa chân mày, gương mặt thanh tú mắt hổ phách có hàng mi, tóc mái Hime vàng óng chảy dài, dây áo yếm đỏ-vàng đan chéo khoe phần eo thon, "
        "ba tà váy bùa chú thư pháp, dải lụa đỏ quấn xoắn quanh hai cánh tay đang kết ấn Prayer Mudra và dải khí huyết hình trăng khuyết vẽ bằng mặt cong GL_QUAD_STRIP."
    )
    b.p(
        "Song song với tạo hình mới, Bách khoa Toàn thư (TomeOfLore.hpp) được chuẩn hóa góc chiếu toàn thân (getModelFraming) bao phủ đủ 21 quân Bảo vệ và 16 Undead kèm hệ thống "
        "cuộn trang hai cột (handleMouseWheel + ^ UP / v DN). Đặc biệt, các quân lính chưa mở khóa trong chiến dịch không bị giấu mất hay hiện công khai toàn bộ truyền thuyết: "
        "chúng mang huy hiệu [LOCK] với bóng tối che mờ dưới ổ khóa 3D và hồ sơ mật [CLASSIFIED] ghi rõ màn chơi hoặc Minigame cần vượt qua để chiêu mộ."
    )

    b.h1("4.8. Sân khấu Cốt truyện 3D Động & Nâng cấp Thẻ Patch Notes / Menu Icons")
    b.p(
        "Beta 0.4.0 chấm dứt thời kỳ hộp thoại 2D khô khan bằng Sân khấu Cốt truyện Hội đồng Thành trì 3D (StoryDialogue.hpp): các nhân vật đứng thật bằng mô hình 3D trên bục đá "
        "có vòng sáng spotlight dưới chân người đang nói, thực hiện động tác giơ kiếm chào (SaluteSword), phất tay hạ lệnh (RaiseCommand) hoặc triệu hồi khí tức (CastQiAura). "
        "Hệ thống gõ chữ typewriter thông minh cho phép nhấn Space/Click lần 1 để hiện nốt cả câu và lần 2 để chuyển thoại hoặc bấm < PREV lùi lại xem hội thoại xuyên suốt "
        "từ Stage 1-1 tới 2-10."
    )
    b.p(
        "Trên giao diện ngoài trận, mỗi nút bấm của Menu chính (MainMenu.hpp) được vẽ thêm biểu tượng vector OpenGL riêng biệt (drawButtonIcon) và bảng Patch Notes hỗ trợ "
        "tự động xuống dòng gói gọn chữ (UIRenderer::wrapTextLines) có dải màu phân loại thẻ, đồng bộ số hiệu trên màn hình chính lên BETA 0.0.11/0.0.12."
    )

    b.table(
        ["Phân hệ Nâng cấp (Beta 0.0.11–0.0.12)", "Biểu hiện & Quy tắc Cốt lõi", "Tệp Nguồn Chính", "Giá trị Hệ thống"],
        [
            ["Hip Scabbard Holster Logic", "Rút thép khi có Undead sống; tra bao khi sạch sân", "Unit.hpp / Models.hpp", "Tăng tính kỷ luật quân sự và nhập vai"],
            ["Boss Telegraphs (60u / Lanes)", "Báo đỏ/lam trước 1.4s–1.6s khi nổ Nova/Thiên thạch", "Renderer3D.hpp / GameManager", "Giải quyết triệt để lỗi chết oan không TTR"],
            ["Lich Lord Vaelgor (Stage 2-10)", "30.000 HP, 220 DMG, 110 ARM, băng làm chậm 2s", "GameManager.hpp / Models.hpp", "Hoàn thiện cái kết chuẩn cho Realm 2-X"],
            ["TomeOfLore [LOCK] & Full-Body", "21 Defenders + 16 Undead + Framing tự động", "TomeOfLore.hpp", "Dẫn hướng người chơi mục tiêu mở khóa quân"],
            ["3D Council Story Stage", "Mô hình 3D nói chuyện có cử chỉ & < PREV", "StoryDialogue.hpp", "Nâng tầm kể chuyện thay cho khung chữ 2D"],
        ],
        [4.0, 5.2, 3.6, 4.0],
    )

    b.h1("4.9. Tác động Độ phức tạp Tính toán của Khớp xương 3D lên Stack OpenGL")
    b.p(
        "Từ góc độ tối ưu hóa phần cứng, việc đưa chuỗi khớp phân cấp hip->knee->ankle và shoulder->elbow->wrist lên toàn bộ nhân vật làm tăng số lượng cặp lệnh "
        "glPushMatrix() / glPopMatrix() và glRotatef() mỗi đơn vị từ ~6 lên ~18–24 cặp ma trận mỗi khung hình. Do OpenGL Fixed-Function Pipeline quản lý ngăn xếp ma trận "
        "ModelView giới hạn tối thiểu 32 tầng theo chuẩn OpenGL 1.1 (GL_MAX_MODELVIEW_STACK_DEPTH), thiết kế khớp trong Models.hpp cẩn trọng lồng tối đa 4–5 tầng tại bất kỳ "
        "nhánh chi nào (Thân -> Vai -> Khuỷu -> Cổ tay -> Vũ khí), giữ độ sâu ngăn xếp hoàn toàn an toàn trên mọi driver GPU."
    )
    b.p(
        "Tuy nhiên, với các đợt đông quân ở Act 2, chi phí CPU nhân ma trận 4x4 cho 20 bộ phận mỗi lính vẫn là yếu tố gây hao hụt khung hình nếu chưa kết hợp "
        "culling và Display List — vấn đề tiếp tục được mổ xẻ ở Beta 0.7.0 và giải quyết bằng s_unitBoxDL ở Beta 0.10.0."
    )

    b.h1("4.10B. Giải phẫu Bộ máy Chống Kẹt Hành quân (De-Stuck Engine 0.7s) & Hai Cổng Act II")
    b.p(
        "Phiên bản Beta 0.4.0 mở đầu bằng việc xử lý dứt điểm lỗi Unit March Deadlock được phát hiện ở cuối Beta 0.3.0. Thay vì chỉ kiểm tra khoảng cách tới đích, "
        "hàm cập nhật di chuyển trong GameManager.hpp bổ sung bộ đếm thời gian marchStuckTimer: nếu một đơn vị đang hành quân nhưng độ dịch chuyển thực tế deltaPos < ngưỡng "
        "trong liên tiếp 0.7 giây (thường do kẹt vai với đồng minh ở cửa hẹp), hệ thống kích hoạt bước tránh ngang hoặc cho phép dừng tại bán kính hội tụ 22.0u (tăng từ 4.0u)."
    )
    b.table(
        ["Tham số Chống Kẹt & Định tuyến", "Giá trị Cũ (Beta 0.3.0)", "Giá trị Mới (Beta 0.4.0)", "Tác dụng Lên Đội hình"],
        [
            ["marchStuckTimer Trigger", "Không có (đứng kẹt vô hạn)", "0.70 giây kiểm tra chuyển vị", "Tự tách hàng hoặc mở rộng góc tiếp cận tức thì"],
            ["Group Arrival Tolerance", "4.0 tọa độ (rất hẹp)", "22.0 tọa độ (bán kính tiểu đội)", "Quân đến vùng lệnh tự ổn định, không chen tâm"],
            ["Proximity Combat Aggro Break", "Mù địch khi đang chạy march", "65.0 tọa độ quanh thân", "Phát hiện SkeletonArcher bắn rỉa để lao vào đánh"],
            ["Squad Dispersion Spacing", "16.0 tọa độ", "26.0 tọa độ giữa các lính", "Giảm va chạm thân hình học, dàn hàng ngang đẹp"],
            ["Act II Gatehouses (Z)", "1 Cổng trung tâm hẹp", "Cổng Bắc Z=-120 & Cổng Nam Z=+120", "Phân đôi luồng quân, triệt tiêu tắc nghẽn Stage 2-1"],
        ],
        [4.0, 3.4, 4.0, 5.4],
    )

    b.h1("4.10C. Động học Khớp xương Phân cấp Người (computeBipedalPose) & Chuẩn Hướng +X")
    b.p(
        "Bước nhảy vọt thẩm mỹ lớn nhất của Beta 0.4.0 là sự thay thế hoàn toàn các chi thể xoay quanh tâm hộp bằng ma trận biến đổi phân cấp (Hierarchical Forward Kinematics) "
        "trong Models.hpp. Mọi nhân vật hai chân đều chia trục xoay từ gốc xương chậu (Pelvis) đi xuống đùi -> khớp gối (Knee) -> ống chân -> bàn chân, và từ xoay thân trên "
        "(Torso Twist) đi qua khớp vai (Shoulder) -> khớp khuỷu (Elbow) -> cổ tay -> vũ khí."
    )
    b.code_block(
        "Chuỗi Biến đổi Khớp Cánh tay & Chống Trượt Chân (Models.hpp)",
        [
            "// 1. Thống nhất hướng nhìn chuẩn +X cho toàn bộ Defender, Undead & Boss:",
            "// 2. Ba pha vung vũ khí (computeBipedalPose): Wind-up (-75 deg) -> Strike (+85 deg) -> Follow-through",
            "glPushMatrix();",
            "  glTranslatef(shoulderX, shoulderY, shoulderZ);",
            "  glRotatef(armPitchDeg, 0.0f, 0.0f, 1.0f);   // Xoay khớp vai đúng tại đầu trên bả vai",
            "  drawArmSegment(upperArmLen);",
            "  glTranslatef(0.0f, -upperArmLen, 0.0f);    // Tịnh tiến xuống khuỷu tay",
            "  glRotatef(elbowFlexDeg, 0.0f, 0.0f, 1.0f);  // Gập khuỷu tự nhiên khi giơ kiếm/cung",
            "  drawForearmAndWeapon();",
            "glPopMatrix();",
        ],
    )
    b.p(
        "Đồng thời, trạng thái đứng yên (Idle) được tách khỏi vòng lặp sin chạy bộ: khi vận tốc di chuyển thực tế bằng 0, hai chân hạ chắc xuống mặt đất Y = 0 với biên độ "
        "nhịp thở ngực nhẹ, xóa bỏ hoàn toàn hiện tượng 'trượt chân moonwalk tại chỗ' của các bản beta đầu tiên."
    )

    b.h1("4.10D. Cơ sinh học Phi nước đại 4 Nhịp Ngựa Chiến (computeEquineGallopPose)")
    b.p(
        "Đối với kỵ binh Hoàng gia (MountedKnight) và Kỵ binh Xác sống (SkeletonCavalry), Models.hpp xây dựng hàm chuyên biệt computeEquineGallopPose mô phỏng chính xác "
        "bước phi bốn nhịp bất đối xứng (4-Beat Transverse Gallop). Hai chân trước và hai chân sau có độ lệch pha riêng biệt thay vì đong đưa đồng bộ như ngựa gỗ:"
    )
    b.bullet(
        "Giải phẫu Khớp Chân Trước (Carpus)",
        "Khi nhấc vó lên cao, khớp cổ chân trước (carpus) gập ngược ra sau tới khoảng -70° rồi duỗi thẳng tắp ngay khoảnh khắc sắp tiếp đất chịu lực.",
    )
    b.bullet(
        "Giải phẫu Khớp Chân Sau (Hock)",
        "Cấu trúc khúc gập sau của ngựa (hock) giữ góc nhọn hướng về phía đuôi (-X), tạo lực đạp bẩy toàn bộ thân ngựa và kỵ sĩ chồm lên về phía trước.",
    )
    b.bullet(
        "Nhún Yên & Phấp phới Áo choàng",
        "Trục Y của yên ngựa dao động nhịp nhàng đồng pha với lực đẩy chân sau, kéo theo chuyển động lượn sóng của cờ đuôi nheo trên ngọn giáo Jousting Lance.",
    )

    b.h1("4.10E. Hệ thống 5 Nguồn Sáng Khí quyển & Tạo hình Khối Hữu cơ Lofted")
    b.p(
        "Renderer3D.hpp mở rộng số nguồn sáng OpenGL từ chiếu sáng đơn điệu lên 5 kênh phối hợp: ánh sáng mặt trời chính ấm (GL_LIGHT0), hai ngọn đuốc lập lòe tại cổng thành "
        "(GL_LIGHT1/GL_LIGHT2), ánh sáng trời lạnh từ trên xuống làm mềm vùng tối (GL_LIGHT3 - Cool Sky Fill) và nguồn sáng hắt viền từ mặt đất hậu cảnh (GL_LIGHT4 - Ground Rim). "
        "Kết hợp với các hàm drawLoftedTorso, drawHumanFace và drawUndeadFace, khối thân nhân vật không còn là hình hộp chữ nhật góc cạnh mà có độ thắt eo và vai vạm vỡ."
    )

    b.h1("4.10F. Phân tích Boss Stage 2-10: Primordial Lich Lord Vaelgor & Cơ chế Telegraph 3D")
    b.p(
        "Khép lại Act II (Shadow Realm), người chơi đối mặt Trùm cuối Primordial Lich Lord Vaelgor sở hữu 30.000 HP, chuỗi đạn cầu băng tầm xa làm chậm tốc độ đánh/chạy và "
        "các vũng băng giá (glacial pools) đóng băng mặt đất dưới chân bộ binh. Để giữ tính công bằng khi Boss sở hữu các đòn diện rộng sát thương lớn, Beta 0.0.11 chuẩn hóa "
        "hai loại hình họa cảnh báo trực tiếp lên mặt đất: drawGroundTelegraphCircle (vòng tròn đỏ cảnh báo Nova 60u / Thiên thạch 38u) và drawGroundTelegraphLane (làn chữ nhật "
        "cho cú lao húc của Abyssal Butcher với thời gian gồng 1.3–1.45 giây)."
    )

    b.h1("4.10G. Cơ chế Rút/Tra Kiếm Bao Hông (Hip Scabbard) & Đại tu Trình diễn Sách/Cốt truyện")
    b.p(
        "Chi tiết 'game-feel' tinh tế của Beta 0.0.12 thể hiện ở biến weaponDrawBlend trên 6 lớp chiến binh cầm kiếm: khi chiến trường sạch bóng Undead, thanh kiếm nằm gọn "
        "trong bao đeo chéo bên hông (drawHipScabbard); ngay khi radar 3D phát hiện kẻ thù xuất hiện hoặc lính bước vào tư thế chiến đấu, nhân vật vươn tay rút kiếm khỏi bao "
        "mượt mà. Song song đó, TomeOfLore bổ sung khóa [CLASSIFIED] cho đơn vị chưa mở, bảng Patch Notes trang bị UIRenderer::wrapTextLines chống tràn lề, và StoryDialogue.hpp "
        "thay thế hội thoại tĩnh bằng sân khấu Hội đồng 3D có các tướng đứng đối thoại trực tiếp."
    )

    b.h1("4.10H. Phân tích Toán học Hệ Tọa độ Phân cấp (Parent-Child Matrix Stack & Pivot Accuracy)")
    b.p(
        "Điểm sai lầm phổ biến nhất khi mới lập trình nhân vật 3D bằng OpenGL Fixed-Function là đặt glRotatef ngay trước khi vẽ hình hộp có tâm tại (0, 0, 0), "
        "khiến cánh tay hay cẳng chân quay quanh điểm giữa khúc xương thay vì xoay quanh khớp nối vai hoặc hông. Beta 0.4.0 tái cấu trúc toàn diện toàn bộ hơn 40 lớp quân "
        "trong Models.hpp theo nguyên tắc 'Translate to Pivot -> Rotate Joint -> Translate Half-Length -> Draw Geometry'."
    )
    b.table(
        ["Phân khúc Cơ thể", "Gốc Tọa độ Xoay (Joint Origin)", "Biên độ Dao động Chuẩn", "Lỗi Kinh điển Đã Khắc phục"],
        [
            ["Chân Trên (Thigh)", "Mặt ngoài hông Pelvis (Y = hipY)", "Đi bộ: ±35°; Đứng Idle: 0°", "Xóa lỗi xoay trượt chân tại chỗ (moonwalk)"],
            ["Cẳng Chân (Shin + Knee)", "Đầu dưới xương đùi (0, -thighLen, 0)", "Gập gối Knee = 0° .. +55° hướng sau", "Tạo dáng nhấc gót bước dẻo khi hành quân"],
            ["Cánh Tay Vũ khí (Weapon Arm)", "Khớp vai Shoulder (Y = shoulderY)", "Vung Wind-up -75° -> Chém +85°", "Đồng bộ điểm chạm vũ khí đúng khung hình gây Damage"],
            ["Cổ & Đầu (Neck / Head)", "Đỉnh vai & Xoay lệch thân ±12°", "Gật đầu nhẹ khi thở hoặc nhìn mục tiêu", "Loại bỏ vẻ cứng đơ như tượng gỗ của bản 0.1–0.3"],
        ],
        [3.6, 4.4, 4.0, 4.8],
    )

    b.h1("4.10I. Chi tiết Kịch bản Chiến đấu 5 Pha của Lich Lord Vaelgor (Stage 2-10) & Bộ Chiêu Boss")
    b.p(
        "Stage 2-10 Primordial Lich Lord Vaelgor (30.000 HP) mở rộng nguyên tắc thiết kế Boss có phản xạ (Skill-Check Boss) được khởi xướng từ Overlord Malakor ở 1-10. "
        "Thay vì sát thương đánh tay đơn thuần, Vaelgor sở hữu bộ chiêu kết hợp khống chế diện rộng và trừng phạt đứng tụm một chỗ:"
    )
    b.bullet(
        "Hồ Băng Giá Vùng Đứng (Glacial Frost Pools)",
        "Cứ sau mỗi chu kỳ, Vaelgor thả vũng băng màu xanh lam tỏa sương làm chậm tốc độ di chuyển và tốc độ vung kiếm của toàn bộ quân bộ binh đứng bên trên.",
    )
    b.bullet(
        "Vòng Cảnh báo Nova 60u & Vòng Thiên thạch 38u",
        "Đồ họa mặt đất vẽ vòng tròn đỏ rực bán kính 60 tọa độ từ 7 giây trước khi Nova phát nổ hoặc vòng 38u trong 1.6 giây cho mỗi quả thiên thạch hắc ám — cho người chơi cơ hội dùng RTS Marquee kéo quân thoát hiểm.",
    )
    b.bullet(
        "Cảnh báo Làn Lao Húc của Abyssal Butcher (1.3–1.45s)",
        "Không chỉ hai Đại Boss, các Calamity Mini-Boss cũng được trang bị drawGroundTelegraphLane tô sáng chữ nhật hướng lao tới trong 1.3–1.45 giây, biến chiến trận trở nên công bằng và đòi hỏi kỹ năng vi mô RTS cao.",
    )

    b.h1("4.10J. Mở rộng Chiến trường Act II (880x680) & Phân tích Chiến thuật Hai Cổng Bắc/Nam")
    b.p(
        "Song song với De-Stuck Timer 0.7s, Act II nâng kích thước bản đồ lên 880x680 và đục hai lối cổng thành song song tại Z = -120 (North Gatehouse) và Z = +120 (South Gatehouse), "
        "mỗi cổng được trang bị ụ pháo đồng (bronze artillery cannon) độc lập và ngăn cách ở trung tâm bởi một dải rừng cây rậm rạp. Để ngăn quân thả ra đi vòng vèo sai hướng, "
        "logic tập kết áp dụng hàm chọn cổng gần nhất (Rally-Nearest Gate): quân thả ở nửa trên tự hành quân qua Cổng Bắc, quân thả ở nửa dưới tự tiến qua Cổng Nam."
    )
    b.code_block(
        "Logic Chọn Cổng Hành quân Bắc/Nam & Đếm Kiểm tra Kẹt 0.7s (GameManager.hpp)",
        [
            "float targetGateZ = (spawnPos.z < 0.0f) ? -120.0f : +120.0f;",
            "// Giám sát chuyển vị thực tế mỗi 0.7 giây chống Unit March Deadlock:",
            "float movedSq = distSq(u->pos, u->lastCheckPos);",
            "if (movedSq < 0.25f && u->state == UnitState::Marching) {",
            "    u->marchStuckTimer += dt;",
            "    if (u->marchStuckTimer >= 0.70f) { applySidestepOrAggroBreak(u); u->marchStuckTimer = 0.0f; }",
            "} else { u->marchStuckTimer = 0.0f; u->lastCheckPos = u->pos; }",
        ],
    )

    b.h1("4.10K. Đặc tả Sân khấu Cốt truyện 3D (StoryDialogue.hpp) & Hệ thống Thẻ Khóa Codex")
    b.p(
        "Cuộc cải tổ trình diễn trong Beta 0.0.12 nâng StoryDialogue.hpp từ một bảng chữ 2D phẳng phiu lên thành một Sân khấu Hội đồng 3D đầy đủ, nơi hai hoặc ba nhân vật "
        "hiệp sĩ, pháp sư hoặc Nữ hoàng Huyền Vũ đứng trực tiếp trên bục đá pháo đài phát biểu thoại có diễn hoạt cử chỉ đầu và tay. Đồng thời, TomeOfLore.hpp giải quyết triệt để "
        "nỗi bất mãn của người chơi khi mở sách Bách khoa Toàn thư: toàn bộ khung camera 3D được tinh chỉnh theo từng loại đơn vị (từ người lính nhỏ tới ngựa cao hay Boss khổng lồ) "
        "để nhìn rõ từ đỉnh mũ tới đế giày mà không bị chém cụt phần đầu."
    )
    b.p(
        "Ngoài ra, những đơn vị chưa được người chơi mở khóa trong bản save được bảo vệ bởi ổ khóa sắt [LOCK] nổi bật ngay trên bóng mờ (dark silhouette) kèm nhãn [CLASSIFIED] "
        "và dòng gợi ý rõ ràng cách mở khóa theo màn Campaign hoặc Minigame — khuyến khích tinh thần sưu tầm toàn bộ bách khoa thư."
    )

    b.h1("4.10L. Đo lường Chi phí Đồ họa & Ma trận Tiến hóa Giá trị Của Beta 0.4.0")
    b.table(
        ["Hạng mục Kiểm chứng Beta 0.4.0", "Chỉ số Định lượng Đo đạc", "Lợi ích Cho Chuỗi Phiên bản Sau"],
        [
            ["Độ sâu Ngăn xếp Ma trận Khớp", "4–5 tầng lồng nhau / chi (< 32 limit GL)", "Nền tảng để lắp thêm 120 Skin Vũ khí có Aura ở Beta 0.6.0"],
            ["Hệ thống Nguồn sáng Khí quyển", "5 Đèn đồng thời (Key + 2 Torches + Sky + Rim)", "Làm nổi bật phục trang lụa Huyền Vũ & giáp thép Hiệp sĩ"],
            ["Tỷ lệ Giảm Kẹt Quân 2-1", "Giảm từ thường xuyên -> < 2% nhờ De-Stuck 0.7s", "Cho phép tăng lên 100 màn & 84 waves Act IV mà không tắc cầu"],
            ["Đóng gói Dữ liệu Cốt truyện & Patch", "wrapTextLines() tự ngắt dòng + Sân khấu 3D", "Tiền đề trực tiếp cho Cutscene 2.39:1 và Lip-sync 0.6/0.7"],
        ],
        [4.4, 4.4, 8.0],
    )

    b.h1("4.10. Bảng Tổng hợp Tiến hóa Từ Beta 0.3.0 lên Beta 0.4.0")
    b.table(
        ["Tiêu chí Kiểm định", "Beta 0.3.0 (Trước đó)", "Beta 0.4.0 (Hợp nhất 0.0.10–0.0.12)", "Bước tiến Kỹ thuật"],
        [
            ["Chống kẹt Hành quân", "Dễ kẹt deadlock tại cổng hẹp", "marchStuckTimer 0.7s + 22u arrival + 65u aggro", "Triệt tiêu kẹt lính đứng dậm chân tại chỗ"],
            ["Bản đồ & Cổng Act 2", "1 cổng; sân 660x520", "880x680; 2 Cổng Bắc/Nam (Z=±120) + pháo riêng", "Phân tách chiến trường hai cánh rõ nét"],
            ["Chuyển động Nhân vật/Ngựa", "Xoay tâm thân thô; chân đứng chạy", "Khớp phân cấp + Phi ngựa 4 nhịp + +X Facing", "Tự nhiên hóa 100% tư thế đi, đứng, đánh"],
            ["Hệ thống Boss & Phản xạ", "Thiếu Boss 2-10; thiếu vòng báo", "Lich Vaelgor 2-10 + Telegraph 60u & 1.4s wind-up", "Cân bằng giữa sát thương cao và kỹ năng né"],
            ["Diễn hoạt Câu chuyện & Codex", "Hộp thoại 2D + Danh sách thô", "Sân khấu 3D Story + Open Book [LOCK] + Bao kiếm", "Đưa trình diễn lên chuẩn game 3D hoàn chỉnh"],
        ],
        [3.6, 3.8, 5.2, 4.2],
    )

    b.h1("4.11. Ma trận Rủi ro FMEA & Khiếm khuyết Còn Tồn đọng (Beta 0.4.0)")
    b.table(
        ["ID FMEA", "Chế độ Sai lỗi Còn lại", "Nguyên nhân Kỹ thuật", "RPN", "Phiên bản Vá Lỗi"],
        [
            ["FMEA-4.01", "Khiên lính quay ngược mặt vào ngực; mũi cung lệch", "Ma trận xoay cánh tay trái và trục Z mũi cung đảo dấu", "192 (Cao)", "Beta 0.5.0 (0.0.13 Gear Orientation Rebuild)"],
            ["FMEA-4.02", "Chưa có thanh trượt chỉnh âm lượng BGM/SFX & độ phân giải", "Hàm Audio và WndProc chưa có Settings Modal", "175 (TB)", "Beta 0.5.0 (0.0.13 Audio Mixer & 5 Presets)"],
            ["FMEA-4.03", "Tóc Huyền Vũ ở 0.0.12 vẫn làm từ dải thanh rời hơi cứng", "Chưa dùng mặt cong liên tục GL_QUAD_STRIP hai lớp", "140 (TB)", "Beta 0.5.0 (0.0.13 Silk Hair Canopy)"],
            ["FMEA-4.04", "Lính box-select RTS hay tự bỏ lệnh quay lại đuổi quái gần", "Chưa phân tách cờ hasCommandOrder / hasPlayerHoldPos", "180 (TB)", "Beta 0.5.0 (0.0.14 Strict RTS Obedience)"],
            ["FMEA-4.05", "Hiệu suất 3D tụt khi số quân > 150 ở bản đồ 880x680", "24 cặp Push/Pop mỗi lính chưa dùng Display List hộp", "210 (Cao)", "Beta 0.10.0 (s_unitBoxDL + Frustum Culling)"],
        ],
        [2.0, 4.6, 4.6, 1.8, 3.8],
    )

    b.h1("4.12. Bộ Ca Kiểm thử Hồi quy & Xác minh Chức năng (QA Matrix — 12 Test Cases)")
    b.table(
        ["Mã QA", "Hạng mục Kiểm thử", "Kịch bản Thực thi", "Kết quả Kiểm chứng Bắt buộc"],
        [
            ["QA-4.01", "De-Stuck 0.7s & Aggro Break", "Thả 12 Knight vào góc hẹp gặp ZombieArcher ở 60u", "Không đứng dậm chân quá 0.7s; tự ngắt march đánh địch"],
            ["QA-4.02", "Act 2 Dual Gate Spawning", "Mở Stage 2-1, thả Knight ở Z = -100 và Z = +100", "Cánh Bắc ra từ Cổng Z=-120; cánh Nam ra từ Cổng Z=+120"],
            ["QA-4.03", "Skeletal Joints & No Moonwalk", "Cho 5 Knight đứng Idle và tấn công ZombieStandard", "Khi Idle chân đứng yên tiếp đất; vung kiếm đủ 3 pha khớp"],
            ["QA-4.04", "4-Beat Equine Gallop", "Cho MountedKnight chạy ngang màn hình từ X=0 -> 500", "4 chân ngựa phi theo pha; khớp hock sau gập đúng giải phẫu"],
            ["QA-4.05", "5-Light Rim Illumination", "Quan sát HeavyKnight giáp tối dưới nguồn GL_LIGHT4", "Viền giáp và cầu vai hiện ánh phản xạ sắc cạnh"],
            ["QA-4.06", "Stage 2-10 Lich Vaelgor", "Chơi Stage 2-10 chạm mặt Boss cuối Act II", "Vaelgor 30.000 HP xuất hiện với đạn băng & hồ băng làm chậm"],
            ["QA-4.07", "Telegraph Circle 60u", "Đưa quân đứng sát Malakor/Vaelgor lúc chuyển Pha", "Vòng cảnh báo mặt đất dâng sáng trong 7s trước khi nổ Nova"],
            ["QA-4.08", "Hip Scabbard Draw/Sheath", "Quan sát Knight trước wave 1 và sau khi diệt hết wave", "Khi hết quái tra kiếm vào bao hông; có quái lập tức rút kiếm"],
            ["QA-4.09", "Codex Locked Dossiers", "Mở TomeOfLore kiểm tra 1 đơn vị chưa mở khóa", "Hiển thị ổ khóa [LOCK], bóng tối và hướng dẫn mở màn"],
            ["QA-4.10", "3D Story Dialogue & Wrap Text", "Mở Stage 1-1 tới 2-10 và bảng Patch Notes Menu", "Nhân vật 3D đứng trên bục nói chuyện; chữ Patch Notes tự xuống dòng"],
        ],
        [2.0, 3.8, 5.2, 5.8],
    )

    b.h1("4.12B. Kiến trúc Chuyển Động Hữu Cơ & Phân tích Sai số Quaternion vs Euler Trong OpenGL 1.x")
    b.p(
        "Trong hệ thống khớp xương phân cấp của Beta 0.4.0 (computeBipedalPose và computeEquineGallopPose), toàn bộ phép xoay tại vai, khuỷu, hông, gối và cổ tay thực hiện "
        "qua chuỗi lệnh glRotatef(angleDeg, ax, ay, az) theo quy ước góc Euler tuần tự Y -> Z -> X. Để tránh hiện tượng khóa khớp vạn năng (Gimbal Lock) đối với các pha vung kiếm "
        "biên độ lớn từ -75° tới +85°, các hàm dựng hình trong Models.hpp cẩn trọng cô lập từng trục xoay cục bộ theo thứ tự giải phẫu: trục xoay thân trên Yaw (trục Y) luôn đặt "
        "ở tầng cha ngoài cùng trước khi phân nhánh xuống vai (Shoulder Pitch quanh trục Z và Abduction quanh trục X), bảo đảm cánh tay luôn vung chuẩn về phía trước (+X)."
    )
    b.table(
        ["Nhóm Khớp Phân cấp", "Thứ tự Áp dụng glRotatef", "Giới hạn An toàn Chống Xoắn Chi", "Đồng bộ Hành vi Trong GameManager"],
        [
            ["Thân -> Vai -> Khuỷu -> Vũ khí", "Torso Y -> Shoulder Z/X -> Elbow Z -> Wrist", "Elbow giới hạn [0°, 115°] không gập ngược", "Điểm va chạm (hitMoment) khớp đúng giữa pha Strike +85°"],
            ["Hông -> Đùi -> Gối -> Giày", "Pelvis -> Hip Z -> Knee Z (dương gập sau)", "Biên độ phụ thuộc tốc độ thực (Idle = 0°)", "Chân tiếp đất tuyệt đối Y=0 khi đơn vị đứng canh giữ chốt"],
            ["Đầu -> Cổ & Bao Kiếm Hông", "Neck Y/X (nhìn mục tiêu) | Scabbard -35°", "weaponDrawBlend nội suy mượt 0.0 -> 1.0", "Tự động rút kiếm khi thấy Undead & tra vào bao khi sạch sân"],
            ["4 Chân Ngựa Chiến (Equine)", "Fore: Shoulder->Carpus | Hind: Hip->Hock", "Pha 4 nhịp: FL -> FR -> HL -> HR lệch pha", "Tạo nhịp phi chồm mạnh mẽ đặc trưng của MountedKnight"],
        ],
        [4.0, 4.4, 4.2, 4.2],
    )

    b.h1("4.12C. Đánh giá Chi tiết Hệ thống Sát thương Cảnh báo (Telegraphed Combat) Trong Beta 0.4.0")
    b.p(
        "Việc tích hợp drawGroundTelegraphCircle và drawGroundTelegraphLane đánh dấu sự chuyển mình về triết lý thiết kế Boss của HvU: chuyển từ 'kiểm tra chỉ số thuần túy' "
        "(stat-check) sang 'kiểm tra kỹ năng phản xạ và điều quân' (skill-check). Trước khi có vòng tròn cảnh báo 60u hay làn chữ nhật 1.3–1.45s, người chơi gần như bất lực "
        "nhìn hàng HeavyKnight bốc hơi mà không rõ nguyên nhân."
    )
    b.p(
        "Khi mặt đất bật sáng đường viền đỏ rực kèm vạch đếm tiến độ gồng chiêu từ tâm ra ngoài rìa (progress ring), người chơi có khoảng thời gian vàng từ 1.3 giây (với Abyssal Butcher) "
        "tới 7.0 giây (với Phase Nova của Malakor/Vaelgor) để kéo hộp Marquee lựa chọn các lớp máu giấy như Archer, Pyromancer hay Priest chạy tạt sang một bên rồi lập tức "
        "phản công ngay sau khi dư chấn vụ nổ dứt."
    )

    b.h1("4.12D. Kiểm chứng Thiết kế Hai Cổng Chiến Trường Act II & Tác động Lên Kịch bản Stage 2-1..2-10")
    b.p(
        "Bản đồ mở rộng 880x680 của Act II (Shadow Realm) không chỉ là phép nhân kích thước tọa độ thuần túy. Sự hiện diện của dải rừng rậm chia đôi trung lộ cùng hai Cổng Bắc "
        "(Z = -120) và Cổng Nam (Z = +120) tạo ra bài toán phân bổ nguồn lực kinh điển trong thể loại RTS: nếu dồn 100% quân phòng ngự ở Cổng Bắc, cánh quân Undead ở Cổng Nam "
        "sẽ tự do tiến thẳng vào áp sát tường thành Tây; ngược lại, chia đều quá mỏng ở cả hai cửa sẽ không đủ DPS xuyên giáp để chặn các đợt Armored Undead hay Juggernaut."
    )
    b.bullet(
        "Vai trò của Pháo đồng Hai Cổng (Dual Bronze Artillery)",
        "Hai khẩu đại bác đặt tại tháp cổng Bắc và Nam cho phép người chơi bắn hỗ trợ chéo cánh, câu kéo thời gian chờ lực lượng Kỵ binh MountedKnight từ cánh bên kia chạy qua lối rừng ứng cứu.",
    )
    b.bullet(
        "Nâng cao Vai trò Chiến lược của SkyRider từ Beta 0.2.0",
        "Đội hình không chiến Y = 24u trở thành lực lượng phản ứng nhanh (Quick Reaction Force) hữu hiệu nhất tại Act II vì có thể bay thẳng qua dải cây trung tâm nối liền Z = -120 sang Z = +120 mà không phải đi vòng.",
    )

    b.h1("4.12E. Chuẩn hóa Kể Chuyện 3D Trong StoryDialogue.hpp & Bản Đồ Kiến thức TomeOfLore.hpp")
    b.p(
        "Thay vì để người chơi đọc những đoạn văn bản vô hồn, Beta 0.4.0 dựng Sân khấu Hội đồng Hoàng gia ngay trong không gian OpenGL 3D: các nhân vật chính diện như Hoàng đế, "
        "Tướng Hiệp sĩ và Pháp sư Hoàng gia đứng trực diện trên sàn đá có ánh sáng hắt từ đuốc, thực hiện động tác vung tay chỉ trỏ khi đến lượt thoại của mình. "
        "Trong TomeOfLore, việc bổ sung camera framing riêng cho từng thực thể giúp ngựa chiến không bị mất đuôi và rồng/titan không bị cắt mất phần đầu khỏi trang sách."
    )

    b.h1("4.12F. Tổng hợp Bộ Chi tiết Hiệu chuẩn Hệ số Cân bằng Pháo đài Beta 0.4.0")
    b.table(
        ["Thành phần Cốt lõi 0.4.0", "Chỉ số Tham chiếu Thực thi", "Mục tiêu Kỹ thuật Đã Chứng minh"],
        [
            ["Phạm vi Sân Act II", "880 x 680 tọa độ; Cổng Z = -120 / +120", "Triệt tiêu kẹt nút cổ chai ở Stage 2-1 Awakening Swarm"],
            ["Bộ Đếm Kẹt De-Stuck", "marchStuckTimer = 0.70s; Arrival 22u; Aggro 65u", "Đảm bảo lính luôn tách đàn và áp sát SkeletonArcher"],
            ["Vaelgor (Stage 2-10)", "30.000 HP + Frost Bolts + Glacial Pools", "Định chuẩn Trùm cuối Act II với cơ chế né vùng băng"],
            ["Độ sâu Khớp Xương & Đèn", "4–5 Tầng ModelView; 5 Đèn OpenGL PBR giả lập", "Tạo dáng nhân vật sống động, sẵn sàng cho Skin/Cutscene"],
        ],
        [4.2, 5.0, 7.6],
    )

    b.h1("4.12G. Phân tích Đổ bóng & Vật liệu PBR Giả lập Dưới 5 Nguồn Sáng (GL_LIGHT0..4)")
    b.p(
        "Trước khi áp dụng nguồn sáng phụ (Fill & Rim Lights) ở Beta 0.4.0, mặt sau và phần dưới mũ trụ giáp sắt của HeavyKnight thường bị chìm thành một khối đen đặc "
        "do nguồn sáng hướng đơn điệu không có phản xạ môi trường. Hệ thống 5 kênh đèn trong Renderer3D.hpp mô phỏng trực quan cơ chế chiếu sáng 3 điểm (Three-Point Lighting) "
        "cộng hai ngọn đuốc thành trì: GL_LIGHT0 ấm đóng vai Key Light, GL_LIGHT3 màu xanh trời lạnh đóng vai Cool Sky Fill lấp đầy vùng tối sâu dưới gầm chiến mã, "
        "và GL_LIGHT4 chiếu hắt ngược từ hậu cảnh làm rực viền vai kim loại giúp quân lính nổi bật rõ trên nền bùn xám."
    )
    b.code_block(
        "Thiết lập Ngăn xếp Ánh sáng 5 Kênh & Vật liệu Specular Trong Renderer3D.hpp",
        [
            "glEnable(GL_LIGHTING);",
            "glEnable(GL_LIGHT0); // Sun Key (0.96, 0.90, 0.82) chiếu chếch từ Tây-Nam",
            "glEnable(GL_LIGHT1); glEnable(GL_LIGHT2); // Hai đuốc cổng thành lập lòe theo sin(time)",
            "glEnable(GL_LIGHT3); // Cool Sky Fill ánh xanh dương dịu cho vùng bóng đổ",
            "glEnable(GL_LIGHT4); // Ground Rim / Bounce Light tách đường viền áo giáp",
        ],
    )

    b.h1("4.12H. Giải phẫu Cơ chế Hồi Ứng Vũ khí Theo Radar Chiến trường (weaponDrawBlend)")
    b.p(
        "Chi tiết đồ họa tuy nhỏ nhưng góp phần lớn vào cảm giác nhập vai là biến trạng thái weaponDrawBlend thuộc lớp Unit. Khi người chơi thả Knight hoặc Paladin ở đầu trận "
        "hoặc sau khi quét sạch một đợt quái và chưa tới wave tiếp theo, tất cả 6 lớp kiếm sĩ đều thực hiện động tác đưa tay tra thanh trường kiếm vào bao đeo hông trái "
        "(drawHipScabbard). Ngay khoảnh khắc đợt Undead mới đặt chân vào sân, weaponDrawBlend nội suy tuyến tính từ 0.0 -> 1.0 trong chưa đầy 0.35 giây, biến hóa đồng loạt "
        "hàng chục chiến binh cùng lúc rút gươm sáng loáng hướng về phía Đông."
    )

    b.h1("4.12I. Khảo sát Chuẩn Ngắt Dòng UIRenderer::wrapTextLines & Tính Mở Rộng Của Patch Notes")
    b.p(
        "Để phục vụ hệ thống cốt truyện 3D dài hơn cũng như nhật ký cập nhật ngày càng phong phú từ 0.0.10–0.0.12 trở đi, hàm UIRenderer::wrapTextLines giải quyết dứt điểm "
        "tình trạng chuỗi văn bản bị tràn ra ngoài khung hộp thoại hoặc bảng Patch Notes. Thuật toán duyệt từng từ phân cách bằng khoảng trắng, cộng dồn chiều rộng pixel đo được "
        "từ getStringWidth() và tự động ngắt xuống dòng mới ngay khi vượt quá maxBoxWidth — đảm bảo tính thẩm mỹ sách báo trên mọi cửa sổ bất kể độ phân giải màn hình."
    )
    b.table(
        ["Thành phần Cải tiến UX/Diễn xuất (0.4.0)", "Tệp Nguồn Xử lý", "Lợi ích Trực tiếp Cho Người chơi"],
        [
            ["Hip Scabbard (weaponDrawBlend)", "Unit.hpp / Models.hpp", "Tạo nhịp thở nghỉ ngơi vs sẵn sàng chiến đấu cực kỳ sinh động"],
            ["3D Council Story Stage", "StoryDialogue.hpp", "Loại bỏ bảng chữ 2D khô khan; đưa tướng đứng đối thoại trực tiếp"],
            ["Codex Framing & [LOCK]/[CLASSIFIED]", "TomeOfLore.hpp", "Không cắt đầu ngựa/Boss; chỉ rõ màn cần thắng để mở quân"],
            ["UIRenderer::wrapTextLines()", "UI.hpp / MainMenu.hpp", "Giữ mọi đoạn hội thoại và Patch Notes vừa khít khung lề chuẩn"],
        ],
        [4.4, 4.0, 8.4],
    )

    b.h1("4.12J. Giải phẫu Luồng Dữ liệu Khớp Xương (Joint Kinematics Pipeline) Trong Models.hpp")
    b.p(
        "Để hình dung rõ mức độ cải tiến về kiến trúc đồ họa nhân vật ở Beta 0.4.0, hãy theo dõi toàn bộ vòng đời vẽ một Kỵ sĩ Hoàng gia (MountedKnight) hoặc Hiệp sĩ (Knight) "
        "từ điểm gốc tọa độ sân đấu tới đầu mũi kiếm trong Models.hpp. Thay vì vẽ từng bộ phận rời rạc trong cùng hệ quy chiếu toàn cục, mọi chi thể đều đi qua một cây phân cấp "
        "ma trận ModelView chặt chẽ (Maximum Stack Depth = 4–5 < giới hạn tối thiểu 32 của OpenGL 1.x):"
    )
    b.table(
        ["Cấp Tầng Ma trận (Hierarchy Level)", "Khớp Xoay Áp dụng", "Tham số Động điều khiển Từ Unit", "Kết quả Thẩm mỹ Trên Màn hình"],
        [
            ["Tầng 1: Gốc Nhân vật (Root)", "glTranslatef(pos.x, pos.y, pos.z) + Yaw (+X)", "Hướng di chuyển / mục tiêu thực tế", "100% mặt đơn vị nhìn chuẩn về hướng tấn công +X"],
            ["Tầng 2: Xương Chậu & Thân (Torso)", "Nhún Y nhịp thở / Phi ngựa; Nghiêng thân chém", "globalTime + trạng thái Attack/Idle", "Tạo sức nặng trọng lực và độ uyển chuyển cơ thể"],
            ["Tầng 3: Vai / Hông (Shoulder/Hip)", "Xoay từ đúng khớp đầu chi (không xoay tâm hộp)", "computeBipedalPose / computeEquineGallopPose", "Xóa hoàn toàn trượt chân moonwalk và gãy vai"],
            ["Tầng 4: Khuỷu / Gối / Cổ chân", "Gập gối [0..55°], gập carpus [-70°..0°]", "Pha bước chạy 4 nhịp bất đối xứng", "Thể hiện chính xác cơ sinh học người và chiến mã"],
            ["Tầng 5: Cổ tay, Vũ khí & Bao hông", "weaponDrawBlend (0.0 -> 1.0) + Hip Scabbard", "Có Undead trên sân hay không", "Tự rút gươm khi vào trận và tra vào bao lúc nghỉ"],
        ],
        [3.8, 4.4, 4.2, 4.4],
    )

    b.h1("4.12K. Kiểm chứng Tương tác Hai Cổng Bắc–Nam Với Lực Tách Đàn & Pháo Cối Act II")
    b.p(
        "Việc tách bản đồ Act II (880x680) thành hai hành lang Bắc (Z = -120) và Nam (Z = +120) kết hợp cơ chế Rally-Nearest Gate và De-Stuck Engine 0.7s không chỉ triệt tiêu "
        "tình trạng tắc nghẽn Stage 2-1, mà còn thay đổi hoàn toàn nhịp bắn Pháo cối (dual bronze artillery cannons) trên tường thành. Do hai cánh chiến trường bị chia cắt bởi "
        "rừng cây trung tâm, người chơi phải chủ động điều chỉnh tiêu điểm camera (Camera Zoom 1.0x–10.0x) luân phiên giữa cánh Bắc và cánh Nam để ném Thùng nổ và ra lệnh RTS "
        "kéo nhóm HeavyKnight ra khỏi các vòng tròn cảnh báo Nova 60u hay hồ băng của Primordial Lich Lord Vaelgor tại Stage 2-10."
    )

    b.h1("4.12L. Đánh giá Chi tiết Bước Chuyển Từ Beta 0.4.0 Lên Đại Chiến Dịch Beta 0.5.0")
    b.p(
        "Khép lại Beta 0.4.0, Human vs Undead đã sở hữu bộ khung động học 3D hoàn chỉnh nhất kể từ ngày đầu phát triển: nhân vật có khuôn mặt điêu khắc (drawHumanFace/drawUndeadFace), "
        "khối thân lofted hữu cơ (drawLoftedTorso), 5 nguồn sáng PBR giả lập, bao kiếm hông thông minh, Bách khoa TomeOfLore có nhãn khóa [LOCK]/[CLASSIFIED] và Sân khấu Hội đồng 3D. "
        "Tuy vậy, bảng kiểm FMEA vẫn ghi nhận hai khiếm khuyết hình học tay trái (khiên quay ngược mặt và cung cong lệch trục) cùng nhu cầu mở rộng lên 100 màn chiến dịch + Audio Mixer "
        "— tất cả sẽ được giải quyết dứt điểm ngay ở Chương 5 (Beta 0.5.0)."
    )

    b.h1("4.12M. Giải phẫu Tối ưu Hóa Dáng Đứng Tĩnh & Vật lý Tiếp đất Chân (Zero-Moonwalk Guarantee)")
    b.p(
        "Một lỗi thị giác dai dẳng ở các thế hệ game 3D sơ khai là tình trạng 'trượt chân tại chỗ' (foot sliding / moonwalk): khi nhân vật dừng lại tấn công hoặc đứng canh giữ "
        "cổng thành, bộ đếm thời gian `globalTime` vẫn tiếp tục chạy khiến hàm sin dao động bước chân vẫn làm hai chân đung đưa nhẹ dù vận tốc tịnh tiến bằng 0. Beta 0.4.0 khắc phục "
        "triệt để nhược điểm này trong `Models.hpp` thông qua tham số pha vận động chuẩn hóa `moveFactor` truyền từ `Unit`: khi đơn vị ở trạng thái Idle hoặc đang đứng vung kiếm "
        "cố định, `moveFactor` giảm nhanh về 0.0f để khóa chặt hai bàn chân tiếp xúc mặt đất Y = 0.05, chỉ giữ lại nhịp hít thở nhẹ ở vùng ngực và đầu."
    )
    b.p(
        "Cùng với sự chuẩn hóa hướng mặt `+X` cho toàn bộ phe Phòng thủ, Xác sống và Boss, các pha giao tranh trực diện trông tự nhiên và có lực va đập (impact weight) rõ rệt "
        "khi kết hợp cùng ba pha vung vũ khí trong `computeBipedalPose` (gồng vũ khí ra sau -75° -> bổ mạnh xuống +85° khớp khung hình tính sát thương -> thu thế về)."
    )

    b.h1("4.12N. Nghiệm chứng Hệ thống Cảnh báo Mặt đất 3D (Visual Clarity in Chaos)")
    b.table(
        ["Loại Cảnh báo (Telegraph)", "Hàm OpenGL Thực thi", "Tham số Vòng đời", "Tác dụng Cho Vi mô Điều quân RTS"],
        [
            ["Vòng Nova 60u (Malakor/Vaelgor)", "drawGroundTelegraphCircle", "Cảnh báo từ 7.0s trước nổ", "Nhận biết ranh giới an toàn để kéo Marquee Box rút quân"],
            ["Vòng Thiên thạch 38u", "drawGroundTelegraphCircle", "Rơi sau 1.6s nhấp nháy", "Tách cụm Knight/Archer tản ra hai bên trục Z"],
            ["Làn Lao Húc (Abyssal Butcher)", "drawGroundTelegraphLane", "Tô sáng làn 1.35–1.45s", "Lách đội hình sang cánh Bắc/Nam tránh bị húc văng 55u"],
            ["Sóng Hồng Qi 165u (Huyền Vũ)", "Khung đường qi dài 165u", "Xuất hiện chu kỳ mỗi 10s", "Ngăn xếp quân thẳng hàng dọc trục X trước Empress"],
        ],
        [4.2, 4.0, 3.4, 5.2],
    )

    b.h1("4.12O. Giá trị Của Hội đồng 3D StoryDialogue & Từ điển Mở khóa [CLASSIFIED]")
    b.p(
        "Việc nâng cấp song song cả `StoryDialogue.hpp` (dựng sân khấu Hội đồng 3D thay bảng thoại tĩnh) lẫn `TomeOfLore.hpp` (căn khung camera vừa vặn cho từng thực thể kèm nhãn khóa "
        "`[LOCK]` / `[CLASSIFIED]` chỉ rõ điều kiện mở màn) đã hoàn thiện vòng khép kín giữa kể chuyện (narrative) và phần thưởng chiến thắng (progression reward). Người chơi "
        "khi mở Bách khoa Toàn thư không còn thấy một trang sách trống mà thấy ngay hình bóng bí ẩn của các Boss/Kỵ binh tương lai để phấn đấu chinh phục."
    )

    b.h1("4.12P. Đánh giá Chi tiết Tác động Của Độ Chính xác Chạm Kiếm (Hit-Moment Synchronization)")
    b.p(
        "Một chi tiết kỹ thuật quan trọng trong Beta 0.4.0 là sự đồng bộ giữa chuyển động hình học 3D trong `Models.hpp` và thời điểm trừ máu trong `GameManager.hpp`. "
        "Trước đây, nhiều đơn vị đánh cận chiến gây sát thương ở những khung hình lệch pha với cử động tay, khiến người chơi có cảm giác 'chém gió' trước khi kiếm chạm xác sống. "
        "Với máy trạng thái vung kiếm 3 pha trong `computeBipedalPose` (pha gồng Wind-up lùi vai -75°, pha vung xuống tốc độ cao tới +85°, và pha thu thế Follow-through), "
        "sự kiện tính toán sát thương + sinh tia lửa va chạm được neo chính xác vào nửa sau pha Strike, tạo độ nặng vật lý chân thực cho từng nhát búa của HeavyKnight và giáo dài của MountedKnight."
    )
    b.p(
        "Song song với đó, cơ chế rút kiếm khỏi bao hông `drawHipScabbard` (`weaponDrawBlend`) và sân khấu Hội đồng 3D tại `StoryDialogue.hpp` nâng cấp đáng kể chất lượng kể chuyện, "
        "hoàn tất nền tảng giải phẫu nhân vật chuẩn bị cho quy mô 100 màn chơi và tóc lụa GL_QUAD_STRIP tại Chương 5."
    )

    b.h1("4.12Q. Khảo sát Cân bằng Kháng Đòn & Thời gian Sống Tiền Tuyến Trước Lich Vaelgor 2-10")
    b.p(
        "Tại màn quyết chiến cuối Act II (Stage 2-10), Lich Lord Vaelgor (30.000 HP) kiểm tra đồng thời khả năng giải tỏa kẹt cầu (`De-Stuck 0.7s`) và thao tác kéo nhóm thoát hồ băng. "
        "Một cụm 6 HeavyKnight có giáp dày chịu được nhiều loạt cầu băng, nhưng nếu bị kẹt đứng trong vùng làm chậm kết hợp Nova 60u sau 7 giây cảnh báo thì tốc độ rơi máu "
        "tăng vọt gấp ba lần. Sự phối hợp giữa `drawGroundTelegraphCircle` cảnh báo sớm và nút Reset Camera / RTS Box-Select từ các bản đầu tạo thành bài kiểm tra kỹ năng điều quân "
        "công bằng, không thiên vị lối đánh đứng im."
    )
    b.p(
        "Nhìn chung, Beta 0.4.0 hoàn thành xuất sắc vai trò 'Chương Bản lề Hình thể & Hành vi': không chỉ chữa lành lỗi Unit March Deadlock của 0.3.0 mà còn chuẩn hóa chuẩn xoay +X, "
        "5 nguồn sáng và chuỗi khớp xương giải phẫu cho toàn bộ 40+ lớp quân, tạo tiền đề hình học để Bản Mở rộng Beta 0.0.11 (trình bày trọn vẹn trong Chương 11 chuyên biệt) nâng cấp toàn bộ "
        "nhân vật lên 2 tệp .glb Anime kèm Hệ thống Tài khoản mật khẩu HVUA, Kinh tế chống powercreep, 125 biến thể thôi miên (55 Undead + 70 Vampire) và trận 12-20 triệu hồi 41 Undead Boss."
    )

    if tune.extra_level >= 1:
        b.h1("4.13. Phụ lục Đặc tả A: Giải phẫu Tọa độ Khớp Xương (Joint Hierarchy Reference)")
        b.p(
            "Bảng đặc tả dưới đây liệt kê chính xác chuỗi phép biến đổi phân cấp (Parent-Child Transform Chain) được chuẩn hóa cho mọi nhân vật hai chân và bốn chân từ "
            "Beta 0.4.0 trở đi, đảm bảo không có tình trạng điểm xoay bị đặt ở tâm hình hộp như phiên bản 0.1.0–0.3.0."
        )
        b.table(
            ["Chuỗi Khớp (Chain)", "Thứ tự Biến đổi Ma trận", "Biên độ Góc (Deg)", "Ghi chú Chống Lệch Khớp"],
            [
                ["Chân Người (Bipedal)", "Pelvis -> Hip Pitch -> Thigh -> Knee Pitch -> Shin -> Boot", "Hip ±35°, Knee 0..55°", "Khớp gối luôn gập về phía sau (-X)"],
                ["Tay Vũ khí (Weapon Arm)", "Torso Twist -> Shoulder -> Elbow -> Wrist -> Weapon", "Windup -75° -> Strike +85°", "Đồng bộ điểm chạm vũ khí với pha gây damage"],
                ["Chân trước Ngựa", "Chest -> Scapula -> Forearm -> Carpus -> Cannon -> Hoof", "Carpus gập ngược tới -70°", "Mô phỏng bước phi duỗi thẳng khi chạm đất"],
                ["Chân sau Ngựa", "Croup -> Femur -> Stifle -> Hock -> Fetlock -> Hoof", "Hock hướng nhọn về sau", "Tạo lực đẩy đặc trưng của chiến mã khi tăng tốc"],
            ],
            [3.6, 5.6, 3.6, 4.0],
        )

    if tune.extra_level >= 2:
        b.h1("4.14. Phụ lục Đặc tả B: Bảng Tham số Telegraph của Boss & Mini-Boss (Beta 0.0.11)")
        b.table(
            ["Thực thể Boss / Mini-Boss", "Loại Telegraph 3D", "Thời gian Cảnh báo", "Hành vi Đáp ứng Khuyến nghị"],
            [
                ["Malakor & Lich Vaelgor", "Vòng tròn Nova 60u + Vòng Thiên thạch 38u", "7.0s (Nova) / 1.6s (Meteor)", "Rút cụm bộ binh qua rìa vòng đỏ trước khi hết pha"],
                ["Empress Xuan Yu (1-5)", "Làn sóng Crimson Qi dài 165u", "Chu kỳ mỗi 10 giây", "Dịch quân lên/xuống theo trục Z tránh làn đỏ"],
                ["Abyssal Butcher", "Làn húc chữ nhật drawGroundTelegraphLane", "1.35s – 1.45s gồng", "Lách ngang ±Z để tránh bị húc văng hai cánh"],
                ["Nether Colossus & Blight Behemoth", "Vòng hút tâm / Hồ độc 48u tồn tại 7s", "1.30s – 1.45s wind-up", "Đưa Chaplain theo giải hiệu ứng; giữ xa tầm hút"],
            ],
            [4.0, 4.8, 3.4, 4.6],
        )

    if tune.extra_level >= 3:
        b.h1("4.15. Phụ lục Đặc tả C: Chuyển đổi Trục Tham chiếu Khiên & Cung — Tiền đề cho 0.5.0")
        b.p(
            "Dù Beta 0.4.0 đã căn lại trục xoay tổng thể của 3D models về +X, quá trình kiểm tra sâu trong Bestiary tại cuối chu kỳ này phát hiện tay trái cầm khiên "
            "của nhóm Hiệp sĩ và tay cầm cung của Xạ thủ xương vẫn có góc xoay nội bộ lệch hướng khi giơ khiên chéo. Vấn đề chi tiết về hướng mặt khiên (Shield Winding & Facing) "
            "và cung cong (Recurve Bone Bow) sẽ được chỉnh sửa chuẩn xác từng độ trong phiên bản kế tiếp: Chương 5 (Beta 0.5.0)."
        )

    if tune.extra_level >= 4:
        b.h1("4.16. Phụ lục Đặc tả D: Đánh giá Nhịp điệu 2 Cổng Hành quân ở Act II (Z = ±120)")
        b.p(
            "Việc chia chiến trường Act II thành hai luồng song song Z = -120 (Cổng Bắc) và Z = +120 (Cổng Nam) làm tăng mạnh chiều sâu chiến thuật RTS: người chơi không còn "
            "thể dồn toàn bộ HeavyKnight vào một điểm duy nhất giữa sân để khóa toàn bản đồ. Thay vào đó, lệnh Marquee Box-Select và chuột phải từ Beta 0.1.0 phát huy tối đa "
            "tác dụng khi phải luân chuyển nhanh một nhóm kỵ sĩ từ cánh Bắc xuyên qua dải cây trung tâm sang cứu viện cánh Nam."
        )

    if tune.extra_level >= 5:
        b.h1("4.17. Phụ lục Đặc tả E: Danh sách Nguồn Sáng & Hệ Số Suy Giảm PBR Giả Lập (Renderer3D)")
        b.table(
            ["Kênh Sáng OpenGL", "Tính chất & Màu sắc", "Suy giảm / Vị trí", "Hiệu ứng Lên Giáp & Da"],
            [
                ["GL_LIGHT0 (Sun Key)", "Directional Warm White (0.96, 0.90, 0.82)", "W = 0.0 (vô cực từ +X/+Y)", "Tạo bóng sáng chính trên mũ trụ và mũi giáo"],
                ["GL_LIGHT1 / LIGHT2 (Torches)", "Point Orange Fire (1.15 * flicker)", "Quadratic Atten = 0.00010f", "Ánh lửa cam lập lòe phản chiếu trên cổng thành"],
                ["GL_LIGHT3 (Cool Sky Fill)", "Directional Cool Cyan/Blue Fill", "Chiếu từ trên đỉnh trời (-Y)", "Làm mềm vùng tối sâu dưới gầm ngựa & khiên"],
                ["GL_LIGHT4 (Ground Rim)", "Warm Rim / Bounce Backlight", "Hắt từ phía hậu cảnh", "Tạo viền sáng tách biệt nhân vật khỏi nền bùn"],
            ],
            [4.0, 4.4, 3.8, 4.6],
        )

    if tune.extra_level >= 6:
        b.h1("4.18. Phụ lục Đặc tả F: Kết nối Tiến hóa Từ Beta 0.4.0 sang Beta 0.5.0")
        b.p(
            "Hoàn thiện xong phần khung xương và sân khấu 3D trong Beta 0.4.0, hệ thống đã sẵn sàng cho bước mở rộng quy mô nội dung lớn nhất nửa đầu chu kỳ phát triển "
            "tại Chương 5 (Beta 0.5.0): nhảy vọt từ 20 màn chơi lên Chiến dịch 100 Màn (5 Acts x 20 Stages), giới thiệu Chủng tộc thứ 3 Vampire Dominion hút máu, đại tu "
            "tóc lụa GL_QUAD_STRIP cho Nữ hoàng Huyền Vũ và ra mắt bảng Cài đặt Âm thanh/Độ phân giải."
        )

    b.end_chapter(4, "Kết thúc Chương 4 — Thẩm định toàn diện Beta 0.4.0 (hợp nhất 0.0.10 – 0.0.12)")
