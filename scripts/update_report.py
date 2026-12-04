import docx
from docx.shared import Pt, RGBColor
from docx.oxml import parse_xml
from docx.oxml.ns import nsdecls

def update_evaluation_report(docx_path):
    doc = docx.Document(docx_path)
    print(f"Loaded {docx_path}. Paragraphs: {len(doc.paragraphs)}, Tables: {len(doc.tables)}")

    # 1. Update Chapter 0 texts
    doc.paragraphs[4].text = "Chuyên khảo nghiên cứu và kiểm định toàn diện từ Beta 0.0.1 đến Beta 0.0.22 (22 Chương tiến hóa + 5 Chuyên luận Kiến trúc/Toán học/Xác suất Gacha/FMEA/Thư mục 100 Tài liệu). Trình bày theo chuẩn Hội đồng Kỹ thuật Phần mềm (ISO/IEC 25010, Data-Oriented Design, GDC Economy Modeling, FMEA & OpenGL Pipeline Audit)."
    for r in doc.paragraphs[4].runs:
        r.font.name = 'Segoe UI'
        r.font.size = Pt(10)
        r.font.color.rgb = RGBColor(0x33, 0x33, 0x33)

    doc.paragraphs[10].text = "Đánh giá xuyên suốt 22 chu kỳ phát hành từ Beta 0.0.1 đến Beta 0.0.22."
    for r in doc.paragraphs[10].runs:
        r.font.name = 'Segoe UI'
        r.font.size = Pt(10)
        r.font.italic = True
        r.font.color.rgb = RGBColor(0x5A, 0x65, 0x77)

    doc.paragraphs[11].text = "Báo cáo này được biên soạn theo chuẩn đánh giá sản phẩm và kỹ thuật phần mềm doanh nghiệp, tổng hợp toàn bộ lịch sử thay đổi từ docs/CHANGELOG.md đồng thời đối chiếu trực tiếp với mã nguồn thực thi (C++ / OpenGL) cùng 100 tài liệu tham chiếu học thuật & công nghiệp. 22 bản phát hành nền tảng và hoàn thiện (Beta 0.0.1 – Beta 0.0.22) được phân tích qua 27 Chương: Audit Vấn đề Cốt lõi, DOD/OpenGL Pipeline, Toán học Gacha Trọng số, Cơ học 3-Skill Phi tuyến, FMEA (ISO/IEC 25010) và Thư mục 100 Tài liệu."
    for r in doc.paragraphs[11].runs:
        r.font.name = 'Segoe UI'
        r.font.size = Pt(9.5)
        r.font.color.rgb = RGBColor(0x22, 0x22, 0x22)

    doc.paragraphs[14].text = "0.2. Danh mục 22 Chương Theo Phiên bản"
    for r in doc.paragraphs[14].runs:
        r.font.name = 'Segoe UI'
        r.font.size = Pt(11)
        r.font.bold = True
        r.font.color.rgb = RGBColor(0x2B, 0x4C, 0x7E)

    # 2. Update Table 3 (System metrics)
    t3 = doc.tables[3]
    t3.rows[2].cells[3].text = "210+ thẻ (128 Act 5-12, 50 Shop, 32 Ngô Gia [SS/SSS], 20 Nữ Màn phụ [19 Support, 1 Eco], 10 Nữ Act 3-5, 6 Tướng, 10 Ult)"
    t3.rows[4].cells[3].text = "5 Cấp Rương Gacha (Common..Celestial), 75 Pity (40/35/15/10), 3-Skill Workstation, 640 Slots (MTDP), Cursor 3-Mode, Hộp thư & Điểm danh 7 Ngày, Tier List D→SSS"
    t3.rows[5].cells[3].text = "Trần buff (Dmg 2.5x, Spd 2.0x, Arm 300), Cyclops 65K AoE chấn động (xóa 10B/griefing), Lính tự hồi 2.5% HP/3s, Ngô Gia 100% gốc lên SS/SSS"
    for row_idx in [2, 4, 5]:
        for p in t3.rows[row_idx].cells[3].paragraphs:
            for r in p.runs:
                r.font.name = 'Segoe UI'
                r.font.size = Pt(8.5)
                r.font.color.rgb = RGBColor(0x22, 0x22, 0x22)

    # 3. Add Row 22 to Table 4 (Chapter catalog)
    t4 = doc.tables[4]
    if len(t4.rows) == 22:
        r22 = t4.add_row()
        vals = [
            "Chương 22", "Beta 0.0.22",
            "5 Cấp Rương Gacha, 75 Pity, 3-Skill, Cân bằng Tier A–SSS, Ngô Gia SS/SSS & 20 Lính Nữ Màn Phụ",
            "Quản trị xác suất 75-pity, kiểm soát trần buff 2.5x & mở rộng save MTDP"
        ]
        for c_idx, cell in enumerate(r22.cells):
            cell.text = vals[c_idx]
            shd = parse_xml(f'<w:shd {nsdecls("w")} w:fill="F8FAFC"/>')
            cell._tc.get_or_add_tcPr().append(shd)
            for p in cell.paragraphs:
                for r in p.runs:
                    r.font.name = 'Segoe UI'
                    r.font.size = Pt(8.5)
                    if c_idx < 2:
                        r.font.bold = True
                        r.font.color.rgb = RGBColor(0x1B, 0x36, 0x5D)
                    else:
                        r.font.color.rgb = RGBColor(0x22, 0x22, 0x22)

    # 4. Locate insertion anchor before Chuyên Luận I
    target_p = None
    for p in doc.paragraphs:
        if p.text.strip() == "TỔNG KẾT CHIẾN LƯỢC":
            target_p = p
            break

    if not target_p:
        raise ValueError("Could not find anchor 'TỔNG KẾT CHIẾN LƯỢC' in document!")

    # Helper function for adding paragraphs
    def add_p(text, kind='body', prefix=None):
        p = target_p.insert_paragraph_before()
        p.paragraph_format.space_before = Pt(3)
        p.paragraph_format.space_after = Pt(3)
        p.paragraph_format.line_spacing = 1.15

        if kind == 'chap_num':
            p.paragraph_format.space_before = Pt(18)
            p.paragraph_format.space_after = Pt(2)
            r = p.add_run(text)
            r.font.name = 'Segoe UI'
            r.font.size = Pt(9.5)
            r.font.bold = True
            r.font.color.rgb = RGBColor(0xB8, 0x86, 0x0B)
        elif kind == 'chap_title':
            p.paragraph_format.space_before = Pt(2)
            p.paragraph_format.space_after = Pt(4)
            r = p.add_run(text)
            r.font.name = 'Segoe UI'
            r.font.size = Pt(16.5)
            r.font.bold = True
            r.font.color.rgb = RGBColor(0x1B, 0x36, 0x5D)
        elif kind == 'subtitle':
            p.paragraph_format.space_before = Pt(0)
            p.paragraph_format.space_after = Pt(10)
            r = p.add_run(text)
            r.font.name = 'Segoe UI'
            r.font.size = Pt(10)
            r.font.italic = True
            r.font.color.rgb = RGBColor(0x5A, 0x65, 0x77)
        elif kind == 'h1':
            p.paragraph_format.space_before = Pt(12)
            p.paragraph_format.space_after = Pt(3)
            r = p.add_run(text)
            r.font.name = 'Segoe UI'
            r.font.size = Pt(12)
            r.font.bold = True
            r.font.color.rgb = RGBColor(0x2B, 0x4C, 0x7E)
        elif kind == 'h2':
            p.paragraph_format.space_before = Pt(8)
            p.paragraph_format.space_after = Pt(2)
            r = p.add_run(text)
            r.font.name = 'Segoe UI'
            r.font.size = Pt(10)
            r.font.bold = True
            r.font.color.rgb = RGBColor(0x1B, 0x36, 0x5D)
        elif kind == 'bullet_prim':
            r_pre = p.add_run(prefix + " ")
            r_pre.font.name = 'Segoe UI'
            r_pre.font.size = Pt(9.5)
            r_pre.font.bold = True
            r_pre.font.color.rgb = RGBColor(0xB8, 0x86, 0x0B)

            r_txt = p.add_run(text)
            r_txt.font.name = 'Segoe UI'
            r_txt.font.size = Pt(9.5)
            r_txt.font.color.rgb = RGBColor(0x22, 0x22, 0x22)
        elif kind == 'bullet_sec':
            r_pre = p.add_run(prefix + " ")
            r_pre.font.name = 'Segoe UI'
            r_pre.font.size = Pt(9.5)
            r_pre.font.bold = True
            r_pre.font.color.rgb = RGBColor(0x2B, 0x4C, 0x7E)

            r_txt = p.add_run(text)
            r_txt.font.name = 'Segoe UI'
            r_txt.font.size = Pt(9.5)
            r_txt.font.color.rgb = RGBColor(0x22, 0x22, 0x22)
        else:
            r = p.add_run(text)
            r.font.name = 'Segoe UI'
            r.font.size = Pt(9.5)
            r.font.color.rgb = RGBColor(0x22, 0x22, 0x22)
        return p

    # Build Chapter 22
    print("Inserting Chapter 22...")
    add_p("CHƯƠNG 22", 'chap_num')
    add_p("BETA 0.0.22 — Đại tu Toàn diện: Hệ thống 5 Cấp Rương Gacha, Bảo hiểm Pity 75 Lượt, Trạm Kỹ năng 3-Skill, Tái cân bằng Tier A–SSS, Tôn vinh Làng Ngô Gia & 20 Lính Nữ Màn Phụ", 'chap_title')
    add_p("Đại tu toàn diện vòng lặp kinh tế và chiến đấu: 5 cấp rương gacha với bảo hiểm cứng 75 lượt, cơ chế tự hồi máu 3s, trạm 3 kỹ năng phi tuyến, tái cân bằng chống powercreep cả 2 phe, tôn vinh 100% sức mạnh Làng Ngô Gia lên hạng SS/SSS, bổ sung 20 lính nữ màn phụ và sửa dứt điểm lỗi Colossus Cyclops.", 'subtitle')

    add_p("22.1. Chi tiết Bản cập nhật & Thành phần Cốt lõi", 'h1')

    add_p("22.1.1. Hệ thống 5 Cấp Rương Gacha, 11 Bậc Trang Bị Chuẩn RPG & Bảo Hiểm Pity 75 Lượt", 'h2')
    add_p("Mở rộng từ 3 rương thử nghiệm lên 5 cấp hoàn chỉnh gồm Novice (500C, Tier 0..6, 5% Pos 4..7), Apprentice (2.000C, Tier 1..7, 8% Pos 4..7), Veteran (8.000C, Tier 2..8, 12% Pos 4..7), Warlord (25.000C, Tier 3..9, 15% Pos 4..7) và Sovereign (75.000C, Tier 4..10, 20% Pos 4..7), đáp ứng đa dạng các phân khúc ngân sách từ tân thủ đến cựu binh.", 'bullet_prim', "▪ Phổ Mở Thưởng 5 Cấp Rương Riêng Biệt (`GearSystem.hpp`):")
    add_p("Mỗi rương chỉ tồn tại trong đúng 7 bậc trang bị liên tiếp; thay thế toàn bộ tên màu sắc cũ bằng danh pháp RPG kinh điển quốc tế: Common, Uncommon, Refined, Rare, Elite, Epic, Legendary, Mythic, Ancient, Divine, Celestial; kích hoạt Set Bonus từ bậc Rare trở lên.", 'bullet_sec', "• Quy Tắc Dải Lăn 7 Bậc & Chuẩn Hóa Danh Pháp 11 Bậc RPG:")
    add_p("Tích lũy 75 lượt quay không ra đồ cao cấp sẽ kích hoạt 100% trúng vật phẩm từ vị trí 4 đến 7 theo phân phối xác suất nghiêm ngặt: Vị trí 4 (40%), Vị trí 5 (35%), Vị trí 6 (15%), Vị trí 7 (10%). Trúng tự nhiên sẽ làm mới bộ đếm về 0, hiển thị live PITY: X / 75.", 'bullet_sec', "• Cơ Chế Bảo Hiểm Cứng 75 Lượt (Hard Pity Guarantee):")

    add_p("22.1.2. Trọng Số Thuộc Tính Giáp, Tự Hồi Phục 3s & Trạm Kỹ Năng 3-Skill", 'h2')
    add_p("Cài đặt nhịp hồi phục định kỳ 3.0s (Base 2.5% Max HP + chỉ số phụ giáp `+HP/3S`) cho toàn bộ quân phòng thủ còn sống, giảm áp lực phụ thuộc y sĩ trong các đợt công kích kéo dài của undead đông đảo.", 'bullet_prim', "▪ Tự Hồi Máu Toàn Quân Mỗi 3 Giây (`GameManager.hpp`):")
    add_p("Chỉ số sinh tồn (HP, Giáp) có tỷ lệ xuất hiện cao (~40–52%), trong khi các chỉ số công kích cao cấp (%ATK, Tỷ lệ Bạo, ST Bạo, Tốc đánh) chịu hàm phân bố lệch mũ `u^2.15`, tạo chiều sâu săn đồ min-max lâu dài theo chuẩn Genshin/ZZZ/WuWa.", 'bullet_sec', "• Phân Bố Thuộc Tính Giáp Có Trọng Số Lệch Mũ (`GearSystem.hpp`):")
    add_p("Sửa lỗi lệch tọa độ 66px của nút `[UPGRADE SKILL]`, phân tách thành 3 nhánh [I] Basic (x1.00->x2.38), [II] Resonance (x1.00->x2.82) và [III] Liberation (x1.00->x3.18) kèm mốc Đột Phá Traces tại cấp 6, 14, 22, 30 (Triple-Crown x1.15).", 'bullet_sec', "• Trạm Nâng Cấp 3 Kỹ Năng Độc Lập (KURO/HoYoverse):")

    add_p("22.1.3. Tái Cân Bằng Phe Phái Tier A–SSS & Kiểm Soát Trần Buff Anti-Powercreep", 'h2')
    add_p("Nén sát thương lính shop và lính màn sau của cả 2 phe từ mức phi mã ~1.080 DMG xuống còn ~580–640 DMG, HP ổn định ở ~4.800–5.100 HP, duy trì nhịp độ chiến thuật và thời gian giao tranh thực tế.", 'bullet_prim', "▪ Điều Hòa Đường Cong Sát Thương & Máu Cuối Game (`Common.hpp`):")
    add_p("Giới hạn cứng `bonusDamageBuff <= 2.5x` (+150%), `bonusSpeedBuff <= 2.0x` (+100%), và `bonusArmorBuff <= 300.0` giáp để triệt tiêu các vòng lặp nhân sát thương vô tận gây sập cân bằng hệ thống chiến đấu.", 'bullet_sec', "• Khóa Cứng Trần Cộng Dồn Buff Chiến Đấu (`GameManager.hpp`):")

    add_p("22.1.4. Tôn Vinh Làng Ngô Gia (100% Chỉ Số Gốc & Thăng Hạng Toàn Bộ Lên SS/SSS)", 'h2')
    add_p("Toàn bộ 32 cư dân Ngô Gia Thôn trong `kWuRoster[32]` được bảo tồn nguyên vẹn 100% chỉ số chiến đấu (HP, Giáp, Sát thương, Tốc đánh, Xuyên giáp, Đánh lan) mà không chịu bất kỳ đợt giảm sức mạnh nào, giữ đúng truyền thống võ học thâm hậu.", 'bullet_prim', "▪ Giữ Nguyên 100% Sức Mạnh Truyền Thống (`Common.hpp`):")
    add_p("Nâng 16 thành viên đầu lên Hạng SS và 16 thành viên sau lên Hạng SSS; đồng bộ hiển thị huy hiệu SS/SSS trên toàn bộ các giao diện và giữ nguyên vị thế tối cao xuyên suốt mọi giai đoạn chiến dịch (bỏ giảm trừ pha sớm).", 'bullet_sec', "• Thăng Hạng Đỉnh Cao SS và SSS Toàn Diện:")

    add_p("22.1.5. 20 Lính Nữ Màn Phụ (19 Support + 1 Economy) & Làm Lại Colossus Cyclops", 'h2')
    add_p("Bổ sung 20 nhân vật nữ (`isFemale = true`) trang bị Gậy phép (`Staff`), trong đó 19 lính Support chuyên trách hồi máu (+160 HP), thanh tẩy khống chế và ban hào quang hộ thể (+25 Giáp, +20% Sát thương); đúng 1 lính Economy (Đạo Nữ Giả Kim Thuật `SubMaiden20`) định kỳ sinh +320G/5s và tăng +25% tốc độ.", 'bullet_prim', "▪ 20 Lính Nữ Màn Phụ (Acts 6–7: 6-1S..7-19S):")
    add_p("Xóa bỏ sát thương 10 tỷ tức tử và loại bỏ hoàn toàn hiệu ứng hất văng/choáng lính đồng minh; thay thế bằng cú dậm địa chấn 65.000 AoE (+35% vs Boss, trừ 75% giáp, choáng 2.5s) cùng Tiếng gầm khích lệ buff +40% sát thương và +25% tốc độ cho đồng minh.", 'bullet_sec', "• Sửa Dứt Điểm Cơ Chế Lỗi Colossus Cyclops (`GameManager.hpp`):")

    add_p("22.1.6. Mở Rộng Cấu Trúc Lưu Trữ MTDP (640 Slot Lính) & Tiện Ích Khách Hàng", 'h2')
    add_p("Mở rộng mảng mặt nạ bit lính từ 512 lên 640 slot (`purchasedTroopsMask[10]`, `unitDiffMasteryMask[4][10]`), ghi nối tiếp ở cuối tệp bảo đảm nạp tương thích 100% các bản lưu `MTDO`, `MTDN`, `MTDM` trước đó.", 'bullet_prim', "▪ Nâng Cấp Magic MTDP (0x4D544450) & 640 Slots (`UpgradeManager.hpp`):")
    add_p("Con trỏ OpenGL tương tác mượt mà theo ngữ cảnh (Menu, Triển khai quân, Minigame), Hộp thư nhận thưởng và Điểm danh 7 ngày (1.000.000 Coin/ngày) kèm lưu cấu hình âm thanh/độ phân giải bền vững `hvu_settings.cfg`.", 'bullet_sec', "• Con Trỏ 3 Chế Độ, Hộp Thư & Điểm Danh 7 Ngày:")

    add_p("22.2. Phân tích Ưu điểm (Strengths)", 'h1')
    add_p("Vòng lặp Gacha chuẩn quốc tế với 5 tầng rương và bảo hiểm cứng 75 lượt loại bỏ hoàn toàn tâm lý tiêu cực khi quay xui, phân bổ giải thưởng vị trí 4..7 minh bạch tạo niềm tin vững chắc cho người chơi.", 'bullet_prim', "▪ Minh Bạch Hóa Tỷ Lệ & Bảo Hiểm Cứng 75 Lượt:")
    add_p("Loại bỏ sát thương 10 tỷ và griefing của Cyclops, kết hợp trần buff 2.5x và nén chỉ số cuối game giúp giữ vững tính công bằng chiến thuật giữa hai phe mà không làm mất đi độ hoành tráng của các đại trận.", 'bullet_sec', "• Chấm Dứt Hiện Tượng Griefing Đồng Đội & Cân Bằng Phe Phái:")
    add_p("Bảo tồn 100% sức mạnh Làng Ngô Gia đáp ứng trọn vẹn mong đợi cốt truyện, đồng thời 20 lính nữ màn phụ bổ sung chiều sâu đội hình phong phú cho các màn chơi cấp cao Acts 6-7.", 'bullet_sec', "• Tôn Vinh Bản Sắc Ngô Gia & Làm Giàu Đội Hình Chiến Thuật:")

    add_p("22.3. Nhược điểm & Hạn chế (Weaknesses)", 'h1')
    add_p("Trên các màn hình tỷ lệ 4:3 hoặc độ phân giải hẹp dưới 1150px, việc phân bổ 5 rương cần chuyển sang chế độ phân trang 3 rương có nút lướt, đòi hỏi người chơi thao tác thêm một nhịp click.", 'bullet_prim', "▪ Thao Tác Phân Trang Rương Trên Màn Hình Nhỏ:")
    add_p("Khi triển khai đồng thời nhiều lính hỗ trợ màn phụ trên cùng một cụm chiến tuyến, tần suất hồi máu và thanh tẩy liên tục có thể tạo mật độ hiệu ứng hạt dày đặc nếu không kiểm soát.", 'bullet_sec', "• Mật Độ Hiệu Ứng Hạt Hỗ Trợ Dày Đặc:")

    add_p("22.4. Điểm Cần Khắc phục (Critical Fixes)", 'h1')
    add_p("Kiểm tra toàn bộ các nhánh kỹ năng và hào quang để bảo đảm hàm `std::clamp` hoạt động liên tục mỗi frame, ngăn ngừa tuyệt đối mọi kẽ hở tràn số sát thương.", 'bullet_prim', "▪ Khóa Chặt Biên Trần Buff Trong Mọi Tình Huống:")
    add_p("Duy trì cấu trúc đọc nhị phân có điều kiện `if (magic >= 0x4D544450)` để bảo đảm các bản lưu cũ từ thời MTDL/MTDM vẫn tiếp tục chơi bình thường mà không bị lệch byte offset.", 'bullet_sec', "• Bảo Vệ Toàn Vẹn Cấu Trúc File Lưu Nhị Phân Cũ:")

    add_p("22.5. Điểm Cần Cải tiến & Định hướng (Improvements)", 'h1')
    add_p("Bổ sung bộ lọc thẻ chuyên dụng cho 20 lính nữ màn phụ trong Tome of Lore và Deck Builder để người chơi dễ dàng quản lý và xây dựng giáo án hỗ trợ chuyên biệt.", 'bullet_prim', "▪ Tích Hợp Bộ Lọc Lính Màn Phụ Trong Codex:")
    add_p("Thiết kế thêm trang phục độc bản 3D và vũ khí phát sáng cho từng Đạo Nữ để tăng giá trị sưu tầm và cá nhân hóa đội hình chiến đấu.", 'bullet_sec', "• Cá Nhân Hóa Hiệu Ứng Visual Riêng Biệt Cho Đạo Nữ:")

    add_p("22.6. Phân tích Học thuật Cốt lõi (Root-Cause & Mathematical Equilibrium)", 'h1')
    add_p("Xác suất tích lũy chạm mốc Pity 75 lượt được tính theo công thức phân phối hình học có điều kiện: $P(\\text{Hit} \\le 74) = 1 - (1 - p)^{74}$, trong đó $p \\in [0.05, 0.20]$ tùy tầng rương. Tại nhịp $n = 75$, phân phối xác suất trúng chuyển sang biến ngẫu nhiên rời rạc có trọng số cố định: $P(\\text{Pos 4}) = 0.40$, $P(\\text{Pos 5}) = 0.35$, $P(\\text{Pos 6}) = 0.15$, $P(\\text{Pos 7}) = 0.10$. Kỳ vọng chi phí chạm Jackpot giảm thiểu độ phân tán phương sai $\\sigma^2$, ngăn chặn hoàn toàn hiện tượng 'cháy túi' của người chơi.", 'bullet_prim', "▪ Toán Học Kỳ Vọng Gacha 75 Pity & Cân Bằng Phương Sai:")
    add_p("Đạo Nữ Giả Kim sinh +320G mỗi 5.0s ($64\\text{ G/s}$) tương đương 1.8 lần mỏ vàng truyền thống nhưng chiếm dụng 1 slot lính chiến đấu giá 480G, duy trì điểm hòa vốn sau $7.5\\text{s}$ triển khai. Trần buff Damage 2.5x và Speed 2.0x ngăn chặn điểm kỳ dị trong phương trình EHP đối kháng.", 'bullet_sec', "• Cân Bằng Kinh Tế Vàng & Điểm Cân Bằng Sinh Tài Nguyên:")

    add_p("22.7. Ma trận Đánh giá Rủi ro & Kế hoạch Hành động (BETA 0.0.22)", 'h1')

    # Insert Table for Chapter 22
    tbl = doc.add_table(rows=4, cols=4)
    tbl.style = 'Normal Table'
    target_p._p.addprevious(tbl._tbl)

    headers = ['HẠNG MỤC', 'PHÂN LOẠI', 'ƯU TIÊN', 'ĐỀ XUẤT / TRẠNG THÁI XỬ LÝ']
    r_data = [
        ['Quản lý xác suất Pity 75 lượt (40/35/15/10)', 'Gacha Economy', 'HOÀN TẤT', 'Cài đặt trong `SkinShop.hpp` & `GearSystem.hpp`, lưu biến `gachaPityCounter[5]`.'],
        ['Kiểm soát trần buff (Dmg 2.5x, Spd 2.0x, Arm 300)', 'Gameplay Balance', 'HOÀN TẤT', '`std::clamp` trực tiếp trong vòng lặp cập nhật defender của `GameManager.hpp`.'],
        ['Tương thích ngược cấu trúc save `MTDP` (640 slots)', 'Data Storage', 'HOÀN TẤT', 'Đọc ghi nối tiếp 128 slot bổ sung ở cuối payload, nạp hoàn hảo save cũ `MTDO/MTDN`.']
    ]

    for c_idx, h in enumerate(headers):
        cell = tbl.rows[0].cells[c_idx]
        cell.text = h
        shd = parse_xml(f'<w:shd {nsdecls("w")} w:fill="1B365D"/>')
        cell._tc.get_or_add_tcPr().append(shd)
        for p in cell.paragraphs:
            for r in p.runs:
                r.font.name = 'Segoe UI'
                r.font.size = Pt(8.5)
                r.font.bold = True
                r.font.color.rgb = RGBColor(0xFF, 0xFF, 0xFF)

    for r_idx, row_vals in enumerate(r_data):
        row = tbl.rows[r_idx + 1]
        fill_col = "FFFFFF" if r_idx % 2 == 0 else "F8FAFC"
        for c_idx, val in enumerate(row_vals):
            cell = row.cells[c_idx]
            cell.text = val
            shd = parse_xml(f'<w:shd {nsdecls("w")} w:fill="{fill_col}"/>')
            cell._tc.get_or_add_tcPr().append(shd)
            for p in cell.paragraphs:
                for r in p.runs:
                    r.font.name = 'Segoe UI'
                    r.font.size = Pt(8.5)
                    if c_idx == 2:
                        r.font.bold = True
                        r.font.color.rgb = RGBColor(0x1B, 0x36, 0x5D)
                    else:
                        r.font.color.rgb = RGBColor(0x22, 0x22, 0x22)

    # Add space paragraph after table
    p_sp = target_p.insert_paragraph_before()
    p_sp.paragraph_format.space_before = Pt(6)
    p_sp.paragraph_format.space_after = Pt(6)

    # 5. Update Table 34 (Final conclusion)
    t34 = doc.tables[34]
    t34.cell(0, 0).text = (
        "KẾT LUẬN THẨM ĐỊNH KỸ THUẬT TỔNG THỂ (BETA 0.0.1 -> BETA 0.0.22)\n"
        "Qua 22 chu kỳ phát triển toàn diện, Human vs Undead đã chuyển hóa từ nguyên mẫu phòng thủ tuyến đơn giản thành một engine chiến thuật RTS/TD C++/OpenGL tự chủ hoàn chỉnh: Spatial Hash Grid O(N), giải kẹt De-Stuck 0.7s, Display List cho hình học đơn vị + Frustum Culling cho cả thực thể lẫn hệ thống hạt GL_QUADS, màn hình Loading Screen tiến trình khởi động (0%->100%), mô phỏng tăng tốc tới x10 (sub-stepping <= 0.025s/bước), chế độ Co-op TCP Winsock2 tối đa 10 người/phòng với mã phòng 6 ký tự, chủ phòng kiểm soát màn chơi/tốc độ và dùng chung quỹ vàng đội hình, cân bằng hỏa lực bắn đá Friendly Fire (45–50%), buff Thùng Thuốc Nổ rút tối thiểu 10% Max HP lên mục tiêu >5,000 HP, cùng nhạc nền phong cách Nhật Bản 48 ô nhịp (Miyako-bushi & Hirajoshi) và âm thanh phản hồi Hover/Click toàn giao diện.\n"
        "Tách bạch 3 phân hệ Skin Boutique (200 Skin + Hourly Gacha) — Citadel Exchange (lưới PvZ Avatar + 74 Elite Troops + 21 ShopEco + 5 Giảm giá 5–30% + 5 Cấp Rương Giáp 7-Tier Rolling với Bảo hiểm Hard Pity 75 lượt phân bổ 40/35/15/10) — Soldier Armory (khóa vũ khí, 3 Kỹ năng độc lập kiểu Kuro/HoYoverse + Traces Lv.6/14/22/30, Weighted Stat RNG chuẩn Genshin/WuWa), cơ chế tự hồi 2.5% HP/3s, bảo tồn 100% sức mạnh Làng Ngô Gia và thăng hạng toàn bộ lên SS/SSS, bổ sung 20 lính nữ màn phụ (19 Support + 1 Economy), tái cân bằng toàn diện Tier A-SSS cả 2 phe với trần buff 2.5x, sửa dứt điểm lỗi Colossus Cyclops (dậm 65k AoE chấn động + tiếng gầm buff đồng minh), mở rộng save MTDP 640 slots, màn hình Tier List D->SSS độc lập theo 3 pha trận đấu, con trỏ chuột OpenGL đa chế độ, hệ thống Mail & Điểm danh 7 Ngày (1,000,000 C/ngày) cùng cấu hình bền vững hvu_settings.cfg / MTDP.\n"
        "Việc thực hiện tuần tự Lộ trình Tái cấu trúc 3 Pha theo chuẩn ISO/IEC 25010 (tách đơn vị biên dịch CMake, bọc lưu trữ TLV+CRC32 và chuyển sang SoA + Instanced VBO + Monte-Carlo Balance Bot) sẽ đảm bảo nền tảng kỹ thuật vững chắc cho bản phát hành thương mại Beta 0.1.0."
    )
    for p in t34.cell(0, 0).paragraphs:
        for r in p.runs:
            r.font.name = 'Segoe UI'
            r.font.size = Pt(9.0)
            r.font.color.rgb = RGBColor(0x22, 0x22, 0x22)

    doc.save(docx_path)
    print(f"Successfully updated and saved {docx_path}!")

if __name__ == '__main__':
    update_evaluation_report('docs/HvU_Release_Evaluation_Report.docx')
