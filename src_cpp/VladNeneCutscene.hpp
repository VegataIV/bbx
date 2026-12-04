#pragma once

#include "Common.hpp"
#include "Renderer3D.hpp"
#include "Models.hpp"
#include "Audio.hpp"
#include "UI.hpp"
#include "GlbCharacterLoader.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace MedievalTD {

// ============================================================================
// CINEMATIC 3D CUTSCENE: STAGE 5-20 — VLADRIK POSSESSES RABBIT-KIN NENE
// Triggered ONLY when Vampire Lord Vladrik's HP hits 0 on Stage 5-20 while
// allied HeroChronoTraveler (Nene) is alive on the battlefield.
// ============================================================================
class VladNeneCutsceneView {
public:
    float timer = 0.0f;
    static constexpr float TOTAL_DURATION = 35.5f;
    bool finished = false;
    bool beatAudioPlayed[10]{};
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

    bool camInitialized = false;
    Vec3 curCamEye{ -18.0f, 34.0f, 72.0f };
    Vec3 curCamTgt{ 0.0f, 11.0f, 0.0f };
    float curFov = 36.0f;
    float curCamRoll = 0.0f;
    float lastRenderGlobalT = -1.0f;
    SmoothPoseState vladPoseState{};
    SmoothPoseState nenePoseState{};

    struct BeatInfo {
        float startT;
        float endT;
        std::string speaker;
        std::string line1;
        std::string line2;
        bool enemyAccent;
    };

    void start(SoundSynthesizer* audio = nullptr) {
        timer = 0.0f;
        finished = false;
        smoothDt = 0.016f;
        skipHintTimer = 3.5f;
        camInitialized = false;
        lastRenderGlobalT = -1.0f;
        vladPoseState.reset();
        nenePoseState.reset();
        for (bool& b : beatAudioPlayed) b = false;
        if (audio) {
            audio->playSwordSlash();
        }
    }

    static int getBeatIndex(float t) {
        if (t < 3.0f)  return 0; // Arrow hits Vladrik
        if (t < 6.0f)  return 1; // 5 Knights advance + Archers draw bows afar
        if (t < 10.0f) return 2; // Nene advances with K-Spades -> Vlad emits blinding smoke
        if (t < 14.0f) return 3; // Inside smoke: Vlad rushes to Nene & hypnotizes her with his eyes
        if (t < 17.6f) return 4; // Steps behind Nene -> bites shoulder draining blood -> unfocused eyes
        if (t < 20.5f) return 5; // Pries mouth open -> enters inside her -> body collapses to ground
        if (t < 25.0f) return 6; // Smoke clears -> Knights rush over -> Vlad answers in Nene's voice
        if (t < 28.4f) return 7; // Knights march back to castle -> Vlad slaughters 3 Knights
        if (t < 32.2f) return 8; // Wicked fanged smile -> smoke vortex morphs her into VladNene.vrm
        return 9;                // VladNene spreads bat wings and flies away
    }

    void update(float dt, SoundSynthesizer* audio = nullptr) {
        if (finished) return;
        float clampedDt = std::clamp(dt, 0.001f, 0.05f);
        smoothDt = lerpF(smoothDt, clampedDt, 0.35f);
        timer += smoothDt;
        if (skipHintTimer > 0.0f) {
            skipHintTimer = std::max(0.0f, skipHintTimer - smoothDt);
        }

        // One-shot synchronized SFX / Voice cues per dramatic beat
        if (timer >= 1.02f && !beatAudioPlayed[0]) {
            beatAudioPlayed[0] = true;
            if (audio) audio->playExplosion();
        }
        if (timer >= 8.05f && !beatAudioPlayed[2]) {
            beatAudioPlayed[2] = true;
            if (audio) { audio->playMagic(); audio->playWarHorn(); }
        }
        if (timer >= 10.40f && !beatAudioPlayed[3]) {
            beatAudioPlayed[3] = true;
            if (audio) audio->playMagic();
        }
        if (timer >= 15.65f && !beatAudioPlayed[4]) {
            beatAudioPlayed[4] = true;
            if (audio) { audio->playChronoVoiceFall(); audio->playSwordSlash(); }
        }
        if (timer >= 18.20f && !beatAudioPlayed[5]) {
            beatAudioPlayed[5] = true;
            if (audio) audio->playMagic();
        }
        if (timer >= 22.85f && !beatAudioPlayed[6]) {
            beatAudioPlayed[6] = true;
            if (audio) audio->playChronoVoiceGiggle();
        }
        if (timer >= 26.20f && !beatAudioPlayed[7]) {
            beatAudioPlayed[7] = true;
            if (audio) { audio->playSwordSlash(); audio->playExplosion(); }
        }
        if (timer >= 29.85f && !beatAudioPlayed[8]) {
            beatAudioPlayed[8] = true;
            if (audio) audio->playMagic();
        }
        if (timer >= 32.35f && !beatAudioPlayed[9]) {
            beatAudioPlayed[9] = true;
            if (audio) { audio->playVladVoicePhase2(); audio->playWarHorn(); }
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
        float t = timer;
        int beat = getBeatIndex(t);
        float renderDt = (lastRenderGlobalT >= 0.0f) ? std::clamp(globalTime - lastRenderGlobalT, 0.001f, 0.05f) : 0.016f;
        lastRenderGlobalT = globalTime;

        // =====================================================================
        // DYNAMIC CRITICALLY-DAMPED CAMERA & FOV CHOREOGRAPHY ACROSS 10 BEATS
        // =====================================================================
        Vec3 tgtEye(-18.0f, 34.0f, 72.0f);
        Vec3 tgtTgt(0.0f, 11.0f, 0.0f);
        float tgtFov = 36.0f;
        float tgtRoll = 0.0f;
        float shake = 0.0f;

        if (t < 3.0f) {
            float u = smooth01(t, 0.25f, 1.15f);
            tgtEye = Vec3(-34.0f + u * 44.0f, 22.0f - u * 4.0f, 44.0f - u * 12.0f);
            tgtTgt = Vec3(-12.0f + u * 34.0f, 12.5f, 0.0f);
            tgtFov = lerpF(38.0f, 34.0f, u);
            if (t >= 1.00f && t <= 1.65f) shake = (1.65f - t) * 2.1f;
        } else if (t < 6.0f) {
            float u = smooth01(t, 3.0f, 6.0f);
            tgtEye = Vec3(-26.0f + u * 16.0f, 36.0f, 78.0f - u * 8.0f);
            tgtTgt = Vec3(-8.0f + u * 14.0f, 10.5f, 0.0f);
            tgtFov = 42.0f;
        } else if (t < 10.0f) {
            float u = smooth01(t, 6.0f, 8.2f);
            float smkZoom = smooth01(t, 8.0f, 9.8f);
            tgtEye = Vec3(-16.0f + u * 22.0f - smkZoom * 6.0f, 24.0f + smkZoom * 10.0f, 46.0f + smkZoom * 18.0f);
            tgtTgt = Vec3(-4.0f + u * 18.0f, 12.0f, 1.0f);
            tgtFov = lerpF(36.0f, 44.0f, smkZoom);
            if (t >= 8.0f && t <= 8.7f) shake = (8.7f - t) * 2.0f;
        } else if (t < 14.0f) {
            float u = smooth01(t, 10.0f, 11.4f);
            tgtEye = Vec3(11.5f + u * 1.5f, 18.5f, 24.0f - u * 5.0f);
            tgtTgt = Vec3(11.8f, 14.8f, 1.5f);
            tgtFov = lerpF(33.0f, 28.0f, u);
            tgtRoll = 1.8f * std::sin(globalTime * 1.2f);
        } else if (t < 17.6f) {
            float u = smooth01(t, 14.0f, 16.2f);
            float eyeZoom = smooth01(t, 16.0f, 17.5f);
            tgtEye = Vec3(9.0f + eyeZoom * 6.0f, 18.5f - eyeZoom * 1.2f, 22.0f - u * 4.0f - eyeZoom * 8.5f);
            tgtTgt = Vec3(7.2f + eyeZoom * 2.3f, 14.5f + eyeZoom * 1.5f, 1.5f);
            tgtFov = lerpF(32.0f, 26.0f, eyeZoom);
            tgtRoll = -2.4f * eyeZoom;
            if (t >= 15.6f && t <= 16.2f) shake = 0.8f;
        } else if (t < 20.5f) {
            float u = smooth01(t, 17.6f, 20.2f);
            tgtEye = Vec3(14.0f - u * 4.0f, 19.5f - u * 3.5f, 22.0f + u * 10.0f);
            tgtTgt = Vec3(8.5f, 13.5f - u * 9.5f, 1.5f);
            tgtFov = 34.0f;
        } else if (t < 25.0f) {
            float u = smooth01(t, 20.5f, 23.2f);
            tgtEye = Vec3(6.0f + u * 6.0f, 22.0f, 44.0f - u * 10.0f);
            tgtTgt = Vec3(6.0f, 9.5f + u * 3.0f, 1.0f);
            tgtFov = 36.0f;
        } else if (t < 28.4f) {
            float u = smooth01(t, 25.0f, 26.8f);
            tgtEye = Vec3(-12.0f - u * 10.0f, 30.0f, 62.0f);
            tgtTgt = Vec3(-6.0f - u * 6.0f, 11.0f, 0.0f);
            tgtFov = lerpF(38.0f, 44.0f, smooth01(t, 26.0f, 26.8f));
            tgtRoll = (t >= 26.1f && t <= 27.1f) ? 3.2f * std::sin((t - 26.1f) * 8.0f) : 0.0f;
            if (t >= 26.2f && t <= 27.1f) shake = (27.1f - t) * 2.8f;
        } else if (t < 32.2f) {
            float morphPull = smooth01(t, 29.8f, 31.8f);
            float orbit = smooth01(t, 29.0f, 32.2f);
            tgtEye = Vec3(6.8f + morphPull * 17.0f + std::sin(orbit * 2.2f) * 4.0f,
                          17.8f + morphPull * 3.2f,
                          14.5f + morphPull * 24.0f);
            tgtTgt = Vec3(0.5f, 16.0f - morphPull * 2.4f, 0.0f);
            tgtFov = lerpF(27.0f, 39.0f, morphPull);
            tgtRoll = -2.0f * std::sin(orbit * 3.14159f);
            if (t >= 30.6f && t <= 31.35f) shake = (31.35f - t) * 2.2f;
        } else {
            float u = smooth01(t, 32.2f, 35.5f);
            tgtEye = Vec3(8.0f + u * 18.0f, 18.0f + u * 14.0f, 48.0f + u * 16.0f);
            tgtTgt = Vec3(u * 48.0f, 14.0f + u * 40.0f, 0.0f);
            tgtFov = lerpF(39.0f, 46.0f, u);
        }

        if (!camInitialized) {
            curCamEye = tgtEye;
            curCamTgt = tgtTgt;
            curFov = tgtFov;
            curCamRoll = tgtRoll;
            camInitialized = true;
        } else {
            float camK = 1.0f - std::exp(-5.8f * renderDt);
            curCamEye = Vec3::lerp(curCamEye, tgtEye, camK);
            curCamTgt = Vec3::lerp(curCamTgt, tgtTgt, camK);
            curFov    = lerpF(curFov, tgtFov, camK);
            curCamRoll = lerpF(curCamRoll, tgtRoll, camK);
        }

        // Full-bleed viewport with minimal 4.5% cinema letterbox bars
        glViewport(0, 0, screenW, screenH);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        float aspect = (float)screenW / (float)std::max(1, screenH);
        float zNear = 1.5f, zFar = 380.0f;
        float fH = std::tan((curFov * 0.5f) * 3.14159265f / 180.0f) * zNear;
        float fW = fH * aspect;
        glFrustum(-fW, fW, -fH, fH, zNear, zFar);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        if (std::abs(curCamRoll) > 0.02f) {
            glRotatef(curCamRoll, 0.0f, 0.0f, 1.0f);
        }

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);
        glDisable(GL_LIGHT4);
        glShadeModel(GL_SMOOTH);

        float microDriftX = std::sin(globalTime * 1.15f) * 0.14f;
        float microDriftY = std::cos(globalTime * 0.88f) * 0.10f;
        float sx = (shake > 0.01f) ? std::sin(globalTime * 54.0f) * shake : 0.0f;
        float sy = (shake > 0.01f) ? std::cos(globalTime * 67.0f) * shake * 0.7f : 0.0f;
        gluLookAtCutscene(
            curCamEye.x + sx + microDriftX, curCamEye.y + sy + microDriftY, curCamEye.z,
            curCamTgt.x + sx * 0.4f, curCamTgt.y + sy * 0.4f, curCamTgt.z,
            0.0f, 1.0f, 0.0f
        );

        // Blood-Moon Act V Dramatic Lighting
        glEnable(GL_LIGHT0);
        float amb0[] = { 0.28f, 0.24f, 0.30f, 1.0f };
        float dif0[] = { 0.92f, 0.74f, 0.78f, 1.0f };
        float spec0[] = { 0.38f, 0.32f, 0.36f, 1.0f };
        float pos0[] = { 18.0f, 52.0f, 45.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, amb0);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, dif0);
        glLightfv(GL_LIGHT0, GL_SPECULAR, spec0);
        glLightfv(GL_LIGHT0, GL_POSITION, pos0);

        glEnable(GL_LIGHT1);
        float amb1[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float dif1[] = { 0.78f, 0.14f, 0.26f, 1.0f };
        float pos1[] = { -35.0f, 34.0f, -38.0f, 1.0f };
        glLightfv(GL_LIGHT1, GL_AMBIENT, amb1);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, dif1);
        glLightfv(GL_LIGHT1, GL_POSITION, pos1);

        // =====================================================================
        // 1. ENVIRONMENT: STAGE 5-20 BATTLEFIELD, CASTLE WALL WEST & BLOOD MOON
        // =====================================================================
        drawEnvironment(globalTime);

        // =====================================================================
        // 2. SUPPORTING ACTORS: 2 REMOTE LONGBOW ARCHERS + 5 KNIGHTS
        // =====================================================================
        // 2A. Two Distant Archers (standing at X=-40, Z=±11 aiming bows forward!)
        for (int a = 0; a < 2; ++a) {
            float az = (a == 0) ? -11.5f : 11.5f;
            float ax = -40.0f;
            float rotY = (t >= 26.8f) ? 165.0f : 0.0f; // Spin in panic after 3 knights fall
            bool drawAim = (t >= 0.4f && t < 26.8f);
            glPushMatrix();
            glTranslatef(ax, 0.0f, az);
            glRotatef(rotY, 0.0f, 1.0f, 0.0f);
            ModelDrawer::drawSpecialistDefender(UnitType::LongbowSniper, globalTime, drawAim ? 0.82f : 0.0f, false);
            glPopMatrix();
        }

        // Flying Arrow at Beat 0 (0.25..1.05s) hitting Vladrik
        if (t >= 0.25f && t < 1.08f) {
            float au = smooth01(t, 0.25f, 1.05f);
            float arrowX = -38.0f + au * 58.6f;
            float arrowY = 14.5f + std::sin(au * 3.14159265f) * 4.5f;
            drawArrowProp(arrowX, arrowY, 0.0f, -std::cos(au * 3.14159f) * 8.0f);
        }

        // 2B. Five Normal Knights
        for (int k = 0; k < 5; ++k) {
            float baseZ = -13.0f + (float)k * 6.5f;
            float kx = -24.0f;
            float kz = baseZ;
            float kRotY = 0.0f;
            bool kMove = false;
            float kSwing = 0.0f;
            bool isDeadKnight = (k >= 2 && t >= 26.25f + (float)(k - 2) * 0.14f);

            if (t < 3.0f) {
                kx = -28.0f;
                kMove = false;
            } else if (t < 6.0f) {
                float u = smooth01(t, 3.0f, 5.8f);
                kx = -28.0f + u * 24.0f + ((k % 2 == 0) ? 1.8f : -1.2f);
                kMove = (u < 0.98f);
            } else if (t < 8.1f) {
                kx = -4.0f + ((k % 2 == 0) ? 1.8f : -1.2f);
            } else if (t < 20.5f) {
                // Blinded recoil backward during Vlad's crimson smoke screen
                float reco = smooth01(t, 8.1f, 9.2f);
                kx = -4.0f - reco * 9.0f;
                kz = baseZ + std::sin(globalTime * 5.0f + (float)k) * 0.6f;
                kSwing = 0.35f; // shields up defensively
            } else if (t < 25.0f) {
                // Smoke clears -> 5 Knights rush right up around Nene at X=+8.5!
                float u = smooth01(t, 20.5f, 22.0f);
                float destX = (k < 3) ? (0.5f + (float)k * 1.4f) : (13.0f + (float)(k - 3) * 1.5f);
                float destZ = -5.5f + (float)k * 2.8f;
                kx = lerpF(-13.0f, destX, u);
                kz = lerpF(baseZ, destZ, u);
                kRotY = (k >= 3) ? 180.0f : 0.0f; // Face toward Nene at X=+8.5
                kMove = (u < 0.98f);
            } else if (t < 28.4f) {
                // Knights turn toward Castle Wall (West, -X, rotY=180) thinking they won!
                float u = smooth01(t, 25.0f, 27.2f);
                float startX = (k < 3) ? (0.5f + (float)k * 1.4f) : (13.0f + (float)(k - 3) * 1.5f);
                float walkX = startX - u * 26.0f;
                kx = isDeadKnight ? std::max(walkX, startX - 18.0f) : walkX;
                kz = -5.5f + (float)k * 2.8f;
                kRotY = (t >= 26.8f && !isDeadKnight) ? 0.0f : 180.0f; // 2 survivors whip around in terror!
                kMove = (t < 26.4f);
            } else {
                // Stay collapsed / panicked survivors during finale transformation
                float startX = (k < 3) ? (0.5f + (float)k * 1.4f) : (13.0f + (float)(k - 3) * 1.5f);
                kx = isDeadKnight ? (startX - 18.0f) : -22.0f;
                kz = -5.5f + (float)k * 2.8f;
                kRotY = 0.0f;
            }

            glPushMatrix();
            if (isDeadKnight) {
                float deadFade = smooth01(t, 26.25f + (float)(k - 2) * 0.14f, 26.65f + (float)(k - 2) * 0.14f);
                // Blood puddle on dirt under slain knight
                glPushMatrix();
                glTranslatef(kx, 0.14f, kz);
                Renderer3D::drawCylinder(5.2f * deadFade, 5.4f * deadFade, 0.16f, 16, Color4(0.55f, 0.04f, 0.08f, 0.90f));
                glPopMatrix();

                glTranslatef(kx, 1.4f * deadFade, kz);
                glRotatef(kRotY, 0.0f, 1.0f, 0.0f);
                glRotatef(-88.0f * deadFade, 0.0f, 0.0f, 1.0f);
                ModelDrawer::drawKnight(globalTime, 0.0f, false, 1.0f);
            } else {
                glTranslatef(kx, 0.0f, kz);
                glRotatef(kRotY, 0.0f, 1.0f, 0.0f);
                ModelDrawer::drawKnight(globalTime + (float)k * 0.7f, kSwing, kMove, 1.0f);
            }
            glPopMatrix();
        }

        // =====================================================================
        // 3. LORD VLADRIK (VrmSlot::VladForm1) BEFORE ENTERING NENE'S MOUTH
        // =====================================================================
        if (t < 19.45f) {
            float vx = 22.0f;
            float vy = 0.0f;
            float vz = 0.0f;
            float vRotY = 180.0f;
            float vScale = 1.18f;
            bool vMoving = false;
            float vLean = 0.0f;
            float vShL = 12.0f, vShR = 16.0f, vElbL = 36.0f, vElbR = 36.0f;
            float vAngry = 0.85f, vAa = 0.0f;

            if (t < 1.05f) {
                vx = 22.0f;
                vLean = 6.0f;
            } else if (t < 8.0f) {
                // Arrow hit -> drops to wounded staggered crouch
                float stagger = smooth01(t, 1.05f, 1.45f);
                vy = -2.2f * stagger;
                vLean = 26.0f * stagger;
                vShL = 22.0f; vElbL = 74.0f;
                vShR = 18.0f; vElbR = 68.0f;
            } else if (t < 10.0f) {
                // Unleashes blinding crimson smoke blast
                float u = smooth01(t, 8.0f, 8.6f);
                vy = -2.2f * (1.0f - u);
                vLean = -8.0f * u;
                vShL = -40.0f * u; vShR = -40.0f * u;
                vElbL = 15.0f; vElbR = 15.0f;
                vAngry = 1.0f;
            } else if (t < 14.0f) {
                // Runs right up to Nene at X=+14.5 & locks hypnotic crimson gaze
                float u = smooth01(t, 10.0f, 11.2f);
                vx = lerpF(22.0f, 14.5f, u);
                vz = lerpF(0.0f, 1.5f, u);
                vMoving = (u < 0.96f);
                vLean = -6.0f;
                vShL = 26.0f; vElbL = 55.0f;
                vShR = 26.0f; vElbR = 55.0f;
                vAngry = 1.0f;
            } else if (t < 15.6f) {
                // Steps smoothly in an arc behind Nene's back (X=+3.6, Z=+1.5 facing +X)!
                float u = smooth01(t, 14.0f, 15.6f);
                float ang = u * 3.14159265f;
                vx = 9.0f + std::cos(ang) * 5.5f;
                vz = 1.5f - std::sin(ang) * 5.2f;
                vRotY = 180.0f + u * 180.0f; // rotates cleanly from -X toward +X behind Nene
                vMoving = true;
            } else if (t < 17.6f) {
                // Leans forward & bites Nene's shoulder draining blood!
                float bite = smooth01(t, 15.6f, 16.2f);
                vx = 3.6f + bite * 2.0f;
                vz = 1.5f;
                vRotY = 0.0f; // +X facing her back!
                vLean = 32.0f * bite;
                vShL = 54.0f; vElbL = 42.0f;
                vShR = 54.0f; vElbR = 42.0f;
                vAngry = 1.0f;
                vAa = 0.88f * bite;
            } else {
                // Pries Nene's mouth open -> shrinks into crimson vortex inside her mouth!
                float pry = smooth01(t, 17.6f, 18.25f);
                float dive = smooth01(t, 18.35f, 19.45f);
                vx = lerpF(5.5f, 9.6f, dive);
                vy = dive * 13.5f;
                vz = 1.5f;
                vRotY = 0.0f;
                vScale = lerpF(1.18f, 0.08f, dive);
                vLean = 12.0f - dive * 20.0f;
                vShL = 68.0f * pry; vShR = 68.0f * pry;
                vElbL = 22.0f; vElbR = 22.0f;
                vAngry = 1.0f;
                vAa = 0.95f;
            }

            if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(VrmSlot::VladForm1)) {
                float breath = std::sin(globalTime * 2.5f);
                float headPitchT = (t >= 15.6f && t < 17.6f) ? 18.0f : (breath * 1.5f);
                blendPoseState(vladPoseState, renderDt, vx, vy, vz, vRotY,
                               vLean + breath * 1.4f, 0.0f, headPitchT, 0.0f,
                               vShL, vShR, -10.0f, 10.0f, vElbL, vElbR, 0.2f);
                VrmBoneMat34 M[(int)AnimeBodyPart::Count];
                auto bp = ModelDrawer::computeBipedalPose(globalTime, 0.0f, vMoving, 6.4f, 0.0f);
                GlbCharacterRegistry::buildPoseMatrices(
                    *VM,
                    breath * 2.0f, vladPoseState.lean,
                    vladPoseState.headYaw, vladPoseState.headPitch, vladPoseState.headRoll,
                    vladPoseState.shL, vladPoseState.shRollL, vladPoseState.elbL,
                    vladPoseState.shR, vladPoseState.shRollR, vladPoseState.elbR,
                    bp.hipL, bp.kneeL, bp.hipR, bp.kneeR,
                    M, 1.0f);
                float expr[(int)VrmExpr::Count]{};
                expr[(int)VrmExpr::Angry] = vAngry;
                expr[(int)VrmExpr::Aa]    = vAa;

                glPushMatrix();
                glTranslatef(vladPoseState.x, vladPoseState.y, vladPoseState.z);
                glRotatef(vladPoseState.rotY, 0.0f, 1.0f, 0.0f);
                glScalef(vScale, vScale, vScale);
                Renderer3D::setMaterial(0.14f, 0.10f, 0.14f, 20.0f);
                GlbCharacterRegistry::instance().drawVrmSlotSkinned(VrmSlot::VladForm1, M, expr, 0.2f, globalTime);

                // Embedded arrow sticking out of Vladrik's chest from 1.05s..8.0s
                if (t >= 1.05f && t < 8.0f) {
                    glPushMatrix();
                    glTranslatef(1.2f, 13.0f, 0.0f);
                    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
                    drawArrowProp(0.0f, 0.0f, 0.0f, -12.0f);
                    glPopMatrix();
                }

                // Twin crimson eye hypnosis glow + rays projecting into Nene's face (Beat 3)
                if (t >= 10.8f && t < 14.0f) {
                    float eyeGlow = smooth01(t, 10.8f, 11.4f);
                    for (int side : { -1, 1 }) {
                        glPushMatrix();
                        glTranslatef(1.05f, 15.9f, (float)side * 0.36f);
                        Renderer3D::setEmissive(Color4(1.0f, 0.08f, 0.16f), 1.4f);
                        Renderer3D::drawSphere(0.18f * eyeGlow, 8, 8, Color4(1.0f, 0.12f, 0.22f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                }
                glPopMatrix();
            }
        }

        // Hypnosis Crimson Gaze Rays & Concentric Trance Rings (Beat 3)
        if (t >= 11.1f && t < 14.0f) {
            drawHypnosisBeams(Vec3(13.2f, 16.5f, 1.5f), Vec3(9.6f, 16.0f, 1.5f), globalTime);
        }

        // Blood Siphon Droplets during Shoulder Bite (Beat 4)
        if (t >= 15.8f && t < 17.6f) {
            drawBloodDrainStream(Vec3(8.5f, 13.5f, 1.5f), Vec3(5.8f, 15.2f, 1.5f), globalTime);
        }

        // =====================================================================
        // 4. RABBIT-KIN NENE -> MORPHS INTO VLADNENE.VRM & FLIES AWAY
        // =====================================================================
        {
            bool useVladNeneMesh = (t >= 30.80f);
            VrmSlot neneSlot = useVladNeneMesh ? VrmSlot::VladNene : VrmSlot::ChronoNene;

            float nx = 8.5f, ny = 0.0f, nz = 1.5f, nRotY = 0.0f;
            float nDropFlat = 0.0f;
            bool nMoving = false;
            float nLean = 0.0f;
            float nShL = 8.0f, nElbL = 18.0f, nShR = 10.0f, nElbR = 20.0f;
            float nHeadPitch = 0.0f, nHeadRoll = 0.0f, nHeadYaw = 0.0f;
            float nExpr[(int)VrmExpr::Count]{};
            bool drawCardInHand = false;
            float droppedCardTimer = 0.0f;
            bool drawUnfocusedEyes = false;
            bool drawFangedGrin = false;

            if (t < 6.0f) {
                nx = -42.0f; // Off-stage until Beat 2
            } else if (t < 8.15f) {
                // Nene advances swiftly from far West holding K-Spades raised!
                float u = smooth01(t, 6.0f, 8.15f);
                nx = lerpF(-36.0f, 8.5f, u);
                nMoving = (u < 0.96f);
                nLean = -8.0f;
                nShR = 78.0f; nElbR = 34.0f; // Raised striking hand with K-Spades!
                nShL = 22.0f; nElbL = 44.0f;
                nExpr[(int)VrmExpr::Angry] = 0.72f;
                drawCardInHand = true;
            } else if (t < 10.0f) {
                // Blinded by Vlad's sudden crimson smoke screen!
                nx = 8.5f;
                nShL = 55.0f; nElbL = 75.0f; // arms raised shielding eyes
                nShR = 50.0f; nElbR = 70.0f;
                nExpr[(int)VrmExpr::Surprised] = 0.85f;
                drawCardInHand = true;
            } else if (t < 14.0f) {
                // Hypnotized eye-to-eye: freezes, drops K-Spades card!
                nx = 8.5f;
                float d = smooth01(t, 11.4f, 12.2f);
                nShR = lerpF(50.0f, 4.0f, d); nElbR = lerpF(70.0f, 12.0f, d);
                nShL = lerpF(55.0f, 4.0f, d); nElbL = lerpF(75.0f, 12.0f, d);
                nExpr[(int)VrmExpr::Surprised] = 1.0f - d * 0.5f;
                nExpr[(int)VrmExpr::Relaxed]   = d * 0.75f;
                if (t < 11.6f) drawCardInHand = true;
                else droppedCardTimer = t - 11.6f;
            } else if (t < 17.6f) {
                // Bitten on shoulder from behind -> eyes lose all focus!
                nx = 8.5f;
                float pain = smooth01(t, 15.6f, 16.5f);
                nHeadPitch = -14.0f * pain;
                nHeadRoll  = 16.0f * pain;
                nShL = 2.0f; nShR = 2.0f; nElbL = 8.0f; nElbR = 8.0f;
                nExpr[(int)VrmExpr::Relaxed] = 0.65f;
                nExpr[(int)VrmExpr::Sad]     = 0.55f * pain;
                if (t >= 15.8f) drawUnfocusedEyes = true;
            } else if (t < 20.5f) {
                // Mouth forced wide open -> Vlad dives inside -> Nene collapses flat onto the ground!
                nx = 8.5f;
                float pry = smooth01(t, 17.6f, 18.2f);
                float enter = smooth01(t, 18.3f, 19.1f);
                nDropFlat = smooth01(t, 19.15f, 19.85f);
                nHeadPitch = -24.0f * pry * (1.0f - nDropFlat);
                nExpr[(int)VrmExpr::Aa] = (1.0f - nDropFlat) * pry;
                nExpr[(int)VrmExpr::Relaxed] = 0.70f;
                drawUnfocusedEyes = true;
                (void)enter;
            } else if (t < 25.0f) {
                // Knights ask after her -> slowly gets up off ground -> fake Nene smile & cheerful reply!
                nx = 8.5f;
                nDropFlat = 1.0f - smooth01(t, 21.4f, 22.5f);
                float talk = smooth01(t, 22.6f, 24.8f);
                nRotY = 180.0f * smooth01(t, 22.3f, 22.9f); // turns cleanly toward waiting Knights
                nShL = 24.0f * talk; nElbL = 52.0f * talk; // cute wave/reassurance gesture
                nShR = 28.0f * talk; nElbR = 56.0f * talk;
                nHeadRoll = 11.0f * std::sin(globalTime * 2.2f) * talk;
                nExpr[(int)VrmExpr::Happy] = 0.88f * talk;
                nExpr[(int)VrmExpr::Aa]    = (talk > 0.1f) ? (0.28f + 0.25f * std::abs(std::sin(globalTime * 11.0f))) : 0.0f;
                if (nDropFlat > 0.2f) drawUnfocusedEyes = true;
            } else if (t < 28.4f) {
                // Knights walk West thinking they won -> Vlad dashes forward & slays 3 Knights!
                float dash = smooth01(t, 25.8f, 26.55f);
                nx = lerpF(8.5f, -4.5f, dash);
                nz = lerpF(1.5f, 0.0f, dash);
                nRotY = 180.0f;
                nMoving = (dash > 0.02f && dash < 0.96f);
                nLean = -14.0f * smooth01(t, 25.8f, 26.8f);
                nShR = 72.0f * smooth01(t, 26.0f, 26.6f);
                nShL = 52.0f * smooth01(t, 26.0f, 26.6f);
                nExpr[(int)VrmExpr::Angry] = 0.92f;
                nExpr[(int)VrmExpr::Happy] = 0.45f;
            } else if (t < 32.2f) {
                // Close-up sinister fanged grin -> transformation smoke morphs into VladNene.vrm!
                nx = -4.5f + smooth01(t, 28.4f, 29.5f) * 5.0f;
                nz = 0.0f;
                nRotY = lerpF(180.0f, -90.0f, smooth01(t, 28.4f, 29.0f)); // Look toward camera for dramatic grin reveal!
                nHeadYaw = 8.0f * std::sin(globalTime * 1.8f);
                nExpr[(int)VrmExpr::Angry] = 0.88f;
                nExpr[(int)VrmExpr::Happy] = 0.72f;
                nExpr[(int)VrmExpr::Aa]    = (t < 30.8f) ? 0.68f : 0.22f;
                nShL = 22.0f + smooth01(t, 30.8f, 32.0f) * 28.0f;
                nShR = 26.0f + smooth01(t, 30.8f, 32.0f) * 28.0f;
                nElbL = 48.0f; nElbR = 48.0f;
                if (!useVladNeneMesh) drawFangedGrin = true;
            } else {
                // Spreads bat wings & flies up and East into the crimson night!
                float fly = smooth01(t, 32.2f, 35.5f);
                nx = 0.5f + fly * 88.0f;
                ny = 2.0f + std::pow(fly, 1.25f) * 58.0f;
                nz = std::sin(fly * 4.5f) * 6.0f;
                nRotY = 0.0f;
                nLean = -24.0f * smooth01(t, 32.2f, 33.2f);
                nShL = 32.0f + std::sin(globalTime * 5.5f) * 14.0f;
                nShR = 32.0f + std::sin(globalTime * 5.5f) * 14.0f;
                nElbL = 55.0f; nElbR = 55.0f;
                nExpr[(int)VrmExpr::Angry] = 0.80f;
                nExpr[(int)VrmExpr::Happy] = 0.60f;
            }

            if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(neneSlot)) {
                float breath = std::sin(globalTime * 2.4f);
                float nRollL = useVladNeneMesh ? -14.0f : -6.0f;
                float nRollR = useVladNeneMesh ?  14.0f :  6.0f;
                float nGripT = drawCardInHand ? 0.92f : 0.2f;
                blendPoseState(nenePoseState, renderDt, nx, ny + nDropFlat * 1.15f, nz, nRotY,
                               nLean + breath * 1.3f, nHeadYaw, nHeadPitch, nHeadRoll,
                               nShL, nShR, nRollL, nRollR, nElbL, nElbR, nGripT);
                VrmBoneMat34 M[(int)AnimeBodyPart::Count];
                auto bp = ModelDrawer::computeBipedalPose(globalTime, 0.0f, nMoving, 6.8f, 0.0f);
                float hipL = useVladNeneMesh ? (18.0f + breath * 2.5f) : bp.hipL;
                float kneeL = useVladNeneMesh ? (-26.0f - breath * 2.5f) : bp.kneeL;
                float hipR = useVladNeneMesh ? (6.0f - breath * 2.0f) : bp.hipR;
                float kneeR = useVladNeneMesh ? (-16.0f + breath * 2.0f) : bp.kneeR;

                GlbCharacterRegistry::buildPoseMatrices(
                    *VM,
                    breath * 2.2f, nenePoseState.lean,
                    nenePoseState.headYaw, nenePoseState.headPitch, nenePoseState.headRoll,
                    nenePoseState.shL, nenePoseState.shRollL, nenePoseState.elbL,
                    nenePoseState.shR, nenePoseState.shRollR, nenePoseState.elbR,
                    hipL, kneeL, hipR, kneeR,
                    M, 1.0f);

                glPushMatrix();
                glTranslatef(nenePoseState.x, nenePoseState.y, nenePoseState.z);
                glRotatef(nenePoseState.rotY, 0.0f, 1.0f, 0.0f);
                glRotatef(-88.0f * nDropFlat, 0.0f, 0.0f, 1.0f); // Body collapsed flat on the dirt!
                float sc = useVladNeneMesh ? 1.24f : 1.10f;
                glScalef(sc, sc, sc);
                Renderer3D::setMaterial(0.14f, 0.12f, 0.14f, 20.0f);
                GlbCharacterRegistry::instance().drawVrmSlotSkinned(neneSlot, M, nExpr, nenePoseState.grip, globalTime);

                // Held King of Spades (K♠) card in raised right hand during Beat 2
                if (drawCardInHand) {
                    auto mulPt = [](const VrmBoneMat34& B, const Vec3& p) -> Vec3 {
                        return Vec3(B.m[0]*p.x + B.m[1]*p.y + B.m[2]*p.z + B.m[3],
                                    B.m[4]*p.x + B.m[5]*p.y + B.m[6]*p.z + B.m[7],
                                    B.m[8]*p.x + B.m[9]*p.y + B.m[10]*p.z + B.m[11]);
                    };
                    Vec3 handR_W = mulPt(M[(int)AnimeBodyPart::ArmRF], VM->shPivotR + VM->elOffR + Vec3(0.02f, -0.22f, 2.65f));
                    glPushMatrix();
                    glTranslatef(handR_W.x + 0.55f, handR_W.y + 0.45f, handR_W.z);
                    glRotatef(82.0f, 0.0f, 0.0f, 1.0f);
                    glRotatef(20.0f, 0.0f, 1.0f, 0.0f);
                    ModelDrawer::drawKingOfSpadesCard(3.8f, 2.55f);
                    glPopMatrix();
                }

                // Vacant Unfocused Eye Overlay ("mắt cô ấy mất tiêu cự")
                if (drawUnfocusedEyes) {
                    auto mulPt = [](const VrmBoneMat34& B, const Vec3& p) -> Vec3 {
                        return Vec3(B.m[0]*p.x + B.m[1]*p.y + B.m[2]*p.z + B.m[3],
                                    B.m[4]*p.x + B.m[5]*p.y + B.m[6]*p.z + B.m[7],
                                    B.m[8]*p.x + B.m[9]*p.y + B.m[10]*p.z + B.m[11]);
                    };
                    for (int side : { -1, 1 }) {
                        Vec3 eyeW = mulPt(M[(int)AnimeBodyPart::Head], Vec3(1.06f, 16.22f, (float)side * 0.34f));
                        glPushMatrix();
                        glTranslatef(eyeW.x, eyeW.y, eyeW.z);
                        Renderer3D::setEmissive(Color4(0.75f, 0.72f, 0.80f), 0.25f);
                        Renderer3D::drawSphere(0.19f, 8, 8, Color4(0.82f, 0.78f, 0.86f, 0.88f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                }

                // Wicked Sinister Fanged Smile Overlay right before morphing into VladNene.vrm
                if (drawFangedGrin) {
                    auto mulPt = [](const VrmBoneMat34& B, const Vec3& p) -> Vec3 {
                        return Vec3(B.m[0]*p.x + B.m[1]*p.y + B.m[2]*p.z + B.m[3],
                                    B.m[4]*p.x + B.m[5]*p.y + B.m[6]*p.z + B.m[7],
                                    B.m[8]*p.x + B.m[9]*p.y + B.m[10]*p.z + B.m[11]);
                    };
                    // Crimson awakened iris glints + twin sharp downward white fangs!
                    for (int side : { -1, 1 }) {
                        Vec3 eyeW = mulPt(M[(int)AnimeBodyPart::Head], Vec3(1.06f, 16.22f, (float)side * 0.34f));
                        glPushMatrix();
                        glTranslatef(eyeW.x, eyeW.y, eyeW.z);
                        Renderer3D::setEmissive(Color4(1.0f, 0.08f, 0.22f), 1.3f);
                        Renderer3D::drawSphere(0.16f, 8, 8, Color4(1.0f, 0.12f, 0.26f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();

                        Vec3 fangW = mulPt(M[(int)AnimeBodyPart::Head], Vec3(1.07f, 15.69f, (float)side * 0.14f));
                        glPushMatrix();
                        glTranslatef(fangW.x, fangW.y, fangW.z);
                        glRotatef(180.0f, 1.0f, 0.0f, 0.0f); // Points downward!
                        Renderer3D::setEmissive(Color4(0.95f, 0.90f, 0.95f), 0.45f);
                        Renderer3D::drawCone(0.055f, 0.24f, 6, Color4(1.0f, 0.98f, 0.98f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                }
                glPopMatrix();
            }

            // Dropped King of Spades card lying on dirt after hypnosis drops it
            if (droppedCardTimer > 0.0f && t < 25.0f) {
                glPushMatrix();
                float dropY = std::max(0.22f, 12.0f - droppedCardTimer * 18.0f);
                glTranslatef(9.8f, dropY, 2.2f);
                glRotatef(25.0f, 0.0f, 1.0f, 0.0f);
                ModelDrawer::drawKingOfSpadesCard(2.6f, 1.75f);
                glPopMatrix();
            }
        }

        // Crimson Slash Waves when slaughtering the 3 Knights (Beat 7)
        if (t >= 26.05f && t < 27.35f) {
            float su = smooth01(t, 26.05f, 27.25f);
            for (int sl = 0; sl < 3; ++sl) {
                glPushMatrix();
                glTranslatef(-6.0f - (float)sl * 4.5f, 9.0f + (float)sl * 1.2f, -3.5f + (float)sl * 3.8f);
                glRotatef((float)sl * 32.0f - 20.0f, 1.0f, 0.0f, 0.0f);
                Renderer3D::setEmissive(Color4(1.0f, 0.12f, 0.36f), 1.4f);
                Renderer3D::drawTorus(9.5f * (0.4f + su * 0.7f), 0.55f * (1.0f - su * 0.75f), 6, 18, Color4(1.0f, 0.14f, 0.40f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        }

        // =====================================================================
        // 5. VOLUMETRIC BLINDING SMOKE & TRANSFORMATION TORNADO SMOKE
        // =====================================================================
        if (t >= 8.0f && t < 21.6f) {
            float smokeIn  = smooth01(t, 8.0f, 9.2f);
            float smokeOut = (t >= 20.3f) ? (1.0f - smooth01(t, 20.3f, 21.6f)) : 1.0f;
            float smokeAmt = smokeIn * smokeOut;
            drawSmokeCloudField(Vec3(8.0f, 6.0f, 0.0f), 46.0f * smokeIn, smokeAmt, globalTime, false);
        }
        if (t >= 29.6f && t < 32.1f) {
            float vIn  = smooth01(t, 29.6f, 30.5f);
            float vOut = (t >= 31.1f) ? (1.0f - smooth01(t, 31.1f, 32.1f)) : 1.0f;
            drawSmokeCloudField(Vec3(0.5f, 11.0f, 0.0f), 16.0f, vIn * vOut, globalTime * 2.2f, true);
        }
        if (t >= 17.6f && t < 20.4f) {
            drawArcaneRitualSeal(Vec3(8.5f, 0.28f, 1.5f), 12.0f, 1.0f - smooth01(t, 19.6f, 20.4f), globalTime);
        }
        if (t >= 29.0f && t < 33.2f) {
            float sIn  = smooth01(t, 29.0f, 29.7f);
            float sOut = (t >= 32.0f) ? (1.0f - smooth01(t, 32.0f, 33.2f)) : 1.0f;
            drawArcaneRitualSeal(Vec3(0.5f, 0.30f, 0.0f), 16.5f, sIn * sOut, globalTime * 1.45f);
            drawHelicalEnergyRibbons(Vec3(0.5f, 1.0f, 0.0f), 10.5f, 28.0f, sIn * sOut, globalTime);
        }
        if (t >= 30.78f && t < 31.65f) {
            drawShockwavePulse(Vec3(0.5f, 10.5f, 0.0f), smooth01(t, 30.78f, 31.65f));
        }

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glViewport(0, 0, screenW, screenH);

        // =====================================================================
        // 6. FRAMELESS FLOATING SUBTITLES, LETTERBOX, IMPACT FLASHES & SKIP PILL
        // =====================================================================
        Renderer3D::setup2DProjection(screenW, screenH);

        float w = (float)screenW;
        float h = (float)screenH;
        float sc = std::clamp(h / 720.0f, 0.72f, 1.55f);
        float barH = h * 0.045f;

        // Smoke blindness screen haze + key beat impact flashes across full viewport
        if (t >= 8.3f && t < 21.0f) {
            float haze = smooth01(t, 8.3f, 9.4f) * (1.0f - smooth01(t, 20.0f, 21.0f)) * 0.28f;
            UIRenderer::drawRect(0.0f, 0.0f, w, h, Color4(0.14f, 0.05f, 0.18f, haze), false);
        }
        float impactAlpha = 0.0f;
        if (t >= 1.00f && t < 1.24f) impactAlpha = (1.0f - smooth01(t, 1.00f, 1.24f)) * 0.42f;
        else if (t >= 26.20f && t < 26.48f) impactAlpha = (1.0f - smooth01(t, 26.20f, 26.48f)) * 0.48f;
        else if (t >= 30.78f && t < 31.18f) impactAlpha = (1.0f - smooth01(t, 30.78f, 31.18f)) * 0.62f;
        if (impactAlpha > 0.01f) {
            UIRenderer::drawRect(0.0f, 0.0f, w, h, Color4(1.0f, 0.24f, 0.42f, impactAlpha), false);
        }

        // Smooth vertical dark gradient scrim behind frameless subtitles (ZERO dialogue box)
        BeatInfo bi = getBeatSubtitle(beat);
        float fadeIn  = smooth01(t, bi.startT, bi.startT + 0.35f);
        float fadeOut = 1.0f - smooth01(t, bi.endT - 0.35f, bi.endT);
        float subAlpha = fadeIn * fadeOut;
        if (subAlpha > 0.01f) {
            float scrimTop = h * 0.76f;
            float scrimBot = h - barH;
            constexpr int SCRIM_STEPS = 14;
            float stepH = (scrimBot - scrimTop) / (float)SCRIM_STEPS;
            for (int s = 0; s < SCRIM_STEPS; ++s) {
                float u = (float)(s + 1) / (float)SCRIM_STEPS;
                float bandA = (u * u) * 0.58f * subAlpha;
                UIRenderer::drawRect(0.0f, scrimTop + (float)s * stepH, w, stepH + 1.0f,
                                     Color4(0.02f, 0.02f, 0.04f, bandA), false);
            }

            auto drawShadowed = [&](std::string_view txt, float cx, float y, float sz, const Color4& c) {
                float shA = c.a * 0.72f;
                if (shA > 0.02f) {
                    UIRenderer::drawStringCentered(txt, cx + 1.5f, y + 1.5f, sz, Color4(0.02f, 0.02f, 0.04f, shA));
                    UIRenderer::drawStringCentered(txt, cx - 1.0f, y + 1.0f, sz, Color4(0.02f, 0.02f, 0.04f, shA * 0.55f));
                }
                UIRenderer::drawStringCentered(txt, cx, y, sz, c);
            };

            float baseSubY = scrimBot - 76.0f * sc;
            Color4 accent = bi.enemyAccent
                ? Color4(1.0f, 0.34f, 0.52f, subAlpha)
                : Color4(0.98f, 0.82f, 0.36f, subAlpha);
            drawShadowed(bi.speaker, w * 0.5f, baseSubY, 11.5f * sc, accent);
            UIRenderer::drawRect(w * 0.5f - 145.0f * sc, baseSubY + 8.0f * sc, 36.0f * sc, 1.2f,
                                 Color4(accent.r, accent.g, accent.b, 0.55f * subAlpha), false);
            UIRenderer::drawRect(w * 0.5f + 109.0f * sc, baseSubY + 8.0f * sc, 36.0f * sc, 1.2f,
                                 Color4(accent.r, accent.g, accent.b, 0.55f * subAlpha), false);

            drawShadowed(bi.line1, w * 0.5f, baseSubY + 23.0f * sc, 13.4f * sc, Color4(0.98f, 0.98f, 1.0f, subAlpha));
            if (!bi.line2.empty()) {
                drawShadowed(bi.line2, w * 0.5f, baseSubY + 46.0f * sc, 13.0f * sc, Color4(0.90f, 0.92f, 0.98f, subAlpha));
            }
        }

        // Slim pure-black cinema letterbox bars & minimal translucent top-right SKIP >> pill
        UIRenderer::drawRect(0.0f, 0.0f, w, barH, Color4(0.01f, 0.01f, 0.02f, 0.98f), false);
        UIRenderer::drawRect(0.0f, h - barH, w, barH, Color4(0.01f, 0.01f, 0.02f, 0.98f), false);

        float hintVis = (skipHintTimer > 0.0f) ? smooth01(skipHintTimer, 0.0f, 0.6f) : 0.0f;
        float pillA = lerpF(0.36f, 0.90f, hintVis);
        float skipW = 132.0f * sc, skipH = 28.0f * sc;
        float skipX = w - skipW - 22.0f * sc;
        float skipY = barH + 12.0f * sc;
        UIRenderer::drawRect(skipX, skipY, skipW, skipH, Color4(0.06f, 0.06f, 0.10f, 0.62f * pillA), true,
                             Color4(0.92f, 0.72f, 0.78f, 0.72f * pillA));
        UIRenderer::drawStringCentered("SKIP >> [ESC]", skipX + skipW * 0.5f, skipY + 7.5f * sc, 9.4f * sc,
                                       Color4(0.98f, 0.95f, 0.96f, pillA));
    }

private:
    static float smooth01(float x, float a, float b) {
        if (b <= a) return (x >= b) ? 1.0f : 0.0f;
        float u = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
        // Quintic C2 Hermite curve for ultra-smooth motion eases
        return u * u * u * (u * (u * 6.0f - 15.0f) + 10.0f);
    }

    static float lerpF(float a, float b, float u) {
        return a + (b - a) * u;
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
        float kPos  = 1.0f - std::exp(-12.0f * dt);
        float kLimb = 1.0f - std::exp(-11.0f * dt);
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

    static void drawArcaneRitualSeal(const Vec3& center, float rad, float alpha, float animTime) {
        if (alpha <= 0.01f) return;
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);

        for (int ring = 0; ring < 2; ++ring) {
            glPushMatrix();
            glTranslatef(center.x, center.y + (float)ring * 0.08f, center.z);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(animTime * (ring == 0 ? 55.0f : -85.0f), 0.0f, 0.0f, 1.0f);
            float rr = rad * (ring == 0 ? 1.0f : 0.68f);
            Renderer3D::drawTorus(rr, 0.24f, 6, 32, Color4(1.0f, 0.14f, 0.36f, alpha * 0.85f));
            glPopMatrix();
        }
        for (int p = 0; p < 6; ++p) {
            float a = animTime * 1.4f + (float)p * 1.047197f;
            glPushMatrix();
            glTranslatef(center.x + std::cos(a) * rad * 0.84f, center.y + 0.35f, center.z + std::sin(a) * rad * 0.84f);
            Renderer3D::drawSphere(0.55f, 6, 6, Color4(1.0f, 0.24f, 0.48f, alpha * 0.90f));
            glPopMatrix();
        }

        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();
    }

    static void drawHelicalEnergyRibbons(const Vec3& base, float radius, float height, float alpha, float animTime) {
        if (alpha <= 0.01f) return;
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);

        for (int s = 0; s < 3; ++s) {
            float phaseOff = (float)s * 2.094395f;
            for (int seg = 0; seg < 14; ++seg) {
                float u = (float)seg / 13.0f;
                float ang = animTime * 4.6f + phaseOff + u * 8.5f;
                float r = radius * (1.0f - u * 0.42f) + std::sin(animTime * 3.0f + u * 4.0f) * 0.7f;
                float px = base.x + std::cos(ang) * r;
                float py = base.y + u * height;
                float pz = base.z + std::sin(ang) * r;
                glPushMatrix();
                glTranslatef(px, py, pz);
                Renderer3D::drawSphere(0.45f * (1.0f - u * 0.4f), 6, 6,
                                     (s == 0) ? Color4(1.0f, 0.22f, 0.44f, alpha * 0.75f)
                                              : Color4(0.74f, 0.16f, 0.95f, alpha * 0.68f));
                glPopMatrix();
            }
        }

        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();
    }

    static void drawShockwavePulse(const Vec3& center, float u) {
        float alpha = (1.0f - u) * 0.85f;
        if (alpha <= 0.01f) return;
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);
        glPushMatrix();
        glTranslatef(center.x, center.y, center.z);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        Renderer3D::drawTorus(2.0f + u * 26.0f, 0.65f * (1.0f - u * 0.65f), 6, 32, Color4(1.0f, 0.28f, 0.50f, alpha));
        glPopMatrix();
        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();
    }

    static BeatInfo getBeatSubtitle(int beat) {
        switch (beat) {
            case 0:  return { 0.0f, 3.0f,  "CITADEL ARCHERS", "*TWANG!* A steel arrow pierces Lord Vladrik square in the chest,", "forcing the Vampire Sovereign down to his knees!", false };
            case 1:  return { 3.0f, 6.0f,  "VANGUARD KNIGHTS", "Five armored knights advance in formation while distant archers", "hold their longbows drawn steady on the wounded vampire!", false };
            case 2:  return { 6.0f, 10.0f, "CHRONO SOVEREIGN NENE", "Nene charges forward with her King of Spades (K-Spade) raised to finish him—", "when Vladrik blasts a blinding crimson smoke screen across the field!", false };
            case 3:  return { 10.0f, 14.0f,"LORD VLADRIK", "Inside the smoke, Vladrik dashes straight up to Nene and locks his glowing", "scarlet eyes onto hers, trapping the Rabbit-Kin hero in a crimson trance!", true };
            case 4:  return { 14.0f, 17.6f,"LORD VLADRIK", "Slipping behind her back, he sinks his fangs deep into Nene's shoulder,", "draining her blood until her eyes go empty and lose all focus...", true };
            case 5:  return { 17.6f, 20.5f,"POSSESSION RITUAL", "He pries Nene's mouth wide open, dissolves into dark crimson mist and dives", "straight down her throat—leaving her motionless body lying flat in the dirt!", true };
            case 6:  return { 20.5f, 25.0f,"NENE (VLADRIK MIMICKING)", "The smoke clears & the 5 knights rush up: 'Are you hurt?!' Vladrik answers", "in Nene's cheerful voice: '*Giggle* I'm okay~ He turned to ash in the mist!'", true };
            case 7:  return { 25.0f, 28.4f,"BLOOD AMBUSH", "Convinced they won, the knights turn back toward the Castle—only for", "Vladrik to slash behind them, slaughtering three knights on the spot!", true };
            case 8:  return { 28.4f, 32.2f,"ECLIPSE SUCCUBUS REBORN", "Nene flashes a chilling fanged grin as a vortex of black-crimson smoke", "engulfs her body and transforms her into Eclipse Succubus VladNene!", true };
            default: return { 32.2f, 35.5f,"ECLIPSE SUCCUBUS NENE (VLADRIK)", "'Your Rabbit-Kin general is MINE now! Come rescue her at the Crimson Throne—", "Stage 12-20!' *She spreads her bat wings and soars into the night sky!*", true };
        }
    }

    static void drawEnvironment(float globalTime) {
        // Dark gothic ground plane + paved eastern approach road
        glPushMatrix();
        glTranslatef(0.0f, -0.5f, 0.0f);
        Renderer3D::drawBox(240.0f, 1.0f, 140.0f, Color4(0.14f, 0.13f, 0.16f));
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 0.05f, 0.0f);
        Renderer3D::drawBox(220.0f, 0.12f, 38.0f, Color4(0.22f, 0.19f, 0.22f));
        glPopMatrix();

        // Distant Castle Stone Wall & Gate Towers at X = -82 (West = Citadel Direction!)
        glPushMatrix();
        glTranslatef(-84.0f, 14.0f, 0.0f);
        Renderer3D::drawBox(10.0f, 28.0f, 125.0f, Color4(0.28f, 0.29f, 0.34f));
        for (float tz : { -24.0f, 24.0f }) {
            glPushMatrix();
            glTranslatef(1.5f, 6.0f, tz);
            Renderer3D::drawBox(12.0f, 38.0f, 12.0f, Color4(0.32f, 0.33f, 0.38f));
            glTranslatef(0.0f, 21.0f, 0.0f);
            Renderer3D::drawCone(7.5f, 11.0f, 8, Color4(0.20f, 0.26f, 0.48f));
            glPopMatrix();
        }
        // Dark archway gate
        glPushMatrix();
        glTranslatef(4.8f, -6.0f, 0.0f);
        Renderer3D::drawBox(1.5f, 16.0f, 18.0f, Color4(0.06f, 0.05f, 0.08f));
        glPopMatrix();
        glPopMatrix();

        // Towering Crimson Blood Moon in the East sky
        glPushMatrix();
        glTranslatef(95.0f, 52.0f, -45.0f);
        Renderer3D::setEmissive(Color4(0.95f, 0.14f, 0.22f), 0.72f);
        Renderer3D::drawSphere(20.0f, 16, 16, Color4(0.92f, 0.16f, 0.24f));
        Renderer3D::clearEmissive();
        glPopMatrix();

        // Drifting blood-moon motes
        for (int i = 0; i < 20; ++i) {
            float seed = (float)i * 2.13f;
            float px = -60.0f + std::fmod(seed * 17.0f, 130.0f) + std::sin(globalTime + seed) * 2.5f;
            float py = 2.0f + std::fmod(globalTime * 4.2f + seed * 6.0f, 34.0f);
            float pz = -28.0f + std::fmod(seed * 11.0f, 56.0f);
            glPushMatrix();
            glTranslatef(px, py, pz);
            Renderer3D::setEmissive(Color4(1.0f, 0.18f, 0.36f), 0.6f);
            Renderer3D::drawBox(0.35f, 0.35f, 0.35f, Color4(1.0f, 0.24f, 0.40f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
    }

    static void drawArrowProp(float x, float y, float z, float pitchDeg) {
        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(pitchDeg, 0.0f, 0.0f, 1.0f);
        glRotatef(-90.0f, 0.0f, 0.0f, 1.0f); // Align shaft along +X
        Renderer3D::drawCylinder(0.16f, 0.14f, 6.2f, 6, Color4(0.54f, 0.36f, 0.20f));
        glTranslatef(0.0f, 3.2f, 0.0f);
        Renderer3D::setEmissive(Color4(0.95f, 0.88f, 0.62f), 0.5f);
        Renderer3D::drawCone(0.34f, 1.15f, 6, Color4(0.88f, 0.90f, 0.96f));
        Renderer3D::clearEmissive();
        glTranslatef(0.0f, -5.8f, 0.0f);
        Renderer3D::drawBox(0.85f, 1.1f, 0.08f, Color4(0.92f, 0.20f, 0.25f));
        glPopMatrix();
    }

    static void drawHypnosisBeams(const Vec3& src, const Vec3& dst, float animTime) {
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);

        Vec3 d = dst - src;
        float len = std::max(0.1f, d.length());
        for (int i = 0; i < 6; ++i) {
            float ph = std::fmod(animTime * 2.2f + (float)i * 0.18f, 1.0f);
            Vec3 p = src + d * ph;
            float rad = 0.55f + ph * 1.45f;
            glPushMatrix();
            glTranslatef(p.x, p.y, p.z);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::drawTorus(rad, 0.10f, 6, 16, (i % 2 == 0) ? Color4(1.0f, 0.12f, 0.38f, 1.0f - ph) : Color4(0.84f, 0.24f, 1.0f, 1.0f - ph));
            glPopMatrix();
        }

        glLineWidth(2.6f);
        glBegin(GL_LINES);
        glColor4f(1.0f, 0.10f, 0.34f, 0.85f);
        glVertex3f(src.x, src.y + 0.1f, src.z - 0.32f);
        glVertex3f(dst.x, dst.y, dst.z - 0.25f);
        glVertex3f(src.x, src.y + 0.1f, src.z + 0.32f);
        glVertex3f(dst.x, dst.y, dst.z + 0.25f);
        glEnd();
        glLineWidth(1.0f);
        (void)len;

        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();
    }

    static void drawBloodDrainStream(const Vec3& src, const Vec3& dst, float animTime) {
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glDepthMask(GL_FALSE);
        for (int i = 0; i < 12; ++i) {
            float u = std::fmod(animTime * 2.8f + (float)i * 0.083f, 1.0f);
            Vec3 p = Vec3::lerp(src, dst, u);
            p.y += std::sin(u * 3.14159f) * 1.8f + std::sin(animTime * 9.0f + (float)i) * 0.35f;
            glPushMatrix();
            glTranslatef(p.x, p.y, p.z);
            Renderer3D::setEmissive(Color4(1.0f, 0.08f, 0.16f), 1.1f);
            Renderer3D::drawSphere(0.32f + 0.14f * std::sin(u * 3.14159f), 6, 6, Color4(0.95f, 0.08f, 0.16f, 0.90f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glPopAttrib();
    }

    static void drawSmokeCloudField(const Vec3& center, float maxRad, float alpha, float animTime, bool vortexMode) {
        if (alpha <= 0.01f) return;
        glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glDisable(GL_LIGHTING);

        int count = vortexMode ? 32 : 48;
        for (int i = 0; i < count; ++i) {
            float seed = (float)i * 1.618f;
            float a = animTime * (vortexMode ? 3.2f : 0.42f) + seed * 3.8f;
            float r = vortexMode ? (maxRad * (0.25f + 0.65f * ((float)i / count)))
                                 : (maxRad * (0.18f + 0.82f * std::fmod(seed * 0.71f, 1.0f)));
            float px = center.x + std::cos(a) * r;
            float pz = center.z + std::sin(a) * r;
            float py = vortexMode ? (1.5f + ((float)i / count) * 24.0f + std::sin(animTime * 4.0f + seed) * 1.4f)
                                  : (3.0f + std::fmod(seed * 5.3f, 15.0f) + std::sin(animTime * 1.6f + seed) * 1.6f);
            float puff = vortexMode ? (3.8f + 1.8f * std::sin(seed + animTime * 3.0f))
                                    : (6.5f + 4.2f * std::fmod(seed * 0.37f, 1.0f));
            Color4 col = (i % 3 == 0)
                ? Color4(0.28f, 0.06f, 0.22f, alpha * 0.46f)
                : ((i % 3 == 1) ? Color4(0.14f, 0.08f, 0.18f, alpha * 0.52f)
                                : Color4(0.42f, 0.08f, 0.18f, alpha * 0.34f));
            glPushMatrix();
            glTranslatef(px, py, pz);
            Renderer3D::drawSphere(puff, 8, 8, col);
            glPopMatrix();
        }

        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);
        glPopAttrib();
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
