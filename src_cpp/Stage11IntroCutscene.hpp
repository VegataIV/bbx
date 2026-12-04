#pragma once

#include "Common.hpp"
#include "Renderer3D.hpp"
#include "Models.hpp"
#include "Audio.hpp"
#include "UI.hpp"
#include "GlbCharacterLoader.hpp"
#include "AvatarLoader.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace MedievalTD {

// ============================================================================
// CINEMATIC OPENING CUTSCENE: STAGE 1-1
// Pure Continuous Unsegmented Cinema Playback (C1 Hermite-Catmull Splines):
// Pure White Frame -> Counter-Scrolling Filmstrips -> Rapid Tree Growth
// -> Dropping Title "TREE OF TIME 001" -> Astral Warp to "TREE OF TIME 015"
// -> 3D Fantasy Realm (Magic, Witches, Dragons, Mythical & Shadow Entities, Undead)
// -> Lord Galahad's Western Citadel & Marching Vanguard
// ============================================================================
class Stage11IntroCutsceneView {
public:
    float timer = 0.0f;
    static constexpr float TOTAL_DURATION = 35.0f;
    static constexpr float ZONE0_END = 15.4f;
    static constexpr float ZONE1_END = 19.2f;
    static constexpr float ZONE2_END = 25.2f;

    bool finished = false;
    bool beatAudioPlayed[8]{};
    float smoothDt = 0.016f;
    float skipHintTimer = 3.5f;

    struct SmoothPoseState {
        bool initialized = false;
        float x = 0.0f, y = 0.0f, z = 0.0f;
        float rotY = 0.0f, lean = 0.0f;
        float headYaw = 0.0f, headPitch = 0.0f, headRoll = 0.0f;
        float shL = 8.0f, shR = 10.0f;
        float shRollL = -6.0f, shRollR = 6.0f;
        float elbL = 18.0f, elbR = 20.0f;
        float grip = 0.2f;
        void reset() { initialized = false; }
    };

    struct CamKey {
        float t;
        Vec3 eye;
        Vec3 tgt;
        float fov;
        float roll;
    };

    struct SubtitleCue {
        float startT;
        float endT;
        const char* speaker;
        const char* line1;
        const char* line2;
        bool goldSpeaker;
    };

    bool camInitialized = false;
    int activeCamZone = -1;
    Vec3 curCamEye{ 0.0f, 12.0f, 52.0f };
    Vec3 curCamTgt{ 0.0f, 8.0f, 0.0f };
    float curFov = 36.0f;
    float curCamRoll = 0.0f;
    float lastRenderGlobalT = -1.0f;
    SmoothPoseState galahadPoseState{};
    SmoothPoseState witchPoseState{};

    struct HistoricalReelItem {
        const char* relPath;
        const char* eraLabel;
        const char* frameCode;
    };

    static constexpr int HIST_PHOTO_COUNT = 5;
    static const HistoricalReelItem* getHistoricalItems() {
        static const HistoricalReelItem kItems[HIST_PHOTO_COUNT] = {
            { "assets/cutscene/heian_japan.jpg",    "HEIAN JAPAN",    "001A" },
            { "assets/cutscene/ancient_china.jpg",  "ANCIENT CHINA",  "002B" },
            { "assets/cutscene/ancient_greece.jpg", "ANCIENT GREECE", "003C" },
            { "assets/cutscene/mesopotamia.jpg",    "MESOPOTAMIA",    "004D" },
            { "assets/cutscene/ancient_egypt.jpg",  "ANCIENT EGYPT",  "005E" }
        };
        return kItems;
    }

    void start(SoundSynthesizer* audio = nullptr) {
        timer = 0.0f;
        finished = false;
        smoothDt = 0.016f;
        skipHintTimer = 3.5f;
        camInitialized = false;
        activeCamZone = -1;
        lastRenderGlobalT = -1.0f;
        galahadPoseState.reset();
        witchPoseState.reset();
        for (bool& b : beatAudioPlayed) b = false;

        // Prewarm all 6 cutscene JPEG textures on the first active GL context frame
        if (wglGetCurrentContext() != nullptr) {
            const HistoricalReelItem* items = getHistoricalItems();
            for (int i = 0; i < HIST_PHOTO_COUNT; ++i) {
                AvatarLoader::getOrLoadImageTexture(items[i].relPath);
            }
            AvatarLoader::getOrLoadImageTexture("assets/cutscene/world_015_panorama.jpg");
        }
        if (audio) {
            audio->playMagic();
        }
    }

    static int getZoneForTime(float t) {
        if (t >= ZONE2_END) return 3;
        if (t >= ZONE1_END) return 2;
        if (t >= ZONE0_END) return 1;
        return 0;
    }

    static void evaluateCameraForZone(int zone, float t, Vec3& outEye, Vec3& outTgt, float& outFov, float& outRoll) {
        if (zone == 0) {
            static const CamKey kKeys0[7] = {
                {  0.0f, {  0.0f,  9.0f, 44.0f }, {  0.0f,  5.5f, 0.0f }, 34.0f,  0.0f },
                {  2.2f, {  4.5f, 12.0f, 52.0f }, {  0.0f,  8.5f, 0.0f }, 36.5f,  0.4f },
                {  6.4f, { 15.0f, 20.5f, 68.0f }, {  0.0f, 15.0f, 0.0f }, 40.5f,  1.2f },
                { 10.6f, { 10.5f, 28.0f, 84.0f }, {  0.0f, 20.5f, 0.0f }, 43.0f,  0.7f },
                { 13.0f, {  0.0f, 24.5f, 94.0f }, {  0.0f, 16.5f, 0.0f }, 37.5f,  0.0f },
                { 14.3f, {  0.0f, 23.5f, 82.0f }, {  0.0f, 18.0f, 0.0f }, 39.0f,  0.0f },
                { 15.4f, {  0.0f, 26.0f, 42.0f }, {  0.0f, 23.0f, 0.0f }, 48.0f, -1.2f }
            };
            sampleCamSpline(kKeys0, 7, t, outEye, outTgt, outFov, outRoll);
        } else if (zone == 1) {
            static const CamKey kKeys1[5] = {
                { 15.4f, {  0.0f, 24.0f,  110.0f }, { 0.0f, 22.0f,  -40.0f }, 40.0f,  0.0f },
                { 16.4f, {  7.5f, 28.5f,  -75.0f }, { 0.0f, 22.5f, -220.0f }, 52.0f, -3.0f },
                { 17.4f, { -5.0f, 26.0f, -295.0f }, { 0.0f, 22.0f, -455.0f }, 60.0f, -4.2f },
                { 18.3f, {  4.0f, 24.0f, -505.0f }, { 0.0f, 21.5f, -660.0f }, 54.0f, -1.8f },
                { 19.2f, {  0.0f, 23.0f, -675.0f }, { 0.0f, 22.0f, -775.0f }, 43.0f,  0.0f }
            };
            sampleCamSpline(kKeys1, 5, t, outEye, outTgt, outFov, outRoll);
        } else if (zone == 2) {
            static const CamKey kKeys2[5] = {
                { 19.2f, { -42.0f, 44.0f, 118.0f }, { -12.0f, 18.0f,  0.0f }, 46.0f,  2.2f },
                { 20.8f, { -20.0f, 36.0f,  98.0f }, {  -5.0f, 16.0f, -2.0f }, 44.0f,  1.2f },
                { 22.3f, {   4.0f, 29.0f,  86.0f }, {   4.0f, 14.5f,  0.0f }, 41.5f, -0.4f },
                { 23.8f, {  22.0f, 24.5f,  76.0f }, {  11.0f, 13.0f,  0.0f }, 39.5f, -1.4f },
                { 25.2f, {  36.0f, 21.0f,  66.0f }, {  16.0f, 12.0f,  0.0f }, 38.0f, -1.8f }
            };
            sampleCamSpline(kKeys2, 5, t, outEye, outTgt, outFov, outRoll);
        } else {
            static const CamKey kKeys3[6] = {
                { 25.2f, { -125.0f, 96.0f, 188.0f }, { -195.0f, 24.0f, 10.0f }, 44.0f, -2.2f },
                { 27.4f, { -218.0f, 44.0f, 102.0f }, { -276.0f, 19.0f,  0.0f }, 36.5f, -0.5f },
                { 28.8f, { -266.0f, 17.5f, 38.0f }, { -298.0f, 16.0f, -4.0f }, 31.0f,  0.8f },
                { 31.2f, { -262.0f, 18.4f, 27.0f }, { -299.0f, 16.6f, -4.0f }, 28.5f, -0.7f },
                { 33.1f, { -244.0f, 26.5f, 58.0f }, { -230.0f, 14.0f,  0.0f }, 36.5f, -0.3f },
                { 35.0f, { -214.0f, 40.0f, 92.0f }, { -160.0f, 12.0f,  0.0f }, 44.0f,  0.0f }
            };
            sampleCamSpline(kKeys3, 6, t, outEye, outTgt, outFov, outRoll);
        }
    }

    void update(float dt, SoundSynthesizer* audio = nullptr) {
        if (finished) return;
        float clampedDt = std::clamp(dt, 0.001f, 0.05f);
        smoothDt = lerpF(smoothDt, clampedDt, 0.35f);
        timer += smoothDt;
        if (skipHintTimer > 0.0f) {
            skipHintTimer = std::max(0.0f, skipHintTimer - smoothDt);
        }

        if (timer >= 0.45f && !beatAudioPlayed[0]) {
            beatAudioPlayed[0] = true;
            if (audio) audio->playCard();
        }
        if (timer >= 2.25f && !beatAudioPlayed[1]) {
            beatAudioPlayed[1] = true;
            if (audio) audio->playMagic();
        }
        if (timer >= 11.40f && !beatAudioPlayed[2]) {
            beatAudioPlayed[2] = true;
            if (audio) audio->playExplosion();
        }
        if (timer >= 15.40f && !beatAudioPlayed[3]) {
            beatAudioPlayed[3] = true;
            if (audio) audio->playMagic();
        }
        if (timer >= 19.25f && !beatAudioPlayed[4]) {
            beatAudioPlayed[4] = true;
            if (audio) { audio->playMagic(); audio->playExplosion(); }
        }
        if (timer >= 25.25f && !beatAudioPlayed[5]) {
            beatAudioPlayed[5] = true;
            if (audio) audio->playWarHorn();
        }
        if (timer >= 28.60f && !beatAudioPlayed[6]) {
            beatAudioPlayed[6] = true;
            if (audio) { audio->playSwordSlash(); audio->playWarHorn(); }
        }

        if (timer >= TOTAL_DURATION) {
            finished = true;
        }
    }

    bool handleClick(int mx, int my, int screenW, int screenH) {
        float w = (float)screenW;
        float h = (float)screenH;
        float sc = std::clamp(h / 720.0f, 0.72f, 1.55f);
        float barH = h * 0.045f;

        float skipW = 132.0f * sc, skipH = 28.0f * sc;
        float skipX = w - skipW - 22.0f * sc;
        float skipY = barH + 12.0f * sc;
        if (mx >= skipX && mx <= skipX + skipW && my >= skipY && my <= skipY + skipH) {
            finished = true;
            return true;
        }

        // Clicking elsewhere simply reveals the top-right skip hint without pausing or cutting
        skipHintTimer = 3.2f;
        return false;
    }

    bool handleKeyDown(int vk) {
        if (vk == VK_ESCAPE) {
            finished = true;
            return true;
        }
        skipHintTimer = 3.2f;
        return false;
    }

    void render(int screenW, int screenH, float globalTime) {
        float t = std::clamp(timer, 0.0f, TOTAL_DURATION);
        float renderDt = (lastRenderGlobalT >= 0.0f) ? std::clamp(globalTime - lastRenderGlobalT, 0.001f, 0.033f) : 0.016f;
        lastRenderGlobalT = globalTime;

        int camZone = getZoneForTime(t);
        Vec3 tgtEye, tgtTgt;
        float tgtFov = 38.0f, tgtRoll = 0.0f;
        evaluateCameraForZone(camZone, t, tgtEye, tgtTgt, tgtFov, tgtRoll);

        if (!camInitialized || activeCamZone != camZone) {
            curCamEye = tgtEye;
            curCamTgt = tgtTgt;
            curFov = tgtFov;
            curCamRoll = tgtRoll;
            camInitialized = true;
            activeCamZone = camZone;
        } else {
            // Spline targets are already C1 smooth; gentle filtering dampens frame delta noise
            float camK = 1.0f - std::exp(-12.0f * renderDt);
            curCamEye = Vec3::lerp(curCamEye, tgtEye, camK);
            curCamTgt = Vec3::lerp(curCamTgt, tgtTgt, camK);
            curFov    = lerpF(curFov, tgtFov, camK);
            curCamRoll = lerpF(curCamRoll, tgtRoll, camK);
        }

        // =====================================================================
        // LAYER 1: FULL-BLEED BASE SCREEN BACKDROP
        // =====================================================================
        Renderer3D::setup2DProjection(screenW, screenH);
        if (camZone == 0) {
            float tint = smooth01(t, 2.2f, 13.5f) * 0.08f;
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH,
                                 Color4(0.985f - tint * 0.35f, 0.985f - tint * 0.25f, 1.0f - tint * 0.05f, 1.0f), false);

            // Soft Ken Burns historical photo memories gently drifting behind the growing Tree
            if (t >= 2.2f && t < 11.6f) {
                float memFadeIn = smooth01(t, 2.2f, 3.2f);
                float memFadeOut = (t >= 10.3f) ? (1.0f - smooth01(t, 10.3f, 11.6f)) : 1.0f;
                float memAlpha = memFadeIn * memFadeOut * 0.23f;
                const HistoricalReelItem* items = getHistoricalItems();
                float slotT = (t - 2.2f) / 1.80f;
                int idxA = std::clamp((int)std::floor(slotT), 0, HIST_PHOTO_COUNT - 1);
                int idxB = std::min(HIST_PHOTO_COUNT - 1, idxA + 1);
                float frac = std::clamp(slotT - (float)idxA, 0.0f, 1.0f);
                float blendB = smooth01(frac, 0.62f, 1.0f);

                auto drawKenBurns = [&](int idx, float alpha) {
                    if (alpha <= 0.005f) return;
                    GLuint tex = AvatarLoader::getOrLoadImageTexture(items[idx].relPath);
                    if (tex == 0) return;
                    float zoom = 1.0f + 0.09f * smooth01(t - (float)idx * 1.80f, 0.0f, 2.2f);
                    float qw = (float)screenW * zoom;
                    float qh = (float)screenH * zoom;
                    float qx = ((float)screenW - qw) * 0.5f + std::sin(t * 0.42f + (float)idx) * 20.0f;
                    float qy = ((float)screenH - qh) * 0.5f;
                    drawTexturedQuad(tex, qx, qy, qw, qh, Color4(1.0f, 0.97f, 0.92f, alpha));
                };
                drawKenBurns(idxA, memAlpha * (1.0f - blendB));
                if (idxB != idxA) drawKenBurns(idxB, memAlpha * blendB);
            }
        } else if (camZone == 1) {
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.04f, 0.04f, 0.11f, 1.0f), false);
        } else if (camZone == 2) {
            GLuint texWorld = AvatarLoader::getOrLoadImageTexture("assets/cutscene/world_015_panorama.jpg");
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.05f, 0.04f, 0.12f, 1.0f), false);
            if (texWorld != 0) {
                float panU = smooth01(t, ZONE1_END, ZONE2_END);
                float qw = (float)screenW * 1.15f;
                float qh = (float)screenH * 1.12f;
                float qx = lerpF(0.0f, -(qw - (float)screenW), panU);
                float qy = -0.06f * (float)screenH;
                drawTexturedQuad(texWorld, qx, qy, qw, qh, Color4(1.0f, 1.0f, 1.0f, 0.92f));
            }
        } else {
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.11f, 0.13f, 0.21f, 1.0f), false);
            UIRenderer::drawRect(0.0f, (float)screenH * 0.36f, (float)screenW, (float)screenH * 0.34f,
                                 Color4(0.28f, 0.19f, 0.16f, 0.48f), false);
        }

        // =====================================================================
        // LAYER 2: FULL-BLEED 3D SCENE PASS
        // =====================================================================
        glViewport(0, 0, screenW, screenH);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        float aspect = (float)screenW / (float)std::max(1, screenH);
        float zNear = 1.5f;
        float zFar = (camZone == 1) ? 1400.0f : 2600.0f;
        float fH = std::tan((curFov * 0.5f) * 3.14159265f / 180.0f) * zNear;
        float fW = fH * aspect;
        glFrustum(-fW, fW, -fH, fH, zNear, zFar);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        if (std::abs(curCamRoll) > 0.01f) {
            glRotatef(curCamRoll, 0.0f, 0.0f, 1.0f);
        }

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glShadeModel(GL_SMOOTH);

        float breathX = std::sin(globalTime * 1.05f) * 0.15f;
        float breathY = std::cos(globalTime * 0.85f) * 0.10f;
        gluLookAtCutscene(
            curCamEye.x + breathX, curCamEye.y + breathY, curCamEye.z,
            curCamTgt.x, curCamTgt.y, curCamTgt.z,
            0.0f, 1.0f, 0.0f
        );

        Renderer3D::setViewCullBounds(false);

        if (camZone == 0) {
            renderZone0TreeOfTime001(t, globalTime);
        } else if (camZone == 1) {
            renderZone1AstralWarp(t, globalTime);
        } else if (camZone == 2) {
            renderZone2World015(t, globalTime, renderDt);
        } else {
            renderZone3GalahadCitadel(t, globalTime, renderDt);
        }

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        // =====================================================================
        // LAYER 3: FILMSTRIPS, FLOATING TYPOGRAPHY, FRAMELESS SUBTITLES & LETTERBOX
        // =====================================================================
        Renderer3D::setup2DProjection(screenW, screenH);
        renderCinema2DOverlays(t, screenW, screenH, globalTime);
    }

private:
    static float smooth01(float x, float a, float b) {
        if (b <= a) return (x >= b) ? 1.0f : 0.0f;
        float u = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
        return u * u * u * (u * (u * 6.0f - 15.0f) + 10.0f);
    }

    static float lerpF(float a, float b, float u) {
        return a + (b - a) * u;
    }

    static float dampedDropEase(float u) {
        u = std::clamp(u, 0.0f, 1.0f);
        if (u <= 0.0f) return 0.0f;
        if (u >= 1.0f) return 1.0f;
        float env = std::exp(-5.8f * u) * std::cos(11.8f * u);
        return 1.0f - env;
    }

    // Smooth symmetric peak dissolve reaching 1.0f at exact centerT
    static float peakBell(float t, float centerT, float halfWidth) {
        float d = std::abs(t - centerT) / std::max(0.01f, halfWidth);
        if (d >= 1.0f) return 0.0f;
        return 0.5f + 0.5f * std::cos(d * 3.14159265f);
    }

    // Time-scaled Hermite/Catmull-Rom interpolation guaranteeing C1 velocity continuity across arbitrary key times
    static void sampleCamSpline(const CamKey* keys, int count, float t,
                                Vec3& outEye, Vec3& outTgt, float& outFov, float& outRoll) {
        if (count <= 0) return;
        if (count == 1 || t <= keys[0].t) {
            outEye = keys[0].eye; outTgt = keys[0].tgt; outFov = keys[0].fov; outRoll = keys[0].roll;
            return;
        }
        if (t >= keys[count - 1].t) {
            outEye = keys[count - 1].eye; outTgt = keys[count - 1].tgt; outFov = keys[count - 1].fov; outRoll = keys[count - 1].roll;
            return;
        }

        int i = 0;
        while (i + 1 < count && keys[i + 1].t < t) ++i;
        int i0 = std::max(0, i - 1);
        int i1 = i;
        int i2 = i + 1;
        int i3 = std::min(count - 1, i + 2);

        float dt12 = std::max(1e-4f, keys[i2].t - keys[i1].t);
        float dt02 = std::max(1e-4f, keys[i2].t - keys[i0].t);
        float dt13 = std::max(1e-4f, keys[i3].t - keys[i1].t);
        float u = std::clamp((t - keys[i1].t) / dt12, 0.0f, 1.0f);
        float u2 = u * u;
        float u3 = u2 * u;

        float h00 = 2.0f * u3 - 3.0f * u2 + 1.0f;
        float h10 = u3 - 2.0f * u2 + u;
        float h01 = -2.0f * u3 + 3.0f * u2;
        float h11 = u3 - u2;

        auto hermVec = [&](const Vec3& p0, const Vec3& p1, const Vec3& p2, const Vec3& p3) -> Vec3 {
            Vec3 m1 = (p2 - p0) * (dt12 / dt02);
            Vec3 m2 = (p3 - p1) * (dt12 / dt13);
            if (i1 == 0) m1 = (p2 - p1);
            if (i2 == count - 1) m2 = (p2 - p1);
            return p1 * h00 + m1 * h10 + p2 * h01 + m2 * h11;
        };
        auto hermF = [&](float p0, float p1, float p2, float p3) -> float {
            float m1 = (i1 == 0) ? (p2 - p1) : ((p2 - p0) * (dt12 / dt02));
            float m2 = (i2 == count - 1) ? (p2 - p1) : ((p3 - p1) * (dt12 / dt13));
            return p1 * h00 + m1 * h10 + p2 * h01 + m2 * h11;
        };

        outEye  = hermVec(keys[i0].eye, keys[i1].eye, keys[i2].eye, keys[i3].eye);
        outTgt  = hermVec(keys[i0].tgt, keys[i1].tgt, keys[i2].tgt, keys[i3].tgt);
        outFov  = hermF(keys[i0].fov, keys[i1].fov, keys[i2].fov, keys[i3].fov);
        outRoll = hermF(keys[i0].roll, keys[i1].roll, keys[i2].roll, keys[i3].roll);
    }

    static float wrapDegDelta(float from, float to) {
        float d = std::fmod(to - from + 540.0f, 360.0f) - 180.0f;
        return from + d;
    }

    static void blendPoseState(SmoothPoseState& st, float dt,
                               float tx, float ty, float tz, float tRotY,
                               float tLean, float tHy, float tHp, float tHr,
                               float tShL, float tShR, float tRollL, float tRollR,
                               float tElbL, float tElbR, float tGrip) {
        if (!st.initialized) {
            st.x = tx; st.y = ty; st.z = tz; st.rotY = tRotY;
            st.lean = tLean; st.headYaw = tHy; st.headPitch = tHp; st.headRoll = tHr;
            st.shL = tShL; st.shR = tShR; st.shRollL = tRollL; st.shRollR = tRollR;
            st.elbL = tElbL; st.elbR = tElbR; st.grip = tGrip;
            st.initialized = true;
            return;
        }
        float kPos  = 1.0f - std::exp(-11.0f * dt);
        float kLimb = 1.0f - std::exp(-10.0f * dt);
        st.x = lerpF(st.x, tx, kPos);
        st.y = lerpF(st.y, ty, kPos);
        st.z = lerpF(st.z, tz, kPos);
        st.rotY = lerpF(st.rotY, wrapDegDelta(st.rotY, tRotY), kLimb);
        st.lean = lerpF(st.lean, tLean, kLimb);
        st.headYaw = lerpF(st.headYaw, tHy, kLimb);
        st.headPitch = lerpF(st.headPitch, tHp, kLimb);
        st.headRoll = lerpF(st.headRoll, tHr, kLimb);
        st.shL = lerpF(st.shL, tShL, kLimb);
        st.shR = lerpF(st.shR, tShR, kLimb);
        st.shRollL = lerpF(st.shRollL, tRollL, kLimb);
        st.shRollR = lerpF(st.shRollR, tRollR, kLimb);
        st.elbL = lerpF(st.elbL, tElbL, kLimb);
        st.elbR = lerpF(st.elbR, tElbR, kLimb);
        st.grip = lerpF(st.grip, tGrip, kLimb);
    }

    static void drawTexturedQuad(GLuint texId, float x, float y, float w, float h, const Color4& tint) {
        if (texId == 0 || tint.a <= 0.004f) return;
        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_FOG);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texId);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glColor4f(tint.r, tint.g, tint.b, tint.a);
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(x, y);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(x + w, y);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(x + w, y + h);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y + h);
        glEnd();
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glPopAttrib();
    }

    static void drawShadowedCenteredString(std::string_view text, float cx, float y, float size, const Color4& col) {
        float shA = col.a * 0.72f;
        if (shA > 0.02f) {
            UIRenderer::drawStringCentered(text, cx + 1.5f, y + 1.5f, size, Color4(0.02f, 0.02f, 0.04f, shA));
            UIRenderer::drawStringCentered(text, cx - 1.0f, y + 1.0f, size, Color4(0.02f, 0.02f, 0.04f, shA * 0.55f));
        }
        UIRenderer::drawStringCentered(text, cx, y, size, col);
    }

    static void setupCutsceneLights(const Color4& amb, const Color4& dif0, const float pos0[4],
                                    const Color4& dif1, const float pos1[4]) {
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);
        glDisable(GL_LIGHT4);
        glDisable(GL_FOG);
        glEnable(GL_LIGHT0);
        float a0[4] = { amb.r, amb.g, amb.b, 1.0f };
        float d0[4] = { dif0.r, dif0.g, dif0.b, 1.0f };
        float s0[4] = { 0.45f, 0.42f, 0.38f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, a0);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, d0);
        glLightfv(GL_LIGHT0, GL_SPECULAR, s0);
        glLightfv(GL_LIGHT0, GL_POSITION, pos0);

        glEnable(GL_LIGHT1);
        float a1[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float d1[4] = { dif1.r, dif1.g, dif1.b, 1.0f };
        glLightfv(GL_LIGHT1, GL_AMBIENT, a1);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, d1);
        glLightfv(GL_LIGHT1, GL_POSITION, pos1);
    }

    // -------------------------------------------------------------------------
    // PROCEDURAL 3D TREE OF TIME
    // -------------------------------------------------------------------------
    static void drawOrganicBranchRecursive(int depth, int branchId, float len, float baseRad,
                                           float growAmt, float foliageAmt, float globalTime) {
        if (growAmt <= 0.02f) return;
        float curLen = len * growAmt;
        float rBot = baseRad * (0.35f + 0.65f * growAmt);
        float rTop = rBot * 0.64f;
        float sway = std::sin(globalTime * 1.4f + (float)branchId * 1.37f) * 1.4f * (float)depth;

        Color4 barkCol = (depth == 1)
            ? Color4(0.36f, 0.24f, 0.14f)
            : Color4(0.45f, 0.33f, 0.18f);

        glPushMatrix();
        glRotatef(sway, 0.0f, 0.0f, 1.0f);
        glPushMatrix();
        glTranslatef(0.0f, curLen * 0.5f, 0.0f);
        Renderer3D::drawCylinder(rTop, rBot, curLen, (depth == 1 ? 8 : 6), barkCol);
        glPopMatrix();

        glTranslatef(0.0f, curLen, 0.0f);
        if (depth < 3 && growAmt > 0.35f) {
            float subGrow = smooth01(growAmt, 0.35f, 0.98f);
            int children = (depth == 1) ? 3 : 2;
            for (int c = 0; c < children; ++c) {
                float yaw = (float)c * (360.0f / (float)children) + (float)branchId * 47.0f;
                float tilt = (depth == 1) ? 34.0f : 38.0f;
                glPushMatrix();
                glRotatef(yaw, 0.0f, 1.0f, 0.0f);
                glRotatef(tilt, 1.0f, 0.0f, 0.0f);
                drawOrganicBranchRecursive(depth + 1, branchId * 5 + c + 1,
                                           len * 0.66f, rTop * 0.92f, subGrow, foliageAmt, globalTime);
                glPopMatrix();
            }
        }

        if (foliageAmt > 0.03f && depth >= 2) {
            float fRad = ((depth == 2) ? 2.8f : 2.3f) * foliageAmt;
            Color4 leafCol = ((branchId % 3) == 0)
                ? Color4(0.28f, 0.78f, 0.44f, 0.96f)
                : (((branchId % 3) == 1) ? Color4(0.42f, 0.86f, 0.36f, 0.96f)
                                         : Color4(0.88f, 0.74f, 0.24f, 0.96f));
            Renderer3D::setEmissive(Color4(0.22f, 0.42f, 0.16f), 0.22f * foliageAmt);
            Renderer3D::drawSphere(fRad, 8, 8, leafCol);
            glPushMatrix();
            glTranslatef(fRad * 0.55f, fRad * 0.35f, 0.0f);
            Renderer3D::drawSphere(fRad * 0.72f, 6, 6, Color4(0.95f, 0.82f, 0.34f, 0.92f));
            glPopMatrix();
            Renderer3D::clearEmissive();
        }
        glPopMatrix();
    }

    static void drawTreeOfTime3D(float grow, float globalTime, float emissiveBoost = 1.0f) {
        if (grow <= 0.01f) return;

        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);
        glPushMatrix();
        glTranslatef(0.0f, 0.15f, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        float ringR = 2.0f + grow * 14.0f;
        Renderer3D::drawTorus(ringR, 0.28f, 6, 36, Color4(0.88f, 0.68f, 0.20f, 0.55f * emissiveBoost));
        glRotatef(globalTime * 28.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawTorus(ringR * 0.68f, 0.18f, 6, 28, Color4(0.32f, 0.82f, 0.54f, 0.65f * emissiveBoost));
        glPopMatrix();
        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();

        float rootGrow = smooth01(grow, 0.05f, 0.45f);
        for (int r = 0; r < 6; ++r) {
            float ang = (float)r * 60.0f;
            glPushMatrix();
            glRotatef(ang, 0.0f, 1.0f, 0.0f);
            glRotatef(68.0f, 0.0f, 0.0f, 1.0f);
            float rLen = 7.5f * rootGrow;
            glTranslatef(0.0f, rLen * 0.5f, 0.0f);
            Renderer3D::drawCylinder(0.35f, 1.05f, rLen, 6, Color4(0.30f, 0.20f, 0.12f));
            glPopMatrix();
        }

        float trunkGrow = smooth01(grow, 0.0f, 0.68f);
        float segH = 6.2f * trunkGrow;
        glPushMatrix();
        for (int seg = 0; seg < 3; ++seg) {
            float segProg = smooth01(trunkGrow, (float)seg * 0.26f, 0.42f + (float)seg * 0.26f);
            if (segProg <= 0.01f) break;
            float h = segH * segProg;
            float rB = lerpF(2.15f, 1.05f, (float)seg / 3.0f);
            float rT = rB * 0.78f;
            glRotatef((seg == 1 ? 6.5f : (seg == 2 ? -5.0f : 2.0f)), 0.0f, 0.0f, 1.0f);
            glRotatef((seg == 1 ? -4.0f : 4.0f), 1.0f, 0.0f, 0.0f);
            glPushMatrix();
            glTranslatef(0.0f, h * 0.5f, 0.0f);
            Renderer3D::setEmissive(Color4(0.28f, 0.18f, 0.05f), 0.16f * emissiveBoost);
            Renderer3D::drawCylinder(rT, rB, h, 10, Color4(0.35f, 0.22f, 0.13f));
            Renderer3D::clearEmissive();
            glPopMatrix();
            glTranslatef(0.0f, h * 0.94f, 0.0f);
        }

        float branchGrow = smooth01(grow, 0.24f, 0.88f);
        float foliageAmt = smooth01(grow, 0.48f, 1.0f);
        if (branchGrow > 0.02f) {
            for (int b = 0; b < 5; ++b) {
                float yaw = (float)b * 72.0f + 15.0f;
                glPushMatrix();
                glRotatef(yaw, 0.0f, 1.0f, 0.0f);
                glRotatef(38.0f + (float)(b % 2) * 8.0f, 1.0f, 0.0f, 0.0f);
                drawOrganicBranchRecursive(1, b + 1, 9.2f, 0.82f, branchGrow, foliageAmt, globalTime);
                glPopMatrix();
            }
            drawOrganicBranchRecursive(1, 99, 10.5f, 0.78f, branchGrow, foliageAmt, globalTime);
        }
        glPopMatrix();

        int moteCount = (int)(26.0f * grow);
        for (int i = 0; i < moteCount; ++i) {
            float seed = (float)i * 1.618f;
            float a = globalTime * (0.9f + 0.05f * (float)(i % 5)) + seed * 3.1f;
            float r = 4.0f + std::fmod(seed * 7.3f, 16.0f) * grow;
            float y = 3.0f + std::fmod(globalTime * 2.4f + seed * 5.1f, 34.0f) * grow;
            glPushMatrix();
            glTranslatef(std::cos(a) * r, y, std::sin(a) * r);
            Renderer3D::setEmissive(Color4(1.0f, 0.86f, 0.34f), 1.15f);
            Renderer3D::drawSphere(0.24f, 6, 6, Color4(1.0f, 0.92f, 0.45f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
    }

    // -------------------------------------------------------------------------
    // ZONE 0: WHITE FRAME -> TWIN FILMSTRIPS -> TREE OF TIME 001
    // -------------------------------------------------------------------------
    void renderZone0TreeOfTime001(float t, float globalTime) {
        float pos0[4] = { 24.0f, 48.0f, 52.0f, 1.0f };
        float pos1[4] = { -36.0f, 22.0f, -28.0f, 1.0f };
        setupCutsceneLights(Color4(0.45f, 0.44f, 0.42f), Color4(1.0f, 0.96f, 0.88f), pos0,
                            Color4(0.55f, 0.78f, 0.65f), pos1);

        float appear = smooth01(t, 1.7f, 2.8f);
        if (appear > 0.01f) {
            glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            glDisable(GL_LIGHTING);
            glPushMatrix();
            glTranslatef(0.0f, -0.1f, 0.0f);
            Renderer3D::drawCylinder(20.0f * appear, 22.0f * appear, 0.14f, 28,
                                     Color4(0.82f, 0.86f, 0.78f, 0.42f * appear));
            glPopMatrix();
            glDepthMask(GL_TRUE);
            glEnable(GL_LIGHTING);
            glPopAttrib();
        }

        if (t >= 1.95f) {
            float grow = smooth01(t, 2.10f, 10.7f);
            if (grow < 0.15f) {
                float pulse = 1.0f - grow / 0.15f;
                glPushMatrix();
                glTranslatef(0.0f, 1.2f, 0.0f);
                Renderer3D::setEmissive(Color4(1.0f, 0.92f, 0.56f), 1.4f);
                Renderer3D::drawSphere(1.8f * (0.4f + pulse * 0.8f), 12, 12, Color4(1.0f, 0.95f, 0.72f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
            drawTreeOfTime3D(grow, globalTime, 1.0f);
        }
    }

    // -------------------------------------------------------------------------
    // ZONE 1: ASTRAL WARP CORRIDOR TREE 001 -> TREE 015
    // -------------------------------------------------------------------------
    void renderZone1AstralWarp(float t, float globalTime) {
        float pos0[4] = { 0.0f, 80.0f, 40.0f, 1.0f };
        float pos1[4] = { -40.0f, 30.0f, -180.0f, 1.0f };
        setupCutsceneLights(Color4(0.28f, 0.26f, 0.46f), Color4(0.82f, 0.76f, 1.0f), pos0,
                            Color4(1.0f, 0.72f, 0.36f), pos1);

        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);

        for (int i = 0; i < 16; ++i) {
            float zOff = 60.0f - (float)i * 55.0f;
            float ringR = 26.0f + std::sin((float)i * 0.7f + globalTime) * 4.0f;
            glPushMatrix();
            glTranslatef(0.0f, 22.0f, zOff);
            glRotatef(globalTime * 45.0f + (float)i * 22.0f, 0.0f, 0.0f, 1.0f);
            Color4 col = (i >= 13) ? Color4(0.98f, 0.78f, 0.32f, 0.80f) : Color4(0.55f, 0.45f, 1.0f, 0.55f);
            Renderer3D::drawTorus(ringR, 0.42f, 6, 28, col);
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();

        for (int n = 1; n <= 4; ++n) {
            float side = (n % 2 == 0) ? 1.0f : -1.0f;
            glPushMatrix();
            glTranslatef(side * 34.0f, 0.0f, -135.0f * (float)n);
            glScalef(0.75f, 0.75f, 0.75f);
            drawTreeOfTime3D(1.0f, globalTime + (float)n, 0.75f);
            glPopMatrix();
        }

        glPushMatrix();
        glTranslatef(0.0f, 0.0f, -770.0f);
        glScalef(1.55f, 1.55f, 1.55f);
        drawTreeOfTime3D(1.0f, globalTime, 1.35f);
        glPopMatrix();
        (void)t;
    }

    // -------------------------------------------------------------------------
    // ARTICULATED 3D FANTASY ACTORS FOR WORLD 015
    // -------------------------------------------------------------------------
    static void drawDragon3D(float animTime, bool breathFire, float scale = 1.0f) {
        glPushMatrix();
        glScalef(scale, scale, scale);
        float flap = std::sin(animTime * 4.8f);
        float bob  = std::sin(animTime * 2.4f) * 1.4f;
        glTranslatef(0.0f, bob, 0.0f);

        Color4 scaleDark(0.46f, 0.10f, 0.14f);
        Color4 scaleBelly(0.86f, 0.56f, 0.22f);
        Color4 wingMem(0.68f, 0.16f, 0.20f, 0.92f);

        glPushMatrix();
        glRotatef(-8.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawBox(11.0f, 4.4f, 4.6f, scaleDark);
        glTranslatef(0.0f, -1.6f, 0.0f);
        Renderer3D::drawBox(9.2f, 2.0f, 4.2f, scaleBelly);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(6.0f, 2.6f, 0.0f);
        glRotatef(-34.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawCylinder(1.2f, 1.7f, 6.8f, 8, scaleDark);
        glTranslatef(0.0f, 4.2f, 0.0f);
        glRotatef(38.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawBox(5.2f, 2.5f, 2.8f, scaleDark);
        Renderer3D::drawBox(6.2f, 1.2f, 2.0f, scaleBelly);
        for (int s : { -1, 1 }) {
            glPushMatrix();
            glTranslatef(-1.6f, 1.6f, (float)s * 1.1f);
            glRotatef(42.0f, 0.0f, 0.0f, 1.0f);
            Renderer3D::drawCone(0.42f, 3.2f, 6, Color4(0.92f, 0.85f, 0.65f));
            glPopMatrix();

            glPushMatrix();
            glTranslatef(1.8f, 0.65f, (float)s * 1.25f);
            Renderer3D::setEmissive(Color4(1.0f, 0.68f, 0.12f), 1.4f);
            Renderer3D::drawSphere(0.34f, 6, 6, Color4(1.0f, 0.82f, 0.24f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        if (breathFire) {
            for (int f = 0; f < 6; ++f) {
                float u = std::fmod(animTime * 2.5f + (float)f * 0.16f, 1.0f);
                glPushMatrix();
                glTranslatef(3.6f + u * 16.0f, -0.5f - u * 4.5f, std::sin(animTime * 8.0f + (float)f) * 0.6f);
                Renderer3D::setEmissive(Color4(1.0f, 0.42f, 0.08f), 1.5f);
                Renderer3D::drawSphere(0.75f + u * 1.45f, 8, 8, Color4(1.0f, 0.65f - u * 0.4f, 0.12f, 0.90f - u * 0.6f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        }
        glPopMatrix();

        for (int side : { -1, 1 }) {
            glPushMatrix();
            glTranslatef(1.5f, 2.0f, (float)side * 2.0f);
            glRotatef((float)side * (24.0f + flap * 32.0f), 1.0f, 0.0f, 0.0f);
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, (float)side * 5.8f);
            Renderer3D::drawBox(2.2f, 0.45f, 11.6f, scaleDark);
            glTranslatef(-2.2f, -0.25f, 0.0f);
            Renderer3D::drawBox(7.2f, 0.18f, 11.2f, wingMem);
            glPopMatrix();
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, (float)side * 11.4f);
            glRotatef((float)side * (16.0f + flap * 14.0f), 1.0f, 0.0f, 0.0f);
            glTranslatef(-1.6f, 0.0f, (float)side * 5.0f);
            Renderer3D::drawBox(6.0f, 0.16f, 10.2f, wingMem);
            glPopMatrix();
            glPopMatrix();
        }

        for (int seg = 0; seg < 4; ++seg) {
            glPushMatrix();
            float tx = -6.5f - (float)seg * 3.8f;
            float tz = std::sin(animTime * 3.8f - (float)seg * 0.65f) * (1.2f + (float)seg * 0.8f);
            glTranslatef(tx, -0.4f + std::cos(animTime * 3.8f - (float)seg * 0.5f) * 0.6f, tz);
            Renderer3D::drawBox(4.0f, 1.9f - (float)seg * 0.32f, 2.0f - (float)seg * 0.34f, scaleDark);
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawWitchMage3D(float animTime, const Color4& robeCol, const Color4& magicCol) {
        glPushMatrix();
        float hover = std::sin(animTime * 2.8f) * 0.55f;
        glTranslatef(0.0f, hover, 0.0f);
        glPushMatrix();
        glTranslatef(0.0f, 5.2f, 0.0f);
        Renderer3D::drawCone(3.4f, 10.4f, 10, robeCol);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 10.5f, 0.0f);
        Renderer3D::drawCylinder(1.25f, 1.75f, 4.2f, 10, robeCol);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 14.2f, 0.0f);
        Renderer3D::drawSphere(1.45f, 10, 10, Color4(0.95f, 0.86f, 0.80f));
        glTranslatef(0.0f, 1.15f, 0.0f);
        Renderer3D::drawCylinder(3.6f, 3.6f, 0.25f, 14, Color4(0.16f, 0.12f, 0.24f));
        glTranslatef(0.0f, 2.2f, 0.0f);
        glRotatef(-10.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawCone(1.85f, 4.6f, 10, Color4(0.20f, 0.14f, 0.32f));
        glPopMatrix();
        glPushMatrix();
        glTranslatef(1.8f, 9.2f, 1.6f);
        glRotatef(-12.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawCylinder(0.22f, 0.20f, 14.0f, 8, Color4(0.45f, 0.32f, 0.18f));
        glTranslatef(0.0f, 7.6f, 0.0f);
        Renderer3D::setEmissive(magicCol, 1.4f);
        Renderer3D::drawSphere(0.95f + 0.18f * std::sin(animTime * 6.0f), 10, 10, magicCol);
        Renderer3D::clearEmissive();
        glPopMatrix();
        glPopMatrix();
    }

    static void drawMythicalGuardian3D(float animTime) {
        glPushMatrix();
        float bob = std::sin(animTime * 3.1f) * 1.1f;
        float flap = std::sin(animTime * 5.2f) * 20.0f;
        glTranslatef(0.0f, bob, 0.0f);
        glPushMatrix();
        glTranslatef(0.0f, 8.0f, 0.0f);
        Renderer3D::drawBox(8.5f, 4.2f, 4.4f, Color4(0.96f, 0.88f, 0.66f));
        Renderer3D::drawBox(4.8f, 4.6f, 4.8f, Color4(0.95f, 0.78f, 0.26f));
        glPopMatrix();
        glPushMatrix();
        glTranslatef(4.8f, 11.4f, 0.0f);
        Renderer3D::drawSphere(2.0f, 10, 10, Color4(0.98f, 0.90f, 0.70f));
        glTranslatef(1.8f, -0.2f, 0.0f);
        glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawCone(0.65f, 1.8f, 8, Color4(0.98f, 0.78f, 0.18f));
        glPopMatrix();
        for (int s : { -1, 1 }) {
            glPushMatrix();
            glTranslatef(0.0f, 10.4f, (float)s * 2.1f);
            glRotatef((float)s * (30.0f + flap), 1.0f, 0.0f, 0.0f);
            glTranslatef(-1.0f, 0.0f, (float)s * 5.5f);
            Renderer3D::setEmissive(Color4(0.98f, 0.84f, 0.34f), 0.7f);
            Renderer3D::drawBox(5.2f, 0.35f, 10.6f, Color4(1.0f, 0.95f, 0.78f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawShadowEntity3D(float animTime, float scale = 1.0f) {
        glPushMatrix();
        glScalef(scale, scale, scale);
        float hover = std::sin(animTime * 2.4f) * 1.4f;
        glTranslatef(0.0f, hover, 0.0f);
        glPushMatrix();
        glTranslatef(0.0f, 7.5f, 0.0f);
        Renderer3D::drawCone(4.2f, 15.0f, 8, Color4(0.07f, 0.05f, 0.12f));
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 13.8f, 0.0f);
        Renderer3D::drawBox(3.4f, 4.2f, 3.2f, Color4(0.08f, 0.06f, 0.15f));
        for (int s : { -1, 1 }) {
            glPushMatrix();
            glTranslatef(0.0f, 2.8f, (float)s * 1.4f);
            glRotatef((float)s * 22.0f, 1.0f, 0.0f, 0.0f);
            Renderer3D::drawCone(0.55f, 4.2f, 6, Color4(0.22f, 0.08f, 0.36f));
            glPopMatrix();
            glPushMatrix();
            glTranslatef(1.55f, 0.5f, (float)s * 0.72f);
            Renderer3D::setEmissive(Color4(0.95f, 0.16f, 0.52f), 1.5f);
            Renderer3D::drawSphere(0.32f, 6, 6, Color4(1.0f, 0.24f, 0.62f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        glPopMatrix();
        for (int k = 0; k < 5; ++k) {
            float a = animTime * 3.1f + (float)k * 1.2566f;
            glPushMatrix();
            glTranslatef(std::cos(a) * 5.2f, 6.0f + (float)k * 1.8f, std::sin(a) * 5.2f);
            Renderer3D::setEmissive(Color4(0.62f, 0.12f, 0.92f), 0.9f);
            Renderer3D::drawSphere(0.68f, 6, 6, Color4(0.18f, 0.06f, 0.28f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        glPopMatrix();
    }

    // -------------------------------------------------------------------------
    // ZONE 2: WORLD 015 (MAGIC, WITCHES, DRAGONS, MYTHICAL, SHADOW, UNDEAD)
    // -------------------------------------------------------------------------
    void renderZone2World015(float t, float globalTime, float renderDt) {
        float pos0[4] = { -25.0f, 62.0f, 54.0f, 1.0f };
        float pos1[4] = { 48.0f, 28.0f, -20.0f, 1.0f };
        setupCutsceneLights(Color4(0.30f, 0.28f, 0.42f), Color4(0.96f, 0.86f, 0.78f), pos0,
                            Color4(0.84f, 0.32f, 0.95f), pos1);

        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glPushMatrix();
        glTranslatef(0.0f, -0.5f, 0.0f);
        Renderer3D::drawBox(220.0f, 1.0f, 140.0f, Color4(0.11f, 0.10f, 0.18f, 0.72f));
        glPopMatrix();
        glPopAttrib();

        glPushMatrix();
        glTranslatef(0.0f, 0.0f, -46.0f);
        glScalef(1.35f, 1.35f, 1.35f);
        drawTreeOfTime3D(1.0f, globalTime, 1.15f);
        glPopMatrix();

        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);
        for (int ring = 0; ring < 3; ++ring) {
            glPushMatrix();
            glTranslatef(-18.0f, 0.35f + (float)ring * 0.25f, 4.0f);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(globalTime * (ring % 2 == 0 ? 48.0f : -66.0f), 0.0f, 0.0f, 1.0f);
            float rad = 16.0f - (float)ring * 4.0f;
            Color4 mc = (ring == 0) ? Color4(0.42f, 0.88f, 1.0f, 0.88f)
                                    : Color4(0.95f, 0.76f, 0.28f, 0.82f);
            Renderer3D::drawTorus(rad, 0.32f, 6, 36, mc);
            glPopMatrix();
        }
        for (int p = 0; p < 5; ++p) {
            float a = globalTime * 1.2f + (float)p * 1.2566f;
            glPushMatrix();
            glTranslatef(-18.0f + std::cos(a) * 12.0f, 8.0f, 4.0f + std::sin(a) * 12.0f);
            Renderer3D::drawCylinder(0.45f, 0.65f, 16.0f, 8, Color4(0.55f, 0.90f, 1.0f, 0.32f));
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();

        if (const VrmTexturedModel* VZ = GlbCharacterRegistry::instance().getVrmModel(VrmSlot::LadyZephyr)) {
            blendPoseState(witchPoseState, renderDt, -18.0f, 2.2f + std::sin(globalTime * 2.5f) * 0.7f, 6.0f, 15.0f,
                           -8.0f, 6.0f, -4.0f, 0.0f,
                           48.0f, 54.0f, -16.0f, 16.0f, 24.0f, 26.0f, 0.4f);
            VrmBoneMat34 M[(int)AnimeBodyPart::Count];
            GlbCharacterRegistry::buildPoseMatrices(
                *VZ, 0.0f, witchPoseState.lean,
                witchPoseState.headYaw, witchPoseState.headPitch, witchPoseState.headRoll,
                witchPoseState.shL, witchPoseState.shRollL, witchPoseState.elbL,
                witchPoseState.shR, witchPoseState.shRollR, witchPoseState.elbR,
                14.0f, -18.0f, 8.0f, -12.0f, M, 1.0f);
            float expr[(int)VrmExpr::Count]{};
            expr[(int)VrmExpr::Angry] = 0.45f;
            glPushMatrix();
            glTranslatef(witchPoseState.x, witchPoseState.y, witchPoseState.z);
            glRotatef(witchPoseState.rotY, 0.0f, 1.0f, 0.0f);
            glScalef(1.18f, 1.18f, 1.18f);
            GlbCharacterRegistry::instance().drawVrmSlotSkinned(VrmSlot::LadyZephyr, M, expr, 0.35f, globalTime);
            glPopMatrix();
        }
        for (int w = 0; w < 2; ++w) {
            glPushMatrix();
            glTranslatef(-30.0f + (float)w * 8.0f, 0.0f, -8.0f + (float)w * 20.0f);
            drawWitchMage3D(globalTime + (float)w * 1.4f, Color4(0.28f, 0.12f, 0.48f), Color4(0.44f, 0.92f, 1.0f));
            glPopMatrix();
        }

        glPushMatrix();
        glTranslatef(-28.0f, 14.0f, -18.0f);
        glRotatef(18.0f, 0.0f, 1.0f, 0.0f);
        drawMythicalGuardian3D(globalTime);
        glPopMatrix();

        float skyU = smooth01(t, ZONE1_END, ZONE2_END);
        glPushMatrix();
        glTranslatef(lerpF(-38.0f, 36.0f, skyU), 28.0f + std::sin(globalTime * 2.2f) * 2.2f, -14.0f);
        glRotatef(-18.0f, 0.0f, 1.0f, 0.0f);
        drawDragon3D(globalTime, true, 1.35f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(lerpF(44.0f, -18.0f, skyU), 33.0f + std::cos(globalTime * 2.6f) * 2.0f, -26.0f);
        glRotatef(155.0f, 0.0f, 1.0f, 0.0f);
        drawDragon3D(globalTime + 1.2f, false, 1.05f);
        glPopMatrix();

        for (int se = 0; se < 2; ++se) {
            glPushMatrix();
            glTranslatef(28.0f + (float)se * 13.0f, 2.5f + (float)se * 3.0f, -10.0f + (float)se * 16.0f);
            glRotatef(170.0f, 0.0f, 1.0f, 0.0f);
            drawShadowEntity3D(globalTime + (float)se * 1.7f, 1.15f - (float)se * 0.15f);
            glPopMatrix();
        }

        for (int u = 0; u < 6; ++u) {
            glPushMatrix();
            float ux = 10.0f + (float)u * 10.5f - skyU * 14.0f;
            float uz = -14.0f + (float)(u % 3) * 12.5f;
            glTranslatef(ux, 0.0f, uz);
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            if (u == 0)      ModelDrawer::drawVampireNightmare(globalTime, 0.0f, true);
            else if (u == 2) ModelDrawer::drawNecromancer(globalTime + 0.5f, 0.35f, true);
            else if (u == 4) ModelDrawer::drawZombieTank(globalTime + 0.8f, 0.0f, true);
            else             ModelDrawer::drawZombie(globalTime + (float)u * 0.6f, 0.0f, true);
            glPopMatrix();
        }
    }

    // -------------------------------------------------------------------------
    // ZONE 3: LORD GALAHAD'S WESTERN CITADEL & KNIGHT VANGUARD CHARGE
    // -------------------------------------------------------------------------
    void renderZone3GalahadCitadel(float t, float globalTime, float renderDt) {
        float pos0[4] = { -160.0f, 180.0f, 110.0f, 1.0f };
        float pos1[4] = { -355.0f, 70.0f, -45.0f, 1.0f };
        setupCutsceneLights(Color4(0.36f, 0.35f, 0.40f), Color4(1.0f, 0.90f, 0.74f), pos0,
                            Color4(0.95f, 0.58f, 0.24f), pos1);

        ModelDrawer::drawBattlefield(false);
        ModelDrawer::drawCastleWall(globalTime, false, false, 0.0f, false, false);
        ModelDrawer::drawCityBehindWall(globalTime, false);

        float commandLift = smooth01(t, 28.4f, 30.1f);
        float speakPulse = (t >= 28.5f && t < 33.4f) ? (0.35f + 0.30f * std::abs(std::sin(globalTime * 11.0f))) : 0.0f;
        float galShR = lerpF(18.0f, 118.0f, commandLift);
        float galElbR = lerpF(32.0f, 14.0f, commandLift);
        float galShL = lerpF(16.0f, 38.0f, commandLift);

        if (const VrmTexturedModel* VG = GlbCharacterRegistry::instance().getVrmModel(VrmSlot::SirGalahad)) {
            blendPoseState(galahadPoseState, renderDt, -298.0f, 0.0f, -4.0f, 0.0f,
                           lerpF(0.0f, -6.0f, commandLift),
                           std::sin(globalTime * 1.1f) * 6.0f, -4.0f * commandLift, 0.0f,
                           galShL, galShR, -10.0f, 12.0f, 26.0f, galElbR, 0.92f);

            VrmBoneMat34 M[(int)AnimeBodyPart::Count];
            float breath = std::sin(globalTime * 2.2f);
            GlbCharacterRegistry::buildPoseMatrices(
                *VG, breath * 1.6f, galahadPoseState.lean,
                galahadPoseState.headYaw, galahadPoseState.headPitch, galahadPoseState.headRoll,
                galahadPoseState.shL, galahadPoseState.shRollL, galahadPoseState.elbL,
                galahadPoseState.shR, galahadPoseState.shRollR, galahadPoseState.elbR,
                8.0f, -12.0f, -6.0f, -8.0f, M, 1.0f);

            float gExpr[(int)VrmExpr::Count]{};
            gExpr[(int)VrmExpr::Angry] = 0.72f;
            gExpr[(int)VrmExpr::Aa] = speakPulse;

            glPushMatrix();
            glTranslatef(galahadPoseState.x, galahadPoseState.y, galahadPoseState.z);
            glRotatef(galahadPoseState.rotY, 0.0f, 1.0f, 0.0f);
            glScalef(1.22f, 1.22f, 1.22f);
            GlbCharacterRegistry::instance().drawVrmSlotSkinned(VrmSlot::SirGalahad, M, gExpr, galahadPoseState.grip, globalTime);

            auto mulPt = [](const VrmBoneMat34& B, const Vec3& p) -> Vec3 {
                return Vec3(B.m[0]*p.x + B.m[1]*p.y + B.m[2]*p.z + B.m[3],
                            B.m[4]*p.x + B.m[5]*p.y + B.m[6]*p.z + B.m[7],
                            B.m[8]*p.x + B.m[9]*p.y + B.m[10]*p.z + B.m[11]);
            };
            Vec3 handR_W = mulPt(M[(int)AnimeBodyPart::ArmRF], VG->shPivotR + VG->elOffR + Vec3(0.05f, -0.15f, 2.55f));
            glPushMatrix();
            glTranslatef(handR_W.x, handR_W.y, handR_W.z);
            glRotatef(lerpF(-38.0f, -14.0f, commandLift), 0.0f, 0.0f, 1.0f);
            ModelDrawer::drawStyledSword(14.5f, 1.65f, globalTime);
            glPopMatrix();

            glPopMatrix();
        } else {
            glPushMatrix();
            glTranslatef(-298.0f, 0.0f, -4.0f);
            ModelDrawer::drawKnight(globalTime, commandLift * 0.45f, false, 1.0f);
            glPopMatrix();
        }

        // Smooth ease-in acceleration for the 12 Knights charging out through the Western gate
        float marchLin = std::clamp((t - 30.2f) / (TOTAL_DURATION - 30.2f), 0.0f, 1.0f);
        float marchEase = std::pow(marchLin, 1.65f);
        for (int k = 0; k < 12; ++k) {
            int row = k / 4;
            int lane = k % 4;
            float baseX = -352.0f + (float)row * 14.0f;
            float baseZ = -28.0f + (float)lane * 18.0f;
            if (std::abs(baseZ + 4.0f) < 6.0f && row == 2) baseZ += 9.0f;
            float marchDist = marchEase * (128.0f + (float)(2 - row) * 16.0f);
            bool moving = (marchLin > 0.01f);
            glPushMatrix();
            glTranslatef(baseX + marchDist, 0.0f, baseZ);
            ModelDrawer::drawKnight(globalTime + (float)k * 0.45f, moving ? 0.35f : 0.0f, moving, 1.0f);
            glPopMatrix();
        }

        float undeadAdv = smooth01(t, ZONE2_END, TOTAL_DURATION) * 90.0f;
        for (int u = 0; u < 14; ++u) {
            float ux = -40.0f + (float)(u / 4) * 26.0f - undeadAdv;
            float uz = -48.0f + (float)(u % 4) * 32.0f + std::sin((float)u) * 5.0f;
            glPushMatrix();
            glTranslatef(ux, 0.0f, uz);
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            if (u == 1 || u == 9)      ModelDrawer::drawNecromancer(globalTime + (float)u * 0.4f, 0.25f, true);
            else if (u == 3 || u == 7) ModelDrawer::drawZombieTank(globalTime + (float)u * 0.5f, 0.0f, true);
            else if (u == 12)          ModelDrawer::drawVampireNightmare(globalTime + 0.3f, 0.0f, true);
            else if ((u % 3) == 0)     ModelDrawer::drawArcherZombie(globalTime + (float)u * 0.4f, 0.0f, true);
            else                       ModelDrawer::drawZombie(globalTime + (float)u * 0.35f, 0.0f, true);
            glPopMatrix();
        }
    }

    // -------------------------------------------------------------------------
    // LAYER 3: FILMSTRIPS, FLOATING PURE TYPOGRAPHY, FRAMELESS SUBTITLES & LETTERBOX
    // -------------------------------------------------------------------------
    static void drawFilmstripReel(float y, float stripH, float scrollPx, int dirSign,
                                  float slideAlpha, int screenW) {
        if (slideAlpha <= 0.01f) return;
        const HistoricalReelItem* items = getHistoricalItems();

        UIRenderer::drawRect(0.0f, y, (float)screenW, stripH, Color4(0.05f, 0.05f, 0.08f, 0.94f * slideAlpha), false);
        UIRenderer::drawRect(0.0f, y, (float)screenW, 2.0f, Color4(0.76f, 0.62f, 0.32f, 0.72f * slideAlpha), false);
        UIRenderer::drawRect(0.0f, y + stripH - 2.0f, (float)screenW, 2.0f, Color4(0.76f, 0.62f, 0.32f, 0.72f * slideAlpha), false);

        float sprockH = std::max(5.0f, stripH * 0.085f);
        float holeW = sprockH * 1.45f;
        float holeStep = holeW * 2.15f;
        float framePadY = sprockH + 6.0f;
        float frameH = std::max(24.0f, stripH - framePadY * 2.0f);
        float frameW = frameH * (16.0f / 9.0f);
        float cellW = frameW + 14.0f;
        float totalLoop = cellW * (float)HIST_PHOTO_COUNT;

        float phase = std::fmod(scrollPx * (float)dirSign, totalLoop);
        if (phase < 0.0f) phase += totalLoop;

        float sprockOff = std::fmod(scrollPx * (float)dirSign, holeStep);
        if (sprockOff < 0.0f) sprockOff += holeStep;
        for (float hx = sprockOff - holeStep; hx < (float)screenW + holeStep; hx += holeStep) {
            UIRenderer::drawRect(hx, y + 3.0f, holeW, sprockH, Color4(0.95f, 0.93f, 0.88f, 0.88f * slideAlpha), false);
            UIRenderer::drawRect(hx, y + stripH - sprockH - 3.0f, holeW, sprockH, Color4(0.95f, 0.93f, 0.88f, 0.88f * slideAlpha), false);
        }

        int tilesNeeded = (int)std::ceil((float)screenW / cellW) + HIST_PHOTO_COUNT + 2;
        float startX = phase - totalLoop;
        for (int n = 0; n < tilesNeeded; ++n) {
            float fx = startX + (float)n * cellW;
            if (fx + frameW < -20.0f || fx > (float)screenW + 20.0f) continue;
            int idx = ((n % HIST_PHOTO_COUNT) + HIST_PHOTO_COUNT) % HIST_PHOTO_COUNT;
            float fy = y + framePadY;

            UIRenderer::drawRect(fx - 1.5f, fy - 1.5f, frameW + 3.0f, frameH + 3.0f,
                                 Color4(0.12f, 0.11f, 0.16f, 0.92f * slideAlpha), true,
                                 Color4(0.74f, 0.62f, 0.36f, 0.56f * slideAlpha));
            GLuint tex = AvatarLoader::getOrLoadImageTexture(items[idx].relPath);
            if (tex != 0) {
                drawTexturedQuad(tex, fx, fy, frameW, frameH, Color4(1.0f, 1.0f, 1.0f, slideAlpha));
            }
            float tagH = std::max(14.0f, frameH * 0.21f);
            UIRenderer::drawRect(fx, fy + frameH - tagH, frameW, tagH, Color4(0.03f, 0.03f, 0.06f, 0.68f * slideAlpha), false);
            UIRenderer::drawString(items[idx].eraLabel, fx + 7.0f, fy + frameH - tagH + 3.0f,
                                   std::clamp(frameH * 0.12f, 7.2f, 10.8f),
                                   Color4(0.98f, 0.88f, 0.56f, slideAlpha));
            UIRenderer::drawString(items[idx].frameCode, fx + frameW - 36.0f, fy + 4.0f,
                                   std::clamp(frameH * 0.10f, 6.8f, 9.2f),
                                   Color4(0.95f, 0.95f, 0.95f, 0.82f * slideAlpha));
        }
    }

    static bool findActiveSubtitle(float t, SubtitleCue& outCue, float& outAlpha) {
        static constexpr SubtitleCue kCues[] = {
            {  1.45f,  5.85f, "CHRONICLE ARCHIVE",
               "Out of pure stillness, twin reels of memory turn across the ages,",
               "summoning the root of time from nothingness.", true },
            {  6.20f, 10.95f, "THE FIRST SEED",
               "Heian Japan, Ancient China, Greece, Mesopotamia, Egypt --",
               "every mortal dynasty blooms through its soaring branches.", true },
            { 16.05f, 19.65f, "ASTRAL CONDUIT",
               "Past fourteen dormant crowns the chronicle leaps onward,",
               "descending into the living realm of Branch 015.", false },
            { 20.05f, 24.75f, "WORLD 015",
               "Arcane sorcery, witches and dragons share the sky with winged guardians,",
               "while shadow entities and Undead legions gather in the rift.", false },
            { 25.75f, 28.45f, "WESTERN CITADEL",
               "At the western bastion wall, Lord Galahad's garrison braces",
               "against an encroaching Undead tide.", true },
            { 28.65f, 33.75f, "LORD GALAHAD",
               "\"Soldiers of the Western Citadel -- we will not wait behind stone!\"",
               "\"Draw steel, march out, and hold back the Undead advance!\"", true }
        };
        for (const auto& c : kCues) {
            if (t >= c.startT && t <= c.endT) {
                float fadeIn  = smooth01(t, c.startT, c.startT + 0.38f);
                float fadeOut = 1.0f - smooth01(t, c.endT - 0.38f, c.endT);
                outAlpha = fadeIn * fadeOut;
                outCue = c;
                return (outAlpha > 0.01f);
            }
        }
        return false;
    }

    void renderCinema2DOverlays(float t, int screenW, int screenH, float globalTime) {
        float w = (float)screenW;
        float h = (float)screenH;
        float sc = std::clamp(h / 720.0f, 0.72f, 1.55f);
        float barH = h * 0.045f;

        // 1) Twin Counter-Scrolling Cinema Filmstrip Reels (0.45s..11.8s)
        if (t >= 0.45f && t < 11.85f) {
            float reelIn  = smooth01(t, 0.45f, 1.55f);
            float reelOut = (t >= 10.65f) ? (1.0f - smooth01(t, 10.65f, 11.85f)) : 1.0f;
            float reelAmt = reelIn * reelOut;
            float stripH = h * 0.165f;
            float topBaseY = barH + 8.0f * sc;
            float topY = lerpF(-stripH - 12.0f, topBaseY, reelIn);
            if (t >= 10.65f) topY = lerpF(topBaseY, -stripH - 12.0f, 1.0f - reelOut);

            float botBaseY = h - barH - 96.0f * sc - stripH;
            float botY = lerpF(h + 12.0f, botBaseY, reelIn);
            if (t >= 10.65f) botY = lerpF(botBaseY, h + 12.0f, 1.0f - reelOut);

            float scrollPx = std::max(0.0f, t - 0.45f) * (108.0f * sc);
            drawFilmstripReel(topY, stripH, scrollPx, 1, reelAmt, screenW);
            drawFilmstripReel(botY, stripH, scrollPx * 1.05f, -1, reelAmt, screenW);
        }

        // 2) Frameless Dropping Title Beneath the Tree: "TREE OF TIME 001" (11.35s..14.95s)
        if (t >= 11.30f && t < 15.05f) {
            float dropU = smooth01(t, 11.35f, 12.40f);
            float bounce = dampedDropEase(std::clamp((t - 11.35f) / 1.15f, 0.0f, 1.0f));
            float fadeOut = (t >= 14.15f) ? (1.0f - smooth01(t, 14.15f, 15.00f)) : 1.0f;
            float a = dropU * fadeOut;
            float targetY = h * 0.675f;
            float curY = lerpF(h * 0.16f, targetY, bounce);

            // Soft wide horizontal scrim highlight + pure shadowed typography (ZERO box)
            UIRenderer::drawRect(w * 0.18f, curY - 4.0f * sc, w * 0.64f, 66.0f * sc,
                                 Color4(0.04f, 0.04f, 0.08f, 0.28f * a), false);
            drawShadowedCenteredString("TREE OF TIME 001", w * 0.5f, curY + 4.0f * sc, 24.0f * sc,
                                       Color4(1.0f, 0.90f, 0.46f, a));
            float ruleW = 300.0f * sc * dropU;
            UIRenderer::drawRect((w - ruleW) * 0.5f, curY + 37.0f * sc, ruleW, 1.6f,
                                 Color4(0.98f, 0.82f, 0.36f, 0.85f * a), false);
            drawShadowedCenteredString("ORIGIN WORLD ARCHIVE", w * 0.5f, curY + 44.0f * sc, 9.6f * sc,
                                       Color4(0.92f, 0.95f, 1.0f, 0.92f * a));
        }

        // 3) Frameless Astral Ticker "TREE OF TIME 001 -> 015" (15.4s..21.2s)
        if (t >= 15.40f && t < 21.30f) {
            float inA = smooth01(t, 15.40f, 15.95f);
            float outA = (t >= 20.00f) ? (1.0f - smooth01(t, 20.00f, 21.20f)) : 1.0f;
            float a = inA * outA;
            float warpProg = smooth01(t, 15.50f, 18.85f);
            int curIdx = std::clamp(1 + (int)std::round(warpProg * 14.0f), 1, 15);
            char titleBuf[64];
            std::snprintf(titleBuf, sizeof(titleBuf), "TREE OF TIME %03d", curIdx);

            float ty = barH + lerpF(52.0f * sc, 26.0f * sc, smooth01(t, ZONE1_END, ZONE1_END + 0.8f));
            drawShadowedCenteredString(titleBuf, w * 0.5f, ty, 22.0f * sc,
                                       (curIdx == 15) ? Color4(0.84f, 0.94f, 1.0f, a) : Color4(1.0f, 0.88f, 0.52f, a));
            float ruleW = 240.0f * sc * inA;
            UIRenderer::drawRect((w - ruleW) * 0.5f, ty + 31.0f * sc, ruleW, 1.5f,
                                 Color4(0.76f, 0.64f, 1.0f, 0.78f * a), false);
            drawShadowedCenteredString(curIdx < 15 ? "ASTRAL SHIFT IN PROGRESS" : "REALM 015: MAGIC, DRAGONS & SHADOWS",
                                       w * 0.5f, ty + 38.0f * sc, 9.2f * sc, Color4(0.88f, 0.92f, 1.0f, 0.90f * a));
        }

        // 4) Frameless Floating Cinema Subtitles Over Soft Bottom Gradient Scrim
        SubtitleCue cue{};
        float subAlpha = 0.0f;
        if (findActiveSubtitle(t, cue, subAlpha)) {
            float scrimTop = h * 0.76f;
            float scrimBot = h - barH;
            constexpr int SCRIM_STEPS = 14;
            float stepH = (scrimBot - scrimTop) / (float)SCRIM_STEPS;
            for (int s = 0; s < SCRIM_STEPS; ++s) {
                float u = (float)(s + 1) / (float)SCRIM_STEPS;
                float bandA = (u * u) * 0.56f * subAlpha;
                UIRenderer::drawRect(0.0f, scrimTop + (float)s * stepH, w, stepH + 1.0f,
                                     Color4(0.02f, 0.02f, 0.04f, bandA), false);
            }

            float baseSubY = scrimBot - 76.0f * sc;
            Color4 spkCol = cue.goldSpeaker
                ? Color4(0.98f, 0.84f, 0.42f, subAlpha)
                : Color4(0.76f, 0.64f, 1.0f, subAlpha);
            drawShadowedCenteredString(cue.speaker, w * 0.5f, baseSubY, 11.5f * sc, spkCol);
            // Subtle flanking thin divider ticks around speaker name
            UIRenderer::drawRect(w * 0.5f - 135.0f * sc, baseSubY + 8.0f * sc, 36.0f * sc, 1.2f,
                                 Color4(spkCol.r, spkCol.g, spkCol.b, 0.55f * subAlpha), false);
            UIRenderer::drawRect(w * 0.5f + 99.0f * sc, baseSubY + 8.0f * sc, 36.0f * sc, 1.2f,
                                 Color4(spkCol.r, spkCol.g, spkCol.b, 0.55f * subAlpha), false);

            drawShadowedCenteredString(cue.line1, w * 0.5f, baseSubY + 23.0f * sc, 13.4f * sc,
                                       Color4(0.98f, 0.98f, 1.0f, subAlpha));
            if (cue.line2 && cue.line2[0] != '\0') {
                drawShadowedCenteredString(cue.line2, w * 0.5f, baseSubY + 46.0f * sc, 13.0f * sc,
                                           Color4(0.92f, 0.94f, 0.98f, subAlpha));
            }
        }

        // 5) Peak-Opaque Seamless Optical Crossfades at Exact Zone Boundaries & Finale
        float wipeAlpha = 0.0f;
        Color4 wipeCol(1.0f, 0.98f, 0.94f, 0.0f);
        if (float b0 = peakBell(t, ZONE0_END, 0.58f); b0 > 0.005f) {
            wipeAlpha = b0;
            wipeCol = Color4(0.99f, 0.97f, 0.92f, wipeAlpha);
        } else if (float b1 = peakBell(t, ZONE1_END, 0.58f); b1 > 0.005f) {
            wipeAlpha = b1;
            wipeCol = Color4(0.90f, 0.86f, 1.0f, wipeAlpha);
        } else if (float b2 = peakBell(t, ZONE2_END, 0.58f); b2 > 0.005f) {
            wipeAlpha = b2;
            wipeCol = Color4(0.06f, 0.06f, 0.10f, wipeAlpha);
        } else if (t >= 33.55f) {
            wipeAlpha = smooth01(t, 33.55f, TOTAL_DURATION);
            wipeCol = Color4(0.98f, 0.96f, 0.90f, wipeAlpha);
        }
        if (wipeAlpha > 0.005f) {
            UIRenderer::drawRect(0.0f, 0.0f, w, h, wipeCol, false);
        }

        // 6) Slim Pure-Black Cinema Letterbox Bars (4.5%) + Minimal Translucent Top-Right Skip Pill
        UIRenderer::drawRect(0.0f, 0.0f, w, barH, Color4(0.01f, 0.01f, 0.02f, 0.98f), false);
        UIRenderer::drawRect(0.0f, h - barH, w, barH, Color4(0.01f, 0.01f, 0.02f, 0.98f), false);

        float hintVis = (skipHintTimer > 0.0f) ? smooth01(skipHintTimer, 0.0f, 0.6f) : 0.0f;
        float pillA = lerpF(0.36f, 0.90f, hintVis);
        float skipW = 132.0f * sc, skipH = 28.0f * sc;
        float skipX = w - skipW - 22.0f * sc;
        float skipY = barH + 12.0f * sc;
        UIRenderer::drawRect(skipX, skipY, skipW, skipH, Color4(0.06f, 0.06f, 0.10f, 0.62f * pillA), true,
                             Color4(0.92f, 0.84f, 0.62f, 0.72f * pillA));
        UIRenderer::drawStringCentered("SKIP >> [ESC]", skipX + skipW * 0.5f, skipY + 7.5f * sc, 9.4f * sc,
                                       Color4(0.98f, 0.96f, 0.90f, pillA));
        (void)globalTime;
    }

    static void gluLookAtCutscene(float eyex, float eyey, float eyez,
                                  float centerx, float centery, float centerz,
                                  float upx, float upy, float upz) {
        Vec3 forward(centerx - eyex, centery - eyey, centerz - eyez);
        forward = forward.normalized();
        Vec3 up(upx, upy, upz);
        Vec3 side(forward.y * up.z - forward.z * up.y,
                  forward.z * up.x - forward.x * up.z,
                  forward.x * up.y - forward.y * up.x);
        side = side.normalized();
        up = Vec3(side.y * forward.z - side.z * forward.y,
                  side.z * forward.x - side.x * forward.z,
                  side.x * forward.y - side.y * forward.x);
        float m[16] = {
            side.x, up.x, -forward.x, 0,
            side.y, up.y, -forward.y, 0,
            side.z, up.z, -forward.z, 0,
            0, 0, 0, 1
        };
        glMultMatrixf(m);
        glTranslatef(-eyex, -eyey, -eyez);
    }
};

} // namespace MedievalTD
