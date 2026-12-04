#pragma once

#include "Common.hpp"
#include <windows.h>
#include <string>
#include <string_view>
#include <vector>

namespace MedievalTD {

class UIRenderer {
private:
    static inline GLuint s_fontSmall = 0;
    static inline GLuint s_fontBody = 0;
    static inline GLuint s_fontRegular = 0;
    static inline GLuint s_fontLarge = 0;
    static inline GLuint s_fontTitle = 0;
    static inline int s_charWidth[5][96]{};
    static inline bool s_fontsInitialized = false;
    static inline GLuint s_logoTex = 0;
    static inline bool s_logoInitAttempted = false;

    static void ensureAppLogoTexture() {
        if (s_logoInitAttempted) return;
        s_logoInitAttempted = true;

        HINSTANCE hInst = GetModuleHandleW(NULL);
        const int sz = 128;
        HICON hIcon = (HICON)LoadImageW(hInst, MAKEINTRESOURCEW(1), IMAGE_ICON, sz, sz, LR_DEFAULTCOLOR);
        if (!hIcon) return;

        ICONINFO ii{};
        if (!GetIconInfo(hIcon, &ii)) {
            DestroyIcon(hIcon);
            return;
        }

        if (ii.hbmColor) {
            HDC hdc = CreateCompatibleDC(NULL);
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = sz;
            bmi.bmiHeader.biHeight = -sz; // Top-down RGBA layout for OpenGL quad
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            std::vector<uint8_t> pixels(sz * sz * 4, 0);
            if (GetDIBits(hdc, ii.hbmColor, 0, sz, pixels.data(), &bmi, DIB_RGB_COLORS)) {
                for (size_t i = 0; i < pixels.size(); i += 4) {
                    std::swap(pixels[i], pixels[i + 2]); // BGRA -> RGBA
                }
                glGenTextures(1, &s_logoTex);
                glBindTexture(GL_TEXTURE_2D, s_logoTex);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, sz, sz, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
                glBindTexture(GL_TEXTURE_2D, 0);
            }
            DeleteDC(hdc);
        }

        if (ii.hbmColor) DeleteObject(ii.hbmColor);
        if (ii.hbmMask) DeleteObject(ii.hbmMask);
        DestroyIcon(hIcon);
    }

public:
    static inline void (*s_onUiHoverFn)(uint32_t) = nullptr;
    static inline void (*s_onUiClickFn)() = nullptr;
    static inline uint32_t s_lastHoverKey = 0;

    static void notifyHover(uint32_t key) {
        if (key == 0) {
            s_lastHoverKey = 0;
            return;
        }
        if (s_lastHoverKey != key) {
            s_lastHoverKey = key;
            if (s_onUiHoverFn) s_onUiHoverFn(key);
        }
    }

    static void notifyClick() {
        if (s_onUiClickFn) s_onUiClickFn();
    }

    static void initFonts(HDC hDC) {
        if (s_fontsInitialized || !hDC) return;

        // Font 0: Small (13px Semibold) - Clean & crisp for badges and labels
        HFONT hFontSm = CreateFontA(
            -13, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_SWISS, "Segoe UI"
        );
        SelectObject(hDC, hFontSm);
        GetCharWidth32A(hDC, 32, 127, s_charWidth[0]);
        s_fontSmall = glGenLists(96);
        wglUseFontBitmapsA(hDC, 32, 96, s_fontSmall);
        DeleteObject(hFontSm);

        // Font 1: Body (15px Normal) - Easy-on-the-eyes clean prose for Codex & Lore
        HFONT hFontBd = CreateFontA(
            -15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_SWISS, "Segoe UI"
        );
        SelectObject(hDC, hFontBd);
        GetCharWidth32A(hDC, 32, 127, s_charWidth[1]);
        s_fontBody = glGenLists(96);
        wglUseFontBitmapsA(hDC, 32, 96, s_fontBody);
        DeleteObject(hFontBd);

        // Font 2: Regular (18px) - High legibility for HUD and buttons
        HFONT hFontReg = CreateFontA(
            -18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_SWISS, "Segoe UI"
        );
        SelectObject(hDC, hFontReg);
        GetCharWidth32A(hDC, 32, 127, s_charWidth[2]);
        s_fontRegular = glGenLists(96);
        wglUseFontBitmapsA(hDC, 32, 96, s_fontRegular);
        DeleteObject(hFontReg);

        // Font 3: Large (24px) - For story subtitles and dialogues
        HFONT hFontLg = CreateFontA(
            -24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_SWISS, "Segoe UI"
        );
        SelectObject(hDC, hFontLg);
        GetCharWidth32A(hDC, 32, 127, s_charWidth[3]);
        s_fontLarge = glGenLists(96);
        wglUseFontBitmapsA(hDC, 32, 96, s_fontLarge);
        DeleteObject(hFontLg);

        // Font 4: Title (34px) - Big medieval headers
        HFONT hFontTl = CreateFontA(
            -34, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_SWISS, "Segoe UI"
        );
        SelectObject(hDC, hFontTl);
        GetCharWidth32A(hDC, 32, 127, s_charWidth[4]);
        s_fontTitle = glGenLists(96);
        wglUseFontBitmapsA(hDC, 32, 96, s_fontTitle);
        DeleteObject(hFontTl);

        s_fontsInitialized = true;
    }

    static void cleanupFonts() {
        if (s_fontsInitialized) {
            if (s_fontSmall) glDeleteLists(s_fontSmall, 96);
            if (s_fontBody) glDeleteLists(s_fontBody, 96);
            if (s_fontRegular) glDeleteLists(s_fontRegular, 96);
            if (s_fontLarge) glDeleteLists(s_fontLarge, 96);
            if (s_fontTitle) glDeleteLists(s_fontTitle, 96);
            s_fontSmall = s_fontBody = s_fontRegular = s_fontLarge = s_fontTitle = 0;
            s_fontsInitialized = false;
        }
        if (s_logoTex) {
            glDeleteTextures(1, &s_logoTex);
            s_logoTex = 0;
        }
        s_logoInitAttempted = false;
    }

    static void drawAppLogo(float x, float y, float size) {
        ensureAppLogoTexture();
        if (!s_logoTex) return;

        glEnable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindTexture(GL_TEXTURE_2D, s_logoTex);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(x + size, y);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(x + size, y + size);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(x, y + size);
        glEnd();
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
    }

    static void drawRect(float x, float y, float w, float h, Color4 col, bool outline = false, Color4 outlineCol = Color4(1, 1, 1, 1)) {
        glColor4f(col.r, col.g, col.b, col.a);
        glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
        glEnd();

        if (outline) {
            glColor4f(outlineCol.r, outlineCol.g, outlineCol.b, outlineCol.a);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(x, y);
            glVertex2f(x + w, y);
            glVertex2f(x + w, y + h);
            glVertex2f(x, y + h);
            glEnd();
        }
    }

    static void drawMeter(float x, float y, float w, float h, float pct, Color4 fillCol, Color4 bgCol = Color4(0.1f, 0.1f, 0.15f, 0.85f)) {
        drawRect(x, y, w, h, bgCol, true, Color4(0.5f, 0.5f, 0.6f, 0.8f));
        pct = std::max(0.0f, std::min(1.0f, pct));
        if (pct > 0.001f) {
            drawRect(x + 2, y + 2, (w - 4) * pct, h - 4, fillCol);
        }
    }

    // High readability TrueType raster string with drop shadow
    static std::string sanitizeAscii(std::string_view input) {
        std::string out;
        out.reserve(input.size());
        for (size_t i = 0; i < input.size(); ) {
            unsigned char c = (unsigned char)input[i];
            if (c == 0xE2 && i + 2 < input.size()) {
                unsigned char c1 = (unsigned char)input[i + 1];
                unsigned char c2 = (unsigned char)input[i + 2];
                if (c1 == 0x9A && c2 == 0x94) { // Crossed swords
                    i += 3;
                    continue;
                } else if (c1 == 0x80 && c2 == 0x94) { // Em dash
                    out += "-";
                    i += 3;
                    continue;
                } else if (c1 == 0x96 && c2 == 0xB2) { // Up arrow
                    out += "^";
                    i += 3;
                    continue;
                } else if (c1 == 0x96 && c2 == 0xBC) { // Down arrow
                    out += "v";
                    i += 3;
                    continue;
                }
            } else if (c == 0xC2 && i + 1 < input.size()) {
                unsigned char c1 = (unsigned char)input[i + 1];
                if (c1 == 0xB0) { // Degree
                    out += " deg";
                    i += 2;
                    continue;
                } else if (c1 == 0xB1) { // Plus-minus
                    out += "+/-";
                    i += 2;
                    continue;
                }
            }
            if ((c >= 32 && c <= 126) || c == '\n') {
                out += (char)c;
                i++;
            } else {
                i++; // Skip non-printable or unsupported byte
            }
        }
        return out;
    }

    static bool isPureAsciiSingleLine(std::string_view sv) {
        for (unsigned char c : sv) {
            if (c < 32 || c > 126) return false;
        }
        return true;
    }

    static int pickFontSlot(float size) {
        if (size <= 11.2f) return 0; // s_fontSmall (13px Semibold)
        if (size <= 13.0f) return 1; // s_fontBody  (15px Normal)
        if (size < 21.0f)  return 2; // s_fontRegular (18px Semibold)
        if (size < 28.0f)  return 3; // s_fontLarge (24px Bold)
        return 4;                    // s_fontTitle (34px ExtraBold)
    }

#if defined(__GNUC__)
    __attribute__((noinline))
#endif
    static float getStringWidth(std::string_view str, float size) {
        if (str.empty()) return 0.0f;
        if (isPureAsciiSingleLine(str)) {
            if (s_fontsInitialized) {
                int fIdx = pickFontSlot(size);
                int pxSum = 0;
                for (unsigned char c : str) {
                    pxSum += s_charWidth[fIdx][c - 32];
                }
                return (float)pxSum;
            }
            float w = 0.0f;
            for (char c : str) {
                if (c == ' ' || c == '.' || c == ':' || c == '\'' || c == '|' || c == 'i' || c == 'l') w += size * 0.34f;
                else if (c == 'm' || c == 'w' || c == 'M' || c == 'W' || c == '@') w += size * 0.78f;
                else if (c >= 'A' && c <= 'Z') w += size * 0.62f;
                else w += size * 0.52f;
            }
            return w;
        }
        std::string clean = sanitizeAscii(str);
        if (s_fontsInitialized) {
            int fIdx = pickFontSlot(size);
            int pxSum = 0;
            for (unsigned char c : clean) {
                if (c >= 32 && c <= 127) pxSum += s_charWidth[fIdx][c - 32];
            }
            return (float)pxSum;
        }
        float w = 0.0f;
        for (char c : clean) {
            if (c == ' ' || c == '.' || c == ':' || c == '\'' || c == '|' || c == 'i' || c == 'l') w += size * 0.34f;
            else if (c == 'm' || c == 'w' || c == 'M' || c == 'W' || c == '@') w += size * 0.78f;
            else if (c >= 'A' && c <= 'Z') w += size * 0.62f;
            else w += size * 0.52f;
        }
        return w;
    }

#if defined(__GNUC__)
    __attribute__((noinline))
#endif
    static void drawStringCentered(std::string_view str, float centerX, float y, float size, Color4 col) {
        float w = getStringWidth(str, size);
        drawString(str, centerX - w * 0.5f, y, size, col);
    }

    static std::vector<std::string> wrapTextLines(std::string_view rawStr, float maxWidth, float size) {
        std::vector<std::string> lines;
        std::string clean = sanitizeAscii(rawStr);
        if (clean.empty()) return lines;

        size_t pStart = 0;
        while (pStart < clean.size()) {
            size_t nl = clean.find('\n', pStart);
            if (nl == std::string::npos) nl = clean.size();
            size_t wStart = pStart;
            std::string current;
            while (wStart < nl) {
                while (wStart < nl && (clean[wStart] == ' ' || clean[wStart] == '\t' || clean[wStart] == '\r')) ++wStart;
                if (wStart >= nl) break;
                size_t wEnd = wStart;
                while (wEnd < nl && clean[wEnd] != ' ' && clean[wEnd] != '\t' && clean[wEnd] != '\r') ++wEnd;
                std::string word = clean.substr(wStart, wEnd - wStart);
                wStart = wEnd;
                std::string candidate = current.empty() ? word : (current + " " + word);
                if (!current.empty() && getStringWidth(candidate, size) > maxWidth) {
                    lines.push_back(current);
                    current = word;
                } else {
                    current = candidate;
                }
            }
            if (!current.empty()) lines.push_back(current);
            pStart = nl + 1;
        }
        return lines;
    }

#if defined(__GNUC__)
    __attribute__((noinline))
#endif
    static float drawWrappedString(std::string_view rawStr, float x, float y, float maxWidth, float size, Color4 col, float lineHeightMult = 1.42f) {
        auto lines = wrapTextLines(rawStr, maxWidth, size);
        float lineH = size * lineHeightMult;
        float curY = y;
        for (const auto& line : lines) {
            drawString(line, x, curY, size, col);
            curY += lineH;
        }
        return (float)lines.size() * lineH;
    }

#if defined(__GNUC__)
    __attribute__((noinline))
#endif
    static void drawString(std::string_view rawStr, float x, float y, float size, Color4 col) {
        if (rawStr.empty()) return;
        if (s_fontsInitialized && isPureAsciiSingleLine(rawStr)) {
            int fIdx = pickFontSlot(size);
            static constexpr float kYOff[5] = { 11.0f, 13.0f, 15.0f, 19.0f, 26.0f };
            GLuint bases[5] = { s_fontSmall, s_fontBody, s_fontRegular, s_fontLarge, s_fontTitle };
            GLuint listBase = bases[fIdx];
            float yOffset = kYOff[fIdx];

            glDisable(GL_LIGHTING);
            glDisable(GL_DEPTH_TEST);
            glListBase(listBase - 32);

            float lum = 0.299f * col.r + 0.587f * col.g + 0.114f * col.b;
            if (lum > 0.42f) {
                glColor4f(0.0f, 0.0f, 0.0f, col.a * 0.60f);
                glRasterPos2f(x + 1.0f, y + yOffset + 1.0f);
                glCallLists((GLsizei)rawStr.size(), GL_UNSIGNED_BYTE, rawStr.data());
            }

            glColor4f(col.r, col.g, col.b, col.a);
            glRasterPos2f(x, y + yOffset);
            glCallLists((GLsizei)rawStr.size(), GL_UNSIGNED_BYTE, rawStr.data());
            return;
        }
        std::string str = sanitizeAscii(rawStr);
        if (str.empty()) return;

        // Split into lines if contains '\n'
        if (str.find('\n') != std::string::npos) {
            size_t start = 0;
            float curY = y;
            float lineH = size * 1.35f;
            while (start < str.size()) {
                size_t nl = str.find('\n', start);
                if (nl == std::string::npos) nl = str.size();
                drawString(std::string_view(str).substr(start, nl - start), x, curY, size, col);
                curY += lineH;
                start = nl + 1;
            }
            return;
        }

        if (s_fontsInitialized) {
            int fIdx = pickFontSlot(size);
            static constexpr float kYOff[5] = { 11.0f, 13.0f, 15.0f, 19.0f, 26.0f };
            GLuint bases[5] = { s_fontSmall, s_fontBody, s_fontRegular, s_fontLarge, s_fontTitle };
            GLuint listBase = bases[fIdx];
            float yOffset = kYOff[fIdx];

            glDisable(GL_LIGHTING);
            glDisable(GL_DEPTH_TEST);
            glListBase(listBase - 32);

            // Only draw dark drop-shadow behind bright text; dark ink stays razor-sharp single-pass!
            float lum = 0.299f * col.r + 0.587f * col.g + 0.114f * col.b;
            if (lum > 0.42f) {
                glColor4f(0.0f, 0.0f, 0.0f, col.a * 0.60f);
                glRasterPos2f(x + 1.0f, y + yOffset + 1.0f);
                glCallLists((GLsizei)str.length(), GL_UNSIGNED_BYTE, str.c_str());
            }

            // Crisp Foreground Text
            glColor4f(col.r, col.g, col.b, col.a);
            glRasterPos2f(x, y + yOffset);
            glCallLists((GLsizei)str.length(), GL_UNSIGNED_BYTE, str.c_str());
            return;
        }

        // Fallback Vector / Bitmap Character Renderer
        drawFallbackString(str, x, y, size, col);
    }

private:
    static void drawFallbackString(const std::string& str, float x, float y, float size, Color4 col) {
        float cx = x;
        float spacing = size * 0.72f;
        for (char c : str) {
            if (c == ' ') {
                cx += spacing * 0.6f;
            } else {
                drawFallbackChar(c, cx, y, size, col);
                cx += spacing;
            }
        }
    }

    static void drawFallbackChar(char c, float x, float y, float size, Color4 col) {
        // High-contrast block fallback with shadow
        glColor4f(0, 0, 0, col.a * 0.8f);
        drawCharQuads(c, x + 1, y + 1, size);
        glColor4f(col.r, col.g, col.b, col.a);
        drawCharQuads(c, x, y, size);
    }

    static void drawCharQuads(char c, float x, float y, float size) {
        static const uint8_t font[95][7] = {
            {0,0,0,0,0,0,0},       // ' '
            {4,4,4,4,4,0,4},       // '!'
            {10,10,10,0,0,0,0},    // '"'
            {10,10,31,10,31,10,10},// '#'
            {4,15,20,14,5,30,4},   // '$'
            {24,25,2,4,8,19,3},    // '%'
            {8,20,20,10,21,18,13}, // '&'
            {4,4,8,0,0,0,0},       // '''
            {2,4,8,8,8,4,2},       // '('
            {8,4,2,2,2,4,8},       // ')'
            {0,4,21,14,21,4,0},    // '*'
            {0,4,4,31,4,4,0},      // '+'
            {0,0,0,0,4,4,8},       // ','
            {0,0,0,31,0,0,0},      // '-'
            {0,0,0,0,0,4,4},       // '.'
            {0,1,2,4,8,16,0},      // '/'
            {14,17,19,21,25,17,14},// '0'
            {4,12,4,4,4,4,14},     // '1'
            {14,17,1,2,4,8,31},    // '2'
            {31,2,4,2,1,17,14},    // '3'
            {2,6,10,18,31,2,2},    // '4'
            {31,16,30,1,1,17,14},  // '5'
            {6,8,16,30,17,17,14},  // '6'
            {31,1,2,4,8,8,8},      // '7'
            {14,17,17,14,17,17,14},// '8'
            {14,17,17,15,1,2,12},  // '9'
            {0,4,4,0,4,4,0},       // ':'
            {0,4,4,0,4,4,8},       // ';'
            {1,2,4,8,4,2,1},       // '<'
            {0,0,31,0,31,0,0},     // '='
            {8,4,2,1,2,4,8},       // '>'
            {14,17,1,2,4,0,4},     // '?'
            {14,17,21,21,29,16,14},// '@'
            {14,17,17,31,17,17,17},// 'A'
            {30,17,17,30,17,17,30},// 'B'
            {14,17,16,16,16,17,14},// 'C'
            {28,18,17,17,17,18,28},// 'D'
            {31,16,16,30,16,16,31},// 'E'
            {31,16,16,30,16,16,16},// 'F'
            {14,17,16,23,17,17,15},// 'G'
            {17,17,17,31,17,17,17},// 'H'
            {14,4,4,4,4,4,14},     // 'I'
            {7,2,2,2,2,18,12},     // 'J'
            {17,18,20,24,20,18,17},// 'K'
            {16,16,16,16,16,16,31},// 'L'
            {17,27,21,21,17,17,17},// 'M'
            {17,17,25,21,19,17,17},// 'N'
            {14,17,17,17,17,17,14},// 'O'
            {30,17,17,30,16,16,16},// 'P'
            {14,17,17,17,21,18,13},// 'Q'
            {30,17,17,30,20,18,17},// 'R'
            {15,16,16,14,1,1,30},  // 'S'
            {31,4,4,4,4,4,4},      // 'T'
            {17,17,17,17,17,17,14},// 'U'
            {17,17,17,17,17,10,4}, // 'V'
            {17,17,17,21,21,27,17},// 'W'
            {17,17,10,4,10,17,17}, // 'X'
            {17,17,10,4,4,4,4},    // 'Y'
            {31,1,2,4,8,16,31}     // 'Z'
        };

        char uc = (c >= 'a' && c <= 'z') ? (c - 'a' + 'A') : c;
        if (uc < 32 || uc > 90) return;
        int idx = uc - 32;

        float pw = size / 5.2f;
        float ph = size / 7.2f;

        glBegin(GL_QUADS);
        for (int row = 0; row < 7; row++) {
            uint8_t bits = font[idx][row];
            for (int colBit = 0; colBit < 5; colBit++) {
                if (bits & (16 >> colBit)) {
                    float px = x + colBit * pw;
                    float py = y + row * ph;
                    glVertex2f(px, py);
                    glVertex2f(px + pw, py);
                    glVertex2f(px + pw, py + ph);
                    glVertex2f(px, py + ph);
                }
            }
        }
        glEnd();
    }
};

// Crisp Gacha Material & Drop Shape Renderer (GACHA / CITADEL / FORGE style!)
// Special negative ids: -1=Coins, -2=Hero EXP, -3=Enhance Stones, -4=Forge Dust, -5=Gacha Gear Armor
inline void DrawGachaItemShapeIcon(int matId, float cx, float cy, float r, const Color4& rarCol) {
    glDisable(GL_TEXTURE_2D);
    auto drawCircle = [](float x, float y, float rad, const Color4& col, int segs = 16) {
        glColor4f(col.r, col.g, col.b, col.a);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for (int i = 0; i <= segs; i++) {
            float a = 6.283185f * (float)i / (float)segs;
            glVertex2f(x + std::cos(a) * rad, y + std::sin(a) * rad);
        }
        glEnd();
    };
    auto drawRing = [](float x, float y, float rad, float width, const Color4& col, int segs = 20) {
        glColor4f(col.r, col.g, col.b, col.a);
        glLineWidth(width);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segs; i++) {
            float a = 6.283185f * (float)i / (float)segs;
            glVertex2f(x + std::cos(a) * rad, y + std::sin(a) * rad);
        }
        glEnd();
        glLineWidth(1.0f);
    };

    if (matId == -1) { // Coins: Stacked Gold Coins
        drawCircle(cx - r * 0.25f, cy + r * 0.20f, r * 0.42f, Color4(0.88f, 0.64f, 0.12f));
        drawCircle(cx + r * 0.22f, cy + r * 0.14f, r * 0.44f, Color4(1.00f, 0.84f, 0.24f));
        drawRing(cx + r * 0.22f, cy + r * 0.14f, r * 0.44f, 1.8f, Color4(1.0f, 0.96f, 0.65f));
        UIRenderer::drawRect(cx + r * 0.14f, cy - r * 0.08f, r * 0.16f, r * 0.44f, Color4(0.45f, 0.26f, 0.04f));
        return;
    }
    if (matId == -2) { // Hero EXP: Glowing Cyan Prism Crystal
        glColor4f(0.32f, 0.96f, 0.85f, 1.0f);
        glBegin(GL_POLYGON);
        glVertex2f(cx, cy - r * 0.84f); glVertex2f(cx + r * 0.54f, cy - r * 0.14f);
        glVertex2f(cx + r * 0.34f, cy + r * 0.82f); glVertex2f(cx - r * 0.34f, cy + r * 0.82f);
        glVertex2f(cx - r * 0.54f, cy - r * 0.14f);
        glEnd();
        drawCircle(cx, cy + r * 0.06f, r * 0.22f, Color4(0.92f, 1.0f, 1.0f));
        return;
    }
    if (matId == -3) { // Enhance Stones: Faceted Octagonal Gem
        glColor4f(0.42f, 0.85f, 1.00f, 1.0f);
        glBegin(GL_POLYGON);
        for (int i = 0; i < 6; i++) {
            float a = 6.283185f * (float)i / 6.0f - 0.5235f;
            glVertex2f(cx + std::cos(a) * r * 0.72f, cy + std::sin(a) * r * 0.72f);
        }
        glEnd();
        drawRing(cx, cy, r * 0.74f, 1.8f, Color4(0.88f, 0.98f, 1.0f), 6);
        return;
    }
    if (matId == -4) { // Forge Dust: Swirling Amber Powder & Sparkles
        drawCircle(cx, cy + r * 0.16f, r * 0.46f, Color4(0.96f, 0.60f, 0.18f));
        drawCircle(cx - r * 0.42f, cy - r * 0.36f, r * 0.16f, Color4(1.0f, 0.88f, 0.40f));
        drawCircle(cx + r * 0.44f, cy - r * 0.42f, r * 0.14f, Color4(1.0f, 0.92f, 0.56f));
        drawCircle(cx + r * 0.10f, cy - r * 0.58f, r * 0.12f, Color4(1.0f, 0.80f, 0.25f));
        return;
    }
    if (matId == -5) { // Gacha Gear Armor: Greathelm & Visor
        UIRenderer::drawRect(cx - r * 0.52f, cy - r * 0.35f, r * 1.04f, r * 0.92f, rarCol, true, Color4(1, 1, 1));
        UIRenderer::drawRect(cx - r * 0.36f, cy - r * 0.08f, r * 0.72f, r * 0.18f, Color4(0.06f, 0.08f, 0.12f));
        UIRenderer::drawRect(cx - r * 0.14f, cy - r * 0.78f, r * 0.28f, r * 0.44f, Color4(1.0f, 0.86f, 0.30f));
        return;
    }
    if (matId <= -10 && matId >= -14) { // 5-Tier Colored Hero EXP Books (-10:White .. -14:Gold)
        UIRenderer::drawRect(cx - r * 0.52f, cy - r * 0.56f, r * 1.12f, r * 1.24f, Color4(0.94f, 0.90f, 0.78f), true, Color4(0.55f, 0.48f, 0.34f));
        UIRenderer::drawRect(cx - r * 0.62f, cy - r * 0.66f, r * 1.10f, r * 1.22f, Color4(rarCol.r * 0.58f + 0.08f, rarCol.g * 0.58f + 0.08f, rarCol.b * 0.58f + 0.08f), true, rarCol);
        UIRenderer::drawRect(cx - r * 0.62f, cy - r * 0.66f, r * 0.24f, r * 1.22f, Color4(rarCol.r * 0.30f, rarCol.g * 0.30f, rarCol.b * 0.30f));
        UIRenderer::drawRect(cx - r * 0.16f, cy - r * 0.18f, r * 0.36f, r * 0.36f, Color4(0.98f, 0.84f, 0.30f), true, Color4(1.0f, 0.96f, 0.76f));
        return;
    }

    int shape = (matId >= 24) ? static_cast<int>(GetCraftMatMeta(matId).shapeKind) : matId;
    switch (shape) {
        case 0: // War Scroll / Books
        case 12: // EXP Pod / Energy Capsule
            if (shape == 0 && matId == 0) {
                UIRenderer::drawRect(cx - r * 0.54f, cy - r * 0.58f, r * 1.08f, r * 1.16f, Color4(0.92f, 0.84f, 0.62f), true, rarCol);
                UIRenderer::drawRect(cx - r * 0.66f, cy - r * 0.66f, r * 1.32f, r * 0.22f, Color4(0.65f, 0.44f, 0.18f));
                UIRenderer::drawRect(cx - r * 0.66f, cy + r * 0.44f, r * 1.32f, r * 0.22f, Color4(0.65f, 0.44f, 0.18f));
                UIRenderer::drawRect(cx - r * 0.20f, cy - r * 0.12f, r * 0.40f, r * 0.24f, Color4(0.88f, 0.24f, 0.24f));
                break;
            }
            if (shape == 0) {
                UIRenderer::drawRect(cx - r * 0.56f, cy - r * 0.64f, r * 1.12f, r * 1.28f, Color4(rarCol.r * 0.38f, rarCol.g * 0.38f, rarCol.b * 0.45f), true, rarCol);
                UIRenderer::drawRect(cx - r * 0.56f, cy - r * 0.64f, r * 0.20f, r * 1.28f, rarCol);
                drawCircle(cx + r * 0.12f, cy, r * 0.26f, rarCol);
                break;
            }
            // EXP Data Pod / Capsule (Hex vial glowing cyan/green)
            UIRenderer::drawRect(cx - r * 0.38f, cy - r * 0.55f, r * 0.76f, r * 1.15f, Color4(0.14f, 0.32f, 0.38f), true, rarCol);
            UIRenderer::drawRect(cx - r * 0.28f, cy - r * 0.20f, r * 0.56f, r * 0.68f, rarCol);
            UIRenderer::drawRect(cx - r * 0.22f, cy - r * 0.76f, r * 0.44f, r * 0.22f, Color4(0.82f, 0.90f, 0.96f));
            break;

        case 1: // Arcane Tome (Open angled book + blue crest)
        case 2: // Sovereign Codex (Thick purple/gold book)
        case 3: // Crown Grimoire (Haloed book!)
            UIRenderer::drawRect(cx - r * 0.56f, cy - r * 0.64f, r * 1.12f, r * 1.28f, Color4(rarCol.r * 0.38f, rarCol.g * 0.38f, rarCol.b * 0.45f), true, rarCol);
            UIRenderer::drawRect(cx - r * 0.56f, cy - r * 0.64f, r * 0.20f, r * 1.28f, rarCol);
            drawCircle(cx + r * 0.12f, cy, r * 0.26f, (shape == 3) ? Color4(1.0f, 0.90f, 0.32f) : rarCol);
            if (shape == 3) drawRing(cx, cy - r * 0.54f, r * 0.42f, 2.0f, Color4(1.0f, 0.92f, 0.38f));
            break;

        case 4: // Iron Crest (Shield crest)
            glColor4f(rarCol.r * 0.85f + 0.12f, rarCol.g * 0.85f + 0.12f, rarCol.b * 0.85f + 0.12f, 1.0f);
            glBegin(GL_POLYGON);
            glVertex2f(cx - r * 0.58f, cy - r * 0.62f); glVertex2f(cx + r * 0.58f, cy - r * 0.62f);
            glVertex2f(cx + r * 0.58f, cy + r * 0.14f); glVertex2f(cx, cy + r * 0.78f); glVertex2f(cx - r * 0.58f, cy + r * 0.14f);
            glEnd();
            drawCircle(cx, cy - r * 0.08f, r * 0.20f, Color4(0.18f, 0.24f, 0.34f));
            break;

        case 5: // Silver Circuit (Citadel tech ring + spokes)
        case 17: // Hypertune Matrix (Hex circuit)
            drawRing(cx, cy, r * 0.62f, 2.5f, rarCol, (shape == 17) ? 6 : 16);
            drawRing(cx, cy, r * 0.32f, 2.0f, Color4(1.0f, 0.96f, 0.82f), 6);
            drawCircle(cx, cy, r * 0.15f, rarCol);
            break;

        case 6: // Cobalt Wave Core (Wave wave core sphere + double rings)
        case 22: // Waveworn Diamond
            glColor4f(rarCol.r, rarCol.g, rarCol.b, 0.96f);
            glBegin(GL_QUADS);
            glVertex2f(cx, cy - r * 0.72f); glVertex2f(cx + r * 0.72f, cy);
            glVertex2f(cx, cy + r * 0.72f); glVertex2f(cx - r * 0.72f, cy);
            glEnd();
            drawRing(cx, cy, r * 0.45f, 1.8f, Color4(0.90f, 0.98f, 1.0f));
            break;

        case 7: // Crimson Abyss Vial
        case 21: // Voynich Leaf Vial / Botanical Herb
            drawCircle(cx, cy + r * 0.16f, r * 0.52f, Color4(rarCol.r * 0.55f, rarCol.g * 0.55f, rarCol.b * 0.65f));
            drawRing(cx, cy + r * 0.16f, r * 0.52f, 2.0f, rarCol);
            UIRenderer::drawRect(cx - r * 0.16f, cy - r * 0.68f, r * 0.32f, r * 0.44f, Color4(0.86f, 0.92f, 0.98f), true, rarCol);
            drawCircle(cx, cy + r * 0.22f, r * 0.28f, rarCol);
            break;

        case 8: // Solar Heart (Sunburst diamond + rays)
            drawCircle(cx, cy, r * 0.42f, Color4(1.0f, 0.78f, 0.18f));
            glColor4f(1.0f, 0.92f, 0.45f, 1.0f);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy - r * 0.82f); glVertex2f(cx + r * 0.18f, cy - r * 0.38f); glVertex2f(cx - r * 0.18f, cy - r * 0.38f);
            glVertex2f(cx, cy + r * 0.82f); glVertex2f(cx + r * 0.18f, cy + r * 0.38f); glVertex2f(cx - r * 0.18f, cy + r * 0.38f);
            glVertex2f(cx - r * 0.82f, cy); glVertex2f(cx - r * 0.38f, cy - r * 0.18f); glVertex2f(cx - r * 0.38f, cy + r * 0.18f);
            glVertex2f(cx + r * 0.82f, cy); glVertex2f(cx + r * 0.38f, cy - r * 0.18f); glVertex2f(cx + r * 0.38f, cy + r * 0.18f);
            glEnd();
            break;

        case 9: // Astral Halo Crown
            glColor4f(rarCol.r, rarCol.g, rarCol.b, 1.0f);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.64f, cy + r * 0.44f); glVertex2f(cx - r * 0.56f, cy - r * 0.52f); glVertex2f(cx - r * 0.16f, cy + r * 0.12f);
            glVertex2f(cx - r * 0.24f, cy + r * 0.44f); glVertex2f(cx,             cy - r * 0.74f); glVertex2f(cx + r * 0.24f, cy + r * 0.44f);
            glVertex2f(cx + r * 0.16f, cy + r * 0.12f); glVertex2f(cx + r * 0.56f, cy - r * 0.52f); glVertex2f(cx + r * 0.64f, cy + r * 0.44f);
            glEnd();
            UIRenderer::drawRect(cx - r * 0.62f, cy + r * 0.36f, r * 1.24f, r * 0.24f, Color4(1.0f, 0.88f, 0.30f));
            break;

        case 10: // Chrono Core (Hourglass triangles inside double halo)
            drawRing(cx, cy, r * 0.70f, 2.2f, Color4(1.0f, 0.44f, 0.82f));
            glColor4f(0.42f, 0.96f, 1.00f, 1.0f);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - r * 0.40f, cy - r * 0.50f); glVertex2f(cx + r * 0.40f, cy - r * 0.50f); glVertex2f(cx, cy);
            glVertex2f(cx - r * 0.40f, cy + r * 0.50f); glVertex2f(cx + r * 0.40f, cy + r * 0.50f); glVertex2f(cx, cy);
            glEnd();
            break;

        case 11: // Dragon Scale / Trophy Crest
            glColor4f(rarCol.r * 0.85f + 0.12f, rarCol.g * 0.55f + 0.12f, rarCol.b * 0.55f + 0.12f, 1.0f);
            glBegin(GL_POLYGON);
            glVertex2f(cx, cy - r * 0.76f); glVertex2f(cx + r * 0.58f, cy - r * 0.16f);
            glVertex2f(cx + r * 0.42f, cy + r * 0.64f); glVertex2f(cx, cy + r * 0.82f);
            glVertex2f(cx - r * 0.42f, cy + r * 0.64f); glVertex2f(cx - r * 0.58f, cy - r * 0.16f);
            glEnd();
            drawRing(cx, cy, r * 0.36f, 1.8f, Color4(1.0f, 0.84f, 0.32f));
            break;

        case 13: // Hero's Writ (Tablet scroll)
        case 14: // Sovereign EXP Core (Glowing reactor sphere + hex frame)
            if (shape == 13) {
                UIRenderer::drawRect(cx - r * 0.48f, cy - r * 0.68f, r * 0.96f, r * 1.36f, Color4(0.18f, 0.30f, 0.52f), true, rarCol);
                UIRenderer::drawRect(cx - r * 0.30f, cy - r * 0.36f, r * 0.60f, r * 0.14f, Color4(0.88f, 0.96f, 1.0f));
                UIRenderer::drawRect(cx - r * 0.30f, cy - r * 0.08f, r * 0.60f, r * 0.14f, Color4(0.88f, 0.96f, 1.0f));
                UIRenderer::drawRect(cx - r * 0.30f, cy + r * 0.20f, r * 0.42f, r * 0.14f, rarCol);
            } else {
                drawCircle(cx, cy, r * 0.52f, Color4(1.0f, 0.82f, 0.24f));
                drawRing(cx, cy, r * 0.72f, 2.2f, Color4(0.45f, 0.96f, 1.0f), 6);
                drawCircle(cx, cy, r * 0.22f, Color4(1.0f, 1.0f, 0.92f));
            }
            break;

        case 15: // Mystic Forge Ore (3 clustered crystal spikes)
            glColor4f(rarCol.r, rarCol.g, rarCol.b, 1.0f);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy - r * 0.82f); glVertex2f(cx + r * 0.28f, cy + r * 0.56f); glVertex2f(cx - r * 0.28f, cy + r * 0.56f);
            glVertex2f(cx - r * 0.52f, cy - r * 0.42f); glVertex2f(cx - r * 0.14f, cy + r * 0.56f); glVertex2f(cx - r * 0.64f, cy + r * 0.56f);
            glVertex2f(cx + r * 0.52f, cy - r * 0.36f); glVertex2f(cx + r * 0.64f, cy + r * 0.56f); glVertex2f(cx + r * 0.14f, cy + r * 0.56f);
            glEnd();
            break;

        case 16: // Resonance Tuner (3D cube silhouette)
            UIRenderer::drawRect(cx - r * 0.48f, cy - r * 0.48f, r * 0.96f, r * 0.96f, Color4(0.24f, 0.16f, 0.38f), true, rarCol);
            drawCircle(cx, cy, r * 0.26f, Color4(0.48f, 0.96f, 1.0f));
            break;

        case 18: // Ingot (Trapezoid bar)
            glColor4f(rarCol.r * 0.72f + 0.18f, rarCol.g * 0.72f + 0.18f, rarCol.b * 0.72f + 0.18f, 1.0f);
            glBegin(GL_QUADS);
            glVertex2f(cx - r * 0.50f, cy - r * 0.34f); glVertex2f(cx + r * 0.50f, cy - r * 0.34f);
            glVertex2f(cx + r * 0.72f, cy + r * 0.36f); glVertex2f(cx - r * 0.72f, cy + r * 0.36f);
            glEnd();
            UIRenderer::drawRect(cx - r * 0.36f, cy - r * 0.16f, r * 0.72f, r * 0.12f, Color4(0.95f, 0.98f, 1.0f));
            break;

        case 19: // Coin / Medallion / Disc
            drawCircle(cx, cy, r * 0.64f, Color4(rarCol.r * 0.45f + 0.15f, rarCol.g * 0.45f + 0.18f, rarCol.b * 0.45f + 0.22f));
            drawRing(cx, cy, r * 0.64f, 2.2f, Color4(1.0f, 0.86f, 0.28f));
            drawCircle(cx - r * 0.20f, cy - r * 0.12f, r * 0.18f, Color4(1.0f, 0.88f, 0.26f));
            drawCircle(cx + r * 0.22f, cy + r * 0.14f, r * 0.20f, rarCol);
            break;

        case 20: // Rohonc Cipher Slab (Rune Stone Tablet)
            UIRenderer::drawRect(cx - r * 0.46f, cy - r * 0.66f, r * 0.92f, r * 1.32f, Color4(0.28f, 0.20f, 0.38f), true, rarCol);
            UIRenderer::drawRect(cx - r * 0.08f, cy - r * 0.44f, r * 0.16f, r * 0.88f, Color4(0.88f, 0.56f, 1.0f));
            UIRenderer::drawRect(cx - r * 0.28f, cy - r * 0.14f, r * 0.56f, r * 0.14f, Color4(0.88f, 0.56f, 1.0f));
            break;

        case 23: // Aether Battery / Overdrive Cell
            UIRenderer::drawRect(cx - r * 0.42f, cy - r * 0.54f, r * 0.84f, r * 1.18f, Color4(0.12f, 0.26f, 0.36f), true, Color4(0.32f, 0.98f, 1.0f));
            UIRenderer::drawRect(cx - r * 0.20f, cy - r * 0.72f, r * 0.40f, r * 0.20f, Color4(1.0f, 0.86f, 0.28f));
            glColor4f(1.0f, 0.92f, 0.26f, 1.0f);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx + r * 0.14f, cy - r * 0.38f); glVertex2f(cx - r * 0.22f, cy + r * 0.08f); glVertex2f(cx + r * 0.06f, cy + r * 0.08f);
            glVertex2f(cx - r * 0.14f, cy + r * 0.48f); glVertex2f(cx + r * 0.22f, cy);             glVertex2f(cx - r * 0.06f, cy);
            glEnd();
            break;

        default:
            drawCircle(cx, cy, r * 0.56f, rarCol);
            break;
    }
}

inline void DrawGachaDropSquareCard(int matId, float x, float y, float sz, const std::string& qtyTag,
                                    const std::string& shortName, const Color4& rarCol, bool highlighted = false) {
    UIRenderer::drawRect(x, y, sz, sz,
                         highlighted ? Color4(0.16f, 0.24f, 0.36f, 0.98f)
                                     : Color4(rarCol.r * 0.16f + 0.04f, rarCol.g * 0.16f + 0.05f, rarCol.b * 0.16f + 0.08f, 0.96f),
                         true, highlighted ? Color4(1.0f, 0.94f, 0.45f) : rarCol);
    // Top rarity bar
    UIRenderer::drawRect(x, y, sz, 3.0f, rarCol);
    // Crisp shape icon
    DrawGachaItemShapeIcon(matId, x + sz * 0.5f, y + sz * 0.42f, sz * 0.26f, rarCol);
    // Stack quantity badge bottom-right of icon area
    if (!qtyTag.empty()) {
        float bw = std::min(sz - 4.0f, std::max(22.0f, (float)qtyTag.size() * 5.6f + 6.0f));
        UIRenderer::drawRect(x + sz - bw - 2.0f, y + sz - 28.0f, bw, 12.0f, Color4(0.04f, 0.06f, 0.10f, 0.88f), false);
        UIRenderer::drawStringCentered(qtyTag, x + sz - bw * 0.5f - 2.0f, y + sz - 26.5f, 6.2f, Color4(1.0f, 0.95f, 0.58f));
    }
    // Bottom name strip
    UIRenderer::drawRect(x + 1.0f, y + sz - 15.0f, sz - 2.0f, 14.0f, Color4(0.03f, 0.05f, 0.09f, 0.90f), false);
    UIRenderer::drawStringCentered(shortName, x + sz * 0.5f, y + sz - 12.5f, 6.0f, Color4(0.95f, 0.97f, 1.0f));
}

} // namespace MedievalTD
