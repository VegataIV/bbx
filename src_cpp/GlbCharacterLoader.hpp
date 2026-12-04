#pragma once

#include "Common.hpp"
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <GL/gl.h>
#endif

namespace MedievalTD {

enum class AnimeGender : int {
    Male = 0,
    Female = 1
};

enum class AnimeBodyPart : int {
    Torso = 0,
    Head  = 1,
    ArmLU = 2,
    ArmLF = 3,
    ArmRU = 4,
    ArmRF = 5,
    LegLU = 6,
    LegLL = 7,
    LegRU = 8,
    LegRL = 9,
    Count = 10
};

struct GlbTriMeshPart {
    struct TriVertex {
        float px, py, pz;
        float nx, ny, nz;
    };
    Vec3 pivotGame{0.0f, 0.0f, 0.0f}; // Pivot in normalized +X forward, +Y up, +Z right space
    std::vector<TriVertex> vertsLOD0;   // Full fidelity GLB triangles (multiple of 3)
    std::vector<TriVertex> vertsLOD1;   // Watertight vertex-clustered crowd LOD triangles
    GLuint dlLOD0 = 0;
    GLuint dlLOD1 = 0;
};

struct GlbAnimeSkeletonModel {
    bool loaded = false;
    bool glCompiled = false;
    AnimeGender gender = AnimeGender::Male;
    float normHeight = 16.0f;

    // Exact normalized anatomical joint coordinates in Game Space (+X Forward, +Y Up, +Z Right)
    Vec3 neckPivot{0.0f, 13.6f, 0.0f};
    Vec3 shPivotL{0.0f, 12.6f, -1.5f};
    Vec3 shPivotR{0.0f, 12.6f,  1.5f};
    float upperArmLen = 2.4f;
    float foreArmLen  = 2.6f;
    Vec3 hipPivotL{0.0f, 8.0f, -1.3f};
    Vec3 hipPivotR{0.0f, 8.0f,  1.3f};
    float thighLen    = 3.6f;
    float shinLen     = 4.4f;
    float headCenterX = -0.15f;
    float faceFrontX  = 0.85f;
    float headCenterY = 1.20f;

    std::array<GlbTriMeshPart, (int)AnimeBodyPart::Count> parts;
};

struct VrmBoneMat34 {
    float m[12]; // Row-major 3x4 affine matrix
};

struct VrmBodyVertex {
    float px, py, pz;
    float nx, ny, nz;
    uint8_t b[4];
    float w[4];
    float clothWind = 0.0f;
};

struct VrmPaletteTint {
    bool active = false;
    Color4 hairCol{ 1.0f, 1.0f, 1.0f, 1.0f };
    Color4 clothCol{ 1.0f, 1.0f, 1.0f, 1.0f };
    Color4 eyeCol{ 1.0f, 1.0f, 1.0f, 1.0f };
};

struct VrmSkinnedBatch {
    int imageIndex = -1;
    bool doubleSided = false;
    bool alphaBlend = false;
    uint8_t matGroup = 3; // 0=Skin/Face, 1=EyeIris, 2=Hair, 3=Outfit/Cloth
    std::vector<uint16_t> indices;
};

struct VrmSubBatch {
    struct TexTriVertex {
        float px, py, pz;
        float nx, ny, nz;
        float u, v;
    };
    int imageIndex = -1;
    bool doubleSided = false;
    bool alphaBlend = false;
    std::vector<TexTriVertex> tris;
    std::vector<uint16_t> indices;
    GLuint dl = 0;
};

enum class VrmExpr : int {
    Angry = 0,
    Relaxed = 1,
    Happy = 2,
    Sad = 3,
    Surprised = 4,
    Blink = 5,
    Aa = 6,
    Oh = 7,
    WinkL = 8,
    WinkR = 9,
    SmileMouth = 10,
    PoutMouth = 11,
    Count = 12
};

enum class VrmSlot : int {
    ChronoNene    = 0,
    XuanYu        = 1,
    VladForm1     = 2,
    VladForm2     = 3,
    SirGalahad    = 4,
    LadyZephyr    = 5,
    CaptainLyra   = 6,
    GrimIronbeard = 7,
    LordDave      = 8,
    XuanYuAllied  = 9,
    VladNene      = 10,
    CasinoNene    = 11,
    Yume          = 12,
    Male197cm     = 13,
    OffFem01      = 14,
    OffFem02      = 15,
    OffFem03      = 16,
    OffFem04      = 17,
    OffFem05      = 18,
    OffMale01     = 19,
    OffMale02     = 20,
    OffMale03     = 21,
    OffMale04     = 22,
    OffMale05     = 23,
    OffMale06     = 24,
    OffMale07     = 25,
    OffMale08     = 26,
    OffMale09     = 27,
    OffMale10     = 28,
    OffMale11     = 29,
    OffMale12     = 30,
    Count         = 31
};

struct VrmMorphDelta {
    uint16_t vertIdx = 0;
    float dx = 0.0f, dy = 0.0f, dz = 0.0f;
};

struct VrmTexturedModel {
    bool attempted = false;
    bool loaded = false;
    bool glCompiled = false;
    float normHeight = 17.5f;
    Vec3 neckPivot{0.0f, 14.48f, 0.0f};
    Vec3 shPivotL{0.0f, 14.17f, -1.21f};
    Vec3 shPivotR{0.0f, 14.17f,  1.21f};
    Vec3 elOffL{0.0f, 0.0f, -2.35f};
    Vec3 elOffR{0.0f, 0.0f,  2.35f};
    float upperArmLen = 2.35f;
    float foreArmLen  = 2.28f;
    Vec3 hipPivotL{0.0f, 9.49f, -0.86f};
    Vec3 hipPivotR{0.0f, 9.49f,  0.86f};
    Vec3 kneeOffL{0.0f, -3.78f, 0.0f};
    Vec3 kneeOffR{0.0f, -3.78f, 0.0f};
    float thighLen    = 3.78f;
    float shinLen     = 5.70f;
    std::vector<std::vector<uint8_t>> decodedRgba;
    std::vector<int> imgW;
    std::vector<int> imgH;
    std::vector<GLuint> glTextures;
    std::vector<VrmSkinnedBatch> hairBatches;   // Indexed dynamic textured batches for smooth flowing Hair
    std::vector<float> hairBasePos;             // Head-bind XYZ of Hair mesh
    std::vector<float> hairNrms;                // Head-bind normals of Hair
    std::vector<float> hairUvs;                 // UV pairs aligned 1:1 with Hair
    std::vector<float> hairStrandW;             // [0..1] scalp anchor -> free flowing tip weight
    std::vector<float> hairOutPos;              // Reusable per-frame animated character-space XYZ
    std::vector<float> hairOutNrm;              // Reusable per-frame rotated normals
    std::vector<float> faceBasePos;             // Packed XYZ of Face (4,219 verts) in head bind space
    std::vector<float> faceNrms;                // Packed NRM of Face
    std::vector<float> faceUvs;                 // Packed UV of Face
    std::vector<float> faceOutPos;              // Reusable per-frame morphed XYZ
    std::vector<VrmSkinnedBatch> faceBatches;   // Indexed textured batches for Face
    std::array<std::vector<VrmMorphDelta>, (int)VrmExpr::Count> faceMorphs; // Sparse VRM expressions
    std::vector<VrmBodyVertex> bodyVerts;       // 11,014 shared LBS-skinned Body vertices
    std::vector<float> bodyUvs;                 // UV pairs aligned 1:1 with bodyVerts
    std::vector<float> skinnedPos;              // Reusable per-frame XYZ output
    std::vector<float> skinnedNrm;              // Reusable per-frame normal output
    std::vector<VrmSkinnedBatch> bodyBatches;   // Indexed textured material batches
};

class GlbCharacterRegistry {
public:
    static GlbCharacterRegistry& instance() {
        static GlbCharacterRegistry reg;
        return reg;
    }

    bool ensureLoaded() {
        if (m_attemptedLoad) return m_models[0].loaded || m_models[1].loaded;
        m_attemptedLoad = true;
        loadModel(AnimeGender::Male,   "assets/anime_boy_male_model_t-pose_base_basic_free.glb", 16.0f);
        loadModel(AnimeGender::Female, "assets/anime_girl_model_t-pose_base_free.glb",            15.6f);
        return m_models[0].loaded || m_models[1].loaded;
    }

    void ensureGlCompiled() {
        ensureLoaded();
        if (!hasValidGlContext()) return;
        for (int g = 0; g < 2; g++) {
            GlbAnimeSkeletonModel& m = m_models[g];
            if (!m.loaded || m.glCompiled) continue;
            for (int p = 0; p < (int)AnimeBodyPart::Count; p++) {
                m.parts[p].dlLOD0 = compileDisplayList(m.parts[p].vertsLOD0);
                m.parts[p].dlLOD1 = compileDisplayList(m.parts[p].vertsLOD1);
            }
            m.glCompiled = true;
        }
    }

    const GlbAnimeSkeletonModel* getModel(AnimeGender g) {
        ensureLoaded();
        int idx = (g == AnimeGender::Female) ? 1 : 0;
        if (!m_models[idx].loaded) idx = 1 - idx;
        return m_models[idx].loaded ? &m_models[idx] : nullptr;
    }

    bool drawPart(AnimeGender g, AnimeBodyPart part, bool crowdLod) {
        ensureGlCompiled();
        int idx = (g == AnimeGender::Female) ? 1 : 0;
        if (!m_models[idx].loaded) idx = 1 - idx;
        const GlbAnimeSkeletonModel& m = m_models[idx];
        if (!m.loaded || !m.glCompiled) return false;
        const auto& prt = m.parts[(int)part];
        GLuint dl = (crowdLod && prt.dlLOD1 != 0) ? prt.dlLOD1 : prt.dlLOD0;
        if (dl == 0) return false;
        glCallList(dl);
        return true;
    }

    const VrmTexturedModel* getVrmModel(VrmSlot slot) {
        ensureVrmSlotLoaded(slot);
        const auto& m = m_vrms[(int)slot];
        return m.loaded ? &m : nullptr;
    }

    bool prewarmNextVrmSlot(int& ioCursor) {
        if (ioCursor < 0) ioCursor = 0;
        if (ioCursor >= (int)VrmSlot::Count) return true;
        ensureVrmSlotGlCompiled(static_cast<VrmSlot>(ioCursor));
        ioCursor++;
        return (ioCursor >= (int)VrmSlot::Count);
    }

    const VrmTexturedModel* getVrmSampleE() {
        return getVrmModel(VrmSlot::ChronoNene);
    }

    static void buildPoseMatrices(const VrmTexturedModel& VM,
                                float torsoTwist, float torsoLean,
                                float headYaw, float headPitch, float headRoll,
                                float shPitchL, float shRollL, float elbL,
                                float shPitchR, float shRollR, float elbR,
                                float hipL, float kneeL, float hipR, float kneeR,
                                VrmBoneMat34 outM[(int)AnimeBodyPart::Count],
                                float legMult = 1.0f) {
        using Mat34 = VrmBoneMat34;
        auto matId = []() -> Mat34 {
            return {{ 1,0,0,0, 0,1,0,0, 0,0,1,0 }};
        };
        auto matTrans = [](float x, float y, float z) -> Mat34 {
            return {{ 1,0,0,x, 0,1,0,y, 0,0,1,z }};
        };
        auto matRotX = [](float deg) -> Mat34 {
            float r = deg * 0.0174532925f, c = std::cos(r), s = std::sin(r);
            return {{ 1,0,0,0, 0,c,-s,0, 0,s,c,0 }};
        };
        auto matRotY = [](float deg) -> Mat34 {
            float r = deg * 0.0174532925f, c = std::cos(r), s = std::sin(r);
            return {{ c,0,s,0, 0,1,0,0, -s,0,c,0 }};
        };
        auto matRotZ = [](float deg) -> Mat34 {
            float r = deg * 0.0174532925f, c = std::cos(r), s = std::sin(r);
            return {{ c,-s,0,0, s,c,0,0, 0,0,1,0 }};
        };
        auto matMul = [](const Mat34& A, const Mat34& B) -> Mat34 {
            Mat34 R{};
            for (int row = 0; row < 3; ++row) {
                for (int col = 0; col < 3; ++col) {
                    R.m[row * 4 + col] =
                        A.m[row * 4 + 0] * B.m[0 * 4 + col] +
                        A.m[row * 4 + 1] * B.m[1 * 4 + col] +
                        A.m[row * 4 + 2] * B.m[2 * 4 + col];
                }
                R.m[row * 4 + 3] =
                    A.m[row * 4 + 0] * B.m[3] +
                    A.m[row * 4 + 1] * B.m[7] +
                    A.m[row * 4 + 2] * B.m[11] +
                    A.m[row * 4 + 3];
            }
            return R;
        };
        auto rotAround = [&](const Vec3& piv, const Mat34& R) -> Mat34 {
            return matMul(matTrans(piv.x, piv.y, piv.z), matMul(R, matTrans(-piv.x, -piv.y, -piv.z)));
        };

        for (int i = 0; i < (int)AnimeBodyPart::Count; ++i) outM[i] = matId();

        Vec3 hipCenter(0.0f, VM.hipPivotL.y, 0.0f);
        Mat34 torsoRot = matMul(matRotY(torsoTwist), matRotZ(-std::clamp(torsoLean, -45.0f, 88.0f)));
        outM[(int)AnimeBodyPart::Torso] = rotAround(hipCenter, torsoRot);

        Mat34 headRot = matMul(matRotY(headYaw), matMul(matRotZ(headPitch), matRotX(headRoll)));
        outM[(int)AnimeBodyPart::Head] = matMul(outM[(int)AnimeBodyPart::Torso], rotAround(VM.neckPivot, headRot));

        Mat34 armLURot = matMul(matRotZ(shPitchL), matRotX(-73.0f - shRollL));
        outM[(int)AnimeBodyPart::ArmLU] = matMul(outM[(int)AnimeBodyPart::Torso], rotAround(VM.shPivotL, armLURot));
        outM[(int)AnimeBodyPart::ArmLF] = matMul(outM[(int)AnimeBodyPart::ArmLU], rotAround(VM.shPivotL + VM.elOffL, matRotY(-elbL)));

        Mat34 armRURot = matMul(matRotZ(shPitchR), matRotX(+73.0f - shRollR));
        outM[(int)AnimeBodyPart::ArmRU] = matMul(outM[(int)AnimeBodyPart::Torso], rotAround(VM.shPivotR, armRURot));
        outM[(int)AnimeBodyPart::ArmRF] = matMul(outM[(int)AnimeBodyPart::ArmRU], rotAround(VM.shPivotR + VM.elOffR, matRotY(+elbR)));

        outM[(int)AnimeBodyPart::LegLU] = rotAround(VM.hipPivotL, matRotZ(hipL * legMult));
        outM[(int)AnimeBodyPart::LegLL] = matMul(outM[(int)AnimeBodyPart::LegLU], rotAround(VM.hipPivotL + VM.kneeOffL, matRotZ(kneeL * legMult)));

        outM[(int)AnimeBodyPart::LegRU] = rotAround(VM.hipPivotR, matRotZ(hipR * legMult));
        outM[(int)AnimeBodyPart::LegRL] = matMul(outM[(int)AnimeBodyPart::LegRU], rotAround(VM.hipPivotR + VM.kneeOffR, matRotZ(kneeR * legMult)));
    }

    bool drawVrmSlotSkinned(VrmSlot slot,
                            const VrmBoneMat34 boneMats[(int)AnimeBodyPart::Count],
                            const float exprWeights[(int)VrmExpr::Count] = nullptr,
                            float rightHandGrip = 0.0f,
                            float windTime = 0.0f,
                            const VrmPaletteTint* tint = nullptr) {
        ensureVrmSlotGlCompiled(slot);
        VrmTexturedModel& vrm = m_vrms[(int)slot];
        if (!vrm.loaded || !vrm.glCompiled) return false;

        const size_t nV = vrm.bodyVerts.size();
        if (nV > 0) {
            if (vrm.skinnedPos.size() != nV * 3) vrm.skinnedPos.resize(nV * 3);
            if (vrm.skinnedNrm.size() != nV * 3) vrm.skinnedNrm.resize(nV * 3);

            const VrmBodyVertex* src = vrm.bodyVerts.data();
            float* dstP = vrm.skinnedPos.data();
            float* dstN = vrm.skinnedNrm.data();
            const bool doCurl = (rightHandGrip > 0.01f);
            const float grip = std::clamp(rightHandGrip, 0.0f, 1.0f);
            const float gripS = (slot == VrmSlot::ChronoNene) ? 1.0f : (vrm.normHeight / (1.507f * (17.5f / 1.54f)));
            const float kY = (slot == VrmSlot::ChronoNene) ? 14.20f : (vrm.shPivotR.y + 0.03f * gripS);
            const float kZ = (slot == VrmSlot::ChronoNene) ? 6.22f  : (vrm.shPivotR.z + vrm.elOffR.z + vrm.foreArmLen + 0.37f * gripS);
            const float thZ = (slot == VrmSlot::ChronoNene) ? 5.88f : (kZ - 0.34f * gripS);
            const float thY = (slot == VrmSlot::ChronoNene) ? 14.06f : (vrm.shPivotR.y - 0.11f * gripS);
            const float thX = 0.135f * gripS;
            const float a1 = grip * (72.0f * 0.0174532925f), c1 = std::cos(a1), s1 = std::sin(a1);
            const float a2 = grip * (82.0f * 0.0174532925f), c2 = std::cos(a2), s2 = std::sin(a2);
            const float ath = grip * (34.0f * 0.0174532925f), cth = std::cos(ath), sth = std::sin(ath);
            const float ym = kY - (0.40f * gripS) * s1;
            const float zm = kZ + (0.40f * gripS) * c1;

            // Compute Character-Space Leg Capsules every frame to guarantee skirts/trains NEVER get pierced by kicking legs!
            auto mulM = [](const float* M, const Vec3& p) -> Vec3 {
                return Vec3(M[0]*p.x + M[1]*p.y + M[2]*p.z + M[3],
                            M[4]*p.x + M[5]*p.y + M[6]*p.z + M[7],
                            M[8]*p.x + M[9]*p.y + M[10]*p.z + M[11]);
            };
            const float gS_leg = vrm.normHeight / 17.5f;
            const Vec3 hipLW   = mulM(boneMats[(int)AnimeBodyPart::LegLU].m, vrm.hipPivotL);
            const Vec3 kneeLW  = mulM(boneMats[(int)AnimeBodyPart::LegLL].m, vrm.hipPivotL + vrm.kneeOffL);
            const Vec3 ankleLW = mulM(boneMats[(int)AnimeBodyPart::LegLL].m, Vec3(vrm.hipPivotL.x - 0.35f * gS_leg, 0.2f * gS_leg, vrm.hipPivotL.z));
            const Vec3 hipRW   = mulM(boneMats[(int)AnimeBodyPart::LegRU].m, vrm.hipPivotR);
            const Vec3 kneeRW  = mulM(boneMats[(int)AnimeBodyPart::LegRL].m, vrm.hipPivotR + vrm.kneeOffR);
            const Vec3 ankleRW = mulM(boneMats[(int)AnimeBodyPart::LegRL].m, Vec3(vrm.hipPivotR.x - 0.35f * gS_leg, 0.2f * gS_leg, vrm.hipPivotR.z));
            const float rSkirtLeg = 1.25f * gS_leg;
            const float rSkirtBoot = 1.38f * gS_leg;
            auto pushBehindLegSeg = [&](float& sx, float sy, float& sz, const Vec3& A, const Vec3& B, float rad) {
                float dy = B.y - A.y;
                float t = (std::abs(dy) > 1e-4f) ? ((sy - A.y) / dy) : 0.0f;
                if (t < -0.08f || t > 1.08f) return;
                t = std::clamp(t, 0.0f, 1.0f);
                float cx = A.x + t * (B.x - A.x);
                float cz = A.z + t * (B.z - A.z);
                float dz = sz - cz;
                if (std::abs(dz) > rad) return;
                // Lateral offset across leg thickness determines required -X back boundary for the open-back skirt
                float lat = std::sqrt(std::max(0.0f, rad * rad - dz * dz));
                float minBackX = cx - lat;
                if (sx > minBackX && sx < cx + rad * 0.95f) {
                    sx = minBackX;
                }
            };
            for (size_t i = 0; i < nV; ++i) {
                const VrmBodyVertex& v = src[i];
                float lpx = v.px, lpy = v.py, lpz = v.pz;
                float lnx = v.nx, lny = v.ny, lnz = v.nz;
                if (windTime > 0.001f && v.clothWind > 0.004f) {
                    const float gS = gS_leg;
                    const float w1 = std::sin(windTime * 4.2f + v.py * 0.62f + v.pz * 0.45f);
                    const float w2 = std::cos(windTime * 6.5f + v.py * 1.10f - v.pz * 0.58f);
                    const float amp = v.clothWind * 0.48f * gS;
                    // Clamp wind push strictly outward-backward (0..+1 range) so cloth NEVER blows forward into body/legs!
                    const float backWave = 0.22f + 0.42f * (0.5f + 0.5f * w1) + 0.14f * (0.5f + 0.5f * w2);
                    lpx -= backWave * amp;
                    lpz += (0.24f * w1 + 0.14f * w2) * amp;
                    lpy += 0.16f * (0.5f + 0.5f * w1) * amp;

                    // Cloth-vs-Body/Hair anti-penetration bounds (stays strictly outside torso, legs & hair!)
                    if (v.b[0] == static_cast<uint8_t>(AnimeBodyPart::Head)) {
                        // Body-mesh HairBack (e.g. Nene/VladNene): stay behind neck & inside cape boundary
                        float minBackX = -1.08f * gS;
                        if (lpx > minBackX) lpx = minBackX;
                        if ((slot == VrmSlot::VladNene || slot == VrmSlot::CasinoNene) && lpx < -2.02f * gS) lpx = -2.02f * gS;
                    } else if (v.py < 9.9f * gS) {
                        // Long back train skirt: keep strict backward clearance behind hips, thighs & calves
                        float minSkirtX = (-1.12f - 0.35f * std::clamp((9.9f * gS - v.py) / (7.5f * gS), 0.0f, 1.0f)) * gS;
                        if (lpx > minSkirtX) lpx = minSkirtX;
                    } else if (v.py < 14.3f * gS) {
                        // Short upper cape / bat wing tips: stay behind back/hair envelope & away from torso
                        float minCapeX = (slot == VrmSlot::VladNene || slot == VrmSlot::CasinoNene) ? (-2.10f * gS) : (-1.18f * gS);
                        if (lpx > minCapeX) lpx = minCapeX;
                    }
                }
                if (doCurl && v.b[0] == static_cast<uint8_t>(AnimeBodyPart::ArmRF)) {
                    if (lpx < 0.085f * gripS && lpz > kZ) {
                        float dy = lpy - kY, dz = lpz - kZ;
                        lpy = kY + dy * c1 - dz * s1;
                        lpz = kZ + dy * s1 + dz * c1;
                        float ny1 = lny * c1 - lnz * s1, nz1 = lny * s1 + lnz * c1;
                        lny = ny1; lnz = nz1;
                        if (v.pz > kZ + 0.40f * gripS) {
                            float dy2 = lpy - ym, dz2 = lpz - zm;
                            lpy = ym + dy2 * c2 - dz2 * s2;
                            lpz = zm + dy2 * s2 + dz2 * c2;
                            float ny2 = lny * c2 - lnz * s2, nz2 = lny * s2 + lnz * c2;
                            lny = ny2; lnz = nz2;
                        }
                    } else if (lpx >= 0.085f * gripS && lpz > thZ) {
                        float dx = lpx - thX, dy = lpy - thY;
                        lpx = thX + dx * cth - dy * sth;
                        lpy = thY + dx * sth + dy * cth;
                    }
                }
                float sx = 0.0f, sy = 0.0f, sz = 0.0f;
                float snx = 0.0f, sny = 0.0f, snz = 0.0f;
                for (int k = 0; k < 4; ++k) {
                    float wk = v.w[k];
                    if (wk <= 0.0005f) break;
                    const float* M = boneMats[v.b[k]].m;
                    sx  += wk * (M[0] * lpx + M[1] * lpy + M[2]  * lpz + M[3]);
                    sy  += wk * (M[4] * lpx + M[5] * lpy + M[6]  * lpz + M[7]);
                    sz  += wk * (M[8] * lpx + M[9] * lpy + M[10] * lpz + M[11]);
                    snx += wk * (M[0] * lnx + M[1] * lny + M[2]  * lnz);
                    sny += wk * (M[4] * lnx + M[5] * lny + M[6]  * lnz);
                    snz += wk * (M[8] * lnx + M[9] * lny + M[10] * lnz);
                }
                // Skirt / Back-Train vs Animated Leg/Boot Anti-Clipping Solver (skipped in crowd LOD for battlefield FPS)
                if (!Renderer3D::s_crowdLodMode && v.clothWind > 0.004f &&
                    v.b[0] == static_cast<uint8_t>(AnimeBodyPart::Torso) &&
                    v.px < -1.05f * gS_leg &&
                    v.py < vrm.hipPivotL.y + 0.35f * gS_leg) {
                    pushBehindLegSeg(sx, sy, sz, hipLW,  kneeLW,  rSkirtLeg);
                    pushBehindLegSeg(sx, sy, sz, kneeLW, ankleLW, rSkirtBoot);
                    pushBehindLegSeg(sx, sy, sz, hipRW,  kneeRW,  rSkirtLeg);
                    pushBehindLegSeg(sx, sy, sz, kneeRW, ankleRW, rSkirtBoot);
                }
                dstP[i * 3 + 0] = sx;  dstP[i * 3 + 1] = sy;  dstP[i * 3 + 2] = sz;
                dstN[i * 3 + 0] = snx; dstN[i * 3 + 1] = sny; dstN[i * 3 + 2] = snz;
            }
        }

        glPushAttrib(GL_ENABLE_BIT);
        glEnable(GL_TEXTURE_2D);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glEnable(GL_ALPHA_TEST);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        GLboolean hadCull = glIsEnabled(GL_CULL_FACE);

        auto bindImgTex = [&](int imageIndex) {
            GLuint tex = (imageIndex >= 0 && imageIndex < (int)vrm.glTextures.size())
                             ? vrm.glTextures[imageIndex]
                             : 0;
            if (tex != 0) {
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, tex);
            } else {
                glDisable(GL_TEXTURE_2D);
            }
        };
        auto applyCull = [&](bool ds) {
            if (ds) glDisable(GL_CULL_FACE);
            else if (hadCull) glEnable(GL_CULL_FACE);
        };
        auto applyBatchTint = [&](const VrmSkinnedBatch& b, uint8_t forceGroup) {
            if (!tint || !tint->active) {
                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                return;
            }
            uint8_t grp = (forceGroup != 255) ? forceGroup : b.matGroup;
            if (grp == 2) {
                const Color4& c = tint->hairCol;
                glColor4f(0.28f + 0.72f * c.r, 0.28f + 0.72f * c.g, 0.28f + 0.72f * c.b, 1.0f);
            } else if (grp == 3) {
                const Color4& c = tint->clothCol;
                glColor4f(0.30f + 0.70f * c.r, 0.30f + 0.70f * c.g, 0.30f + 0.70f * c.b, 1.0f);
            } else if (grp == 1) {
                const Color4& c = tint->eyeCol;
                glColor4f(0.42f + 0.58f * c.r, 0.42f + 0.58f * c.g, 0.42f + 0.58f * c.b, 1.0f);
            } else {
                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            }
        };

        if (nV > 0 && !vrm.bodyBatches.empty()) {
            glEnableClientState(GL_VERTEX_ARRAY);
            glEnableClientState(GL_NORMAL_ARRAY);
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
            glVertexPointer(3, GL_FLOAT, 0, vrm.skinnedPos.data());
            glNormalPointer(GL_FLOAT, 0, vrm.skinnedNrm.data());
            glTexCoordPointer(2, GL_FLOAT, 0, vrm.bodyUvs.data());
            for (const auto& b : vrm.bodyBatches) {
                if (b.indices.empty()) continue;
                applyCull(b.doubleSided);
                applyBatchTint(b, 255);
                bindImgTex(b.imageIndex);
                glAlphaFunc(GL_GREATER, b.alphaBlend ? 0.08f : 0.45f);
                glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(b.indices.size()), GL_UNSIGNED_SHORT, b.indices.data());
            }
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
            glDisableClientState(GL_NORMAL_ARRAY);
            glDisableClientState(GL_VERTEX_ARRAY);
        }

        // Live Animated & Collision-Protected Hair for EVERY VRM (transforms to character space + slides cleanly over neck, shoulders, torso & cape!)
        if (!vrm.hairBatches.empty() && !vrm.hairBasePos.empty()) {
            const float* H = boneMats[(int)AnimeBodyPart::Head].m;
            const float* TM = boneMats[(int)AnimeBodyPart::Torso].m;
            const size_t nHairV = vrm.hairBasePos.size() / 3u;
            if (vrm.hairOutPos.size() != vrm.hairBasePos.size()) vrm.hairOutPos.resize(vrm.hairBasePos.size());
            if (vrm.hairOutNrm.size() != vrm.hairNrms.size())    vrm.hairOutNrm.resize(vrm.hairNrms.size());

            auto mulPtM = [](const float* M, float x, float y, float z) -> Vec3 {
                return Vec3(M[0]*x + M[1]*y + M[2]*z + M[3],
                            M[4]*x + M[5]*y + M[6]*z + M[7],
                            M[8]*x + M[9]*y + M[10]*z + M[11]);
            };
            const float gS = vrm.normHeight / 17.5f;
            Vec3 shL_W   = mulPtM(TM, vrm.shPivotL.x, vrm.shPivotL.y, vrm.shPivotL.z);
            Vec3 shR_W   = mulPtM(TM, vrm.shPivotR.x, vrm.shPivotR.y, vrm.shPivotR.z);
            Vec3 torsoC  = mulPtM(TM, 0.0f, vrm.shPivotL.y - 0.6f * gS, 0.0f);
            Vec3 neckC   = mulPtM(H,  vrm.neckPivot.x - 0.15f * gS, vrm.neckPivot.y + 0.18f * gS, 0.0f);
            Vec3 skullC  = mulPtM(H,  vrm.neckPivot.x, vrm.neckPivot.y + 1.10f * gS, 0.0f);
            const float rNeck   = 0.72f * gS;
            const float rSh     = 0.88f * gS;
            const float rSkull  = 0.96f * gS;
            const float* srcP = vrm.hairBasePos.data();
            const float* srcN = vrm.hairNrms.data();
            const float* srcW = vrm.hairStrandW.data();
            float* dstP = vrm.hairOutPos.data();
            float* dstN = vrm.hairOutNrm.data();

            for (size_t vi = 0; vi < nHairV; ++vi) {
                float lx = srcP[vi * 3 + 0], ly = srcP[vi * 3 + 1], lz = srcP[vi * 3 + 2];
                float nx = srcN[vi * 3 + 0], ny = srcN[vi * 3 + 1], nz = srcN[vi * 3 + 2];
                float sw = (vi < vrm.hairStrandW.size()) ? srcW[vi] : 0.0f;

                float wx = H[0]*lx + H[1]*ly + H[2]*lz  + H[3];
                float wy = H[4]*lx + H[5]*ly + H[6]*lz  + H[7];
                float wz = H[8]*lx + H[9]*ly + H[10]*lz + H[11];
                dstN[vi * 3 + 0] = H[0]*nx + H[1]*ny + H[2]*nz;
                dstN[vi * 3 + 1] = H[4]*nx + H[5]*ny + H[6]*nz;
                dstN[vi * 3 + 2] = H[8]*nx + H[9]*ny + H[10]*nz;

                if (sw > 0.005f) {
                    if (windTime > 0.001f) {
                        float hw1 = std::sin(windTime * 3.5f + ly * 0.82f + lz * 0.88f);
                        float hw2 = std::cos(windTime * 5.6f + ly * 1.40f - lz * 0.68f);
                        bool yumeFront = (slot == VrmSlot::Yume && lx > 0.10f * gS);
                        float amp = sw * (yumeFront ? 0.18f : 0.34f) * gS;
                        float backBias = (lx < -0.1f * gS) ? 1.0f : 0.35f;
                        // Gentle silky wave + slight backward breeze (preserve front chest drape clearance for Yume)
                        if (!yumeFront) {
                            wx -= (0.14f * backBias + 0.18f * (0.5f + 0.5f * hw1) + 0.08f * hw2) * amp;
                        }
                        wz += (0.24f * hw1 + 0.12f * hw2) * amp;
                        wy += 0.08f * (0.5f + 0.5f * hw1) * amp;
                    }

                    // 1) Push out of Skull / Face core sphere so bangs never sink into cheeks/forehead
                    if (sw > 0.08f) {
                        float dx = wx - skullC.x, dy = wy - skullC.y, dz = wz - skullC.z;
                        float d2 = dx*dx + dy*dy + dz*dz;
                        if (d2 < rSkull * rSkull && d2 > 1e-5f) {
                            float inv = rSkull / std::sqrt(d2);
                            wx = skullC.x + dx * inv; wy = skullC.y + dy * inv; wz = skullC.z + dz * inv;
                        }
                    }
                    // 2) Push out of Neck Cylinder (keeps dangling locks clear of neck/choker)
                    if (wy < skullC.y - 0.3f * gS) {
                        float dx = wx - neckC.x, dz = wz - neckC.z;
                        float d2 = dx*dx + dz*dz;
                        if (d2 < rNeck * rNeck && d2 > 1e-5f) {
                            float inv = rNeck / std::sqrt(d2);
                            wx = neckC.x + dx * inv; wz = neckC.z + dz * inv;
                        }
                    }
                    // 3) Push out of Left & Right Shoulder Spheres
                    for (const Vec3& shC : { shL_W, shR_W }) {
                        float dx = wx - shC.x, dy = wy - shC.y, dz = wz - shC.z;
                        float d2 = dx*dx + dy*dy + dz*dz;
                        if (d2 < rSh * rSh && d2 > 1e-5f) {
                            float inv = rSh / std::sqrt(d2);
                            wx = shC.x + dx * inv; wy = shC.y + dy * inv; wz = shC.z + dz * inv;
                        }
                    }
                    // 4) Torso / Chest / Upper-Cape Envelope Collision
                    if (wy < shL_W.y + 0.35f * gS && std::abs(wz - torsoC.z) < 1.38f * gS) {
                        if (lx < -0.05f * gS) {
                            // Back hair stays behind torso back (and safely inside VladNene's collar/cape)
                            float minBack = torsoC.x - 1.12f * gS;
                            if (wx > minBack) wx = minBack;
                            if ((slot == VrmSlot::VladNene || slot == VrmSlot::CasinoNene) && wx < torsoC.x - 2.02f * gS) {
                                wx = torsoC.x - 2.02f * gS;
                            }
                        } else if (lx > 0.10f * gS) {
                            // Front long hair strands cascade in FRONT of bust/chest cleanly
                            float minFront = torsoC.x + ((slot == VrmSlot::Yume) ? 1.54f : 1.08f) * gS;
                            if (wx < minFront) wx = minFront;
                        }
                    }
                }
                dstP[vi * 3 + 0] = wx; dstP[vi * 3 + 1] = wy; dstP[vi * 3 + 2] = wz;
            }

            glEnableClientState(GL_VERTEX_ARRAY);
            glEnableClientState(GL_NORMAL_ARRAY);
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
            glVertexPointer(3, GL_FLOAT, 0, vrm.hairOutPos.data());
            glNormalPointer(GL_FLOAT, 0, vrm.hairOutNrm.data());
            glTexCoordPointer(2, GL_FLOAT, 0, vrm.hairUvs.data());
            for (const auto& b : vrm.hairBatches) {
                if (b.indices.empty()) continue;
                applyCull(b.doubleSided);
                applyBatchTint(b, 2);
                bindImgTex(b.imageIndex);
                glAlphaFunc(GL_GREATER, b.alphaBlend ? 0.08f : 0.45f);
                glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(b.indices.size()), GL_UNSIGNED_SHORT, b.indices.data());
            }
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
            glDisableClientState(GL_NORMAL_ARRAY);
            glDisableClientState(GL_VERTEX_ARRAY);
        }

        if (!vrm.faceBatches.empty() && !vrm.faceBasePos.empty()) {
            const float* H = boneMats[(int)AnimeBodyPart::Head].m;
            float glHead[16] = {
                H[0], H[4], H[8],  0.0f,
                H[1], H[5], H[9],  0.0f,
                H[2], H[6], H[10], 0.0f,
                H[3], H[7], H[11], 1.0f
            };
            glPushMatrix();
            glMultMatrixf(glHead);

            if (!vrm.faceBatches.empty() && !vrm.faceBasePos.empty()) {
                bool anyExpr = false;
                if (exprWeights) {
                    for (int ei = 0; ei < (int)VrmExpr::Count; ++ei) {
                        if (exprWeights[ei] > 0.005f) { anyExpr = true; break; }
                    }
                }
                const float* facePtr = vrm.faceBasePos.data();
                if (anyExpr) {
                    if (vrm.faceOutPos.size() != vrm.faceBasePos.size()) {
                        vrm.faceOutPos.resize(vrm.faceBasePos.size());
                    }
                    std::memcpy(vrm.faceOutPos.data(),
                                vrm.faceBasePos.data(),
                                vrm.faceBasePos.size() * sizeof(float));
                    const size_t nFaceV = vrm.faceBasePos.size() / 3u;
                    float* dstF = vrm.faceOutPos.data();
                    for (int ei = 0; ei < (int)VrmExpr::Count; ++ei) {
                        float w = std::clamp(exprWeights[ei], 0.0f, 1.25f);
                        if (w <= 0.005f) continue;
                        for (const auto& d : vrm.faceMorphs[ei]) {
                            if (d.vertIdx < nFaceV) {
                                size_t o = static_cast<size_t>(d.vertIdx) * 3u;
                                dstF[o + 0] += w * d.dx;
                                dstF[o + 1] += w * d.dy;
                                dstF[o + 2] += w * d.dz;
                            }
                        }
                    }
                    facePtr = vrm.faceOutPos.data();
                }
                glEnableClientState(GL_VERTEX_ARRAY);
                glEnableClientState(GL_NORMAL_ARRAY);
                glEnableClientState(GL_TEXTURE_COORD_ARRAY);
                glVertexPointer(3, GL_FLOAT, 0, facePtr);
                glNormalPointer(GL_FLOAT, 0, vrm.faceNrms.data());
                glTexCoordPointer(2, GL_FLOAT, 0, vrm.faceUvs.data());
                for (const auto& b : vrm.faceBatches) {
                    if (b.indices.empty()) continue;
                    applyCull(b.doubleSided);
                    applyBatchTint(b, 255);
                    bindImgTex(b.imageIndex);
                    glAlphaFunc(GL_GREATER, b.alphaBlend ? 0.08f : 0.45f);
                    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(b.indices.size()), GL_UNSIGNED_SHORT, b.indices.data());
                }
                glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                glDisableClientState(GL_NORMAL_ARRAY);
                glDisableClientState(GL_VERTEX_ARRAY);
            }
            glPopMatrix();
        }

        glBindTexture(GL_TEXTURE_2D, 0);
        glPopAttrib();
        return true;
    }

    bool drawVrmSkinned(const VrmBoneMat34 boneMats[(int)AnimeBodyPart::Count],
                        const float exprWeights[(int)VrmExpr::Count] = nullptr,
                        float rightHandGrip = 0.0f,
                        float windTime = 0.0f) {
        return drawVrmSlotSkinned(VrmSlot::ChronoNene, boneMats, exprWeights, rightHandGrip, windTime);
    }

private:
    bool m_attemptedLoad = false;
    std::array<GlbAnimeSkeletonModel, 2> m_models;
    std::array<VrmTexturedModel, (int)VrmSlot::Count> m_vrms;
    bool m_gdiplusInit = false;
    ULONG_PTR m_gdiplusToken = 0;

    static bool hasValidGlContext() {
#ifdef _WIN32
        return wglGetCurrentContext() != nullptr;
#else
        return false;
#endif
    }

    static GLuint compileDisplayList(const std::vector<GlbTriMeshPart::TriVertex>& tris) {
        if (tris.empty()) return 0;
        GLuint dl = glGenLists(1);
        if (dl == 0) return 0;
        glNewList(dl, GL_COMPILE);
        glBegin(GL_TRIANGLES);
        for (const auto& v : tris) {
            glNormal3f(v.nx, v.ny, v.nz);
            glVertex3f(v.px, v.py, v.pz);
        }
        glEnd();
        glEndList();
        return dl;
    }

    // Minimal fast glTF 2.0 JSON helpers for reading bufferViews, accessors, and meshes[0].primitives[0]
    struct JsonAccessor {
        int bufferView = -1;
        int byteOffset = 0;
        int componentType = 0;
        int count = 0;
    };
    struct JsonBufferView {
        int byteOffset = 0;
        int byteLength = 0;
        int byteStride = 0;
    };

    static size_t skipWs(const std::string& s, size_t i) {
        while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n')) ++i;
        return i;
    }

    static size_t findMatching(const std::string& s, size_t openIdx, char openCh, char closeCh) {
        int depth = 0;
        bool inStr = false;
        for (size_t i = openIdx; i < s.size(); ++i) {
            char c = s[i];
            if (c == '"' && (i == 0 || s[i - 1] != '\\')) inStr = !inStr;
            if (inStr) continue;
            if (c == openCh) ++depth;
            else if (c == closeCh) {
                --depth;
                if (depth == 0) return i;
            }
        }
        return std::string::npos;
    }

    static std::string extractObjectArray(const std::string& json, const std::string& key) {
        int objDepth = 0;
        int arrDepth = 0;
        bool inStr = false;
        for (size_t i = 0; i < json.size(); ++i) {
            char c = json[i];
            if (inStr) {
                if (c == '\\') {
                    ++i; // Skip escaped character
                } else if (c == '"') {
                    inStr = false;
                }
                continue;
            }
            if (c == '"') {
                if (objDepth == 1 && arrDepth == 0) {
                    size_t keyStart = i + 1;
                    size_t j = keyStart;
                    while (j < json.size()) {
                        if (json[j] == '\\') { j += 2; continue; }
                        if (json[j] == '"') break;
                        ++j;
                    }
                    if (j < json.size() && (j - keyStart) == key.size() &&
                        json.compare(keyStart, key.size(), key) == 0) {
                        size_t col = skipWs(json, j + 1);
                        if (col < json.size() && json[col] == ':') {
                            size_t br = skipWs(json, col + 1);
                            if (br < json.size() && json[br] == '[') {
                                size_t endBr = findMatching(json, br, '[', ']');
                                if (endBr != std::string::npos) {
                                    return json.substr(br, endBr - br + 1);
                                }
                            }
                        }
                    }
                    i = (j < json.size()) ? j : json.size() - 1;
                } else {
                    inStr = true;
                }
            } else if (c == '{') {
                ++objDepth;
            } else if (c == '}') {
                --objDepth;
            } else if (c == '[') {
                ++arrDepth;
            } else if (c == ']') {
                --arrDepth;
            }
        }
        return {};
    }

    static std::vector<std::string> splitTopLevelObjects(const std::string& arr) {
        std::vector<std::string> out;
        for (size_t i = 0; i < arr.size(); ++i) {
            if (arr[i] == '{') {
                size_t end = findMatching(arr, i, '{', '}');
                if (end == std::string::npos) break;
                out.push_back(arr.substr(i, end - i + 1));
                i = end;
            }
        }
        return out;
    }

    static int readJsonInt(const std::string& obj, const std::string& key, int defVal) {
        std::string pat = "\"" + key + "\"";
        size_t p = obj.find(pat);
        if (p == std::string::npos) return defVal;
        size_t col = obj.find(':', p + pat.size());
        if (col == std::string::npos) return defVal;
        size_t v = skipWs(obj, col + 1);
        if (v >= obj.size()) return defVal;
        return std::atoi(obj.c_str() + v);
    }

    static void buildWatertightLOD1(const std::vector<GlbTriMeshPart::TriVertex>& src,
                                    std::vector<GlbTriMeshPart::TriVertex>& out,
                                    float cellSize) {
        out.clear();
        if (src.size() < 3) return;
        struct QuantKey {
            int x, y, z;
            bool operator==(const QuantKey& o) const { return x == o.x && y == o.y && z == o.z; }
        };
        struct QuantHash {
            size_t operator()(const QuantKey& k) const {
                size_t h = (size_t)k.x * 73856093u;
                h ^= (size_t)k.y * 19349663u;
                h ^= (size_t)k.z * 83492791u;
                return h;
            }
        };
        struct Accum {
            double px = 0, py = 0, pz = 0;
            double nx = 0, ny = 0, nz = 0;
            int count = 0;
        };
        std::unordered_map<QuantKey, int, QuantHash> cellToId;
        std::vector<Accum> clusters;
        std::vector<int> remap(src.size(), 0);
        cellToId.reserve(src.size() / 2);

        float inv = 1.0f / std::max(0.05f, cellSize);
        for (size_t i = 0; i < src.size(); ++i) {
            const auto& v = src[i];
            QuantKey key{
                (int)std::floor(v.px * inv),
                (int)std::floor(v.py * inv),
                (int)std::floor(v.pz * inv)
            };
            auto it = cellToId.find(key);
            int cid = -1;
            if (it == cellToId.end()) {
                cid = (int)clusters.size();
                cellToId.emplace(key, cid);
                clusters.push_back(Accum{});
            } else {
                cid = it->second;
            }
            remap[i] = cid;
            clusters[cid].px += v.px;
            clusters[cid].py += v.py;
            clusters[cid].pz += v.pz;
            clusters[cid].nx += v.nx;
            clusters[cid].ny += v.ny;
            clusters[cid].nz += v.nz;
            clusters[cid].count += 1;
        }

        std::vector<GlbTriMeshPart::TriVertex> merged(clusters.size());
        for (size_t c = 0; c < clusters.size(); ++c) {
            double ic = 1.0 / (double)std::max(1, clusters[c].count);
            float mx = (float)(clusters[c].px * ic);
            float my = (float)(clusters[c].py * ic);
            float mz = (float)(clusters[c].pz * ic);
            float nx = (float)clusters[c].nx;
            float ny = (float)clusters[c].ny;
            float nz = (float)clusters[c].nz;
            float nlen = std::sqrt(nx * nx + ny * ny + nz * nz);
            if (nlen > 1e-5f) { nx /= nlen; ny /= nlen; nz /= nlen; }
            else { nx = 0.0f; ny = 1.0f; nz = 0.0f; }
            merged[c] = { mx, my, mz, nx, ny, nz };
        }

        out.reserve(src.size() / 2);
        for (size_t t = 0; t + 2 < src.size(); t += 3) {
            int i0 = remap[t], i1 = remap[t + 1], i2 = remap[t + 2];
            if (i0 == i1 || i1 == i2 || i0 == i2) continue;
            out.push_back(merged[i0]);
            out.push_back(merged[i1]);
            out.push_back(merged[i2]);
        }
    }

    bool loadModel(AnimeGender gender, const char* relPath, float targetHeight) {
        std::vector<uint8_t> bytes;
        const char* tryPaths[3] = { relPath, nullptr, nullptr };
        std::string alt1 = std::string("../") + relPath;
        tryPaths[1] = alt1.c_str();
        std::ifstream file;
        for (int p = 0; p < 2; ++p) {
            if (!tryPaths[p]) continue;
            file.open(tryPaths[p], std::ios::binary | std::ios::ate);
            if (file.is_open()) break;
        }
        if (!file.is_open()) return false;
        size_t fsize = (size_t)file.tellg();
        if (fsize < 28) return false;
        bytes.resize(fsize);
        file.seekg(0, std::ios::beg);
        file.read(reinterpret_cast<char*>(bytes.data()), fsize);
        file.close();

        uint32_t magic = 0, version = 0, totalLen = 0;
        std::memcpy(&magic,    bytes.data() + 0, 4);
        std::memcpy(&version,  bytes.data() + 4, 4);
        std::memcpy(&totalLen, bytes.data() + 8, 4);
        if (magic != 0x46546C67u || version != 2) return false; // 'glTF'

        size_t offset = 12;
        std::string jsonStr;
        const uint8_t* binPtr = nullptr;
        size_t binSize = 0;
        while (offset + 8 <= fsize) {
            uint32_t cLen = 0, cType = 0;
            std::memcpy(&cLen,  bytes.data() + offset + 0, 4);
            std::memcpy(&cType, bytes.data() + offset + 4, 4);
            offset += 8;
            if (offset + cLen > fsize) break;
            if (cType == 0x4E4F534Au) { // 'JSON'
                jsonStr.assign(reinterpret_cast<const char*>(bytes.data() + offset), cLen);
            } else if (cType == 0x004E4942u) { // 'BIN\0'
                binPtr = bytes.data() + offset;
                binSize = cLen;
            }
            offset += cLen;
        }
        if (jsonStr.empty() || !binPtr) return false;

        std::vector<JsonBufferView> bvs;
        for (const auto& obj : splitTopLevelObjects(extractObjectArray(jsonStr, "bufferViews"))) {
            JsonBufferView bv;
            bv.byteOffset = readJsonInt(obj, "byteOffset", 0);
            bv.byteLength = readJsonInt(obj, "byteLength", 0);
            bv.byteStride = readJsonInt(obj, "byteStride", 0);
            bvs.push_back(bv);
        }
        std::vector<JsonAccessor> accs;
        for (const auto& obj : splitTopLevelObjects(extractObjectArray(jsonStr, "accessors"))) {
            JsonAccessor ac;
            ac.bufferView    = readJsonInt(obj, "bufferView", -1);
            ac.byteOffset    = readJsonInt(obj, "byteOffset", 0);
            ac.componentType = readJsonInt(obj, "componentType", 0);
            ac.count         = readJsonInt(obj, "count", 0);
            accs.push_back(ac);
        }
        auto meshObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "meshes"));
        if (meshObjs.empty()) return false;
        auto primObjs = splitTopLevelObjects(extractObjectArray(meshObjs[0], "primitives"));
        if (primObjs.empty()) return false;

        const std::string& prim = primObjs[0];
        int accPos = readJsonInt(prim, "POSITION", -1);
        int accNrm = readJsonInt(prim, "NORMAL", -1);
        int accIdx = readJsonInt(prim, "indices", -1);
        if (accPos < 0 || accPos >= (int)accs.size() || accIdx < 0 || accIdx >= (int)accs.size()) return false;

        const JsonAccessor& aPos = accs[accPos];
        const JsonAccessor& aIdx = accs[accIdx];
        if (aPos.bufferView < 0 || aPos.bufferView >= (int)bvs.size()) return false;
        if (aIdx.bufferView < 0 || aIdx.bufferView >= (int)bvs.size()) return false;

        const JsonBufferView& bvPos = bvs[aPos.bufferView];
        int posStride = (bvPos.byteStride > 0) ? bvPos.byteStride : 12;
        size_t posBase = (size_t)bvPos.byteOffset + (size_t)aPos.byteOffset;
        if (posBase + (size_t)aPos.count * posStride > binSize) return false;

        struct RawVec { float x, y, z; };
        std::vector<RawVec> rawPos(aPos.count);
        std::vector<RawVec> rawNrm(aPos.count, {0.0f, 1.0f, 0.0f});

        float minY = 1e9f, maxY = -1e9f;
        for (int i = 0; i < aPos.count; ++i) {
            float x, y, z;
            std::memcpy(&x, binPtr + posBase + i * posStride + 0, 4);
            std::memcpy(&y, binPtr + posBase + i * posStride + 4, 4);
            std::memcpy(&z, binPtr + posBase + i * posStride + 8, 4);
            rawPos[i] = { x, y, z };
            if (y < minY) minY = y;
            if (y > maxY) maxY = y;
        }
        float H = std::max(1e-3f, maxY - minY);

        if (accNrm >= 0 && accNrm < (int)accs.size() && accs[accNrm].bufferView >= 0) {
            const JsonAccessor& aNrm = accs[accNrm];
            const JsonBufferView& bvNrm = bvs[aNrm.bufferView];
            int nStride = (bvNrm.byteStride > 0) ? bvNrm.byteStride : 12;
            size_t nBase = (size_t)bvNrm.byteOffset + (size_t)aNrm.byteOffset;
            if (nBase + (size_t)std::min(aNrm.count, aPos.count) * nStride <= binSize) {
                for (int i = 0; i < std::min(aNrm.count, aPos.count); ++i) {
                    std::memcpy(&rawNrm[i].x, binPtr + nBase + i * nStride + 0, 4);
                    std::memcpy(&rawNrm[i].y, binPtr + nBase + i * nStride + 4, 4);
                    std::memcpy(&rawNrm[i].z, binPtr + nBase + i * nStride + 8, 4);
                }
            }
        }

        const JsonBufferView& bvIdx = bvs[aIdx.bufferView];
        size_t idxBase = (size_t)bvIdx.byteOffset + (size_t)aIdx.byteOffset;
        std::vector<uint32_t> indices(aIdx.count);
        if (aIdx.componentType == 5125) { // UNSIGNED_INT
            if (idxBase + (size_t)aIdx.count * 4 > binSize) return false;
            std::memcpy(indices.data(), binPtr + idxBase, (size_t)aIdx.count * 4);
        } else if (aIdx.componentType == 5123) { // UNSIGNED_SHORT
            if (idxBase + (size_t)aIdx.count * 2 > binSize) return false;
            for (int i = 0; i < aIdx.count; ++i) {
                uint16_t u16 = 0;
                std::memcpy(&u16, binPtr + idxBase + i * 2, 2);
                indices[i] = u16;
            }
        } else {
            return false;
        }

        // Compute pelvis Z center so both Male and Female meshes align cleanly over (0, 0, 0)
        double pzSum = 0.0;
        int pzCount = 0;
        for (const auto& p : rawPos) {
            float u = (p.y - minY) / H;
            if (u >= 0.48f && u <= 0.56f && std::abs(p.x) < 0.08f * H) {
                pzSum += p.z;
                pzCount++;
            }
        }
        float pelvisZ = (pzCount > 0) ? (float)(pzSum / pzCount) : 0.0f;

        // Anatomical cut ratios matching verified Boy / Girl GLB geometry
        const bool isFem = (gender == AnimeGender::Female);
        const float minArmU  = isFem ? 0.68f  : 0.64f;
        const float xShU     = isFem ? 0.082f : 0.088f;
        const float xElU     = isFem ? 0.235f : 0.245f;
        const float yHipU    = isFem ? 0.530f : 0.525f;
        const float yKneeU   = 0.270f;
        const float yNeckU   = isFem ? 0.855f : 0.845f;

        // Compute exact joint pivots in raw coords (using valid arm/leg bands)
        auto avgBand = [&](auto pred) -> RawVec {
            double sx = 0, sy = 0, sz = 0;
            int cnt = 0;
            for (const auto& p : rawPos) {
                if (pred(p)) { sx += p.x; sy += p.y; sz += p.z; cnt++; }
            }
            if (cnt == 0) return { 0.0f, minY + 0.5f * H, pelvisZ };
            return { (float)(sx / cnt), (float)(sy / cnt), (float)(sz / cnt) };
        };

        RawVec rShL   = avgBand([&](const RawVec& p){ float u=(p.y-minY)/H; return u>=minArmU && u<yNeckU && p.x>=0.075f*H && p.x<=0.13f*H; });
        RawVec rElL   = avgBand([&](const RawVec& p){ float u=(p.y-minY)/H; return u>=minArmU && u<yNeckU && p.x>=0.21f*H  && p.x<=0.27f*H; });
        RawVec rHipL  = avgBand([&](const RawVec& p){ float u=(p.y-minY)/H; return u>=0.44f    && u<=yHipU && p.x>0.0f; });
        RawVec rKneeL = avgBand([&](const RawVec& p){ float u=(p.y-minY)/H; return u>=yKneeU-0.025f && u<=yKneeU+0.025f && p.x>0.0f; });
        RawVec rNeck  = avgBand([&](const RawVec& p){ float u=(p.y-minY)/H; return u>=yNeckU-0.02f  && u<=yNeckU+0.02f; });

        float scale = targetHeight / H;
        auto toGamePt = [&](float rx, float ry, float rz) -> Vec3 {
            // Rotate +90 deg around +Y: glTF(+Z face) -> Game(+X forward), glTF(+X left) -> Game(-Z left)
            return Vec3((rz - pelvisZ) * scale, (ry - minY) * scale, -rx * scale);
        };
        auto toGameNrm = [&](float rnx, float rny, float rnz) -> Vec3 {
            float l = std::sqrt(rnx * rnx + rny * rny + rnz * rnz);
            if (l < 1e-5f) return Vec3(0, 1, 0);
            return Vec3(rnz / l, rny / l, -rnx / l);
        };

        GlbAnimeSkeletonModel& M = m_models[(int)gender];
        M.gender = gender;
        M.normHeight = targetHeight;

        M.neckPivot = toGamePt(0.0f, rNeck.y, rNeck.z);
        M.shPivotL  = toGamePt(rShL.x, rShL.y, rShL.z);
        M.shPivotR  = Vec3(M.shPivotL.x, M.shPivotL.y, -M.shPivotL.z);
        Vec3 elL    = toGamePt(rElL.x, rElL.y, rElL.z);
        Vec3 elR    = Vec3(elL.x, elL.y, -elL.z);
        M.upperArmLen = std::max(1.5f, std::abs(elL.z - M.shPivotL.z));
        M.foreArmLen  = std::max(1.6f, (isFem ? 0.465f : 0.489f) * targetHeight - std::abs(elL.z));

        M.hipPivotL  = toGamePt(rHipL.x, rHipL.y, rHipL.z);
        M.hipPivotR  = Vec3(M.hipPivotL.x, M.hipPivotL.y, -M.hipPivotL.z);
        Vec3 kneeL   = toGamePt(rKneeL.x, rKneeL.y, rKneeL.z);
        Vec3 kneeR   = Vec3(kneeL.x, kneeL.y, -kneeL.z);
        M.thighLen   = std::max(2.0f, M.hipPivotL.y - kneeL.y);
        M.shinLen    = std::max(2.2f, kneeL.y);
        M.headCenterX = isFem ? -0.08f : -0.34f;
        M.faceFrontX  = isFem ?  0.90f :  0.58f;
        M.headCenterY = isFem ?  1.15f :  1.28f;

        for (int i = 0; i < (int)AnimeBodyPart::Count; ++i) {
            M.parts[i].vertsLOD0.clear();
            M.parts[i].vertsLOD1.clear();
            M.parts[i].dlLOD0 = 0;
            M.parts[i].dlLOD1 = 0;
        }
        M.parts[(int)AnimeBodyPart::Torso].pivotGame = Vec3(0, 0, 0);
        M.parts[(int)AnimeBodyPart::Head].pivotGame  = M.neckPivot;
        M.parts[(int)AnimeBodyPart::ArmLU].pivotGame = M.shPivotL;
        M.parts[(int)AnimeBodyPart::ArmLF].pivotGame = elL;
        M.parts[(int)AnimeBodyPart::ArmRU].pivotGame = M.shPivotR;
        M.parts[(int)AnimeBodyPart::ArmRF].pivotGame = elR;
        M.parts[(int)AnimeBodyPart::LegLU].pivotGame = M.hipPivotL;
        M.parts[(int)AnimeBodyPart::LegLL].pivotGame = kneeL;
        M.parts[(int)AnimeBodyPart::LegRU].pivotGame = M.hipPivotR;
        M.parts[(int)AnimeBodyPart::LegRL].pivotGame = kneeR;

        // Partition triangles & store vertices in each part's local joint-pivot frame
        for (size_t t = 0; t + 2 < indices.size(); t += 3) {
            uint32_t i0 = indices[t], i1 = indices[t + 1], i2 = indices[t + 2];
            if (i0 >= rawPos.size() || i1 >= rawPos.size() || i2 >= rawPos.size()) continue;
            float cx = (rawPos[i0].x + rawPos[i1].x + rawPos[i2].x) / 3.0f;
            float cy = (rawPos[i0].y + rawPos[i1].y + rawPos[i2].y) / 3.0f;
            float cu = (cy - minY) / H;

            AnimeBodyPart part = AnimeBodyPart::Torso;
            if (cu >= yNeckU) {
                part = AnimeBodyPart::Head;
            } else if (cu >= minArmU && cx > xShU * H) {
                part = (cx > xElU * H) ? AnimeBodyPart::ArmLF : AnimeBodyPart::ArmLU;
            } else if (cu >= minArmU && cx < -xShU * H) {
                part = (cx < -xElU * H) ? AnimeBodyPart::ArmRF : AnimeBodyPart::ArmRU;
            } else if (cu < yHipU) {
                if (cx >= 0.0f) part = (cu < yKneeU) ? AnimeBodyPart::LegLL : AnimeBodyPart::LegLU;
                else            part = (cu < yKneeU) ? AnimeBodyPart::LegRL : AnimeBodyPart::LegRU;
            }

            Vec3 piv = M.parts[(int)part].pivotGame;
            auto& dst = M.parts[(int)part].vertsLOD0;
            uint32_t triIdx[3] = { i0, i1, i2 };
            for (int k = 0; k < 3; ++k) {
                uint32_t vi = triIdx[k];
                Vec3 gp = toGamePt(rawPos[vi].x, rawPos[vi].y, rawPos[vi].z);
                Vec3 gn = toGameNrm(rawNrm[vi].x, rawNrm[vi].y, rawNrm[vi].z);
                dst.push_back({ gp.x - piv.x, gp.y - piv.y, gp.z - piv.z, gn.x, gn.y, gn.z });
            }
        }

        // Build clean high-fidelity LOD1 per part (fine 0.075u-0.095u cell keeps faces, hands & feet solid without holes)
        for (int i = 0; i < (int)AnimeBodyPart::Count; ++i) {
            float cell = (i == (int)AnimeBodyPart::Torso) ? 0.095f : 0.075f;
            buildWatertightLOD1(M.parts[i].vertsLOD0, M.parts[i].vertsLOD1, cell);
        }

        M.loaded = true;
        M.glCompiled = false;
        return true;
    }

#ifdef _WIN32
    class MemIStream final : public IStream {
        const uint8_t* m_data = nullptr;
        size_t m_size = 0;
        size_t m_pos = 0;
    public:
        MemIStream(const uint8_t* d, size_t s) : m_data(d), m_size(s), m_pos(0) {}
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** ppv) override {
            if (!ppv) return E_POINTER;
            *ppv = static_cast<IStream*>(this);
            return S_OK;
        }
        ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
        ULONG STDMETHODCALLTYPE Release() override { return 1; }
        HRESULT STDMETHODCALLTYPE Read(void* pv, ULONG cb, ULONG* pcbRead) override {
            if (!pv) return STG_E_INVALIDPOINTER;
            size_t avail = (m_pos < m_size) ? (m_size - m_pos) : 0;
            size_t n = std::min<size_t>(cb, avail);
            if (n > 0) std::memcpy(pv, m_data + m_pos, n);
            m_pos += n;
            if (pcbRead) *pcbRead = static_cast<ULONG>(n);
            return (n < cb) ? S_FALSE : S_OK;
        }
        HRESULT STDMETHODCALLTYPE Write(const void*, ULONG, ULONG*) override { return E_NOTIMPL; }
        HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER* plibNewPos) override {
            int64_t nextPos = static_cast<int64_t>(m_pos);
            if (dwOrigin == STREAM_SEEK_SET) nextPos = dlibMove.QuadPart;
            else if (dwOrigin == STREAM_SEEK_CUR) nextPos += dlibMove.QuadPart;
            else if (dwOrigin == STREAM_SEEK_END) nextPos = static_cast<int64_t>(m_size) + dlibMove.QuadPart;
            if (nextPos < 0) return STG_E_INVALIDFUNCTION;
            m_pos = static_cast<size_t>(std::min<int64_t>(nextPos, static_cast<int64_t>(m_size)));
            if (plibNewPos) plibNewPos->QuadPart = m_pos;
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER) override { return E_NOTIMPL; }
        HRESULT STDMETHODCALLTYPE CopyTo(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*, ULARGE_INTEGER*) override { return E_NOTIMPL; }
        HRESULT STDMETHODCALLTYPE Commit(DWORD) override { return E_NOTIMPL; }
        HRESULT STDMETHODCALLTYPE Revert() override { return E_NOTIMPL; }
        HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
        HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER, ULARGE_INTEGER, DWORD) override { return E_NOTIMPL; }
        HRESULT STDMETHODCALLTYPE Stat(STATSTG* pstatstg, DWORD) override {
            if (!pstatstg) return STG_E_INVALIDPOINTER;
            std::memset(pstatstg, 0, sizeof(STATSTG));
            pstatstg->type = STGTY_STREAM;
            pstatstg->cbSize.QuadPart = m_size;
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE Clone(IStream**) override { return E_NOTIMPL; }
    };
#endif

    bool ensureGdiplusStarted() {
#ifdef _WIN32
        if (!m_gdiplusInit) {
            Gdiplus::GdiplusStartupInput input;
            if (Gdiplus::GdiplusStartup(&m_gdiplusToken, &input, nullptr) == Gdiplus::Ok) {
                m_gdiplusInit = true;
            }
        }
        return m_gdiplusInit;
#else
        return false;
#endif
    }

    bool decodePngToRgba(const uint8_t* bytes, size_t len, std::vector<uint8_t>& outRgba, int& outW, int& outH) {
#ifdef _WIN32
        if (!bytes || len < 16 || !ensureGdiplusStarted()) return false;
        MemIStream stream(bytes, len);
        Gdiplus::Bitmap srcBmp(&stream, FALSE);
        if (srcBmp.GetLastStatus() != Gdiplus::Ok) return false;
        int sw = static_cast<int>(srcBmp.GetWidth());
        int sh = static_cast<int>(srcBmp.GetHeight());
        if (sw <= 0 || sh <= 0) return false;

        const int dstW = std::min(256, sw);
        const int dstH = std::min(256, sh);
        Gdiplus::Bitmap dstBmp(dstW, dstH, PixelFormat32bppARGB);
        {
            Gdiplus::Graphics g(&dstBmp);
            g.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
            g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBilinear);
            g.DrawImage(&srcBmp, 0, 0, dstW, dstH);
        }
        Gdiplus::Rect rect(0, 0, dstW, dstH);
        Gdiplus::BitmapData bdata;
        if (dstBmp.LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bdata) != Gdiplus::Ok) {
            return false;
        }
        outRgba.resize(static_cast<size_t>(dstW) * static_cast<size_t>(dstH) * 4u);
        const uint8_t* scan0 = static_cast<const uint8_t*>(bdata.Scan0);
        for (int y = 0; y < dstH; ++y) {
            const uint8_t* srcRow = scan0 + y * bdata.Stride;
            uint8_t* dstRow = outRgba.data() + (static_cast<size_t>(y) * dstW * 4u);
            for (int x = 0; x < dstW; ++x) {
                dstRow[x * 4 + 0] = srcRow[x * 4 + 2]; // R
                dstRow[x * 4 + 1] = srcRow[x * 4 + 1]; // G
                dstRow[x * 4 + 2] = srcRow[x * 4 + 0]; // B
                dstRow[x * 4 + 3] = srcRow[x * 4 + 3]; // A
            }
        }
        dstBmp.UnlockBits(&bdata);
        outW = dstW;
        outH = dstH;
        return true;
#else
        (void)bytes; (void)len; (void)outRgba; (void)outW; (void)outH;
        return false;
#endif
    }

    static std::string extractNamedObject(const std::string& json, const std::string& key) {
        std::string pat = "\"" + key + "\"";
        size_t pos = json.find(pat);
        if (pos == std::string::npos) return {};
        size_t col = json.find(':', pos + pat.size());
        if (col == std::string::npos) return {};
        size_t ob = skipWs(json, col + 1);
        if (ob >= json.size() || json[ob] != '{') return {};
        size_t cb = findMatching(json, ob, '{', '}');
        if (cb == std::string::npos) return {};
        return json.substr(ob, cb - ob + 1);
    }

    static std::string readJsonString(const std::string& obj, const std::string& key, const std::string& defVal = "") {
        std::string pat = "\"" + key + "\"";
        size_t pos = obj.find(pat);
        if (pos == std::string::npos) return defVal;
        size_t col = obj.find(':', pos + pat.size());
        if (col == std::string::npos) return defVal;
        size_t q1 = skipWs(obj, col + 1);
        if (q1 >= obj.size() || obj[q1] != '"') return defVal;
        size_t q2 = obj.find('"', q1 + 1);
        if (q2 == std::string::npos) return defVal;
        return obj.substr(q1 + 1, q2 - q1 - 1);
    }

    static bool readJsonBool(const std::string& obj, const std::string& key, bool defVal = false) {
        std::string pat = "\"" + key + "\"";
        size_t pos = obj.find(pat);
        if (pos == std::string::npos) return defVal;
        size_t col = obj.find(':', pos + pat.size());
        if (col == std::string::npos) return defVal;
        size_t p = skipWs(obj, col + 1);
        if (p + 4 <= obj.size() && obj.compare(p, 4, "true") == 0) return true;
        if (p + 5 <= obj.size() && obj.compare(p, 5, "false") == 0) return false;
        return defVal;
    }

    static GLuint compileTexDisplayList(const std::vector<VrmSubBatch::TexTriVertex>& tris) {
        if (tris.empty()) return 0;
        GLuint dl = glGenLists(1);
        if (dl == 0) return 0;
        glNewList(dl, GL_COMPILE);
        glBegin(GL_TRIANGLES);
        for (const auto& v : tris) {
            glNormal3f(v.nx, v.ny, v.nz);
            glTexCoord2f(v.u, v.v);
            glVertex3f(v.px, v.py, v.pz);
        }
        glEnd();
        glEndList();
        return dl;
    }

    void ensureVrmSlotGlCompiled(VrmSlot slot) {
        ensureVrmSlotLoaded(slot);
        VrmTexturedModel& vrm = m_vrms[(int)slot];
        if (!hasValidGlContext() || !vrm.loaded || vrm.glCompiled) return;

        size_t nImgs = vrm.decodedRgba.size();
        vrm.glTextures.assign(nImgs, 0);
        for (size_t i = 0; i < nImgs; ++i) {
            if (vrm.decodedRgba[i].empty() || vrm.imgW[i] <= 0 || vrm.imgH[i] <= 0) continue;
            GLuint tid = 0;
            glGenTextures(1, &tid);
            if (tid != 0) {
                glBindTexture(GL_TEXTURE_2D, tid);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, vrm.imgW[i], vrm.imgH[i], 0,
                             GL_RGBA, GL_UNSIGNED_BYTE, vrm.decodedRgba[i].data());
                vrm.glTextures[i] = tid;
            }
            std::vector<uint8_t>().swap(vrm.decodedRgba[i]);
        }
        std::vector<std::vector<uint8_t>>().swap(vrm.decodedRgba);

        glBindTexture(GL_TEXTURE_2D, 0);
        vrm.glCompiled = true;
    }

    static std::vector<float> parseJsonFloatArray(const std::string& obj, const std::string& key) {
        std::vector<float> out;
        std::string arr = extractObjectArray(obj, key);
        if (arr.empty()) return out;
        out.reserve(16);
        size_t i = 0;
        while (i < arr.size()) {
            char c = arr[i];
            if ((c >= '0' && c <= '9') || c == '-' || c == '.') {
                char* endP = nullptr;
                float v = std::strtof(arr.c_str() + i, &endP);
                if (endP > arr.c_str() + i) {
                    out.push_back(v);
                    i = static_cast<size_t>(endP - arr.c_str());
                    continue;
                }
            }
            ++i;
        }
        return out;
    }

    static std::vector<int> parseJsonIntArray(const std::string& obj, const std::string& key) {
        std::vector<int> out;
        std::string arr = extractObjectArray(obj, key);
        if (arr.empty()) return out;
        out.reserve(16);
        size_t i = 0;
        while (i < arr.size()) {
            char c = arr[i];
            if ((c >= '0' && c <= '9') || c == '-') {
                char* endP = nullptr;
                long v = std::strtol(arr.c_str() + i, &endP, 10);
                if (endP > arr.c_str() + i) {
                    out.push_back(static_cast<int>(v));
                    i = static_cast<size_t>(endP - arr.c_str());
                    continue;
                }
            }
            ++i;
        }
        return out;
    }

    bool ensureVrmSlotLoaded(VrmSlot slot) {
        VrmTexturedModel& vrm = m_vrms[(int)slot];
        if (vrm.attempted) return vrm.loaded;
        vrm.attempted = true;

        std::ifstream f;
        if (slot == VrmSlot::ChronoNene) {
            f.open("assets/KarakuriNene.vrm", std::ios::binary | std::ios::ate);
            if (!f.is_open()) f.open("assets/AvatarSample_E.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::XuanYu) {
            f.open("assets/EmpressXuanYu.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::XuanYuAllied) {
            f.open("assets/EmpressXuanYuAllied.vrm", std::ios::binary | std::ios::ate);
            if (!f.is_open()) f.open("assets/EmpressXuanYu.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::VladForm1) {
            f.open("assets/VladForm1.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::VladForm2) {
            f.open("assets/VladForm2.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::SirGalahad) {
            f.open("assets/SirGalahad.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::LadyZephyr) {
            f.open("assets/LadyZephyr.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::CaptainLyra) {
            f.open("assets/CaptainLyra.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::GrimIronbeard) {
            f.open("assets/GrimIronbeard.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::LordDave) {
            f.open("assets/LordDave.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::VladNene) {
            f.open("assets/VladNene.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::CasinoNene) {
            f.open("assets/CasinoNene.vrm", std::ios::binary | std::ios::ate);
            if (!f.is_open()) f.open("assets/VladNene.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::Yume) {
            f.open("assets/Yume.vrm", std::ios::binary | std::ios::ate);
            if (!f.is_open()) f.open("assets/Sample.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::Male197cm) {
            f.open("assets/Male 197cm.vrm", std::ios::binary | std::ios::ate);
            if (!f.is_open()) f.open("assets/LordDave.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffFem01) {
            f.open("assets/OffFem01_Kira.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffFem02) {
            f.open("assets/OffFem02_Mina.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffFem03) {
            f.open("assets/OffFem03_Lulu.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffFem04) {
            f.open("assets/OffFem04_Seraphina.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffFem05) {
            f.open("assets/OffFem05_Valeria.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale01) {
            f.open("assets/OffMale01_Ren.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale02) {
            f.open("assets/OffMale02_Soren.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale03) {
            f.open("assets/OffMale03_Taro.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale04) {
            f.open("assets/OffMale04_Kaelen.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale05) {
            f.open("assets/OffMale05_Dorian.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale06) {
            f.open("assets/OffMale06_Lucian.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale07) {
            f.open("assets/OffMale07_Bram.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale08) {
            f.open("assets/OffMale08_Alaric.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale09) {
            f.open("assets/OffMale09_Cassian.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale10) {
            f.open("assets/OffMale10_Garrick.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale11) {
            f.open("assets/OffMale11_Valkor.vrm", std::ios::binary | std::ios::ate);
        } else if (slot == VrmSlot::OffMale12) {
            f.open("assets/OffMale12_Magnus.vrm", std::ios::binary | std::ios::ate);
        }
        if (!f.is_open()) return false;
        size_t fsize = static_cast<size_t>(f.tellg());
        if (fsize < 28) return false;
        f.seekg(0, std::ios::beg);
        std::vector<uint8_t> data(fsize);
        f.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(fsize));
        f.close();

        uint32_t magic = 0, version = 0;
        std::memcpy(&magic, data.data(), 4);
        std::memcpy(&version, data.data() + 4, 4);
        if (magic != 0x46546C67u || version != 2u) return false;

        std::string jsonStr;
        const uint8_t* binPtr = nullptr;
        size_t binSize = 0;
        size_t off = 12;
        while (off + 8 <= fsize) {
            uint32_t cLen = 0, cType = 0;
            std::memcpy(&cLen, data.data() + off, 4);
            std::memcpy(&cType, data.data() + off + 4, 4);
            off += 8;
            if (off + cLen > fsize) break;
            if (cType == 0x4E4F534Au) {
                jsonStr.assign(reinterpret_cast<const char*>(data.data() + off), cLen);
            } else if (cType == 0x004E4942u) {
                binPtr = data.data() + off;
                binSize = cLen;
            }
            off += cLen;
        }
        if (jsonStr.empty() || !binPtr || binSize == 0) return false;

        std::vector<std::string> bvObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "bufferViews"));
        std::vector<JsonBufferView> bvs(bvObjs.size());
        for (size_t i = 0; i < bvObjs.size(); ++i) {
            bvs[i].byteOffset = readJsonInt(bvObjs[i], "byteOffset", 0);
            bvs[i].byteLength = readJsonInt(bvObjs[i], "byteLength", 0);
            bvs[i].byteStride = readJsonInt(bvObjs[i], "byteStride", 0);
        }

        std::vector<std::string> accObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "accessors"));
        std::vector<JsonAccessor> accs(accObjs.size());
        for (size_t i = 0; i < accObjs.size(); ++i) {
            accs[i].bufferView    = readJsonInt(accObjs[i], "bufferView", -1);
            accs[i].byteOffset    = readJsonInt(accObjs[i], "byteOffset", 0);
            accs[i].componentType = readJsonInt(accObjs[i], "componentType", 0);
            accs[i].count         = readJsonInt(accObjs[i], "count", 0);
        }

        std::vector<std::string> texObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "textures"));
        std::vector<int> texToImg(texObjs.size(), -1);
        for (size_t i = 0; i < texObjs.size(); ++i) {
            texToImg[i] = readJsonInt(texObjs[i], "source", -1);
        }

        struct MatMeta {
            int imageIndex = -1;
            bool doubleSided = false;
            bool alphaBlend = false;
            std::string name;
        };
        std::vector<std::string> matObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "materials"));
        std::vector<MatMeta> mats(matObjs.size());
        std::vector<bool> neededImages;
        std::vector<std::string> imgObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "images"));
        neededImages.assign(imgObjs.size(), false);

        for (size_t i = 0; i < matObjs.size(); ++i) {
            mats[i].name = readJsonString(matObjs[i], "name", "");
            mats[i].doubleSided = readJsonBool(matObjs[i], "doubleSided", false);
            mats[i].alphaBlend = (readJsonString(matObjs[i], "alphaMode", "OPAQUE") == "BLEND");
            std::string pbrObj = extractNamedObject(matObjs[i], "pbrMetallicRoughness");
            std::string bctObj = extractNamedObject(pbrObj, "baseColorTexture");
            int texIdx = readJsonInt(bctObj, "index", -1);
            if (texIdx >= 0 && texIdx < (int)texToImg.size()) {
                int imgIdx = texToImg[texIdx];
                if (imgIdx >= 0 && imgIdx < (int)imgObjs.size()) {
                    mats[i].imageIndex = imgIdx;
                    neededImages[imgIdx] = true;
                }
            }
        }

        // Decode only textures actually referenced by VRM materials (each downsampled to <=256x256 RGBA)
        vrm.decodedRgba.resize(imgObjs.size());
        vrm.imgW.assign(imgObjs.size(), 0);
        vrm.imgH.assign(imgObjs.size(), 0);
        for (size_t i = 0; i < imgObjs.size(); ++i) {
            if (!neededImages[i]) continue;
            int bvIdx = readJsonInt(imgObjs[i], "bufferView", -1);
            if (bvIdx < 0 || bvIdx >= (int)bvs.size()) continue;
            size_t bOff = static_cast<size_t>(bvs[bvIdx].byteOffset);
            size_t bLen = static_cast<size_t>(bvs[bvIdx].byteLength);
            if (bOff + bLen <= binSize) {
                decodePngToRgba(binPtr + bOff, bLen, vrm.decodedRgba[i], vrm.imgW[i], vrm.imgH[i]);
            }
        }

        // Map all glTF nodes & compute true skeleton world positions!
        std::vector<std::string> nodeObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "nodes"));
        std::vector<std::string> nodeNames(nodeObjs.size());
        std::vector<int> nodeParents(nodeObjs.size(), -1);
        std::vector<Vec3> nodeLocalT(nodeObjs.size(), Vec3(0.0f, 0.0f, 0.0f));
        for (size_t ni = 0; ni < nodeObjs.size(); ++ni) {
            nodeNames[ni] = readJsonString(nodeObjs[ni], "name", "");
            std::vector<float> tr = parseJsonFloatArray(nodeObjs[ni], "translation");
            if (tr.size() >= 3) nodeLocalT[ni] = Vec3(tr[0], tr[1], tr[2]);
            std::vector<int> ch = parseJsonIntArray(nodeObjs[ni], "children");
            for (int c : ch) {
                if (c >= 0 && c < (int)nodeParents.size()) nodeParents[c] = static_cast<int>(ni);
            }
        }
        auto getNodeWorldT = [&](int ni) -> Vec3 {
            Vec3 w(0.0f, 0.0f, 0.0f);
            int cur = ni;
            for (int hop = 0; hop < 32 && cur >= 0 && cur < (int)nodeLocalT.size(); ++hop) {
                w = w + nodeLocalT[cur];
                cur = nodeParents[cur];
            }
            return w;
        };
        auto findBoneWorld = [&](const char* boneName, Vec3 fallback) -> Vec3 {
            for (size_t ni = 0; ni < nodeNames.size(); ++ni) {
                if (nodeNames[ni] == boneName) return getNodeWorldT(static_cast<int>(ni));
            }
            return fallback;
        };

        // Consistent meter->game scale matched per Hero VRM height
        const float rawH = (slot == VrmSlot::ChronoNene || slot == VrmSlot::VladNene || slot == VrmSlot::CasinoNene) ? 1.54f
                         : (slot == VrmSlot::XuanYu || slot == VrmSlot::XuanYuAllied) ? 1.63f
                         : (slot == VrmSlot::VladForm1)     ? 2.28f
                         : (slot == VrmSlot::VladForm2)     ? 2.46f
                         : (slot == VrmSlot::SirGalahad)    ? 1.88f
                         : (slot == VrmSlot::LadyZephyr)    ? 1.71f
                         : (slot == VrmSlot::CaptainLyra)   ? 1.68f
                         : (slot == VrmSlot::GrimIronbeard) ? 1.64f
                         : (slot == VrmSlot::Yume)          ? 1.57f
                         : (slot == VrmSlot::Male197cm)     ? 1.97f
                         : (slot == VrmSlot::OffFem01)      ? 1.36f
                         : (slot == VrmSlot::OffFem02)      ? 1.42f
                         : (slot == VrmSlot::OffFem03)      ? 1.47f
                         : (slot == VrmSlot::OffFem04)      ? 1.65f
                         : (slot == VrmSlot::OffFem05)      ? 1.76f
                         : (slot == VrmSlot::OffMale01)     ? 1.58f
                         : (slot == VrmSlot::OffMale02)     ? 1.63f
                         : (slot == VrmSlot::OffMale03)     ? 1.69f
                         : (slot == VrmSlot::OffMale04)     ? 1.73f
                         : (slot == VrmSlot::OffMale05)     ? 1.77f
                         : (slot == VrmSlot::OffMale06)     ? 1.80f
                         : (slot == VrmSlot::OffMale07)     ? 1.85f
                         : (slot == VrmSlot::OffMale08)     ? 1.90f
                         : (slot == VrmSlot::OffMale09)     ? 1.93f
                         : (slot == VrmSlot::OffMale10)     ? 1.97f
                         : (slot == VrmSlot::OffMale11)     ? 2.02f
                         : (slot == VrmSlot::OffMale12)     ? 2.08f
                         :                                    1.94f; // LordDave
        const float sc = 17.5f / 1.54f;
        const float relS = (slot == VrmSlot::ChronoNene || slot == VrmSlot::VladNene || slot == VrmSlot::CasinoNene) ? 1.0f : (rawH / 1.507f);
        const float dyG  = (slot == VrmSlot::ChronoNene || slot == VrmSlot::VladNene || slot == VrmSlot::CasinoNene) ? 0.0f : -0.0167f;
        const Vec3 pelvisW = findBoneWorld("J_Bip_C_Hips", Vec3(0.0f, 0.88f * relS, 0.0037f * relS));
        const float targetH = rawH * sc;
        const float pelvisZ = pelvisW.z;
        vrm.normHeight = targetH;

        auto toGamePt = [&](float rx, float ry, float rz) -> Vec3 {
            return Vec3((rz - pelvisZ) * sc, ry * sc, -rx * sc);
        };
        auto toGamePtV = [&](const Vec3& p) -> Vec3 {
            return toGamePt(p.x, p.y, p.z);
        };
        auto toGameNrm = [&](float rnx, float rny, float rnz) -> Vec3 {
            float l = std::sqrt(rnx * rnx + rny * rny + rnz * rnz);
            if (l < 1e-5f) return Vec3(0, 1, 0);
            return Vec3(rnz / l, rny / l, -rnx / l);
        };

        // Read actual skeletal bone pivots directly from VRM nodes (supports both Ex01 & AvatarSample_E skeletons!)
        vrm.neckPivot = toGamePtV(findBoneWorld("J_Bip_C_Neck",      Vec3( 0.0f,           (1.2740f + dyG) * relS,  0.0018f * relS)));
        vrm.shPivotL  = toGamePtV(findBoneWorld("J_Bip_L_UpperArm",  Vec3( 0.1067f * relS, (1.2466f + dyG) * relS, -0.0250f * relS)));
        vrm.shPivotR  = toGamePtV(findBoneWorld("J_Bip_R_UpperArm",  Vec3(-0.1067f * relS, (1.2466f + dyG) * relS, -0.0250f * relS)));
        Vec3 elL      = toGamePtV(findBoneWorld("J_Bip_L_LowerArm",  Vec3( 0.3141f * relS, (1.2466f + dyG) * relS, -0.0250f * relS)));
        Vec3 elR      = toGamePtV(findBoneWorld("J_Bip_R_LowerArm",  Vec3(-0.3141f * relS, (1.2466f + dyG) * relS, -0.0250f * relS)));
        Vec3 hdL      = toGamePtV(findBoneWorld("J_Bip_L_Hand",      Vec3( 0.5148f * relS, (1.2466f + dyG) * relS, -0.0250f * relS)));
        vrm.elOffL    = elL - vrm.shPivotL;
        vrm.elOffR    = elR - vrm.shPivotR;
        vrm.upperArmLen = std::max(1.2f, std::abs(vrm.elOffL.z));
        vrm.foreArmLen  = std::max(1.2f, (hdL - elL).length());
        vrm.hipPivotL = toGamePtV(findBoneWorld("J_Bip_L_UpperLeg",  Vec3( 0.0758f * relS, (0.8349f + dyG) * relS,  0.0050f * relS)));
        vrm.hipPivotR = toGamePtV(findBoneWorld("J_Bip_R_UpperLeg",  Vec3(-0.0758f * relS, (0.8349f + dyG) * relS,  0.0050f * relS)));
        Vec3 kneeL    = toGamePtV(findBoneWorld("J_Bip_L_LowerLeg",  Vec3( 0.0758f * relS, (0.5019f + dyG) * relS,  0.0050f * relS)));
        Vec3 kneeR    = toGamePtV(findBoneWorld("J_Bip_R_LowerLeg",  Vec3(-0.0758f * relS, (0.5019f + dyG) * relS,  0.0050f * relS)));
        vrm.kneeOffL  = kneeL - vrm.hipPivotL;
        vrm.kneeOffR  = kneeR - vrm.hipPivotR;
        vrm.thighLen  = std::max(2.0f, vrm.hipPivotL.y - kneeL.y);
        vrm.shinLen   = std::max(2.0f, kneeL.y);
        std::vector<std::string> skinObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "skins"));
        std::vector<int> skinJoints;
        if (!skinObjs.empty()) {
            size_t sIdx = std::min<size_t>(1, skinObjs.size() - 1);
            skinJoints = parseJsonIntArray(skinObjs[sIdx], "joints");
        }
        auto mapNodeToPart = [&](int nodeIdx) -> uint8_t {
            if (nodeIdx < 0 || nodeIdx >= (int)nodeNames.size()) return static_cast<uint8_t>(AnimeBodyPart::Torso);
            const std::string& rawName = nodeNames[nodeIdx];
            if (rawName.find("Skirt") != std::string::npos ||
                rawName.find("Bust") != std::string::npos ||
                rawName.find("Tail") != std::string::npos) {
                return static_cast<uint8_t>(AnimeBodyPart::Torso);
            }
            int cur = nodeIdx;
            for (int hop = 0; hop < 32 && cur >= 0 && cur < (int)nodeNames.size(); ++hop) {
                const std::string& nm = nodeNames[cur];
                if (nm.find("J_Bip_L_LowerArm") != std::string::npos || nm.find("J_Bip_L_Hand") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::ArmLF);
                if (nm.find("J_Bip_L_UpperArm") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::ArmLU);
                if (nm.find("J_Bip_R_LowerArm") != std::string::npos || nm.find("J_Bip_R_Hand") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::ArmRF);
                if (nm.find("J_Bip_R_UpperArm") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::ArmRU);
                if (nm.find("J_Bip_L_LowerLeg") != std::string::npos || nm.find("J_Bip_L_Foot") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::LegLL);
                if (nm.find("J_Bip_L_UpperLeg") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::LegLU);
                if (nm.find("J_Bip_R_LowerLeg") != std::string::npos || nm.find("J_Bip_R_Foot") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::LegRL);
                if (nm.find("J_Bip_R_UpperLeg") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::LegRU);
                if (nm.find("J_Bip_C_Head") != std::string::npos) return static_cast<uint8_t>(AnimeBodyPart::Head);
                cur = nodeParents[cur];
            }
            return static_cast<uint8_t>(AnimeBodyPart::Torso);
        };
        std::vector<uint8_t> jointToPart(skinJoints.size(), static_cast<uint8_t>(AnimeBodyPart::Torso));
        for (size_t ji = 0; ji < skinJoints.size(); ++ji) {
            jointToPart[ji] = mapNodeToPart(skinJoints[ji]);
        }

        int numMats = std::max(1, (int)mats.size());
        std::vector<VrmSkinnedBatch> hairBuckets(numMats);
        std::vector<VrmSkinnedBatch> faceBuckets(numMats);
        std::vector<VrmSkinnedBatch> bodyBuckets(numMats);
        for (int m = 0; m < (int)mats.size(); ++m) {
            hairBuckets[m].imageIndex  = faceBuckets[m].imageIndex  = bodyBuckets[m].imageIndex  = mats[m].imageIndex;
            hairBuckets[m].doubleSided = faceBuckets[m].doubleSided = bodyBuckets[m].doubleSided = mats[m].doubleSided;
            hairBuckets[m].alphaBlend  = faceBuckets[m].alphaBlend  = bodyBuckets[m].alphaBlend  = mats[m].alphaBlend;
            uint8_t mg = 3;
            const std::string& mn = mats[m].name;
            if (mn.find("HAIR") != std::string::npos || mn.find("Hair") != std::string::npos) {
                mg = 2;
            } else if (mn.find("EyeIris") != std::string::npos || mn.find("Iris") != std::string::npos) {
                mg = 1;
            } else if (mn.find("SKIN") != std::string::npos || mn.find("Skin") != std::string::npos ||
                       mn.find("FACE") != std::string::npos || mn.find("Face") != std::string::npos ||
                       mn.find("EyeWhite") != std::string::npos || mn.find("EyeHighlight") != std::string::npos ||
                       mn.find("Mouth") != std::string::npos || mn.find("Brow") != std::string::npos ||
                       mn.find("Eyeline") != std::string::npos) {
                mg = 0;
            }
            hairBuckets[m].matGroup = 2;
            faceBuckets[m].matGroup = (mg == 1) ? 1 : 0;
            bodyBuckets[m].matGroup = mg;
        }

        std::vector<std::string> meshObjs = splitTopLevelObjects(extractObjectArray(jsonStr, "meshes"));
        int totalTrisLoaded = 0;
        bool bodyVertsBuilt = false;
        bool faceVertsBuilt = false;
        bool hairVertsBuilt = false;
        for (size_t mi = 0; mi < meshObjs.size(); ++mi) {
            std::string meshName = readJsonString(meshObjs[mi], "name", "");
            bool isBodyMesh = (meshName.find("Body") != std::string::npos);
            bool isFaceMesh = (!isBodyMesh && meshName.find("Face") != std::string::npos);
            std::vector<std::string> prims = splitTopLevelObjects(extractObjectArray(meshObjs[mi], "primitives"));
            for (size_t pi = 0; pi < prims.size(); ++pi) {
                std::string attrs = extractNamedObject(prims[pi], "attributes");
                int accPos = readJsonInt(attrs, "POSITION", -1);
                int accNrm = readJsonInt(attrs, "NORMAL", -1);
                int accUv  = readJsonInt(attrs, "TEXCOORD_0", -1);
                int accJnt = readJsonInt(attrs, "JOINTS_0", -1);
                int accWgt = readJsonInt(attrs, "WEIGHTS_0", -1);
                int accIdx = readJsonInt(prims[pi], "indices", -1);
                int matIdx = readJsonInt(prims[pi], "material", 0);
                if (matIdx < 0 || matIdx >= numMats) matIdx = 0;
                if (accPos < 0 || accIdx < 0 || accPos >= (int)accs.size() || accIdx >= (int)accs.size()) continue;

                const JsonAccessor& aIdx = accs[accIdx];
                if (aIdx.bufferView < 0 || aIdx.count < 3) continue;
                const JsonBufferView& bvIdx = bvs[aIdx.bufferView];
                size_t idxBase = static_cast<size_t>(bvIdx.byteOffset) + static_cast<size_t>(aIdx.byteOffset);
                std::vector<uint32_t> indices(aIdx.count, 0);
                if (aIdx.componentType == 5125) {
                    if (idxBase + static_cast<size_t>(aIdx.count) * 4 > binSize) continue;
                    std::memcpy(indices.data(), binPtr + idxBase, static_cast<size_t>(aIdx.count) * 4);
                } else if (aIdx.componentType == 5123) {
                    if (idxBase + static_cast<size_t>(aIdx.count) * 2 > binSize) continue;
                    for (int i = 0; i < aIdx.count; ++i) {
                        uint16_t v = 0;
                        std::memcpy(&v, binPtr + idxBase + i * 2, 2);
                        indices[i] = v;
                    }
                } else {
                    continue;
                }

                auto readMeshVerts = [&](std::vector<VrmBodyVertex>& outV, std::vector<float>& outUv, bool needSkin) -> bool {
                    const JsonAccessor& aPos = accs[accPos];
                    if (aPos.bufferView < 0 || aPos.count <= 0) return false;
                    const JsonBufferView& bvPos = bvs[aPos.bufferView];
                    int posStride = (bvPos.byteStride > 0) ? bvPos.byteStride : 12;
                    size_t posBase = static_cast<size_t>(bvPos.byteOffset) + static_cast<size_t>(aPos.byteOffset);
                    if (posBase + static_cast<size_t>(aPos.count - 1) * posStride + 12 > binSize) return false;

                    outV.assign(aPos.count, {});
                    outUv.assign(static_cast<size_t>(aPos.count) * 2u, 0.0f);
                    for (int i = 0; i < aPos.count; ++i) {
                        float rx, ry, rz;
                        std::memcpy(&rx, binPtr + posBase + i * posStride + 0, 4);
                        std::memcpy(&ry, binPtr + posBase + i * posStride + 4, 4);
                        std::memcpy(&rz, binPtr + posBase + i * posStride + 8, 4);
                        Vec3 gp = toGamePt(rx, ry, rz);
                        outV[i].px = gp.x; outV[i].py = gp.y; outV[i].pz = gp.z;
                        outV[i].nx = 0.0f; outV[i].ny = 1.0f; outV[i].nz = 0.0f;
                        outV[i].b[0] = static_cast<uint8_t>(AnimeBodyPart::Torso);
                        outV[i].w[0] = 1.0f;
                    }
                    if (accNrm >= 0 && accNrm < (int)accs.size() && accs[accNrm].bufferView >= 0) {
                        const JsonAccessor& aN = accs[accNrm];
                        const JsonBufferView& bvN = bvs[aN.bufferView];
                        int ns = (bvN.byteStride > 0) ? bvN.byteStride : 12;
                        size_t nb = static_cast<size_t>(bvN.byteOffset) + static_cast<size_t>(aN.byteOffset);
                        int cnt = std::min(aN.count, aPos.count);
                        if (nb + static_cast<size_t>(cnt - 1) * ns + 12 <= binSize) {
                            for (int i = 0; i < cnt; ++i) {
                                float rnx, rny, rnz;
                                std::memcpy(&rnx, binPtr + nb + i * ns + 0, 4);
                                std::memcpy(&rny, binPtr + nb + i * ns + 4, 4);
                                std::memcpy(&rnz, binPtr + nb + i * ns + 8, 4);
                                Vec3 gn = toGameNrm(rnx, rny, rnz);
                                outV[i].nx = gn.x; outV[i].ny = gn.y; outV[i].nz = gn.z;
                            }
                        }
                    }
                    if (accUv >= 0 && accUv < (int)accs.size() && accs[accUv].bufferView >= 0) {
                        const JsonAccessor& aU = accs[accUv];
                        const JsonBufferView& bvU = bvs[aU.bufferView];
                        int us = (bvU.byteStride > 0) ? bvU.byteStride : 8;
                        size_t ub = static_cast<size_t>(bvU.byteOffset) + static_cast<size_t>(aU.byteOffset);
                        int cnt = std::min(aU.count, aPos.count);
                        if (ub + static_cast<size_t>(cnt - 1) * us + 8 <= binSize) {
                            for (int i = 0; i < cnt; ++i) {
                                std::memcpy(&outUv[i * 2 + 0], binPtr + ub + i * us + 0, 4);
                                std::memcpy(&outUv[i * 2 + 1], binPtr + ub + i * us + 4, 4);
                            }
                        }
                    }
                    if (needSkin && accJnt >= 0 && accWgt >= 0 &&
                        accJnt < (int)accs.size() && accWgt < (int)accs.size() &&
                        accs[accJnt].bufferView >= 0 && accs[accWgt].bufferView >= 0) {
                        const JsonAccessor& aJ = accs[accJnt];
                        const JsonAccessor& aW = accs[accWgt];
                        const JsonBufferView& bvJ = bvs[aJ.bufferView];
                        const JsonBufferView& bvW = bvs[aW.bufferView];
                        int js = (bvJ.byteStride > 0) ? bvJ.byteStride : ((aJ.componentType == 5121) ? 4 : 8);
                        int ws = (bvW.byteStride > 0) ? bvW.byteStride : 16;
                        size_t jb = static_cast<size_t>(bvJ.byteOffset) + static_cast<size_t>(aJ.byteOffset);
                        size_t wb = static_cast<size_t>(bvW.byteOffset) + static_cast<size_t>(aW.byteOffset);
                        int cnt = std::min({ aPos.count, aJ.count, aW.count });
                        if (jb + static_cast<size_t>(cnt - 1) * js + 4 <= binSize &&
                            wb + static_cast<size_t>(cnt - 1) * ws + 16 <= binSize) {
                            for (int i = 0; i < cnt; ++i) {
                                uint16_t jIdx[4] = {};
                                if (aJ.componentType == 5121) {
                                    for (int k = 0; k < 4; ++k) jIdx[k] = binPtr[jb + i * js + k];
                                } else {
                                    std::memcpy(jIdx, binPtr + jb + i * js, 8);
                                }
                                float wt[4] = {};
                                std::memcpy(wt, binPtr + wb + i * ws, 16);

                                // Collapse 143 VRM joints down to 10 articulated AnimeBodyPart weights cleanly
                                float partSum[(int)AnimeBodyPart::Count] = {};
                                for (int k = 0; k < 4; ++k) {
                                    if (wt[k] > 0.0001f && jIdx[k] < jointToPart.size()) {
                                        partSum[jointToPart[jIdx[k]]] += wt[k];
                                    }
                                }
                                float totalW = 0.0f;
                                for (int p = 0; p < (int)AnimeBodyPart::Count; ++p) totalW += partSum[p];
                                if (totalW > 0.0001f) {
                                    // Pick top 4 non-zero part influences
                                    int picked = 0;
                                    float pickedSum = 0.0f;
                                    for (int slot = 0; slot < 4; ++slot) {
                                        int bestP = -1;
                                        float bestW = 0.0005f;
                                        for (int p = 0; p < (int)AnimeBodyPart::Count; ++p) {
                                            if (partSum[p] > bestW) { bestW = partSum[p]; bestP = p; }
                                        }
                                        if (bestP < 0) break;
                                        outV[i].b[slot] = static_cast<uint8_t>(bestP);
                                        outV[i].w[slot] = bestW;
                                        pickedSum += bestW;
                                        partSum[bestP] = 0.0f;
                                        picked++;
                                    }
                                    for (int slot = picked; slot < 4; ++slot) { outV[i].b[slot] = 0; outV[i].w[slot] = 0.0f; }
                                    if (pickedSum > 0.0001f) {
                                        for (int slot = 0; slot < picked; ++slot) outV[i].w[slot] /= pickedSum;
                                    }
                                }
                            }
                        }
                    }
                    return true;
                };

                if (isBodyMesh) {
                    if (!bodyVertsBuilt) {
                        bodyVertsBuilt = readMeshVerts(vrm.bodyVerts, vrm.bodyUvs, true);
                        // Tag trailing back capes, long train skirts, robes & bat wings for smooth traveling wind waves
                        for (auto& bv : vrm.bodyVerts) {
                            if (bv.b[0] == static_cast<uint8_t>(AnimeBodyPart::Head) && bv.px < -0.55f && bv.py < vrm.neckPivot.y + 0.85f) {
                                // Body HairBack (e.g. Nene/VladNene): flow smoothly behind neck/upper back
                                float hDrop = std::clamp((vrm.neckPivot.y + 0.85f - bv.py) / (3.2f * (vrm.normHeight / 17.5f)), 0.0f, 1.0f);
                                bv.clothWind = 0.45f * hDrop * hDrop;
                            } else if (bv.b[0] == static_cast<uint8_t>(AnimeBodyPart::Torso) && bv.px < -1.12f) {
                                if (bv.py < 9.9f) {
                                    float drop = std::clamp((9.9f - bv.py) / 7.5f, 0.0f, 1.0f);
                                    bv.clothWind = 0.22f + 0.95f * drop * drop;
                                } else if (bv.py < 14.3f) {
                                    float capeDrop = std::clamp((14.2f - bv.py) / 4.2f, 0.0f, 1.0f);
                                    float wingSpan = std::clamp((std::abs(bv.pz) - 1.8f) / 4.8f, 0.0f, 1.0f);
                                    bv.clothWind = std::max(0.18f + 0.65f * capeDrop * capeDrop, 0.35f * wingSpan);
                                }
                            }
                        }
                    }
                    if (bodyVertsBuilt && !vrm.bodyVerts.empty()) {
                        auto& dstIdx = bodyBuckets[matIdx].indices;
                        for (size_t t = 0; t + 2 < indices.size(); t += 3) {
                            uint32_t i0 = indices[t], i1 = indices[t + 1], i2 = indices[t + 2];
                            if (i0 < vrm.bodyVerts.size() && i1 < vrm.bodyVerts.size() && i2 < vrm.bodyVerts.size()) {
                                dstIdx.push_back(static_cast<uint16_t>(i0));
                                dstIdx.push_back(static_cast<uint16_t>(i1));
                                dstIdx.push_back(static_cast<uint16_t>(i2));
                                totalTrisLoaded++;
                            }
                        }
                    }
                } else if (isFaceMesh) {
                    if (!faceVertsBuilt) {
                        std::vector<VrmBodyVertex> fv;
                        if (readMeshVerts(fv, vrm.faceUvs, false) && !fv.empty()) {
                            faceVertsBuilt = true;
                            vrm.faceBasePos.resize(fv.size() * 3u);
                            vrm.faceNrms.resize(fv.size() * 3u);
                            for (size_t vi = 0; vi < fv.size(); ++vi) {
                                vrm.faceBasePos[vi * 3 + 0] = fv[vi].px;
                                vrm.faceBasePos[vi * 3 + 1] = fv[vi].py;
                                vrm.faceBasePos[vi * 3 + 2] = fv[vi].pz;
                                vrm.faceNrms[vi * 3 + 0]    = fv[vi].nx;
                                vrm.faceNrms[vi * 3 + 1]    = fv[vi].ny;
                                vrm.faceNrms[vi * 3 + 2]    = fv[vi].nz;
                            }
                            // Extract sparse VRM expression morph targets (Angry=1, Relaxed=2, Happy=3, Sad=4, Surprised=5, Blink=13, Aa=39, Oh=43, WinkL=15, WinkR=14, SmileMouth=32, PoutMouth=41)
                            std::vector<std::string> targObjs = splitTopLevelObjects(extractObjectArray(prims[pi], "targets"));
                            static const int exprTargetIdx[(int)VrmExpr::Count] = { 1, 2, 3, 4, 5, 13, 39, 43, 15, 14, 32, 41 };
                            for (int ei = 0; ei < (int)VrmExpr::Count; ++ei) {
                                int tid = exprTargetIdx[ei];
                                if (tid < 0 || tid >= (int)targObjs.size()) continue;
                                int mAcc = readJsonInt(targObjs[tid], "POSITION", -1);
                                if (mAcc < 0 || mAcc >= (int)accs.size()) continue;
                                const JsonAccessor& aM = accs[mAcc];
                                if (aM.bufferView < 0 || aM.bufferView >= (int)bvs.size()) continue;
                                const JsonBufferView& bvM = bvs[aM.bufferView];
                                int ms = (bvM.byteStride > 0) ? bvM.byteStride : 12;
                                size_t mb = static_cast<size_t>(bvM.byteOffset) + static_cast<size_t>(aM.byteOffset);
                                int cnt = std::min(aM.count, (int)fv.size());
                                if (cnt <= 0 || mb + static_cast<size_t>(cnt - 1) * ms + 12 > binSize) continue;
                                auto& deltas = vrm.faceMorphs[ei];
                                for (int vi = 0; vi < cnt; ++vi) {
                                    float drx, dry, drz;
                                    std::memcpy(&drx, binPtr + mb + vi * ms + 0, 4);
                                    std::memcpy(&dry, binPtr + mb + vi * ms + 4, 4);
                                    std::memcpy(&drz, binPtr + mb + vi * ms + 8, 4);
                                    float dx = drz * sc, dy = dry * sc, dz = -drx * sc;
                                    if (std::abs(dx) + std::abs(dy) + std::abs(dz) > 0.0004f) {
                                        deltas.push_back({ static_cast<uint16_t>(vi), dx, dy, dz });
                                    }
                                }
                            }
                        }
                    }
                    const size_t nFaceV = vrm.faceBasePos.size() / 3u;
                    if (faceVertsBuilt && nFaceV > 0) {
                        auto& dstIdx = faceBuckets[matIdx].indices;
                        for (size_t t = 0; t + 2 < indices.size(); t += 3) {
                            uint32_t i0 = indices[t], i1 = indices[t + 1], i2 = indices[t + 2];
                            if (i0 < nFaceV && i1 < nFaceV && i2 < nFaceV) {
                                dstIdx.push_back(static_cast<uint16_t>(i0));
                                dstIdx.push_back(static_cast<uint16_t>(i1));
                                dstIdx.push_back(static_cast<uint16_t>(i2));
                                totalTrisLoaded++;
                            }
                        }
                    }
                } else {
                    if (!hairVertsBuilt) {
                        std::vector<VrmBodyVertex> hv;
                        if (readMeshVerts(hv, vrm.hairUvs, false) && !hv.empty()) {
                            hairVertsBuilt = true;
                            const float gS = vrm.normHeight / 17.5f;
                            const float anchorY = vrm.neckPivot.y + 1.15f * gS;
                            const float spanY = std::max(1.5f, 4.4f * gS);
                            vrm.hairBasePos.resize(hv.size() * 3u);
                            vrm.hairNrms.resize(hv.size() * 3u);
                            vrm.hairStrandW.resize(hv.size(), 0.0f);
                            for (size_t vi = 0; vi < hv.size(); ++vi) {
                                vrm.hairBasePos[vi * 3 + 0] = hv[vi].px;
                                vrm.hairBasePos[vi * 3 + 1] = hv[vi].py;
                                vrm.hairBasePos[vi * 3 + 2] = hv[vi].pz;
                                vrm.hairNrms[vi * 3 + 0]    = hv[vi].nx;
                                vrm.hairNrms[vi * 3 + 1]    = hv[vi].ny;
                                vrm.hairNrms[vi * 3 + 2]    = hv[vi].nz;
                                float drop = std::clamp((anchorY - hv[vi].py) / spanY, 0.0f, 1.0f);
                                vrm.hairStrandW[vi] = drop * drop;
                            }
                        }
                    }
                    const size_t nHairV = vrm.hairBasePos.size() / 3u;
                    if (hairVertsBuilt && nHairV > 0) {
                        auto& dstIdx = hairBuckets[matIdx].indices;
                        for (size_t t = 0; t + 2 < indices.size(); t += 3) {
                            uint32_t i0 = indices[t], i1 = indices[t + 1], i2 = indices[t + 2];
                            if (i0 < nHairV && i1 < nHairV && i2 < nHairV) {
                                dstIdx.push_back(static_cast<uint16_t>(i0));
                                dstIdx.push_back(static_cast<uint16_t>(i1));
                                dstIdx.push_back(static_cast<uint16_t>(i2));
                                totalTrisLoaded++;
                            }
                        }
                    }
                }
            }
        }

        if (totalTrisLoaded < 50) return false;
        for (int m = 0; m < numMats; ++m) {
            if (!hairBuckets[m].indices.empty() && !hairBuckets[m].alphaBlend) vrm.hairBatches.push_back(std::move(hairBuckets[m]));
            if (!faceBuckets[m].indices.empty() && !faceBuckets[m].alphaBlend) vrm.faceBatches.push_back(std::move(faceBuckets[m]));
            if (!bodyBuckets[m].indices.empty() && !bodyBuckets[m].alphaBlend) vrm.bodyBatches.push_back(std::move(bodyBuckets[m]));
        }
        for (int m = 0; m < numMats; ++m) {
            if (!hairBuckets[m].indices.empty() && hairBuckets[m].alphaBlend) vrm.hairBatches.push_back(std::move(hairBuckets[m]));
            if (!faceBuckets[m].indices.empty() && faceBuckets[m].alphaBlend) vrm.faceBatches.push_back(std::move(faceBuckets[m]));
            if (!bodyBuckets[m].indices.empty() && bodyBuckets[m].alphaBlend) vrm.bodyBatches.push_back(std::move(bodyBuckets[m]));
        }
        vrm.loaded = true;
        vrm.glCompiled = false;
        return true;
    }
};

} // namespace MedievalTD
