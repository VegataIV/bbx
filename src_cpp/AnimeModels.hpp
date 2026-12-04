#pragma once

#include "Common.hpp"
#include "Renderer3D.hpp"
#include "GlbCharacterLoader.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace MedievalTD {

struct AnimeAppearance {
    AnimeGender gender = AnimeGender::Male;
    float scale = 1.0f;
    float widthScale = 1.0f;
    float hipHunch = 0.0f;        // Posture hunch angle (0 = heroic, 12..18 = undead/stalker)

    Color4 skinCol{0.95f, 0.80f, 0.68f};
    Color4 hairCol{0.18f, 0.14f, 0.12f};
    Color4 hairTipCol{0.34f, 0.24f, 0.18f};
    Color4 armorCol{0.68f, 0.72f, 0.78f};
    Color4 secondaryCol{0.22f, 0.26f, 0.34f};
    Color4 clothCol{0.18f, 0.38f, 0.72f};
    Color4 trimCol{0.96f, 0.78f, 0.24f};
    Color4 eyeCol{0.24f, 0.56f, 0.96f};
    Color4 auraCol{0.96f, 0.80f, 0.28f};

    int hairStyle = 0;       // 0..15 (16 distinct 3D hairstyles)
    int headgear = 0;        // 0..13 (14 distinct helmets/crowns/hats/masks)
    int outfitStyle = 0;     // 0..11 (12 distinct torso armor/robe/coat/skirt outfits)
    int pauldronStyle = 0;   // 0..7  (8 shoulder/collar armor styles)
    int backProp = 0;        // 0..9  (10 back props: capes, angel wings, bat wings, moth wings, taiji disks, etc.)
    int eyeStyle = 0;        // 0=Heroic Iris, 1=Glowing Mystic, 2=Undead Hollow, 3=Vampire Crimson Fangs, 4=Hypno Spiral
    int weaponKind = 0;      // For variant helpers: 0..17

    bool isUndead = false;
    bool isVampire = false;
    bool isHypno = false;
    bool isBoss = false;
    bool isWuVillage = false;
    bool armorMetal = true;
    bool weaponDrawn = true;
    bool drawArmorFlourish = false;
    bool seatedOnMount = false; // Shifts pelvis cleanly down onto saddle & spreads thighs astride mount
    bool hideHead = false;      // For Headless Horseman decapitated rider!
    bool bareArms = false;      // Uses skinCol on upper arms instead of cloth sleeve
    bool bareLegs = false;      // Barefoot skin legs + suppresses protruding knee/ankle armor cuffs
    bool customHair = false;    // Skips generic hair sphere when caller draws custom sculpted hair
    bool customHeadgear = false;// Skips generic headgear overlay when caller draws custom crown/helm
    bool customOutfit = false;  // Skips generic torso/pauldron blocks when caller draws custom outfit
    bool armTalismanBands = false; // Wraps crimson-gold talisman bands around upper arms & forearms
};

struct AnimePoseAngles {
    float hipBob = 0.0f;
    float torsoLean = 0.0f;
    float torsoTwist = 0.0f;
    float hipL = 0.0f, kneeL = 0.0f;
    float hipR = 0.0f, kneeR = 0.0f;
    float shPitchL = 0.0f, shRollL = 0.0f, elbL = 25.0f;
    float shPitchR = 0.0f, shRollR = 0.0f, elbR = 30.0f;
    float headYaw = 0.0f, headPitch = 0.0f, headRoll = 0.0f;
};

class AnimeCharacterComposer {
public:
    static inline uint32_t hashMix(uint32_t x) {
        x ^= x >> 16;
        x *= 0x7feb352du;
        x ^= x >> 15;
        x *= 0x846ca68bu;
        x ^= x >> 16;
        return x;
    }

    static Color4 paletteFromHue(uint32_t h, float satMin = 0.55f, float valMin = 0.48f) {
        float hue = (float)(h % 360) / 60.0f;
        float sat = satMin + 0.35f * (float)((h >> 9) % 10) / 9.0f;
        float val = valMin + 0.42f * (float)((h >> 13) % 10) / 9.0f;
        int i = (int)hue;
        float f = hue - (float)i;
        float p = val * (1.0f - sat);
        float q = val * (1.0f - sat * f);
        float t = val * (1.0f - sat * (1.0f - f));
        switch (i % 6) {
            case 0: return Color4(val, t, p);
            case 1: return Color4(q, val, p);
            case 2: return Color4(p, val, t);
            case 3: return Color4(p, q, val);
            case 4: return Color4(t, p, val);
            default: return Color4(val, p, q);
        }
    }

    // Generates a rich non-repeating AnimeAppearance for large unit/enemy pools
    static AnimeAppearance makeDiverseVariant(int uniqueId, AnimeGender gender,
                                                const Color4& primary, const Color4& trim, const Color4& cloth,
                                                bool isUndead, bool isVampire, bool isHypno, bool isBoss,
                                                bool isFlying, bool isRanged, bool isMagic) {
        AnimeAppearance app;
        app.gender = gender;
        uint32_t h1 = hashMix((uint32_t)uniqueId * 7919u + 131u);
        uint32_t h2 = hashMix((uint32_t)uniqueId * 15485863u + 997u);
        uint32_t h3 = hashMix((uint32_t)uniqueId * 32452843u + 4999u);

        app.armorCol     = primary;
        app.trimCol      = trim;
        app.clothCol     = cloth;
        app.secondaryCol = Color4(primary.r * 0.52f, primary.g * 0.52f, primary.b * 0.56f);
        app.auraCol      = isHypno ? Color4(0.86f, 0.25f, 0.98f) : trim;
        app.isUndead     = isUndead;
        app.isVampire    = isVampire;
        app.isHypno      = isHypno;
        app.isBoss       = isBoss;

        // Skin & Eye palette diversity
        static const Color4 kHumanSkins[5] = {
            Color4(0.97f, 0.83f, 0.72f), Color4(0.93f, 0.76f, 0.62f),
            Color4(0.85f, 0.66f, 0.50f), Color4(0.99f, 0.87f, 0.78f), Color4(0.76f, 0.55f, 0.42f)
        };
        static const Color4 kUndeadSkins[5] = {
            Color4(0.36f, 0.48f, 0.34f), Color4(0.52f, 0.56f, 0.52f),
            Color4(0.76f, 0.74f, 0.66f), Color4(0.30f, 0.36f, 0.48f), Color4(0.46f, 0.38f, 0.54f)
        };
        static const Color4 kVampSkins[4] = {
            Color4(0.88f, 0.82f, 0.86f), Color4(0.82f, 0.76f, 0.82f),
            Color4(0.92f, 0.86f, 0.88f), Color4(0.74f, 0.68f, 0.78f)
        };

        if (isVampire) {
            app.skinCol  = kVampSkins[h1 % 4];
            app.eyeCol   = isHypno ? Color4(0.95f, 0.22f, 0.88f) : Color4(0.98f, 0.14f, 0.24f);
            app.eyeStyle = isHypno ? 4 : 3;
            app.hipHunch = isFlying ? 2.0f : (float)(h2 % 6);
        } else if (isUndead) {
            app.skinCol  = kUndeadSkins[h1 % 5];
            app.eyeCol   = isHypno ? Color4(0.88f, 0.28f, 1.0f) : trim;
            app.eyeStyle = isHypno ? 4 : 2;
            app.hipHunch = isBoss ? 3.0f : (float)(4 + (h2 % 11));
        } else {
            app.skinCol  = kHumanSkins[h1 % 5];
            app.eyeCol   = Color4(0.22f + 0.55f * ((h2 >> 3) % 4) / 3.0f,
                                  0.45f + 0.45f * ((h2 >> 5) % 4) / 3.0f,
                                  0.78f + 0.20f * ((h2 >> 7) % 3) / 2.0f);
            app.eyeStyle = isMagic ? 1 : 0;
        }

        // Hair color: natural + fantasy anime highlights
        static const Color4 kHairCols[12] = {
            Color4(0.14f, 0.12f, 0.14f), Color4(0.92f, 0.78f, 0.44f), Color4(0.76f, 0.18f, 0.20f),
            Color4(0.20f, 0.36f, 0.78f), Color4(0.88f, 0.90f, 0.96f), Color4(0.48f, 0.22f, 0.68f),
            Color4(0.24f, 0.64f, 0.56f), Color4(0.86f, 0.46f, 0.22f), Color4(0.95f, 0.64f, 0.78f),
            Color4(0.36f, 0.24f, 0.16f), Color4(0.56f, 0.78f, 0.96f), Color4(0.18f, 0.48f, 0.28f)
        };
        app.hairCol = (isVampire || isHypno) && (h1 % 3 == 0)
            ? Color4(0.90f, 0.88f, 0.95f)
            : kHairCols[(h1 >> 2) % 12];
        app.hairTipCol = Color4(
            std::min(1.0f, app.hairCol.r * 0.72f + trim.r * 0.28f),
            std::min(1.0f, app.hairCol.g * 0.72f + trim.g * 0.28f),
            std::min(1.0f, app.hairCol.b * 0.72f + trim.b * 0.28f)
        );

        app.hairStyle     = (int)(h1 % 16);
        app.headgear      = (int)(h2 % 14);
        app.outfitStyle   = (int)((h1 >> 4) % 12);
        app.pauldronStyle = (int)((h2 >> 4) % 8);
        app.backProp      = isFlying ? ((isVampire || isUndead) ? 3 : 2) : (int)(h3 % 10);
        if (!isFlying && app.backProp == 2 && !isBoss && (h3 % 3 != 0)) {
            app.backProp = (int)((h3 >> 3) % 7); // Reserve true flight wings nicely unless angelic/boss
        }
        app.weaponKind    = (int)((h2 >> 8) % 18);
        app.armorMetal    = (app.outfitStyle == 0 || app.outfitStyle == 1 || app.outfitStyle == 4 || app.outfitStyle == 10);
        return app;
    }

    static void drawHairstyle(const AnimeAppearance& app, const GlbAnimeSkeletonModel* M, float animTime) {
        if (app.customHair) return;
        Color4 hc = app.hairCol;
        Color4 tc = app.hairTipCol;
        float sway = std::sin(animTime * 3.4f) * 3.5f;
        float hx = M ? M->headCenterX : -0.18f;
        float hy = M ? M->headCenterY : 1.25f;
        float fx = M ? M->faceFrontX  :  0.85f;
        Renderer3D::setClothMaterial();

        // Full cranial crown & back/temple hair cap leaving ONLY the lower front face (+X) exposed (zero bald spots!)
        glPushMatrix();
        glTranslatef(hx - 0.14f, hy + 0.10f, 0.0f);
        glPushMatrix();
        glScalef(1.04f, 0.96f, 1.06f);
        Renderer3D::drawSphere(0.98f, 10, 12, hc);
        glPopMatrix();
        // Lower back/nape skull coverage behind ears
        glPushMatrix();
        glTranslatef(-0.22f, -0.34f, 0.0f);
        glScalef(0.90f, 0.86f, 0.98f);
        Renderer3D::drawSphere(0.90f, 8, 10, hc);
        glPopMatrix();

        // Front anime bangs pointing DOWNWARD across forehead & temples
        for (int b = -4; b <= 4; b++) {
            glPushMatrix();
            glTranslatef((fx - hx) * 0.90f - std::abs(b) * 0.10f, 0.28f, (float)b * 0.22f);
            glRotatef(14.0f + (float)b * 2.5f, 0, 0, 1);
            glRotatef(180.0f, 1, 0, 0);
            Renderer3D::drawCone(0.20f, 0.86f + ((b == 0) ? 0.16f : 0.0f), 6, (b % 2 == 0) ? hc : tc);
            glPopMatrix();
        }

        // Temple & Cheek Side Locks covering ears & sides cleanly
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(0.22f, -0.25f, (float)s * 0.94f);
            glRotatef(6.0f * (float)s + sway * 0.4f, 1, 0, 0);
            Renderer3D::drawTaperedLimb(0.16f, 0.30f, (app.gender == AnimeGender::Female || app.hairStyle % 2 == 1) ? 2.2f : 1.35f, 6, hc);
            glPopMatrix();
        }

        int hs = app.hairStyle % 16;
        if (hs == 0 || hs == 4 || hs == 10) {
            // Long Flowing Hair Curtain / Hime Cape
            glPushMatrix();
            glTranslatef(-0.85f, -1.65f, 0.0f);
            glRotatef(14.0f + sway * 0.8f, 0, 0, 1);
            Renderer3D::drawTaperedLimb(0.55f, 1.12f, 3.6f, 8, hc);
            glTranslatef(0.0f, -1.85f, 0.0f);
            Renderer3D::drawTaperedLimb(0.25f, 0.55f, 1.6f, 7, tc);
            glPopMatrix();
        } else if (hs == 1 || hs == 8) {
            // Iconic Anime Twin-Tails
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(-0.65f, 0.35f, (float)s * 1.15f);
                Renderer3D::drawSphere(0.30f, 6, 6, app.trimCol);
                glRotatef((float)s * 24.0f + sway, 1, 0, 0);
                glRotatef(-20.0f, 0, 0, 1);
                glTranslatef(0.0f, -1.75f, 0.0f);
                Renderer3D::drawTaperedLimb(0.18f, 0.42f, 3.5f, 7, (s > 0) ? hc : tc);
                glPopMatrix();
            }
        } else if (hs == 2 || hs == 6) {
            // High Martial / Valkyrie Ponytail
            glPushMatrix();
            glTranslatef(-1.05f, 0.55f, 0.0f);
            Renderer3D::drawSphere(0.32f, 6, 6, app.trimCol);
            glRotatef(-36.0f + sway, 0, 0, 1);
            glTranslatef(0.0f, -1.75f, 0.0f);
            Renderer3D::drawTaperedLimb(0.22f, 0.46f, 3.6f, 7, tc);
            glPopMatrix();
        } else if (hs == 3 || hs == 14) {
            // Daoist / Imperial Topknot Bun + Silk Ribbons
            glPushMatrix();
            glTranslatef(-0.25f, 1.35f, 0.0f);
            Renderer3D::drawSphere(0.55f, 8, 8, hc);
            Renderer3D::drawTorus(0.48f, 0.10f, 6, 12, app.trimCol);
            glRotatef(90.0f, 0, 0, 1);
            Renderer3D::drawCylinder(0.07f, 0.07f, 2.2f, 6, app.trimCol); // Hairpin
            glPopMatrix();
        } else if (hs == 5 || hs == 11 || hs == 13) {
            // Spiky Shonen / Wild Mane Spikes
            for (int i = 0; i < 7; i++) {
                float ang = (float)i * 0.90f;
                glPushMatrix();
                glTranslatef(-0.55f + std::cos(ang) * 0.45f, 0.55f + 0.35f * (i % 2), std::sin(ang) * 0.72f);
                glRotatef(-38.0f - (float)(i % 3) * 14.0f, 0, 0, 1);
                glRotatef(std::sin(ang) * 28.0f, 1, 0, 0);
                Renderer3D::drawCone(0.32f, 1.35f, 5, (i % 2 == 0) ? hc : tc);
                glPopMatrix();
            }
        } else if (hs == 7 || hs == 12) {
            // Twin Princess Side Buns / Spiral Drill Curls
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(-0.35f, 0.45f, (float)s * 1.18f);
                Renderer3D::drawSphere(0.45f, 7, 7, hc);
                glTranslatef(-0.15f, -1.25f, 0.0f);
                Renderer3D::drawCone(0.42f, 2.2f, 7, tc);
                glPopMatrix();
            }
        } else {
            // Layered Wolf Cut / Short Feather Locks
            for (int r = -2; r <= 2; r++) {
                glPushMatrix();
                glTranslatef(-0.92f, -0.45f, (float)r * 0.38f);
                glRotatef(-25.0f + sway * 0.4f, 0, 0, 1);
                Renderer3D::drawCone(0.26f, 1.5f, 5, (r % 2 == 0) ? hc : tc);
                glPopMatrix();
            }
        }
        glPopMatrix();
    }

    static void drawHeadgearAndEyes(const AnimeAppearance& app, const GlbAnimeSkeletonModel* M, float animTime) {
        float hx = M ? M->headCenterX : -0.18f;
        float hy = M ? M->headCenterY : 1.25f;
        float fx = M ? M->faceFrontX  :  0.85f;

        glPushMatrix();
        glTranslatef(hx, hy, 0.0f);

        // 1. Expressive Anime Eyes fitted flush onto the GLB face surface
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef((fx - hx) * 0.92f, -0.14f, (float)s * 0.34f);
            if (app.eyeStyle == 1 || app.eyeStyle == 2 || app.eyeStyle == 3 || app.eyeStyle == 4) {
                Renderer3D::setEmissive(app.eyeCol, 0.88f);
            }
            Renderer3D::drawBox(0.06f, 0.18f, 0.17f, app.eyeCol);
            glTranslatef(0.02f, 0.04f, 0.0f);
            Renderer3D::drawBox(0.05f, 0.07f, 0.07f, Color4(1.0f, 1.0f, 1.0f));
            if (app.eyeStyle == 4) {
                glRotatef(90.0f, 0, 1, 0);
                glRotatef(animTime * 220.0f, 0, 0, 1);
                Renderer3D::drawTorus(0.20f, 0.035f, 5, 10, Color4(0.95f, 0.35f, 1.0f));
            }
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        if (app.eyeStyle == 3) {
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef((fx - hx) * 0.93f, -0.48f, (float)s * 0.15f);
                glRotatef(180.0f, 1, 0, 0);
                Renderer3D::drawCone(0.05f, 0.18f, 4, Color4(0.98f, 0.96f, 0.96f));
                glPopMatrix();
            }
        }

        if (app.customHeadgear) {
            Renderer3D::resetMaterial();
            glPopMatrix();
            return;
        }

        // 2. 14 Distinct Headgear Archetypes (fitted snugly around skull center)
        int hg = app.headgear % 14;
        Renderer3D::setMetalMaterial(80.0f);
        switch (hg) {
            case 0: // Royal / Daoist Forehead Circlet + Gem
                Renderer3D::drawTorus(1.16f, 0.10f, 6, 16, app.trimCol);
                glPushMatrix();
                glTranslatef(1.16f, 0.25f, 0.0f);
                Renderer3D::setCrystalMaterial();
                Renderer3D::drawOctahedron(0.28f, app.auraCol);
                glPopMatrix();
                break;
            case 1: // Open Kettle Helmet + Crest Plume
                glPushMatrix();
                glTranslatef(-0.08f, 0.32f, 0.0f);
                Renderer3D::drawDome(1.28f, 6, 12, app.armorCol);
                glTranslatef(0.0f, -0.15f, 0.0f);
                Renderer3D::drawCylinder(1.52f, 1.32f, 0.25f, 12, app.armorCol);
                glTranslatef(-0.4f, 1.25f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawCapsule(0.32f, 1.4f, 6, app.clothCol);
                glPopMatrix();
                break;
            case 2: // Closed Knightly Greathelm + T-Visor
                glPushMatrix();
                Renderer3D::drawCylinder(1.26f, 1.22f, 2.2f, 12, app.armorCol);
                glTranslatef(0.0f, 1.0f, 0.0f);
                Renderer3D::drawDome(1.24f, 6, 12, app.armorCol);
                glTranslatef(1.15f, -0.8f, 0.0f);
                Renderer3D::drawBox(0.24f, 0.26f, 1.35f, app.trimCol);
                Renderer3D::drawBox(0.24f, 1.2f, 0.26f, app.trimCol);
                glPopMatrix();
                break;
            case 3: // Pointed Arcanist / Witch Wide-Brim Hat
                glPushMatrix();
                glTranslatef(-0.10f, 0.75f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawCylinder(2.15f, 1.20f, 0.22f, 14, app.clothCol);
                glTranslatef(0.0f, 0.1f, 0.0f);
                glRotatef(-12.0f, 0, 0, 1);
                Renderer3D::drawCone(1.18f, 2.8f, 12, app.clothCol);
                Renderer3D::drawTorus(1.16f, 0.12f, 6, 14, app.trimCol);
                glPopMatrix();
                break;
            case 4: // Serrated Golden Daoist / Imperial Crown + Hanging Forehead Talisman
                glPushMatrix();
                glTranslatef(0.0f, 0.95f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(1.08f, 1.20f, 0.72f, 10, app.trimCol);
                for (int k = 0; k < 5; k++) {
                    float a = (float)(k - 2) * 0.45f;
                    glPushMatrix();
                    glRotatef(a * 57.3f, 0, 1, 0);
                    glTranslatef(1.05f, 0.65f, 0.0f);
                    Renderer3D::drawCone(0.18f, 0.85f, 5, app.trimCol);
                    glPopMatrix();
                }
                glTranslatef(1.20f, -0.45f, 0.0f);
                Renderer3D::drawOctahedron(0.25f, app.auraCol);
                glPopMatrix();
                break;
            case 5: // Aristocrat Opera Top Hat + Crimson Ribbon
                glPushMatrix();
                glTranslatef(0.0f, 0.85f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawCylinder(1.65f, 1.65f, 0.18f, 14, Color4(0.12f, 0.10f, 0.14f));
                glTranslatef(0.0f, 0.95f, 0.0f);
                Renderer3D::drawCylinder(1.08f, 1.20f, 1.85f, 14, Color4(0.16f, 0.12f, 0.18f));
                glTranslatef(0.0f, -0.65f, 0.0f);
                Renderer3D::drawCylinder(1.13f, 1.13f, 0.34f, 14, app.trimCol);
                glPopMatrix();
                break;
            case 6: // Broad Gothic Veil Sun-Hat / Straw Jingasa Hat
                glPushMatrix();
                glTranslatef(0.0f, 0.82f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawCone(2.45f, 1.05f, 14, app.clothCol);
                Renderer3D::drawTorus(1.55f, 0.12f, 6, 14, app.trimCol);
                glPopMatrix();
                break;
            case 7: // Twin Valkyrie Winged Helm / Seraph Ears
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(-0.15f, 0.55f, (float)s * 1.18f);
                    glRotatef((float)s * 22.0f, 1, 0, 0);
                    glRotatef(-28.0f, 0, 0, 1);
                    Renderer3D::setGoldMaterial();
                    Renderer3D::drawBox(1.55f, 0.85f, 0.14f, app.trimCol);
                    glPopMatrix();
                }
                Renderer3D::drawTorus(1.16f, 0.12f, 6, 14, app.armorCol);
                break;
            case 8: // Twin Curved Oni / Gargoyle / Vampire Lord Horns
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(0.05f, 0.85f, (float)s * 0.85f);
                    glRotatef((float)s * -24.0f, 1, 0, 0);
                    glRotatef(18.0f, 0, 0, 1);
                    Renderer3D::setBoneMaterial();
                    Renderer3D::drawCone(0.28f, 1.95f, 6, app.isUndead ? Color4(0.20f, 0.20f, 0.24f) : app.trimCol);
                    glPopMatrix();
                }
                break;
            case 9: // Qing Jiangshi Official Hat + Swaying Forehead Seal Talisman
                glPushMatrix();
                glTranslatef(0.0f, 0.78f, 0.0f);
                Renderer3D::drawCylinder(1.68f, 1.35f, 0.24f, 12, Color4(0.14f, 0.14f, 0.22f));
                glTranslatef(0.0f, 0.45f, 0.0f);
                Renderer3D::drawCylinder(1.12f, 1.18f, 0.72f, 12, Color4(0.16f, 0.18f, 0.28f));
                glTranslatef(0.0f, 0.55f, 0.0f);
                Renderer3D::drawSphere(0.30f, 8, 8, app.trimCol);
                glPopMatrix();
                glPushMatrix();
                glTranslatef(1.22f, 0.15f, 0.0f);
                glRotatef(std::sin(animTime * 4.5f) * 8.0f, 0, 0, 1);
                Renderer3D::drawBox(0.10f, 1.10f, 0.42f, Color4(0.96f, 0.86f, 0.25f));
                glPopMatrix();
                break;
            case 10: // Plague Doctor Beak Mask & Brim
                glPushMatrix();
                glTranslatef(0.0f, 0.70f, 0.0f);
                Renderer3D::drawCylinder(1.75f, 1.75f, 0.16f, 12, Color4(0.14f, 0.14f, 0.16f));
                glPopMatrix();
                glPushMatrix();
                glTranslatef(1.30f, -0.25f, 0.0f);
                glRotatef(-96.0f, 0, 0, 1);
                Renderer3D::drawCone(0.45f, 1.45f, 6, Color4(0.75f, 0.72f, 0.65f));
                glPopMatrix();
                break;
            case 11: // Hooded Cowl (Assassin / Ranger)
                glPushMatrix();
                glTranslatef(-0.12f, 0.15f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawSphere(1.36f, 8, 10, app.clothCol);
                glTranslatef(-0.45f, 0.45f, 0.0f);
                glRotatef(-75.0f, 0, 0, 1);
                Renderer3D::drawCone(0.85f, 1.45f, 7, app.clothCol);
                glPopMatrix();
                break;
            case 12: // Floating Mystic / Hypno Mirror Crown
                glPushMatrix();
                glTranslatef(0.0f, 1.55f + std::sin(animTime * 3.5f) * 0.18f, 0.0f);
                Renderer3D::setEmissive(app.auraCol, 0.85f);
                glRotatef(animTime * 60.0f, 0, 1, 0);
                Renderer3D::drawTorus(1.15f, 0.12f, 6, 16, app.auraCol);
                Renderer3D::clearEmissive();
                glPopMatrix();
                break;
            default: // Spiked War Crown / Paladin Crest
                glPushMatrix();
                glTranslatef(0.0f, 0.88f, 0.0f);
                Renderer3D::drawCylinder(1.22f, 1.15f, 0.48f, 10, app.trimCol);
                for (int i = 0; i < 6; i++) {
                    float a = (float)i * 1.0472f;
                    glPushMatrix();
                    glRotatef(a * 57.3f, 0, 1, 0);
                    glTranslatef(1.08f, 0.55f, 0.0f);
                    Renderer3D::drawCone(0.18f, 0.75f, 5, app.armorCol);
                    glPopMatrix();
                }
                glPopMatrix();
                break;
        }
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    static void drawTorsoOutfitAndPauldrons(const AnimeAppearance& app, const GlbAnimeSkeletonModel* M, float animTime) {
        if (app.customOutfit) return;
        if (app.armorMetal) Renderer3D::setMetalMaterial(78.0f);
        else                Renderer3D::setClothMaterial();

        float hipY = M ? (M->hipPivotL.y * 0.96f) : 7.6f;
        float shY  = M ? (M->shPivotL.y * 0.98f) : 12.3f;
        float torH = std::max(3.5f, shY - hipY);
        int os = app.outfitStyle % 12;

        // 1. Fitted Torso Overlay (Cuirass / Corset / Hanfu / Robe) over GLB Torso mesh
        glPushMatrix();
        glTranslatef(0.0f, hipY, 0.0f);
        switch (os) {
            case 0: // Royal Plate Cuirass + Knight Tabard & Belt
                Renderer3D::drawLoftedTorso(1.10f, 1.35f, 1.18f, 1.48f, 1.52f, 1.98f, torH * 0.95f, 10, app.armorCol);
                glPushMatrix();
                glTranslatef(0.95f, torH * 0.20f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawBox(0.85f, torH * 0.95f, 1.65f, app.clothCol);
                glTranslatef(0.45f, 0.25f, 0.0f);
                Renderer3D::drawBox(0.16f, 1.6f, 0.35f, app.trimCol);
                Renderer3D::drawBox(0.16f, 0.35f, 1.15f, app.trimCol);
                glPopMatrix();
                break;
            case 1: // Heavy Gothic Fluted Armor + Broad Tassets (fitted sleekly to GLB chest)
                Renderer3D::drawLoftedTorso(1.08f, 1.24f, 1.12f, 1.32f, 1.38f, 1.68f, torH * 0.96f, 10, app.armorCol);
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(0.18f, -0.50f, (float)s * 1.18f);
                    glRotatef((float)s * 14.0f, 1, 0, 0);
                    Renderer3D::drawBox(1.25f, 1.65f, 0.34f, app.secondaryCol);
                    glPopMatrix();
                }
                break;
            case 2: // Traditional Hanfu / Daoist Crossed Lapel Tunic + Pleated Long Skirt
                Renderer3D::setClothMaterial();
                Renderer3D::drawLoftedTorso(1.05f, 1.25f, 1.10f, 1.38f, 1.45f, 1.80f, torH, 10, app.clothCol);
                // Crossed collar V-trim
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(1.18f, torH * 0.62f, (float)s * 0.45f);
                    glRotatef((float)s * 24.0f, 1, 0, 0);
                    Renderer3D::drawBox(0.35f, torH * 0.58f, 0.32f, app.trimCol);
                    glPopMatrix();
                }
                // Flowing Silk Skirt Panels
                for (int k = 0; k < 4; k++) {
                    glPushMatrix();
                    glRotatef((float)k * 90.0f, 0, 1, 0);
                    glTranslatef(1.22f, -1.85f, 0.0f);
                    glRotatef(-12.0f + std::sin(animTime * 4.0f + (float)k) * 4.0f, 0, 0, 1);
                    Renderer3D::drawBox(0.24f, 3.8f, 1.75f, (k % 2 == 0) ? app.clothCol : app.secondaryCol);
                    glPopMatrix();
                }
                break;
            case 3: // Gothic Victorian Vampire Corset + Flare Bustle Skirt
                Renderer3D::setClothMaterial();
                Renderer3D::drawLoftedTorso(1.12f, 1.35f, 0.96f, 1.18f, 1.48f, 1.85f, torH * 0.96f, 10, app.secondaryCol);
                glPushMatrix();
                glTranslatef(0.0f, -2.0f, 0.0f);
                Renderer3D::drawTaperedLimb(3.05f, 1.22f, 4.2f, 12, app.clothCol);
                glPopMatrix();
                // High Crimson Vampire Collar
                glPushMatrix();
                glTranslatef(-0.55f, torH + 0.5f, 0.0f);
                glRotatef(-16.0f, 0, 0, 1);
                Renderer3D::drawBox(0.45f, 1.85f, 2.45f, app.trimCol);
                glPopMatrix();
                break;
            case 4: // Stealth Cloak + Crossed Leather Bandolier
                Renderer3D::setLeatherMaterial();
                Renderer3D::drawLoftedTorso(1.06f, 1.26f, 1.12f, 1.40f, 1.44f, 1.78f, torH, 8, app.secondaryCol);
                glPushMatrix();
                glTranslatef(0.0f, torH * 0.45f, 0.0f);
                glRotatef(38.0f, 1, 0, 0);
                Renderer3D::drawBox(2.55f, 0.35f, 2.55f, app.trimCol);
                glPopMatrix();
                break;
            case 5: // Alchemist Coat + Glowing Vial Harness
                Renderer3D::setClothMaterial();
                Renderer3D::drawLoftedTorso(1.14f, 1.32f, 1.15f, 1.38f, 1.42f, 1.78f, torH, 8, app.clothCol);
                for (int f = -1; f <= 1; f++) {
                    glPushMatrix();
                    glTranslatef(1.38f, 0.85f, (float)f * 0.72f);
                    Renderer3D::setCrystalMaterial();
                    Renderer3D::drawSphere(0.32f, 6, 6, app.auraCol);
                    glPopMatrix();
                }
                break;
            case 6: // Arcane Mage Robes + Glowing Waist Sash (fitted sleek silhouette)
                Renderer3D::setClothMaterial();
                glPushMatrix();
                glTranslatef(0.0f, -1.6f, 0.0f);
                Renderer3D::drawTaperedLimb(1.88f, 1.15f, 3.6f, 10, app.clothCol);
                glPopMatrix();
                glPushMatrix();
                glTranslatef(0.0f, 0.25f, 0.0f);
                Renderer3D::drawLoftedTorso(0.96f, 1.16f, 1.02f, 1.24f, 1.28f, 1.54f, torH * 0.94f, 10, app.secondaryCol);
                glPopMatrix();
                break;
            case 7: // Qing Jiangshi Robe + Chest Talisman Strip
                Renderer3D::setClothMaterial();
                Renderer3D::drawLoftedTorso(1.02f, 1.22f, 1.08f, 1.28f, 1.32f, 1.58f, torH * 0.96f, 10, app.clothCol);
                glPushMatrix();
                glTranslatef(1.22f, 1.6f, 0.0f);
                Renderer3D::drawBox(0.14f, 2.6f, 0.62f, Color4(0.96f, 0.84f, 0.24f));
                glPopMatrix();
                glPushMatrix();
                glTranslatef(0.0f, -1.4f, 0.0f);
                Renderer3D::drawTaperedLimb(1.82f, 1.12f, 3.2f, 10, app.secondaryCol);
                glPopMatrix();
                break;
            case 8: // Tattered Undead Shroud Cuirass + Bone Ribcage Overlays (covers waist seam solidly!)
                Renderer3D::setClothMaterial();
                Renderer3D::drawLoftedTorso(0.94f, 1.12f, 0.96f, 1.18f, 1.22f, 1.48f, torH * 0.96f, 10, app.clothCol);
                // Tattered waist loincloth flaps bridging torso to pelvis cleanly
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef((float)s * 0.65f, -1.1f, 0.0f);
                    Renderer3D::drawBox(0.24f, 2.2f, 1.55f, app.secondaryCol);
                    glPopMatrix();
                }
                Renderer3D::setBoneMaterial();
                for (int r = 0; r < 3; r++) {
                    glPushMatrix();
                    glTranslatef(0.12f, 1.2f + (float)r * 1.15f, 0.0f);
                    Renderer3D::drawTorus(1.08f + (float)r * 0.10f, 0.14f, 5, 10, Color4(0.84f, 0.82f, 0.74f));
                    glPopMatrix();
                }
                break;
            case 9: // Celestial Valkyrie Lamellar + Waist Sash Ribbons
                Renderer3D::setMetalMaterial(92.0f);
                Renderer3D::drawLoftedTorso(1.06f, 1.30f, 1.08f, 1.42f, 1.45f, 1.86f, torH, 10, app.armorCol);
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(-0.55f, -1.2f, (float)s * 1.15f);
                    glRotatef(22.0f + std::sin(animTime * 4.5f + s) * 8.0f, 0, 0, 1);
                    Renderer3D::drawBox(0.20f, 3.6f, 0.72f, app.trimCol);
                    glPopMatrix();
                }
                break;
            case 10: // Imperial Sovereign Armor + Plush Fur Mantle
                Renderer3D::setMetalMaterial(90.0f);
                Renderer3D::drawLoftedTorso(1.22f, 1.48f, 1.25f, 1.62f, 1.68f, 2.18f, torH, 10, app.armorCol);
                glPushMatrix();
                glTranslatef(0.0f, torH * 0.92f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawTorus(1.55f, 0.48f, 6, 12, Color4(0.92f, 0.90f, 0.88f));
                glPopMatrix();
                break;
            default: // Crystal / Steampunk Tunic + Golden Belt Buckle
                Renderer3D::setClothMaterial();
                Renderer3D::drawLoftedTorso(1.12f, 1.34f, 1.14f, 1.44f, 1.46f, 1.84f, torH, 10, app.armorCol);
                glPushMatrix();
                glTranslatef(0.0f, 0.35f, 0.0f);
                Renderer3D::drawCylinder(1.38f, 1.38f, 0.55f, 10, app.trimCol);
                glPopMatrix();
                break;
        }
        // Universal Waist Belt Trim
        Renderer3D::drawCylinder(1.32f, 1.32f, 0.38f, 10, app.trimCol);
        glPopMatrix();

        // 2. 8 Shoulder Pauldron Styles
        if (M && app.pauldronStyle > 0) {
            int ps = app.pauldronStyle % 8;
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(M->shPivotL.x, M->shPivotL.y + 0.15f, (float)s * std::abs(M->shPivotL.z) * 1.05f);
                glRotatef((float)s * -16.0f, 1, 0, 0);
                if (ps == 1 || ps == 2) {
                    Renderer3D::setMetalMaterial(85.0f);
                    Renderer3D::drawDome(0.95f, 5, 8, app.armorCol);
                    if (ps == 2) {
                        glTranslatef(0.0f, 0.85f, (float)s * 0.25f);
                        Renderer3D::drawCone(0.28f, 1.25f, 5, app.trimCol);
                    }
                } else if (ps == 3) {
                    Renderer3D::setMetalMaterial(85.0f);
                    Renderer3D::drawBox(1.45f, 0.52f, 1.25f, app.armorCol);
                    glTranslatef(0.0f, 0.35f, 0.0f);
                    Renderer3D::drawBox(1.15f, 0.38f, 0.95f, app.trimCol);
                } else if (ps == 4) {
                    Renderer3D::setClothMaterial();
                    Renderer3D::drawSphere(0.75f, 6, 8, app.clothCol);
                } else if (ps == 5) {
                    Renderer3D::setCrystalMaterial();
                    Renderer3D::drawOctahedron(0.82f, app.auraCol);
                } else if (ps == 6) {
                    Renderer3D::setBoneMaterial();
                    Renderer3D::drawSphere(0.78f, 6, 6, Color4(0.86f, 0.84f, 0.76f));
                    glTranslatef(0.0f, 0.55f, (float)s * 0.4f);
                    Renderer3D::drawCone(0.25f, 1.15f, 5, app.trimCol);
                } else {
                    Renderer3D::setGoldMaterial();
                    Renderer3D::drawBox(1.25f, 0.40f, 1.05f, app.trimCol);
                }
                glPopMatrix();
            }
        }
        Renderer3D::resetMaterial();
    }

    static void drawBackProp(const AnimeAppearance& app, const GlbAnimeSkeletonModel* M, float animTime) {
        int bp = app.backProp % 10;
        if (bp == 0) return;
        float shY = M ? (M->shPivotL.y * 0.92f) : 11.8f;

        glPushMatrix();
        glTranslatef(-1.15f, shY, 0.0f);
        switch (bp) {
            case 1: { // Flowing Battle Cape
                glRotatef(14.0f + std::sin(animTime * 4.2f) * 5.0f, 0, 0, 1);
                glTranslatef(0.0f, -3.5f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawBox(0.26f, 7.6f, 3.6f, app.clothCol);
                glTranslatef(0.0f, -3.6f, 0.0f);
                Renderer3D::drawBox(0.30f, 0.55f, 3.8f, app.trimCol);
                break;
            }
            case 2: { // Dual Feathered Angel / Valkyrie Wings
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(0.0f, -0.5f, (float)s * 0.65f);
                    float flap = std::sin(animTime * 6.5f) * 18.0f;
                    glRotatef((float)s * (26.0f + flap), 0, 1, 0);
                    glRotatef(-20.0f, 0, 0, 1);
                    Renderer3D::setClothMaterial();
                    for (int f = 0; f < 4; f++) {
                        glPushMatrix();
                        glTranslatef(-1.4f - (float)f * 0.7f, 0.8f - (float)f * 0.85f, (float)s * (float)f * 0.4f);
                        Renderer3D::drawBox(2.6f - (float)f * 0.35f, 0.62f, 0.16f, (f == 0) ? app.trimCol : Color4(0.96f, 0.98f, 1.0f));
                        glPopMatrix();
                    }
                    glPopMatrix();
                }
                break;
            }
            case 3: { // Vampire / Gargoyle Bat Membrane Wings
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(0.0f, -0.4f, (float)s * 0.55f);
                    float flap = std::sin(animTime * 7.2f) * 20.0f;
                    glRotatef((float)s * (28.0f + flap), 0, 1, 0);
                    Renderer3D::setClothMaterial();
                    Renderer3D::drawBox(3.4f, 0.24f, 0.24f, app.armorCol);
                    glTranslatef(-1.4f, -1.6f, 0.0f);
                    Renderer3D::drawBox(2.8f, 3.2f, 0.14f, app.clothCol);
                    glPopMatrix();
                }
                break;
            }
            case 4: { // Crimson / Violet Moth-Siren Translucent Swept Wings
                Renderer3D::setEmissive(app.auraCol, 0.40f);
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glRotatef((float)s * (36.0f + std::sin(animTime * 8.0f) * 14.0f), 0, 1, 0);
                    glRotatef(-18.0f, 0, 0, 1);
                    glTranslatef(-1.45f, 0.25f, (float)s * 0.55f);
                    Renderer3D::drawDiamondBlade(2.1f, 3.2f, 0.14f, app.clothCol, app.auraCol);
                    glTranslatef(0.15f, -2.0f, 0.0f);
                    Renderer3D::drawDiamondBlade(1.4f, 2.0f, 0.12f, app.auraCol, app.clothCol);
                    glPopMatrix();
                }
                Renderer3D::clearEmissive();
                break;
            }
            case 5: { // Floating Bagua / Golden Taiji Arcane Halo Wheel
                glPushMatrix();
                glTranslatef(-0.5f, -0.5f, 0.0f);
                glRotatef(90.0f, 0, 1, 0);
                glRotatef(animTime * 48.0f, 0, 0, 1);
                Renderer3D::setEmissive(app.auraCol, 0.72f);
                Renderer3D::drawTorus(3.2f, 0.16f, 6, 16, app.auraCol);
                for (int o = 0; o < 4; o++) {
                    float a = (float)o * 1.5708f;
                    glPushMatrix();
                    glTranslatef(std::cos(a) * 3.2f, std::sin(a) * 3.2f, 0.0f);
                    Renderer3D::drawOctahedron(0.38f, app.trimCol);
                    glPopMatrix();
                }
                Renderer3D::clearEmissive();
                glPopMatrix();
                break;
            }
            case 6: { // War Banner / Pennant Pole mounted behind shoulder
                glPushMatrix();
                glTranslatef(0.0f, -2.0f, -1.0f);
                Renderer3D::drawCylinder(0.18f, 0.18f, 11.5f, 6, app.trimCol);
                glTranslatef(-1.8f, 3.8f, 0.0f);
                glRotatef(std::sin(animTime * 5.0f) * 10.0f, 0, 1, 0);
                Renderer3D::drawBox(3.6f, 2.4f, 0.14f, app.clothCol);
                glPopMatrix();
                break;
            }
            case 7: { // Floating Gothic Chandelier Candlesticks
                Renderer3D::setGoldMaterial();
                for (int c = -1; c <= 1; c++) {
                    glPushMatrix();
                    glTranslatef(-0.6f, 1.4f + (float)std::abs(c) * 0.4f, (float)c * 1.45f);
                    Renderer3D::drawCylinder(0.16f, 0.16f, 1.35f, 6, Color4(0.95f, 0.92f, 0.85f));
                    glTranslatef(0.0f, 0.9f, 0.0f);
                    Renderer3D::setEmissive(app.auraCol, 0.95f);
                    Renderer3D::drawSphere(0.28f, 6, 6, app.auraCol);
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                }
                break;
            }
            case 8: { // Spiked Coffin / Heavy Siege Pack
                glPushMatrix();
                glTranslatef(-0.55f, -2.5f, 0.0f);
                Renderer3D::drawBox(1.45f, 5.2f, 2.65f, app.secondaryCol);
                Renderer3D::drawBox(1.58f, 0.35f, 2.2f, app.trimCol);
                Renderer3D::drawBox(1.58f, 3.6f, 0.35f, app.trimCol);
                glPopMatrix();
                break;
            }
            default: { // Swirling Silk Ribbons / Crescent Qi Trails
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(0.2f, -1.0f, (float)s * 1.35f);
                    glRotatef(animTime * 45.0f * (float)s, 0, 1, 0);
                    Renderer3D::setEmissive(app.auraCol, 0.55f);
                    Renderer3D::drawTorus(2.0f, 0.12f, 5, 14, app.clothCol);
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                }
                break;
            }
        }
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    template <typename ComputePoseFn, typename LeftHandFn, typename RightHandFn, typename HeadExtraFn, typename TorsoExtraFn>
    static void drawAnimeBodyAndCostume(
        const AnimeAppearance& app,
        float animTime, float attackSwing, bool isMoving,
        ComputePoseFn&& poseFn,
        LeftHandFn&& leftHandExtra,
        RightHandFn&& rightHandExtra,
        HeadExtraFn&& headExtra,
        TorsoExtraFn&& torsoExtra
    ) {
        auto& reg = GlbCharacterRegistry::instance();
        const GlbAnimeSkeletonModel* M = reg.getModel(app.gender);
        const bool crowdLod = Renderer3D::s_crowdLodMode && !app.isBoss;
        const AnimePoseAngles p = poseFn();

        glPushMatrix();
        if (std::abs(app.scale - 1.0f) > 0.001f || std::abs(app.widthScale - 1.0f) > 0.001f) {
            glScalef(app.scale * app.widthScale, app.scale, app.scale * app.widthScale);
        }

        // Subtle torso breathing / gait bob (and saddle seating drop if mounted)
        float seatDropY = (app.seatedOnMount && M) ? -M->hipPivotL.y : 0.0f;
        glPushMatrix();
        glTranslatef(0.0f, p.hipBob + seatDropY, 0.0f);

        // --- 1. ARTICULATED LEGS (Thigh + Knee + Shin + Boot from GLB!) ---
        if (M) {
            auto drawLeg = [&](bool isLeft, float hipAng, float kneeAng) {
                const Vec3& hp = isLeft ? M->hipPivotL : M->hipPivotR;
                const auto& knPart = M->parts[(int)(isLeft ? AnimeBodyPart::LegLL : AnimeBodyPart::LegRL)];
                Vec3 kOff = knPart.pivotGame - hp;
                float mountSpreadZ = app.seatedOnMount ? (isLeft ? -1.15f : 1.15f) : 0.0f;

                glPushMatrix();
                glTranslatef(hp.x, hp.y, hp.z + mountSpreadZ);
                if (app.seatedOnMount) {
                    glRotatef(isLeft ? 16.0f : -16.0f, 1, 0, 0);
                }
                glRotatef(hipAng, 0, 0, 1);

                // Upper leg dressed in secondary trousers/greaves tint (or shorts/skin tint when bareLegs)
                if (app.bareLegs) {
                    Renderer3D::setSkinMaterial();
                    glColor4f(app.skinCol.r, app.skinCol.g, app.skinCol.b, 1.0f);
                } else {
                    if (app.armorMetal) Renderer3D::setMetalMaterial(70.0f);
                    else Renderer3D::setClothMaterial();
                    glColor4f(app.secondaryCol.r, app.secondaryCol.g, app.secondaryCol.b, 1.0f);
                }
                reg.drawPart(app.gender, isLeft ? AnimeBodyPart::LegLU : AnimeBodyPart::LegRU, crowdLod);

                if (app.bareLegs) {
                    // Fitted short-shorts cuff rotating cleanly WITH the upper thigh (solid opaque coverage!)
                    Renderer3D::setClothMaterial();
                    glPushMatrix();
                    glTranslatef(0.0f, -0.58f, isLeft ? 0.03f : -0.03f);
                    glScalef(1.04f, 1.0f, 1.02f);
                    Renderer3D::drawCylinder(0.64f, 0.72f, 1.85f, 12, app.secondaryCol);
                    glPopMatrix();
                    Renderer3D::setSkinMaterial();
                }

                glTranslatef(kOff.x, kOff.y, kOff.z);
                glRotatef(kneeAng, 0, 0, 1);
                // Subtle seam-matched knee joint cap (eliminates bulbous clown balls!)
                if (!app.bareLegs) {
                    Renderer3D::drawSphere(0.42f, 6, 6, app.secondaryCol);
                } else {
                    Renderer3D::drawSphere(0.36f, 6, 6, app.skinCol);
                }

                // Lower leg & boot (or bare calves & feet when bareLegs = true)
                if (app.bareLegs) {
                    glColor4f(app.skinCol.r, app.skinCol.g, app.skinCol.b, 1.0f);
                    reg.drawPart(app.gender, isLeft ? AnimeBodyPart::LegLL : AnimeBodyPart::LegRL, crowdLod);
                } else {
                    glColor4f(app.armorCol.r, app.armorCol.g, app.armorCol.b, 1.0f);
                    reg.drawPart(app.gender, isLeft ? AnimeBodyPart::LegLL : AnimeBodyPart::LegRL, crowdLod);
                    // Slim boot cuff accent fitted cleanly at shin
                    glPushMatrix();
                    glTranslatef(0.04f, -M->shinLen * 0.42f, 0.0f);
                    Renderer3D::drawCylinder(0.48f, 0.44f, 0.36f, 8, app.trimCol);
                    glPopMatrix();
                }

                glPopMatrix();
            };
            drawLeg(true,  p.hipL, p.kneeL);
            drawLeg(false, p.hipR, p.kneeR);
        }

        // --- 2. ARTICULATED TORSO & COSTUME (Anchored at Hip Pivot so hunched Undead NEVER tear at waist!) ---
        float hipPivotY = M ? M->hipPivotL.y : 7.8f;
        glPushMatrix();
        glTranslatef(0.0f, hipPivotY, 0.0f);
        glRotatef(p.torsoTwist, 0, 1, 0);
        glRotatef(std::clamp(p.torsoLean - app.hipHunch, -28.0f, 22.0f), 0, 0, 1);
        glTranslatef(0.0f, -hipPivotY, 0.0f);

        // Subtle pelvis joint bridge closing hip seam under sharp crouch/hunch
        glPushMatrix();
        glTranslatef(0.0f, hipPivotY + 0.15f, 0.0f);
        if (app.bareLegs) {
            Renderer3D::setClothMaterial();
            glScalef(0.82f, 0.65f, 1.15f);
            Renderer3D::drawSphere(0.85f, 8, 8, app.secondaryCol); // Fitted dark shorts pelvis bridge
        } else {
            Renderer3D::setClothMaterial();
            glScalef(0.82f, 0.62f, 1.12f);
            Renderer3D::drawSphere(0.82f, 8, 8, app.secondaryCol);
        }
        glPopMatrix();

        if (M) {
            Renderer3D::setSkinMaterial();
            glColor4f(app.skinCol.r, app.skinCol.g, app.skinCol.b, 1.0f);
            reg.drawPart(app.gender, AnimeBodyPart::Torso, crowdLod);
        }
        drawTorsoOutfitAndPauldrons(app, M, animTime);
        drawBackProp(app, M, animTime);
        torsoExtra();

        // --- 3. ARTICULATED HEAD + ANIME HAIR + HEADGEAR + EYES ---
        if (M && !app.hideHead) {
            glPushMatrix();
            glTranslatef(M->neckPivot.x, M->neckPivot.y, M->neckPivot.z);
            glRotatef(p.headYaw, 0, 1, 0);
            glRotatef(p.headPitch, 0, 0, 1);
            glRotatef(p.headRoll, 1, 0, 0);

            Renderer3D::setSkinMaterial();
            glColor4f(app.skinCol.r, app.skinCol.g, app.skinCol.b, 1.0f);
            reg.drawPart(app.gender, AnimeBodyPart::Head, crowdLod);
            drawHairstyle(app, M, animTime);
            drawHeadgearAndEyes(app, M, animTime);
            headExtra();
            glPopMatrix();
        } else if (M && app.hideHead) {
            // Headless Rider Neck Collar Socket
            glPushMatrix();
            glTranslatef(M->neckPivot.x, M->neckPivot.y, M->neckPivot.z);
            headExtra();
            glPopMatrix();
        }

        // --- 4. ARTICULATED LEFT & RIGHT ARMS (from T-Pose cleanly into Combat Stance!) ---
        if (M) {
            auto drawArm = [&](bool isLeft, float pitchDeg, float rollBias, float elbBend, auto&& handCallback) {
                const Vec3& sh = isLeft ? M->shPivotL : M->shPivotR;
                const auto& fPart = M->parts[(int)(isLeft ? AnimeBodyPart::ArmLF : AnimeBodyPart::ArmRF)];
                Vec3 elOff = fPart.pivotGame - sh;
                float armDrop = isLeft ? (-70.0f - rollBias) : (+70.0f - rollBias);

                glPushMatrix();
                glTranslatef(sh.x, sh.y, sh.z);
                glRotatef(pitchDeg, 0, 0, 1);
                glRotatef(armDrop, 1, 0, 0);

                // Upper Arm sleeve or bare skin arm
                if (app.bareArms) {
                    Renderer3D::setSkinMaterial();
                    glColor4f(app.skinCol.r, app.skinCol.g, app.skinCol.b, 1.0f);
                } else {
                    Renderer3D::setClothMaterial();
                    glColor4f(app.clothCol.r, app.clothCol.g, app.clothCol.b, 1.0f);
                }
                reg.drawPart(app.gender, isLeft ? AnimeBodyPart::ArmLU : AnimeBodyPart::ArmRU, crowdLod);

                if (app.armTalismanBands) {
                    Renderer3D::setClothMaterial();
                    for (int b = 0; b < 2; ++b) {
                        float uFrac = 0.34f + (float)b * 0.30f;
                        float uRad = 0.34f - (float)b * 0.03f;
                        glPushMatrix();
                        glTranslatef(elOff.x * uFrac, elOff.y * uFrac, elOff.z * uFrac);
                        glRotatef(90.0f, 1, 0, 0);
                        Renderer3D::drawCylinder(uRad, uRad, 0.19f, 12, app.clothCol);
                        Renderer3D::drawCylinder(uRad + 0.012f, uRad + 0.012f, 0.045f, 12, app.trimCol);
                        glPopMatrix();
                    }
                }

                // Elbow Pivot & Forearm
                glTranslatef(elOff.x, elOff.y, elOff.z);
                glRotatef(isLeft ? -elbBend : +elbBend, 0, 1, 0);

                // Sleek seam-matched elbow joint bridge + Skin Forearm/Hand
                Renderer3D::drawSphere(0.28f, 6, 6, app.bareArms ? app.skinCol : app.clothCol);
                Renderer3D::setSkinMaterial();
                glColor4f(app.skinCol.r, app.skinCol.g, app.skinCol.b, 1.0f);
                reg.drawPart(app.gender, isLeft ? AnimeBodyPart::ArmLF : AnimeBodyPart::ArmRF, crowdLod);

                if (app.armTalismanBands) {
                    float dirZ = isLeft ? -1.0f : 1.0f;
                    Renderer3D::setClothMaterial();
                    for (int b = 0; b < 3; ++b) {
                        float fOff = dirZ * M->foreArmLen * (0.28f + (float)b * 0.22f);
                        float rad = 0.24f - (float)b * 0.025f;
                        glPushMatrix();
                        glTranslatef(0.0f, 0.0f, fOff);
                        glRotatef(90.0f + ((b < 2) ? (float)((b % 2 == 0) ? 14 : -14) : 0.0f), 1, 0, 0);
                        Renderer3D::drawCylinder(rad, rad, 0.14f, 12, app.clothCol);
                        Renderer3D::drawCylinder(rad + 0.012f, rad + 0.012f, 0.04f, 12, app.trimCol);
                        glPopMatrix();
                    }
                }

                // Hand Socket at Wrist/Palm
                glPushMatrix();
                glTranslatef(0.0f, 0.0f, isLeft ? (-M->foreArmLen * 0.88f) : (+M->foreArmLen * 0.88f));
                // Unroll arm drop so weapon/shield +Y points upright/forward naturally from palm
                glRotatef(isLeft ? +70.0f : -70.0f, 1, 0, 0);
                handCallback();
                glPopMatrix();

                glPopMatrix();
            };

            drawArm(true,  p.shPitchL, p.shRollL, p.elbL, leftHandExtra);
            drawArm(false, p.shPitchR, p.shRollR, p.elbR, rightHandExtra);
        }

        glPopMatrix(); // End Torso
        glPopMatrix(); // End hipBob
        glPopMatrix(); // End Scale
        Renderer3D::resetMaterial();
    }
};

} // namespace MedievalTD
