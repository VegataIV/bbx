#pragma once

#include "Common.hpp"
#include "Renderer3D.hpp"
#include "Audio.hpp"
#include "UI.hpp"
#include "UpgradeManager.hpp"
#include <vector>
#include <string>
#include <array>
#include <cmath>
#include <algorithm>
#include <random>
#include <chrono>
#include <cstdio>

namespace MedievalTD {

static constexpr int TOTAL_MINIGAMES = 16;

enum class ArcadeGameId : int {
    PowderKegBowl  = 0,  // Existing 3D lane bowler
    RampartSniper  = 1,  // Existing 3D bolt-action sniper drill
    SiegeSerpent   = 2,
    WallBreaker    = 3,
    GoblinWhack    = 4,
    CrownMerge     = 5,
    RelicMemory    = 6,
    RuneEcho       = 7,
    GriffinGlide   = 8,
    SiegeArtillery = 9,
    AnvilForge     = 10,
    SapperSweep    = 11,
    ArcherVolley   = 12,
    GemAlchemy     = 13,
    DuelReflex     = 14,
    WallRunner     = 15
};

struct MinigameMeta {
    int id;
    const char* name;
    const char* genre;
    const char* controlsHint;
    Color4 accent;
};

inline const MinigameMeta& getMinigameMeta(int idx) {
    static const MinigameMeta kMeta[TOTAL_MINIGAMES] = {
        { 0,  "POWDER KEG BOWL", "3D LANE ACTION",  "KEYS [1-5] OR CLICK LANES TO ROLL KEGS",          Color4(1.00f, 0.65f, 0.22f) },
        { 1,  "RAMPART SNIPER",  "3D TACTICAL FPS", "MOUSE AIM, LMB SHOOT, RMB SCOPE, R RELOAD, WASD",   Color4(0.35f, 0.92f, 1.00f) },
        { 2,  "SIEGE SERPENT",   "CLASSIC ARCADE",  "WASD / ARROWS TO STEER SERPENT & EAT RUBIES",       Color4(0.32f, 0.94f, 0.48f) },
        { 3,  "WALL BREAKER",    "BRICK BREAKER",   "MOVE MOUSE OR HOLD A/D TO SHATTER ALL BRICKS",      Color4(1.00f, 0.42f, 0.30f) },
        { 4,  "GOBLIN WHACK",    "SPEED REFLEX",    "CLICK GOBLINS (GOLD=3X) — AVOID ALLIED KNIGHTS!",   Color4(0.54f, 0.92f, 0.34f) },
        { 5,  "CROWN MERGE",     "NUMBER PUZZLE",   "WASD / ARROWS TO SLIDE & MERGE NUMBERS (ENDLESS!)",  Color4(0.98f, 0.80f, 0.24f) },
        { 6,  "RELIC MEMORY",    "CARD MEMORY",     "CLICK TILES TO FLIP & MATCH ALL 8 RELIC PAIRS",     Color4(0.64f, 0.68f, 1.00f) },
        { 7,  "RUNE ECHO",       "SEQUENCE MEMORY", "WATCH GLOWING RUNES, REPEAT PATTERN (CLICK / 1-4)", Color4(0.76f, 0.48f, 1.00f) },
        { 8,  "GRIFFIN GLIDE",   "AIRBORNE DODGE",  "SPACE OR CLICK TO FLAP THROUGH CASTLE PILLARS",     Color4(0.38f, 0.86f, 1.00f) },
        { 9,  "SIEGE ARTILLERY", "BALLISTICS",      "HOLD W/S ANGLE, A/D POWER, SPACE/CLICK TO FIRE",    Color4(0.94f, 0.58f, 0.26f) },
        { 10, "ANVIL FORGE",     "TIMING SMITH",    "PRESS SPACE OR CLICK IN THE GOLDEN HEAT ZONE!",     Color4(1.00f, 0.52f, 0.20f) },
        { 11, "SAPPER SWEEP",    "LOGIC PUZZLE",    "LMB REVEAL SAFE TILES, RMB FLAG 10 HIDDEN MINES",   Color4(0.92f, 0.36f, 0.42f) },
        { 12, "ARCHER VOLLEY",   "TARGET RANGE",    "AIM & CLICK RISING BALLOONS — DON'T LET THEM ESCAPE!",Color4(0.98f, 0.72f, 0.32f) },
        { 13, "GEM ALCHEMY",     "MATCH-3 PUZZLE",  "CLICK 2 ADJACENT CRYSTALS TO SWAP & MATCH 3+",      Color4(0.32f, 0.96f, 0.84f) },
        { 14, "DUEL REFLEX",     "QUICK-DRAW DUEL", "WAIT FOR [STRIKE NOW!] SIGNAL, CLICK / SPACE FAST", Color4(0.96f, 0.38f, 0.64f) },
        { 15, "WALL RUNNER",     "ENDLESS JUMPER",  "SPACE OR CLICK TO JUMP (DOUBLE-JUMP SOMERSAULT!)",  Color4(0.46f, 0.88f, 0.96f) }
    };
    return kMeta[std::clamp(idx, 0, TOTAL_MINIGAMES - 1)];
}

// --- OPENGL 2D VECTOR & ANIMATED PRIMITIVES FOR CUSTOM COPYRIGHT-SAFE MINIGAMES ---
namespace MinigameArt {
    inline void drawGradientRect(float x, float y, float w, float h, const Color4& topCol, const Color4& botCol) {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_QUADS);
        glColor4f(topCol.r, topCol.g, topCol.b, topCol.a);
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glColor4f(botCol.r, botCol.g, botCol.b, botCol.a);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
        glEnd();
    }

    inline void drawRotatedRect(float cx, float cy, float w, float h, float angleRad, const Color4& col) {
        float c = std::cos(angleRad), s = std::sin(angleRad);
        float hw = w * 0.5f, hh = h * 0.5f;
        float vx[4] = { -hw,  hw,  hw, -hw };
        float vy[4] = { -hh, -hh,  hh,  hh };
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_QUADS);
        glColor4f(col.r, col.g, col.b, col.a);
        for (int i = 0; i < 4; ++i) {
            glVertex2f(cx + vx[i] * c - vy[i] * s, cy + vx[i] * s + vy[i] * c);
        }
        glEnd();
    }

    inline void drawCircle(float cx, float cy, float r, const Color4& col, int segs = 24) {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(col.r, col.g, col.b, col.a);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segs; ++i) {
            float a = (float)i / (float)segs * 6.2831853f;
            glVertex2f(cx + std::cos(a) * r, cy + std::sin(a) * r);
        }
        glEnd();
    }

    inline void drawRing(float cx, float cy, float r, float lw, const Color4& col, int segs = 24) {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glLineWidth(lw);
        glBegin(GL_LINE_LOOP);
        glColor4f(col.r, col.g, col.b, col.a);
        for (int i = 0; i < segs; ++i) {
            float a = (float)i / (float)segs * 6.2831853f;
            glVertex2f(cx + std::cos(a) * r, cy + std::sin(a) * r);
        }
        glEnd();
        glLineWidth(1.0f);
    }

    inline void drawTri(float x1, float y1, float x2, float y2, float x3, float y3, const Color4& col) {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBegin(GL_TRIANGLES);
        glColor4f(col.r, col.g, col.b, col.a);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
        glEnd();
    }

    inline void drawLine(float x1, float y1, float x2, float y2, float lw, const Color4& col) {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glLineWidth(lw);
        glBegin(GL_LINES);
        glColor4f(col.r, col.g, col.b, col.a);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
        glLineWidth(1.0f);
    }

    inline void drawDiamond(float dx, float dy, float rad, const Color4& c) {
        drawTri(dx, dy - rad, dx + rad * 0.78f, dy, dx - rad * 0.78f, dy, c);
        drawTri(dx, dy + rad, dx - rad * 0.78f, dy, dx + rad * 0.78f, dy, Color4(c.r * 0.72f, c.g * 0.72f, c.b * 0.72f, c.a));
    }

    inline void drawRelicIcon(int relicId, float cx, float cy, float r) {
        switch (relicId & 7) {
            case 0: { // Royal Crown
                drawTri(cx - r * 0.65f, cy + r * 0.35f, cx - r * 0.65f, cy - r * 0.45f, cx - r * 0.15f, cy + r * 0.35f, Color4(0.98f, 0.80f, 0.18f));
                drawTri(cx - r * 0.25f, cy + r * 0.35f, cx,             cy - r * 0.65f, cx + r * 0.25f, cy + r * 0.35f, Color4(1.00f, 0.92f, 0.35f));
                drawTri(cx + r * 0.15f, cy + r * 0.35f, cx + r * 0.65f, cy - r * 0.45f, cx + r * 0.65f, cy + r * 0.35f, Color4(0.98f, 0.80f, 0.18f));
                UIRenderer::drawRect(cx - r * 0.65f, cy + r * 0.25f, r * 1.30f, r * 0.25f, Color4(0.85f, 0.62f, 0.12f));
                break;
            }
            case 1: { // Steel Sword
                drawLine(cx - r * 0.55f, cy + r * 0.55f, cx + r * 0.55f, cy - r * 0.55f, 4.0f, Color4(0.75f, 0.86f, 0.96f));
                drawLine(cx - r * 0.40f, cy + r * 0.10f, cx - r * 0.10f, cy + r * 0.40f, 3.2f, Color4(0.96f, 0.78f, 0.22f));
                break;
            }
            case 2: { // Knight Shield
                UIRenderer::drawRect(cx - r * 0.46f, cy - r * 0.52f, r * 0.92f, r * 0.64f, Color4(0.24f, 0.56f, 0.92f), true, Color4(0.95f, 0.85f, 0.35f));
                drawTri(cx - r * 0.46f, cy + r * 0.12f, cx + r * 0.46f, cy + r * 0.12f, cx, cy + r * 0.65f, Color4(0.20f, 0.46f, 0.80f));
                break;
            }
            case 3: { // Golden Chalice
                drawTri(cx - r * 0.48f, cy - r * 0.48f, cx + r * 0.48f, cy - r * 0.48f, cx, cy + r * 0.08f, Color4(0.98f, 0.82f, 0.22f));
                drawLine(cx, cy + r * 0.04f, cx, cy + r * 0.50f, 3.5f, Color4(0.88f, 0.68f, 0.14f));
                UIRenderer::drawRect(cx - r * 0.38f, cy + r * 0.46f, r * 0.76f, r * 0.16f, Color4(0.98f, 0.82f, 0.22f));
                break;
            }
            case 4: { // Crimson Ruby
                drawDiamond(cx, cy, r * 0.62f, Color4(0.96f, 0.20f, 0.36f));
                break;
            }
            case 5: { // Arcane Scroll
                UIRenderer::drawRect(cx - r * 0.48f, cy - r * 0.50f, r * 0.96f, r * 1.00f, Color4(0.92f, 0.84f, 0.64f), true, Color4(0.62f, 0.42f, 0.18f));
                drawLine(cx - r * 0.28f, cy - r * 0.22f, cx + r * 0.28f, cy - r * 0.22f, 2.0f, Color4(0.42f, 0.24f, 0.12f));
                drawLine(cx - r * 0.28f, cy + r * 0.08f, cx + r * 0.28f, cy + r * 0.08f, 2.0f, Color4(0.42f, 0.24f, 0.12f));
                break;
            }
            case 6: { // Paladin Helm
                UIRenderer::drawRect(cx - r * 0.44f, cy - r * 0.44f, r * 0.88f, r * 0.88f, Color4(0.65f, 0.72f, 0.82f), true, Color4(1, 0.85f, 0.3f));
                UIRenderer::drawRect(cx - r * 0.28f, cy - r * 0.08f, r * 0.56f, r * 0.16f, Color4(0.12f, 0.85f, 0.95f));
                break;
            }
            default: { // Emerald Signet Ring
                drawRing(cx, cy + r * 0.10f, r * 0.44f, 4.0f, Color4(0.98f, 0.82f, 0.22f));
                drawDiamond(cx, cy - r * 0.38f, r * 0.28f, Color4(0.24f, 0.94f, 0.52f));
                break;
            }
        }
    }
}

// Renders a distinct custom illustrated vector avatar inside [x, y, w, h] for any game idx 0..15.
inline void drawMinigameAvatar(int idx, float x, float y, float w, float h, float animTime = 0.0f) {
    const MinigameMeta& m = getMinigameMeta(idx);
    float cx = x + w * 0.5f;
    float cy = y + h * 0.5f;
    float r = std::min(w, h) * 0.42f;
    float bob = std::sin(animTime * 2.6f + (float)idx * 0.7f) * (r * 0.05f);

    Color4 bgTop(m.accent.r * 0.20f + 0.05f, m.accent.g * 0.20f + 0.05f, m.accent.b * 0.20f + 0.08f, 0.98f);
    Color4 bgBot(m.accent.r * 0.08f + 0.02f, m.accent.g * 0.08f + 0.02f, m.accent.b * 0.08f + 0.04f, 0.98f);
    MinigameArt::drawGradientRect(x, y, w, h, bgTop, bgBot);
    UIRenderer::drawRect(x, y, w, h, Color4(0, 0, 0, 0), true, Color4(m.accent.r, m.accent.g, m.accent.b, 0.85f));
    MinigameArt::drawCircle(cx, cy, r * 0.98f, Color4(m.accent.r, m.accent.g, m.accent.b, 0.14f));
    MinigameArt::drawRing(cx, cy, r * 0.95f, 1.5f, Color4(m.accent.r, m.accent.g, m.accent.b, 0.45f));

    switch (std::clamp(idx, 0, TOTAL_MINIGAMES - 1)) {
        case 0: {
            float bw = r * 0.92f, bh = r * 1.12f;
            UIRenderer::drawRect(cx - bw * 0.55f, cy - bh * 0.45f + bob, bw * 0.9f, bh * 0.9f, Color4(0.56f, 0.30f, 0.14f), true, Color4(0.95f, 0.75f, 0.3f));
            UIRenderer::drawRect(cx - bw * 0.55f, cy - bh * 0.20f + bob, bw * 0.9f, bh * 0.14f, Color4(0.32f, 0.34f, 0.38f));
            UIRenderer::drawRect(cx - bw * 0.55f, cy + bh * 0.16f + bob, bw * 0.9f, bh * 0.14f, Color4(0.32f, 0.34f, 0.38f));
            MinigameArt::drawCircle(cx + bw * 0.48f, cy - bh * 0.48f + bob, r * 0.20f, Color4(1.0f, 0.86f, 0.2f));
            MinigameArt::drawCircle(cx + bw * 0.48f, cy - bh * 0.48f + bob, r * 0.10f, Color4(1.0f, 0.35f, 0.1f));
            break;
        }
        case 1: {
            MinigameArt::drawRing(cx, cy, r * 0.78f, 2.2f, Color4(0.35f, 0.95f, 1.0f));
            MinigameArt::drawRing(cx, cy, r * 0.38f, 1.4f, Color4(0.35f, 0.95f, 1.0f, 0.75f));
            MinigameArt::drawLine(cx - r * 0.95f, cy, cx + r * 0.95f, cy, 1.6f, Color4(0.7f, 0.98f, 1.0f, 0.85f));
            MinigameArt::drawLine(cx, cy - r * 0.95f, cx, cy + r * 0.95f, 1.6f, Color4(0.7f, 0.98f, 1.0f, 0.85f));
            MinigameArt::drawCircle(cx, cy, r * 0.16f, Color4(1.0f, 0.25f, 0.25f));
            break;
        }
        case 2: {
            float segX[4] = { cx - r * 0.65f, cx - r * 0.32f, cx + r * 0.02f, cx + r * 0.35f };
            float segY[4] = { cy + r * 0.22f, cy - r * 0.10f, cy + r * 0.18f, cy - r * 0.12f + bob };
            for (int k = 0; k < 4; ++k) {
                MinigameArt::drawCircle(segX[k], segY[k], r * (0.24f + k * 0.02f), Color4(0.20f, 0.86f - k * 0.06f, 0.38f));
            }
            MinigameArt::drawCircle(segX[3] + r * 0.08f, segY[3] - r * 0.07f, r * 0.06f, Color4(1, 1, 1));
            MinigameArt::drawCircle(cx + r * 0.72f, cy + r * 0.22f, r * 0.20f, Color4(0.95f, 0.22f, 0.26f));
            break;
        }
        case 3: {
            Color4 bCols[3] = { Color4(0.95f, 0.34f, 0.26f), Color4(0.98f, 0.72f, 0.22f), Color4(0.35f, 0.82f, 0.98f) };
            for (int k = 0; k < 3; ++k) {
                UIRenderer::drawRect(cx - r * 0.85f + k * r * 0.58f, cy - r * 0.72f, r * 0.52f, r * 0.24f, bCols[k], true, Color4(1, 1, 1, 0.7f));
            }
            MinigameArt::drawCircle(cx + r * 0.18f, cy - r * 0.05f + bob, r * 0.19f, Color4(1.0f, 0.90f, 0.30f));
            UIRenderer::drawRect(cx - r * 0.65f, cy + r * 0.50f, r * 1.30f, r * 0.22f, Color4(0.32f, 0.80f, 1.0f), true, Color4(1, 1, 1));
            break;
        }
        case 4: {
            MinigameArt::drawCircle(cx, cy + r * 0.45f, r * 0.58f, Color4(0.22f, 0.14f, 0.08f));
            MinigameArt::drawCircle(cx, cy + r * 0.12f + bob, r * 0.42f, Color4(0.36f, 0.82f, 0.28f));
            MinigameArt::drawTri(cx - r * 0.48f, cy + r * 0.05f + bob, cx - r * 0.18f, cy - r * 0.15f + bob, cx - r * 0.35f, cy + r * 0.25f + bob, Color4(0.36f, 0.82f, 0.28f));
            MinigameArt::drawTri(cx + r * 0.48f, cy + r * 0.05f + bob, cx + r * 0.18f, cy - r * 0.15f + bob, cx + r * 0.35f, cy + r * 0.25f + bob, Color4(0.36f, 0.82f, 0.28f));
            MinigameArt::drawCircle(cx - r * 0.14f, cy + r * 0.06f + bob, r * 0.07f, Color4(1.0f, 0.92f, 0.25f));
            MinigameArt::drawCircle(cx + r * 0.14f, cy + r * 0.06f + bob, r * 0.07f, Color4(1.0f, 0.92f, 0.25f));
            UIRenderer::drawRect(cx + r * 0.30f, cy - r * 0.68f, r * 0.42f, r * 0.24f, Color4(0.75f, 0.50f, 0.25f), true, Color4(1, 0.9f, 0.5f));
            break;
        }
        case 5: {
            UIRenderer::drawRect(cx - r * 0.68f, cy - r * 0.05f, r * 1.36f, r * 0.72f, Color4(0.95f, 0.72f, 0.18f), true, Color4(1, 0.95f, 0.6f));
            MinigameArt::drawTri(cx - r * 0.55f, cy - r * 0.08f + bob, cx - r * 0.55f, cy - r * 0.62f + bob, cx - r * 0.15f, cy - r * 0.08f + bob, Color4(1.0f, 0.88f, 0.25f));
            MinigameArt::drawTri(cx - r * 0.22f, cy - r * 0.08f + bob, cx,             cy - r * 0.76f + bob, cx + r * 0.22f, cy - r * 0.08f + bob, Color4(1.0f, 0.94f, 0.42f));
            MinigameArt::drawTri(cx + r * 0.15f, cy - r * 0.08f + bob, cx + r * 0.55f, cy - r * 0.62f + bob, cx + r * 0.55f, cy - r * 0.08f + bob, Color4(1.0f, 0.88f, 0.25f));
            UIRenderer::drawStringCentered("512", cx, cy + r * 0.14f, std::max(8.0f, r * 0.36f), Color4(0.15f, 0.08f, 0.02f));
            break;
        }
        case 6: {
            UIRenderer::drawRect(cx - r * 0.68f, cy - r * 0.56f, r * 0.72f, r * 1.02f, Color4(0.24f, 0.28f, 0.58f), true, Color4(0.75f, 0.82f, 1.0f));
            UIRenderer::drawRect(cx - r * 0.12f, cy - r * 0.42f + bob, r * 0.78f, r * 1.02f, Color4(0.96f, 0.94f, 0.86f), true, Color4(1.0f, 0.82f, 0.25f));
            MinigameArt::drawCircle(cx + r * 0.27f, cy + r * 0.08f + bob, r * 0.22f, Color4(0.96f, 0.76f, 0.18f));
            break;
        }
        case 7: {
            float qs = r * 0.52f, qg = r * 0.08f;
            UIRenderer::drawRect(cx - qs - qg, cy - qs - qg, qs, qs, Color4(0.92f, 0.24f, 0.30f), true, Color4(1, 0.7f, 0.7f));
            UIRenderer::drawRect(cx + qg,      cy - qs - qg, qs, qs, Color4(0.24f, 0.86f, 0.42f), true, Color4(0.7f, 1, 0.8f));
            UIRenderer::drawRect(cx - qs - qg, cy + qg,      qs, qs, Color4(0.24f, 0.62f, 0.98f), true, Color4(0.7f, 0.9f, 1));
            UIRenderer::drawRect(cx + qg,      cy + qg,      qs, qs, Color4(0.98f, 0.80f, 0.22f), true, Color4(1, 0.96f, 0.7f));
            MinigameArt::drawCircle(cx, cy, r * 0.18f, Color4(0.14f, 0.10f, 0.22f));
            break;
        }
        case 8: {
            UIRenderer::drawRect(cx + r * 0.35f, cy - r * 0.88f, r * 0.34f, r * 0.56f, Color4(0.32f, 0.66f, 0.44f), true, Color4(0.6f, 0.95f, 0.7f));
            UIRenderer::drawRect(cx + r * 0.35f, cy + r * 0.28f, r * 0.34f, r * 0.60f, Color4(0.32f, 0.66f, 0.44f), true, Color4(0.6f, 0.95f, 0.7f));
            MinigameArt::drawCircle(cx - r * 0.24f, cy + bob, r * 0.30f, Color4(0.98f, 0.78f, 0.22f));
            MinigameArt::drawTri(cx - r * 0.65f, cy - r * 0.28f + bob, cx - r * 0.18f, cy - r * 0.05f + bob, cx - r * 0.42f, cy + r * 0.24f + bob, Color4(1.0f, 0.92f, 0.52f));
            MinigameArt::drawTri(cx + r * 0.04f, cy - r * 0.06f + bob, cx + r * 0.26f, cy + r * 0.02f + bob, cx + r * 0.04f, cy + r * 0.12f + bob, Color4(1.0f, 0.52f, 0.14f));
            break;
        }
        case 9: {
            MinigameArt::drawLine(cx - r * 0.65f, cy + r * 0.55f, cx + r * 0.35f, cy + r * 0.55f, 2.5f, Color4(0.62f, 0.38f, 0.18f));
            MinigameArt::drawLine(cx - r * 0.22f, cy + r * 0.50f, cx + r * 0.32f, cy - r * 0.42f, 3.0f, Color4(0.82f, 0.54f, 0.24f));
            MinigameArt::drawCircle(cx - r * 0.28f, cy + r * 0.52f, r * 0.24f, Color4(0.48f, 0.28f, 0.14f));
            MinigameArt::drawCircle(cx + r * 0.42f, cy - r * 0.45f + bob, r * 0.17f, Color4(0.84f, 0.86f, 0.90f));
            break;
        }
        case 10: {
            UIRenderer::drawRect(cx - r * 0.72f, cy + r * 0.05f, r * 1.44f, r * 0.32f, Color4(0.32f, 0.36f, 0.42f), true, Color4(0.75f, 0.82f, 0.90f));
            UIRenderer::drawRect(cx - r * 0.42f, cy + r * 0.36f, r * 0.84f, r * 0.34f, Color4(0.24f, 0.26f, 0.32f));
            MinigameArt::drawLine(cx - r * 0.55f, cy - r * 0.52f + bob, cx + r * 0.55f, cy - r * 0.08f + bob, 4.0f, Color4(1.0f, 0.68f, 0.20f));
            MinigameArt::drawCircle(cx + r * 0.10f, cy - r * 0.14f + bob, r * 0.13f, Color4(1.0f, 0.95f, 0.45f));
            break;
        }
        case 11: {
            for (int a = 0; a < 8; ++a) {
                float ang = (float)a * 0.785398f;
                MinigameArt::drawLine(cx, cy + r * 0.12f, cx + std::cos(ang) * r * 0.72f, cy + r * 0.12f + std::sin(ang) * r * 0.72f, 2.2f, Color4(0.78f, 0.80f, 0.86f));
            }
            MinigameArt::drawCircle(cx, cy + r * 0.12f, r * 0.46f, Color4(0.18f, 0.20f, 0.24f));
            MinigameArt::drawCircle(cx - r * 0.14f, cy - r * 0.02f, r * 0.11f, Color4(1.0f, 0.30f, 0.30f));
            MinigameArt::drawTri(cx + r * 0.10f, cy - r * 0.78f, cx + r * 0.65f, cy - r * 0.56f, cx + r * 0.10f, cy - r * 0.34f, Color4(0.98f, 0.24f, 0.28f));
            break;
        }
        case 12: {
            MinigameArt::drawCircle(cx - r * 0.42f, cy - r * 0.30f + bob, r * 0.26f, Color4(0.96f, 0.26f, 0.32f));
            MinigameArt::drawCircle(cx + r * 0.38f, cy - r * 0.38f - bob, r * 0.24f, Color4(0.32f, 0.78f, 0.98f));
            MinigameArt::drawCircle(cx,             cy + r * 0.04f + bob, r * 0.24f, Color4(0.98f, 0.84f, 0.24f));
            MinigameArt::drawLine(cx - r * 0.58f, cy + r * 0.68f, cx + r * 0.25f, cy - r * 0.08f, 2.4f, Color4(0.95f, 0.95f, 0.95f));
            break;
        }
        case 13: {
            MinigameArt::drawDiamond(cx - r * 0.48f, cy + r * 0.16f + bob, r * 0.36f, Color4(0.28f, 0.88f, 1.0f));
            MinigameArt::drawDiamond(cx,             cy - r * 0.28f - bob, r * 0.40f, Color4(0.98f, 0.26f, 0.46f));
            MinigameArt::drawDiamond(cx + r * 0.48f, cy + r * 0.18f + bob, r * 0.36f, Color4(0.26f, 0.95f, 0.52f));
            break;
        }
        case 14: {
            MinigameArt::drawLine(cx - r * 0.65f, cy + r * 0.58f, cx + r * 0.65f, cy - r * 0.58f, 3.0f, Color4(0.86f, 0.92f, 0.98f));
            MinigameArt::drawLine(cx + r * 0.65f, cy + r * 0.58f, cx - r * 0.65f, cy - r * 0.58f, 3.0f, Color4(0.86f, 0.92f, 0.98f));
            MinigameArt::drawTri(cx + r * 0.08f, cy - r * 0.65f, cx - r * 0.22f, cy + r * 0.05f, cx + r * 0.12f, cy + r * 0.05f, Color4(1.0f, 0.88f, 0.24f));
            MinigameArt::drawTri(cx - r * 0.08f, cy + r * 0.65f, cx + r * 0.22f, cy - r * 0.05f, cx - r * 0.12f, cy - r * 0.05f, Color4(1.0f, 0.88f, 0.24f));
            break;
        }
        default: {
            UIRenderer::drawRect(cx - r * 0.82f, cy + r * 0.54f, r * 1.64f, r * 0.24f, Color4(0.36f, 0.40f, 0.46f));
            for (int sp = 0; sp < 3; ++sp) {
                float sx = cx - r * 0.35f + sp * r * 0.32f;
                MinigameArt::drawTri(sx, cy + r * 0.54f, sx + r * 0.12f, cy + r * 0.18f, sx + r * 0.24f, cy + r * 0.54f, Color4(0.95f, 0.32f, 0.36f));
            }
            UIRenderer::drawRect(cx - r * 0.32f, cy - r * 0.52f + bob, r * 0.52f, r * 0.56f, Color4(0.75f, 0.82f, 0.92f), true, Color4(1, 0.85f, 0.25f));
            UIRenderer::drawRect(cx - r * 0.06f, cy - r * 0.36f + bob, r * 0.28f, r * 0.14f, Color4(0.18f, 0.95f, 1.0f));
            break;
        }
    }
}

// --- PLAYABLE & ANIMATED 14-IN-1 ROYAL ARCADE ENGINE (GAMES 2..15) ---
class RoyalMinigameArcade {
public:
    ArcadeGameId activeGame = ArcadeGameId::SiegeSerpent;
    UpgradeManager* upgradesPtr = nullptr;

    int score = 0;
    int bestScores[TOTAL_MINIGAMES]{};
    bool isGameOver = false;
    bool isWon = false;
    bool rewardClaimed = false;
    int lastCoinsEarned = 0;
    float gameTimer = 0.0f;
    float animTime = 0.0f;
    std::string statusMsg = "READY!";

    // Viewport & mouse cache for smooth interactive rendering
    float viewArenaX = 140.0f, viewArenaY = 78.0f, viewArenaW = 1000.0f, viewArenaH = 540.0f;
    float mouseNx = 0.5f, mouseNy = 0.5f;

    // Shared VFX: Particles, Floating Popups, Screen Shake & Flash
    struct ArcadeParticle { float nx, ny, vx, vy, life, maxLife, size; Color4 col; bool gravity; };
    struct ArcadePopup    { float nx, ny, life, maxLife; std::string text; Color4 col; };
    std::vector<ArcadeParticle> particles;
    std::vector<ArcadePopup> popups;
    float shakeTimer = 0.0f, shakeMag = 0.0f;
    float flashTimer = 0.0f;
    Color4 flashCol = Color4(1, 1, 1, 0);

    // 1) Siege Serpent (smooth interpolated 18x12 grid)
    static constexpr int SERP_W = 18, SERP_H = 12;
    struct GridPt { int x = 0, y = 0; };
    std::vector<GridPt> serpBody;
    std::vector<GridPt> serpPrevBody;
    int serpDx = 1, serpDy = 0, serpNextDx = 1, serpNextDy = 0;
    GridPt serpFood{ 12, 6 };
    float serpStepTimer = 0.0f;
    float serpStepInterval = 0.16f;

    // 2) Wall Breaker (smooth paddle + orb fire trail)
    float brkPaddleX = 0.5f, brkPaddleTargetX = 0.5f;
    float brkBallX = 0.5f, brkBallY = 0.75f, brkBallVx = 0.42f, brkBallVy = -0.56f;
    int brkLives = 3;
    int brkStage = 1;
    int brkBricks[5][10]{};
    std::vector<std::pair<float, float>> brkTrail;

    // 3) Goblin Whack (smooth pop-up & hammer slam animation)
    int whackType[9]{};
    float whackHoleTimer[9]{};
    float whackPopAnim[9]{};
    float whackSpawnTimer = 0.0f;
    float whackHammerTimer = 0.0f, whackHammerNx = 0.5f, whackHammerNy = 0.5f;
    int whackLives = 3;

    // 4) Crown Merge (4x4 with smooth tile sliding + pop scale animation)
    struct MergeSlideAnim {
        int val = 0;
        float fromR = 0.0f, fromC = 0.0f;
        float toR = 0.0f, toC = 0.0f;
        bool merged = false;
    };
    int mergeGrid[4][4]{};
    float mergePopAnim[4][4]{};
    std::vector<MergeSlideAnim> mergeSlideAnims;
    float mergeSlideProgress = 1.0f;
    int mergeSpawnR = -1, mergeSpawnC = -1;
    float mergeSpawnAnim = 1.0f;

    // 5) Relic Memory (4x4 with smooth 2.5D card flip animation)
    int memValues[16]{};
    bool memMatched[16]{};
    float memFlipAnim[16]{};
    int memFlipA = -1, memFlipB = -1;
    float memHideTimer = 0.0f;
    int memMoves = 0;
    int memLives = 6;
    int memRound = 1;

    // 6) Rune Echo (smooth glow + shockwave rings)
    std::vector<int> echoSeq;
    int echoShowIdx = 0, echoInputIdx = 0;
    bool echoShowing = true;
    float echoTimer = 0.0f;
    int echoLitPad = -1;
    float echoGlow[4]{}, echoRing[4]{};

    // 7) Griffin Glide (wing flap + scroll sky)
    float glY = 0.5f, glVy = 0.0f, glFlapAnim = 0.0f, glSkyScroll = 0.0f;
    struct GlidePillar { float x = 1.0f, gapY = 0.5f; bool scored = false; };
    std::vector<GlidePillar> glPillars;
    float glSpawnTimer = 0.0f;

    // 8) Siege Artillery (smooth aim + catapult arm + smoke trail)
    float artAngleDeg = 42.0f, artPower = 0.68f, artWind = 0.0f;
    bool artFlying = false;
    float artProjX = 0.1f, artProjY = 0.8f, artProjVx = 0.0f, artProjVy = 0.0f;
    float artTargetX = 0.78f, artTargetY = 0.80f;
    float artArmAnim = 0.0f, artSmokeTimer = 0.0f;
    int artShotsLeft = 8;

    // 9) Anvil Forge (animated hammer slam + furnace)
    float forgeCursor = 0.0f, forgeDir = 1.0f, forgeSpeed = 1.15f;
    float forgeZoneStart = 0.40f, forgeZoneW = 0.20f;
    float forgeHammerAnim = 0.0f;
    int forgeStrikesLeft = 8;
    int forgeLives = 3;

    // 10) Sapper Sweep (8x8 with reveal bloom animation)
    static constexpr int SWEEP_N = 8, SWEEP_MINES = 10;
    bool swMine[64]{}, swRevealed[64]{}, swFlagged[64]{};
    float swRevealAnim[64]{};
    uint8_t swAdj[64]{};
    bool swFirstClick = true;
    int swBoard = 1;
    int swMinesCount = 10;

    // 11) Archer Volley (arrow streaks + swaying balloons)
    struct VolleyBalloon { float x = 0.5f, y = 1.0f, vy = 0.25f, rad = 0.045f, phase = 0.0f; int kind = 0; bool alive = false; };
    struct ArrowStreak   { float sx, sy, ex, ey, life, maxLife; };
    std::vector<VolleyBalloon> volleyTargets;
    std::vector<ArrowStreak> arrowStreaks;
    float volleySpawnTimer = 0.0f;
    int volleyLives = 5;

    // 12) Gem Alchemy (6x6 Match-3 with smooth gravity drop-in)
    static constexpr int GEM_N = 6;
    int gemGrid[6][6]{};
    float gemDropOff[6][6]{};
    int gemSelR = -1, gemSelC = -1;
    int gemMovesLeft = 18;
    int gemNextMilestone = 180;
    int gemMilestoneStep = 180;

    // 13) Duel Reflex (animated sword slash lunge)
    int duelPhase = 0;
    int duelRound = 1;
    float duelTimer = 0.0f;
    float duelReactSumMs = 0.0f;
    float duelSlashAnim = 0.0f;
    int duelBestMs = 9999;

    // 14) Wall Runner (parallax city + running knight + somersault double-jump)
    float runY = 0.0f, runVy = 0.0f, runFlipAnim = 0.0f;
    int runJumpsLeft = 2;
    struct RunObstacle { float x = 1.1f, w = 0.045f, h = 0.11f; bool passed = false; };
    std::vector<RunObstacle> runObs;
    float runSpawnTimer = 0.0f, runDist = 0.0f;

    static std::mt19937& getRng() {
        static std::mt19937 rng((uint32_t)std::chrono::high_resolution_clock::now().time_since_epoch().count());
        return rng;
    }

    void spawnBurst(float nx, float ny, const Color4& col, int count = 14, float speed = 0.35f, bool gravity = true) {
        std::mt19937& rng = getRng();
        for (int i = 0; i < count; ++i) {
            float a = ((float)(rng() % 360)) * 0.01745329f;
            float s = speed * (0.35f + (float)(rng() % 100) / 100.0f);
            float sz = 3.0f + (float)(rng() % 4);
            particles.push_back({ nx, ny, std::cos(a) * s, std::sin(a) * s - (gravity ? 0.14f : 0.0f), 0.55f, 0.55f, sz, col, gravity });
        }
    }

    void spawnPopup(float nx, float ny, const std::string& text, const Color4& col) {
        popups.push_back({ nx, ny, 0.85f, 0.85f, text, col });
    }

    void triggerShake(float mag, float dur) {
        shakeMag = std::max(shakeMag, mag);
        shakeTimer = std::max(shakeTimer, dur);
    }

    void triggerFlash(const Color4& col, float dur) {
        flashCol = col;
        flashTimer = std::max(flashTimer, dur);
    }

    void tickVfx(float dt) {
        if (shakeTimer > 0.0f) shakeTimer = std::max(0.0f, shakeTimer - dt);
        if (flashTimer > 0.0f) flashTimer = std::max(0.0f, flashTimer - dt);
        for (size_t i = 0; i < particles.size(); ) {
            auto& p = particles[i];
            p.life -= dt;
            if (p.life <= 0.0f) { particles.erase(particles.begin() + (ptrdiff_t)i); continue; }
            if (p.gravity) p.vy += 0.95f * dt;
            p.nx += p.vx * dt;
            p.ny += p.vy * dt;
            ++i;
        }
        for (size_t i = 0; i < popups.size(); ) {
            auto& pp = popups[i];
            pp.life -= dt;
            if (pp.life <= 0.0f) { popups.erase(popups.begin() + (ptrdiff_t)i); continue; }
            pp.ny -= 0.14f * dt;
            ++i;
        }
    }

    int awardCoins(int /*coins*/) {
        // Endless Minigame Arcade awards NO coins.
        lastCoinsEarned = 0;
        return 0;
    }

    void finishRound(bool /*won*/, int /*coinReward*/, const std::string& msg, SoundSynthesizer* audio) {
        isWon = false;
        isGameOver = true;
        int id = (int)activeGame;
        if (score > bestScores[id]) bestScores[id] = score;
        lastCoinsEarned = 0;
        statusMsg = msg;
        triggerShake(9.0f, 0.28f);
        triggerFlash(Color4(1.0f, 0.25f, 0.25f, 0.30f), 0.30f);
        if (audio) audio->playExplosion();
    }

    void init(ArcadeGameId id, UpgradeManager* upg) {
        activeGame = id;
        upgradesPtr = upg;
        score = 0;
        isGameOver = false;
        isWon = false;
        rewardClaimed = false;
        lastCoinsEarned = 0;
        gameTimer = 0.0f;
        animTime = 0.0f;
        particles.clear();
        popups.clear();
        shakeTimer = 0.0f; shakeMag = 0.0f; flashTimer = 0.0f;
        std::mt19937& rng = getRng();

        switch (activeGame) {
            case ArcadeGameId::SiegeSerpent: {
                serpBody = { {7, 6}, {6, 6}, {5, 6} };
                serpPrevBody = serpBody;
                serpDx = serpNextDx = 1;
                serpDy = serpNextDy = 0;
                serpStepTimer = 0.0f;
                serpStepInterval = 0.16f;
                serpFood = { 13, 6 };
                statusMsg = "ENDLESS: Eat rubies as long as you survive! Avoid walls & tail.";
                break;
            }
            case ArcadeGameId::WallBreaker: {
                brkPaddleX = brkPaddleTargetX = 0.5f;
                brkBallX = 0.5f; brkBallY = 0.72f;
                brkBallVx = 0.44f; brkBallVy = -0.58f;
                brkLives = 3;
                brkStage = 1;
                brkTrail.clear();
                for (int r = 0; r < 5; ++r) {
                    for (int c = 0; c < 10; ++c) brkBricks[r][c] = (r == 0) ? 2 : 1;
                }
                statusMsg = "ENDLESS: Clear brick walls stage after stage until 0 lives!";
                break;
            }
            case ArcadeGameId::GoblinWhack: {
                whackLives = 3;
                whackSpawnTimer = 0.20f;
                whackHammerTimer = 0.0f;
                for (int i = 0; i < 9; ++i) { whackType[i] = 0; whackHoleTimer[i] = 0.0f; whackPopAnim[i] = 0.0f; }
                statusMsg = "ENDLESS: Whack Goblins (+15/+45)! Missing or hitting Allies costs a life!";
                break;
            }
            case ArcadeGameId::CrownMerge: {
                for (int r = 0; r < 4; ++r) for (int c = 0; c < 4; ++c) { mergeGrid[r][c] = 0; mergePopAnim[r][c] = 1.0f; }
                mergeSlideAnims.clear();
                mergeSlideProgress = 1.0f;
                mergeSpawnR = mergeSpawnC = -1;
                mergeSpawnAnim = 1.0f;
                spawnMergeTile(false);
                spawnMergeTile(false);
                statusMsg = "ENDLESS: Slide [WASD/Arrows] & merge tiles as high as possible!";
                break;
            }
            case ArcadeGameId::RelicMemory: {
                int vals[16];
                for (int i = 0; i < 8; ++i) { vals[2 * i] = i; vals[2 * i + 1] = i; }
                std::shuffle(vals, vals + 16, rng);
                for (int i = 0; i < 16; ++i) { memValues[i] = vals[i]; memMatched[i] = false; memFlipAnim[i] = 0.0f; }
                memFlipA = memFlipB = -1;
                memHideTimer = 0.0f;
                memMoves = 0;
                memLives = 6;
                memRound = 1;
                statusMsg = "ENDLESS: Match 8 pairs per board! Mismatches cost 1 Heart (6 max).";
                break;
            }
            case ArcadeGameId::RuneEcho: {
                echoSeq.clear();
                echoSeq.push_back((int)(rng() % 4));
                echoShowIdx = 0;
                echoInputIdx = 0;
                echoShowing = true;
                echoTimer = 0.35f;
                echoLitPad = -1;
                for (int i = 0; i < 4; ++i) { echoGlow[i] = 0.0f; echoRing[i] = 0.0f; }
                statusMsg = "ENDLESS: Repeat the infinite glowing rune sequence [Click / 1-4]!";
                break;
            }
            case ArcadeGameId::GriffinGlide: {
                glY = 0.48f; glVy = 0.0f; glFlapAnim = 0.0f; glSkyScroll = 0.0f;
                glPillars.clear();
                glSpawnTimer = 0.6f;
                statusMsg = "ENDLESS: Flap [SPACE/CLICK] through infinite castle pillars!";
                break;
            }
            case ArcadeGameId::SiegeArtillery: {
                artAngleDeg = 42.0f; artPower = 0.72f;
                artWind = ((int)(rng() % 11) - 5) * 0.04f;
                artFlying = false;
                artArmAnim = 0.0f; artSmokeTimer = 0.0f;
                artTargetX = 0.66f + (rng() % 24) * 0.01f;
                artTargetY = 0.80f;
                artShotsLeft = 5;
                statusMsg = "ENDLESS: Direct hits refill +2 boulders! Keep firing until 0 left!";
                break;
            }
            case ArcadeGameId::AnvilForge: {
                forgeCursor = 0.1f; forgeDir = 1.0f; forgeSpeed = 1.08f;
                forgeZoneStart = 0.40f; forgeZoneW = 0.22f;
                forgeHammerAnim = 0.0f;
                forgeLives = 3;
                statusMsg = "ENDLESS: Strike GOLD zone [SPACE/CLICK]! 3 misses shatter the blade!";
                break;
            }
            case ArcadeGameId::SapperSweep: {
                swBoard = 1;
                swMinesCount = 10;
                std::fill(std::begin(swMine), std::end(swMine), false);
                std::fill(std::begin(swRevealed), std::end(swRevealed), false);
                std::fill(std::begin(swFlagged), std::end(swFlagged), false);
                std::fill(std::begin(swAdj), std::end(swAdj), 0);
                std::fill(std::begin(swRevealAnim), std::end(swRevealAnim), 0.0f);
                swFirstClick = true;
                statusMsg = "ENDLESS: Clear safe boards one after another! One mine ends it!";
                break;
            }
            case ArcadeGameId::ArcherVolley: {
                volleyLives = 5;
                volleyTargets.clear();
                arrowStreaks.clear();
                volleySpawnTimer = 0.15f;
                statusMsg = "ENDLESS: Shoot balloons before they escape! (5 Lives)";
                break;
            }
            case ArcadeGameId::GemAlchemy: {
                gemMovesLeft = 15;
                gemNextMilestone = 180;
                gemMilestoneStep = 180;
                gemSelR = gemSelC = -1;
                for (int r = 0; r < GEM_N; ++r) {
                    for (int c = 0; c < GEM_N; ++c) {
                        int g = (int)(rng() % 5);
                        while ((c >= 2 && gemGrid[r][c - 1] == g && gemGrid[r][c - 2] == g) ||
                               (r >= 2 && gemGrid[r - 1][c] == g && gemGrid[r - 2][c] == g)) {
                            g = (g + 1) % 5;
                        }
                        gemGrid[r][c] = g;
                        gemDropOff[r][c] = 0.85f + (float)(GEM_N - r) * 0.12f;
                    }
                }
                statusMsg = "ENDLESS: Reach milestones for +10 Moves! Play until out of moves!";
                break;
            }
            case ArcadeGameId::DuelReflex: {
                duelPhase = 0;
                duelRound = 1;
                duelReactSumMs = 0.0f;
                duelBestMs = 9999;
                duelSlashAnim = 0.0f;
                duelTimer = 1.2f + (rng() % 18) * 0.1f;
                statusMsg = "ENDLESS DUEL #1: Wait for [STRIKE NOW!], react faster each round!";
                break;
            }
            case ArcadeGameId::WallRunner: {
                runY = 0.0f; runVy = 0.0f; runJumpsLeft = 2; runFlipAnim = 0.0f;
                runObs.clear();
                runSpawnTimer = 0.9f;
                runDist = 0.0f;
                statusMsg = "ENDLESS: Jump spikes [SPACE/CLICK] (Double-Jump!) as far as you can!";
                break;
            }
            default: break;
        }
    }

    void spawnMergeTile(bool asPostSlideSpawn = false) {
        std::vector<int> empties;
        for (int r = 0; r < 4; ++r) for (int c = 0; c < 4; ++c) if (mergeGrid[r][c] == 0) empties.push_back(r * 4 + c);
        if (empties.empty()) return;
        std::mt19937& rng = getRng();
        int pick = empties[rng() % empties.size()];
        int rr = pick / 4, cc = pick % 4;
        mergeGrid[rr][cc] = ((rng() % 10) == 0) ? 4 : 2;
        if (asPostSlideSpawn) {
            mergeSpawnR = rr;
            mergeSpawnC = cc;
            mergeSpawnAnim = 0.0f;
            mergePopAnim[rr][cc] = 1.0f;
        } else {
            mergePopAnim[rr][cc] = 1.32f;
        }
    }

    bool canMergeMove() const {
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                if (mergeGrid[r][c] == 0) return true;
                if (r + 1 < 4 && mergeGrid[r][c] == mergeGrid[r + 1][c]) return true;
                if (c + 1 < 4 && mergeGrid[r][c] == mergeGrid[r][c + 1]) return true;
            }
        }
        return false;
    }

    void doMergeSlide(int dr, int dc, SoundSynthesizer* audio) {
        if (isGameOver || isWon) return;
        if (mergeSlideProgress < 1.0f) {
            mergeSlideProgress = 1.0f;
            mergeSlideAnims.clear();
        }
        bool moved = false;
        int maxTile = 0;
        mergeSlideAnims.clear();
        mergeSpawnR = mergeSpawnC = -1;
        mergeSpawnAnim = 1.0f;

        auto slotCoord = [&](int fixedIdx, int pos) -> std::pair<int, int> {
            if (dc == -1) return { fixedIdx, pos };       // Left
            if (dc ==  1) return { fixedIdx, 3 - pos };   // Right
            if (dr == -1) return { pos, fixedIdx };       // Up
            return { 3 - pos, fixedIdx };                 // Down
        };

        for (int fixedIdx = 0; fixedIdx < 4; ++fixedIdx) {
            struct SrcTile { int val, r, c; };
            std::vector<SrcTile> src;
            src.reserve(4);
            for (int pos = 0; pos < 4; ++pos) {
                auto [rr, cc] = slotCoord(fixedIdx, pos);
                if (mergeGrid[rr][cc] != 0) src.push_back({ mergeGrid[rr][cc], rr, cc });
            }

            int outLine[4]{};
            int dstPos = 0;
            for (size_t i = 0; i < src.size(); ++i) {
                auto [dstR, dstC] = slotCoord(fixedIdx, dstPos);
                if (i + 1 < src.size() && src[i].val == src[i + 1].val) {
                    int newVal = src[i].val * 2;
                    outLine[dstPos] = newVal;
                    score += newVal;
                    mergeSlideAnims.push_back({ src[i].val, (float)src[i].r, (float)src[i].c, (float)dstR, (float)dstC, true });
                    mergeSlideAnims.push_back({ src[i + 1].val, (float)src[i + 1].r, (float)src[i + 1].c, (float)dstR, (float)dstC, true });
                    mergePopAnim[dstR][dstC] = 1.38f;
                    spawnBurst(0.28f + (dstC + 0.5f) * 0.11f, 0.14f + (dstR + 0.5f) * 0.18f, Color4(1.0f, 0.85f, 0.25f), 8, 0.25f, false);
                    i++;
                } else {
                    outLine[dstPos] = src[i].val;
                    mergeSlideAnims.push_back({ src[i].val, (float)src[i].r, (float)src[i].c, (float)dstR, (float)dstC, false });
                }
                dstPos++;
            }

            for (int pos = 0; pos < 4; ++pos) {
                auto [rr, cc] = slotCoord(fixedIdx, pos);
                if (mergeGrid[rr][cc] != outLine[pos]) moved = true;
                mergeGrid[rr][cc] = outLine[pos];
                maxTile = std::max(maxTile, outLine[pos]);
            }
        }

        if (moved) {
            spawnMergeTile(true);
            mergeSlideProgress = 0.0f;
            if (audio) audio->playChip();
            if (!canMergeMove()) {
                finishRound(false, 0, "NO SLIDES LEFT! Final Score: " + std::to_string(score), audio);
            }
        } else {
            mergeSlideAnims.clear();
            mergeSlideProgress = 1.0f;
        }
    }

    int resolveGemMatches(bool scorePoints) {
        bool mark[6][6]{};
        int cleared = 0;
        for (int r = 0; r < GEM_N; ++r) {
            for (int c = 0; c <= GEM_N - 3; ++c) {
                int g = gemGrid[r][c];
                if (g >= 0 && g == gemGrid[r][c + 1] && g == gemGrid[r][c + 2]) {
                    mark[r][c] = mark[r][c + 1] = mark[r][c + 2] = true;
                }
            }
        }
        for (int c = 0; c < GEM_N; ++c) {
            for (int r = 0; r <= GEM_N - 3; ++r) {
                int g = gemGrid[r][c];
                if (g >= 0 && g == gemGrid[r + 1][c] && g == gemGrid[r + 2][c]) {
                    mark[r][c] = mark[r + 1][c] = mark[r + 2][c] = true;
                }
            }
        }
        Color4 gCols[5] = { Color4(0.96f, 0.24f, 0.36f), Color4(0.24f, 0.86f, 1.0f), Color4(0.28f, 0.94f, 0.48f), Color4(0.98f, 0.82f, 0.22f), Color4(0.78f, 0.38f, 1.0f) };
        for (int r = 0; r < GEM_N; ++r) {
            for (int c = 0; c < GEM_N; ++c) {
                if (mark[r][c]) {
                    int g = std::clamp(gemGrid[r][c], 0, 4);
                    spawnBurst(0.28f + (c + 0.5f) * 0.075f, 0.14f + (r + 0.5f) * 0.125f, gCols[g], 8, 0.30f, true);
                    gemGrid[r][c] = -1;
                    cleared++;
                }
            }
        }
        if (cleared > 0) {
            if (scorePoints) {
                int gain = cleared * 15;
                score += gain;
                spawnPopup(0.50f, 0.44f, "+" + std::to_string(gain) + " GEMS!", Color4(0.42f, 1.0f, 0.65f));
            }
            std::mt19937& rng = getRng();
            for (int c = 0; c < GEM_N; ++c) {
                int writeR = GEM_N - 1;
                for (int r = GEM_N - 1; r >= 0; --r) {
                    if (gemGrid[r][c] >= 0) {
                        int dist = writeR - r;
                        gemGrid[writeR][c] = gemGrid[r][c];
                        if (dist > 0) gemDropOff[writeR][c] += (float)dist;
                        writeR--;
                    }
                }
                int newCount = writeR + 1;
                while (writeR >= 0) {
                    gemGrid[writeR][c] = (int)(rng() % 5);
                    gemDropOff[writeR][c] = (float)newCount + 0.4f;
                    writeR--;
                }
            }
        }
        return cleared;
    }

    void placeMinesAfterFirstClick(int safeR, int safeC) {
        std::vector<int> pool;
        for (int r = 0; r < SWEEP_N; ++r) {
            for (int c = 0; c < SWEEP_N; ++c) {
                if (std::abs(r - safeR) <= 1 && std::abs(c - safeC) <= 1) continue;
                pool.push_back(r * SWEEP_N + c);
            }
        }
        std::shuffle(pool.begin(), pool.end(), getRng());
        int minesToPlace = std::clamp(swMinesCount, 1, (int)pool.size());
        for (int i = 0; i < minesToPlace; ++i) swMine[pool[i]] = true;
        for (int r = 0; r < SWEEP_N; ++r) {
            for (int c = 0; c < SWEEP_N; ++c) {
                if (swMine[r * SWEEP_N + c]) continue;
                uint8_t cnt = 0;
                for (int dr = -1; dr <= 1; ++dr) {
                    for (int dc = -1; dc <= 1; ++dc) {
                        int nr = r + dr, nc = c + dc;
                        if (nr >= 0 && nr < SWEEP_N && nc >= 0 && nc < SWEEP_N && swMine[nr * SWEEP_N + nc]) cnt++;
                    }
                }
                swAdj[r * SWEEP_N + c] = cnt;
            }
        }
    }

    void revealSweepCell(int r, int c, SoundSynthesizer* audio) {
        if (r < 0 || r >= SWEEP_N || c < 0 || c >= SWEEP_N) return;
        int idx = r * SWEEP_N + c;
        if (swRevealed[idx] || swFlagged[idx]) return;
        if (swFirstClick) {
            swFirstClick = false;
            placeMinesAfterFirstClick(r, c);
        }
        if (swMine[idx]) {
            swRevealed[idx] = true;
            for (int i = 0; i < 64; ++i) {
                if (swMine[i]) { swRevealed[i] = true; swRevealAnim[i] = 0.01f; }
            }
            spawnBurst(0.28f + (c + 0.5f) * 0.055f, 0.14f + (r + 0.5f) * 0.09f, Color4(1.0f, 0.35f, 0.15f), 24, 0.45f, true);
            finishRound(false, 0, "KABOOM! Mine Detonated on Board #" + std::to_string(swBoard) + "!", audio);
            return;
        }
        std::vector<int> q{ idx };
        swRevealed[idx] = true;
        swRevealAnim[idx] = 0.01f;
        score += 10;
        while (!q.empty()) {
            int cur = q.back();
            q.pop_back();
            if (swAdj[cur] == 0) {
                int cr = cur / SWEEP_N, cc = cur % SWEEP_N;
                for (int dr = -1; dr <= 1; ++dr) {
                    for (int dc = -1; dc <= 1; ++dc) {
                        int nr = cr + dr, nc = cc + dc;
                        if (nr >= 0 && nr < SWEEP_N && nc >= 0 && nc < SWEEP_N) {
                            int nidx = nr * SWEEP_N + nc;
                            if (!swRevealed[nidx] && !swFlagged[nidx] && !swMine[nidx]) {
                                swRevealed[nidx] = true;
                                swRevealAnim[nidx] = 0.01f;
                                score += 10;
                                q.push_back(nidx);
                            }
                        }
                    }
                }
            }
        }
        int unrevealedSafe = 0;
        for (int i = 0; i < 64; ++i) if (!swMine[i] && !swRevealed[i]) unrevealedSafe++;
        if (unrevealedSafe == 0) {
            swBoard++;
            score += 150;
            swMinesCount = std::min(20, 10 + swBoard - 1);
            std::fill(std::begin(swMine), std::end(swMine), false);
            std::fill(std::begin(swRevealed), std::end(swRevealed), false);
            std::fill(std::begin(swFlagged), std::end(swFlagged), false);
            std::fill(std::begin(swAdj), std::end(swAdj), 0);
            std::fill(std::begin(swRevealAnim), std::end(swRevealAnim), 0.0f);
            swFirstClick = true;
            spawnBurst(0.50f, 0.50f, Color4(0.45f, 1.0f, 0.65f), 24, 0.45f, true);
            spawnPopup(0.50f, 0.42f, "BOARD CLEAR +150!", Color4(0.45f, 1.0f, 0.65f));
            statusMsg = "BOARD #" + std::to_string(swBoard) + " READY (" + std::to_string(swMinesCount) + " MINES)!";
            if (audio) audio->playGold();
        } else if (audio) {
            audio->playUiClick();
        }
    }

    void triggerStrikeAnvil(SoundSynthesizer* audio) {
        if (isGameOver || forgeLives <= 0) return;
        forgeHammerAnim = 1.0f;
        float center = forgeZoneStart + forgeZoneW * 0.5f;
        float err = std::abs(forgeCursor - center);
        if (err <= forgeZoneW * 0.5f) {
            int pts = (err <= forgeZoneW * 0.18f) ? 45 : 25;
            score += pts;
            forgeSpeed = std::min(2.65f, forgeSpeed + 0.09f);
            forgeZoneW = std::max(0.075f, forgeZoneW - 0.008f);
            std::mt19937& rng = getRng();
            forgeZoneStart = 0.15f + (rng() % 55) * 0.01f;
            statusMsg = (pts == 45) ? "MASTERWORK STRIKE! (+45)" : "SOLID HIT! (+25)";
            spawnBurst(0.50f, 0.34f, Color4(1.0f, 0.78f, 0.22f), pts == 45 ? 24 : 14, 0.52f, true);
            spawnPopup(0.50f, 0.24f, pts == 45 ? "MASTERWORK +45!" : "SOLID +25!", Color4(1.0f, 0.90f, 0.30f));
            triggerShake(pts == 45 ? 6.5f : 3.5f, 0.16f);
            if (audio) audio->playGold();
        } else {
            forgeLives--;
            statusMsg = "CLANG! Blade cracked! (" + std::to_string(forgeLives) + "/3 left)";
            spawnBurst(0.50f, 0.34f, Color4(1.0f, 0.35f, 0.35f), 10, 0.32f, true);
            spawnPopup(0.50f, 0.24f, "CRACK! -1 LIFE", Color4(1.0f, 0.40f, 0.40f));
            triggerShake(6.0f, 0.18f);
            if (forgeLives <= 0) {
                finishRound(false, 0, "BLADE SHATTERED! Endless Forge Score: " + std::to_string(score), audio);
            } else if (audio) {
                audio->playUiClick();
            }
        }
    }

    void triggerFireArtillery(SoundSynthesizer* audio) {
        if (isGameOver || isWon || artFlying || artShotsLeft <= 0) return;
        artShotsLeft--;
        artArmAnim = 1.0f;
        float rad = artAngleDeg * 3.1415926f / 180.0f;
        float spd = 0.55f + artPower * 0.80f;
        artProjX = 0.10f;
        artProjY = 0.78f;
        artProjVx = std::cos(rad) * spd;
        artProjVy = -std::sin(rad) * spd;
        artFlying = true;
        artSmokeTimer = 0.0f;
        spawnBurst(0.11f, 0.76f, Color4(0.95f, 0.85f, 0.65f), 8, 0.22f, false);
        if (audio) audio->playChip();
    }

    void triggerDuelAction(SoundSynthesizer* audio) {
        if (isGameOver) return;
        if (duelPhase == 0) {
            finishRound(false, 0, "FOUL! Swung BEFORE [STRIKE NOW!] (Round " + std::to_string(duelRound) + ")", audio);
        } else if (duelPhase == 1) {
            int ms = std::max(50, (int)std::lround(duelTimer * 1000.0f));
            duelReactSumMs += (float)ms;
            duelBestMs = std::min(duelBestMs, ms);
            int pts = std::max(20, 420 - ms);
            score += pts;
            duelSlashAnim = 1.0f;
            triggerShake(6.0f, 0.16f);
            spawnBurst(0.50f, 0.52f, Color4(0.90f, 0.96f, 1.0f), 18, 0.48f, true);
            spawnPopup(0.50f, 0.36f, std::to_string(ms) + "ms! (+" + std::to_string(pts) + ")", Color4(0.45f, 1.0f, 0.65f));
            if (audio) audio->playGold();
            duelRound++;
            duelPhase = 2;
            duelTimer = 0.95f;
            statusMsg = "HIT in " + std::to_string(ms) + "ms! Prepare for Endless Duel #" + std::to_string(duelRound) + "...";
        }
    }

    void triggerEchoPad(int pad, SoundSynthesizer* audio) {
        if (isGameOver || echoShowing || pad < 0 || pad > 3) return;
        echoLitPad = pad;
        echoGlow[pad] = 1.0f;
        echoRing[pad] = 0.01f;
        echoTimer = 0.22f;
        if (pad == echoSeq[echoInputIdx]) {
            score += 15;
            echoInputIdx++;
            if (audio) audio->playChip();
            if (echoInputIdx >= (int)echoSeq.size()) {
                echoSeq.push_back((int)(getRng()() % 4));
                echoShowing = true;
                echoShowIdx = 0;
                echoInputIdx = 0;
                echoTimer = 0.50f;
                statusMsg = "Correct! Memorize length " + std::to_string((int)echoSeq.size()) + " (ENDLESS)...";
            }
        } else {
            finishRound(false, 0, "WRONG RUNE! Sequence reached: " + std::to_string((int)echoSeq.size() - 1), audio);
        }
    }

    void update(float dt, SoundSynthesizer* audio) {
        animTime += dt;
        tickVfx(dt);
        if (isGameOver || isWon) return;
        std::mt19937& rng = getRng();

        switch (activeGame) {
            case ArcadeGameId::SiegeSerpent: {
                serpStepTimer += dt;
                serpStepInterval = std::max(0.065f, 0.17f - (float)(score / 30) * 0.008f);
                if (serpStepTimer >= serpStepInterval) {
                    serpStepTimer -= serpStepInterval;
                    serpPrevBody = serpBody;
                    serpDx = serpNextDx;
                    serpDy = serpNextDy;
                    GridPt head{ serpBody[0].x + serpDx, serpBody[0].y + serpDy };
                    if (head.x < 0 || head.x >= SERP_W || head.y < 0 || head.y >= SERP_H) {
                        finishRound(false, 0, "SERPENT HIT WALL! Final Score: " + std::to_string(score), audio);
                        return;
                    }
                    bool ate = (head.x == serpFood.x && head.y == serpFood.y);
                    size_t checkLen = ate ? serpBody.size() : (serpBody.size() - 1);
                    for (size_t k = 0; k < checkLen; ++k) {
                        if (serpBody[k].x == head.x && serpBody[k].y == head.y) {
                            finishRound(false, 0, "BIT OWN TAIL! Final Score: " + std::to_string(score), audio);
                            return;
                        }
                    }
                    serpBody.insert(serpBody.begin(), head);
                    if (ate) {
                        score += 25;
                        serpPrevBody.push_back(serpPrevBody.back()); // Keep prev tail length matched for smooth interpolation!
                        float fnx = 0.14f + ((float)serpFood.x + 0.5f) / (float)SERP_W * 0.72f;
                        float fny = 0.06f + ((float)serpFood.y + 0.5f) / (float)SERP_H * 0.88f;
                        spawnBurst(fnx, fny, Color4(1.0f, 0.30f, 0.42f), 14, 0.36f, false);
                        spawnPopup(fnx, fny, "+25", Color4(1.0f, 0.88f, 0.28f));
                        if (audio) audio->playGold();
                        bool placed = false;
                        for (int attempt = 0; attempt < 200; ++attempt) {
                            int fx = (int)(rng() % SERP_W), fy = (int)(rng() % SERP_H);
                            bool busy = false;
                            for (const auto& b : serpBody) if (b.x == fx && b.y == fy) busy = true;
                            if (!busy) { serpFood = { fx, fy }; placed = true; break; }
                        }
                        if (!placed) {
                            // Full board cleared! Reset serpent length to 3 while preserving score for endless play
                            serpBody = { {7, 6}, {6, 6}, {5, 6} };
                            serpPrevBody = serpBody;
                            serpDx = serpNextDx = 1;
                            serpDy = serpNextDy = 0;
                            serpFood = { 13, 6 };
                            spawnPopup(0.50f, 0.45f, "FULL BOARD +100!", Color4(0.45f, 1.0f, 0.65f));
                            score += 100;
                        }
                    } else {
                        serpBody.pop_back();
                    }
                }
                break;
            }
            case ArcadeGameId::WallBreaker: {
                if ((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000)) {
                    brkPaddleTargetX = std::max(0.10f, brkPaddleTargetX - 0.85f * dt);
                }
                if ((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) {
                    brkPaddleTargetX = std::min(0.90f, brkPaddleTargetX + 0.85f * dt);
                }
                brkPaddleX += (brkPaddleTargetX - brkPaddleX) * std::clamp(dt * 18.0f, 0.0f, 1.0f);

                brkBallX += brkBallVx * dt;
                brkBallY += brkBallVy * dt;
                brkTrail.push_back({ brkBallX, brkBallY });
                if (brkTrail.size() > 12) brkTrail.erase(brkTrail.begin());

                if (brkBallX < 0.02f) { brkBallX = 0.02f; brkBallVx = std::abs(brkBallVx); }
                if (brkBallX > 0.98f) { brkBallX = 0.98f; brkBallVx = -std::abs(brkBallVx); }
                if (brkBallY < 0.03f) { brkBallY = 0.03f; brkBallVy = std::abs(brkBallVy); }

                if (brkBallVy > 0.0f && brkBallY >= 0.88f && brkBallY <= 0.93f &&
                    std::abs(brkBallX - brkPaddleX) <= 0.11f) {
                    float offset = (brkBallX - brkPaddleX) / 0.11f;
                    brkBallVx = offset * 0.68f;
                    brkBallVy = -std::max(0.50f, std::abs(brkBallVy));
                    spawnBurst(brkBallX, 0.89f, Color4(0.45f, 0.90f, 1.0f), 6, 0.20f, false);
                    if (audio) audio->playChip();
                }

                int aliveBricks = 0;
                for (int r = 0; r < 5; ++r) {
                    for (int c = 0; c < 10; ++c) {
                        if (brkBricks[r][c] <= 0) continue;
                        aliveBricks++;
                        float bx = 0.04f + c * 0.092f;
                        float by = 0.08f + r * 0.068f;
                        if (brkBallX >= bx && brkBallX <= bx + 0.086f && brkBallY >= by && brkBallY <= by + 0.056f) {
                            brkBricks[r][c]--;
                            score += 20;
                            brkBallVy = -brkBallVy;
                            spawnBurst(bx + 0.043f, by + 0.028f, Color4(1.0f, 0.72f, 0.24f), 10, 0.34f, true);
                            spawnPopup(bx + 0.043f, by + 0.028f, "+20", Color4(1.0f, 0.92f, 0.45f));
                            triggerShake(3.0f, 0.08f);
                            if (audio) audio->playGold();
                            if (brkBricks[r][c] == 0) aliveBricks--;
                            break;
                        }
                    }
                }
                if (aliveBricks == 0) {
                    brkStage++;
                    score += 100;
                    int armorRows = std::min(5, brkStage);
                    for (int r = 0; r < 5; ++r) {
                        for (int c = 0; c < 10; ++c) brkBricks[r][c] = (r < armorRows) ? 2 : 1;
                    }
                    float spdBoost = std::min(1.45f, 1.0f + (float)(brkStage - 1) * 0.06f);
                    brkBallX = brkPaddleX; brkBallY = 0.72f;
                    brkBallVx = 0.38f * spdBoost; brkBallVy = -0.56f * spdBoost;
                    brkTrail.clear();
                    spawnBurst(0.50f, 0.40f, Color4(1.0f, 0.88f, 0.30f), 22, 0.45f, true);
                    spawnPopup(0.50f, 0.42f, "WALL #" + std::to_string(brkStage) + " (+100)!", Color4(0.45f, 1.0f, 0.65f));
                    statusMsg = "STAGE #" + std::to_string(brkStage) + " | LIVES: " + std::to_string(brkLives);
                    if (audio) audio->playFanfare();
                    return;
                }
                if (brkBallY > 1.02f) {
                    brkLives--;
                    brkTrail.clear();
                    triggerShake(6.0f, 0.18f);
                    if (brkLives <= 0) {
                        finishRound(false, 0, "ORB LOST on Stage #" + std::to_string(brkStage) + "! Score: " + std::to_string(score), audio);
                        return;
                    }
                    float spdBoost = std::min(1.45f, 1.0f + (float)(brkStage - 1) * 0.06f);
                    brkBallX = brkPaddleX; brkBallY = 0.72f; brkBallVx = 0.36f * spdBoost; brkBallVy = -0.56f * spdBoost;
                    statusMsg = "STAGE #" + std::to_string(brkStage) + " | Lives left: " + std::to_string(brkLives);
                }
                break;
            }
            case ArcadeGameId::GoblinWhack: {
                whackSpawnTimer -= dt;
                if (whackHammerTimer > 0.0f) whackHammerTimer = std::max(0.0f, whackHammerTimer - dt * 5.0f);
                for (int i = 0; i < 9; ++i) {
                    float targetPop = (whackType[i] > 0) ? 1.0f : 0.0f;
                    whackPopAnim[i] += (targetPop - whackPopAnim[i]) * std::clamp(dt * 14.0f, 0.0f, 1.0f);
                    if (whackType[i] > 0) {
                        whackHoleTimer[i] -= dt;
                        if (whackHoleTimer[i] <= 0.0f) {
                            int escapedType = whackType[i];
                            whackType[i] = 0;
                            if (escapedType == 1 || escapedType == 2) {
                                whackLives--;
                                float hnx = 0.35f + (float)(i % 3) * 0.15f;
                                float hny = 0.35f + (float)(i / 3) * 0.15f;
                                spawnPopup(hnx, hny, "MISSED! -1", Color4(1.0f, 0.35f, 0.35f));
                                triggerShake(4.0f, 0.12f);
                                if (whackLives <= 0) {
                                    finishRound(false, 0, "TOO MANY GOBLINS ESCAPED! Score: " + std::to_string(score), audio);
                                    return;
                                }
                            }
                        }
                    }
                }
                if (whackSpawnTimer <= 0.0f) {
                    whackSpawnTimer = std::max(0.28f, 0.44f - (float)(score / 150) * 0.02f);
                    int hole = (int)(rng() % 9);
                    if (whackType[hole] == 0) {
                        int roll = (int)(rng() % 10);
                        whackType[hole] = (roll < 2) ? 2 : (roll == 9 ? 3 : 1);
                        float durBase = (whackType[hole] == 2) ? 1.05f : 1.45f;
                        whackHoleTimer[hole] = std::max(0.85f, durBase - (float)(score / 200) * 0.05f);
                    }
                }
                break;
            }
            case ArcadeGameId::CrownMerge: {
                if (mergeSlideProgress < 1.0f) {
                    mergeSlideProgress = std::min(1.0f, mergeSlideProgress + dt / 0.13f);
                    if (mergeSlideProgress >= 1.0f) {
                        mergeSlideAnims.clear();
                    }
                } else {
                    if (mergeSpawnAnim < 1.0f) {
                        mergeSpawnAnim = std::min(1.0f, mergeSpawnAnim + dt / 0.10f);
                    }
                    for (int r = 0; r < 4; ++r) {
                        for (int c = 0; c < 4; ++c) {
                            if (mergePopAnim[r][c] > 1.0f) {
                                mergePopAnim[r][c] = std::max(1.0f, mergePopAnim[r][c] - dt * 3.5f);
                            }
                        }
                    }
                }
                break;
            }
            case ArcadeGameId::RelicMemory: {
                for (int i = 0; i < 16; ++i) {
                    bool show = memMatched[i] || i == memFlipA || i == memFlipB;
                    float target = show ? 1.0f : 0.0f;
                    if (memFlipAnim[i] < target) memFlipAnim[i] = std::min(target, memFlipAnim[i] + dt * 7.5f);
                    else if (memFlipAnim[i] > target) memFlipAnim[i] = std::max(target, memFlipAnim[i] - dt * 7.5f);
                }
                if (memHideTimer > 0.0f) {
                    memHideTimer -= dt;
                    if (memHideTimer <= 0.0f) { memFlipA = memFlipB = -1; }
                }
                break;
            }
            case ArcadeGameId::RuneEcho: {
                for (int i = 0; i < 4; ++i) {
                    float tg = (echoLitPad == i) ? 1.0f : 0.0f;
                    echoGlow[i] += (tg - echoGlow[i]) * std::clamp(dt * 14.0f, 0.0f, 1.0f);
                    if (echoRing[i] > 0.0f) {
                        echoRing[i] += dt * 2.2f;
                        if (echoRing[i] >= 1.0f) echoRing[i] = 0.0f;
                    }
                }
                if (echoShowing) {
                    echoTimer -= dt;
                    float showMul = std::max(0.62f, 1.0f - (float)echoSeq.size() * 0.025f);
                    if (echoTimer <= 0.0f) {
                        if (echoLitPad >= 0) {
                            echoLitPad = -1;
                            echoTimer = 0.14f * showMul;
                        } else if (echoShowIdx < (int)echoSeq.size()) {
                            echoLitPad = echoSeq[echoShowIdx++];
                            echoRing[echoLitPad] = 0.01f;
                            echoTimer = 0.44f * showMul;
                            if (audio) audio->playUiClick();
                        } else {
                            echoShowing = false;
                            statusMsg = "YOUR TURN: Repeat " + std::to_string((int)echoSeq.size()) + " runes!";
                        }
                    }
                } else if (echoLitPad >= 0) {
                    echoTimer -= dt;
                    if (echoTimer <= 0.0f) echoLitPad = -1;
                }
                break;
            }
            case ArcadeGameId::GriffinGlide: {
                glFlapAnim = std::max(0.0f, glFlapAnim - dt * 4.0f);
                glSkyScroll += 0.12f * dt;
                glVy += 1.65f * dt;
                glY += glVy * dt;
                glSpawnTimer -= dt;
                float pilSpd = std::min(0.64f, 0.42f + (float)(score / 100) * 0.025f);
                float spawnInt = std::max(1.00f, 1.45f - (float)(score / 100) * 0.04f);
                if (glSpawnTimer <= 0.0f) {
                    glSpawnTimer = spawnInt;
                    float gapY = 0.28f + (rng() % 44) * 0.01f;
                    glPillars.push_back({ 1.06f, gapY, false });
                }
                for (auto& p : glPillars) {
                    p.x -= pilSpd * dt;
                    if (!p.scored && p.x < 0.24f) {
                        p.scored = true;
                        score += 20;
                        spawnPopup(0.24f, glY - 0.08f, "+20!", Color4(0.45f, 1.0f, 0.65f));
                        if (audio) audio->playChip();
                    }
                    if (std::abs(p.x - 0.24f) < 0.055f && std::abs(glY - p.gapY) > 0.14f) {
                        spawnBurst(0.24f, glY, Color4(1.0f, 0.82f, 0.24f), 16, 0.40f, true);
                        finishRound(false, 0, "GRIFFIN CLIPPED A PILLAR! Score: " + std::to_string(score), audio);
                        return;
                    }
                }
                while (!glPillars.empty() && glPillars.front().x < -0.10f) glPillars.erase(glPillars.begin());
                if (glY < 0.04f || glY > 0.96f) {
                    finishRound(false, 0, "GRIFFIN CRASHED! Score: " + std::to_string(score), audio);
                }
                break;
            }
            case ArcadeGameId::SiegeArtillery: {
                if (artArmAnim > 0.0f) artArmAnim = std::max(0.0f, artArmAnim - dt * 4.5f);
                if (!artFlying && !isGameOver && !isWon) {
                    if ((GetAsyncKeyState('W') & 0x8000) || (GetAsyncKeyState(VK_UP) & 0x8000))    artAngleDeg = std::min(80.0f, artAngleDeg + 38.0f * dt);
                    if ((GetAsyncKeyState('S') & 0x8000) || (GetAsyncKeyState(VK_DOWN) & 0x8000))  artAngleDeg = std::max(15.0f, artAngleDeg - 38.0f * dt);
                    if ((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000)) artPower = std::min(1.0f, artPower + 0.42f * dt);
                    if ((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000))  artPower = std::max(0.25f, artPower - 0.42f * dt);
                }
                if (artFlying) {
                    artProjVx += artWind * dt;
                    artProjVy += 0.92f * dt;
                    artProjX += artProjVx * dt;
                    artProjY += artProjVy * dt;
                    artSmokeTimer += dt;
                    if (artSmokeTimer >= 0.025f) {
                        artSmokeTimer = 0.0f;
                        particles.push_back({ artProjX, artProjY, 0.0f, -0.02f, 0.35f, 0.35f, 4.5f, Color4(0.85f, 0.85f, 0.90f, 0.65f), false });
                    }
                    float dx = artProjX - artTargetX, dy = artProjY - artTargetY;
                    if (dx * dx + dy * dy <= 0.0028f) {
                        artFlying = false;
                        score += 80;
                        artShotsLeft = std::min(8, artShotsLeft + 2);
                        spawnBurst(artTargetX, artTargetY, Color4(1.0f, 0.58f, 0.16f), 24, 0.52f, true);
                        spawnPopup(artTargetX, artTargetY - 0.08f, "HIT +80! +2 SHOTS", Color4(1.0f, 0.90f, 0.30f));
                        triggerShake(8.0f, 0.24f);
                        if (audio) audio->playExplosion();
                        artTargetX = 0.56f + (rng() % 34) * 0.01f;
                        artWind = ((int)(rng() % 11) - 5) * 0.04f;
                        statusMsg = "DIRECT HIT! (+80, +2 Shots) New target & wind shifted!";
                    } else if (artProjX > 1.05f || artProjY > 0.88f || artProjX < 0.0f) {
                        artFlying = false;
                        spawnBurst(std::clamp(artProjX, 0.05f, 0.95f), 0.83f, Color4(0.65f, 0.58f, 0.48f), 10, 0.24f, true);
                        statusMsg = "Shot missed! (" + std::to_string(artShotsLeft) + " boulders left)";
                        if (artShotsLeft <= 0) {
                            finishRound(false, 0, "OUT OF BOULDERS! Final Score: " + std::to_string(score), audio);
                        }
                    }
                }
                break;
            }
            case ArcadeGameId::AnvilForge: {
                if (forgeHammerAnim > 0.0f) forgeHammerAnim = std::max(0.0f, forgeHammerAnim - dt * 5.0f);
                forgeCursor += forgeDir * forgeSpeed * dt;
                if (forgeCursor >= 1.0f) { forgeCursor = 1.0f; forgeDir = -1.0f; }
                if (forgeCursor <= 0.0f) { forgeCursor = 0.0f; forgeDir = 1.0f; }
                break;
            }
            case ArcadeGameId::SapperSweep: {
                for (int i = 0; i < 64; ++i) {
                    if (swRevealAnim[i] > 0.0f && swRevealAnim[i] < 1.0f) {
                        swRevealAnim[i] = std::min(1.0f, swRevealAnim[i] + dt * 8.0f);
                    }
                }
                break;
            }
            case ArcadeGameId::ArcherVolley: {
                volleySpawnTimer -= dt;
                for (size_t i = 0; i < arrowStreaks.size(); ) {
                    arrowStreaks[i].life -= dt;
                    if (arrowStreaks[i].life <= 0.0f) arrowStreaks.erase(arrowStreaks.begin() + (ptrdiff_t)i);
                    else ++i;
                }
                if (volleySpawnTimer <= 0.0f) {
                    volleySpawnTimer = std::max(0.24f, 0.46f - (float)(score / 250) * 0.03f);
                    VolleyBalloon b{};
                    b.x = 0.08f + (rng() % 84) * 0.01f;
                    b.y = 1.04f;
                    b.phase = (float)(rng() % 628) * 0.01f;
                    int roll = (int)(rng() % 10);
                    b.kind = (roll >= 8) ? 2 : (roll >= 5 ? 1 : 0);
                    float spdScale = std::min(1.55f, 1.0f + (float)(score / 300) * 0.06f);
                    b.vy = ((b.kind == 2) ? 0.36f : (b.kind == 1 ? 0.28f : 0.22f)) * spdScale;
                    b.rad = (b.kind == 2) ? 0.038f : 0.048f;
                    b.alive = true;
                    volleyTargets.push_back(b);
                }
                for (auto& b : volleyTargets) {
                    if (!b.alive) continue;
                    b.y -= b.vy * dt;
                    b.x = std::clamp(b.x + std::sin(animTime * 3.0f + b.phase) * 0.04f * dt, 0.06f, 0.94f);
                    if (b.y < -0.05f) {
                        b.alive = false;
                        volleyLives--;
                        spawnPopup(b.x, 0.08f, "-1 ESCAPED!", Color4(1.0f, 0.32f, 0.32f));
                        triggerFlash(Color4(1.0f, 0.25f, 0.25f, 0.18f), 0.15f);
                        if (volleyLives <= 0) {
                            finishRound(false, 0, "TARGETS ESCAPED! Archery Score: " + std::to_string(score), audio);
                            return;
                        }
                    }
                }
                volleyTargets.erase(std::remove_if(volleyTargets.begin(), volleyTargets.end(),
                    [](const VolleyBalloon& b) { return !b.alive; }), volleyTargets.end());
                break;
            }
            case ArcadeGameId::GemAlchemy: {
                for (int r = 0; r < GEM_N; ++r) {
                    for (int c = 0; c < GEM_N; ++c) {
                        if (gemDropOff[r][c] > 0.0f) {
                            gemDropOff[r][c] = std::max(0.0f, gemDropOff[r][c] - dt * 4.5f);
                        }
                    }
                }
                break;
            }
            case ArcadeGameId::DuelReflex: {
                if (duelSlashAnim > 0.0f) duelSlashAnim = std::max(0.0f, duelSlashAnim - dt * 4.5f);
                duelTimer += (duelPhase == 1) ? dt : -dt;
                if (duelPhase == 0 && duelTimer <= 0.0f) {
                    duelPhase = 1;
                    duelTimer = 0.0f;
                    triggerFlash(Color4(1.0f, 0.88f, 0.24f, 0.32f), 0.25f);
                    statusMsg = "STRIKE NOW! CLICK OR PRESS [SPACE]!";
                    if (audio) audio->playChip();
                } else if (duelPhase == 1) {
                    float maxReactSec = std::max(0.26f, 0.85f - (float)(duelRound - 1) * 0.045f);
                    if (duelTimer > maxReactSec) {
                        finishRound(false, 0, "TOO SLOW! Enemy struck first on Duel #" + std::to_string(duelRound) + "!", audio);
                        return;
                    }
                } else if (duelPhase == 2 && duelTimer <= 0.0f) {
                    duelPhase = 0;
                    duelTimer = 1.0f + (rng() % 20) * 0.1f;
                    statusMsg = "Endless Duel #" + std::to_string(duelRound) + ": Hold steady...";
                }
                break;
            }
            case ArcadeGameId::WallRunner: {
                runDist += dt * 32.0f;
                score = (int)runDist;
                if (runFlipAnim > 0.0f) runFlipAnim = std::max(0.0f, runFlipAnim - dt * 3.0f);
                if (runY > 0.0f || runVy != 0.0f) {
                    runVy -= 2.9f * dt;
                    runY += runVy * dt;
                    if (runY <= 0.0f) {
                        runY = 0.0f; runVy = 0.0f; runJumpsLeft = 2; runFlipAnim = 0.0f;
                        spawnBurst(0.18f, 0.79f, Color4(0.70f, 0.72f, 0.78f), 6, 0.16f, true);
                    }
                }
                float runSpd = std::min(0.95f, 0.54f + runDist * 0.00065f);
                runSpawnTimer -= dt;
                if (runSpawnTimer <= 0.0f) {
                    runSpawnTimer = std::max(0.55f, (0.85f + (rng() % 65) * 0.01f) * (0.54f / runSpd));
                    float h = (rng() % 3 == 0) ? 0.16f : 0.10f;
                    runObs.push_back({ 1.06f, 0.045f, h, false });
                }
                for (auto& o : runObs) {
                    o.x -= runSpd * dt;
                    if (std::abs(o.x - 0.18f) < 0.036f && runY < o.h) {
                        finishRound(false, 0, "TRIPPED ON RAMPART SPIKE! Distance: " + std::to_string(score) + "m", audio);
                        return;
                    }
                }
                while (!runObs.empty() && runObs.front().x < -0.08f) runObs.erase(runObs.begin());
                break;
            }
            default: break;
        }
    }

    void handleMouseMove(int mx, int my, int screenW, int screenH) {
        (void)screenW; (void)screenH;
        mouseNx = std::clamp(((float)mx - viewArenaX) / std::max(1.0f, viewArenaW), 0.0f, 1.0f);
        mouseNy = std::clamp(((float)my - viewArenaY) / std::max(1.0f, viewArenaH), 0.0f, 1.0f);
        if (activeGame == ArcadeGameId::WallBreaker && !isGameOver && !isWon) {
            brkPaddleTargetX = std::clamp(mouseNx, 0.10f, 0.90f);
        }
    }

    void handleRightClick(int mx, int my, int screenW, int screenH, SoundSynthesizer* audio) {
        if (activeGame != ArcadeGameId::SapperSweep || isGameOver || isWon) return;
        (void)screenW; (void)screenH;
        float boardSz = std::min(viewArenaW * 0.65f, viewArenaH * 0.88f);
        float bx = viewArenaX + (viewArenaW - boardSz) * 0.5f;
        float by = viewArenaY + (viewArenaH - boardSz) * 0.5f;
        float cell = boardSz / (float)SWEEP_N;
        if (mx >= bx && mx <= bx + boardSz && my >= by && my <= by + boardSz) {
            int c = (int)(((float)mx - bx) / cell);
            int r = (int)(((float)my - by) / cell);
            int idx = r * SWEEP_N + c;
            if (!swRevealed[idx]) {
                swFlagged[idx] = !swFlagged[idx];
                if (audio) audio->playUiClick();
            }
        }
    }

    bool handleClick(int mx, int my, int screenW, int screenH, SoundSynthesizer* audio) {
        if (mx >= 28 && mx <= 218 && my >= 14 && my <= 52) {
            if (audio) audio->playUiClick();
            return true;
        }
        if (mx >= screenW - 350 && mx <= screenW - 220 && my >= 14 && my <= 52) {
            init(activeGame, upgradesPtr);
            if (audio) audio->playChip();
            return false;
        }

        if (isGameOver || isWon) {
            float cx = (float)screenW * 0.5f, cy = (float)screenH * 0.5f;
            if (mx >= cx - 220 && mx <= cx - 15 && my >= cy + 52 && my <= cy + 96) {
                init(activeGame, upgradesPtr);
                if (audio) audio->playChip();
            } else if (mx >= cx + 15 && mx <= cx + 220 && my >= cy + 52 && my <= cy + 96) {
                if (audio) audio->playUiClick();
                return true;
            }
            return false;
        }

        float nx = ((float)mx - viewArenaX) / std::max(1.0f, viewArenaW);
        float ny = ((float)my - viewArenaY) / std::max(1.0f, viewArenaH);
        if (nx < 0.0f || nx > 1.0f || ny < 0.0f || ny > 1.0f) return false;

        switch (activeGame) {
            case ArcadeGameId::GoblinWhack: {
                float gridSz = std::min(viewArenaW * 0.58f, viewArenaH * 0.86f);
                float gx = viewArenaX + (viewArenaW - gridSz) * 0.5f;
                float gy = viewArenaY + (viewArenaH - gridSz) * 0.5f;
                float cell = gridSz / 3.0f;
                if (mx >= gx && mx <= gx + gridSz && my >= gy && my <= gy + gridSz) {
                    int col = std::clamp((int)(((float)mx - gx) / cell), 0, 2);
                    int row = std::clamp((int)(((float)my - gy) / cell), 0, 2);
                    int idx = row * 3 + col;
                    whackHammerTimer = 1.0f;
                    whackHammerNx = (gx + (col + 0.5f) * cell - viewArenaX) / viewArenaW;
                    whackHammerNy = (gy + (row + 0.5f) * cell - viewArenaY) / viewArenaH;
                    if (whackType[idx] == 1) {
                        score += 15; whackType[idx] = 0;
                        spawnBurst(whackHammerNx, whackHammerNy, Color4(0.36f, 0.92f, 0.30f), 12, 0.32f, true);
                        spawnPopup(whackHammerNx, whackHammerNy, "+15", Color4(0.45f, 1.0f, 0.58f));
                        if (audio) audio->playChip();
                    } else if (whackType[idx] == 2) {
                        score += 45; whackType[idx] = 0;
                        spawnBurst(whackHammerNx, whackHammerNy, Color4(1.0f, 0.86f, 0.22f), 20, 0.42f, true);
                        spawnPopup(whackHammerNx, whackHammerNy, "GOLD +45!", Color4(1.0f, 0.92f, 0.30f));
                        triggerShake(4.0f, 0.12f);
                        if (audio) audio->playGold();
                    } else if (whackType[idx] == 3) {
                        score = std::max(0, score - 25); whackType[idx] = 0;
                        whackLives--;
                        spawnBurst(whackHammerNx, whackHammerNy, Color4(1.0f, 0.30f, 0.30f), 14, 0.32f, true);
                        spawnPopup(whackHammerNx, whackHammerNy, "ALLY -1 LIFE!", Color4(1.0f, 0.35f, 0.35f));
                        triggerShake(6.0f, 0.18f);
                        if (whackLives <= 0) {
                            finishRound(false, 0, "STRUCK ALLIED KNIGHTS! Score: " + std::to_string(score), audio);
                        } else if (audio) {
                            audio->playExplosion();
                        }
                    } else {
                        spawnBurst(whackHammerNx, whackHammerNy, Color4(0.65f, 0.52f, 0.38f), 6, 0.16f, true);
                    }
                }
                break;
            }
            case ArcadeGameId::RelicMemory: {
                if (memHideTimer > 0.0f) return false;
                float gridSz = std::min(viewArenaW * 0.58f, viewArenaH * 0.88f);
                float gx = viewArenaX + (viewArenaW - gridSz) * 0.5f;
                float gy = viewArenaY + (viewArenaH - gridSz) * 0.5f;
                float cell = gridSz / 4.0f;
                if (mx >= gx && mx <= gx + gridSz && my >= gy && my <= gy + gridSz) {
                    int c = std::clamp((int)(((float)mx - gx) / cell), 0, 3);
                    int r = std::clamp((int)(((float)my - gy) / cell), 0, 3);
                    int idx = r * 4 + c;
                    if (memMatched[idx] || idx == memFlipA) return false;
                    if (audio) audio->playCard();
                    if (memFlipA < 0) {
                        memFlipA = idx;
                    } else {
                        memFlipB = idx;
                        memMoves++;
                        if (memValues[memFlipA] == memValues[memFlipB]) {
                            memMatched[memFlipA] = memMatched[memFlipB] = true;
                            float fx = (gx + (c + 0.5f) * cell - viewArenaX) / viewArenaW;
                            float fy = (gy + (r + 0.5f) * cell - viewArenaY) / viewArenaH;
                            spawnBurst(fx, fy, Color4(0.38f, 1.0f, 0.60f), 16, 0.34f, false);
                            spawnPopup(fx, fy, "PAIR +40!", Color4(0.45f, 1.0f, 0.65f));
                            memFlipA = memFlipB = -1;
                            score += 40;
                            if (audio) audio->playGold();
                            bool allDone = true;
                            for (int k = 0; k < 16; ++k) if (!memMatched[k]) allDone = false;
                            if (allDone) {
                                memRound++;
                                score += 100;
                                memLives = std::min(6, memLives + 2);
                                int vals[16];
                                for (int k = 0; k < 8; ++k) { vals[2 * k] = k; vals[2 * k + 1] = k; }
                                std::shuffle(vals, vals + 16, getRng());
                                for (int k = 0; k < 16; ++k) { memValues[k] = vals[k]; memMatched[k] = false; memFlipAnim[k] = 0.0f; }
                                memFlipA = memFlipB = -1;
                                memHideTimer = 0.0f;
                                spawnPopup(0.50f, 0.45f, "BOARD CLEAR +100!", Color4(0.45f, 1.0f, 0.65f));
                                statusMsg = "BOARD #" + std::to_string(memRound) + " (+2 Hearts)!";
                                if (audio) audio->playFanfare();
                            }
                        } else {
                            memHideTimer = 0.55f;
                            memLives--;
                            if (memLives <= 0) {
                                finishRound(false, 0, "OUT OF HEARTS on Board #" + std::to_string(memRound) + "! Score: " + std::to_string(score), audio);
                            }
                        }
                    }
                }
                break;
            }
            case ArcadeGameId::RuneEcho: {
                float gridSz = std::min(viewArenaW * 0.52f, viewArenaH * 0.82f);
                float gx = viewArenaX + (viewArenaW - gridSz) * 0.5f;
                float gy = viewArenaY + (viewArenaH - gridSz) * 0.5f;
                if (mx >= gx && mx <= gx + gridSz && my >= gy && my <= gy + gridSz) {
                    int c = (mx < gx + gridSz * 0.5f) ? 0 : 1;
                    int r = (my < gy + gridSz * 0.5f) ? 0 : 1;
                    triggerEchoPad(r * 2 + c, audio);
                }
                break;
            }
            case ArcadeGameId::GriffinGlide: {
                glVy = -0.58f;
                glFlapAnim = 1.0f;
                spawnBurst(0.22f, glY + 0.02f, Color4(1.0f, 0.90f, 0.50f), 7, 0.22f, true);
                if (audio) audio->playUiClick();
                break;
            }
            case ArcadeGameId::SiegeArtillery: {
                triggerFireArtillery(audio);
                break;
            }
            case ArcadeGameId::AnvilForge: {
                triggerStrikeAnvil(audio);
                break;
            }
            case ArcadeGameId::SapperSweep: {
                float boardSz = std::min(viewArenaW * 0.65f, viewArenaH * 0.88f);
                float bx = viewArenaX + (viewArenaW - boardSz) * 0.5f;
                float by = viewArenaY + (viewArenaH - boardSz) * 0.5f;
                float cell = boardSz / (float)SWEEP_N;
                if (mx >= bx && mx <= bx + boardSz && my >= by && my <= by + boardSz) {
                    int c = std::clamp((int)(((float)mx - bx) / cell), 0, SWEEP_N - 1);
                    int r = std::clamp((int)(((float)my - by) / cell), 0, SWEEP_N - 1);
                    revealSweepCell(r, c, audio);
                }
                break;
            }
            case ArcadeGameId::ArcherVolley: {
                arrowStreaks.push_back({ 0.50f, 0.92f, nx, ny, 0.16f, 0.16f });
                for (auto it = volleyTargets.rbegin(); it != volleyTargets.rend(); ++it) {
                    if (!it->alive) continue;
                    float dx = (nx - it->x) * (viewArenaW / viewArenaH);
                    float dy = ny - it->y;
                    if (dx * dx + dy * dy <= (it->rad + 0.016f) * (it->rad + 0.016f)) {
                        it->alive = false;
                        int pts = (it->kind == 2) ? 50 : (it->kind == 1 ? 25 : 15);
                        score += pts;
                        Color4 pc = (it->kind == 2) ? Color4(1.0f, 0.88f, 0.25f) : (it->kind == 1 ? Color4(0.32f, 0.82f, 1.0f) : Color4(0.96f, 0.30f, 0.36f));
                        spawnBurst(it->x, it->y, pc, 16, 0.38f, true);
                        spawnPopup(it->x, it->y, "+" + std::to_string(pts), pc);
                        if (audio) audio->playGold();
                        break;
                    }
                }
                break;
            }
            case ArcadeGameId::GemAlchemy: {
                float boardSz = std::min(viewArenaW * 0.60f, viewArenaH * 0.88f);
                float bx = viewArenaX + (viewArenaW - boardSz) * 0.5f;
                float by = viewArenaY + (viewArenaH - boardSz) * 0.5f;
                float cell = boardSz / (float)GEM_N;
                if (mx >= bx && mx <= bx + boardSz && my >= by && my <= by + boardSz) {
                    int c = std::clamp((int)(((float)mx - bx) / cell), 0, GEM_N - 1);
                    int r = std::clamp((int)(((float)my - by) / cell), 0, GEM_N - 1);
                    if (gemSelR < 0) {
                        gemSelR = r; gemSelC = c;
                        if (audio) audio->playUiClick();
                    } else if (std::abs(gemSelR - r) + std::abs(gemSelC - c) == 1) {
                        std::swap(gemGrid[gemSelR][gemSelC], gemGrid[r][c]);
                        int totalCleared = 0, cascade = 0;
                        while (int hit = resolveGemMatches(true)) { totalCleared += hit; cascade++; if (cascade > 6) break; }
                        if (totalCleared == 0) {
                            std::swap(gemGrid[gemSelR][gemSelC], gemGrid[r][c]);
                            if (audio) audio->playUiClick();
                        } else {
                            gemMovesLeft--;
                            if (audio) audio->playGold();
                            while (score >= gemNextMilestone) {
                                gemMovesLeft += 10;
                                gemMilestoneStep += 60;
                                gemNextMilestone += gemMilestoneStep;
                                spawnPopup(0.50f, 0.32f, "+10 MOVES!", Color4(1.0f, 0.90f, 0.30f));
                                if (audio) audio->playFanfare();
                            }
                            if (gemMovesLeft <= 0) {
                                finishRound(false, 0, "OUT OF MOVES! Final Gem Score: " + std::to_string(score), audio);
                            }
                        }
                        gemSelR = gemSelC = -1;
                    } else {
                        gemSelR = r; gemSelC = c;
                        if (audio) audio->playUiClick();
                    }
                }
                break;
            }
            case ArcadeGameId::DuelReflex: {
                triggerDuelAction(audio);
                break;
            }
            case ArcadeGameId::WallRunner: {
                if (runJumpsLeft > 0) {
                    runVy = 1.02f;
                    if (runJumpsLeft == 1) runFlipAnim = 1.0f;
                    runJumpsLeft--;
                    spawnBurst(0.18f, 0.78f - runY * 0.7f, Color4(0.45f, 0.90f, 1.0f), 8, 0.24f, true);
                    if (audio) audio->playUiClick();
                }
                break;
            }
            default: break;
        }
        return false;
    }

    void handleKeyDown(int vk, SoundSynthesizer* audio) {
        if (vk == 'R' && (isGameOver || isWon)) {
            init(activeGame, upgradesPtr);
            if (audio) audio->playChip();
            return;
        }
        if (isGameOver || isWon) return;

        switch (activeGame) {
            case ArcadeGameId::SiegeSerpent: {
                if ((vk == 'W' || vk == VK_UP) && serpDy != 1)        { serpNextDx = 0; serpNextDy = -1; }
                else if ((vk == 'S' || vk == VK_DOWN) && serpDy != -1) { serpNextDx = 0; serpNextDy = 1; }
                else if ((vk == 'A' || vk == VK_LEFT) && serpDx != 1)  { serpNextDx = -1; serpNextDy = 0; }
                else if ((vk == 'D' || vk == VK_RIGHT) && serpDx != -1){ serpNextDx = 1; serpNextDy = 0; }
                break;
            }
            case ArcadeGameId::WallBreaker: {
                if (vk == 'A' || vk == VK_LEFT)       brkPaddleTargetX = std::max(0.10f, brkPaddleTargetX - 0.08f);
                else if (vk == 'D' || vk == VK_RIGHT) brkPaddleTargetX = std::min(0.90f, brkPaddleTargetX + 0.08f);
                break;
            }
            case ArcadeGameId::CrownMerge: {
                if (vk == 'W' || vk == VK_UP)         doMergeSlide(-1, 0, audio);
                else if (vk == 'S' || vk == VK_DOWN)  doMergeSlide(1, 0, audio);
                else if (vk == 'A' || vk == VK_LEFT)  doMergeSlide(0, -1, audio);
                else if (vk == 'D' || vk == VK_RIGHT) doMergeSlide(0, 1, audio);
                break;
            }
            case ArcadeGameId::RuneEcho: {
                if (vk >= '1' && vk <= '4') triggerEchoPad(vk - '1', audio);
                break;
            }
            case ArcadeGameId::GriffinGlide: {
                if (vk == VK_SPACE || vk == 'W' || vk == VK_UP) {
                    glVy = -0.58f;
                    glFlapAnim = 1.0f;
                    spawnBurst(0.22f, glY + 0.02f, Color4(1.0f, 0.90f, 0.50f), 7, 0.22f, true);
                    if (audio) audio->playUiClick();
                }
                break;
            }
            case ArcadeGameId::SiegeArtillery: {
                if (vk == 'W' || vk == VK_UP)         artAngleDeg = std::min(80.0f, artAngleDeg + 2.5f);
                else if (vk == 'S' || vk == VK_DOWN)  artAngleDeg = std::max(15.0f, artAngleDeg - 2.5f);
                else if (vk == 'D' || vk == VK_RIGHT) artPower = std::min(1.0f, artPower + 0.03f);
                else if (vk == 'A' || vk == VK_LEFT)  artPower = std::max(0.25f, artPower - 0.03f);
                else if (vk == VK_SPACE || vk == VK_RETURN) triggerFireArtillery(audio);
                break;
            }
            case ArcadeGameId::AnvilForge: {
                if (vk == VK_SPACE || vk == VK_RETURN) triggerStrikeAnvil(audio);
                break;
            }
            case ArcadeGameId::DuelReflex: {
                if (vk == VK_SPACE || vk == VK_RETURN) triggerDuelAction(audio);
                break;
            }
            case ArcadeGameId::WallRunner: {
                if ((vk == VK_SPACE || vk == 'W' || vk == VK_UP) && runJumpsLeft > 0) {
                    runVy = 1.02f;
                    if (runJumpsLeft == 1) runFlipAnim = 1.0f;
                    runJumpsLeft--;
                    spawnBurst(0.18f, 0.78f - runY * 0.7f, Color4(0.45f, 0.90f, 1.0f), 8, 0.24f, true);
                    if (audio) audio->playUiClick();
                }
                break;
            }
            default: break;
        }
    }

    void drawRichArenaBackdrop(float ax, float ay, float aw, float ah, const MinigameMeta& meta) const {
        Color4 topC(meta.accent.r * 0.12f + 0.03f, meta.accent.g * 0.12f + 0.04f, meta.accent.b * 0.12f + 0.06f, 0.98f);
        Color4 botC(0.03f, 0.04f, 0.07f, 0.98f);
        MinigameArt::drawGradientRect(ax, ay, aw, ah, topC, botC);

        // Ambient drifting bokeh / ember motes inside every game backdrop
        for (int k = 0; k < 14; ++k) {
            float sx = ax + std::fmod((float)k * 97.3f + animTime * (6.0f + (k % 3) * 3.0f), aw - 20.0f) + 10.0f;
            float sy = ay + std::fmod((float)k * 73.1f + std::sin(animTime + k) * 14.0f + ah, ah - 20.0f) + 10.0f;
            MinigameArt::drawCircle(sx, sy, 2.0f + (k % 3), Color4(meta.accent.r, meta.accent.g, meta.accent.b, 0.12f));
        }

        // Double beveled gold/accent arena frame
        UIRenderer::drawRect(ax, ay, aw, ah, Color4(0, 0, 0, 0), true, meta.accent);
        UIRenderer::drawRect(ax + 4.0f, ay + 4.0f, aw - 8.0f, ah - 8.0f, Color4(0, 0, 0, 0), true,
                             Color4(meta.accent.r, meta.accent.g, meta.accent.b, 0.30f));
    }

    void renderVfx(float ax, float ay, float aw, float ah) const {
        for (const auto& p : particles) {
            float alpha = std::clamp(p.life / std::max(0.01f, p.maxLife), 0.0f, 1.0f);
            MinigameArt::drawCircle(ax + p.nx * aw, ay + p.ny * ah, p.size * (0.5f + 0.5f * alpha),
                                    Color4(p.col.r, p.col.g, p.col.b, p.col.a * alpha), 12);
        }
        for (const auto& pp : popups) {
            float alpha = std::clamp(pp.life / std::max(0.01f, pp.maxLife), 0.0f, 1.0f);
            UIRenderer::drawStringCentered(pp.text, ax + pp.nx * aw, ay + pp.ny * ah, 12.2f,
                                           Color4(pp.col.r, pp.col.g, pp.col.b, alpha));
        }
        if (flashTimer > 0.0f) {
            UIRenderer::drawRect(ax, ay, aw, ah, Color4(flashCol.r, flashCol.g, flashCol.b, flashCol.a * std::min(1.0f, flashTimer * 3.5f)));
        }
    }

    void render(int screenW, int screenH) {
        Renderer3D::setup2DProjection(screenW, screenH);
        const MinigameMeta& meta = getMinigameMeta((int)activeGame);

        MinigameArt::drawGradientRect(0, 0, (float)screenW, (float)screenH, Color4(0.05f, 0.07f, 0.11f), Color4(0.02f, 0.03f, 0.06f));
        UIRenderer::drawRect(0, 0, (float)screenW, 64.0f, Color4(0.08f, 0.11f, 0.16f, 0.98f), true, Color4(meta.accent.r, meta.accent.g, meta.accent.b, 0.85f));

        // Top Bar
        UIRenderer::drawRect(28, 14, 190, 38, Color4(0.25f, 0.12f, 0.14f, 0.95f), true, Color4(0.90f, 0.38f, 0.38f));
        UIRenderer::drawStringCentered("< MINIGAMES HUB", 123.0f, 25.0f, 11.2f, Color4(1.0f, 0.88f, 0.88f));

        drawMinigameAvatar((int)activeGame, 232.0f, 8.0f, 48.0f, 48.0f, animTime);
        UIRenderer::drawString(meta.name, 292.0f, 14.0f, 15.0f, meta.accent);
        UIRenderer::drawString(meta.controlsHint, 292.0f, 38.0f, 9.6f, Color4(0.75f, 0.86f, 0.95f));

        UIRenderer::drawRect((float)screenW - 350.0f, 14, 130, 38, Color4(0.16f, 0.42f, 0.28f, 0.95f), true, Color4(0.4f, 1.0f, 0.55f));
        UIRenderer::drawStringCentered("RESTART [R]", (float)screenW - 285.0f, 25.0f, 10.6f, Color4(1, 1, 1));

        int hiBest = std::max(score, bestScores[(int)activeGame]);
        UIRenderer::drawRect((float)screenW - 208.0f, 14, 180, 38, Color4(0.12f, 0.16f, 0.22f), true, Color4(1.0f, 0.85f, 0.25f));
        UIRenderer::drawStringCentered("BEST: " + formatCurrency(hiBest), (float)screenW - 118.0f, 25.0f, 11.0f, Color4(1.0f, 0.90f, 0.30f));

        float sx = (shakeTimer > 0.0f) ? (std::sin(animTime * 68.0f) * shakeMag * std::min(1.0f, shakeTimer * 5.0f)) : 0.0f;
        float sy = (shakeTimer > 0.0f) ? (std::cos(animTime * 59.0f) * shakeMag * std::min(1.0f, shakeTimer * 5.0f)) : 0.0f;

        viewArenaW = std::min(1040.0f, (float)screenW - 100.0f);
        viewArenaH = std::max(360.0f, (float)screenH - 160.0f);
        viewArenaX = ((float)screenW - viewArenaW) * 0.5f + sx;
        viewArenaY = 78.0f + sy;

        drawRichArenaBackdrop(viewArenaX, viewArenaY, viewArenaW, viewArenaH, meta);
        renderActiveArena();
        renderVfx(viewArenaX, viewArenaY, viewArenaW, viewArenaH);

        // Bottom HUD Bar
        float footY = 78.0f + viewArenaH + 12.0f;
        UIRenderer::drawRect(viewArenaX - sx, footY, viewArenaW, 46.0f, Color4(0.08f, 0.11f, 0.16f, 0.96f), true, Color4(0.35f, 0.55f, 0.72f));
        UIRenderer::drawString("SCORE: " + std::to_string(score) + "   |   BEST: " + std::to_string(bestScores[(int)activeGame]),
                               viewArenaX - sx + 16.0f, footY + 14.0f, 11.4f, Color4(0.98f, 0.88f, 0.34f));
        UIRenderer::drawString(statusMsg, viewArenaX - sx + 290.0f, footY + 15.0f, 10.6f, Color4(0.75f, 0.95f, 1.0f));

        if (isGameOver || isWon) {
            float cx = (float)screenW * 0.5f, cy = (float)screenH * 0.5f;
            UIRenderer::drawRect(cx - 260, cy - 110, 520, 224, Color4(0.05f, 0.07f, 0.11f, 0.97f), true, Color4(1.0f, 0.35f, 0.35f));
            UIRenderer::drawStringCentered("GAME OVER", cx, cy - 84.0f, 20.0f, Color4(1.0f, 0.45f, 0.45f));
            UIRenderer::drawStringCentered("Final Score: " + std::to_string(score) + "  |  Best: " + std::to_string(bestScores[(int)activeGame]),
                                           cx, cy - 38.0f, 13.0f, Color4(0.98f, 0.90f, 0.40f));
            UIRenderer::drawStringCentered(statusMsg, cx, cy - 4.0f, 10.6f, Color4(0.86f, 0.92f, 0.96f));

            UIRenderer::drawRect(cx - 220, cy + 52, 205, 44, Color4(0.16f, 0.54f, 0.28f), true, Color4(0.45f, 1.0f, 0.58f));
            UIRenderer::drawStringCentered("PLAY AGAIN", cx - 117.5f, cy + 65.0f, 12.2f, Color4(1, 1, 1));
            UIRenderer::drawRect(cx + 15, cy + 52, 205, 44, Color4(0.24f, 0.28f, 0.38f), true, Color4(0.75f, 0.85f, 1.0f));
            UIRenderer::drawStringCentered("BACK TO HUB", cx + 117.5f, cy + 65.0f, 12.2f, Color4(1, 1, 1));
        }
    }

    void renderActiveArena() {
        float ax = viewArenaX, ay = viewArenaY, aw = viewArenaW, ah = viewArenaH;
        switch (activeGame) {
            case ArcadeGameId::SiegeSerpent: {
                float cell = std::min((aw - 40.0f) / (float)SERP_W, (ah - 30.0f) / (float)SERP_H);
                float gx = ax + (aw - cell * SERP_W) * 0.5f;
                float gy = ay + (ah - cell * SERP_H) * 0.5f;
                UIRenderer::drawRect(gx - 4.0f, gy - 4.0f, cell * SERP_W + 8.0f, cell * SERP_H + 8.0f, Color4(0.03f, 0.06f, 0.04f), true, Color4(0.30f, 0.85f, 0.48f, 0.7f));
                for (int r = 0; r < SERP_H; ++r) {
                    for (int c = 0; c < SERP_W; ++c) {
                        Color4 tc = ((r + c) & 1) ? Color4(0.09f, 0.16f, 0.11f) : Color4(0.06f, 0.12f, 0.08f);
                        UIRenderer::drawRect(gx + c * cell, gy + r * cell, cell - 1.0f, cell - 1.0f, tc);
                    }
                }
                // Pulsing Ruby Apple
                float fx = gx + (serpFood.x + 0.5f) * cell, fy = gy + (serpFood.y + 0.5f) * cell;
                float fPulse = 1.0f + 0.14f * std::sin(animTime * 6.5f);
                MinigameArt::drawRing(fx, fy, cell * 0.46f * fPulse, 1.6f, Color4(1.0f, 0.45f, 0.52f, 0.55f));
                MinigameArt::drawDiamond(fx, fy, cell * 0.36f * fPulse, Color4(0.98f, 0.22f, 0.34f));

                // Smoothly interpolated dragon serpent segments
                float t = std::clamp(serpStepTimer / std::max(0.01f, serpStepInterval), 0.0f, 1.0f);
                for (int i = (int)serpBody.size() - 1; i >= 0; --i) {
                    float px = (i < (int)serpPrevBody.size()) ? (float)serpPrevBody[i].x : (float)serpBody[i].x;
                    float py = (i < (int)serpPrevBody.size()) ? (float)serpPrevBody[i].y : (float)serpBody[i].y;
                    float ix = px + ((float)serpBody[i].x - px) * t;
                    float iy = py + ((float)serpBody[i].y - py) * t;
                    float cx = gx + (ix + 0.5f) * cell, cy = gy + (iy + 0.5f) * cell;
                    float rad = (i == 0) ? (cell * 0.46f) : (cell * (0.42f - std::min(0.16f, (float)i * 0.012f)));
                    Color4 sc = (i == 0) ? Color4(0.46f, 1.0f, 0.62f) : Color4(0.18f, 0.78f - std::min(0.32f, (float)i * 0.02f), 0.38f);
                    MinigameArt::drawCircle(cx, cy, rad, sc);
                    if (i == 0) {
                        MinigameArt::drawCircle(cx + serpDx * rad * 0.25f - serpDy * rad * 0.35f, cy + serpDy * rad * 0.25f + serpDx * rad * 0.35f, rad * 0.16f, Color4(1, 1, 1));
                        MinigameArt::drawCircle(cx + serpDx * rad * 0.25f + serpDy * rad * 0.35f, cy + serpDy * rad * 0.25f - serpDx * rad * 0.35f, rad * 0.16f, Color4(1, 1, 1));
                        if (std::sin(animTime * 12.0f) > 0.0f) {
                            MinigameArt::drawLine(cx + serpDx * rad, cy + serpDy * rad, cx + serpDx * (rad + 10.0f), cy + serpDy * (rad + 10.0f), 2.0f, Color4(1.0f, 0.24f, 0.28f));
                        }
                    }
                }
                break;
            }
            case ArcadeGameId::WallBreaker: {
                Color4 rCols[5] = { Color4(0.96f, 0.30f, 0.26f), Color4(0.98f, 0.62f, 0.22f), Color4(0.96f, 0.86f, 0.24f), Color4(0.28f, 0.88f, 0.44f), Color4(0.32f, 0.76f, 0.98f) };
                for (int r = 0; r < 5; ++r) {
                    for (int c = 0; c < 10; ++c) {
                        if (brkBricks[r][c] <= 0) continue;
                        float bx = ax + (0.04f + c * 0.092f) * aw, by = ay + (0.08f + r * 0.068f) * ah;
                        float bw = 0.086f * aw, bh = 0.056f * ah;
                        MinigameArt::drawGradientRect(bx, by, bw, bh, rCols[r], Color4(rCols[r].r * 0.62f, rCols[r].g * 0.62f, rCols[r].b * 0.62f));
                        UIRenderer::drawRect(bx, by, bw, bh, Color4(0, 0, 0, 0), true, brkBricks[r][c] > 1 ? Color4(0.92f, 0.95f, 1.0f) : Color4(1, 1, 1, 0.45f));
                    }
                }
                // Fireball motion trail
                for (size_t t = 0; t < brkTrail.size(); ++t) {
                    float a = (float)(t + 1) / (float)(brkTrail.size() + 1);
                    MinigameArt::drawCircle(ax + brkTrail[t].first * aw, ay + brkTrail[t].second * ah, 8.0f * a, Color4(1.0f, 0.65f, 0.18f, 0.38f * a));
                }
                float px = ax + (brkPaddleX - 0.10f) * aw, py = ay + 0.89f * ah, pw = 0.20f * aw;
                MinigameArt::drawGradientRect(px, py, pw, 16.0f, Color4(0.44f, 0.90f, 1.0f), Color4(0.16f, 0.48f, 0.76f));
                UIRenderer::drawRect(px, py, pw, 16.0f, Color4(0, 0, 0, 0), true, Color4(1, 1, 1));
                MinigameArt::drawCircle(ax + brkBallX * aw, ay + brkBallY * ah, 10.5f, Color4(1.0f, 0.90f, 0.30f));
                UIRenderer::drawString("STAGE #" + std::to_string(brkStage) + "  |  LIVES: " + std::to_string(brkLives),
                                       ax + 16.0f, ay + 12.0f, 11.4f, Color4(1, 0.75f, 0.75f));
                break;
            }
            case ArcadeGameId::GoblinWhack: {
                UIRenderer::drawStringCentered("LIVES: " + std::to_string(whackLives) + "/3 (ENDLESS)",
                                               ax + aw * 0.5f, ay + 10.0f, 14.5f, whackLives <= 1 ? Color4(1.0f, 0.40f, 0.40f) : Color4(1.0f, 0.88f, 0.30f));
                float gridSz = std::min(aw * 0.58f, ah * 0.86f);
                float gx = ax + (aw - gridSz) * 0.5f, gy = ay + (ah - gridSz) * 0.5f;
                float cell = gridSz / 3.0f;
                for (int i = 0; i < 9; ++i) {
                    float cx = gx + (i % 3 + 0.5f) * cell, cy = gy + (i / 3 + 0.5f) * cell;
                    MinigameArt::drawCircle(cx, cy + 12.0f, cell * 0.36f, Color4(0.16f, 0.10f, 0.06f));
                    MinigameArt::drawRing(cx, cy + 12.0f, cell * 0.36f, 2.2f, Color4(0.55f, 0.38f, 0.22f));
                    float pop = whackPopAnim[i];
                    if (pop > 0.04f && whackType[i] > 0) {
                        float headY = cy + 20.0f - pop * 34.0f;
                        float rH = cell * 0.23f * pop;
                        if (whackType[i] == 3) {
                            MinigameArt::drawCircle(cx, headY, rH, Color4(0.32f, 0.72f, 1.0f));
                            UIRenderer::drawRect(cx - rH * 0.5f, headY - rH * 0.2f, rH, rH * 0.25f, Color4(0.95f, 0.98f, 1.0f));
                            UIRenderer::drawStringCentered("ALLY!", cx, cy + 22.0f, 9.0f, Color4(0.55f, 0.88f, 1.0f));
                        } else {
                            Color4 gc = (whackType[i] == 2) ? Color4(1.0f, 0.84f, 0.22f) : Color4(0.32f, 0.86f, 0.28f);
                            MinigameArt::drawTri(cx - rH * 1.1f, headY - rH * 0.1f, cx - rH * 0.4f, headY - rH * 0.5f, cx - rH * 0.6f, headY + rH * 0.3f, gc);
                            MinigameArt::drawTri(cx + rH * 1.1f, headY - rH * 0.1f, cx + rH * 0.4f, headY - rH * 0.5f, cx + rH * 0.6f, headY + rH * 0.3f, gc);
                            MinigameArt::drawCircle(cx, headY, rH, gc);
                            MinigameArt::drawCircle(cx - rH * 0.34f, headY - rH * 0.12f, rH * 0.18f, Color4(1.0f, 0.94f, 0.3f));
                            MinigameArt::drawCircle(cx + rH * 0.34f, headY - rH * 0.12f, rH * 0.18f, Color4(1.0f, 0.94f, 0.3f));
                            UIRenderer::drawStringCentered(whackType[i] == 2 ? "GOLD 3X" : "WHACK!", cx, cy + 22.0f, 9.0f, gc);
                        }
                    }
                }
                if (whackHammerTimer > 0.0f) {
                    float hx = ax + whackHammerNx * aw, hy = ay + whackHammerNy * ah;
                    float swing = -0.9f + (1.0f - whackHammerTimer) * 1.3f;
                    MinigameArt::drawRotatedRect(hx + 16.0f, hy - 18.0f, 10.0f, 44.0f, swing, Color4(0.66f, 0.44f, 0.20f));
                    MinigameArt::drawRotatedRect(hx, hy - 22.0f, 36.0f, 20.0f, swing, Color4(0.75f, 0.78f, 0.85f));
                }
                break;
            }
            case ArcadeGameId::CrownMerge: {
                float gridSz = std::min(aw * 0.62f, ah * 0.86f);
                float gx = ax + (aw - gridSz) * 0.5f, gy = ay + (ah - gridSz) * 0.5f;
                float cell = gridSz / 4.0f;
                UIRenderer::drawRect(gx - 6.0f, gy - 6.0f, gridSz + 12.0f, gridSz + 12.0f, Color4(0.08f, 0.09f, 0.14f), true, Color4(0.95f, 0.78f, 0.28f));

                // 1. Always render 16 recessed dark cell slots underneath
                for (int r = 0; r < 4; ++r) {
                    for (int c = 0; c < 4; ++c) {
                        float es = cell - 8.0f;
                        float ecx = gx + (c + 0.5f) * cell, ecy = gy + (r + 0.5f) * cell;
                        UIRenderer::drawRect(ecx - es * 0.5f, ecy - es * 0.5f, es, es, Color4(0.13f, 0.14f, 0.19f), true, Color4(0.32f, 0.34f, 0.42f, 0.40f));
                    }
                }

                auto drawMergeTile = [&](float gridR, float gridC, int v, float scaleMul) {
                    float s = (cell - 8.0f) * scaleMul;
                    float cx = gx + (gridC + 0.5f) * cell, cy = gy + (gridR + 0.5f) * cell;
                    float lvl = (float)std::log2((float)std::max(2, v));
                    Color4 bgTop(std::min(1.0f, 0.32f + lvl * 0.09f), std::max(0.28f, 0.90f - lvl * 0.06f), 0.32f);
                    Color4 bgBot(bgTop.r * 0.72f, bgTop.g * 0.72f, bgTop.b * 0.72f);
                    MinigameArt::drawGradientRect(cx - s * 0.5f, cy - s * 0.5f, s, s, bgTop, bgBot);
                    UIRenderer::drawRect(cx - s * 0.5f, cy - s * 0.5f, s, s, Color4(0, 0, 0, 0), true,
                                         v >= 64 ? Color4(1.0f, 0.92f, 0.35f) : Color4(0.95f, 0.80f, 0.35f, 0.65f));
                    UIRenderer::drawStringCentered(std::to_string(v), cx, cy - 8.0f * scaleMul, 15.0f * scaleMul, Color4(1, 1, 1));
                };

                // 2. Smooth 60fps interpolated sliding tiles during slide transition, otherwise settled board + spawn pop
                if (mergeSlideProgress < 1.0f && !mergeSlideAnims.empty()) {
                    float u = mergeSlideProgress;
                    float ease = 1.0f - (1.0f - u) * (1.0f - u) * (1.0f - u);
                    for (const auto& a : mergeSlideAnims) {
                        float curR = a.fromR + (a.toR - a.fromR) * ease;
                        float curC = a.fromC + (a.toC - a.fromC) * ease;
                        drawMergeTile(curR, curC, a.val, 1.0f);
                    }
                } else {
                    for (int r = 0; r < 4; ++r) {
                        for (int c = 0; c < 4; ++c) {
                            int v = mergeGrid[r][c];
                            if (v <= 0) continue;
                            float sc = (r == mergeSpawnR && c == mergeSpawnC && mergeSpawnAnim < 1.0f)
                                ? (0.20f + 0.80f * mergeSpawnAnim)
                                : mergePopAnim[r][c];
                            drawMergeTile((float)r, (float)c, v, sc);
                        }
                    }
                }
                break;
            }
            case ArcadeGameId::RelicMemory: {
                UIRenderer::drawString("BOARD #" + std::to_string(memRound) + "  |  HEARTS: " + std::to_string(memLives) + "/6",
                                       ax + 18.0f, ay + 14.0f, 11.4f, memLives <= 2 ? Color4(1.0f, 0.40f, 0.40f) : Color4(0.65f, 0.92f, 1.0f));
                float gridSz = std::min(aw * 0.58f, ah * 0.88f);
                float gx = ax + (aw - gridSz) * 0.5f, gy = viewArenaY + (ah - gridSz) * 0.5f;
                float cell = gridSz / 4.0f;
                for (int i = 0; i < 16; ++i) {
                    int r = i / 4, c = i % 4;
                    float f = memFlipAnim[i];
                    float spinW = std::max(0.12f, std::abs(std::cos(f * 3.1415926f)));
                    bool showFront = (f >= 0.5f);
                    float fullS = cell - 10.0f;
                    float curW = fullS * spinW;
                    float cx = gx + (c + 0.5f) * cell, cy = gy + (r + 0.5f) * cell;
                    Color4 bg = memMatched[i] ? Color4(0.16f, 0.42f, 0.24f) : (showFront ? Color4(0.95f, 0.91f, 0.78f) : Color4(0.18f, 0.24f, 0.44f));
                    UIRenderer::drawRect(cx - curW * 0.5f, cy - fullS * 0.5f, curW, fullS, bg, true, memMatched[i] ? Color4(0.42f, 1.0f, 0.58f) : Color4(0.96f, 0.82f, 0.32f));
                    if (showFront && spinW > 0.35f) {
                        MinigameArt::drawRelicIcon(memValues[i], cx, cy, fullS * 0.30f);
                    } else if (!showFront && spinW > 0.35f) {
                        MinigameArt::drawDiamond(cx, cy, fullS * 0.22f * spinW, Color4(0.45f, 0.65f, 1.0f, 0.65f));
                    }
                }
                break;
            }
            case ArcadeGameId::RuneEcho: {
                Color4 baseCols[4] = { Color4(0.75f, 0.18f, 0.22f), Color4(0.18f, 0.68f, 0.30f), Color4(0.18f, 0.46f, 0.82f), Color4(0.78f, 0.60f, 0.14f) };
                float gridSz = std::min(aw * 0.52f, ah * 0.82f);
                float gx = ax + (aw - gridSz) * 0.5f, gy = ay + (ah - gridSz) * 0.5f;
                float half = gridSz * 0.5f;
                for (int i = 0; i < 4; ++i) {
                    float gl = echoGlow[i];
                    Color4 c(std::min(1.0f, baseCols[i].r + gl * 0.45f), std::min(1.0f, baseCols[i].g + gl * 0.45f), std::min(1.0f, baseCols[i].b + gl * 0.45f));
                    float tx = gx + (i % 2) * half + 8.0f, ty = gy + (i / 2) * half + 8.0f, sz = half - 16.0f;
                    UIRenderer::drawRect(tx, ty, sz, sz, c, true, gl > 0.3f ? Color4(1, 1, 1) : Color4(1, 1, 1, 0.55f));
                    if (echoRing[i] > 0.0f) {
                        MinigameArt::drawRing(tx + sz * 0.5f, ty + sz * 0.5f, sz * (0.25f + echoRing[i] * 0.45f), 2.5f, Color4(1.0f, 0.96f, 0.65f, 1.0f - echoRing[i]));
                    }
                    UIRenderer::drawStringCentered("RUNE " + std::to_string(i + 1), tx + sz * 0.5f, ty + sz * 0.45f, 14.0f, gl > 0.5f ? Color4(0.1f, 0.1f, 0.1f) : Color4(1, 1, 1));
                }
                UIRenderer::drawString("SEQUENCE: " + std::to_string((int)echoSeq.size()) + " (ENDLESS)", ax + 18.0f, ay + 16.0f, 11.4f, Color4(0.85f, 0.72f, 1.0f));
                break;
            }
            case ArcadeGameId::GriffinGlide: {
                // Parallax distant castle silhouettes
                for (int k = 0; k < 6; ++k) {
                    float px = ax + std::fmod(k * 200.0f - glSkyScroll * 180.0f + aw * 2.0f, aw - 40.0f);
                    UIRenderer::drawRect(px, ay + ah - 70.0f, 68.0f, 66.0f, Color4(0.08f, 0.14f, 0.22f, 0.55f));
                }
                for (const auto& p : glPillars) {
                    float px = ax + p.x * aw - 22.0f;
                    float topH = std::max(10.0f, (p.gapY - 0.15f) * ah);
                    float botY = ay + (p.gapY + 0.15f) * ah;
                    MinigameArt::drawGradientRect(px, ay + 4.0f, 44.0f, topH, Color4(0.22f, 0.56f, 0.34f), Color4(0.32f, 0.74f, 0.44f));
                    UIRenderer::drawRect(px - 4.0f, ay + topH - 10.0f, 52.0f, 14.0f, Color4(0.42f, 0.84f, 0.54f), true, Color4(0.8f, 1.0f, 0.85f));
                    MinigameArt::drawGradientRect(px, botY, 44.0f, std::max(10.0f, (ay + ah - 4.0f) - botY), Color4(0.32f, 0.74f, 0.44f), Color4(0.22f, 0.56f, 0.34f));
                    UIRenderer::drawRect(px - 4.0f, botY, 52.0f, 14.0f, Color4(0.42f, 0.84f, 0.54f), true, Color4(0.8f, 1.0f, 0.85f));
                }
                float gx = ax + 0.24f * aw, gy = ay + glY * ah;
                float wingOff = std::sin(animTime * 12.0f) * 8.0f - glFlapAnim * 16.0f;
                MinigameArt::drawCircle(gx, gy, 18.0f, Color4(1.0f, 0.82f, 0.24f));
                MinigameArt::drawTri(gx - 26.0f, gy + wingOff, gx, gy, gx - 10.0f, gy + 14.0f, Color4(1.0f, 0.94f, 0.62f));
                MinigameArt::drawTri(gx + 14.0f, gy - 4.0f, gx + 28.0f, gy + 2.0f, gx + 14.0f, gy + 8.0f, Color4(1.0f, 0.52f, 0.16f));
                break;
            }
            case ArcadeGameId::SiegeArtillery: {
                MinigameArt::drawGradientRect(ax + 8, ay + 0.84f * ah, aw - 16, 0.14f * ah, Color4(0.18f, 0.34f, 0.16f), Color4(0.10f, 0.20f, 0.10f));
                UIRenderer::drawString("ANGLE: " + std::to_string((int)artAngleDeg) + " deg  |  POWER: " + std::to_string((int)(artPower * 100)) +
                                       "%  |  WIND: " + std::to_string((int)(artWind * 100)) + "  |  SHOTS: " + std::to_string(artShotsLeft),
                                       ax + 20.0f, ay + 16.0f, 11.2f, Color4(1.0f, 0.90f, 0.38f));

                // Live parabolic aim preview dots when ready to fire
                float rad = artAngleDeg * 3.1415926f / 180.0f;
                float spd = 0.55f + artPower * 0.80f;
                if (!artFlying) {
                    float simVx = std::cos(rad) * spd, simVy = -std::sin(rad) * spd;
                    float sx = 0.10f, sy = 0.78f;
                    for (int dot = 0; dot < 12; ++dot) {
                        float stepDt = 0.045f;
                        simVx += artWind * stepDt; simVy += 0.92f * stepDt;
                        sx += simVx * stepDt; sy += simVy * stepDt;
                        if (sy <= 0.84f && (dot % 2 == 0)) {
                            MinigameArt::drawCircle(ax + sx * aw, ay + sy * ah, 3.2f, Color4(1.0f, 0.92f, 0.45f, 0.55f - dot * 0.03f));
                        }
                    }
                }
                float catX = ax + 0.10f * aw, catY = ay + 0.80f * ah;
                float armAng = rad + artArmAnim * 0.75f;
                MinigameArt::drawLine(catX, catY, catX + std::cos(armAng) * 52.0f, catY - std::sin(armAng) * 52.0f, 4.5f, Color4(0.85f, 0.58f, 0.25f));
                MinigameArt::drawCircle(catX, catY, 17.0f, Color4(0.52f, 0.30f, 0.14f));
                // Castle bastion target + animated waving flag
                float tx = ax + artTargetX * aw, ty = ay + artTargetY * ah;
                UIRenderer::drawRect(tx - 24.0f, ty - 18.0f, 48.0f, 38.0f, Color4(0.38f, 0.42f, 0.48f), true, Color4(0.96f, 0.34f, 0.34f));
                MinigameArt::drawTri(tx, ty - 42.0f, tx + 22.0f + std::sin(animTime * 7.0f) * 5.0f, ty - 34.0f, tx, ty - 24.0f, Color4(0.98f, 0.26f, 0.28f));
                MinigameArt::drawCircle(tx, ty, 14.0f, Color4(0.95f, 0.22f, 0.24f));
                MinigameArt::drawRing(tx, ty, 7.0f, 2.0f, Color4(1, 1, 1));
                if (artFlying) MinigameArt::drawCircle(ax + artProjX * aw, ay + artProjY * ah, 9.5f, Color4(0.95f, 0.88f, 0.36f));
                break;
            }
            case ArcadeGameId::AnvilForge: {
                UIRenderer::drawStringCentered("BLADE INTEGRITY: " + std::to_string(forgeLives) + "/3 (ENDLESS)",
                                               ax + aw * 0.5f, ay + 24.0f, 15.0f, forgeLives <= 1 ? Color4(1.0f, 0.38f, 0.38f) : Color4(1.0f, 0.88f, 0.32f));
                // Animated Smithy Forge Scene: Iron Anvil, Glowing Sword & Swinging Hammer
                float cx = ax + aw * 0.5f, anvilY = ay + ah * 0.44f;
                UIRenderer::drawRect(cx - 88.0f, anvilY, 176.0f, 26.0f, Color4(0.28f, 0.32f, 0.38f), true, Color4(0.75f, 0.82f, 0.90f));
                UIRenderer::drawRect(cx - 50.0f, anvilY + 26.0f, 100.0f, 28.0f, Color4(0.20f, 0.22f, 0.28f));
                float heatGlow = 0.65f + 0.35f * std::sin(animTime * 8.0f);
                UIRenderer::drawRect(cx - 72.0f, anvilY - 12.0f, 144.0f, 10.0f, Color4(1.0f, 0.45f + 0.35f * heatGlow, 0.14f));
                float hamAngle = -0.85f + forgeHammerAnim * 0.95f;
                MinigameArt::drawRotatedRect(cx + 26.0f, anvilY - 46.0f + forgeHammerAnim * 24.0f, 10.0f, 54.0f, hamAngle, Color4(0.65f, 0.42f, 0.20f));
                MinigameArt::drawRotatedRect(cx + 8.0f, anvilY - 56.0f + forgeHammerAnim * 34.0f, 44.0f, 22.0f, hamAngle, Color4(0.78f, 0.82f, 0.90f));

                float barX = ax + aw * 0.12f, barY = ay + ah * 0.66f, barW = aw * 0.76f, barH = 44.0f;
                UIRenderer::drawRect(barX, barY, barW, barH, Color4(0.14f, 0.16f, 0.22f), true, Color4(0.75f, 0.82f, 0.90f));
                UIRenderer::drawRect(barX + forgeZoneStart * barW, barY + 2.0f, forgeZoneW * barW, barH - 4.0f, Color4(0.98f, 0.76f, 0.16f), true, Color4(1, 1, 1));
                float curX = barX + forgeCursor * barW;
                UIRenderer::drawRect(curX - 6.0f, barY - 10.0f, 12.0f, barH + 20.0f, Color4(0.35f, 0.95f, 1.0f), true, Color4(1, 1, 1));
                UIRenderer::drawStringCentered("PRESS [SPACE] OR CLICK IN GOLD!", ax + aw * 0.5f, barY + 60.0f, 12.0f, Color4(0.90f, 0.95f, 1.0f));
                break;
            }
            case ArcadeGameId::SapperSweep: {
                UIRenderer::drawString("BOARD #" + std::to_string(swBoard) + "  |  MINES: " + std::to_string(swMinesCount),
                                       ax + 18.0f, ay + 14.0f, 11.4f, Color4(1.0f, 0.72f, 0.48f));
                float boardSz = std::min(aw * 0.65f, ah * 0.88f);
                float bx = ax + (aw - boardSz) * 0.5f, by = ay + (ah - boardSz) * 0.5f;
                float cell = boardSz / (float)SWEEP_N;
                for (int r = 0; r < SWEEP_N; ++r) {
                    for (int c = 0; c < SWEEP_N; ++c) {
                        int i = r * SWEEP_N + c;
                        float popScale = swRevealed[i] ? std::clamp(0.45f + 0.55f * swRevealAnim[i], 0.45f, 1.0f) : 1.0f;
                        float fullS = cell - 4.0f, s = fullS * popScale;
                        float cx = bx + (c + 0.5f) * cell, cy = by + (r + 0.5f) * cell;
                        Color4 bg = swRevealed[i] ? (swMine[i] ? Color4(0.82f, 0.16f, 0.20f) : Color4(0.18f, 0.24f, 0.30f))
                                                  : Color4(0.28f, 0.34f, 0.44f);
                        UIRenderer::drawRect(cx - s * 0.5f, cy - s * 0.5f, s, s, bg, true, Color4(0.55f, 0.65f, 0.75f, 0.55f));
                        if (swRevealed[i]) {
                            if (swMine[i]) {
                                MinigameArt::drawCircle(cx, cy, s * 0.30f, Color4(0.10f, 0.10f, 0.14f));
                                MinigameArt::drawCircle(cx - 3.0f, cy - 3.0f, s * 0.10f, Color4(1.0f, 0.32f, 0.32f));
                            } else if (swAdj[i] > 0) {
                                UIRenderer::drawStringCentered(std::to_string((int)swAdj[i]), cx, cy - 8.0f, 13.0f, Color4(0.55f, 0.96f, 1.0f));
                            }
                        } else if (swFlagged[i]) {
                            float wave = std::sin(animTime * 6.0f + i) * 3.0f;
                            MinigameArt::drawLine(cx - 4.0f, cy - s * 0.3f, cx - 4.0f, cy + s * 0.3f, 2.0f, Color4(0.9f, 0.9f, 0.9f));
                            MinigameArt::drawTri(cx - 4.0f, cy - s * 0.3f, cx + s * 0.3f + wave, cy - s * 0.12f, cx - 4.0f, cy + 4.0f, Color4(0.98f, 0.24f, 0.28f));
                        }
                    }
                }
                break;
            }
            case ArcadeGameId::ArcherVolley: {
                UIRenderer::drawStringCentered("LIVES: " + std::to_string(volleyLives) + "/5 (ENDLESS)",
                                               ax + aw * 0.5f, ay + 12.0f, 14.5f, volleyLives <= 2 ? Color4(1.0f, 0.38f, 0.38f) : Color4(1.0f, 0.88f, 0.32f));
                for (const auto& b : volleyTargets) {
                    if (!b.alive) continue;
                    Color4 bc = (b.kind == 2) ? Color4(1.0f, 0.86f, 0.22f) : (b.kind == 1 ? Color4(0.32f, 0.80f, 1.0f) : Color4(0.95f, 0.26f, 0.32f));
                    float cx = ax + b.x * aw, cy = ay + b.y * ah, rr = b.rad * ah;
                    MinigameArt::drawCircle(cx, cy, rr, bc);
                    MinigameArt::drawCircle(cx - rr * 0.30f, cy - rr * 0.30f, rr * 0.26f, Color4(1, 1, 1, 0.35f));
                    MinigameArt::drawRing(cx, cy, rr, 1.5f, Color4(1, 1, 1, 0.7f));
                    MinigameArt::drawLine(cx, cy + rr, cx + std::sin(animTime * 6.0f + b.phase) * 4.0f, cy + rr + 16.0f, 1.4f, Color4(0.8f, 0.8f, 0.85f));
                }
                for (const auto& st : arrowStreaks) {
                    float alpha = std::clamp(st.life / std::max(0.01f, st.maxLife), 0.0f, 1.0f);
                    MinigameArt::drawLine(ax + st.sx * aw, ay + st.sy * ah, ax + st.ex * aw, ay + st.ey * ah, 2.5f, Color4(1.0f, 0.94f, 0.60f, alpha));
                }
                // Live cursor crosshair & bow at bottom center
                float rx = ax + mouseNx * aw, ry = ay + mouseNy * ah;
                MinigameArt::drawRing(rx, ry, 14.0f, 1.6f, Color4(1.0f, 0.92f, 0.36f, 0.85f));
                MinigameArt::drawLine(ax + 0.50f * aw, ay + 0.94f * ah, rx, ry, 1.0f, Color4(1, 1, 1, 0.14f));
                break;
            }
            case ArcadeGameId::GemAlchemy: {
                UIRenderer::drawString("MOVES: " + std::to_string(gemMovesLeft) + "   |   NEXT +10 AT: " + std::to_string(gemNextMilestone) + " PTS",
                                       ax + 18.0f, ay + 14.0f, 10.8f, Color4(0.45f, 1.0f, 0.62f));
                Color4 gCols[5] = { Color4(0.95f, 0.24f, 0.34f), Color4(0.24f, 0.84f, 1.0f), Color4(0.28f, 0.94f, 0.48f), Color4(0.98f, 0.82f, 0.22f), Color4(0.78f, 0.38f, 1.0f) };
                float boardSz = std::min(aw * 0.60f, ah * 0.88f);
                float bx = ax + (aw - boardSz) * 0.5f, by = ay + (ah - boardSz) * 0.5f;
                float cell = boardSz / (float)GEM_N;
                for (int r = 0; r < GEM_N; ++r) {
                    for (int c = 0; c < GEM_N; ++c) {
                        bool sel = (r == gemSelR && c == gemSelC);
                        float tx = bx + c * cell + 3.0f, ty = by + r * cell + 3.0f, s = cell - 6.0f;
                        UIRenderer::drawRect(tx, ty, s, s, Color4(0.10f, 0.14f, 0.20f), true, sel ? Color4(1, 1, 1) : Color4(0.35f, 0.45f, 0.55f, 0.45f));
                        int g = std::clamp(gemGrid[r][c], 0, 4);
                        float gyOff = gemDropOff[r][c] * cell;
                        float gxC = tx + s * 0.5f, gyC = ty + s * 0.5f - gyOff;
                        MinigameArt::drawDiamond(gxC, gyC, s * 0.38f, gCols[g]);
                        MinigameArt::drawCircle(gxC - s * 0.10f, gyC - s * 0.12f, s * 0.08f, Color4(1, 1, 1, 0.60f));
                        if (sel) MinigameArt::drawRing(tx + s * 0.5f, ty + s * 0.5f, s * (0.42f + 0.04f * std::sin(animTime * 8.0f)), 2.5f, Color4(1, 1, 1));
                    }
                }
                break;
            }
            case ArcadeGameId::DuelReflex: {
                float cx = ax + aw * 0.5f, cy = ay + ah * 0.5f;
                Color4 boxC = (duelPhase == 1) ? Color4(0.14f, 0.68f, 0.28f) : Color4(0.38f, 0.12f, 0.16f);
                UIRenderer::drawRect(ax + aw * 0.16f, ay + ah * 0.18f, aw * 0.68f, ah * 0.62f, boxC, true, Color4(1, 1, 1));
                // Left & Right animated knight silhouettes
                float lunge = duelSlashAnim * 48.0f;
                UIRenderer::drawRect(ax + aw * 0.23f + lunge, cy + 18.0f, 34.0f, 54.0f, Color4(0.35f, 0.78f, 1.0f), true, Color4(1, 1, 1));
                UIRenderer::drawRect(ax + aw * 0.74f - lunge * 0.4f, cy + 18.0f, 34.0f, 54.0f, Color4(0.92f, 0.32f, 0.36f), true, Color4(1, 0.7f, 0.7f));
                if (duelSlashAnim > 0.0f) {
                    MinigameArt::drawLine(cx - 56.0f, cy + 40.0f, cx + 56.0f, cy - 32.0f, 5.0f, Color4(1.0f, 0.96f, 0.55f, duelSlashAnim));
                }
                std::string bigTxt = (duelPhase == 1) ? "STRIKE NOW!!" : (duelPhase == 2 ? "NICE STRIKE! PREPARE..." : "STEADY... WAIT FOR GREEN");
                UIRenderer::drawStringCentered(bigTxt, cx, ay + ah * 0.30f, 22.0f, Color4(1, 1, 1));
                UIRenderer::drawStringCentered("DUEL ROUND #" + std::to_string(duelRound) + " (ENDLESS)", cx, ay + ah * 0.42f, 13.0f, Color4(0.98f, 0.90f, 0.40f));
                break;
            }
            case ArcadeGameId::WallRunner: {
                float groundY = ay + ah * 0.80f;
                // Scrolling wall merlons in background
                for (int m = 0; m < 14; ++m) {
                    float mx = ax + std::fmod(m * 95.0f - runDist * 9.0f + aw * 3.0f, aw - 30.0f);
                    UIRenderer::drawRect(mx, groundY - 22.0f, 44.0f, 22.0f, Color4(0.14f, 0.18f, 0.24f, 0.65f));
                }
                UIRenderer::drawRect(ax + 12, groundY, aw - 24, ah * 0.18f, Color4(0.22f, 0.26f, 0.32f), true, Color4(0.6f, 0.7f, 0.8f));
                float px = ax + 0.18f * aw, plyY = groundY - 22.0f - runY * (ah * 0.72f);
                float rot = runFlipAnim * 6.2831853f;
                // Fluttering crimson cape & rotating knight on double jump
                float capeSway = std::sin(animTime * 16.0f) * 6.0f;
                MinigameArt::drawTri(px - 10.0f, plyY - 12.0f, px - 34.0f, plyY + capeSway, px - 10.0f, plyY + 14.0f, Color4(0.92f, 0.24f, 0.28f));
                MinigameArt::drawRotatedRect(px, plyY, 30.0f, 36.0f, rot, Color4(0.40f, 0.88f, 1.0f));
                for (const auto& o : runObs) {
                    float ox = ax + o.x * aw, oh = o.h * ah * 0.72f, ow = o.w * aw;
                    MinigameArt::drawTri(ox - ow * 0.5f, groundY, ox, groundY - oh, ox + ow * 0.5f, groundY, Color4(0.96f, 0.28f, 0.32f));
                }
                UIRenderer::drawString("DISTANCE: " + std::to_string((int)runDist) + "m (ENDLESS)", ax + 18.0f, ay + 16.0f, 12.0f, Color4(0.98f, 0.88f, 0.34f));
                break;
            }
            default: break;
        }
    }
};

} // namespace MedievalTD
