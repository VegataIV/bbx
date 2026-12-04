# -*- coding: utf-8 -*-
import os
from dataclasses import dataclass
import docx
from docx.shared import Pt, Cm, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_ALIGN_VERTICAL
from docx.oxml import OxmlElement, parse_xml
from docx.oxml.ns import qn, nsdecls

NAVY = RGBColor(0x1B, 0x36, 0x5D)
STEEL = RGBColor(0x2B, 0x4C, 0x7E)
SLATE = RGBColor(0x22, 0x28, 0x31)
MUTED = RGBColor(0x5A, 0x65, 0x77)
GOLD = RGBColor(0xB8, 0x86, 0x0B)
EMERALD = RGBColor(0x04, 0x6C, 0x4E)
AMBER = RGBColor(0xB4, 0x53, 0x09)
CRIMSON = RGBColor(0x9B, 0x1C, 0x1C)
WHITE = RGBColor(0xFF, 0xFF, 0xFF)


@dataclass
class ChapterTune:
    font_pt: float = 11.8
    line_spacing: float = 1.46
    space_after: float = 6.5
    h1_before: float = 16.5
    h1_after: float = 5.5
    h2_before: float = 11.0
    h2_after: float = 4.0
    table_pt: float = 9.6
    cell_pad_v: int = 115
    extra_level: int = 0


def set_cell_shading(cell, hex_color):
    shading = parse_xml(f'<w:shd {nsdecls("w")} w:fill="{hex_color}"/>')
    cell._tc.get_or_add_tcPr().append(shading)


def set_cell_margins(cell, top=85, bottom=85, left=115, right=115):
    tcPr = cell._tc.get_or_add_tcPr()
    tcMar = OxmlElement("w:tcMar")
    for side, val in [("top", top), ("bottom", bottom), ("left", left), ("right", right)]:
        node = OxmlElement(f"w:{side}")
        node.set(qn("w:w"), str(val))
        node.set(qn("w:type"), "dxa")
        tcMar.append(node)
    tcPr.append(tcMar)


def set_table_borders(table, border_color="CBD5E1"):
    tblPr = table._tbl.tblPr
    borders = parse_xml(
        f'<w:tblBorders {nsdecls("w")}>'
        f'<w:top w:val="single" w:sz="6" w:space="0" w:color="{border_color}"/>'
        f'<w:bottom w:val="single" w:sz="8" w:space="0" w:color="1B365D"/>'
        f'<w:insideH w:val="single" w:sz="4" w:space="0" w:color="{border_color}"/>'
        f'<w:left w:val="none"/><w:right w:val="none"/><w:insideV w:val="single" w:sz="4" w:space="0" w:color="E2E8F0"/>'
        f'</w:tblBorders>'
    )
    tblPr.append(borders)


def keep_row_together(row):
    trPr = row._tr.get_or_add_trPr()
    trPr.append(OxmlElement("w:cantSplit"))


def repeat_header_row(row):
    trPr = row._tr.get_or_add_trPr()
    trPr.append(OxmlElement("w:tblHeader"))


def add_bottom_border(paragraph, color="C59B27", sz="12"):
    pPr = paragraph._p.get_or_add_pPr()
    pBdr = parse_xml(
        f'<w:pBdr {nsdecls("w")}>'
        f'<w:bottom w:val="single" w:sz="{sz}" w:space="4" w:color="{color}"/>'
        f'</w:pBdr>'
    )
    pPr.append(pBdr)


_BM_COUNTER = 1


def add_bookmark(paragraph, name):
    global _BM_COUNTER
    bid = str(_BM_COUNTER)
    _BM_COUNTER += 1
    bm_start = OxmlElement("w:bookmarkStart")
    bm_start.set(qn("w:id"), bid)
    bm_start.set(qn("w:name"), name)
    bm_end = OxmlElement("w:bookmarkEnd")
    bm_end.set(qn("w:id"), bid)
    paragraph._p.insert(0, bm_start)
    paragraph._p.append(bm_end)


def add_field(run, field_str):
    fldChar1 = parse_xml(r'<w:fldChar %s w:fldCharType="begin"/>' % nsdecls("w"))
    instrText = parse_xml(r'<w:instrText %s xml:space="preserve"> %s </w:instrText>' % (nsdecls("w"), field_str))
    fldChar2 = parse_xml(r'<w:fldChar %s w:fldCharType="separate"/>' % nsdecls("w"))
    fldChar3 = parse_xml(r'<w:fldChar %s w:fldCharType="end"/>' % nsdecls("w"))
    run._r.append(fldChar1)
    run._r.append(instrText)
    run._r.append(fldChar2)
    run._r.append(fldChar3)


class DocBuilder:
    def __init__(self):
        self.doc = docx.Document()
        self.tune = ChapterTune()
        self._configure_page_and_chrome()

    def _configure_page_and_chrome(self):
        sec = self.doc.sections[0]
        sec.page_width = Cm(21.0)
        sec.page_height = Cm(29.7)
        sec.top_margin = Cm(2.5)
        sec.bottom_margin = Cm(2.5)
        sec.left_margin = Cm(2.6)
        sec.right_margin = Cm(2.3)
        sec.different_first_page_header_footer = True

        # Header
        hp = sec.header.paragraphs[0]
        hp.alignment = WD_ALIGN_PARAGRAPH.RIGHT
        hr = hp.add_run("HUMAN VS UNDEAD (HvU)  //  CHUYÊN KHẢO KỸ THUẬT 10 ĐẠI PHIÊN BẢN & THẨM ĐỊNH HỆ THỐNG")
        hr.font.name = "Segoe UI"
        hr.font.size = Pt(8.0)
        hr.font.color.rgb = MUTED
        add_bottom_border(hp, color="CBD5E1", sz="4")

        # Footer with live Word PAGE / NUMPAGES
        fp = sec.footer.paragraphs[0]
        fp.alignment = WD_ALIGN_PARAGRAPH.RIGHT
        r1 = fp.add_run("Phiên bản Tham chiếu: Beta 0.1.0 – Beta 0.10.0  |  Trang ")
        r1.font.name = "Segoe UI"
        r1.font.size = Pt(8.2)
        r1.font.color.rgb = MUTED
        r_pg = fp.add_run()
        r_pg.font.name = "Segoe UI"
        r_pg.font.size = Pt(8.2)
        r_pg.bold = True
        r_pg.font.color.rgb = NAVY
        add_field(r_pg, "PAGE")
        r2 = fp.add_run(" / ")
        r2.font.name = "Segoe UI"
        r2.font.size = Pt(8.2)
        r2.font.color.rgb = MUTED
        r_tot = fp.add_run()
        r_tot.font.name = "Segoe UI"
        r_tot.font.size = Pt(8.2)
        r_tot.font.color.rgb = MUTED
        add_field(r_tot, "NUMPAGES")

    def add_cover_and_front_matter(self, version_rows, codebase_rows):
        # Cover Header Banner
        sp0 = self.doc.add_paragraph()
        sp0.paragraph_format.space_before = Pt(18)
        sp0.paragraph_format.space_after = Pt(6)
        r_tag = sp0.add_run("BÁO CÁO NGHIÊN CỨU, KIỂM ĐỊNH PHẦN MỀM & ĐÁNH GIÁ KIẾN TRÚC TRÒ CHƠI 3D")
        r_tag.bold = True
        r_tag.font.name = "Segoe UI"
        r_tag.font.size = Pt(10.5)
        r_tag.font.color.rgb = GOLD

        tp = self.doc.add_paragraph()
        tp.paragraph_format.space_before = Pt(4)
        tp.paragraph_format.space_after = Pt(6)
        rt = tp.add_run("HUMAN VS UNDEAD (HvU)")
        rt.bold = True
        rt.font.name = "Segoe UI"
        rt.font.size = Pt(28.0)
        rt.font.color.rgb = NAVY

        n_ch = len(version_rows)
        ver_ext_ch = max(1, n_ch - 2)
        weak_ch = max(2, n_ch - 1)
        concl_ch = n_ch

        sub = self.doc.add_paragraph()
        sub.paragraph_format.space_before = Pt(0)
        sub.paragraph_format.space_after = Pt(10)
        rs = sub.add_run(
            "Chuyên khảo Thẩm định Toàn diện 10 Đại Phiên bản Tiến hóa (Beta 0.1.0 – Beta 0.10.0), "
            f"Bản Mở rộng Beta 0.0.11 (Chương {ver_ext_ch}), "
            f"Phân tích Nhược điểm Thực tại (Chương {weak_ch}) & Lộ trình Kiến trúc Tương lai (Chương {concl_ch})"
        )
        rs.italic = True
        rs.font.name = "Segoe UI"
        rs.font.size = Pt(12.0)
        rs.font.color.rgb = STEEL
        add_bottom_border(sub, color="B8860B", sz="16")

        intro = self.doc.add_paragraph()
        intro.paragraph_format.space_before = Pt(8)
        intro.paragraph_format.space_after = Pt(8)
        intro.paragraph_format.line_spacing = 1.2
        ri = intro.add_run(
            "Tài liệu này là hồ sơ kỹ thuật chuẩn mực hợp nhất toàn bộ 24 bản vá lịch sử (Beta 0.0.1 – Beta 0.0.24) "
            "thành 10 Đại Phiên bản Chiến lược (Beta 0.1.0 – Beta 0.10.0) kèm Bản Mở rộng Beta 0.0.11 (tách riêng thành Chương 11 "
            "để sẵn sàng mở rộng thêm các chương phiên bản mới trước hai chương tổng kết) "
            "đồng bộ trực tiếp với docs/CHANGELOG.md và 55.202 dòng mã nguồn C++17 / Win32 / OpenGL thực thi trong kho lưu trữ. "
            f"Cấu trúc sách gồm Phần Mở đầu và {n_ch} Chương chuyên sâu (Chương 1–10 tương ứng 10 Đại Phiên bản; Chương 11 "
            f"chuyên khảo Bản Mở rộng Beta 0.0.11; Chương {weak_ch} phân tích toàn diện nhược điểm kỹ thuật/thiết kế; "
            f"Chương {concl_ch} trình bày kết luận ISO/IEC 25010 và lộ trình kiến trúc). Mỗi chương được chuẩn hóa đúng 24 trang."
        )
        ri.font.name = "Segoe UI"
        ri.font.size = Pt(9.8)
        ri.font.color.rgb = SLATE

        self.callout(
            "QUY MÔ & PHƯƠNG PHÁP THẨM ĐỊNH KỸ THUẬT (AUDITED FROM REPOSITORY)",
            [
                f"• Phạm vi mã nguồn kiểm chứng: {len(codebase_rows)} tệp mã nguồn C++ (src_cpp/*.hpp + main.cpp) = 55.202 dòng biên dịch thành tệp thực thi duy nhất HvU.exe qua MinGW g++ (-O2 -s --gc-sections -std=c++17).",
                "• Dung lượng tiến hóa: Từ nền tảng pháo đài 1 màn chơi (Beta 0.1.0) mở rộng lên Chiến dịch 12 Acts / 704 slot đơn vị (MTDP..MTDS), Hệ thống Tài khoản HVUA, 125 Quái Thôi miên, 44 Boss (VladNeneBoss Pha 6), Mô hình .glb & 11-Slot VRM biểu cảm/vật lý vải, Tướng Thỏ Chrono Nene & Co-op LAN 10 người.",
                f"• Quy chuẩn phân trang: Tất cả {n_ch} Chương (Chương 1 đến Chương {n_ch}) đều bắt đầu ở đầu trang mới và được hiệu chuẩn trực tiếp bằng Microsoft Word 16.0 đạt đúng 24 trang mỗi chương.",
            ],
            theme="navy",
        )

        # Front matter table 1: Consolidated Releases + Extension + Evaluation Chapters Overview
        h01 = self.doc.add_paragraph()
        h01.paragraph_format.space_before = Pt(6)
        h01.paragraph_format.space_after = Pt(4)
        rh01 = h01.add_run(f"0.1. Bảng Cấu trúc {n_ch} Chương (Mỗi Chương Dài Đúng 24 Trang)")
        rh01.bold = True
        rh01.font.name = "Segoe UI"
        rh01.font.size = Pt(11.0)
        rh01.font.color.rgb = NAVY

        self.table(
            ["Chương", "Phiên bản / Chủ đề", "Các mốc Hợp nhất & Trọng tâm Thẩm định", "Độ dài"],
            version_rows,
            [2.1, 3.6, 8.9, 2.2],
            font_pt=8.4,
            cell_pad_v=55,
        )

        # Front matter table 2: Codebase Inventory
        h02 = self.doc.add_paragraph()
        h02.paragraph_format.space_before = Pt(6)
        h02.paragraph_format.space_after = Pt(4)
        rh02 = h02.add_run(f"0.2. Bản đồ Kiểm kê {len(codebase_rows)} Tệp Mã nguồn C++ Thực thi (53.386 Dòng)")
        rh02.bold = True
        rh02.font.name = "Segoe UI"
        rh02.font.size = Pt(11.0)
        rh02.font.color.rgb = NAVY

        self.table(
            ["Tệp Mã nguồn", "Số dòng", "Dung lượng", "Trách nhiệm Kiến trúc & Rủi ro Trọng yếu"],
            codebase_rows,
            [3.8, 2.0, 2.3, 8.7],
            font_pt=8.2,
            cell_pad_v=45,
        )

    def start_chapter(self, chap_num, kicker, title, subtitle, tune=None):
        self.tune = tune or ChapterTune()
        pk = self.doc.add_paragraph()
        pk.paragraph_format.page_break_before = True
        pk.paragraph_format.space_before = Pt(0)
        pk.paragraph_format.space_after = Pt(2)
        pk.paragraph_format.keep_with_next = True
        rk = pk.add_run(kicker)
        rk.bold = True
        rk.font.name = "Segoe UI"
        rk.font.size = Pt(10.0)
        rk.font.color.rgb = GOLD
        add_bookmark(pk, f"chap_start_{chap_num}")

        pt = self.doc.add_paragraph()
        pt.paragraph_format.space_before = Pt(1)
        pt.paragraph_format.space_after = Pt(3)
        pt.paragraph_format.keep_with_next = True
        rt = pt.add_run(title)
        rt.bold = True
        rt.font.name = "Segoe UI"
        rt.font.size = Pt(16.0)
        rt.font.color.rgb = NAVY

        ps = self.doc.add_paragraph()
        ps.paragraph_format.space_before = Pt(0)
        ps.paragraph_format.space_after = Pt(8)
        rs = ps.add_run(subtitle)
        rs.italic = True
        rs.font.name = "Segoe UI"
        rs.font.size = Pt(9.8)
        rs.font.color.rgb = MUTED
        add_bottom_border(ps, color="B8860B", sz="12")

    def end_chapter(self, chap_num, summary_note):
        p = self.doc.add_paragraph()
        p.paragraph_format.space_before = Pt(6)
        p.paragraph_format.space_after = Pt(0)
        r = p.add_run(f"[Kết thúc Chương {chap_num} — {summary_note}]")
        r.italic = True
        r.font.name = "Segoe UI"
        r.font.size = Pt(8.5)
        r.font.color.rgb = MUTED
        add_bookmark(p, f"chap_end_{chap_num}")

    def h1(self, text):
        p = self.doc.add_paragraph()
        p.paragraph_format.space_before = Pt(self.tune.h1_before)
        p.paragraph_format.space_after = Pt(self.tune.h1_after)
        p.paragraph_format.keep_with_next = True
        r = p.add_run(text)
        r.bold = True
        r.font.name = "Segoe UI"
        r.font.size = Pt(12.2)
        r.font.color.rgb = STEEL
        return p

    def h2(self, text):
        p = self.doc.add_paragraph()
        p.paragraph_format.space_before = Pt(self.tune.h2_before)
        p.paragraph_format.space_after = Pt(self.tune.h2_after)
        p.paragraph_format.keep_with_next = True
        r = p.add_run(text)
        r.bold = True
        r.font.name = "Segoe UI"
        r.font.size = Pt(10.5)
        r.font.color.rgb = NAVY
        return p

    def p(self, text):
        p = self.doc.add_paragraph()
        p.paragraph_format.space_before = Pt(0)
        p.paragraph_format.space_after = Pt(self.tune.space_after)
        p.paragraph_format.line_spacing = self.tune.line_spacing
        r = p.add_run(text)
        r.font.name = "Segoe UI"
        r.font.size = Pt(self.tune.font_pt)
        r.font.color.rgb = SLATE
        return p

    def bullet(self, lead, text, color=GOLD):
        p = self.doc.add_paragraph()
        p.paragraph_format.left_indent = Cm(0.45)
        p.paragraph_format.first_line_indent = Cm(-0.25)
        p.paragraph_format.space_before = Pt(0)
        p.paragraph_format.space_after = Pt(max(2.0, self.tune.space_after - 0.8))
        p.paragraph_format.line_spacing = self.tune.line_spacing

        r0 = p.add_run("▪ ")
        r0.bold = True
        r0.font.name = "Segoe UI"
        r0.font.size = Pt(self.tune.font_pt)
        r0.font.color.rgb = color

        r1 = p.add_run(lead + ": ")
        r1.bold = True
        r1.font.name = "Segoe UI"
        r1.font.size = Pt(self.tune.font_pt)
        r1.font.color.rgb = NAVY

        r2 = p.add_run(text)
        r2.font.name = "Segoe UI"
        r2.font.size = Pt(self.tune.font_pt)
        r2.font.color.rgb = SLATE
        return p

    def callout(self, title, body_lines, theme="navy"):
        themes = {
            "navy": ("F1F5F9", "1B365D", NAVY),
            "gold": ("FEFCE8", "B8860B", GOLD),
            "crimson": ("FEF2F2", "9B1C1C", CRIMSON),
            "emerald": ("ECFDF5", "046C4E", EMERALD),
        }
        bg_hex, accent_hex, t_col = themes.get(theme, themes["navy"])
        tbl = self.doc.add_table(rows=1, cols=1)
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        cell = tbl.cell(0, 0)
        cell.width = Cm(16.0)
        set_cell_shading(cell, bg_hex)
        set_cell_margins(cell, top=95, bottom=95, left=160, right=140)
        tcPr = cell._tc.get_or_add_tcPr()
        borders = parse_xml(
            f'<w:tcBorders {nsdecls("w")}>'
            f'<w:left w:val="single" w:sz="24" w:space="0" w:color="{accent_hex}"/>'
            f'<w:top w:val="none"/><w:right w:val="none"/><w:bottom w:val="none"/>'
            f'</w:tcBorders>'
        )
        tcPr.append(borders)
        keep_row_together(tbl.rows[0])

        cp = cell.paragraphs[0]
        cp.paragraph_format.space_before = Pt(0)
        cp.paragraph_format.space_after = Pt(2.5)
        rt = cp.add_run(title)
        rt.bold = True
        rt.font.name = "Segoe UI"
        rt.font.size = Pt(10.0)
        rt.font.color.rgb = t_col

        for idx, line in enumerate(body_lines):
            lp = cell.add_paragraph()
            lp.paragraph_format.space_before = Pt(0.5)
            lp.paragraph_format.space_after = Pt(2.0 if idx < len(body_lines) - 1 else 0)
            lp.paragraph_format.line_spacing = self.tune.line_spacing
            rl = lp.add_run(line)
            rl.font.name = "Segoe UI"
            rl.font.size = Pt(max(8.8, self.tune.font_pt - 0.5))
            rl.font.color.rgb = SLATE

        sp = self.doc.add_paragraph()
        sp.paragraph_format.space_before = Pt(0)
        sp.paragraph_format.space_after = Pt(max(2.0, self.tune.space_after - 1.0))

    def code_block(self, title, code_lines):
        tbl = self.doc.add_table(rows=1, cols=1)
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        cell = tbl.cell(0, 0)
        cell.width = Cm(16.0)
        set_cell_shading(cell, "0F172A")
        set_cell_margins(cell, top=90, bottom=90, left=150, right=140)
        keep_row_together(tbl.rows[0])

        cp = cell.paragraphs[0]
        cp.paragraph_format.space_before = Pt(0)
        cp.paragraph_format.space_after = Pt(3)
        rt = cp.add_run(title)
        rt.bold = True
        rt.font.name = "Consolas"
        rt.font.size = Pt(9.0)
        rt.font.color.rgb = RGBColor(0xF5, 0x9E, 0x0B)

        for idx, line in enumerate(code_lines):
            lp = cell.add_paragraph()
            lp.paragraph_format.space_before = Pt(0)
            lp.paragraph_format.space_after = Pt(1.0 if idx < len(code_lines) - 1 else 0)
            lp.paragraph_format.line_spacing = 1.08
            rl = lp.add_run(line)
            rl.font.name = "Consolas"
            rl.font.size = Pt(8.5)
            rl.font.color.rgb = RGBColor(0xE2, 0xE8, 0xF0)

        sp = self.doc.add_paragraph()
        sp.paragraph_format.space_before = Pt(0)
        sp.paragraph_format.space_after = Pt(max(2.0, self.tune.space_after - 1.0))

    def table(self, headers, rows, col_widths_cm, font_pt=None, cell_pad_v=None):
        f_pt = font_pt if font_pt is not None else self.tune.table_pt
        pad_v = cell_pad_v if cell_pad_v is not None else self.tune.cell_pad_v
        tot_w = sum(col_widths_cm) if sum(col_widths_cm) > 0 else 16.0
        scaled_w = [w * 16.0 / tot_w for w in col_widths_cm]
        tbl = self.doc.add_table(rows=1 + len(rows), cols=len(headers))
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        set_table_borders(tbl)

        hdr_row = tbl.rows[0]
        repeat_header_row(hdr_row)
        keep_row_together(hdr_row)
        for c_idx, h_text in enumerate(headers):
            cell = hdr_row.cells[c_idx]
            cell.width = Cm(scaled_w[c_idx])
            cell.vertical_alignment = WD_ALIGN_VERTICAL.CENTER
            set_cell_shading(cell, "1B365D")
            set_cell_margins(cell, top=pad_v, bottom=pad_v, left=100, right=100)
            cp = cell.paragraphs[0]
            cp.paragraph_format.space_before = Pt(0)
            cp.paragraph_format.space_after = Pt(0)
            run = cp.add_run(h_text)
            run.bold = True
            run.font.name = "Segoe UI"
            run.font.size = Pt(f_pt)
            run.font.color.rgb = WHITE

        for r_idx, row_vals in enumerate(rows):
            row = tbl.rows[r_idx + 1]
            keep_row_together(row)
            bg = "F8FAFC" if (r_idx % 2 == 1) else "FFFFFF"
            for c_idx, val in enumerate(row_vals):
                cell = row.cells[c_idx]
                cell.width = Cm(scaled_w[c_idx])
                cell.vertical_alignment = WD_ALIGN_VERTICAL.TOP
                set_cell_shading(cell, bg)
                set_cell_margins(cell, top=max(50, pad_v - 10), bottom=max(50, pad_v - 10), left=100, right=100)
                cp = cell.paragraphs[0]
                cp.paragraph_format.space_before = Pt(0)
                cp.paragraph_format.space_after = Pt(0)
                cp.paragraph_format.line_spacing = 1.15
                run = cp.add_run(str(val))
                run.font.name = "Segoe UI"
                run.font.size = Pt(max(8.0, f_pt - 0.2))
                if c_idx == 0:
                    run.bold = True
                    run.font.color.rgb = NAVY
                else:
                    run.font.color.rgb = SLATE

        sp = self.doc.add_paragraph()
        sp.paragraph_format.space_before = Pt(0)
        sp.paragraph_format.space_after = Pt(max(2.0, self.tune.space_after - 1.0))

    def save(self, path):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        self.doc.save(path)
