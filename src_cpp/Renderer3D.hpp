#pragma once

#include "Common.hpp"
#include <cmath>
#include <vector>

namespace MedievalTD {

struct FaceAnimState {
    bool active = false;
    float mouthOpen = 0.0f;    // 0..1 syllable mouth movement
    float eyeBlink = 0.0f;     // 0..1 eyelid blink closure
    float browMood = 0.0f;     // -1 serious/furrowed .. +1 raised/emphatic
    float eyeLookYaw = 0.0f;   // -0.3..+0.3 lateral eye glance toward partner
    float eyeLookPitch = 0.0f; // -0.2..+0.2 vertical eye glance
    float smileAmount = 0.0f;  // 0..1 friendly slight smile
};

class Renderer3D {
public:
    static inline FaceAnimState s_faceAnim;
    static inline bool s_crowdLodMode = false;
    static inline bool s_viewCullActive = false;
    static inline float s_viewCamX = 0.0f;
    static inline float s_viewCamZ = 0.0f;
    static inline float s_viewHalfX = 2000.0f;
    static inline float s_viewHalfZ = 1500.0f;

    static void setViewCullBounds(bool active, float camX = 0.0f, float camZ = 0.0f, float halfX = 2000.0f, float halfZ = 1500.0f) {
        s_viewCullActive = active;
        s_viewCamX = camX;
        s_viewCamZ = camZ;
        s_viewHalfX = halfX;
        s_viewHalfZ = halfZ;
    }

    static bool isPointInViewXZ(float x, float z, float pad = 40.0f) {
        if (!s_viewCullActive) return true;
        return std::abs(x - s_viewCamX) <= (s_viewHalfX + pad) &&
               std::abs(z - s_viewCamZ) <= (s_viewHalfZ + pad);
    }

    // Precomputed unit-circle cos/sin lookup cache (lazy-allocated so 0 KB static .data on disk)
    static void getUnitCircle(int segs, const float*& outCos, const float*& outSin, int& outSegs) {
        constexpr int MAX_CACHED_SEGS = 32;
        constexpr int STRIDE = MAX_CACHED_SEGS + 1;
        static std::vector<uint8_t> s_init;
        static std::vector<float> s_cos;
        static std::vector<float> s_sin;
        if (s_init.empty()) {
            s_init.assign(STRIDE, 0);
            s_cos.resize(STRIDE * STRIDE);
            s_sin.resize(STRIDE * STRIDE);
        }
        outSegs = std::clamp(segs, 3, MAX_CACHED_SEGS);
        float* rowCos = &s_cos[outSegs * STRIDE];
        float* rowSin = &s_sin[outSegs * STRIDE];
        if (!s_init[outSegs]) {
            const float step = 6.283185307f / (float)outSegs;
            for (int i = 0; i <= outSegs; ++i) {
                float a = (float)i * step;
                rowCos[i] = std::cos(a);
                rowSin[i] = std::sin(a);
            }
            s_init[outSegs] = 1;
        }
        outCos = rowCos;
        outSin = rowSin;
    }

    static void setup3DProjection(int width, int height, float fov = 45.0f) {
        glViewport(0, 0, width, height);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        float aspect = (float)width / (float)(height > 0 ? height : 1);
        float zNear = 2.0f;
        float zFar = 8500.0f;
        float fH = std::tan(fov / 360.0f * 3.14159265f) * zNear;
        float fW = fH * aspect;
        glFrustum(-fW, fW, -fH, fH, zNear, zFar);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glShadeModel(GL_SMOOTH);

        float lmAmbient[] = { 0.28f, 0.30f, 0.35f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmAmbient);
        glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

        enableAtmosphericFog(true);
    }

    static void setup2DProjection(int width, int height) {
        glViewport(0, 0, width, height);
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_FOG);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, width, height, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }

    static void enableAtmosphericFog(bool enable = true) {
        if (enable) {
            glEnable(GL_FOG);
            glFogi(GL_FOG_MODE, GL_LINEAR);
            float fogColor[] = { 0.08f, 0.11f, 0.16f, 1.0f };
            glFogfv(GL_FOG_COLOR, fogColor);
            glFogf(GL_FOG_START, 3200.0f);
            glFogf(GL_FOG_END, 7200.0f);
            glHint(GL_FOG_HINT, GL_FASTEST);
        } else {
            glDisable(GL_FOG);
        }
    }

    static void setupLighting(const Vec3& torchPosNorth, const Vec3& torchPosSouth, float flickerNorth, float flickerSouth) {
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float sunAmbient[]  = { 0.34f, 0.33f, 0.32f, 1.0f };
        float sunDiffuse[]  = { 0.96f, 0.90f, 0.82f, 1.0f };
        float sunSpecular[] = { 0.95f, 0.90f, 0.80f, 1.0f };
        float sunPos[]      = { 0.55f, 0.88f, 0.32f, 0.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, sunAmbient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpecular);
        glLightfv(GL_LIGHT0, GL_POSITION, sunPos);

        // Torch North
        glEnable(GL_LIGHT1);
        float torchDiff1[] = { 1.15f * flickerNorth, 0.62f * flickerNorth, 0.22f * flickerNorth, 1.0f };
        float torchSpec1[] = { 0.95f * flickerNorth, 0.52f * flickerNorth, 0.16f * flickerNorth, 1.0f };
        float pos1[] = { torchPosNorth.x, torchPosNorth.y, torchPosNorth.z, 1.0f };
        glLightfv(GL_LIGHT1, GL_DIFFUSE, torchDiff1);
        glLightfv(GL_LIGHT1, GL_SPECULAR, torchSpec1);
        glLightfv(GL_LIGHT1, GL_POSITION, pos1);
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.00010f);

        // Torch South
        glEnable(GL_LIGHT2);
        float torchDiff2[] = { 1.15f * flickerSouth, 0.62f * flickerSouth, 0.22f * flickerSouth, 1.0f };
        float torchSpec2[] = { 0.95f * flickerSouth, 0.52f * flickerSouth, 0.16f * flickerSouth, 1.0f };
        float pos2[] = { torchPosSouth.x, torchPosSouth.y, torchPosSouth.z, 1.0f };
        glLightfv(GL_LIGHT2, GL_DIFFUSE, torchDiff2);
        glLightfv(GL_LIGHT2, GL_SPECULAR, torchSpec2);
        glLightfv(GL_LIGHT2, GL_POSITION, pos2);
        glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.00010f);

        // Cool atmospheric sky fill light (enhances silhouette separation)
        glEnable(GL_LIGHT3);
        float skyAmbient[]  = { 0.14f, 0.18f, 0.26f, 1.0f };
        float skyDiffuse[]  = { 0.36f, 0.46f, 0.62f, 1.0f };
        float skySpecular[] = { 0.24f, 0.30f, 0.42f, 1.0f };
        float skyPos[]      = { -0.55f, 0.72f, -0.42f, 0.0f };
        glLightfv(GL_LIGHT3, GL_AMBIENT, skyAmbient);
        glLightfv(GL_LIGHT3, GL_DIFFUSE, skyDiffuse);
        glLightfv(GL_LIGHT3, GL_SPECULAR, skySpecular);
        glLightfv(GL_LIGHT3, GL_POSITION, skyPos);

        // Warm rim/ground bounce light for realistic 3D depth separation
        glEnable(GL_LIGHT4);
        float bounceDiff[] = { 0.26f, 0.21f, 0.16f, 1.0f };
        float bouncePos[] = { -0.35f, -0.65f, 0.65f, 0.0f };
        glLightfv(GL_LIGHT4, GL_DIFFUSE, bounceDiff);
        glLightfv(GL_LIGHT4, GL_POSITION, bouncePos);
    }

    // Material specularity control
    static void setMaterial(float specR, float specG, float specB, float shininess) {
        float spec[] = { specR, specG, specB, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    }

    static void setMetalMaterial(float shine = 75.0f) {
        setMaterial(0.90f, 0.92f, 0.98f, shine);
    }

    static void setGoldMaterial(float shine = 90.0f) {
        setMaterial(1.0f, 0.90f, 0.38f, shine);
    }

    static void setCrystalMaterial(float shine = 105.0f) {
        setMaterial(0.85f, 0.95f, 1.0f, shine);
    }

    static void setSkinMaterial() {
        setMaterial(0.24f, 0.18f, 0.16f, 18.0f);
    }

    static void setLeatherMaterial() {
        setMaterial(0.32f, 0.26f, 0.20f, 26.0f);
    }

    static void setClothMaterial() {
        setMaterial(0.08f, 0.08f, 0.10f, 6.0f);
    }

    static void setBoneMaterial() {
        setMaterial(0.38f, 0.36f, 0.32f, 28.0f);
    }

    static void setEmissive(const Color4& col, float strength = 0.65f) {
        float em[] = {
            std::clamp(col.r * strength, 0.0f, 1.0f),
            std::clamp(col.g * strength, 0.0f, 1.0f),
            std::clamp(col.b * strength, 0.0f, 1.0f),
            1.0f
        };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
    }

    static void clearEmissive() {
        float zero[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, zero);
    }

    static void resetMaterial() {
        setMaterial(0.15f, 0.15f, 0.15f, 12.0f);
        clearEmissive();
    }

    // Ground Contact Shadow (Soft Ambient Occlusion)
    static void drawContactShadow(float x, float z, float rx, float rz, float opacity = 0.50f) {
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        const float* cTab; const float* sTab; int segs;
        getUnitCircle(12, cTab, sTab, segs);
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.02f, 0.03f, 0.05f, opacity);
        glVertex3f(x, 0.08f, z);
        glColor4f(0.02f, 0.03f, 0.05f, 0.0f);
        for (int i = 0; i <= segs; i++) {
            glVertex3f(x + cTab[i] * rx, 0.08f, z + sTab[i] * rz);
        }
        glEnd();
        glEnable(GL_LIGHTING);
    }

    // --- PRIMITIVE & ORGANIC GEOMETRY DRAWING UTILITIES ---

    // 1. Smooth Tapered Organic Limb (Arms, Legs, Torso, Neck)
    static void drawTaperedLimb(float rBottom, float rTop, float h, int segs, Color4 col) {
        glColor4f(col.r, col.g, col.b, col.a);
        float halfH = h * 0.5f;
        const float* cTab; const float* sTab; int sN;
        getUnitCircle(segs, cTab, sTab, sN);

        float dr = rBottom - rTop;
        float invLen = 1.0f / std::max(1e-5f, std::sqrt(dr * dr + h * h));
        float ny = dr * invLen;
        float nr = h * invLen;

        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= sN; i++) {
            float c = cTab[i], s = sTab[i];
            glNormal3f(c * nr, ny, s * nr);
            glVertex3f(rTop * c, halfH, rTop * s);
            glVertex3f(rBottom * c, -halfH, rBottom * s);
        }
        glEnd();

        // Caps (only emit non-degenerate caps!)
        if (rTop > 1e-4f) {
            glBegin(GL_TRIANGLE_FAN);
            glNormal3f(0, 1, 0);
            glVertex3f(0, halfH, 0);
            for (int i = 0; i <= sN; i++) {
                glVertex3f(rTop * cTab[i], halfH, rTop * sTab[i]);
            }
            glEnd();
        }
        if (rBottom > 1e-4f) {
            glBegin(GL_TRIANGLE_FAN);
            glNormal3f(0, -1, 0);
            glVertex3f(0, -halfH, 0);
            for (int i = sN; i >= 0; i--) {
                glVertex3f(rBottom * cTab[i], -halfH, rBottom * sTab[i]);
            }
            glEnd();
        }
    }

    // 2. Smooth Capsule (Curved organic limbs and rounded segments)
    static void drawCapsule(float r, float h, int segs, Color4 col) {
        drawTaperedLimb(r, r, h, segs, col);
        glPushMatrix();
        glTranslatef(0, h * 0.5f, 0);
        drawDome(r, 6, segs, col);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0, -h * 0.5f, 0);
        glRotatef(180.0f, 1, 0, 0);
        drawDome(r, 6, segs, col);
        glPopMatrix();
    }

    // 2B. Joint-Origin Skeletal Bone Segment (Pivots cleanly at origin (0,0,0), extends downward to -len)
    // Guarantees zero joint separation or clipping when limbs rotate at hip, knee, shoulder, elbow, hock, or fetlock!
    static void drawBoneSegment(float rTop, float rBottom, float len, int segs, Color4 col) {
        glColor4f(col.r, col.g, col.b, col.a);
        // Smooth spherical joint cap at pivot (0, 0, 0)
        drawDome(rTop, 4, segs, col);

        // Tapered shaft from y=0 down to y=-len
        const float* cTab; const float* sTab; int sN;
        getUnitCircle(segs, cTab, sTab, sN);
        float dr = rBottom - rTop;
        float invLen = 1.0f / std::max(1e-5f, std::sqrt(dr * dr + len * len));
        float ny = dr * invLen;
        float nr = len * invLen;
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= sN; i++) {
            float c = cTab[i], s = sTab[i];
            glNormal3f(c * nr, ny, s * nr);
            glVertex3f(rTop * c, 0.0f, rTop * s);
            glVertex3f(rBottom * c, -len, rBottom * s);
        }
        glEnd();

        // Smooth distal joint cap at y=-len
        glPushMatrix();
        glTranslatef(0.0f, -len, 0.0f);
        glRotatef(180.0f, 1, 0, 0);
        drawDome(rBottom, 4, segs, col);
        glPopMatrix();
    }

    // 2C. Elliptical Anatomical Bone / Muscle Segment (Origin at y=0, extends to y=-len; wider in Z or X)
    static void drawEllipticalBone(float rxTop, float rzTop, float rxBot, float rzBot, float len, int segs, Color4 col) {
        glColor4f(col.r, col.g, col.b, col.a);
        const float* cTab; const float* sTab; int sN;
        getUnitCircle(segs, cTab, sTab, sN);
        float invAvgX = 1.0f / std::max(0.1f, (rxTop + rxBot) * 0.5f);
        float invAvgZ = 1.0f / std::max(0.1f, (rzTop + rzBot) * 0.5f);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= sN; i++) {
            float c = cTab[i], s = sTab[i];
            float nx = c * invAvgX;
            float nz = s * invAvgZ;
            float nl = std::sqrt(nx * nx + nz * nz);
            if (nl > 0.0001f) { nx /= nl; nz /= nl; }
            glNormal3f(nx, 0.0f, nz);
            glVertex3f(rxTop * c, 0.0f, rzTop * s);
            glVertex3f(rxBot * c, -len, rzBot * s);
        }
        glEnd();

        glPushMatrix();
        glScalef(rxTop, rTopMax(rxTop, rzTop), rzTop);
        drawDome(1.0f, 4, segs, col);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, -len, 0.0f);
        glRotatef(180.0f, 1, 0, 0);
        glScalef(rxBot, rTopMax(rxBot, rzBot), rzBot);
        drawDome(1.0f, 4, segs, col);
        glPopMatrix();
    }

    static float rTopMax(float a, float b) { return (a > b) ? a * 0.7f : b * 0.7f; }

    // 2D. Lofted 3-Ring Anatomical Torso (Origin at pelvis y=0 up to shoulders y=height)
    // Models realistic human/armored ribcage flare, tapered waist, and wider lateral shoulders (Z axis)
    static void drawLoftedTorso(float rxPelvis, float rzPelvis, float rxWaist, float rzWaist, float rxChest, float rzChest, float height, int segs, Color4 col) {
        glColor4f(col.r, col.g, col.b, col.a);
        float yMid = height * 0.38f;
        float yTop = height;
        const float* cTab; const float* sTab; int sN;
        getUnitCircle(segs, cTab, sTab, sN);

        // Lower section: pelvis -> waist
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= sN; i++) {
            float c = cTab[i], s = sTab[i];
            glNormal3f(c, 0.1f, s);
            glVertex3f(rxWaist * c, yMid, rzWaist * s);
            glVertex3f(rxPelvis * c, 0.0f, rzPelvis * s);
        }
        glEnd();

        // Upper section: waist -> chest/shoulders
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= sN; i++) {
            float c = cTab[i], s = sTab[i];
            glNormal3f(c, 0.18f, s);
            glVertex3f(rxChest * c, yTop, rzChest * s);
            glVertex3f(rxWaist * c, yMid, rzWaist * s);
        }
        glEnd();

        // Top shoulder dome cap
        glPushMatrix();
        glTranslatef(0.0f, yTop, 0.0f);
        glScalef(rxChest, std::min(rxChest, rzChest) * 0.45f, rzChest);
        drawDome(1.0f, 3, segs, col);
        glPopMatrix();

        // Bottom pelvis cap
        glPushMatrix();
        glRotatef(180.0f, 1, 0, 0);
        glScalef(rxPelvis, std::min(rxPelvis, rzPelvis) * 0.45f, rzPelvis);
        drawDome(1.0f, 3, segs, col);
        glPopMatrix();
    }

    // 3. Realistic Diamond-Cross Section Sword Blade
    static void drawDiamondBlade(float width, float length, float thickness, Color4 edgeCol, Color4 ridgeCol) {
        float hw = width * 0.5f;
        float ht = thickness * 0.5f;
        float tipL = length * 0.18f;
        float baseL = length - tipL;

        // Front Face - Right Edge Bevel
        glColor4f(edgeCol.r, edgeCol.g, edgeCol.b, edgeCol.a);
        glBegin(GL_TRIANGLE_STRIP);
        glNormal3f(0.55f, 0.0f, 0.83f);
        glVertex3f(0, 0, ht);
        glVertex3f(hw, 0, 0);
        glVertex3f(0, baseL, ht);
        glVertex3f(hw * 0.75f, baseL, 0);
        glEnd();

        // Front Face - Left Edge Bevel
        glBegin(GL_TRIANGLE_STRIP);
        glNormal3f(-0.55f, 0.0f, 0.83f);
        glVertex3f(0, 0, ht);
        glVertex3f(-hw, 0, 0);
        glVertex3f(0, baseL, ht);
        glVertex3f(-hw * 0.75f, baseL, 0);
        glEnd();

        // Back Face - Right Edge Bevel
        glBegin(GL_TRIANGLE_STRIP);
        glNormal3f(0.55f, 0.0f, -0.83f);
        glVertex3f(0, 0, -ht);
        glVertex3f(hw, 0, 0);
        glVertex3f(0, baseL, -ht);
        glVertex3f(hw * 0.75f, baseL, 0);
        glEnd();

        // Back Face - Left Edge Bevel
        glBegin(GL_TRIANGLE_STRIP);
        glNormal3f(-0.55f, 0.0f, -0.83f);
        glVertex3f(0, 0, -ht);
        glVertex3f(-hw, 0, 0);
        glVertex3f(0, baseL, -ht);
        glVertex3f(-hw * 0.75f, baseL, 0);
        glEnd();

        // Tapered Sharp Sword Point
        glBegin(GL_TRIANGLES);
        glNormal3f(0.3f, 0.7f, 0.6f);
        glVertex3f(0, baseL, ht);
        glVertex3f(hw * 0.75f, baseL, 0);
        glVertex3f(0, length, 0);

        glNormal3f(-0.3f, 0.7f, 0.6f);
        glVertex3f(0, baseL, ht);
        glVertex3f(0, length, 0);
        glVertex3f(-hw * 0.75f, baseL, 0);

        glNormal3f(0.3f, 0.7f, -0.6f);
        glVertex3f(0, baseL, -ht);
        glVertex3f(0, length, 0);
        glVertex3f(hw * 0.75f, baseL, 0);

        glNormal3f(-0.3f, 0.7f, -0.6f);
        glVertex3f(0, baseL, -ht);
        glVertex3f(-hw * 0.75f, baseL, 0);
        glVertex3f(0, length, 0);
        glEnd();
    }

    // 4. Solid Symmetrical Curved Medieval Heater Shield (+Z is convex embossed front, -Z is inner steel backing)
    static void drawCurvedHeaterShield(float w, float h, float curveDepth, Color4 faceCol, Color4 rimCol, Color4 crossCol) {
        const int segs = 10;
        const float hw = w * 0.5f;
        const float topY = h * 0.5f;
        const float waistY = -h * 0.18f;
        const float tipY = -h * 0.52f;
        const float thick = std::max(0.28f, w * 0.04f);

        // Outer Convex Face (+Z): Upper Heater Body
        glColor4f(faceCol.r, faceCol.g, faceCol.b, faceCol.a);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= segs; i++) {
            float t = (float)i / segs;
            float x = -hw + t * w;
            float z = std::cos((t - 0.5f) * 3.14159f) * curveDepth;
            float nx = -std::sin((t - 0.5f) * 3.14159f) * 0.55f;
            float nz = std::cos((t - 0.5f) * 3.14159f);
            glNormal3f(nx, 0.05f, nz);
            glVertex3f(x, topY, z);
            glVertex3f(x * 0.72f, waistY, z * 0.92f);
        }
        glEnd();

        // Outer Convex Tapered Shield Tip (+Z)
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, -0.22f, 1.0f);
        glVertex3f(0.0f, tipY, curveDepth * 0.45f);
        for (int i = segs; i >= 0; i--) {
            float t = (float)i / segs;
            float x = (-hw + t * w) * 0.72f;
            float z = std::cos((t - 0.5f) * 3.14159f) * curveDepth * 0.92f;
            glVertex3f(x, waistY, z);
        }
        glEnd();

        // Inner Steel Backing (-Z) so shield is thick & solid from every angle
        setMetalMaterial(50.0f);
        glColor4f(rimCol.r * 0.45f, rimCol.g * 0.45f, rimCol.b * 0.50f, faceCol.a);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= segs; i++) {
            float t = (float)i / segs;
            float x = -hw + t * w;
            float z = std::cos((t - 0.5f) * 3.14159f) * curveDepth - thick;
            glNormal3f(0, 0, -1);
            glVertex3f(x * 0.72f, waistY, z);
            glVertex3f(x, topY, z);
        }
        glEnd();
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0.0f, 0.0f, -1.0f);
        glVertex3f(0.0f, tipY, curveDepth * 0.45f - thick);
        for (int i = 0; i <= segs; i++) {
            float t = (float)i / segs;
            float x = (-hw + t * w) * 0.72f;
            float z = std::cos((t - 0.5f) * 3.14159f) * curveDepth * 0.92f - thick;
            glVertex3f(x, waistY, z);
        }
        glEnd();

        // Forged 3D Steel Top & Side Rim Trim
        setMetalMaterial(85.0f);
        glColor4f(rimCol.r, rimCol.g, rimCol.b, rimCol.a);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= segs; i++) {
            float t = (float)i / segs;
            float x = -hw + t * w;
            float z = std::cos((t - 0.5f) * 3.14159f) * curveDepth + 0.08f;
            glNormal3f(0, 1, 0.25f);
            glVertex3f(x, topY + 0.12f, z);
            glVertex3f(x, topY + 0.12f, z - thick - 0.16f);
        }
        glEnd();
        glLineWidth(2.2f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i <= segs; i++) {
            float t = (float)i / segs;
            float x = -hw + t * w;
            float z = std::cos((t - 0.5f) * 3.14159f) * curveDepth + 0.14f;
            glVertex3f(x, topY, z);
        }
        for (int i = segs; i >= 0; i--) {
            float t = (float)i / segs;
            float x = (-hw + t * w) * 0.72f;
            float z = std::cos((t - 0.5f) * 3.14159f) * curveDepth * 0.92f + 0.14f;
            glVertex3f(x, waistY, z);
        }
        glVertex3f(0.0f, tipY, curveDepth * 0.45f + 0.14f);
        glEnd();
        glLineWidth(1.0f);

        // Embossed Heraldic Cross + Central Brass Boss on +Z front
        setGoldMaterial(90.0f);
        glColor4f(crossCol.r, crossCol.g, crossCol.b, crossCol.a);
        float bossZ = curveDepth + 0.18f;
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glVertex3f(-w * 0.09f, topY * 0.78f, bossZ);
        glVertex3f( w * 0.09f, topY * 0.78f, bossZ);
        glVertex3f( w * 0.06f, tipY * 0.72f, bossZ * 0.82f);
        glVertex3f(-w * 0.06f, tipY * 0.72f, bossZ * 0.82f);

        glVertex3f(-hw * 0.68f, h * 0.12f, curveDepth * 0.72f + 0.16f);
        glVertex3f( hw * 0.68f, h * 0.12f, curveDepth * 0.72f + 0.16f);
        glVertex3f( hw * 0.68f, h * 0.01f, curveDepth * 0.72f + 0.16f);
        glVertex3f(-hw * 0.68f, h * 0.01f, curveDepth * 0.72f + 0.16f);
        glEnd();
        glPushMatrix();
        glTranslatef(0.0f, h * 0.065f, curveDepth + 0.05f);
        glScalef(1.0f, 1.0f, 0.55f);
        drawSphere(w * 0.16f, 5, 8, crossCol);
        glPopMatrix();
        resetMaterial();
    }

    // 5. Procedural Craggy Medieval Boulder (Multi-faceted with mossy cap)
    static void drawCraggyBoulder(float sx, float sy, float sz, int seed, Color4 col) {
        glColor4f(col.r, col.g, col.b, col.a);
        glPushMatrix();
        glScalef(sx, sy, sz);

        const int slices = 8;
        const int stacks = 6;
        for (int i = 0; i < stacks; i++) {
            float lat0 = 3.14159f * (-0.5f + (float)i / stacks);
            float lat1 = 3.14159f * (-0.5f + (float)(i + 1) / stacks);
            float z0 = std::sin(lat0), zr0 = std::cos(lat0);
            float z1 = std::sin(lat1), zr1 = std::cos(lat1);

            glBegin(GL_QUAD_STRIP);
            for (int j = 0; j <= slices; j++) {
                float lng = 2.0f * 3.14159f * (float)j / slices;
                float x = std::cos(lng), y = std::sin(lng);

                float noise0 = 1.0f + 0.22f * std::sin((float)(j * 7 + i * 13 + seed));
                float noise1 = 1.0f + 0.22f * std::sin((float)(j * 7 + (i + 1) * 13 + seed));

                float moss0 = (z0 > 0.35f) ? 0.10f : 0.0f;
                float moss1 = (z1 > 0.35f) ? 0.10f : 0.0f;

                glColor4f(col.r * (0.92f + 0.08f * z1), col.g * (0.92f + 0.08f * z1) + moss1, col.b * (0.92f + 0.08f * z1), col.a);
                glNormal3f(x * zr1, z1, y * zr1);
                glVertex3f(noise1 * x * zr1, noise1 * z1, noise1 * y * zr1);

                glColor4f(col.r * (0.92f + 0.08f * z0), col.g * (0.92f + 0.08f * z0) + moss0, col.b * (0.92f + 0.08f * z0), col.a);
                glNormal3f(x * zr0, z0, y * zr0);
                glVertex3f(noise0 * x * zr0, noise0 * z0, noise0 * y * zr0);
            }
            glEnd();
        }
        glPopMatrix();
    }

    // 6. Realistic 3D Medieval Pine / Spruce Tree (4 layered rotated tiers + flared roots)
    static void drawMedievalPine(float trunkH, float foliageR, Color4 trunkCol, Color4 foliageCol) {
        // Flared root buttresses
        for (int r = 0; r < 4; r++) {
            float ang = (float)r * 1.5708f + 0.3f;
            glPushMatrix();
            glRotatef(ang * 57.2958f, 0, 1, 0);
            glTranslatef(foliageR * 0.18f, trunkH * 0.06f, 0.0f);
            glRotatef(-32.0f, 0, 0, 1);
            drawTaperedLimb(foliageR * 0.10f, foliageR * 0.03f, trunkH * 0.20f, 5, trunkCol);
            glPopMatrix();
        }
        // Tapered Trunk
        drawTaperedLimb(foliageR * 0.24f, foliageR * 0.10f, trunkH, 8, trunkCol);

        // 4 Layered Conical Pine Boughs with alternating rotations and depth shading
        float layerY[4] = { trunkH * 0.35f, trunkH * 0.56f, trunkH * 0.76f, trunkH * 0.94f };
        float layerR[4] = { foliageR * 1.06f, foliageR * 0.86f, foliageR * 0.64f, foliageR * 0.40f };
        float layerH[4] = { trunkH * 0.44f, trunkH * 0.40f, trunkH * 0.36f, trunkH * 0.34f };

        for (int l = 0; l < 4; l++) {
            glPushMatrix();
            glTranslatef(0, layerY[l], 0);
            glRotatef(l * 24.0f, 0, 1, 0);
            Color4 shadeCol(
                std::min(1.0f, foliageCol.r * (0.78f + l * 0.12f)),
                std::min(1.0f, foliageCol.g * (0.82f + l * 0.11f)),
                std::min(1.0f, foliageCol.b * (0.78f + l * 0.10f))
            );
            drawCone(layerR[l], layerH[l], 9, shadeCol);
            glPopMatrix();
        }
    }

    // 6B. Realistic 3D Medieval Broadleaf / Oak Tree (flared roots, boughs & 6 asymmetric foliage puffs)
    static void drawMedievalBroadleafTree(float trunkH, float foliageR, Color4 trunkCol, Color4 foliageCol) {
        // Flared root spurs
        for (int r = 0; r < 3; r++) {
            glPushMatrix();
            glRotatef((float)r * 120.0f + 15.0f, 0, 1, 0);
            glTranslatef(foliageR * 0.20f, trunkH * 0.05f, 0.0f);
            glRotatef(-36.0f, 0, 0, 1);
            drawTaperedLimb(foliageR * 0.12f, foliageR * 0.04f, trunkH * 0.22f, 5, trunkCol);
            glPopMatrix();
        }
        // Gnarled Wooden Trunk
        drawTaperedLimb(foliageR * 0.28f, foliageR * 0.15f, trunkH, 8, trunkCol);

        // Exposed main supporting boughs branching into crown
        float canopyBaseY = trunkH * 0.72f;
        for (int b = 0; b < 3; b++) {
            glPushMatrix();
            glTranslatef(0.0f, canopyBaseY * 0.86f, 0.0f);
            glRotatef((float)b * 120.0f, 0, 1, 0);
            glRotatef(38.0f, 0, 0, 1);
            drawTaperedLimb(foliageR * 0.11f, foliageR * 0.05f, foliageR * 0.55f, 5, trunkCol);
            glPopMatrix();
        }

        // Rich Crown: Central high canopy + 4 asymmetrical flanking clusters + sunlit top tuft
        glPushMatrix();
        glTranslatef(0.0f, canopyBaseY + foliageR * 0.58f, 0.0f);
        drawDome(foliageR * 0.84f, 6, 9, foliageCol);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(foliageR * 0.14f, canopyBaseY + foliageR * 0.92f, -foliageR * 0.10f);
        drawDome(foliageR * 0.54f, 5, 8, Color4(std::min(1.0f, foliageCol.r * 1.15f), std::min(1.0f, foliageCol.g * 1.14f), foliageCol.b * 0.95f));
        glPopMatrix();

        for (int i = 0; i < 4; i++) {
            float ang = (float)i * 1.5708f + 0.35f;
            float ox = std::cos(ang) * foliageR * 0.50f;
            float oz = std::sin(ang) * foliageR * 0.50f;
            float oy = canopyBaseY + foliageR * (0.20f + (i % 2) * 0.14f);
            glPushMatrix();
            glTranslatef(ox, oy, oz);
            Color4 clusterCol(
                std::min(1.0f, foliageCol.r * (0.85f + (float)(i % 3) * 0.11f)),
                std::min(1.0f, foliageCol.g * (0.88f + (float)(i % 3) * 0.09f)),
                std::min(1.0f, foliageCol.b * (0.85f + (float)(i % 2) * 0.10f))
            );
            drawDome(foliageR * (0.64f + (i % 2) * 0.08f), 5, 8, clusterCol);
            glPopMatrix();
        }
    }

    // 6C. Lush Medieval Shrub / Bush
    static void drawMedievalBush(float radius, Color4 foliageCol) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        drawDome(radius, 5, 8, foliageCol);
        glPushMatrix();
        glTranslatef(radius * 0.35f, 0.0f, radius * 0.25f);
        Color4 col2(foliageCol.r * 1.1f, foliageCol.g * 1.05f, foliageCol.b * 0.95f);
        drawDome(radius * 0.75f, 5, 6, col2);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-radius * 0.3f, 0.0f, -radius * 0.2f);
        Color4 col3(foliageCol.r * 0.9f, foliageCol.g * 0.92f, foliageCol.b * 0.88f);
        drawDome(radius * 0.65f, 5, 6, col3);
        glPopMatrix();
        glPopMatrix();
    }

    // 7. Medieval Cheval de Frise (Anti-Cavalry Spiked Barricade)
    static void drawChevalDeFrise(float len, float h, Color4 woodCol, Color4 ironCol) {
        // Heavy octagonal central timber log
        drawCylinder(h * 0.18f, h * 0.18f, len, 8, woodCol);

        // Crossing sharpened iron-tipped wooden spikes
        for (float x = -len * 0.42f; x <= len * 0.42f; x += len * 0.22f) {
            glPushMatrix();
            glTranslatef(x, 0, 0);
            // Spike 1 (diagonal +45 deg)
            glPushMatrix();
            glRotatef(45.0f, 0, 0, 1);
            drawCylinder(h * 0.08f, 0.02f, h * 1.8f, 6, woodCol);
            glTranslatef(0, h * 0.85f, 0);
            setMetalMaterial();
            drawCone(h * 0.09f, h * 0.3f, 4, ironCol);
            resetMaterial();
            glPopMatrix();

            // Spike 2 (diagonal -45 deg)
            glPushMatrix();
            glRotatef(-45.0f, 0, 0, 1);
            drawCylinder(h * 0.08f, 0.02f, h * 1.8f, 6, woodCol);
            glTranslatef(0, h * 0.85f, 0);
            setMetalMaterial();
            drawCone(h * 0.09f, h * 0.3f, 4, ironCol);
            resetMaterial();
            glPopMatrix();
            glPopMatrix();
        }
    }

    // Standard Primitive Boxes and Cylinders (Cached Display Lists for High FPS at x10 Speed)
    static void drawBox(float w, float h, float d, Color4 col) {
        static GLuint s_unitBoxDL = 0;
        if (s_unitBoxDL == 0) {
            s_unitBoxDL = glGenLists(1);
            glNewList(s_unitBoxDL, GL_COMPILE);
            glBegin(GL_QUADS);
            glNormal3f(0.0f, 0.0f, 1.0f);
            glVertex3f(-0.5f, -0.5f,  0.5f); glVertex3f( 0.5f, -0.5f,  0.5f);
            glVertex3f( 0.5f,  0.5f,  0.5f); glVertex3f(-0.5f,  0.5f,  0.5f);

            glNormal3f(0.0f, 0.0f, -1.0f);
            glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(-0.5f,  0.5f, -0.5f);
            glVertex3f( 0.5f,  0.5f, -0.5f); glVertex3f( 0.5f, -0.5f, -0.5f);

            glNormal3f(0.0f, 1.0f, 0.0f);
            glVertex3f(-0.5f,  0.5f, -0.5f); glVertex3f(-0.5f,  0.5f,  0.5f);
            glVertex3f( 0.5f,  0.5f,  0.5f); glVertex3f( 0.5f,  0.5f, -0.5f);

            glNormal3f(0.0f, -1.0f, 0.0f);
            glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f( 0.5f, -0.5f, -0.5f);
            glVertex3f( 0.5f, -0.5f,  0.5f); glVertex3f(-0.5f, -0.5f,  0.5f);

            glNormal3f(1.0f, 0.0f, 0.0f);
            glVertex3f( 0.5f, -0.5f, -0.5f); glVertex3f( 0.5f,  0.5f, -0.5f);
            glVertex3f( 0.5f,  0.5f,  0.5f); glVertex3f( 0.5f, -0.5f,  0.5f);

            glNormal3f(-1.0f, 0.0f, 0.0f);
            glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(-0.5f, -0.5f,  0.5f);
            glVertex3f(-0.5f,  0.5f,  0.5f); glVertex3f(-0.5f,  0.5f, -0.5f);
            glEnd();
            glEndList();
        }
        glColor4f(col.r, col.g, col.b, col.a);
        glPushMatrix();
        glScalef(w, h, d);
        glCallList(s_unitBoxDL);
        glPopMatrix();
    }

    static void drawCylinder(float rBottom, float rTop, float h, int segs, Color4 col) {
        if (std::abs(rBottom - rTop) < 0.001f && rBottom > 0.001f && std::abs(h) > 0.001f) {
            static GLuint s_unitCylDL = 0;
            if (s_unitCylDL == 0) {
                s_unitCylDL = glGenLists(1);
                glNewList(s_unitCylDL, GL_COMPILE);
                const float* cTab; const float* sTab; int sN;
                getUnitCircle(10, cTab, sTab, sN);
                glBegin(GL_QUAD_STRIP);
                for (int i = 0; i <= sN; i++) {
                    float x = cTab[i], z = sTab[i];
                    glNormal3f(x, 0.0f, z);
                    glVertex3f(x, 1.0f, z);
                    glVertex3f(x, 0.0f, z);
                }
                glEnd();
                glBegin(GL_TRIANGLE_FAN);
                glNormal3f(0.0f, 1.0f, 0.0f);
                glVertex3f(0.0f, 1.0f, 0.0f);
                for (int i = 0; i <= sN; i++) glVertex3f(cTab[i], 1.0f, sTab[i]);
                glEnd();
                glBegin(GL_TRIANGLE_FAN);
                glNormal3f(0.0f, -1.0f, 0.0f);
                glVertex3f(0.0f, 0.0f, 0.0f);
                for (int i = sN; i >= 0; i--) glVertex3f(cTab[i], 0.0f, sTab[i]);
                glEnd();
                glEndList();
            }
            glColor4f(col.r, col.g, col.b, col.a);
            glPushMatrix();
            glScalef(rBottom, h, rBottom);
            glCallList(s_unitCylDL);
            glPopMatrix();
            return;
        }
        drawTaperedLimb(rBottom, rTop, h, segs, col);
    }

    static void drawCone(float r, float h, int segs, Color4 col) {
        if (r > 0.001f && std::abs(h) > 0.001f) {
            static GLuint s_unitConeDL = 0;
            if (s_unitConeDL == 0) {
                s_unitConeDL = glGenLists(1);
                glNewList(s_unitConeDL, GL_COMPILE);
                const float* cTab; const float* sTab; int sN;
                getUnitCircle(10, cTab, sTab, sN);
                glBegin(GL_TRIANGLES);
                for (int i = 0; i < sN; i++) {
                    float nx0 = cTab[i] * 0.707f, nz0 = sTab[i] * 0.707f;
                    float nx1 = cTab[i + 1] * 0.707f, nz1 = sTab[i + 1] * 0.707f;
                    glNormal3f((nx0 + nx1) * 0.5f, 0.707f, (nz0 + nz1) * 0.5f);
                    glVertex3f(0.0f, 1.0f, 0.0f);
                    glNormal3f(nx0, 0.707f, nz0);
                    glVertex3f(cTab[i], 0.0f, sTab[i]);
                    glNormal3f(nx1, 0.707f, nz1);
                    glVertex3f(cTab[i + 1], 0.0f, sTab[i + 1]);
                }
                glEnd();
                glBegin(GL_TRIANGLE_FAN);
                glNormal3f(0.0f, -1.0f, 0.0f);
                glVertex3f(0.0f, 0.0f, 0.0f);
                for (int i = sN; i >= 0; i--) glVertex3f(cTab[i], 0.0f, sTab[i]);
                glEnd();
                glEndList();
            }
            glColor4f(col.r, col.g, col.b, col.a);
            glPushMatrix();
            glScalef(r, h, r);
            glCallList(s_unitConeDL);
            glPopMatrix();
            return;
        }
        drawCylinder(r, 0.0f, h, segs, col);
    }

    static void drawDome(float r, int rings, int segs, Color4 col) {
        (void)rings; (void)segs;
        static GLuint s_unitDomeDL = 0;
        if (s_unitDomeDL == 0) {
            s_unitDomeDL = glGenLists(1);
            glNewList(s_unitDomeDL, GL_COMPILE);
            const float* cTab; const float* sTab; int sN;
            getUnitCircle(10, cTab, sTab, sN);
            const int rN = 3;
            float prevZ = 0.0f, prevZr = 1.0f;
            for (int i = 0; i < rN; i++) {
                float lat1 = 1.570796327f * (float)(i + 1) / (float)rN;
                float z1  = std::sin(lat1);
                float zr1 = std::cos(lat1);
                glBegin(GL_QUAD_STRIP);
                for (int j = 0; j <= sN; j++) {
                    float x = cTab[j], y = sTab[j];
                    glNormal3f(x * zr1, z1, y * zr1);
                    glVertex3f(zr1 * x, z1, zr1 * y);
                    glNormal3f(x * prevZr, prevZ, y * prevZr);
                    glVertex3f(prevZr * x, prevZ, prevZr * y);
                }
                glEnd();
                prevZ = z1;
                prevZr = zr1;
            }
            glEndList();
        }
        glColor4f(col.r, col.g, col.b, col.a);
        glPushMatrix();
        glScalef(r, r, r);
        glCallList(s_unitDomeDL);
        glPopMatrix();
    }

    static void drawOctahedron(float r, Color4 col) {
        static GLuint s_unitOctaDL = 0;
        if (s_unitOctaDL == 0) {
            s_unitOctaDL = glGenLists(1);
            glNewList(s_unitOctaDL, GL_COMPILE);
            glBegin(GL_TRIANGLES);
            glNormal3f(0.577f, 0.577f, 0.577f);
            glVertex3f(0, 1, 0); glVertex3f(1, 0, 0); glVertex3f(0, 0, 1);
            glNormal3f(-0.577f, 0.577f, 0.577f);
            glVertex3f(0, 1, 0); glVertex3f(0, 0, 1); glVertex3f(-1, 0, 0);
            glNormal3f(-0.577f, 0.577f, -0.577f);
            glVertex3f(0, 1, 0); glVertex3f(-1, 0, 0); glVertex3f(0, 0, -1);
            glNormal3f(0.577f, 0.577f, -0.577f);
            glVertex3f(0, 1, 0); glVertex3f(0, 0, -1); glVertex3f(1, 0, 0);

            glNormal3f(0.577f, -0.577f, 0.577f);
            glVertex3f(0, -1, 0); glVertex3f(0, 0, 1); glVertex3f(1, 0, 0);
            glNormal3f(-0.577f, -0.577f, 0.577f);
            glVertex3f(0, -1, 0); glVertex3f(-1, 0, 0); glVertex3f(0, 0, 1);
            glNormal3f(-0.577f, -0.577f, -0.577f);
            glVertex3f(0, -1, 0); glVertex3f(0, 0, -1); glVertex3f(-1, 0, 0);
            glNormal3f(0.577f, -0.577f, -0.577f);
            glVertex3f(0, -1, 0); glVertex3f(1, 0, 0); glVertex3f(0, 0, -1);
            glEnd();
            glEndList();
        }
        glColor4f(col.r, col.g, col.b, col.a);
        glPushMatrix();
        glScalef(r, r, r);
        glCallList(s_unitOctaDL);
        glPopMatrix();
    }

    // 8. Full 3D Sphere (Cached Unit Display List)
    static void drawSphere(float r, int rings, int segs, Color4 col) {
        (void)rings; (void)segs;
        static GLuint s_unitSphereDL = 0;
        if (s_unitSphereDL == 0) {
            s_unitSphereDL = glGenLists(1);
            glNewList(s_unitSphereDL, GL_COMPILE);
            const float* cTab; const float* sTab; int sN;
            getUnitCircle(10, cTab, sTab, sN);
            const int rN = 3;
            for (int hemi = 0; hemi < 2; ++hemi) {
                float signY = (hemi == 0) ? 1.0f : -1.0f;
                float prevZ = 0.0f, prevZr = 1.0f;
                for (int i = 0; i < rN; i++) {
                    float lat1 = 1.570796327f * (float)(i + 1) / (float)rN;
                    float z1 = std::sin(lat1) * signY;
                    float zr1 = std::cos(lat1);
                    glBegin(GL_QUAD_STRIP);
                    for (int j = 0; j <= sN; j++) {
                        float x = cTab[j], y = sTab[j];
                        glNormal3f(x * zr1, z1, y * zr1);
                        glVertex3f(zr1 * x, z1, zr1 * y);
                        glNormal3f(x * prevZr, prevZ, y * prevZr);
                        glVertex3f(prevZr * x, prevZ, prevZr * y);
                    }
                    glEnd();
                    prevZ = z1;
                    prevZr = zr1;
                }
            }
            glEndList();
        }
        glColor4f(col.r, col.g, col.b, col.a);
        glPushMatrix();
        glScalef(r, r, r);
        glCallList(s_unitSphereDL);
        glPopMatrix();
    }

    // 9. Scaled Diamond / Faceted Crystal Gem
    static void drawDiamond(float radius, float thickness, Color4 col) {
        glPushMatrix();
        glScalef(radius, radius, thickness);
        drawOctahedron(1.0f, col);
        glPopMatrix();
    }

    // 10. Smooth 3D Torus (Aura Ring / Halo) - Cached Display Lists per Tube Ratio
    static void drawTorus(float mainR, float tubeR, int rings, int segs, Color4 col) {
        if (mainR <= 1e-4f || tubeR <= 1e-5f) return;
        (void)rings; (void)segs;
        float ratio = std::clamp(tubeR / mainR, 0.01f, 0.95f);
        int bucket = std::clamp((int)std::lround(ratio * 200.0f), 1, 190);
        static GLuint s_torusCache[192] = {};
        GLuint dl = s_torusCache[bucket];
        if (dl == 0) {
            dl = glGenLists(1);
            if (dl != 0) {
                float qTube = (float)bucket / 200.0f;
                const float* cU; const float* sU; int rN;
                const float* cV; const float* sV; int sN;
                getUnitCircle(12, cU, sU, rN);
                getUnitCircle(8,  cV, sV, sN);
                glNewList(dl, GL_COMPILE);
                for (int i = 0; i < rN; i++) {
                    float cu0 = cU[i], su0 = sU[i];
                    float cu1 = cU[i + 1], su1 = sU[i + 1];
                    glBegin(GL_QUAD_STRIP);
                    for (int j = 0; j <= sN; j++) {
                        float cv = cV[j], sv = sV[j];
                        float r = 1.0f + qTube * cv;
                        glNormal3f(cv * cu0, sv, cv * su0);
                        glVertex3f(r * cu0, qTube * sv, r * su0);
                        glNormal3f(cv * cu1, sv, cv * su1);
                        glVertex3f(r * cu1, qTube * sv, r * su1);
                    }
                    glEnd();
                }
                glEndList();
                s_torusCache[bucket] = dl;
            }
        }
        if (dl != 0) {
            glColor4f(col.r, col.g, col.b, col.a);
            glPushMatrix();
            glScalef(mainR, mainR, mainR);
            glCallList(dl);
            glPopMatrix();
            return;
        }
        glColor4f(col.r, col.g, col.b, col.a);
        const float* cU; const float* sU; int rN;
        const float* cV; const float* sV; int sN;
        getUnitCircle(rings, cU, sU, rN);
        getUnitCircle(segs, cV, sV, sN);
        for (int i = 0; i < rN; i++) {
            float cu0 = cU[i], su0 = sU[i];
            float cu1 = cU[i + 1], su1 = sU[i + 1];
            glBegin(GL_QUAD_STRIP);
            for (int j = 0; j <= sN; j++) {
                float cv = cV[j], sv = sV[j];
                float r = mainR + tubeR * cv;
                glNormal3f(cv * cu0, sv, cv * su0);
                glVertex3f(r * cu0, tubeR * sv, r * su0);
                glNormal3f(cv * cu1, sv, cv * su1);
                glVertex3f(r * cu1, tubeR * sv, r * su1);
            }
            glEnd();
        }
    }

    // 11. Age of Empires RTS Unit Selection Circle
    static void drawSelectionRing(float x, float z, float radius, float animTime) {
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glPushMatrix();
        glTranslatef(x, 0.25f, z);

        // Inner glowing translucent disc
        float pulse = 0.20f + 0.08f * std::sin(animTime * 6.0f);
        glColor4f(0.15f, 0.95f, 0.35f, pulse);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.0f, 0.0f);
        const int segs = 24;
        for (int i = 0; i <= segs; i++) {
            float angle = (float)i / segs * 2.0f * 3.14159265f;
            glVertex3f(std::cos(angle) * (radius * 0.92f), 0.0f, std::sin(angle) * (radius * 0.92f));
        }
        glEnd();

        // Outer bright perimeter ring
        glLineWidth(2.5f);
        glColor4f(0.3f, 1.0f, 0.45f, 0.95f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segs; i++) {
            float angle = (float)i / segs * 2.0f * 3.14159265f;
            glVertex3f(std::cos(angle) * radius, 0.0f, std::sin(angle) * radius);
        }
        glEnd();

        // 4 Rotating corner brackets / ticks (Age of Empires style)
        glRotatef(animTime * 45.0f, 0, 1, 0);
        glColor4f(1.0f, 0.95f, 0.3f, 0.95f);
        for (int b = 0; b < 4; b++) {
            glPushMatrix();
            glRotatef(b * 90.0f, 0, 1, 0);
            glBegin(GL_LINES);
            glVertex3f(radius - 2.5f, 0.0f, 0.0f);
            glVertex3f(radius + 2.5f, 0.0f, 0.0f);
            glVertex3f(radius, 0.0f, -2.5f);
            glVertex3f(radius, 0.0f, 2.5f);
            glEnd();
            glPopMatrix();
        }

        glLineWidth(1.0f);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }

    // 12. RTS Waypoint Command Marker (Expanding Ripple & Cross Arrows)
    static void drawCommandMarker(const Vec3& pos, float life, float maxLife, bool isAttack) {
        if (life >= maxLife) return;
        float t = life / maxLife; // 0.0 -> 1.0
        float alpha = std::clamp(1.0f - t, 0.0f, 1.0f);
        float ringR = 3.5f + t * 14.0f;

        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glPushMatrix();
        glTranslatef(pos.x, 0.35f, pos.z);

        Color4 col = isAttack ? Color4(1.0f, 0.25f, 0.25f, alpha) : Color4(0.25f, 1.0f, 0.45f, alpha);
        glColor4f(col.r, col.g, col.b, col.a);

        // Expanding circle
        glLineWidth(2.5f);
        glBegin(GL_LINE_LOOP);
        const int segs = 20;
        for (int i = 0; i < segs; i++) {
            float angle = (float)i / segs * 2.0f * 3.14159265f;
            glVertex3f(std::cos(angle) * ringR, 0.0f, std::sin(angle) * ringR);
        }
        glEnd();

        // 4 Inward converging arrow ticks towards center
        float inR = std::max(1.0f, 7.0f * (1.0f - t));
        float outR = inR + 5.0f;
        glBegin(GL_LINES);
        glVertex3f( inR, 0.0f, 0.0f); glVertex3f( outR, 0.0f, 0.0f);
        glVertex3f(-inR, 0.0f, 0.0f); glVertex3f(-outR, 0.0f, 0.0f);
        glVertex3f(0.0f, 0.0f,  inR); glVertex3f(0.0f, 0.0f,  outR);
        glVertex3f(0.0f, 0.0f, -inR); glVertex3f(0.0f, 0.0f, -outR);
        glEnd();

        glLineWidth(1.0f);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }

    // 12B. Boss Ability Telegraph Circle (Outer warning ring + expanding inner fill ring)
    static void drawGroundTelegraphCircle(float x, float z, float radius, float fillPct, const Color4& col, float pulseTime = 0.0f) {
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glPushMatrix();
        glTranslatef(x, 0.30f, z);

        const int segs = 36;
        float pulse = 0.85f + 0.15f * std::sin(pulseTime * 10.0f);

        // Translucent warning disc
        glColor4f(col.r, col.g, col.b, 0.16f * pulse);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, 0.0f, 0.0f);
        for (int i = 0; i <= segs; i++) {
            float a = (float)i / segs * 6.2831853f;
            glVertex3f(std::cos(a) * radius, 0.0f, std::sin(a) * radius);
        }
        glEnd();

        // Expanding countdown fill disc
        float innerR = std::clamp(fillPct, 0.0f, 1.0f) * radius;
        if (innerR > 0.5f) {
            glColor4f(col.r, col.g, col.b, 0.32f);
            glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, 0.02f, 0.0f);
            for (int i = 0; i <= segs; i++) {
                float a = (float)i / segs * 6.2831853f;
                glVertex3f(std::cos(a) * innerR, 0.02f, std::sin(a) * innerR);
            }
            glEnd();
        }

        // Crisp outer boundary ring
        glLineWidth(3.0f);
        glColor4f(col.r, col.g, col.b, 0.95f * pulse);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segs; i++) {
            float a = (float)i / segs * 6.2831853f;
            glVertex3f(std::cos(a) * radius, 0.04f, std::sin(a) * radius);
        }
        glEnd();

        glLineWidth(1.0f);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }

    // 12C. Boss Charge Lane Telegraph (Rectangular corridor warning)
    static void drawGroundTelegraphLane(float xStart, float zCenter, float length, float halfWidth, float fillPct, const Color4& col) {
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        float xEnd = xStart - length;
        float xFill = xStart - length * std::clamp(fillPct, 0.0f, 1.0f);

        glColor4f(col.r, col.g, col.b, 0.18f);
        glBegin(GL_QUADS);
        glVertex3f(xStart, 0.28f, zCenter - halfWidth);
        glVertex3f(xEnd,   0.28f, zCenter - halfWidth);
        glVertex3f(xEnd,   0.28f, zCenter + halfWidth);
        glVertex3f(xStart, 0.28f, zCenter + halfWidth);
        glEnd();

        glColor4f(col.r, col.g, col.b, 0.38f);
        glBegin(GL_QUADS);
        glVertex3f(xStart, 0.31f, zCenter - halfWidth);
        glVertex3f(xFill,  0.31f, zCenter - halfWidth);
        glVertex3f(xFill,  0.31f, zCenter + halfWidth);
        glVertex3f(xStart, 0.31f, zCenter + halfWidth);
        glEnd();

        glLineWidth(2.5f);
        glColor4f(col.r, col.g, col.b, 0.95f);
        glBegin(GL_LINE_LOOP);
        glVertex3f(xStart, 0.34f, zCenter - halfWidth);
        glVertex3f(xEnd,   0.34f, zCenter - halfWidth);
        glVertex3f(xEnd,   0.34f, zCenter + halfWidth);
        glVertex3f(xStart, 0.34f, zCenter + halfWidth);
        glEnd();

        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }

    // 13. Sculpted Realistic Human Face (Organic Cranium, Brow, Cheekbones, Eyes, Nose, Lips, Jaw)
    static void drawHumanFace(float scale, const Color4& skinCol, const Color4& eyeCol = Color4(0.18f, 0.28f, 0.45f), bool hasBeard = false, const Color4& hairCol = Color4(0.25f, 0.18f, 0.12f)) {
        float mouthOpen = s_faceAnim.active ? std::clamp(s_faceAnim.mouthOpen, 0.0f, 1.0f) : 0.0f;
        float eyeBlink  = s_faceAnim.active ? std::clamp(s_faceAnim.eyeBlink, 0.0f, 1.0f) : 0.0f;
        float browMood  = s_faceAnim.active ? std::clamp(s_faceAnim.browMood, -1.0f, 1.0f) : 0.0f;
        float eyeLookZ  = s_faceAnim.active ? std::clamp(s_faceAnim.eyeLookYaw, -0.35f, 0.35f) : 0.0f;
        float eyeLookY  = s_faceAnim.active ? std::clamp(s_faceAnim.eyeLookPitch, -0.25f, 0.25f) : 0.0f;
        float smileAmt  = s_faceAnim.active ? std::clamp(s_faceAnim.smileAmount, 0.0f, 1.0f) : 0.0f;

        glPushMatrix();
        glScalef(scale, scale, scale);
        setSkinMaterial();

        // A. Anatomical Cranium & Sculpted Jawline (Slightly deeper X, taller Y, narrower Z)
        glPushMatrix();
        glScalef(1.05f, 1.18f, 0.94f);
        drawSphere(2.25f, 7, 12, skinCol);
        glPopMatrix();

        // Tapered Chin / Jaw Mass (drops gently when speaking)
        glPushMatrix();
        glTranslatef(0.95f - mouthOpen * 0.08f, -1.25f - mouthOpen * 0.22f, 0.0f);
        glScalef(1.1f, 0.85f, 0.85f);
        drawSphere(1.45f, 5, 10, skinCol);
        glPopMatrix();

        // Brow Ridge (gives realistic eye depth)
        glPushMatrix();
        glTranslatef(1.80f, 0.78f + browMood * 0.06f, 0.0f);
        glScalef(0.55f, 0.32f, 1.55f);
        drawSphere(1.1f, 4, 8, Color4(skinCol.r * 0.93f, skinCol.g * 0.90f, skinCol.b * 0.88f));
        glPopMatrix();

        // B. Sculpted Ears (Left & Right)
        for (int e = -1; e <= 1; e += 2) {
            glPushMatrix();
            glTranslatef(-0.15f, 0.05f, (float)e * 2.15f);
            glScalef(0.55f, 0.95f, 0.35f);
            drawSphere(0.9f, 4, 6, skinCol);
            glPopMatrix();
        }

        // C. Hair Cap / Back & Sides
        setClothMaterial();
        glPushMatrix();
        glTranslatef(-0.45f, 0.95f, 0.0f);
        glScalef(1.02f, 0.95f, 0.98f);
        drawSphere(2.22f, 6, 10, hairCol);
        glPopMatrix();

        // D. Expressive Eyebrows (Left & Right Arches)
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(1.92f, 0.96f + browMood * 0.14f, (float)side * 0.92f);
            glRotatef((float)side * (8.0f - browMood * 7.5f), 1, 0, 0);
            drawBox(0.32f, 0.24f, 0.88f, hairCol);
            glPopMatrix();
        }

        // E. Expressive Spherical Eyes with Realistic Blinking & Partner Eye-Contact Glance
        Color4 sclera(0.96f, 0.96f, 0.95f);
        float eyeOpenScaleY = std::max(0.08f, 1.0f - eyeBlink * 0.92f);
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(1.94f, 0.38f, (float)side * 0.92f);
            glScalef(0.55f, 0.75f * eyeOpenScaleY, 0.85f);
            drawSphere(0.52f, 4, 8, sclera);
            glTranslatef(0.35f, eyeLookY * 0.18f, eyeLookZ * 0.28f);
            drawSphere(0.34f, 4, 8, eyeCol);
            glTranslatef(0.18f, 0.0f, eyeLookZ * 0.08f);
            drawSphere(0.19f, 3, 6, Color4(0.06f, 0.06f, 0.08f));
            glPopMatrix();

            // Upper Eyelid fold sweeping down smoothly during blink
            if (eyeBlink > 0.04f) {
                setSkinMaterial();
                glPushMatrix();
                glTranslatef(2.04f, 0.56f - eyeBlink * 0.18f, (float)side * 0.92f);
                glScalef(0.45f, 0.18f + eyeBlink * 0.36f, 0.92f);
                drawSphere(0.50f, 4, 6, Color4(skinCol.r * 0.90f, skinCol.g * 0.86f, skinCol.b * 0.84f));
                glPopMatrix();
                setClothMaterial();
            }
        }

        // F. Protruding Sculpted 3D Nose (Bridge + Tip + Nostrils)
        setSkinMaterial();
        Color4 noseCol(skinCol.r * 0.92f, skinCol.g * 0.86f, skinCol.b * 0.82f);
        glPushMatrix();
        glTranslatef(2.15f, -0.05f, 0.0f);
        glRotatef(-22.0f, 0, 0, 1);
        drawTaperedLimb(0.42f, 0.24f, 1.05f, 6, noseCol);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(2.42f, -0.35f, 0.0f);
        drawSphere(0.36f, 4, 6, noseCol);
        glPopMatrix();

        // G. Animated Conversational Lips & Oral Opening (Lip-Sync Articulation)
        Color4 lipCol(0.76f, 0.44f, 0.42f);
        if (mouthOpen > 0.04f) {
            // Oral Cavity Interior
            glPushMatrix();
            glTranslatef(1.98f, -0.95f - mouthOpen * 0.06f, 0.0f);
            glScalef(0.36f, 0.18f + mouthOpen * 0.32f, 0.82f);
            drawSphere(0.58f, 4, 8, Color4(0.20f, 0.07f, 0.08f));
            glPopMatrix();

            // Upper Lip
            glPushMatrix();
            glTranslatef(2.06f, -0.84f + smileAmt * 0.04f, 0.0f);
            glScalef(0.42f, 0.16f, 0.95f);
            drawSphere(0.64f, 4, 8, lipCol);
            glPopMatrix();

            // Lower Lip dropping with syllable articulation
            glPushMatrix();
            glTranslatef(2.04f - mouthOpen * 0.04f, -0.96f - mouthOpen * 0.24f, 0.0f);
            glScalef(0.42f, 0.16f, 0.90f);
            drawSphere(0.62f, 4, 8, lipCol);
            glPopMatrix();
        } else {
            glPushMatrix();
            glTranslatef(2.05f, -0.92f + smileAmt * 0.05f, 0.0f);
            glScalef(0.45f, 0.23f, 1.0f + smileAmt * 0.12f);
            drawSphere(0.68f, 4, 8, lipCol);
            glPopMatrix();
        }

        // H. Optional Sculpted Beard (follows jaw movement slightly)
        if (hasBeard) {
            setClothMaterial();
            glPushMatrix();
            glTranslatef(1.45f - mouthOpen * 0.04f, -1.65f - mouthOpen * 0.16f, 0.0f);
            glScalef(0.85f, 1.05f, 1.0f);
            drawTaperedLimb(0.55f, 1.45f, 1.75f, 8, hairCol);
            glPopMatrix();
        }

        resetMaterial();
        glPopMatrix();
    }

    // 14. Sculpted Undead Skull / Decayed Face (Sunken Orbit Sockets, Glowing Eyes, Nasal Cavity, Hinged Fangs)
    static void drawUndeadFace(float scale, const Color4& fleshCol, const Color4& eyeGlowCol = Color4(1.0f, 0.22f, 0.12f), float jawOpen = 0.0f) {
        if (s_faceAnim.active) {
            jawOpen = std::max(jawOpen, s_faceAnim.mouthOpen * 0.95f);
        }
        glPushMatrix();
        glScalef(scale, scale, scale);
        setBoneMaterial();

        // A. Decaying Cranium & Cheekbones
        glPushMatrix();
        glScalef(1.05f, 1.12f, 0.92f);
        drawSphere(2.15f, 6, 10, fleshCol);
        glPopMatrix();

        // Zygomatic Cheekbones
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(1.65f, -0.15f, (float)side * 1.15f);
            drawSphere(0.62f, 4, 6, fleshCol);
            glPopMatrix();
        }

        // B. Deep Sunken Eye Sockets & Piercing Glowing Eyes
        Color4 socketCol(0.05f, 0.05f, 0.07f);
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(1.82f, 0.40f, (float)side * 0.92f);
            glScalef(0.5f, 0.85f, 0.85f);
            drawSphere(0.62f, 4, 6, socketCol);
            glTranslatef(0.32f, 0.0f, 0.0f);
            setCrystalMaterial(90.0f);
            drawSphere(0.38f, 4, 6, eyeGlowCol);
            glTranslatef(0.18f, 0.0f, 0.0f);
            drawSphere(0.18f, 3, 5, Color4(1.0f, 1.0f, 0.88f));
            setBoneMaterial();
            glPopMatrix();
        }

        // C. Hollow Nasal Cavity
        glPushMatrix();
        glTranslatef(2.12f, -0.08f, 0.0f);
        drawBox(0.45f, 0.62f, 0.42f, Color4(0.05f, 0.05f, 0.06f));
        glPopMatrix();

        // D. Hinged Snarling Jaw & Sharp Fangs
        float jawDropAngle = -10.0f - jawOpen * 24.0f;
        glPushMatrix();
        glTranslatef(1.75f, -0.78f, 0.0f);
        // Upper Teeth & Canine Fangs
        for (int t = -2; t <= 2; t++) {
            glPushMatrix();
            glTranslatef(0.28f, -0.18f, (float)t * 0.28f);
            float fHeight = (std::abs(t) == 1) ? 0.42f : 0.26f;
            glRotatef(180.0f, 1, 0, 0);
            drawCone(0.13f, fHeight, 4, Color4(0.95f, 0.94f, 0.86f));
            glPopMatrix();
        }
        // Hinged Lower Jaw
        glRotatef(jawDropAngle, 0, 0, 1);
        glTranslatef(0.05f, -0.55f, 0.0f);
        drawBox(1.10f, 0.45f, 1.32f, fleshCol);
        for (int t = -2; t <= 2; t++) {
            glPushMatrix();
            glTranslatef(0.32f, 0.22f, (float)t * 0.28f);
            drawCone(0.12f, 0.28f, 4, Color4(0.95f, 0.94f, 0.86f));
            glPopMatrix();
        }
        glPopMatrix();

        resetMaterial();
        glPopMatrix();
    }

    // 15. Enchanted Weapon & Armor Skin 3D VFX Aura System (Additive Glow, Halo Rings, Lightning & Orbiting Shards)
    // Drawn along local +Y axis from y = 0 to y = length with radial span = radius.
    static void drawSkinVfxAura(float animTime, int vfxStyle, float glowIntensity, const Color4& prim, const Color4& acc, float radius = 2.6f, float length = 10.0f) {
        if (vfxStyle <= 0 || glowIntensity <= 0.05f) return;

        float intensity = std::clamp(glowIntensity, 0.15f, 1.35f);
        float pulse = 0.85f + 0.15f * std::sin(animTime * 6.5f);
        float alpha = std::clamp(0.38f * intensity * pulse, 0.12f, 0.88f);

        glPushMatrix();
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);

        if (vfxStyle == 1 || vfxStyle == 6) {
            // SolarFire (1) & BloodDragon (6): Spiraling ember wisps + flame collar rings
            Color4 outerCol = (vfxStyle == 1) ? Color4(1.0f, 0.55f, 0.12f, alpha) : Color4(0.98f, 0.16f, 0.22f, alpha);
            Color4 coreCol  = (vfxStyle == 1) ? Color4(1.0f, 0.92f, 0.35f, alpha * 0.95f) : Color4(1.0f, 0.45f, 0.22f, alpha * 0.95f);
            glPushMatrix();
            glTranslatef(0.0f, length * 0.15f, 0.0f);
            glRotatef(90.0f, 1, 0, 0);
            drawTorus(radius * 0.85f, 0.12f * intensity, 6, 16, outerCol);
            glPopMatrix();

            int count = (vfxStyle == 6) ? 6 : 5;
            for (int i = 0; i < count; i++) {
                float phase = std::fmod(animTime * 1.45f + (float)i / (float)count, 1.0f);
                float ang = phase * 6.28318f * (vfxStyle == 6 ? 1.5f : 1.0f) + (float)i * 1.25f;
                float r = radius * (0.55f + 0.35f * (1.0f - phase));
                float sz = (0.28f + 0.22f * intensity) * (1.0f - phase * 0.55f);
                glPushMatrix();
                glTranslatef(std::cos(ang) * r, phase * length * 0.95f, std::sin(ang) * r);
                glRotatef(animTime * 220.0f, 0.5f, 1.0f, 0.3f);
                drawOctahedron(sz, (i % 2 == 0) ? coreCol : outerCol);
                glPopMatrix();
            }
        } else if (vfxStyle == 2 || vfxStyle == 7) {
            // GlacialFrost (2) & EmeraldNature (7): Orbiting crystal shards & tilted frost/jade rings
            Color4 ringCol = (vfxStyle == 2) ? Color4(0.48f, 0.92f, 1.0f, alpha * 0.85f) : Color4(0.28f, 0.98f, 0.62f, alpha * 0.85f);
            Color4 gemCol  = (vfxStyle == 2) ? Color4(0.88f, 1.0f, 1.0f, alpha) : Color4(0.65f, 1.0f, 0.78f, alpha);
            for (int r = 0; r < 2; r++) {
                glPushMatrix();
                glTranslatef(0.0f, length * (0.35f + 0.35f * r), 0.0f);
                glRotatef(75.0f + (r == 0 ? 18.0f : -18.0f), 1, 0, 0);
                glRotatef(animTime * (r == 0 ? 95.0f : -125.0f), 0, 0, 1);
                drawTorus(radius * (0.78f - 0.14f * r), 0.09f * intensity, 6, 16, ringCol);
                glPopMatrix();
            }
            for (int i = 0; i < 4; i++) {
                float ang = animTime * 2.8f + (float)i * 1.57079f;
                float yPos = length * (0.28f + 0.52f * (0.5f + 0.5f * std::sin(animTime * 3.0f + (float)i)));
                glPushMatrix();
                glTranslatef(std::cos(ang) * radius * 0.82f, yPos, std::sin(ang) * radius * 0.82f);
                glRotatef(animTime * 160.0f, 0, 1, 0);
                glScalef(0.65f, 1.35f, 0.65f);
                drawOctahedron(0.36f * intensity, gemCol);
                glPopMatrix();
            }
        } else if (vfxStyle == 3) {
            // ShadowVoid (3): Twin abyssal rings + dark-amethyst shards
            Color4 voidRing(acc.r, acc.g, acc.b, alpha * 0.85f);
            Color4 riftCore(0.95f, 0.35f, 1.0f, alpha);
            for (int k = 0; k < 2; k++) {
                glPushMatrix();
                glTranslatef(0.0f, length * 0.52f, 0.0f);
                glRotatef(animTime * (k == 0 ? 130.0f : -165.0f), 0.6f, 1.0f, (k == 0 ? 0.5f : -0.5f));
                glRotatef(70.0f, 1, 0, 0);
                drawTorus(radius * (0.85f + 0.12f * k), 0.11f * intensity, 6, 16, voidRing);
                glPopMatrix();
            }
            for (int i = 0; i < 4; i++) {
                float a = -animTime * 3.6f + (float)i * 1.57f;
                glPushMatrix();
                glTranslatef(std::cos(a) * radius * 0.90f, length * (0.25f + 0.18f * i), std::sin(a) * radius * 0.90f);
                drawOctahedron(0.34f * intensity, riftCore);
                glPopMatrix();
            }
        } else if (vfxStyle == 4) {
            // StormLightning (4): Snapping jagged lightning bolts around length + charged halo
            Color4 boltCol(0.65f, 0.96f, 1.0f, alpha);
            glLineWidth(2.0f);
            for (int b = 0; b < 2; b++) {
                float baseAng = animTime * 5.2f + (float)b * 3.14159f;
                glBegin(GL_LINE_STRIP);
                for (int s = 0; s <= 5; s++) {
                    float t = (float)s / 5.0f;
                    float jitter = std::sin(animTime * 32.0f + s * 4.3f + b * 2.1f) * radius * 0.42f;
                    float r = radius * 0.62f + jitter;
                    float a = baseAng + t * 2.4f;
                    glColor4f(boltCol.r, boltCol.g, boltCol.b, boltCol.a);
                    glVertex3f(std::cos(a) * r, t * length, std::sin(a) * r);
                }
                glEnd();
            }
            glLineWidth(1.0f);
            glPushMatrix();
            glTranslatef(0.0f, length * 0.45f, 0.0f);
            glRotatef(90.0f, 1, 0, 0);
            drawTorus(radius * 0.72f, 0.09f * intensity, 6, 14, Color4(0.45f, 0.92f, 1.0f, alpha * 0.75f));
            glPopMatrix();
        } else if (vfxStyle == 5 || vfxStyle == 8) {
            // HolyRadiant (5) & AstralPrism (8): Counter-rotating armillary rings + luminous starlight motes
            bool isPrism = (vfxStyle == 8);
            Color4 rCol1 = isPrism
                ? Color4(0.55f + 0.40f * std::sin(animTime * 3.2f), 0.75f + 0.25f * std::cos(animTime * 2.5f), 1.0f, alpha * 0.90f)
                : Color4(1.0f, 0.88f, 0.34f, alpha * 0.88f);
            Color4 rCol2 = isPrism
                ? Color4(0.95f, 0.55f + 0.40f * std::sin(animTime * 2.6f + 2.0f), 0.92f, alpha * 0.85f)
                : Color4(0.88f, 0.96f, 1.0f, alpha * 0.82f);

            int ringCount = isPrism ? 3 : 2;
            for (int r = 0; r < ringCount; r++) {
                glPushMatrix();
                glTranslatef(0.0f, length * 0.55f, 0.0f);
                glRotatef(animTime * (85.0f + r * 48.0f) * ((r % 2 == 0) ? 1.0f : -1.0f),
                          (r == 0) ? 1.0f : 0.4f, 1.0f, (r == 2) ? 1.0f : -0.4f);
                drawTorus(radius * (0.92f - 0.14f * r), 0.10f * intensity, 6, 18, (r % 2 == 0) ? rCol1 : rCol2);
                glPopMatrix();
            }
            for (int i = 0; i < (isPrism ? 6 : 4); i++) {
                float a = animTime * 3.1f + (float)i * (6.28318f / (isPrism ? 6.0f : 4.0f));
                float yy = length * (0.20f + 0.65f * ((float)i / 5.0f));
                glPushMatrix();
                glTranslatef(std::cos(a) * radius * 0.90f, yy, std::sin(a) * radius * 0.90f);
                glRotatef(animTime * 190.0f, 1, 1, 0);
                drawOctahedron(0.32f * intensity, (i % 2 == 0) ? rCol1 : rCol2);
                glPopMatrix();
            }
        }

        // Subtle luminous rim glow along center
        glPushMatrix();
        glTranslatef(0.0f, length * 0.5f, 0.0f);
        drawSphere(radius * 0.24f * pulse, 6, 6, Color4(acc.r, acc.g, acc.b, alpha * 0.42f));
        glPopMatrix();

        glDepthMask(GL_TRUE);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_LIGHTING);
        clearEmissive();
        glPopMatrix();
    }

    // =============================================================================================
    // STAGE LIGHTING, SKY DOME, WEATHER PARTICLES & GENERAL SKILL 3D VFX
    // =============================================================================================

    static void enableStageFog(const LightingEnvironmentState& L) {
        glEnable(GL_FOG);
        glFogi(GL_FOG_MODE, GL_LINEAR);
        float fogColor[] = { L.fogColor.r, L.fogColor.g, L.fogColor.b, 1.0f };
        glFogfv(GL_FOG_COLOR, fogColor);
        glFogf(GL_FOG_START, L.fogStart);
        glFogf(GL_FOG_END, L.fogEnd);
        glHint(GL_FOG_HINT, GL_FASTEST);
    }

    static void setupStageLighting(const LightingEnvironmentState& L,
                                   const Vec3& torchPosNorth, const Vec3& torchPosSouth,
                                   float flickerNorth, float flickerSouth) {
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float sunAmbient[]  = { L.sunAmbient.r,  L.sunAmbient.g,  L.sunAmbient.b,  1.0f };
        float sunDiffuse[]  = { L.sunDiffuse.r,  L.sunDiffuse.g,  L.sunDiffuse.b,  1.0f };
        float sunSpecular[] = { L.sunSpecular.r, L.sunSpecular.g, L.sunSpecular.b, 1.0f };
        float sunPos[]      = { L.lightDir.x,    L.lightDir.y,    L.lightDir.z,    0.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, sunAmbient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, sunDiffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpecular);
        glLightfv(GL_LIGHT0, GL_POSITION, sunPos);

        float tb = L.torchBoost;
        glEnable(GL_LIGHT1);
        float torchDiff1[] = { 1.15f * flickerNorth * tb, 0.62f * flickerNorth * tb, 0.22f * flickerNorth * tb, 1.0f };
        float torchSpec1[] = { 0.95f * flickerNorth * tb, 0.52f * flickerNorth * tb, 0.16f * flickerNorth * tb, 1.0f };
        float pos1[] = { torchPosNorth.x, torchPosNorth.y, torchPosNorth.z, 1.0f };
        glLightfv(GL_LIGHT1, GL_DIFFUSE, torchDiff1);
        glLightfv(GL_LIGHT1, GL_SPECULAR, torchSpec1);
        glLightfv(GL_LIGHT1, GL_POSITION, pos1);
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.00009f);

        glEnable(GL_LIGHT2);
        float torchDiff2[] = { 1.15f * flickerSouth * tb, 0.62f * flickerSouth * tb, 0.22f * flickerSouth * tb, 1.0f };
        float torchSpec2[] = { 0.95f * flickerSouth * tb, 0.52f * flickerSouth * tb, 0.16f * flickerSouth * tb, 1.0f };
        float pos2[] = { torchPosSouth.x, torchPosSouth.y, torchPosSouth.z, 1.0f };
        glLightfv(GL_LIGHT2, GL_DIFFUSE, torchDiff2);
        glLightfv(GL_LIGHT2, GL_SPECULAR, torchSpec2);
        glLightfv(GL_LIGHT2, GL_POSITION, pos2);
        glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.00009f);

        glEnable(GL_LIGHT3);
        float skyAmbient[]  = { L.skyFillAmbient.r, L.skyFillAmbient.g, L.skyFillAmbient.b, 1.0f };
        float skyDiffuse[]  = { L.skyFillDiffuse.r, L.skyFillDiffuse.g, L.skyFillDiffuse.b, 1.0f };
        float skySpecular[] = { 0.24f, 0.30f, 0.42f, 1.0f };
        float skyPos[]      = { -0.55f, 0.72f, -0.42f, 0.0f };
        glLightfv(GL_LIGHT3, GL_AMBIENT, skyAmbient);
        glLightfv(GL_LIGHT3, GL_DIFFUSE, skyDiffuse);
        glLightfv(GL_LIGHT3, GL_SPECULAR, skySpecular);
        glLightfv(GL_LIGHT3, GL_POSITION, skyPos);

        glEnable(GL_LIGHT4);
        float bounceScale = 1.0f - L.nightFactor * 0.35f;
        float bounceDiff[] = { 0.26f * bounceScale, 0.21f * bounceScale, 0.16f * bounceScale, 1.0f };
        float bouncePos[]  = { -0.35f, -0.65f, 0.65f, 0.0f };
        glLightfv(GL_LIGHT4, GL_DIFFUSE, bounceDiff);
        glLightfv(GL_LIGHT4, GL_POSITION, bouncePos);
    }

    static void drawStageSkyBackdrop(const StageEnvironmentProfile& env, const LightingEnvironmentState& L,
                                     float camEyeX, float camEyeZ, float animTime) {
        glDisable(GL_LIGHTING);
        glDisable(GL_FOG);
        glDepthMask(GL_FALSE);

        const float R = 3600.0f;
        const float H = 1900.0f;
        const float baseY = -220.0f;
        const int segs = 28;
        const float* cTab; const float* sTab; int sN;
        getUnitCircle(segs, cTab, sTab, sN);

        glPushMatrix();
        glTranslatef(camEyeX, 0.0f, camEyeZ);

        // Sky Horizon -> Zenith Gradient Wall
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= sN; i++) {
            float x = cTab[i] * R;
            float z = sTab[i] * R;
            glColor4f(L.skyZenith.r, L.skyZenith.g, L.skyZenith.b, 1.0f);
            glVertex3f(x, H, z);
            glColor4f(L.skyHorizon.r, L.skyHorizon.g, L.skyHorizon.b, 1.0f);
            glVertex3f(x, baseY, z);
        }
        glEnd();

        // Top zenith cap
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(L.skyZenith.r, L.skyZenith.g, L.skyZenith.b, 1.0f);
        glVertex3f(0.0f, H, 0.0f);
        for (int i = 0; i <= sN; i++) {
            glVertex3f(cTab[i] * R, H, sTab[i] * R);
        }
        glEnd();

        // Sun / Moon / Blood Moon / Eclipse Orb in distant northern sky
        float orbDist = 2700.0f;
        float orbX = 900.0f + L.lightDir.x * 650.0f;
        float orbY = 820.0f + L.lightDir.y * 420.0f;
        float orbZ = -orbDist;
        float orbR = L.isNight ? 95.0f : 115.0f;

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        // Outer luminous halo
        glColor4f(L.sunMoonColor.r, L.sunMoonColor.g, L.sunMoonColor.b, L.isNight ? 0.28f : 0.34f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(orbX, orbY, orbZ);
        for (int i = 0; i <= sN; i++) {
            glVertex3f(orbX + cTab[i] * (orbR * 2.2f), orbY + sTab[i] * (orbR * 2.2f), orbZ);
        }
        glEnd();

        // Core disc
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(L.sunMoonColor.r, L.sunMoonColor.g, L.sunMoonColor.b, 0.96f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(orbX, orbY, orbZ + 8.0f);
        for (int i = 0; i <= sN; i++) {
            glVertex3f(orbX + cTab[i] * orbR, orbY + sTab[i] * orbR, orbZ + 8.0f);
        }
        glEnd();

        if (env.weather == WeatherType::EclipseHaze) {
            glColor4f(0.04f, 0.02f, 0.07f, 0.98f);
            glBegin(GL_TRIANGLE_FAN);
            glVertex3f(orbX, orbY, orbZ + 14.0f);
            for (int i = 0; i <= sN; i++) {
                glVertex3f(orbX + cTab[i] * (orbR * 0.80f), orbY + sTab[i] * (orbR * 0.80f), orbZ + 14.0f);
            }
            glEnd();
        }

        // Deterministic Starfield at Dusk/Night
        if (L.nightFactor > 0.25f) {
            float starAlpha = std::clamp((L.nightFactor - 0.25f) * 1.25f, 0.0f, 0.95f);
            glPointSize(2.0f);
            glBegin(GL_POINTS);
            for (int i = 0; i < 120; i++) {
                float theta = (float)((i * 73 + env.stageNum * 19) % 360) * 0.017453f;
                float sy = 420.0f + (float)((i * 137) % 1150);
                float sr = 2600.0f;
                float tw = 0.55f + 0.45f * std::sin(animTime * (1.8f + (i % 5) * 0.4f) + (float)i);
                glColor4f(0.88f, 0.93f, 1.0f, starAlpha * tw);
                glVertex3f(std::cos(theta) * sr, sy, std::sin(theta) * sr);
            }
            glEnd();
            glPointSize(1.0f);
        }

        // Emerald Aurora Ribbon for Aurora Night stages
        if (env.timePreset == TimeOfDayPreset::EmeraldAuroraNight) {
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= 24; i++) {
                float t = (float)i / 24.0f;
                float ax = -2200.0f + t * 4400.0f;
                float az = -2300.0f + std::sin(t * 4.5f + animTime * 0.35f) * 280.0f;
                float ay = 950.0f + std::cos(t * 5.0f + animTime * 0.45f) * 110.0f;
                float a = std::sin(t * 3.14159f) * 0.28f;
                glColor4f(0.18f, 0.95f, 0.68f, a);
                glVertex3f(ax, ay, az);
                glColor4f(0.32f, 0.62f, 1.0f, 0.0f);
                glVertex3f(ax, ay + 280.0f, az);
            }
            glEnd();
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }

        glPopMatrix();
        glDepthMask(GL_TRUE);
        enableStageFog(L);
        glEnable(GL_LIGHTING);
    }

    static void drawWeatherEffects3D(WeatherType weather, float camLookX, float camLookZ,
                                     float animTime, const LightingEnvironmentState& L) {
        (void)L;
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glDepthMask(GL_FALSE);

        if (weather == WeatherType::Rain || weather == WeatherType::Thunderstorm) {
            bool isStorm = (weather == WeatherType::Thunderstorm);
            int dropCount = isStorm ? 260 : 200;
            float speed = isStorm ? 480.0f : 370.0f;
            float slantX = isStorm ? -38.0f : -22.0f;
            glLineWidth(isStorm ? 1.8f : 1.4f);
            glBegin(GL_LINES);
            for (int i = 0; i < dropCount; i++) {
                float h1 = (float)((i * 197 + 31) % 997) / 997.0f;
                float h2 = (float)((i * 389 + 73) % 991) / 991.0f;
                float h3 = (float)((i * 577 + 17) % 983) / 983.0f;
                float rx = camLookX + (h1 - 0.5f) * 1050.0f;
                float rz = camLookZ + (h2 - 0.5f) * 880.0f;
                float ry = 260.0f - std::fmod(animTime * speed + h3 * 260.0f, 260.0f);
                glColor4f(0.62f, 0.82f, 1.0f, isStorm ? 0.56f : 0.44f);
                glVertex3f(rx, ry, rz);
                glColor4f(0.42f, 0.68f, 0.95f, 0.14f);
                glVertex3f(rx + slantX * 0.25f, ry + 18.0f, rz + 3.0f);
            }
            glEnd();
            glLineWidth(1.0f);

            // Occasional deterministic lightning bolt flash in Thunderstorm
            if (isStorm) {
                float cycle = std::fmod(animTime, 5.2f);
                if (cycle < 0.24f) {
                    float flash = 1.0f - (cycle / 0.24f);
                    float bx = camLookX + std::sin(std::floor(animTime / 5.2f) * 3.7f) * 280.0f;
                    float bz = camLookZ - 140.0f;
                    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
                    glLineWidth(3.0f);
                    glColor4f(0.75f, 0.90f, 1.0f, flash * 0.90f);
                    glBegin(GL_LINE_STRIP);
                    for (int s = 0; s <= 6; s++) {
                        float t = (float)s / 6.0f;
                        float jx = (s == 0 || s == 6) ? 0.0f : std::sin((float)s * 4.7f + animTime * 40.0f) * 24.0f;
                        glVertex3f(bx + jx, 260.0f * (1.0f - t), bz);
                    }
                    glEnd();
                    glLineWidth(1.0f);
                    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                }
            }
        } else if (weather == WeatherType::Snowfall) {
            glBegin(GL_QUADS);
            for (int i = 0; i < 180; i++) {
                float h1 = (float)((i * 211 + 19) % 997) / 997.0f;
                float h2 = (float)((i * 401 + 53) % 991) / 991.0f;
                float h3 = (float)((i * 613 + 89) % 983) / 983.0f;
                float fy = 220.0f - std::fmod(animTime * 46.0f + h3 * 220.0f, 220.0f);
                float fx = camLookX + (h1 - 0.5f) * 1020.0f + std::sin(animTime * 1.8f + (float)i) * 16.0f;
                float fz = camLookZ + (h2 - 0.5f) * 860.0f + std::cos(animTime * 1.4f + (float)i) * 12.0f;
                float r = 1.6f + (i % 3) * 0.5f;
                glColor4f(0.88f, 0.96f, 1.0f, 0.72f);
                glVertex3f(fx - r, fy - r, fz);
                glVertex3f(fx + r, fy - r, fz);
                glVertex3f(fx + r, fy + r, fz);
                glVertex3f(fx - r, fy + r, fz);
            }
            glEnd();
        } else if (weather == WeatherType::Sunny) {
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glBegin(GL_QUADS);
            for (int i = 0; i < 6; i++) {
                float sx = camLookX - 380.0f + (float)i * 160.0f;
                float sz = camLookZ - 140.0f + (float)((i % 3) - 1) * 130.0f;
                float sw = 28.0f;
                float pulse = 0.055f + 0.025f * std::sin(animTime * 1.4f + (float)i);
                glColor4f(1.0f, 0.92f, 0.58f, 0.0f);
                glVertex3f(sx - sw, 260.0f, sz);
                glVertex3f(sx + sw, 260.0f, sz);
                glColor4f(1.0f, 0.88f, 0.45f, pulse);
                glVertex3f(sx + sw * 1.4f - 55.0f, 0.0f, sz + 35.0f);
                glVertex3f(sx - sw * 1.4f - 55.0f, 0.0f, sz + 35.0f);
            }
            for (int i = 0; i < 55; i++) {
                float h1 = (float)((i * 193 + 11) % 997) / 997.0f;
                float h2 = (float)((i * 367 + 41) % 991) / 991.0f;
                float mx = camLookX + (h1 - 0.5f) * 860.0f + std::sin(animTime + (float)i) * 10.0f;
                float mz = camLookZ + (h2 - 0.5f) * 720.0f;
                float my = 12.0f + std::fmod(animTime * 12.0f + (float)i * 9.0f, 110.0f);
                float r = 1.4f;
                glColor4f(1.0f, 0.90f, 0.45f, 0.45f);
                glVertex3f(mx - r, my - r, mz);
                glVertex3f(mx + r, my - r, mz);
                glVertex3f(mx + r, my + r, mz);
                glVertex3f(mx - r, my + r, mz);
            }
            glEnd();
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        } else if (weather == WeatherType::WindGale) {
            glLineWidth(1.6f);
            glBegin(GL_LINES);
            for (int i = 0; i < 100; i++) {
                float h1 = (float)((i * 223 + 29) % 997) / 997.0f;
                float h2 = (float)((i * 409 + 61) % 991) / 991.0f;
                float wx = camLookX - 520.0f + std::fmod(animTime * 420.0f + h1 * 1040.0f, 1040.0f);
                float wz = camLookZ + (h2 - 0.5f) * 820.0f + std::sin(animTime * 3.0f + (float)i) * 14.0f;
                float wy = 8.0f + (float)((i * 37) % 130);
                glColor4f(0.55f, 0.95f, 0.78f, 0.36f);
                glVertex3f(wx, wy, wz);
                glColor4f(0.55f, 0.95f, 0.78f, 0.0f);
                glVertex3f(wx - 34.0f, wy - 2.0f, wz - 6.0f);
            }
            glEnd();
            glLineWidth(1.0f);
        } else if (weather == WeatherType::MistyFog) {
            glBegin(GL_QUADS);
            for (int i = 0; i < 24; i++) {
                float h1 = (float)((i * 197 + 47) % 997) / 997.0f;
                float h2 = (float)((i * 331 + 83) % 991) / 991.0f;
                float mx = camLookX + (h1 - 0.5f) * 1100.0f + std::sin(animTime * 0.45f + (float)i) * 45.0f;
                float mz = camLookZ + (h2 - 0.5f) * 860.0f;
                float my = 10.0f + (float)(i % 4) * 5.0f;
                float r = 68.0f;
                glColor4f(0.72f, 0.86f, 0.88f, 0.11f);
                glVertex3f(mx - r, my, mz - r);
                glVertex3f(mx + r, my, mz - r);
                glVertex3f(mx + r, my, mz + r);
                glVertex3f(mx - r, my, mz + r);
            }
            glEnd();
        } else if (weather == WeatherType::AshHeatwave) {
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glBegin(GL_QUADS);
            for (int i = 0; i < 120; i++) {
                float h1 = (float)((i * 239 + 13) % 997) / 997.0f;
                float h2 = (float)((i * 449 + 71) % 991) / 991.0f;
                float h3 = (float)((i * 631 + 29) % 983) / 983.0f;
                float ay = std::fmod(animTime * 42.0f + h3 * 180.0f, 180.0f);
                float ax = camLookX + (h1 - 0.5f) * 980.0f + std::sin(animTime * 2.5f + (float)i) * 14.0f;
                float az = camLookZ + (h2 - 0.5f) * 820.0f;
                float r = 1.6f;
                glColor4f(1.0f, (i % 2 == 0) ? 0.55f : 0.25f, 0.08f, 0.72f);
                glVertex3f(ax - r, ay - r, az);
                glVertex3f(ax + r, ay - r, az);
                glVertex3f(ax + r, ay + r, az);
                glVertex3f(ax - r, ay + r, az);
            }
            glEnd();
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        } else if (weather == WeatherType::EclipseHaze) {
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glBegin(GL_QUADS);
            for (int i = 0; i < 95; i++) {
                float h1 = (float)((i * 251 + 17) % 997) / 997.0f;
                float h2 = (float)((i * 463 + 59) % 991) / 991.0f;
                float ey = std::fmod(animTime * 24.0f + (float)i * 7.0f, 160.0f);
                float ex = camLookX + (h1 - 0.5f) * 960.0f;
                float ez = camLookZ + (h2 - 0.5f) * 800.0f;
                float r = 1.8f;
                glColor4f((i % 2 == 0) ? 0.85f : 0.96f, 0.34f, 1.0f, 0.55f);
                glVertex3f(ex - r, ey - r, ez);
                glVertex3f(ex + r, ey - r, ez);
                glVertex3f(ex + r, ey + r, ez);
                glVertex3f(ex - r, ey + r, ez);
            }
            glEnd();
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }

        glDepthMask(GL_TRUE);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_LIGHTING);
    }

    static void drawLightningArc3D(const Vec3& from, const Vec3& to, float lifeNorm, const Color4& col, float animTime) {
        float fade = std::clamp(1.0f - lifeNorm, 0.0f, 1.0f);
        if (fade <= 0.01f) return;
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);

        const int segs = 7;
        for (int pass = 0; pass < 2; pass++) {
            glLineWidth(pass == 0 ? 4.2f : 1.8f);
            glColor4f(pass == 0 ? col.r : 1.0f, pass == 0 ? col.g : 1.0f, pass == 0 ? col.b : 1.0f, fade * (pass == 0 ? 0.65f : 0.95f));
            glBegin(GL_LINE_STRIP);
            for (int i = 0; i <= segs; i++) {
                float t = (float)i / (float)segs;
                Vec3 p = Vec3::lerp(from, to, t);
                if (i > 0 && i < segs) {
                    float env = std::sin(t * 3.14159f);
                    p.x += std::sin(animTime * 48.0f + (float)i * 3.1f) * 9.0f * env;
                    p.y += std::cos(animTime * 53.0f + (float)i * 2.7f) * 7.0f * env;
                    p.z += std::sin(animTime * 41.0f + (float)i * 4.3f) * 9.0f * env;
                }
                glVertex3f(p.x, p.y, p.z);
            }
            glEnd();
        }

        glLineWidth(1.0f);
        glDepthMask(GL_TRUE);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_LIGHTING);
    }

    static void drawGeneralSkillVfx(const GeneralSkillVfx& vfx, float animTime) {
        float t = std::clamp(vfx.life / std::max(0.05f, vfx.maxLife), 0.0f, 1.0f);
        float fade = std::clamp((1.0f - t) * 1.25f, 0.0f, 1.0f);
        if (fade <= 0.01f) return;
        float bloom = std::sin(std::min(1.0f, t * 2.2f) * 1.57079f);
        bool isUlt = (vfx.slot == 2);
        float R = vfx.radius * (0.35f + 0.65f * bloom);
        Color4 pCol(vfx.primaryCol.r, vfx.primaryCol.g, vfx.primaryCol.b, fade * 0.88f);
        Color4 sCol(vfx.secondaryCol.r, vfx.secondaryCol.g, vfx.secondaryCol.b, fade * 0.85f);

        glPushMatrix();
        glTranslatef(vfx.targetPos.x, 0.4f, vfx.targetPos.z);
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);

        auto drawGroundRuneCircle = [&](float rad, float rotDeg, const Color4& c) {
            glPushMatrix();
            glRotatef(rotDeg, 0, 1, 0);
            glLineWidth(isUlt ? 2.6f : 2.0f);
            glColor4f(c.r, c.g, c.b, c.a * 0.85f);
            const int segs = 28;
            glBegin(GL_LINE_LOOP);
            for (int i = 0; i < segs; i++) {
                float a = (float)i / (float)segs * 6.283185f;
                glVertex3f(std::cos(a) * rad, 0.3f, std::sin(a) * rad);
            }
            glEnd();
            glBegin(GL_LINES);
            for (int k = 0; k < 6; k++) {
                float a = (float)k * 1.047197f;
                glVertex3f(std::cos(a) * (rad * 0.28f), 0.3f, std::sin(a) * (rad * 0.28f));
                glVertex3f(std::cos(a) * rad, 0.3f, std::sin(a) * rad);
            }
            glEnd();
            glLineWidth(1.0f);
            glPopMatrix();
        };

        auto drawPillarBeam = [&](float rad, float height, const Color4& c) {
            glPushMatrix();
            drawCylinder(rad, rad * 0.45f, height, 14, Color4(c.r, c.g, c.b, c.a * 0.38f));
            drawCylinder(rad * 0.42f, rad * 0.15f, height * 1.15f, 10, Color4(1.0f, 1.0f, 1.0f, c.a * 0.48f));
            glPopMatrix();
        };

        drawGroundRuneCircle(R * 0.92f, animTime * 95.0f, pCol);
        drawGroundRuneCircle(R * 0.58f, -animTime * 130.0f, sCol);

        switch (vfx.kind) {
            case GeneralVfxKind::JadeLotusSanctuary: {
                int petals = isUlt ? 10 : 8;
                for (int i = 0; i < petals; i++) {
                    float a = (float)i * (360.0f / (float)petals) + animTime * 42.0f;
                    glPushMatrix();
                    glRotatef(a, 0, 1, 0);
                    glTranslatef(R * 0.48f, 6.0f + t * 18.0f, 0.0f);
                    glRotatef(-34.0f - t * 24.0f, 0, 0, 1);
                    drawDiamond(11.0f, 4.0f, (i % 2 == 0) ? pCol : sCol);
                    glPopMatrix();
                }
                drawPillarBeam(isUlt ? 24.0f : 15.0f, isUlt ? 165.0f : 95.0f, pCol);
                break;
            }
            case GeneralVfxKind::LionheartRadiance: {
                drawPillarBeam(isUlt ? 28.0f : 16.0f, isUlt ? 195.0f : 115.0f, pCol);
                int swords = isUlt ? 8 : 5;
                for (int i = 0; i < swords; i++) {
                    float a = (float)i * (360.0f / (float)swords) + animTime * 65.0f;
                    float dropY = (1.0f - std::min(1.0f, t * 2.1f)) * 95.0f;
                    glPushMatrix();
                    glRotatef(a, 0, 1, 0);
                    glTranslatef(R * 0.55f, dropY + 18.0f, 0.0f);
                    glRotatef(180.0f, 1, 0, 0);
                    drawCone(4.2f, 26.0f, 6, (i % 2 == 0) ? pCol : sCol);
                    glPopMatrix();
                }
                break;
            }
            case GeneralVfxKind::GlacialBlizzard: {
                int spires = isUlt ? 12 : 8;
                for (int i = 0; i < spires; i++) {
                    float a = (float)i * (360.0f / (float)spires);
                    float rr = R * (0.42f + 0.38f * (float)(i % 2));
                    float h = (isUlt ? 42.0f : 26.0f) * bloom;
                    glPushMatrix();
                    glRotatef(a, 0, 1, 0);
                    glTranslatef(rr, 0.0f, 0.0f);
                    glRotatef(12.0f, 0, 0, 1);
                    drawCone(5.5f, h, 5, (i % 2 == 0) ? pCol : sCol);
                    glPopMatrix();
                }
                for (int r = 0; r < (isUlt ? 3 : 2); r++) {
                    glPushMatrix();
                    glTranslatef(0.0f, 14.0f + (float)r * 22.0f + t * 28.0f, 0.0f);
                    drawTorus(R * (0.65f - 0.14f * r), 1.4f, 6, 18, sCol);
                    glPopMatrix();
                }
                break;
            }
            case GeneralVfxKind::OrbitalLanceBarrage: {
                int lances = isUlt ? 10 : 6;
                float fall = std::clamp(t * 2.4f, 0.0f, 1.0f);
                for (int i = 0; i < lances; i++) {
                    float a = (float)i * (6.28318f / (float)lances);
                    float lx = std::cos(a) * R * (0.28f + 0.55f * (float)(i % 2));
                    float lz = std::sin(a) * R * (0.28f + 0.55f * (float)(i % 2));
                    float ly = (1.0f - fall) * 165.0f;
                    glPushMatrix();
                    glTranslatef(lx, ly, lz);
                    glRotatef(180.0f, 1, 0, 0);
                    drawCone(3.4f, 38.0f, 6, (i % 2 == 0) ? pCol : sCol);
                    glPopMatrix();
                }
                if (isUlt) drawPillarBeam(22.0f, 185.0f, pCol);
                break;
            }
            case GeneralVfxKind::VolcanicEarthshatter: {
                for (int i = 0; i < 8; i++) {
                    float a = (float)i * 45.0f;
                    glPushMatrix();
                    glRotatef(a, 0, 1, 0);
                    glTranslatef(R * 0.45f, 1.2f, 0.0f);
                    drawBox(R * 0.85f, 1.5f, 6.0f, (i % 2 == 0) ? pCol : sCol);
                    glTranslatef(R * 0.25f, 0.0f, 0.0f);
                    drawCone(6.5f, (isUlt ? 38.0f : 24.0f) * bloom, 5, sCol);
                    glPopMatrix();
                }
                glPushMatrix();
                glTranslatef(0.0f, 4.0f, 0.0f);
                drawSphere(R * 0.22f * bloom, 8, 8, sCol);
                glPopMatrix();
                break;
            }
            case GeneralVfxKind::ExcaliburSupernova: {
                // Sweeping glowing royal solar blade arc + supernova orb
                glPushMatrix();
                glTranslatef(0.0f, 14.0f, 0.0f);
                glRotatef(animTime * 190.0f, 0, 1, 0);
                glRotatef(22.0f, 1, 0, 0);
                drawTorus(R * 0.72f, isUlt ? 4.2f : 2.8f, 6, 20, pCol);
                glRotatef(-44.0f, 1, 0, 0);
                drawTorus(R * 0.56f, 2.4f, 6, 18, sCol);
                glPopMatrix();
                drawPillarBeam(isUlt ? 30.0f : 16.0f, isUlt ? 200.0f : 105.0f, sCol);
                break;
            }
            case GeneralVfxKind::ChronoParadoxRift: {
                // Clock hands + rotating hourglass rift beam
                glPushMatrix();
                glRotatef(animTime * 160.0f, 0, 1, 0);
                drawBox(R * 0.82f, 1.4f, 3.6f, sCol);
                glRotatef(-animTime * 290.0f, 0, 1, 0);
                drawBox(R * 0.54f, 1.8f, 4.2f, pCol);
                glPopMatrix();
                drawPillarBeam(isUlt ? 26.0f : 16.0f, isUlt ? 185.0f : 115.0f, pCol);
                for (int i = 0; i < 6; i++) {
                    float a = animTime * 4.0f + (float)i * 1.0472f;
                    glPushMatrix();
                    glTranslatef(std::cos(a) * R * 0.65f, 16.0f + t * 24.0f, std::sin(a) * R * 0.65f);
                    glRotatef(a * 57.3f, 0, 1, 0);
                    drawBox(4.5f, 7.0f, 0.8f, (i % 2 == 0) ? pCol : sCol);
                    glPopMatrix();
                }
                break;
            }
            case GeneralVfxKind::BlossomDreamLullaby: {
                // Blooming sakura sanctuary dome + orbiting star crystals
                glPushMatrix();
                drawDome(R * 0.72f, 4, 14, Color4(pCol.r, pCol.g, pCol.b, fade * 0.24f));
                glPopMatrix();
                for (int i = 0; i < (isUlt ? 10 : 6); i++) {
                    float a = animTime * 2.8f + (float)i * (6.28318f / (isUlt ? 10.0f : 6.0f));
                    glPushMatrix();
                    glTranslatef(std::cos(a) * R * 0.62f, 12.0f + std::sin(animTime * 4.0f + (float)i) * 8.0f + t * 22.0f, std::sin(a) * R * 0.62f);
                    glRotatef(animTime * 180.0f, 1, 1, 0);
                    drawOctahedron(4.2f, (i % 2 == 0) ? pCol : sCol);
                    glPopMatrix();
                }
                break;
            }
            case GeneralVfxKind::ElementalBurst:
            default: {
                // Off-Banner 5-Star Generals: Element-tailored 3D formation
                if (vfx.element == GeneralElement::Frost) {
                    for (int i = 0; i < 8; i++) {
                        float a = (float)i * 45.0f;
                        glPushMatrix();
                        glRotatef(a, 0, 1, 0);
                        glTranslatef(R * 0.58f, 0.0f, 0.0f);
                        drawCone(5.0f, (isUlt ? 34.0f : 22.0f) * bloom, 5, (i % 2 == 0) ? pCol : sCol);
                        glPopMatrix();
                    }
                } else if (vfx.element == GeneralElement::Pyro || vfx.element == GeneralElement::Geo) {
                    drawPillarBeam(isUlt ? 24.0f : 14.0f, isUlt ? 175.0f : 100.0f, pCol);
                    for (int i = 0; i < 6; i++) {
                        float a = (float)i * 60.0f + animTime * 75.0f;
                        glPushMatrix();
                        glRotatef(a, 0, 1, 0);
                        glTranslatef(R * 0.52f, 0.0f, 0.0f);
                        drawCone(6.0f, 26.0f * bloom, 6, sCol);
                        glPopMatrix();
                    }
                } else {
                    drawPillarBeam(isUlt ? 22.0f : 13.0f, isUlt ? 165.0f : 95.0f, pCol);
                    glPushMatrix();
                    glTranslatef(0.0f, 16.0f + t * 22.0f, 0.0f);
                    drawTorus(R * 0.62f, 2.2f, 6, 18, sCol);
                    glPopMatrix();
                }
                break;
            }
        }

        glDepthMask(GL_TRUE);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }
};

} // namespace MedievalTD
