#pragma once

#include "Common.hpp"
#include "Renderer3D.hpp"
#include "SkinManager.hpp"
#include "GlbCharacterLoader.hpp"
#include "AnimeModels.hpp"
#include <cmath>

namespace MedievalTD {

struct DialogueBodyState {
    bool active = false;
    float weightShift = 0.0f;    // -1..+1 gentle hip & leg contrapposto sway
    float torsoLeanBias = 0.0f;  // +lean forward when engaged, -lean back when reacting
    float torsoTwistBias = 0.0f; // subtle conversational shoulder turn
    float headYaw = 0.0f;        // exact head look yaw relative to torso (-45..+45 deg)
    float headPitch = 0.0f;      // nod / chin lift (-18..+18 deg)
    float headRoll = 0.0f;       // natural human side head-tilt (-10..+10 deg)
    float talkGesture = 0.0f;    // 0..1 conversational open-hand cadence
    float rightArmPitch = 0.0f;  // expressive right arm conversational lift
    float leftArmPitch = 0.0f;   // expressive left arm conversational lift
    float elbowFlexL = 0.0f;     // left elbow bend
    float elbowFlexR = 0.0f;     // right elbow bend
};

class ModelDrawer {
public:
    static inline DialogueBodyState s_dlgPose;

    // Color Palette with Dynamic Skin Customization
    static Color4 colStone() {
        const auto* s = g_skins.getEquipped(SkinCategory::CastleWall);
        return s ? s->primaryColor : Color4(0.38f, 0.40f, 0.44f);
    }
    static Color4 colStoneDark() {
        const auto* s = g_skins.getEquipped(SkinCategory::CastleWall);
        return s ? s->secondaryColor : Color4(0.22f, 0.23f, 0.26f);
    }
    static Color4 colDirt() { return Color4(0.30f, 0.20f, 0.12f); }
    static Color4 colDarkMud() { return Color4(0.20f, 0.13f, 0.08f); }
    static Color4 colGrass() { return Color4(0.18f, 0.28f, 0.12f); }
    static Color4 colDarkGrass() { return Color4(0.12f, 0.20f, 0.09f); }
    static Color4 colWood() { return Color4(0.36f, 0.22f, 0.11f); }
    static Color4 colDarkWood() { return Color4(0.22f, 0.13f, 0.06f); }
    static Color4 colIron() { return Color4(0.22f, 0.23f, 0.26f); }
    static Color4 colSteel() {
        const auto* s = g_skins.getEquipped(SkinCategory::Armor);
        return s ? s->primaryColor : Color4(0.78f, 0.81f, 0.86f);
    }
    static Color4 colPolishedSteel() {
        const auto* s = g_skins.getEquipped(SkinCategory::Weapon);
        return s ? s->primaryColor : Color4(0.92f, 0.94f, 0.98f);
    }
    static Color4 colGold() { return Color4(0.98f, 0.80f, 0.22f); }
    static Color4 colBrightGold() { return Color4(1.0f, 0.92f, 0.40f); }
    static Color4 colBannerRed() {
        const auto* s = g_skins.getEquipped(SkinCategory::CastleWall);
        return s ? s->accentColor : Color4(0.72f, 0.12f, 0.15f);
    }

    // Unit Colors with Dynamic Skin Customization
    static Color4 colKnightCloth() {
        const auto* s = g_skins.getEquipped(SkinCategory::Armor);
        return s ? s->secondaryColor : Color4(0.12f, 0.32f, 0.65f); // Royal Navy
    }
    static Color4 colHeavyArmor() { return Color4(0.30f, 0.33f, 0.38f); }
    static Color4 colSkin() { return Color4(0.90f, 0.72f, 0.56f); }
    static Color4 colFrostRobe() { return Color4(0.10f, 0.30f, 0.60f); }
    static Color4 colIceCrystal() { return Color4(0.48f, 0.88f, 1.0f); }
    static Color4 colAssassin() { return Color4(0.10f, 0.11f, 0.14f); }
    static Color4 colHorse() { return Color4(0.34f, 0.18f, 0.08f); }
    static Color4 colDarkLeather() { return Color4(0.20f, 0.14f, 0.09f); }

    // Undead Zombie Colors
    static Color4 colZombieFlesh() { return Color4(0.30f, 0.44f, 0.28f); }
    static Color4 colZombieDarkFlesh() { return Color4(0.18f, 0.28f, 0.16f); }
    static Color4 colZombieCloth() { return Color4(0.20f, 0.18f, 0.14f); }
    static Color4 colZombieMouth() { return Color4(0.12f, 0.05f, 0.05f); }
    static Color4 colBone() { return Color4(0.88f, 0.86f, 0.78f); }
    static Color4 colBlood() { return Color4(0.58f, 0.06f, 0.06f); }
    static Color4 colWarlockRobe() { return Color4(0.24f, 0.08f, 0.30f); }

    // Medieval City & Citadel Colors
    static Color4 colPlaster() { return Color4(0.85f, 0.82f, 0.74f); }
    static Color4 colRoofTile() { return Color4(0.70f, 0.28f, 0.16f); } // Terracotta red/orange
    static Color4 colSlate() { return Color4(0.24f, 0.27f, 0.32f); }    // Dark slate roof
    static Color4 colWarmWindow() { return Color4(1.0f, 0.85f, 0.35f); } // Glowing lantern / window
    static Color4 colCobblestone() { return Color4(0.32f, 0.33f, 0.36f); }
    static Color4 colAvenueCobble() { return Color4(0.25f, 0.26f, 0.29f); }

    // =========================================================================
    // --- UPGRADED 3D WEAPON, SHIELD & ARMOR SKIN MODELS + LIVE VFX BUILDERS ---
    // =========================================================================

    static void drawStyledSword(float length, float width, float animTime, const SkinItem* overrideSkin = nullptr, bool isDualDagger = false) {
        const SkinItem* s = overrideSkin ? overrideSkin : g_skins.getEquippedWeapon(WeaponGroup::Sword);
        Color4 prim = s ? s->primaryColor : Color4(0.92f, 0.94f, 0.98f);
        Color4 sec  = s ? s->secondaryColor : Color4(0.98f, 0.80f, 0.22f);
        Color4 acc  = s ? s->accentColor : Color4(0.55f, 0.58f, 0.65f);
        int variant = s ? (s->variantIndex % 5) : 0;
        int vfx     = s ? static_cast<int>(s->vfxStyle) : 0;
        float glow  = s ? s->glowIntensity : 0.0f;

        glPushMatrix();
        // Leather grip & sculpted faceted pommel
        Renderer3D::setLeatherMaterial();
        glPushMatrix();
        glTranslatef(0.0f, -length * 0.13f, 0.0f);
        Renderer3D::drawCylinder(width * 0.27f, width * 0.27f, length * 0.18f, 8, colDarkLeather());
        Renderer3D::setGoldMaterial();
        glTranslatef(0.0f, -length * 0.11f, 0.0f);
        if (glow > 0.25f) Renderer3D::setEmissive(acc, glow * 0.5f);
        Renderer3D::drawOctahedron(width * 0.62f, (glow > 0.35f) ? acc : sec);
        Renderer3D::clearEmissive();
        glPopMatrix();

        // Sculpted Crossguard (5 distinct silhouettes across the 20 sword skins!)
        Renderer3D::setGoldMaterial(92.0f);
        if (glow > 0.35f) Renderer3D::setEmissive(sec, glow * 0.22f);
        glPushMatrix();
        glTranslatef(0.0f, -length * 0.03f, 0.0f);
        if (variant == 1 || variant == 3) {
            // Swept Winged / Talon Crossguard
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glRotatef(side * (variant == 3 ? 28.0f : -18.0f), 1, 0, 0);
                glTranslatef(0.0f, 0.0f, side * width * 1.15f);
                Renderer3D::drawBox(width * 0.55f, width * 0.55f, width * 2.15f, sec);
                glPopMatrix();
            }
        } else {
            Renderer3D::drawCylinder(width * 0.30f, width * 0.30f, width * 3.15f, 8, sec);
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(0.0f, 0.0f, side * width * 1.65f);
                Renderer3D::drawSphere(width * 0.44f, 5, 6, (variant == 2 || variant == 4) ? acc : sec);
                glPopMatrix();
            }
        }
        // Embedded Crossguard Jewel
        Renderer3D::setCrystalMaterial(105.0f);
        if (glow > 0.15f) Renderer3D::setEmissive(acc, glow * 0.75f);
        Renderer3D::drawOctahedron(width * 0.42f, acc);
        Renderer3D::clearEmissive();
        glPopMatrix();

        // Sculpted Blade Body (varies cleanly across variants 0..4)
        Renderer3D::setMetalMaterial(96.0f);
        if (glow > 0.18f) Renderer3D::setEmissive(prim, glow * 0.36f);
        if (variant == 1) {
            // Curved Falchion / Sabre silhouette
            glPushMatrix();
            glRotatef(5.0f, 0, 0, 1);
            Renderer3D::drawDiamondBlade(width * 1.08f, length * 0.68f, width * 0.32f, prim, acc);
            glTranslatef(-width * 0.08f, length * 0.62f, 0.0f);
            glRotatef(-14.0f, 0, 0, 1);
            Renderer3D::drawDiamondBlade(width * 0.92f, length * 0.42f, width * 0.28f, prim, acc);
            glPopMatrix();
        } else if (variant == 2) {
            // Serrated Flamberge / Twin-Notched Cleaver
            Renderer3D::drawDiamondBlade(width * 1.18f, length, width * 0.36f, prim, acc);
            for (int notch = 0; notch < 3; notch++) {
                glPushMatrix();
                glTranslatef(width * 0.56f * ((notch % 2 == 0) ? 1.0f : -1.0f), length * (0.28f + 0.22f * notch), 0.0f);
                glRotatef((notch % 2 == 0) ? -45.0f : 45.0f, 0, 0, 1);
                Renderer3D::drawCone(width * 0.30f, width * 0.78f, 4, acc);
                glPopMatrix();
            }
        } else if (variant == 4 && !isDualDagger) {
            // Royal Heavy Claymore / Dragon-Scythe Flare
            Renderer3D::drawDiamondBlade(width * 1.24f, length * 1.05f, width * 0.38f, prim, acc);
            glPushMatrix();
            glTranslatef(width * 0.45f, length * 0.72f, 0.0f);
            glRotatef(-36.0f, 0, 0, 1);
            Renderer3D::drawDiamondBlade(width * 0.58f, length * 0.30f, width * 0.24f, acc, sec);
            glPopMatrix();
        } else {
            Renderer3D::drawDiamondBlade(width, length, width * 0.34f, prim, acc);
        }

        // Luminous Inlaid Fuller Spine along Center of Blade
        if (glow > 0.15f) {
            Renderer3D::setCrystalMaterial(105.0f);
            Renderer3D::setEmissive(acc, std::min(1.0f, glow * 0.85f));
            glPushMatrix();
            glTranslatef(0.0f, length * 0.40f, 0.0f);
            Renderer3D::drawBox(width * 0.24f, length * 0.66f, width * 0.40f, acc);
            glPopMatrix();
        }
        Renderer3D::resetMaterial();

        // Real-time 3D Weapon Skin Particle / Halo VFX
        if (vfx > 0) {
            Renderer3D::drawSkinVfxAura(animTime, vfx, glow, prim, acc, width * 1.55f, length * 0.92f);
        }
        glPopMatrix();
    }

    static void drawStyledHammer(float shaftLen, float headScale, float animTime, const SkinItem* overrideSkin = nullptr, bool isPickaxe = false) {
        const SkinItem* s = overrideSkin ? overrideSkin : g_skins.getEquippedWeapon(WeaponGroup::Hammer);
        Color4 prim = s ? s->primaryColor : Color4(0.72f, 0.75f, 0.80f);
        Color4 sec  = s ? s->secondaryColor : Color4(0.42f, 0.26f, 0.14f);
        Color4 acc  = s ? s->accentColor : Color4(0.92f, 0.74f, 0.24f);
        int variant = isPickaxe ? 3 : (s ? (s->variantIndex % 4) : 0);
        int vfx     = s ? static_cast<int>(s->vfxStyle) : 0;
        float glow  = s ? s->glowIntensity : 0.0f;

        glPushMatrix();
        // Tapered Haft & Metallic Collar Bands
        Renderer3D::setLeatherMaterial();
        Renderer3D::drawCylinder(0.55f * headScale, 0.65f * headScale, shaftLen, 8, sec);
        Renderer3D::setGoldMaterial();
        for (float t : { -0.42f, 0.28f }) {
            glPushMatrix();
            glTranslatef(0.0f, shaftLen * t, 0.0f);
            Renderer3D::drawCylinder(0.75f * headScale, 0.75f * headScale, 0.9f * headScale, 8, acc);
            glPopMatrix();
        }

        // Weapon Head at +Y top
        glTranslatef(0.0f, shaftLen * 0.46f, 0.0f);
        Renderer3D::setMetalMaterial(92.0f);
        if (glow > 0.20f) Renderer3D::setEmissive(prim, glow * 0.34f);

        if (variant == 1) {
            // Double-Bitted Greataxe Crescents
            Renderer3D::drawBox(1.8f * headScale, 2.2f * headScale, 1.8f * headScale, sec);
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(side * 1.9f * headScale, 0.0f, 0.0f);
                glRotatef(-side * 90.0f, 0, 0, 1);
                Renderer3D::drawDiamondBlade(2.8f * headScale, 3.2f * headScale, 0.65f * headScale, prim, acc);
                glPopMatrix();
            }
        } else if (variant == 3) {
            // Crystal-Edged Quarry Pickaxe / War Pick
            Renderer3D::drawBox(2.0f * headScale, 1.6f * headScale, 1.8f * headScale, prim);
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glRotatef(side * 90.0f, 0, 0, 1);
                Renderer3D::drawCone(1.05f * headScale, 4.4f * headScale, 5, (glow > 0.25f) ? acc : prim);
                glPopMatrix();
            }
        } else {
            // Heavy Flanged Warhammer / Runic Anvil Maul
            Renderer3D::drawBox(4.4f * headScale, 3.2f * headScale, 3.2f * headScale, prim);
            if (glow > 0.15f) Renderer3D::setEmissive(acc, glow * 0.72f);
            Renderer3D::drawBox(4.65f * headScale, 0.9f * headScale, 3.45f * headScale, acc);
            if (variant == 2) {
                for (float side : { -1.0f, 1.0f }) {
                    glPushMatrix();
                    glTranslatef(side * 2.4f * headScale, 0.0f, 0.0f);
                    glRotatef(-side * 90.0f, 0, 0, 1);
                    Renderer3D::drawCone(1.3f * headScale, 1.4f * headScale, 6, sec);
                    glPopMatrix();
                }
            }
        }
        // Top Spear Crown Spike
        glPushMatrix();
        glTranslatef(0.0f, 1.8f * headScale, 0.0f);
        Renderer3D::drawCone(0.95f * headScale, 2.6f * headScale, 4, acc);
        glPopMatrix();
        Renderer3D::resetMaterial();

        if (vfx > 0) {
            glPushMatrix();
            glTranslatef(0.0f, -2.2f * headScale, 0.0f);
            Renderer3D::drawSkinVfxAura(animTime, vfx, glow, prim, acc, 3.1f * headScale, 5.2f * headScale);
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawStyledPolearm(float shaftLen, float animTime, const SkinItem* overrideSkin = nullptr, bool isHalberd = false) {
        const SkinItem* s = overrideSkin ? overrideSkin : g_skins.getEquippedWeapon(WeaponGroup::Polearm);
        Color4 prim = s ? s->primaryColor : Color4(0.84f, 0.87f, 0.92f);
        Color4 sec  = s ? s->secondaryColor : Color4(0.46f, 0.28f, 0.14f);
        Color4 acc  = s ? s->accentColor : Color4(0.18f, 0.38f, 0.72f);
        int variant = isHalberd ? 1 : (s ? (s->variantIndex % 4) : 0);
        int vfx     = s ? static_cast<int>(s->vfxStyle) : 0;
        float glow  = s ? s->glowIntensity : 0.0f;

        glPushMatrix();
        Renderer3D::setLeatherMaterial();
        Renderer3D::drawCylinder(0.42f, 0.95f, shaftLen, 8, sec);
        // Sculpted Guard Cone
        glTranslatef(0.0f, shaftLen * 0.42f, 0.0f);
        Renderer3D::setGoldMaterial();
        Renderer3D::drawCone(1.85f, 2.0f, 8, acc);

        glTranslatef(0.0f, 2.2f, 0.0f);
        Renderer3D::setMetalMaterial(95.0f);
        if (glow > 0.20f) Renderer3D::setEmissive(prim, glow * 0.38f);
        if (variant == 1 || variant == 3) {
            // Crescent Halberd / Guandao Blade
            Renderer3D::drawDiamondBlade(1.45f, 6.4f, 0.42f, prim, acc);
            glPushMatrix();
            glTranslatef(1.1f, 2.0f, 0.0f);
            glRotatef(-25.0f, 0, 0, 1);
            Renderer3D::drawBox(1.8f, 3.2f, 0.32f, (variant == 3) ? acc : prim);
            glPopMatrix();
        } else if (variant == 2) {
            // Imperial Three-Tined Trident
            Renderer3D::drawDiamondBlade(1.15f, 6.2f, 0.36f, prim, acc);
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(0.0f, 1.2f, side * 1.15f);
                glRotatef(side * 12.0f, 1, 0, 0);
                Renderer3D::drawCone(0.48f, 3.8f, 5, acc);
                glPopMatrix();
            }
        } else {
            // Tapered Jousting Spearhead
            Renderer3D::drawDiamondBlade(1.25f, 6.0f, 0.44f, prim, acc);
        }
        Renderer3D::resetMaterial();

        // Fluttering Silk War Pennant Banner
        glPushMatrix();
        glTranslatef(0.0f, -2.5f, 0.0f);
        glRotatef(std::sin(animTime * 8.2f) * 20.0f, 0, 1, 0);
        Renderer3D::setClothMaterial();
        Renderer3D::drawBox(0.24f, 6.2f, 2.8f, acc);
        Renderer3D::resetMaterial();
        glPopMatrix();

        if (vfx > 0) {
            Renderer3D::drawSkinVfxAura(animTime, vfx, glow, prim, acc, 2.4f, 6.8f);
        }
        glPopMatrix();
    }

    static void drawStyledBow(float animTime, float attackSwing, const SkinItem* overrideSkin = nullptr, bool isCrossbow = false, float bowScale = 1.0f) {
        const SkinItem* s = overrideSkin ? overrideSkin : g_skins.getEquippedWeapon(WeaponGroup::Bow);
        Color4 prim = s ? s->primaryColor : Color4(0.48f, 0.30f, 0.15f);
        Color4 sec  = s ? s->secondaryColor : Color4(0.82f, 0.84f, 0.88f);
        Color4 acc  = s ? s->accentColor : Color4(0.94f, 0.78f, 0.28f);
        int variant = isCrossbow ? 2 : (s ? (s->variantIndex % 3) : 0);
        int vfx     = s ? static_cast<int>(s->vfxStyle) : 0;
        float glow  = s ? s->glowIntensity : 0.0f;

        glPushMatrix();
        glScalef(bowScale, bowScale, bowScale);

        Renderer3D::setMetalMaterial(85.0f);
        if (glow > 0.20f) Renderer3D::setEmissive(prim, glow * 0.32f);
        if (variant == 2) {
            // Repeating Heavy Arbalest / Arcane Carbine
            Renderer3D::drawBox(5.4f, 0.75f, 0.80f, sec);
            for (float sgn : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(2.1f, 0.0f, sgn * 2.1f);
                glRotatef(sgn * -18.0f, 0, 1, 0);
                Renderer3D::drawBox(0.55f, 0.45f, 4.4f, prim);
                glPopMatrix();
            }
            Renderer3D::setCrystalMaterial(98.0f);
            if (glow > 0.15f) Renderer3D::setEmissive(acc, glow * 0.8f);
            glPushMatrix();
            glTranslatef(1.8f, 0.55f, 0.0f);
            Renderer3D::drawOctahedron(0.65f, acc);
            glPopMatrix();
        } else {
            // Sculpted Double-Curved Reflex Greatbow
            Renderer3D::drawCapsule(0.44f, 7.6f, 8, prim);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawCylinder(0.62f, 0.62f, 2.0f, 8, acc);
            for (float signY : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(-0.55f, signY * 4.4f, 0.0f);
                glRotatef(signY * (variant == 1 ? 34.0f : 26.0f), 0, 0, 1);
                Renderer3D::drawCylinder(0.32f, 0.16f, 3.1f, 6, sec);
                glTranslatef(0.0f, signY * 1.6f, 0.0f);
                Renderer3D::drawSphere(0.38f, 5, 6, acc);
                glPopMatrix();
            }
            // Glowing Dynamic Taut Bowstring + Elemental Nocked Arrow
            float pullBack = 0.25f + std::clamp(attackSwing, 0.0f, 1.0f) * 2.4f;
            Renderer3D::setCrystalMaterial(90.0f);
            if (glow > 0.2f) Renderer3D::setEmissive(acc, glow * 0.75f);
            glColor4f(acc.r, acc.g, acc.b, 1.0f);
            glLineWidth(1.8f);
            glBegin(GL_LINE_STRIP);
            glVertex3f(-1.2f,  5.8f, 0.0f);
            glVertex3f(-1.2f - pullBack, 0.0f, 0.0f);
            glVertex3f(-1.2f, -5.8f, 0.0f);
            glEnd();
            glLineWidth(1.0f);

            glPushMatrix();
            glTranslatef(2.4f - pullBack * 0.7f, 0.0f, 0.0f);
            Renderer3D::drawBox(6.8f, 0.24f, 0.24f, sec);
            glTranslatef(3.5f, 0.0f, 0.0f);
            Renderer3D::drawBox(1.1f, 0.55f, 0.55f, acc);
            glPopMatrix();
        }
        Renderer3D::resetMaterial();

        if (vfx > 0) {
            glPushMatrix();
            glTranslatef(0.0f, -4.5f, 0.0f);
            Renderer3D::drawSkinVfxAura(animTime, vfx, glow, prim, acc, 2.2f, 9.0f);
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawStyledStaff(float staffLen, float animTime, float attackSwing, const SkinItem* overrideSkin = nullptr, bool isCenser = false) {
        const SkinItem* s = overrideSkin ? overrideSkin : g_skins.getEquippedWeapon(WeaponGroup::Staff);
        Color4 prim = s ? s->primaryColor : Color4(0.48f, 0.88f, 1.00f);
        Color4 sec  = s ? s->secondaryColor : Color4(0.40f, 0.25f, 0.12f);
        Color4 acc  = s ? s->accentColor : Color4(0.92f, 0.76f, 0.28f);
        int variant = isCenser ? 3 : (s ? (s->variantIndex % 4) : 0);
        int vfx     = s ? static_cast<int>(s->vfxStyle) : 2;
        float glow  = s ? std::max(0.28f, s->glowIntensity) : 0.45f;

        glPushMatrix();
        Renderer3D::setLeatherMaterial();
        Renderer3D::drawCylinder(0.46f, 0.56f, staffLen, 8, sec);
        Renderer3D::setGoldMaterial();
        glPushMatrix();
        glTranslatef(0.0f, staffLen * 0.36f, 0.0f);
        Renderer3D::drawCylinder(0.95f, 0.62f, 1.5f, 8, acc);
        glPopMatrix();

        // Levitating Crystal Crown & Prongs
        float crownY = staffLen * 0.56f + std::sin(animTime * 4.2f) * 0.55f;
        glTranslatef(0.0f, crownY, 0.0f);

        if (variant == 1) {
            // Crescent Moon Crozier Wings
            Renderer3D::setGoldMaterial();
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(0.0f, 0.2f, side * 1.45f);
                glRotatef(side * -30.0f, 1, 0, 0);
                Renderer3D::drawCone(0.42f, 2.8f, 6, acc);
                glPopMatrix();
            }
        } else if (variant == 2) {
            // Rotating Astral Gyro Ring Crown
            Renderer3D::setGoldMaterial();
            glPushMatrix();
            glRotatef(animTime * 95.0f, 0.4f, 1.0f, 0.3f);
            Renderer3D::drawTorus(2.4f, 0.22f, 8, 16, acc);
            glPopMatrix();
        } else if (variant == 3) {
            // Pyromancer Flaming Censer Cone
            Renderer3D::setMetalMaterial();
            glPushMatrix();
            glTranslatef(0.0f, -1.2f, 0.0f);
            Renderer3D::drawCone(1.8f, 2.2f, 6, sec);
            glPopMatrix();
        }

        // Core Crystal + Orbiting Satellites
        glPushMatrix();
        glRotatef(animTime * 80.0f + attackSwing * 180.0f, 0, 1, 0);
        Renderer3D::setCrystalMaterial(105.0f);
        Renderer3D::setEmissive(prim, glow * 0.85f);
        Renderer3D::drawOctahedron(2.15f + attackSwing * 0.7f, prim);
        for (int k = 0; k < 3; k++) {
            float ang = (float)k * 2.09439f - animTime * 3.6f;
            glPushMatrix();
            glTranslatef(std::cos(ang) * 3.4f, std::sin(animTime * 5.0f + k) * 0.6f, std::sin(ang) * 3.4f);
            Renderer3D::drawOctahedron(0.78f, acc);
            glPopMatrix();
        }
        Renderer3D::resetMaterial();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, -2.2f, 0.0f);
        Renderer3D::drawSkinVfxAura(animTime, vfx, glow, prim, acc, 2.8f, 5.0f);
        glPopMatrix();
        glPopMatrix();
    }

    static void drawStyledShield(float w, float h, float curve, float animTime, const Color4& fallbackBody, const SkinItem* overrideSkin = nullptr) {
        const SkinItem* s = overrideSkin ? overrideSkin : g_skins.getEquippedWeapon(WeaponGroup::Shield);
        Color4 body = s ? s->primaryColor : fallbackBody;
        Color4 rim  = s ? s->secondaryColor : colPolishedSteel();
        Color4 crest = s ? s->accentColor : colGold();
        int variant = s ? (s->variantIndex % 4) : 0;
        int vfx     = s ? static_cast<int>(s->vfxStyle) : 0;
        float glow  = s ? s->glowIntensity : 0.0f;

        glPushMatrix();
        if (glow > 0.25f) Renderer3D::setEmissive(rim, glow * 0.20f);
        Renderer3D::drawCurvedHeaterShield(w, h, curve, body, rim, crest);

        // 3D Sculpted Heraldry Boss & Wing/Cross Overlays on Outer Convex Face (+Z)
        Renderer3D::setGoldMaterial(95.0f);
        if (glow > 0.15f) Renderer3D::setEmissive(crest, glow * 0.75f);
        glPushMatrix();
        glTranslatef(0.0f, h * 0.04f, curve * 0.75f + 0.35f);
        if (variant == 2) {
            // Archangel Winged Boss
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(side * w * 0.26f, 0.0f, 0.0f);
                glRotatef(-side * 25.0f, 0, 0, 1);
                Renderer3D::drawBox(w * 0.32f, h * 0.16f, 0.45f, crest);
                glPopMatrix();
            }
        }
        Renderer3D::drawOctahedron(std::min(w, h) * 0.16f, crest);
        glPopMatrix();
        Renderer3D::resetMaterial();

        // Hard-Light Energy Barrier Aura around Shield
        if (vfx > 0 && glow > 0.22f) {
            glPushMatrix();
            glRotatef(90.0f, 1, 0, 0);
            glTranslatef(0.0f, curve * 0.5f, -h * 0.35f);
            Renderer3D::drawSkinVfxAura(animTime, vfx, glow * 0.90f, body, crest, w * 0.48f, h * 0.75f);
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawArmorSkinFlourishes(float shoulderY, float shoulderSpan, float animTime, const SkinItem* overrideArmor = nullptr) {
        const SkinItem* arm = overrideArmor ? overrideArmor : g_skins.getEquipped(SkinCategory::Armor);
        if (!arm) return;
        int variant = arm->variantIndex;
        int vfx     = static_cast<int>(arm->vfxStyle);
        float glow  = arm->glowIntensity;

        // Multi-tiered Armored Shoulder Pauldrons with Trim Ridges
        for (float side : { -1.0f, 1.0f }) {
            glPushMatrix();
            glTranslatef(0.0f, shoulderY, side * shoulderSpan);
            Renderer3D::setMetalMaterial(88.0f);
            if (glow > 0.2f) Renderer3D::setEmissive(arm->primaryColor, glow * 0.25f);
            Renderer3D::drawDome(shoulderSpan * 0.52f, 5, 8, arm->primaryColor);
            glTranslatef(0.0f, shoulderSpan * 0.22f, side * shoulderSpan * 0.12f);
            Renderer3D::setGoldMaterial(92.0f);
            if (glow > 0.2f) Renderer3D::setEmissive(arm->accentColor, glow * 0.65f);
            Renderer3D::drawBox(shoulderSpan * 0.56f, shoulderSpan * 0.16f, shoulderSpan * 0.52f, arm->accentColor);
            if (variant >= 2) {
                // Upward Royal / Wyrm / Angelic Shoulder Crest Spikes
                glTranslatef(0.0f, shoulderSpan * 0.24f, side * shoulderSpan * 0.10f);
                glRotatef(side * -24.0f, 1, 0, 0);
                Renderer3D::drawCone(shoulderSpan * 0.18f, shoulderSpan * 0.55f, 4, arm->accentColor);
            }
            Renderer3D::resetMaterial();
            glPopMatrix();
        }

        // Armor Halo / Ember / Void Back Aura for Rare..Mythic Armors
        if (vfx > 0 && glow > 0.25f) {
            glPushMatrix();
            glTranslatef(-shoulderSpan * 0.45f, shoulderY - shoulderSpan * 0.5f, 0.0f);
            Renderer3D::drawSkinVfxAura(animTime, vfx, glow * 0.78f, arm->primaryColor, arm->accentColor, shoulderSpan * 0.72f, shoulderSpan * 1.45f);
            glPopMatrix();
        }
    }

    static void drawWeaponSkinPreview(const SkinItem& skin, float animTime) {
        switch (skin.weaponGroup) {
            case WeaponGroup::Sword:
                glPushMatrix();
                glTranslatef(0.0f, 3.8f, 0.0f);
                glRotatef(18.0f, 0, 0, 1);
                drawStyledSword(14.5f, 1.85f, animTime, &skin);
                glPopMatrix();
                break;
            case WeaponGroup::Hammer:
                glPushMatrix();
                glTranslatef(0.0f, 10.2f, 0.0f);
                glRotatef(16.0f, 0, 0, 1);
                drawStyledHammer(15.0f, 1.05f, animTime, &skin, (skin.name.find("Pickaxe") != std::string::npos));
                glPopMatrix();
                break;
            case WeaponGroup::Polearm:
                glPushMatrix();
                glTranslatef(0.0f, 9.5f, 0.0f);
                glRotatef(16.0f, 0, 0, 1);
                drawStyledPolearm(16.0f, animTime, &skin, (skin.name.find("Halberd") != std::string::npos || skin.name.find("Guandao") != std::string::npos));
                glPopMatrix();
                break;
            case WeaponGroup::Bow:
                glPushMatrix();
                glTranslatef(0.0f, 10.5f, 0.0f);
                glRotatef(-18.0f, 0, 0, 1);
                drawStyledBow(animTime, 0.35f + 0.25f * std::sin(animTime * 2.4f), &skin,
                              (skin.name.find("Arbalest") != std::string::npos || skin.name.find("Carbine") != std::string::npos ||
                               skin.name.find("Fusil") != std::string::npos || skin.name.find("Xbow") != std::string::npos),
                              1.35f);
                glPopMatrix();
                break;
            case WeaponGroup::Staff:
                glPushMatrix();
                glTranslatef(0.0f, 10.0f, 0.0f);
                glRotatef(12.0f, 0, 0, 1);
                drawStyledStaff(16.5f, animTime, 0.0f, &skin, (skin.name.find("Censer") != std::string::npos));
                glPopMatrix();
                break;
            case WeaponGroup::Shield:
                glPushMatrix();
                glTranslatef(0.0f, 10.5f, 0.0f);
                drawStyledShield(9.8f, 13.8f, 2.3f, animTime, skin.primaryColor, &skin);
                glPopMatrix();
                break;
            default:
                break;
        }
    }

    // --- 1. ALDRIC'S MONUMENTAL GOTHIC FORTRESS ---
    static void drawCastleWallStatic(bool isTwoGates) {
        float wallWidth = isTwoGates ? 1170.0f : 960.0f;
        float halfWidth = wallWidth * 0.5f;
        float shadowWidth = isTwoGates ? 1210.0f : 1000.0f;

        Renderer3D::drawContactShadow(0, 0, 42.0f, shadowWidth, 0.62f);

        auto drawWallWithGateGaps = [&](float cx, float cy, float bx, float by, Color4 col) {
            if (!isTwoGates) {
                float segLen = halfWidth - 55.0f;
                for (float side : { -1.0f, 1.0f }) {
                    glPushMatrix();
                    glTranslatef(cx, cy, side * (55.0f + segLen * 0.5f));
                    Renderer3D::drawBox(bx, by, segLen, col);
                    glPopMatrix();
                }
            } else {
                float spans[3][2] = { { -halfWidth, -220.0f }, { -110.0f, 110.0f }, { 220.0f, halfWidth } };
                for (int s = 0; s < 3; s++) {
                    float z0 = spans[s][0], z1 = spans[s][1];
                    glPushMatrix();
                    glTranslatef(cx, cy, (z0 + z1) * 0.5f);
                    Renderer3D::drawBox(bx, by, z1 - z0, col);
                    glPopMatrix();
                }
            }
        };

        // A. Heavy Ashlar Plinth Foundation
        drawWallWithGateGaps(0.0f, 5.0f, 48.0f, 10.0f, colStoneDark());
        drawWallWithGateGaps(0.0f, 10.5f, 42.0f, 4.0f, Color4(0.28f, 0.30f, 0.34f));

        // B. Main Curtain Wall & Buttress Piers + Iron Sconce Brackets
        drawWallWithGateGaps(0.0f, 14.0f, 36.0f, 28.0f, colStone());
        glPushMatrix();
        glTranslatef(0.0f, 40.0f, 0.0f);
        Renderer3D::drawBox(36.0f, 24.0f, wallWidth, colStone());
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 29, 0);
        for (int c = 0; c <= 18; c += 9) {
            glPushMatrix();
            glTranslatef(18.2f, (float)c, 0);
            Renderer3D::drawBox(0.9f, 1.0f, wallWidth, colStoneDark());
            glPopMatrix();
        }
        for (int bz = (int)(-halfWidth + 24); bz <= (int)(halfWidth - 24); bz += 48) {
            if (isTwoGates) {
                if (std::abs(bz - (-165)) < 54 || std::abs(bz - 165) < 54 || std::abs(bz) < 34) continue;
            } else {
                if (std::abs(bz) < 54) continue;
            }
            glPushMatrix();
            glTranslatef(20.0f, -6.0f, (float)bz);
            Renderer3D::drawBox(6.0f, 34.0f, 6.5f, colStoneDark());
            glTranslatef(0.5f, 17.5f, 0.0f);
            Renderer3D::drawCone(4.2f, 6.0f, 4, colStone());
            glPopMatrix();

            glPushMatrix();
            glTranslatef(23.5f, 11.0f, (float)bz);
            Renderer3D::drawBox(1.8f, 3.0f, 1.8f, colIron());
            glPopMatrix();
        }
        glPopMatrix();

        // C. Corbelled Machicolation Table & Flagstone Rampart Walkway
        glPushMatrix();
        glTranslatef(0, 53, 0);
        Renderer3D::drawBox(46, 5.5f, wallWidth + 4.0f, colStoneDark());
        glTranslatef(0.0f, 3.0f, 0.0f);
        Renderer3D::drawBox(38.0f, 1.2f, wallWidth, colAvenueCobble());
        glTranslatef(-18.5f, 2.5f, 0.0f);
        Renderer3D::drawBox(3.5f, 5.0f, wallWidth, colStone());
        glPopMatrix();

        int maxCorbelZ = (int)(halfWidth - 10.0f);
        for (int z = -maxCorbelZ; z <= maxCorbelZ; z += 14) {
            glPushMatrix();
            glTranslatef(20.5f, 48.2f, (float)z);
            Renderer3D::drawBox(4.5f, 4.5f, 3.5f, colStoneDark());
            glPopMatrix();
        }

        // D. Stepped Crenellated Merlons with Stone Capstones & Splayed Arrow Slits
        int maxBattlementZ = (int)(halfWidth - 12.0f);
        for (int i = -maxBattlementZ; i <= maxBattlementZ; i += 24) {
            if (isTwoGates) {
                if (std::abs(i - (-165)) < 28 || std::abs(i - 165) < 28 || std::abs(i) < 26) continue;
            } else {
                if (std::abs(i) < 24) continue;
            }
            glPushMatrix();
            glTranslatef(19.0f, 60.5f, (float)i);
            Renderer3D::drawBox(9.5f, 12.5f, 14.5f, colStone());
            glPushMatrix();
            glTranslatef(0.0f, 6.8f, 0.0f);
            Renderer3D::drawBox(11.2f, 2.0f, 16.2f, colStoneDark());
            glPopMatrix();
            glTranslatef(4.9f, 0, 0);
            Renderer3D::drawBox(0.6f, 7.0f, 1.4f, Color4(0.05f, 0.05f, 0.08f));
            glPopMatrix();
        }

        // E. Ornate Flanking Round Watchtowers (Static masonry, roofs, finials & wrought iron braziers)
        auto drawWatchtowerStatic = [&](float tz) {
            Renderer3D::drawContactShadow(4, tz, 34.0f, 34.0f, 0.58f);

            glPushMatrix();
            glTranslatef(4, 6.0f, tz);
            Renderer3D::drawCylinder(28, 26, 12, 16, colStoneDark());
            glPopMatrix();

            glPushMatrix();
            glTranslatef(4, 45, tz);
            Renderer3D::drawCylinder(25, 22.5f, 78, 16, colStone());
            for (float sy : { -22.0f, 0.0f, 22.0f }) {
                glPushMatrix();
                glTranslatef(0, sy, 0);
                Renderer3D::drawCylinder(25.2f, 25.2f, 2.5f, 16, colStoneDark());
                glPopMatrix();
            }
            for (float wang : { -32.0f, 0.0f, 32.0f }) {
                glPushMatrix();
                glRotatef(wang, 0, 1, 0);
                glTranslatef(23.5f, 10.0f, 0.0f);
                Renderer3D::drawBox(1.5f, 9.0f, 2.6f, colWarmWindow());
                glPopMatrix();
            }
            glTranslatef(0, 41, 0);
            Renderer3D::drawCylinder(27.5f, 28.5f, 7.0f, 16, colStoneDark());
            glTranslatef(0, 5.5f, 0);
            Renderer3D::drawCylinder(28.5f, 28.5f, 4.5f, 16, colStone());
            glPopMatrix();

            glPushMatrix();
            glTranslatef(4, 96, tz);
            Renderer3D::drawCone(31, 14, 16, colStoneDark());
            glTranslatef(0, 8.0f, 0);
            Renderer3D::drawCone(29, 36, 16, colBannerRed());
            glPopMatrix();

            glPushMatrix();
            glTranslatef(4, 123, tz);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawDome(4.2f, 6, 12, colGold());
            Renderer3D::drawCylinder(0.6f, 0.4f, 16.0f, 6, colGold());
            Renderer3D::resetMaterial();
            glPopMatrix();

            glPushMatrix();
            glTranslatef(27, 48, tz);
            Renderer3D::setMetalMaterial();
            Renderer3D::drawCylinder(2.2f, 4.4f, 5.2f, 8, colIron());
            Renderer3D::resetMaterial();
            glPopMatrix();
        };

        if (isTwoGates) {
            float towerZ[6] = { -585.0f, -420.0f, -270.0f, 270.0f, 420.0f, 585.0f };
            for (int t = 0; t < 6; t++) drawWatchtowerStatic(towerZ[t]);
        } else {
            float towerZ[6] = { -480.0f, -320.0f, -160.0f, 160.0f, 320.0f, 480.0f };
            for (int t = 0; t < 6; t++) drawWatchtowerStatic(towerZ[t]);
        }

        // F. Wide Vaulted Stone Gatehouse Arch & Raised Portcullis
        auto drawTimberGate = [&](float gz) {
            glPushMatrix();
            glTranslatef(0.0f, 0.15f, gz);
            Renderer3D::drawBox(52.0f, 0.8f, 110.0f, colAvenueCobble());
            glPopMatrix();

            for (float side : { -58.5f, 58.5f }) {
                glPushMatrix();
                glTranslatef(14.0f, 29.0f, gz + side);
                Renderer3D::drawBox(22.0f, 58.0f, 9.0f, colStoneDark());
                glTranslatef(0.0f, 31.0f, 0.0f);
                Renderer3D::drawBox(24.0f, 6.0f, 11.0f, colStone());
                glPopMatrix();
            }
            glPushMatrix();
            glTranslatef(21.0f, 47.0f, gz);
            Renderer3D::drawBox(10.0f, 16.0f, 114.0f, colStoneDark());
            glTranslatef(5.4f, 0.0f, 0.0f);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawBox(1.0f, 9.0f, 8.0f, colBannerRed());
            Renderer3D::drawBox(1.3f, 5.0f, 1.5f, colGold());
            Renderer3D::drawBox(1.3f, 1.5f, 5.0f, colGold());
            Renderer3D::resetMaterial();
            glPopMatrix();

            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(-8.0f, 14.0f, gz + side * 53.5f);
                Renderer3D::drawBox(18.0f, 28.0f, 2.4f, colDarkWood());
                Renderer3D::setMetalMaterial();
                for (float bandY : { -8.0f, 0.0f, 8.0f }) {
                    glPushMatrix();
                    glTranslatef(0.0f, bandY, -side * 1.25f);
                    Renderer3D::drawBox(16.0f, 1.4f, 0.5f, colIron());
                    glPopMatrix();
                }
                Renderer3D::resetMaterial();
                glPopMatrix();
            }

            glPushMatrix();
            glTranslatef(18.0f, 33.0f, gz);
            Renderer3D::setMetalMaterial();
            for (int pz = -48; pz <= 48; pz += 8) {
                glPushMatrix();
                glTranslatef(0, 0, (float)pz);
                Renderer3D::drawCylinder(0.45f, 0.45f, 12.0f, 6, colIron());
                glTranslatef(0, -6.5f, 0);
                Renderer3D::drawCone(0.8f, 2.4f, 4, colIron());
                glPopMatrix();
            }
            for (int py = -3; py <= 4; py += 4) {
                glPushMatrix();
                glTranslatef(0, (float)py, 0);
                Renderer3D::drawBox(1.0f, 0.8f, 104.0f, colIron());
                glPopMatrix();
            }
            Renderer3D::resetMaterial();
            glPopMatrix();
        };

        // G. Heavy Bronze Defense Artillery Cannon & Ammo Depot (Static parts)
        auto drawArtilleryStatic = [&](float cz) {
            glPushMatrix();
            glTranslatef(15, 58, cz);
            Renderer3D::drawBox(15.0f, 6.5f, 10.5f, colDarkWood());
            for (int wx = -5; wx <= 5; wx += 10) {
                for (int wz = -5; wz <= 5; wz += 10) {
                    glPushMatrix();
                    glTranslatef((float)wx, -2.5f, (float)wz);
                    Renderer3D::drawCylinder(2.8f, 2.8f, 1.4f, 12, colIron());
                    glPopMatrix();
                }
            }
            glPushMatrix();
            glTranslatef(3.5f, 4.0f, 0);
            glRotatef(12.0f, 0, 0, 1);
            Renderer3D::setMetalMaterial(85.0f);
            Renderer3D::drawCylinder(4.4f, 3.4f, 24.0f, 14, Color4(0.45f, 0.38f, 0.22f));
            glTranslatef(0, 12.0f, 0);
            Renderer3D::drawCylinder(4.2f, 4.0f, 2.2f, 14, colGold());
            Renderer3D::resetMaterial();
            glPopMatrix();
            glPopMatrix();

            glPushMatrix();
            glTranslatef(12.0f, 57.0f, cz - 15.0f);
            Renderer3D::drawBox(8.5f, 5.5f, 8.5f, colWood());
            glPushMatrix();
            glTranslatef(0, 1.5f, 0);
            Renderer3D::drawBox(8.8f, 1.2f, 8.8f, colIron());
            glPopMatrix();
            glPushMatrix();
            glTranslatef(-1.5f, 4.2f, -1.2f);
            Renderer3D::drawCylinder(2.0f, 2.2f, 4.6f, 8, Color4(0.48f, 0.30f, 0.16f));
            glPopMatrix();
            glPushMatrix();
            glTranslatef(1.8f, 4.5f, 1.5f);
            Renderer3D::drawSphere(2.0f, 6, 6, Color4(0.55f, 0.55f, 0.58f));
            glPopMatrix();
            glPopMatrix();
        };

        if (isTwoGates) {
            drawTimberGate(-165.0f);
            drawTimberGate(165.0f);
            drawArtilleryStatic(-165.0f);
            drawArtilleryStatic(165.0f);

            glPushMatrix();
            glTranslatef(6, 42, 0);
            Renderer3D::drawBox(38, 86, 52, colStoneDark());
            glTranslatef(19.2f, 16.0f, 0);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawBox(1.2f, 20.0f, 20.0f, colGold());
            Renderer3D::drawDome(7.0f, 6, 8, Color4(0.85f, 0.15f, 0.15f));
            Renderer3D::resetMaterial();
            glPopMatrix();
        } else {
            drawTimberGate(0.0f);
            drawArtilleryStatic(0.0f);
        }
    }

    // --- 1B. WU CLAN VILLAGE TIMBER GATEHOUSE & TILED WALL (ACTS 6 & 7) ---
    static void drawWuVillageWallStatic(bool isTwoGates) {
        float wallWidth = isTwoGates ? 1170.0f : 960.0f;
        float halfWidth = wallWidth * 0.5f;
        float shadowWidth = isTwoGates ? 1210.0f : 1000.0f;
        Renderer3D::drawContactShadow(0, 0, 42.0f, shadowWidth, 0.52f);

        Color4 colWuPlaster(0.86f, 0.82f, 0.74f);
        Color4 colWuTimber(0.36f, 0.19f, 0.10f);
        Color4 colWuCrimson(0.68f, 0.14f, 0.14f);
        Color4 colWuSlate(0.16f, 0.19f, 0.24f);
        Color4 colWuGold(0.92f, 0.74f, 0.22f);

        auto drawSeg = [&](float cx, float cy, float bx, float by, Color4 col) {
            if (!isTwoGates) {
                float segLen = halfWidth - 55.0f;
                for (float side : { -1.0f, 1.0f }) {
                    glPushMatrix();
                    glTranslatef(cx, cy, side * (55.0f + segLen * 0.5f));
                    Renderer3D::drawBox(bx, by, segLen, col);
                    glPopMatrix();
                }
            } else {
                float spans[3][2] = { { -halfWidth, -220.0f }, { -110.0f, 110.0f }, { 220.0f, halfWidth } };
                for (int s = 0; s < 3; s++) {
                    glPushMatrix();
                    glTranslatef(cx, cy, (spans[s][0] + spans[s][1]) * 0.5f);
                    Renderer3D::drawBox(bx, by, spans[s][1] - spans[s][0], col);
                    glPopMatrix();
                }
            }
        };

        // Stone base plinth + white-plaster village perimeter wall + dark slate tiled coping
        drawSeg(0.0f, 5.0f, 38.0f, 10.0f, colStoneDark());
        drawSeg(0.0f, 20.0f, 26.0f, 22.0f, colWuPlaster);
        drawSeg(0.0f, 33.5f, 32.0f, 5.0f, colWuSlate);
        drawSeg(0.0f, 37.5f, 20.0f, 3.5f, colWuSlate);

        // Timber beams & crimson lacquer pillars along wall
        for (int bz = (int)(-halfWidth + 24); bz <= (int)(halfWidth - 24); bz += 48) {
            if (isTwoGates) {
                if (std::abs(bz - (-165)) < 60 || std::abs(bz - 165) < 60) continue;
            } else {
                if (std::abs(bz) < 60) continue;
            }
            glPushMatrix();
            glTranslatef(13.5f, 18.0f, (float)bz);
            Renderer3D::drawBox(3.5f, 26.0f, 3.5f, colWuTimber);
            glPopMatrix();
        }

        // Pagoda Gatehouses at every Gate opening
        auto drawPagodaGate = [&](float gz) {
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(0.0f, 22.0f, gz + side * 52.0f);
                Renderer3D::drawBox(34.0f, 44.0f, 16.0f, colWuTimber);
                glTranslatef(18.0f, 0.0f, 0.0f);
                Renderer3D::drawCylinder(3.2f, 3.6f, 44.0f, 8, colWuCrimson);
                glPopMatrix();
            }
            // Upper Gate Pavilion & Two-Tier Upturned Pagoda Roofs
            glPushMatrix();
            glTranslatef(0.0f, 54.0f, gz);
            Renderer3D::drawBox(42.0f, 22.0f, 124.0f, colWuCrimson);
            Renderer3D::drawBox(44.0f, 6.0f, 126.0f, colWuTimber);
            // Lower Eave Tier
            glTranslatef(0.0f, 14.0f, 0.0f);
            Renderer3D::drawBox(66.0f, 5.5f, 154.0f, colWuSlate);
            // Upper Pavilion Story
            glTranslatef(0.0f, 15.0f, 0.0f);
            Renderer3D::drawBox(32.0f, 18.0f, 86.0f, colWuPlaster);
            // Top Pagoda Ridge Roof + Golden Finials
            glTranslatef(0.0f, 13.0f, 0.0f);
            Renderer3D::drawBox(52.0f, 6.0f, 112.0f, colWuSlate);
            glTranslatef(0.0f, 5.5f, 0.0f);
            Renderer3D::drawBox(16.0f, 5.5f, 94.0f, colWuGold);
            for (float fz : { -46.0f, 46.0f }) {
                glPushMatrix();
                glTranslatef(0.0f, 5.0f, fz);
                Renderer3D::drawCone(3.5f, 8.0f, 6, colWuGold);
                glPopMatrix();
            }
            glPopMatrix();

            // Open Crimson Timber Archway Doors
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(12.0f, 18.0f, gz + side * 42.0f);
                glRotatef(side * -72.0f, 0, 1, 0);
                glTranslatef(0.0f, 0.0f, -side * 16.0f);
                Renderer3D::drawBox(3.5f, 34.0f, 32.0f, colWuCrimson);
                Renderer3D::drawBox(4.0f, 4.0f, 33.0f, colWuGold);
                glPopMatrix();
            }
        };

        if (isTwoGates) {
            drawPagodaGate(-165.0f);
            drawPagodaGate(165.0f);
        } else {
            drawPagodaGate(0.0f);
        }

        // Flanking Village Watch Pavilions
        float towerZ[4] = { -halfWidth + 80.0f, -halfWidth * 0.45f, halfWidth * 0.45f, halfWidth - 80.0f };
        for (float tz : towerZ) {
            glPushMatrix();
            glTranslatef(2.0f, 48.0f, tz);
            Renderer3D::drawBox(30.0f, 22.0f, 30.0f, colWuCrimson);
            glTranslatef(0.0f, 14.0f, 0.0f);
            Renderer3D::drawCone(26.0f, 14.0f, 4, colWuSlate);
            glTranslatef(0.0f, 9.0f, 0.0f);
            Renderer3D::drawCone(3.5f, 7.0f, 6, colWuGold);
            glPopMatrix();
        }
    }

    static void drawWuVillageWallDynamic(float animTime, bool isTwoGates) {
        auto drawLanternRow = [&](float gz) {
            for (int i = -2; i <= 2; i++) {
                float lz = gz + (float)i * 22.0f;
                float sway = std::sin(animTime * 2.8f + lz * 0.12f) * 0.9f;
                glPushMatrix();
                glTranslatef(27.5f, 58.5f, lz + sway);
                Renderer3D::setEmissive(Color4(1.0f, 0.36f, 0.14f), 0.72f);
                Renderer3D::drawSphere(2.4f, 6, 6, Color4(0.96f, 0.24f, 0.14f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        };
        if (isTwoGates) {
            drawLanternRow(-165.0f);
            drawLanternRow(165.0f);
        } else {
            drawLanternRow(0.0f);
        }
    }

    static void drawCastleWall(float animTime, bool isLoaderActive = false, bool isCarryingBarrel = false, float loaderTimer = 0.0f, bool isTwoGates = false, bool isWuVillage = false) {
        if (Renderer3D::s_viewCullActive && (Renderer3D::s_viewCamX - Renderer3D::s_viewHalfX > CASTLE_WALL_X + 75.0f)) {
            return;
        }
        glPushMatrix();
        glTranslatef(CASTLE_WALL_X, 0, 0);

        static GLuint s_wallList[4] = { 0, 0, 0, 0 };
        static int s_wallSkin[4] = { -999, -999, -999, -999 };
        int idx = (isTwoGates ? 1 : 0) + (isWuVillage ? 2 : 0);
        int wallSkin = getEquippedWallSkinId();
        if (s_wallList[idx] == 0) {
            s_wallList[idx] = glGenLists(1);
        }
        if (s_wallList[idx] != 0) {
            if (s_wallSkin[idx] != wallSkin) {
                glNewList(s_wallList[idx], GL_COMPILE);
                if (isWuVillage) drawWuVillageWallStatic(isTwoGates);
                else             drawCastleWallStatic(isTwoGates);
                glEndList();
                s_wallSkin[idx] = wallSkin;
            }
            glCallList(s_wallList[idx]);
        } else {
            if (isWuVillage) drawWuVillageWallStatic(isTwoGates);
            else             drawCastleWallStatic(isTwoGates);
        }

        if (isWuVillage) {
            drawWuVillageWallDynamic(animTime, isTwoGates);
            glPopMatrix();
            return;
        }

        // Dynamic Animated Torch Sconces along Exterior Buttresses
        float halfWidth = (isTwoGates ? 1170.0f : 960.0f) * 0.5f;
        for (int bz = (int)(-halfWidth + 24); bz <= (int)(halfWidth - 24); bz += 48) {
            if (isTwoGates) {
                if (std::abs(bz - (-165)) < 54 || std::abs(bz - 165) < 54 || std::abs(bz) < 34) continue;
            } else {
                if (std::abs(bz) < 54) continue;
            }
            if (!Renderer3D::isPointInViewXZ(CASTLE_WALL_X + 24.0f, (float)bz, 24.0f)) continue;
            float flicker = 1.0f + 0.16f * std::sin(animTime * 11.0f + (float)bz * 0.2f);
            glPushMatrix();
            glTranslatef(24.1f, 42.2f, (float)bz);
            Renderer3D::drawDome(1.6f * flicker, 4, 6, Color4(1.0f, 0.56f, 0.12f));
            glPopMatrix();
        }

        // Dynamic Watchtower Pennants & Brazier Fires
        auto drawWatchtowerDyn = [&](float tz, int tIdx) {
            if (!Renderer3D::isPointInViewXZ(CASTLE_WALL_X + 12.0f, tz, 42.0f)) return;
            glPushMatrix();
            glTranslatef(4, 134, tz);
            Renderer3D::setGoldMaterial();
            float flagWave = std::sin(animTime * 5.2f + (float)tIdx * 1.4f) * 14.0f;
            glRotatef(flagWave, 0, 1, 0);
            glTranslatef(5.5f, 0, 0);
            Renderer3D::drawBox(11.0f, 4.5f, 0.4f, colBannerRed());
            Renderer3D::resetMaterial();
            glPopMatrix();

            glPushMatrix();
            glTranslatef(27, 51.8f, tz);
            float firePulse = 1.0f + 0.25f * std::sin(animTime * 14.0f + (float)tIdx * 2.5f);
            Renderer3D::drawDome(3.8f * firePulse, 5, 8, Color4(1.0f, 0.48f, 0.06f));
            glTranslatef(0, 2.2f, 0);
            Renderer3D::drawDome(2.1f * firePulse, 4, 6, Color4(1.0f, 0.88f, 0.25f));
            glPopMatrix();
        };

        if (isTwoGates) {
            float towerZ[6] = { -585.0f, -420.0f, -270.0f, 270.0f, 420.0f, 585.0f };
            for (int t = 0; t < 6; t++) drawWatchtowerDyn(towerZ[t], t);
        } else {
            float towerZ[6] = { -480.0f, -320.0f, -160.0f, 160.0f, 320.0f, 480.0f };
            for (int t = 0; t < 6; t++) drawWatchtowerDyn(towerZ[t], t);
        }

        // Dynamic Siege Loader Crew Soldier
        auto drawArtilleryLoader = [&](float cz) {
            if (!Renderer3D::isPointInViewXZ(CASTLE_WALL_X + 13.5f, cz - 7.5f, 36.0f)) return;
            glPushMatrix();
            float loaderZ = cz + (isLoaderActive ? (-12.0f + std::abs(std::sin(loaderTimer * 3.5f)) * 8.5f) : -7.5f);
            float loaderLean = isLoaderActive ? 18.0f : 0.0f;
            glTranslatef(13.5f, 56.5f, loaderZ);
            glRotatef(isLoaderActive ? -75.0f : -90.0f, 0, 1, 0);
            glRotatef(loaderLean, 1, 0, 0);

            for (int fb = -1; fb <= 1; fb += 2) {
                glPushMatrix();
                glTranslatef((float)fb * 1.0f, 1.2f, 0);
                Renderer3D::drawBox(1.2f, 2.4f, 1.8f, Color4(0.18f, 0.14f, 0.10f));
                glPopMatrix();
            }
            glPushMatrix();
            glTranslatef(0, 4.5f, 0);
            Renderer3D::drawBox(3.4f, 4.5f, 2.0f, colSteel());
            glPopMatrix();
            glPushMatrix();
            glTranslatef(0, 9.2f, 0);
            Renderer3D::drawBox(4.2f, 5.5f, 2.8f, colKnightCloth());
            Renderer3D::drawBox(3.8f, 4.8f, 3.0f, colSteel());
            glPopMatrix();
            glPushMatrix();
            glTranslatef(0, 13.5f, 0);
            Renderer3D::drawHumanFace(1.35f, colSkin(), Color4(0.25f, 0.20f, 0.15f), 0.22f);
            glTranslatef(0, 1.2f, 0);
            Renderer3D::setMetalMaterial();
            Renderer3D::drawDome(1.8f, 6, 8, colSteel());
            Renderer3D::drawCylinder(2.4f, 2.4f, 0.5f, 8, colIron());
            Renderer3D::resetMaterial();
            glPopMatrix();

            if (isLoaderActive) {
                for (int a = -1; a <= 1; a += 2) {
                    glPushMatrix();
                    glTranslatef((float)a * 2.2f, 9.5f, 1.8f);
                    glRotatef(-45.0f, 1, 0, 0);
                    Renderer3D::drawTaperedLimb(0.8f, 0.6f, 4.0f, 6, colSteel());
                    glPopMatrix();
                }
                glPushMatrix();
                glTranslatef(0, 8.8f, 4.2f);
                if (isCarryingBarrel) {
                    Renderer3D::drawCylinder(2.2f, 2.4f, 4.8f, 8, Color4(0.48f, 0.30f, 0.16f));
                    glTranslatef(0, 2.8f, 0);
                    Renderer3D::drawBox(0.8f, 0.8f, 0.8f, Color4(1.0f, 0.7f, 0.1f));
                } else {
                    Renderer3D::drawSphere(2.3f, 8, 8, Color4(0.58f, 0.58f, 0.62f));
                }
                glPopMatrix();
            } else {
                glPushMatrix();
                glTranslatef(2.2f, 8.5f, 0.5f);
                Renderer3D::drawCylinder(0.35f, 0.35f, 14.0f, 6, colWood());
                glTranslatef(0, 7.2f, 0);
                Renderer3D::drawCylinder(0.8f, 0.8f, 2.0f, 6, colIron());
                glPopMatrix();
            }
            glPopMatrix();
        };

        auto drawBannerAt = [&](float bz) {
            if (!Renderer3D::isPointInViewXZ(CASTLE_WALL_X + 20.0f, bz, 30.0f)) return;
            float wave1 = std::sin(animTime * 4.2f + bz * 0.1f) * 10.0f;
            float wave2 = std::sin(animTime * 4.2f + bz * 0.1f - 0.9f) * 14.0f;
            glPushMatrix();
            glTranslatef(19.5f, 38.0f, bz);
            Renderer3D::drawCylinder(0.75f, 0.75f, 36.0f, 6, colDarkWood());
            glPushMatrix();
            glTranslatef(0, 19.0f, 0);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawCone(1.6f, 3.6f, 4, colGold());
            Renderer3D::resetMaterial();
            glPopMatrix();

            glRotatef(wave1, 0, 1, 0);
            glPushMatrix();
            glTranslatef(5.2f, 8.0f, 0);
            Renderer3D::drawBox(10.5f, 14.0f, 0.6f, colBannerRed());
            Renderer3D::drawBox(10.8f, 1.8f, 0.8f, colGold());
            glTranslatef(0.0f, -12.0f, 0.0f);
            glRotatef(wave2, 0, 0, 1);
            Renderer3D::drawBox(9.2f, 11.0f, 0.55f, colBannerRed());
            glTranslatef(0, -5.0f, 0);
            Renderer3D::drawBox(9.2f, 1.6f, 0.75f, colGold());
            glPopMatrix();
            glPopMatrix();
        };

        if (isTwoGates) {
            drawArtilleryLoader(-165.0f);
            drawArtilleryLoader(165.0f);
            drawBannerAt(-235.0f);
            drawBannerAt(-105.0f);
            drawBannerAt(-45.0f);
            drawBannerAt(45.0f);
            drawBannerAt(105.0f);
            drawBannerAt(235.0f);
        } else {
            drawArtilleryLoader(0.0f);
            drawBannerAt(-85.0f);
            drawBannerAt(85.0f);
        }

        glPopMatrix();
    }

    // --- 1B. ARTICULATED ROYAL RAMPART ARCHERS WITH PAVISE SHIELDS & ANIMATED LONGBOWS ---
    static void drawRampartArchers(int wallArcherLevel, float animTime, bool isBreakthrough = false, bool isTwoGates = false) {
        if (Renderer3D::s_viewCullActive && (Renderer3D::s_viewCamX - Renderer3D::s_viewHalfX > CASTLE_WALL_X + 48.0f)) {
            return;
        }
        int weaponTier = (wallArcherLevel >= 16) ? 3 : ((wallArcherLevel >= 10) ? 2 : ((wallArcherLevel >= 5) ? 1 : 0));
        float fireRateScale = (weaponTier == 3) ? 0.33f : ((weaponTier == 2) ? 3.80f : ((weaponTier == 1) ? 1.15f : 0.72f));

        int maxI = isTwoGates ? 384 : 336;
        for (int i = -maxI; i <= maxI; i += 24) {
            float az = (float)i;
            if (!Renderer3D::isPointInViewXZ(CASTLE_WALL_X + 10.5f, az, 32.0f)) continue;
            if (isTwoGates) {
                if (std::abs(az) < 24.0f ||
                    std::abs(az - (-165.0f)) < 24.0f || std::abs(az - 165.0f) < 24.0f ||
                    std::abs(az - (-270.0f)) < 18.0f || std::abs(az - 270.0f) < 18.0f) {
                    continue;
                }
            } else {
                if (std::abs(az) < 24.0f ||
                    std::abs(az - (-320.0f)) < 18.0f || std::abs(az - (-160.0f)) < 18.0f ||
                    std::abs(az - 160.0f) < 18.0f || std::abs(az - 320.0f) < 18.0f) {
                    continue;
                }
            }

            // Phased Weapon Cycle: Longbow -> Crossbow -> Rapid Arcane AR -> Heavy Arcane SR (3s)
            float phase = std::fmod(animTime * fireRateScale + (float)(std::abs(i)) * 0.037f, 1.0f);
            float drawAmount = 0.0f;
            float bowAimPitch = 0.0f;
            if (phase < 0.20f) {
                float u = phase / 0.20f;
                drawAmount = u * 0.3f;
                bowAimPitch = -14.0f * (1.0f - u);
            } else if (phase < 0.65f) {
                float u = (phase - 0.20f) / 0.45f;
                drawAmount = 0.3f + 0.7f * std::sin(u * 1.5708f);
                bowAimPitch = 8.0f * u;
            } else if (phase < 0.76f) {
                float u = (phase - 0.65f) / 0.11f;
                drawAmount = 1.0f - u;
                bowAimPitch = 8.0f + 6.0f * (1.0f - u);
            } else {
                drawAmount = 0.0f;
                bowAimPitch = -14.0f * ((phase - 0.76f) / 0.24f);
            }
            bool muzzleFlash = (weaponTier == 2 && phase >= 0.45f && phase <= 0.85f)
                            || (weaponTier == 3 && phase >= 0.65f && phase <= 0.82f);

            glPushMatrix();
            glTranslatef(CASTLE_WALL_X + 10.5f, 55.6f, az);

            // A. Braced Oak / Runic Pavise Shield at Crenel Edge protecting Garrison
            glPushMatrix();
            glTranslatef(4.5f, 3.8f, 0.0f);
            glRotatef(-10.0f, 0, 0, 1);
            Color4 pavCol = (weaponTier == 3) ? Color4(0.32f, 0.12f, 0.36f)
                          : (weaponTier == 2 ? Color4(0.18f, 0.16f, 0.44f)
                          : (weaponTier == 1 ? Color4(0.14f, 0.26f, 0.36f)
                                             : (isBreakthrough ? Color4(0.16f, 0.30f, 0.56f) : colDarkWood())));
            Color4 pavTrim = (weaponTier == 3) ? Color4(0.88f, 0.42f, 1.0f)
                           : (weaponTier == 2 ? Color4(0.35f, 0.92f, 1.0f)
                           : ((isBreakthrough || weaponTier == 1) ? colGold() : colIron()));
            Renderer3D::drawBox(1.1f, 9.2f, 6.2f, pavCol);
            Renderer3D::setMetalMaterial();
            Renderer3D::drawBox(1.25f, 9.4f, 0.8f, pavTrim);
            Renderer3D::drawBox(1.25f, 1.0f, 6.4f, pavTrim);
            Renderer3D::resetMaterial();
            glPopMatrix();

            // Garrison Stance angled slightly toward enemy field
            glRotatef(weaponTier >= 2 ? 8.0f : 18.0f, 0, 1, 0);

            Color4 tunicCol = (weaponTier == 3) ? Color4(0.44f, 0.12f, 0.28f)
                            : (weaponTier == 2 ? Color4(0.24f, 0.18f, 0.52f)
                            : (weaponTier == 1 ? Color4(0.15f, 0.32f, 0.44f)
                                               : (isBreakthrough ? Color4(0.14f, 0.34f, 0.66f) : Color4(0.15f, 0.38f, 0.22f))));
            Color4 cloakCol = (weaponTier == 3) ? Color4(0.18f, 0.08f, 0.28f)
                            : (weaponTier == 2 ? Color4(0.42f, 0.14f, 0.62f)
                            : (weaponTier == 1 ? Color4(0.14f, 0.22f, 0.34f)
                                               : (isBreakthrough ? Color4(0.78f, 0.18f, 0.20f) : Color4(0.11f, 0.26f, 0.15f))));
            Color4 leatherCol = colDarkLeather();
            Color4 trimCol = (weaponTier == 3) ? Color4(1.00f, 0.72f, 0.25f)
                           : (weaponTier == 2 ? Color4(0.40f, 0.95f, 1.0f)
                           : ((isBreakthrough || weaponTier >= 1) ? colGold() : Color4(0.76f, 0.62f, 0.28f)));

            // 1. Braced Articulated Legs
            drawJointedLeg(-0.8f, 6.4f, -1.35f,  16.0f, -18.0f, 2.0f, 3.4f, 3.2f, 1.05f, 0.88f, 0.78f, leatherCol, Color4(0.24f, 0.20f, 0.15f), colDarkWood(), false, isBreakthrough || weaponTier >= 1);
            drawJointedLeg( 0.8f, 6.4f,  1.35f, -16.0f, -10.0f, 16.0f, 3.4f, 3.2f, 1.05f, 0.88f, 0.78f, leatherCol, Color4(0.24f, 0.20f, 0.15f), colDarkWood(), false, isBreakthrough || weaponTier >= 1);

            // 2. Torso with Tapered Surcoat, Plate/Leather Jerkin & Strap
            float twistAngle = (weaponTier >= 2) ? (-10.0f) : (-18.0f - drawAmount * 14.0f);
            glPushMatrix();
            glTranslatef(0.0f, 6.4f, 0.0f);
            glRotatef(twistAngle, 0, 1, 0);

            glPushMatrix();
            glTranslatef(0.0f, 1.0f, 0.0f);
            Renderer3D::drawCylinder(2.6f, 2.0f, 3.2f, 8, tunicCol);
            glPopMatrix();

            glPushMatrix();
            glTranslatef(0.0f, 4.0f, 0.0f);
            Renderer3D::drawCylinder(2.0f, 2.4f, 5.2f, 8, tunicCol);
            Renderer3D::drawBox(3.4f, 4.4f, 3.2f, weaponTier >= 1 ? colSteel() : leatherCol);
            glRotatef(26.0f, 1, 0, 0);
            Renderer3D::drawBox(3.6f, 5.0f, 0.65f, trimCol);
            glPopMatrix();

            glPushMatrix();
            glTranslatef(0.0f, 2.2f, 0.0f);
            Renderer3D::drawBox(3.9f, 0.9f, 3.9f, colDarkWood());
            glTranslatef(2.0f, 0.0f, 0.0f);
            Renderer3D::drawBox(0.4f, 1.1f, 1.2f, trimCol);
            glPopMatrix();

            // Wind-fluttering Cape
            float capeFlutter = std::sin(animTime * 4.5f + (float)i * 0.4f) * 6.0f;
            glPushMatrix();
            glTranslatef(-1.7f, 6.2f, 0.0f);
            glRotatef(18.0f + capeFlutter, 0, 0, 1);
            glTranslatef(0.0f, -3.5f, 0.0f);
            Renderer3D::drawBox(0.45f, 7.2f, 3.4f, cloakCol);
            glPopMatrix();

            // Quiver or Arcane Mana Capacitor Pack on Back
            glPushMatrix();
            glTranslatef(-1.9f, 4.4f, -0.8f);
            if (weaponTier >= 2) {
                Color4 coreCol = (weaponTier == 3) ? Color4(0.88f, 0.36f, 1.0f) : Color4(0.30f, 0.92f, 1.0f);
                Renderer3D::setMetalMaterial();
                Renderer3D::drawBox(1.8f, 5.4f, 2.4f, colGold());
                Renderer3D::setEmissive(coreCol, 0.78f);
                Renderer3D::drawCylinder(0.58f, 0.58f, 4.4f, 8, coreCol);
                Renderer3D::clearEmissive();
                Renderer3D::resetMaterial();
            } else {
                glRotatef(24.0f, 0, 0, 1);
                Renderer3D::drawCylinder(1.05f, 0.85f, 6.8f, 8, colDarkLeather());
                for (int f = -1; f <= 1; f++) {
                    glPushMatrix();
                    glTranslatef(0.0f, 4.0f, (float)f * 0.38f);
                    Renderer3D::drawBox(0.35f, 1.5f, 0.35f, weaponTier == 1 ? Color4(0.45f, 0.96f, 0.65f) : (isBreakthrough ? colGold() : Color4(0.95f, 0.94f, 0.88f)));
                    glPopMatrix();
                }
            }
            glPopMatrix();

            // 3. Head: Expressive Face + Tier-Upgraded Helm/Hood & Plume
            glPushMatrix();
            glTranslatef(0.0f, 7.8f, 0.0f);
            glRotatef(-twistAngle * 0.7f, 0, 1, 0);
            Renderer3D::drawHumanFace(1.12f, colSkin(), weaponTier == 3 ? Color4(0.92f, 0.40f, 1.0f) : (weaponTier == 2 ? Color4(0.35f, 0.92f, 1.0f) : Color4(0.18f, 0.35f, 0.62f)), 0.0f);
            glPushMatrix();
            glTranslatef(-0.3f, 1.15f, 0.0f);
            Renderer3D::drawDome(1.85f, 6, 8, weaponTier >= 1 ? colSteel() : tunicCol);
            if (isBreakthrough || weaponTier >= 1) {
                Renderer3D::setMetalMaterial();
                Renderer3D::drawCylinder(2.15f, 2.15f, 0.45f, 10, weaponTier >= 2 ? colGold() : colSteel());
                Renderer3D::resetMaterial();
            }
            glTranslatef(-0.6f, 1.2f, 0.7f);
            glRotatef(-35.0f, 0, 0, 1);
            Renderer3D::drawBox(0.3f, 2.8f, 0.4f, weaponTier == 3 ? Color4(0.92f, 0.35f, 1.0f) : (weaponTier == 2 ? Color4(0.35f, 0.95f, 1.0f) : (weaponTier == 1 ? colGold() : Color4(0.92f, 0.25f, 0.20f))));
            glPopMatrix();
            glPopMatrix();

            // 4. Left Weapon Arm: Longbow -> Heavy Crossbow -> Arcane Magic AR -> Arcane Magic SR!
            float bowPitch = (weaponTier == 3) ? (88.0f + (muzzleFlash ? -10.0f : 0.0f))
                           : (weaponTier == 2 ? (88.0f + (muzzleFlash ? -5.0f : 0.0f)) : (84.0f + bowAimPitch));
            withArticulatedArm(
                0.2f, 6.2f, -2.0f, bowPitch, -6.0f, 24.0f,
                2.5f, 14.0f, 2.4f, 0.72f, 0.58f, 0.50f,
                tunicCol, leatherCol, colSkin(),
                true, (isBreakthrough || weaponTier >= 1) ? colSteel() : leatherCol, trimCol,
                [&]() {
                    if (weaponTier == 3) {
                        // TIER IV: Arcane Magic SR (Heavy Long-Barrel Sniper Rifle + Telescopic Crystal Scope)
                        glRotatef(-bowPitch + 3.0f, 0, 0, 1);
                        glTranslatef(3.2f, 0.4f, 0.0f);
                        Renderer3D::drawBox(8.6f, 1.35f, 1.15f, Color4(0.20f, 0.12f, 0.28f)); // Heavy receiver
                        // Telescopic Magic Scope atop receiver
                        Renderer3D::setGoldMaterial();
                        glPushMatrix();
                        glTranslatef(0.4f, 1.25f, 0.0f);
                        glRotatef(-90.0f, 0, 0, 1);
                        Renderer3D::drawCylinder(0.42f, 0.38f, 4.8f, 8, colGold());
                        Renderer3D::setEmissive(Color4(0.90f, 0.35f, 1.0f), 0.85f);
                        Renderer3D::drawOctahedron(0.55f, Color4(0.95f, 0.45f, 1.0f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                        // Mana drum magazine below receiver
                        glPushMatrix();
                        glTranslatef(0.8f, -1.2f, 0.0f);
                        Renderer3D::drawBox(1.5f, 1.8f, 1.2f, Color4(0.75f, 0.30f, 1.0f));
                        glPopMatrix();
                        // Extra-long heavy runic Sniper barrel + glowing crystal tip
                        glTranslatef(4.5f, 0.4f, 0.0f);
                        glRotatef(-90.0f, 0, 0, 1);
                        Renderer3D::drawCylinder(0.55f, 0.42f, 14.2f, 8, colSteel());
                        Renderer3D::drawTorus(0.72f, 0.16f, 6, 12, colGold());
                        glTranslatef(0.0f, 7.6f, 0.0f);
                        Renderer3D::setEmissive(Color4(0.88f, 0.35f, 1.0f), muzzleFlash ? 1.35f : 0.85f);
                        Renderer3D::drawOctahedron(muzzleFlash ? 1.85f : 1.05f, Color4(0.92f, 0.42f, 1.0f));
                        Renderer3D::clearEmissive();
                        Renderer3D::resetMaterial();
                    } else if (weaponTier == 2) {
                        // TIER III: Arcane Magic AR (Automatic Assault Rifle w/ Curved Mana Mag & Rapid Flash)
                        glRotatef(-bowPitch + 4.0f, 0, 0, 1);
                        glTranslatef(2.6f, 0.4f, 0.0f);
                        Renderer3D::drawBox(7.0f, 1.20f, 0.95f, colDarkWood());
                        // Angled glowing Cyan Mana AR Magazine
                        glPushMatrix();
                        glTranslatef(1.2f, -1.35f, 0.0f);
                        glRotatef(18.0f, 0, 0, 1);
                        Renderer3D::setEmissive(Color4(0.30f, 0.95f, 1.0f), 0.70f);
                        Renderer3D::drawBox(1.1f, 2.2f, 0.72f, Color4(0.32f, 0.94f, 1.0f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                        Renderer3D::setGoldMaterial();
                        glTranslatef(3.2f, 0.55f, 0.0f);
                        glRotatef(-90.0f, 0, 0, 1);
                        Renderer3D::drawCylinder(0.44f, 0.34f, 8.8f, 8, colSteel());
                        Renderer3D::drawTorus(0.56f, 0.14f, 6, 12, colGold());
                        glTranslatef(0.0f, 4.8f, 0.0f);
                        Renderer3D::setEmissive(Color4(0.30f, 0.95f, 1.0f), muzzleFlash ? 1.25f : 0.70f);
                        Renderer3D::drawOctahedron(muzzleFlash ? 1.35f : 0.78f, Color4(0.35f, 0.96f, 1.0f));
                        Renderer3D::clearEmissive();
                        Renderer3D::resetMaterial();
                    } else if (weaponTier == 1) {
                        glRotatef(-bowPitch + bowAimPitch * 0.5f, 0, 0, 1);
                        drawStyledBow(animTime, drawAmount, nullptr, true, 1.08f);
                    } else {
                        glRotatef(-bowPitch + bowAimPitch * 0.5f, 0, 0, 1);
                        drawStyledBow(animTime, drawAmount, nullptr, false, 1.0f);
                    }
                }
            );

            // 5. Right Draw / Steady Arm
            float drawArmPitch = (weaponTier >= 2) ? 84.0f : (78.0f + drawAmount * 36.0f);
            float drawElbow = (weaponTier >= 2) ? 45.0f : (25.0f + drawAmount * 68.0f);
            withArticulatedArm(
                -0.2f, 6.2f, 2.0f, drawArmPitch, 14.0f, -18.0f,
                2.5f, drawElbow, 2.4f, 0.72f, 0.58f, 0.50f,
                tunicCol, leatherCol, colSkin(),
                true, (isBreakthrough || weaponTier >= 1) ? colSteel() : leatherCol, trimCol,
                [&]() {}
            );

            glPopMatrix(); // End Twisted Torso
            glPopMatrix(); // End Garrison Defender
        }
    }

    static void drawGoldGearWheel(float radius, float thickness, float spinDeg, Color4 metalCol, Color4 hubCol) {
        glPushMatrix();
        glRotatef(spinDeg, 0.0f, 0.0f, 1.0f);
        Renderer3D::setGoldMaterial(80.0f);
        Renderer3D::drawTorus(radius, thickness * 0.45f, 8, 16, metalCol);
        glPushMatrix();
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        Renderer3D::drawCylinder(radius * 0.28f, radius * 0.28f, thickness * 1.4f, 10, hubCol);
        glPopMatrix();
        for (int sp = 0; sp < 4; sp++) {
            glPushMatrix();
            glRotatef((float)sp * 45.0f, 0.0f, 0.0f, 1.0f);
            Renderer3D::drawBox(radius * 1.92f, thickness * 0.42f, thickness * 0.55f, hubCol);
            glPopMatrix();
        }
        for (int t = 0; t < 12; t++) {
            glPushMatrix();
            glRotatef((float)t * 30.0f, 0.0f, 0.0f, 1.0f);
            glTranslatef(radius + thickness * 0.55f, 0.0f, 0.0f);
            Renderer3D::drawBox(thickness * 0.85f, thickness * 0.75f, thickness * 0.90f, metalCol);
            glPopMatrix();
        }
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    // Dedicated East-Bank Gold Hopper & Rotating Gear-Lift Conveyor into Castle Vault (zero bridge traffic!)
    static void drawCastleGoldGearLift(float animTime, bool isTwoGates = false) {
        const float hopZ[2] = {
            isTwoGates ? -48.0f : -115.0f,
            isTwoGates ?  48.0f :  115.0f
        };
        const float dropX = -152.0f;           // East bank ore dropoff hopper (MOAT_EAST_X + 18)
        const float wallIntakeX = CASTLE_WALL_X + 10.0f; // -330.0f atop wall crown
        const float spanX = dropX - wallIntakeX;         // 178u across widened 110u river
        const float dropY = 7.0f;
        const float intakeY = 48.0f;
        const float riseY = intakeY - dropY;
        const float midX = (dropX + wallIntakeX) * 0.5f;
        const float midY = (dropY + intakeY) * 0.5f;
        const float railLen = std::sqrt(spanX * spanX + riseY * riseY);
        const float slopeDeg = std::atan2(riseY, spanX) * 180.0f / 3.14159f; // ~13 deg climb East->West

        for (int lane = 0; lane < 2; lane++) {
            float lz = hopZ[lane];
            float spin = animTime * 75.0f * (lane == 0 ? 1.0f : -1.0f);

            // 1. East-Bank Reception Stone Hopper & Ore Bin
            glPushMatrix();
            glTranslatef(dropX, 0.0f, lz);
            Renderer3D::drawBox(24.0f, 4.0f, 24.0f, colStoneDark());
            Renderer3D::drawBox(20.0f, 2.5f, 20.0f, colStone());
            Renderer3D::setGoldMaterial();
            for (float sz : { -8.5f, 8.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, 5.5f, sz);
                Renderer3D::drawBox(16.0f, 5.0f, 1.8f, colDarkWood());
                glPopMatrix();
            }
            Renderer3D::drawBox(12.0f, 3.2f, 14.0f, colBrightGold());
            Renderer3D::resetMaterial();

            // Lower Drive Cogwheel Pair
            for (float sz : { -10.5f, 10.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, dropY, sz);
                drawGoldGearWheel(6.2f, 1.8f, spin, colGold(), colDarkWood());
                glPopMatrix();
            }
            glPopMatrix();

            // 2. Upper Castle Wall Intake Tower & Treasury Chute
            glPushMatrix();
            glTranslatef(wallIntakeX, intakeY, lz);
            Renderer3D::drawBox(14.0f, 12.0f, 20.0f, colStoneDark());
            for (float sz : { -10.5f, 10.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, 0.0f, sz);
                drawGoldGearWheel(7.5f, 2.0f, spin * 0.85f, colBrightGold(), colStoneDark());
                glPopMatrix();
            }
            // Internal Treasury Drop Chute behind wall
            glPushMatrix();
            glTranslatef(-24.0f, -18.0f, 0.0f);
            glRotatef(38.0f, 0.0f, 0.0f, 1.0f);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawBox(38.0f, 3.5f, 12.0f, colGold());
            Renderer3D::resetMaterial();
            glPopMatrix();
            glPopMatrix();

            // 3. Support Pier on West Bank Edge (-292) & Twin Inclined Timber/Brass Gantry Beams
            glPushMatrix();
            glTranslatef(-292.0f, 14.0f, lz);
            Renderer3D::drawBox(8.0f, 28.0f, 14.0f, colStoneDark());
            glPopMatrix();

            glPushMatrix();
            glTranslatef(midX, midY, lz);
            glRotatef(-slopeDeg, 0.0f, 0.0f, 1.0f);
            for (float sz : { -6.5f, 6.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, 0.0f, sz);
                Renderer3D::drawBox(railLen, 2.2f, 1.8f, colDarkWood());
                Renderer3D::setGoldMaterial();
                glTranslatef(0.0f, 1.2f, 0.0f);
                Renderer3D::drawBox(railLen, 0.8f, 1.2f, colGold());
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
            // Central Relay Cogwheel
            for (float sz : { -9.5f, 9.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, -1.5f, sz);
                drawGoldGearWheel(4.8f, 1.4f, spin * 1.3f, colGold(), colIron());
                glPopMatrix();
            }
            // Animated Ascending Gold Ore Buckets Riding Up to Castle Treasury!
            for (int b = 0; b < 5; b++) {
                float u = std::fmod(animTime * 0.24f + (float)b * 0.20f + (lane * 0.1f), 1.0f);
                float bx = railLen * (0.5f - u); // Move East->West (upward incline!)
                glPushMatrix();
                glTranslatef(bx, 2.6f, 0.0f);
                glRotatef(slopeDeg, 0.0f, 0.0f, 1.0f); // Level gold bucket!
                Renderer3D::setMetalMaterial();
                Renderer3D::drawBox(7.2f, 3.6f, 9.2f, colDarkWood());
                Renderer3D::setGoldMaterial();
                Renderer3D::drawBox(6.0f, 2.8f, 8.0f, colBrightGold());
                Renderer3D::drawSphere(2.2f, 5, 6, colBrightGold());
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    // --- 2. AUTHENTIC 3D MEDIEVAL SIEGE BATTLEFIELD & MOAT CAUSEWAY ---
    static int getEquippedWallSkinId() {
        const auto* ws = g_skins.getEquipped(SkinCategory::CastleWall);
        return ws ? ws->id : -1;
    }

    static void drawBattlefield(const StageEnvironmentProfile& env) {
        static GLuint s_stageBfList = 0;
        static int s_lastProfileKey = -99999;
        static int s_lastWallSkin = -999;
        int wallSkin = getEquippedWallSkinId();
        if (s_stageBfList == 0) {
            s_stageBfList = glGenLists(1);
        }
        if (s_stageBfList != 0) {
            if (s_lastProfileKey != env.profileKey || s_lastWallSkin != wallSkin) {
                glNewList(s_stageBfList, GL_COMPILE);
                drawBattlefieldGeometry(env);
                glEndList();
                s_lastProfileKey = env.profileKey;
                s_lastWallSkin = wallSkin;
            }
            glCallList(s_stageBfList);
        } else {
            drawBattlefieldGeometry(env);
        }
    }

    static void drawBattlefield(bool isAct2 = false) {
        StageEnvironmentProfile fallbackEnv = GetStageEnvironmentProfile(isAct2 ? 21 : 1);
        drawBattlefield(fallbackEnv);
    }

    static void drawBattlefieldGeometry(const StageEnvironmentProfile& env) {
        bool isAct2 = env.isDualGate;
        float halfZ = env.fieldHalfZ;
        float fMaxX = env.fieldMaxX;
        float phase = (float)(env.stageNum % 31) * 0.43f;
        float rough = env.terrainRoughness;

        glPushMatrix();
        glTranslatef(40, -1.5f, 0);

        const int cols = isAct2 ? 116 : 100;
        const int rows = isAct2 ? 48 : 40;
        float startX = -1560.0f;
        float endX   = fMaxX + 120.0f;
        float startZ = -(halfZ + 95.0f);
        float endZ   =  (halfZ + 95.0f);
        float stepX  = (endX - startX) / (float)cols;
        float stepZ  = (endZ - startZ) / (float)rows;

        auto getRoadDist = [&](float x, float z) -> float {
            switch (env.layout) {
                case MapLayoutKind::TwinFlankRoads: {
                    float laneZ = isAct2 ? 165.0f : std::min(135.0f, halfZ * 0.34f);
                    return std::min(std::abs(z - (-laneZ)), std::abs(z - laneZ));
                }
                case MapLayoutKind::SinuousWindingRoad: {
                    if (x < -190.0f) return isAct2 ? std::min(std::abs(z + 165.0f), std::abs(z - 165.0f)) : std::abs(z);
                    float ramp = std::clamp((x + 190.0f) / 140.0f, 0.0f, 1.0f);
                    float rc = std::sin((x + 190.0f) * 0.0055f + phase) * env.roadCurvature * ramp;
                    if (isAct2) {
                        return std::min(std::abs(z - (-165.0f + rc * 0.65f)), std::abs(z - (165.0f + rc * 0.65f)));
                    }
                    return std::abs(z - rc);
                }
                case MapLayoutKind::CrossroadsBastion: {
                    float dMain = isAct2 ? std::min(std::abs(z + 165.0f), std::abs(z - 165.0f)) : std::abs(z);
                    float xCross = (fMaxX - 340.0f) * 0.42f;
                    float dCross = (std::abs(z) <= halfZ - 30.0f) ? std::abs(x - xCross) : 9999.0f;
                    return std::min(dMain, dCross);
                }
                case MapLayoutKind::NarrowCanyonPass:
                    return isAct2 ? std::min(std::abs(z + 165.0f), std::abs(z - 165.0f)) : std::abs(z);
                case MapLayoutKind::SplitRiverBasin: {
                    float rc = std::sin((x + 180.0f) * 0.0062f + phase) * (env.roadCurvature * 0.85f);
                    return isAct2 ? std::min(std::abs(z + 165.0f), std::abs(z - 165.0f)) : std::abs(z - rc);
                }
                case MapLayoutKind::RuinedColonnade:
                case MapLayoutKind::FortressTrenchworks:
                case MapLayoutKind::SingleGrandAvenue:
                default:
                    return isAct2 ? std::min(std::abs(z + 165.0f), std::abs(z - 165.0f)) : std::abs(z);
            }
        };

        auto terrainHeight = [&](float x, float z) -> float {
            float y = std::sin(x * 0.018f + phase) * std::cos(z * 0.025f - phase * 0.5f) * (1.4f * rough) - 0.35f;
            if (env.layout == MapLayoutKind::NarrowCanyonPass && x > -160.0f) {
                float edge = std::max(0.0f, std::abs(z) - (halfZ - 24.0f));
                if (edge > 0.0f) y += std::min(22.0f, edge * 0.28f);
            }
            if (env.layout == MapLayoutKind::SplitRiverBasin && x >= 390.0f && x <= 490.0f) {
                float fordDip = std::sin(((x - 390.0f) / 100.0f) * 3.14159f) * 2.2f;
                y -= fordDip;
            }
            return y;
        };

        for (int r = 0; r < rows; r++) {
            float z0 = startZ + r * stepZ;
            float z1 = startZ + (r + 1) * stepZ;
            float zMid = (z0 + z1) * 0.5f;

            glBegin(GL_TRIANGLE_STRIP);
            for (int c = 0; c <= cols; c++) {
                float x = startX + c * stepX;

                float y0 = 0.0f, y1 = 0.0f;
                Color4 vCol0, vCol1;

                if (x < -338.0f) {
                    y0 = -0.4f;
                    y1 = -0.4f;
                    vCol0 = Color4(0.22f, 0.23f, 0.26f, 1.0f);
                    vCol1 = Color4(0.20f, 0.21f, 0.24f, 1.0f);
                } else {
                    y0 = terrainHeight(x, z0);
                    y1 = terrainHeight(x, z1);

                    bool inMoat = (x >= -320.0f && x <= -210.0f);
                    if (inMoat) {
                        float dip = std::sin((x + 320.0f) / 110.0f * 3.14159f) * 4.5f;
                        y0 -= dip;
                        y1 -= dip;
                    }

                    float roadDist = getRoadDist(x, zMid);
                    float roadHalfW = (env.layout == MapLayoutKind::RuinedColonnade) ? 86.0f : (isAct2 ? 68.0f : 78.0f);
                    float blend = std::clamp((roadDist - (roadHalfW - 14.0f)) / 24.0f, 0.0f, 1.0f);

                    float waveTex = 0.025f * std::sin(x * 0.09f + z0 * 0.05f + phase);
                    float wheelRut = (roadDist > 12.0f && roadDist < 26.0f) ? -0.025f : 0.0f;
                    Color4 roadCol0(std::clamp(env.roadColor.r + waveTex + wheelRut, 0.02f, 0.95f),
                                    std::clamp(env.roadColor.g + waveTex * 0.6f + wheelRut, 0.02f, 0.95f),
                                    std::clamp(env.roadColor.b, 0.02f, 0.95f), 1.0f);
                    Color4 roadCol1(std::clamp(env.roadColor.r - waveTex + wheelRut, 0.02f, 0.95f),
                                    std::clamp(env.roadColor.g + wheelRut, 0.02f, 0.95f),
                                    std::clamp(env.roadColor.b * 0.94f, 0.02f, 0.95f), 1.0f);
                    Color4 grassCol0(std::clamp(env.groundPrimary.r + waveTex, 0.02f, 0.95f),
                                     std::clamp(env.groundPrimary.g + 0.03f * std::cos(x * 0.08f + phase), 0.02f, 0.95f),
                                     std::clamp(env.groundPrimary.b, 0.02f, 0.95f), 1.0f);
                    Color4 grassCol1(std::clamp(env.groundSecondary.r - waveTex, 0.02f, 0.95f),
                                     std::clamp(env.groundSecondary.g + 0.03f * std::sin(z1 * 0.08f), 0.02f, 0.95f),
                                     std::clamp(env.groundSecondary.b, 0.02f, 0.95f), 1.0f);

                    vCol0 = Color4(
                        roadCol0.r * (1.0f - blend) + grassCol0.r * blend,
                        roadCol0.g * (1.0f - blend) + grassCol0.g * blend,
                        roadCol0.b * (1.0f - blend) + grassCol0.b * blend, 1.0f);
                    vCol1 = Color4(
                        roadCol1.r * (1.0f - blend) + grassCol1.r * blend,
                        roadCol1.g * (1.0f - blend) + grassCol1.g * blend,
                        roadCol1.b * (1.0f - blend) + grassCol1.b * blend, 1.0f);

                    if (env.layout == MapLayoutKind::NarrowCanyonPass && std::abs(zMid) > halfZ - 20.0f && x > -160.0f) {
                        vCol0 = env.rockColor;
                        vCol1 = Color4(env.rockColor.r * 0.88f, env.rockColor.g * 0.88f, env.rockColor.b * 0.88f, 1.0f);
                    }
                    if (env.layout == MapLayoutKind::SplitRiverBasin && x >= 395.0f && x <= 485.0f) {
                        vCol0 = Color4(env.moatWaterColor.r * 0.72f, env.moatWaterColor.g * 0.78f, env.moatWaterColor.b * 0.85f, 1.0f);
                        vCol1 = vCol0;
                    }
                    if (inMoat) {
                        vCol0 = Color4(env.moatWaterColor.r * 0.72f, env.moatWaterColor.g * 0.72f, env.moatWaterColor.b * 0.72f, 1.0f);
                        vCol1 = Color4(env.moatWaterColor.r * 0.62f, env.moatWaterColor.g * 0.62f, env.moatWaterColor.b * 0.62f, 1.0f);
                    }
                }

                glNormal3f(0.0f, 1.0f, 0.0f);
                glColor4f(vCol0.r, vCol0.g, vCol0.b, 1.0f);
                glVertex3f(x, y0, z0);

                glColor4f(vCol1.r, vCol1.g, vCol1.b, 1.0f);
                glVertex3f(x, y1, z1);
            }
            glEnd();
        }

        // Biome-themed Castle Moat River / Lava / Frozen Channel (local x=-265 -> world -225)
        float moatLenZ = halfZ * 2.0f + 70.0f;
        glPushMatrix();
        glTranslatef(-265.0f, -1.6f, 0.0f);
        if (env.biome == MapBiomeKind::VolcanicAshenWastes) {
            Renderer3D::setEmissive(Color4(0.95f, 0.30f, 0.06f), 0.75f);
        }
        Renderer3D::drawBox(104.0f, 0.4f, moatLenZ, env.moatWaterColor);
        Color4 sheenCol(std::min(1.0f, env.moatWaterColor.r + 0.22f),
                        std::min(1.0f, env.moatWaterColor.g + 0.25f),
                        std::min(1.0f, env.moatWaterColor.b + 0.25f), 0.65f);
        for (float wx : { -28.0f, 0.0f, 28.0f }) {
            glPushMatrix();
            glTranslatef(wx, 0.25f, 0.0f);
            Renderer3D::drawBox(3.5f, 0.12f, moatLenZ - 30.0f, sheenCol);
            glPopMatrix();
        }
        Renderer3D::clearEmissive();
        glPopMatrix();

        // Decorative Shallow River Ford Strip for SplitRiverBasin layout
        if (env.layout == MapLayoutKind::SplitRiverBasin) {
            glPushMatrix();
            glTranslatef(440.0f, -1.2f, 0.0f);
            Renderer3D::drawBox(76.0f, 0.25f, halfZ * 2.0f + 16.0f, Color4(env.moatWaterColor.r, env.moatWaterColor.g, env.moatWaterColor.b, 0.72f));
            for (float sz = -halfZ + 28.0f; sz <= halfZ - 28.0f; sz += 34.0f) {
                glPushMatrix();
                glTranslatef(((int)std::abs(sz) % 68 == 0) ? -12.0f : 12.0f, 0.35f, sz);
                Renderer3D::drawBox(22.0f, 0.45f, 18.0f, env.rockColor);
                glPopMatrix();
            }
            glPopMatrix();
        }

        // Helper: Extended Wide Fortified Timber & Stone Drawbridge (114u long x 162u wide) + Gatehouse Causeway
        auto drawGateDrawbridge = [&](float bz) {
            glPushMatrix();
            glTranslatef(-336.0f, 0.2f, bz);
            Renderer3D::drawBox(46.0f, 1.3f, 146.0f, colAvenueCobble());
            for (float sz : { -74.5f, 74.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, 1.4f, sz);
                Renderer3D::drawBox(46.0f, 2.0f, 3.2f, colStoneDark());
                glPopMatrix();
            }
            glPopMatrix();

            glPushMatrix();
            glTranslatef(-265.0f, 0.25f, bz);
            Renderer3D::drawBox(114.0f, 1.4f, 162.0f, colDarkWood());
            for (float px = -52.0f; px <= 52.0f; px += 6.0f) {
                glPushMatrix();
                glTranslatef(px, 0.85f, 0.0f);
                Renderer3D::drawBox(4.8f, 0.35f, 158.0f, colWood());
                glPopMatrix();
            }
            for (float sz : { -82.5f, 82.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, 2.2f, sz);
                Renderer3D::drawBox(116.0f, 3.4f, 3.4f, colStoneDark());
                for (float lx : { -48.0f, 0.0f, 48.0f }) {
                    glPushMatrix();
                    glTranslatef(lx, 4.5f, 0.0f);
                    Renderer3D::drawBox(3.8f, 7.0f, 3.8f, colStone());
                    glTranslatef(0.0f, 4.5f, 0.0f);
                    Renderer3D::drawCylinder(0.6f, 1.4f, 2.2f, 6, colIron());
                    glTranslatef(0.0f, 1.6f, 0.0f);
                    Renderer3D::setEmissive(env.accentEmissive, 0.55f);
                    Renderer3D::drawDome(1.4f, 4, 6, Color4(1.0f, 0.62f, 0.14f));
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                }
                glPopMatrix();
            }
            glPopMatrix();
        };

        // Helper: Sculpted Cobblestone Roadway Strip (supports straight or sinuous Z offset!)
        auto drawCobbledAvenue = [&](float startAx, float endAx, float baseZ, float halfWidth, float curveAmp) {
            float lenX = endAx - startAx;
            float midX = (startAx + endAx) * 0.5f;
            if (std::abs(curveAmp) < 1.0f) {
                for (float side : { -halfWidth, halfWidth }) {
                    glPushMatrix();
                    glTranslatef(midX, 0.35f, baseZ + side);
                    Renderer3D::drawBox(lenX, 0.9f, 3.2f, env.rockColor);
                    glPopMatrix();
                }
            }
            float stepCx = (lenX > 1200.0f) ? 32.0f : 22.0f;
            float blockW = (lenX > 1200.0f) ? 24.0f : 16.5f;
            for (float cx = startAx; cx <= endAx; cx += stepCx) {
                float ramp = std::clamp((cx + 190.0f) / 140.0f, 0.0f, 1.0f);
                float cZ = baseZ + ((std::abs(curveAmp) >= 1.0f) ? (std::sin((cx + 190.0f) * 0.0055f + phase) * curveAmp * ramp) : 0.0f);
                for (float cz = cZ - halfWidth + 8.0f; cz <= cZ + halfWidth - 8.0f; cz += 16.0f) {
                    int hash = std::abs((int)(cx * 3 + cz * 7));
                    float px = cx + ((hash % 5) - 2) * 1.1f;
                    float pz = cz + (((hash / 3) % 5) - 2) * 0.8f;
                    float py = terrainHeight(px, pz) + 0.35f;
                    float tintShift = (hash % 3 == 0) ? 0.05f : ((hash % 3 == 1) ? 0.0f : -0.04f);
                    Color4 stoneTint(std::clamp(env.roadColor.r + tintShift + 0.06f, 0.04f, 0.92f),
                                     std::clamp(env.roadColor.g + tintShift + 0.05f, 0.04f, 0.92f),
                                     std::clamp(env.roadColor.b + tintShift + 0.04f, 0.04f, 0.92f));
                    glPushMatrix();
                    glTranslatef(px, py, pz);
                    Renderer3D::drawBox(blockW, 0.35f, 11.8f, stoneTint);
                    glPopMatrix();
                }
            }
        };

        float roadEndX = fMaxX - 110.0f;
        if (isAct2) {
            drawGateDrawbridge(-165.0f);
            drawGateDrawbridge(165.0f);
            float curveA = (env.layout == MapLayoutKind::SinuousWindingRoad) ? env.roadCurvature * 0.65f : 0.0f;
            drawCobbledAvenue(-208.0f, roadEndX, -165.0f, 64.0f, curveA);
            drawCobbledAvenue(-208.0f, roadEndX,  165.0f, 64.0f, curveA);
            drawCobbledAvenue(-208.0f, -144.0f,    0.0f, 128.0f, 0.0f);
        } else {
            drawGateDrawbridge(0.0f);
            if (env.layout == MapLayoutKind::TwinFlankRoads) {
                float laneZ = std::min(135.0f, halfZ * 0.34f);
                drawCobbledAvenue(-208.0f, roadEndX, -laneZ, 52.0f, 0.0f);
                drawCobbledAvenue(-208.0f, roadEndX,  laneZ, 52.0f, 0.0f);
                drawCobbledAvenue(-208.0f, -120.0f,   0.0f,  95.0f, 0.0f);
            } else {
                float curveA = (env.layout == MapLayoutKind::SinuousWindingRoad || env.layout == MapLayoutKind::SplitRiverBasin) ? env.roadCurvature : 0.0f;
                drawCobbledAvenue(-208.0f, roadEndX, 0.0f, 68.0f, curveA);
            }
        }

        // Crossroads Plaza Pad for CrossroadsBastion
        if (env.layout == MapLayoutKind::CrossroadsBastion) {
            float xCross = (fMaxX - 340.0f) * 0.42f;
            glPushMatrix();
            glTranslatef(xCross, 0.45f, 0.0f);
            Renderer3D::drawCylinder(82.0f, 82.0f, 0.4f, 20, Color4(env.roadColor.r + 0.08f, env.roadColor.g + 0.08f, env.roadColor.b + 0.08f));
            Renderer3D::drawBox(56.0f, 0.3f, halfZ * 1.72f, env.roadColor);
            glPopMatrix();
        }

        // Roadside Brazier Beacons & Biome Lantern Pillars along Road Shoulders
        float beaconZ = isAct2 ? std::min(halfZ - 35.0f, 242.0f) : std::min(halfZ - 35.0f, 88.0f);
        for (float bx = -130.0f; bx <= roadEndX - 30.0f; bx += 180.0f) {
            for (float sz : { -beaconZ, beaconZ }) {
                float by = terrainHeight(bx, sz);
                glPushMatrix();
                glTranslatef(bx, by + 2.5f, sz);
                Renderer3D::drawBox(4.0f, 7.0f, 4.0f, env.rockColor);
                glTranslatef(0.0f, 4.5f, 0.0f);
                Renderer3D::drawCylinder(1.2f, 2.0f, 2.5f, 6, colIron());
                glTranslatef(0.0f, 1.8f, 0.0f);
                Renderer3D::setEmissive(env.accentEmissive, 0.55f);
                Renderer3D::drawDome(1.6f, 4, 6, env.accentEmissive);
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        }
        glPopMatrix(); // end +40 X ground transform

        // Perimeter Fortifications: Spiked Cheval de Frise Barricades & Layout Earthworks
        float barZNorth = -(halfZ + 12.0f);
        float barZSouth =  (halfZ + 12.0f);
        float maxBarX   = fMaxX - 30.0f;
        for (float bx = -130.0f; bx <= maxBarX; bx += 160.0f) {
            glPushMatrix();
            glTranslatef(bx, 2.5f, barZNorth);
            glRotatef(15.0f, 0, 1, 0);
            Renderer3D::drawChevalDeFrise(28.0f, 7.5f, colDarkWood(), colIron());
            glPopMatrix();

            glPushMatrix();
            glTranslatef(bx + 25.0f, 2.5f, barZSouth);
            glRotatef(-15.0f, 0, 1, 0);
            Renderer3D::drawChevalDeFrise(28.0f, 7.5f, colDarkWood(), colIron());
            glPopMatrix();

            if (env.layout == MapLayoutKind::FortressTrenchworks) {
                for (float tz : { barZNorth + 10.0f, barZSouth - 10.0f }) {
                    glPushMatrix();
                    glTranslatef(bx + 70.0f, 3.0f, tz);
                    Renderer3D::drawBox(68.0f, 6.0f, 8.5f, env.rockColor);
                    glPopMatrix();
                }
            } else if (env.layout == MapLayoutKind::RuinedColonnade) {
                for (float cz : { barZNorth + 14.0f, barZSouth - 14.0f }) {
                    glPushMatrix();
                    glTranslatef(bx + 55.0f, 0.0f, cz);
                    Renderer3D::drawCylinder(3.8f, 3.4f, (((int)std::abs(bx) % 320) == 0) ? 22.0f : 11.0f, 8, env.rockColor);
                    glPopMatrix();
                }
            }
        }

        // Sculpted Canyon / Wing Embankment Cliffs when map width is narrower than outer frame
        if (env.layout == MapLayoutKind::NarrowCanyonPass || halfZ < (isAct2 ? 545.0f : 445.0f)) {
            for (float cx = -160.0f; cx <= maxBarX; cx += 110.0f) {
                for (float side : { -1.0f, 1.0f }) {
                    glPushMatrix();
                    glTranslatef(cx, 5.5f, side * (halfZ + 38.0f));
                    Renderer3D::drawCraggyBoulder(48.0f, 18.0f + ((int)std::abs(cx) % 11), 24.0f, (int)cx + (int)(side * 13), env.rockColor);
                    glPopMatrix();
                }
            }
        }

        // Eastern Frontier Boundary Markers (Exact Walkable East Limit = env.fieldMaxX)
        float eastBorderX = fMaxX + 6.0f;
        for (float ez = -halfZ; ez <= halfZ; ez += 75.0f) {
            float ey = std::sin((eastBorderX - 40.0f) * 0.018f + phase) * std::cos(ez * 0.025f) * 1.4f;
            glPushMatrix();
            glTranslatef(eastBorderX, ey + 5.0f, ez);
            if (((int)std::abs(ez) % 150) < 75) {
                Renderer3D::drawCylinder(3.2f, 1.8f, 16.0f, 6, env.rockColor);
                glTranslatef(0.0f, 9.5f, 0.0f);
                Renderer3D::setEmissive(env.accentEmissive, 0.65f);
                Renderer3D::drawOctahedron(2.1f, env.accentEmissive);
                Renderer3D::clearEmissive();
            } else {
                Renderer3D::drawChevalDeFrise(24.0f, 7.0f, colDarkWood(), env.rockColor);
            }
            glPopMatrix();
        }

        // Biome-Specific 3D Flank Trees, Monoliths, Ice Spires, Bamboo, Magma Vents & Boulders
        float ridgeZNorth = -(halfZ + 62.0f);
        float ridgeZSouth =  (halfZ + 62.0f);
        float flankNorthZ = -(halfZ + 26.0f);
        float flankSouthZ =  (halfZ + 26.0f);
        float maxPropX    = fMaxX + 30.0f;

        auto drawBiomeProp = [&](float px, float pz, int seed) {
            float py = std::sin(px * 0.018f + phase) * std::cos(pz * 0.025f) * 1.4f + 0.8f;
            glPushMatrix();
            glTranslatef(px, py, pz);
            switch (env.biome) {
                case MapBiomeKind::FrostTundra:
                    if (seed % 3 == 0) {
                        Renderer3D::setEmissive(env.accentEmissive, 0.35f);
                        Renderer3D::drawCone(7.5f, 26.0f, 5, Color4(0.55f, 0.92f, 1.0f, 0.92f));
                        Renderer3D::clearEmissive();
                    } else {
                        Renderer3D::drawMedievalPine(30.0f, 16.0f, colDarkWood(), env.foliagePrimary);
                    }
                    break;
                case MapBiomeKind::SunscorchedDesert:
                    if (seed % 3 == 0) {
                        Renderer3D::drawCylinder(4.2f, 1.8f, 24.0f, 4, env.rockColor);
                    } else {
                        Renderer3D::drawCraggyBoulder(14.0f, 12.0f, 12.0f, seed, env.rockColor);
                    }
                    break;
                case MapBiomeKind::VolcanicAshenWastes:
                    if (seed % 2 == 0) {
                        Renderer3D::drawCone(7.0f, 28.0f, 5, Color4(0.14f, 0.12f, 0.16f));
                    } else {
                        Renderer3D::setEmissive(Color4(1.0f, 0.38f, 0.08f), 0.75f);
                        Renderer3D::drawCraggyBoulder(11.0f, 8.0f, 11.0f, seed, Color4(0.95f, 0.34f, 0.08f));
                        Renderer3D::clearEmissive();
                    }
                    break;
                case MapBiomeKind::BambooSanctum:
                    for (int b = -1; b <= 1; b++) {
                        glPushMatrix();
                        glTranslatef((float)b * 3.8f, 0.0f, (float)((b * 2) % 3) * 2.5f);
                        Renderer3D::drawCylinder(1.2f, 0.9f, 28.0f + (float)((seed + b) % 7), 6, env.foliagePrimary);
                        glTranslatef(0.0f, 24.0f, 0.0f);
                        Renderer3D::drawCone(5.5f, 7.0f, 6, env.foliageSecondary);
                        glPopMatrix();
                    }
                    break;
                case MapBiomeKind::SunkenRuins:
                case MapBiomeKind::CursedCatacombs:
                case MapBiomeKind::ObsidianEclipseCitadel:
                    if (seed % 3 == 0) {
                        Renderer3D::drawCylinder(3.4f, 2.8f, 22.0f, 6, env.rockColor);
                        glTranslatef(0.0f, 23.5f, 0.0f);
                        Renderer3D::setEmissive(env.accentEmissive, 0.60f);
                        Renderer3D::drawOctahedron(2.4f, env.accentEmissive);
                        Renderer3D::clearEmissive();
                    } else {
                        Renderer3D::drawMedievalPine(26.0f, 14.0f, colDarkWood(), env.foliagePrimary);
                    }
                    break;
                default:
                    if (seed % 3 == 0) {
                        Renderer3D::drawMedievalBroadleafTree(25.0f, 14.0f, colWood(), env.foliagePrimary);
                    } else if (seed % 3 == 1) {
                        Renderer3D::drawMedievalPine(28.0f, 15.0f, colDarkWood(), env.foliageSecondary);
                    } else {
                        Renderer3D::drawMedievalBroadleafTree(21.0f, 12.0f, colDarkWood(), env.foliagePrimary);
                    }
                    break;
            }
            glPopMatrix();
        };

        for (float tx = -1520.0f; tx <= maxPropX; tx += 95.0f) {
            drawBiomeProp(tx, ridgeZNorth + std::sin(tx * 0.2f) * 10.0f, std::abs((int)tx));
            drawBiomeProp(tx + 20.0f, ridgeZSouth + std::cos(tx * 0.2f) * 10.0f, std::abs((int)tx) + 1);
        }

        for (float fx = -260.0f; fx <= maxPropX - 20.0f; fx += 92.0f) {
            drawBiomeProp(fx, flankNorthZ + std::sin(fx * 0.12f) * 10.0f, std::abs((int)fx) + 2);
            drawBiomeProp(fx + 18.0f, flankSouthZ + std::cos(fx * 0.14f) * 10.0f, std::abs((int)fx) + 3);
        }

        // Flank Boulders
        for (float rx = -420.0f; rx <= maxBarX; rx += 145.0f) {
            glPushMatrix();
            glTranslatef(rx, 3.5f, flankNorthZ - 12.0f);
            Renderer3D::drawCraggyBoulder(14.0f, 11.0f, 14.0f, (int)rx, env.rockColor);
            glPopMatrix();

            glPushMatrix();
            glTranslatef(rx + 35.0f, 3.5f, flankSouthZ + 12.0f);
            Renderer3D::drawCraggyBoulder(14.0f, 11.0f, 14.0f, (int)rx + 7, env.rockColor);
            glPopMatrix();
        }

        // Shattered Siege Wagon Wheel & Grounded Arrows
        glPushMatrix();
        glTranslatef(-40.0f, 0.8f, -52.0f);
        glRotatef(35.0f, 1, 0, 0);
        Renderer3D::drawCylinder(6.0f, 6.0f, 1.2f, 10, colDarkWood());
        glPopMatrix();

        for (float ax = -80.0f; ax <= 240.0f; ax += 80.0f) {
            glPushMatrix();
            glTranslatef(ax, 0.5f, (float)((int)ax % 50 - 25));
            glRotatef(55.0f, 0, 0, 1);
            Renderer3D::drawCylinder(0.2f, 0.2f, 8.0f, 4, colDarkWood());
            glTranslatef(0, 4.0f, 0);
            Renderer3D::drawCone(0.6f, 1.2f, 3, colBone());
            glPopMatrix();
        }
    }

    // --- 2A-OW. OPEN-WORLD ARENA FOR PART 1+ NON-BATTLEFIELD STAGES ---
    static void drawOpenWorldArena(float animTime, int stageIdx = 0) {
        (void)stageIdx;
        static GLuint s_owList = 0;
        if (s_owList == 0) {
            s_owList = glGenLists(1);
            if (s_owList != 0) {
                glNewList(s_owList, GL_COMPILE);
                drawOpenWorldArenaStatic();
                glEndList();
            }
        }
        if (s_owList != 0) {
            glCallList(s_owList);
        } else {
            drawOpenWorldArenaStatic();
        }

        // Dynamic glowing Astral Rift crystals hovering around the perimeter & boss sanctuary
        const float crystalCoords[6][2] = {
            {  320.0f,  180.0f }, {  320.0f, -180.0f },
            { -240.0f,  260.0f }, { -240.0f, -260.0f },
            {  560.0f,    0.0f }, { -480.0f,    0.0f }
        };
        for (int i = 0; i < 6; i++) {
            float bob = 14.0f + std::sin(animTime * 2.4f + (float)i * 1.1f) * 3.5f;
            float rot = animTime * 38.0f + (float)i * 60.0f;
            glPushMatrix();
            glTranslatef(crystalCoords[i][0], bob, crystalCoords[i][1]);
            glRotatef(rot, 0, 1, 0);
            Color4 cCol = (i % 2 == 0) ? Color4(0.32f, 0.94f, 0.92f, 0.95f) : Color4(0.76f, 0.44f, 1.00f, 0.95f);
            Renderer3D::drawCone(5.5f, 14.0f, 6, cCol);
            glRotatef(180.0f, 1, 0, 0);
            Renderer3D::drawCone(5.5f, 11.0f, 6, Color4(cCol.r * 0.8f, cCol.g * 0.8f, cCol.b * 0.8f, 0.95f));
            glPopMatrix();
        }
    }

    static void drawOpenWorldArenaStatic() {
        const int cols = 84;
        const int rows = 84;
        float startX = -1050.0f, endX = 1050.0f;
        float startZ = -1050.0f, endZ = 1050.0f;
        float stepX = (endX - startX) / (float)cols;
        float stepZ = (endZ - startZ) / (float)rows;

        for (int r = 0; r < rows; r++) {
            float z0 = startZ + (float)r * stepZ;
            float z1 = startZ + (float)(r + 1) * stepZ;
            float zMid = (z0 + z1) * 0.5f;
            glBegin(GL_TRIANGLE_STRIP);
            for (int c = 0; c <= cols; c++) {
                float x = startX + (float)c * stepX;
                float y0 = std::sin(x * 0.012f) * std::cos(z0 * 0.014f) * 1.4f - 0.5f;
                float y1 = std::sin(x * 0.012f) * std::cos(z1 * 0.014f) * 1.4f - 0.5f;
                float dCenter = std::hypot(x - 160.0f, zMid);
                float pathWave = std::abs(zMid - std::sin(x * 0.006f) * 95.0f);
                float pathBlend = std::clamp((pathWave - 28.0f) / 36.0f, 0.0f, 1.0f);
                float ringBlend = std::clamp((std::abs(dCenter - 160.0f) - 18.0f) / 24.0f, 0.0f, 1.0f);
                float blend = std::min(pathBlend, ringBlend);
                float tex = 0.025f * std::sin(x * 0.06f + z0 * 0.05f);
                Color4 stoneCol(0.24f + tex, 0.25f + tex, 0.30f + tex, 1.0f);
                Color4 grassCol(0.14f + tex, 0.28f + 0.03f * std::cos(x * 0.04f), 0.20f, 1.0f);
                Color4 vCol(stoneCol.r * (1.0f - blend) + grassCol.r * blend,
                            stoneCol.g * (1.0f - blend) + grassCol.g * blend,
                            stoneCol.b * (1.0f - blend) + grassCol.b * blend, 1.0f);
                glColor4f(vCol.r, vCol.g, vCol.b, 1.0f);
                glNormal3f(0, 1, 0);
                glVertex3f(x, y0, z0);
                glVertex3f(x, y1, z1);
            }
            glEnd();
        }

        // Ancient Astral Sanctuary Stone Ring at (320, 0, 0) & Hero Spawn Plaza at (0, 0, 0)
        for (int s = 0; s < 12; s++) {
            float ang = (float)s * (6.283185f / 12.0f);
            float px = 320.0f + std::cos(ang) * 115.0f;
            float pz = std::sin(ang) * 115.0f;
            float h = (s % 3 == 0) ? 26.0f : 17.0f;
            glPushMatrix();
            glTranslatef(px, h * 0.5f - 0.5f, pz);
            Renderer3D::drawBox(9.0f, h, 9.0f, Color4(0.32f, 0.34f, 0.40f));
            glTranslatef(0.0f, h * 0.5f + 1.0f, 0.0f);
            Renderer3D::drawBox(11.0f, 2.2f, 11.0f, Color4(0.24f, 0.62f, 0.68f));
            glPopMatrix();
        }
        for (int s = 0; s < 8; s++) {
            float ang = (float)s * (6.283185f / 8.0f);
            float px = std::cos(ang) * 68.0f;
            float pz = std::sin(ang) * 68.0f;
            glPushMatrix();
            glTranslatef(px, 0.2f, pz);
            Renderer3D::drawBox(10.0f, 1.2f, 10.0f, Color4(0.36f, 0.38f, 0.44f));
            glPopMatrix();
        }

        // Scattered Scenic Pine/Broadleaf Trees & Craggy Boulders around Open-World Perimeter
        for (int i = 0; i < 48; i++) {
            float ang = (float)i * (6.283185f / 48.0f);
            float rad = 760.0f + (float)((i * 37) % 190);
            float tx = std::cos(ang) * rad;
            float tz = std::sin(ang) * rad;
            glPushMatrix();
            glTranslatef(tx, 0.5f, tz);
            if (i % 3 == 0) {
                Renderer3D::drawMedievalBroadleafTree(28.0f, 16.0f, Color4(0.28f, 0.18f, 0.11f), Color4(0.16f, 0.42f, 0.26f));
            } else {
                Renderer3D::drawMedievalPine(32.0f, 17.0f, Color4(0.22f, 0.14f, 0.10f), Color4(0.14f, 0.34f, 0.24f));
            }
            glPopMatrix();
        }
        for (int i = 0; i < 24; i++) {
            float ang = (float)i * (6.283185f / 24.0f) + 0.18f;
            float rad = 380.0f + (float)((i * 73) % 340);
            float rx = std::cos(ang) * rad;
            float rz = std::sin(ang) * rad;
            glPushMatrix();
            glTranslatef(rx, 2.5f, rz);
            Renderer3D::drawCraggyBoulder(13.0f, 10.0f, 13.0f, i * 11, Color4(0.30f, 0.32f, 0.36f));
            glPopMatrix();
        }
    }

    // --- 2B. GRAND MEDIEVAL CITADEL & WU CLAN VILLAGE BEHIND THE WALL ---
    static void drawWuVillageCityStatic() {
        glPushMatrix();
        Color4 colSoil(0.32f, 0.27f, 0.21f);
        Color4 colFlagstone(0.46f, 0.44f, 0.40f);
        Color4 colPlaster(0.88f, 0.84f, 0.76f);
        Color4 colTimber(0.38f, 0.20f, 0.11f);
        Color4 colCrimson(0.68f, 0.15f, 0.15f);
        Color4 colSlate(0.17f, 0.20f, 0.25f);
        Color4 colBamboo(0.24f, 0.52f, 0.24f);
        Color4 colGold(0.92f, 0.76f, 0.24f);

        // Courtyard Soil & Stone Flagstone Paths behind Wu Gate
        glPushMatrix();
        glTranslatef(-910.0f, -0.2f, 0.0f);
        Renderer3D::drawBox(1160.0f, 1.0f, 990.0f, colSoil);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-910.0f, 0.3f, 0.0f);
        Renderer3D::drawBox(1120.0f, 0.5f, 34.0f, colFlagstone);
        glPopMatrix();

        // Wu Clan Ancestral Hall (Centerpiece Mansion at -615, 0)
        glPushMatrix();
        glTranslatef(-615.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, 4.0f, 0.0f);
        Renderer3D::drawBox(110.0f, 8.0f, 136.0f, colStoneDark());
        glTranslatef(0.0f, 22.0f, 0.0f);
        Renderer3D::drawBox(86.0f, 36.0f, 108.0f, colCrimson);
        glTranslatef(0.0f, 22.0f, 0.0f);
        Renderer3D::drawBox(112.0f, 7.0f, 134.0f, colSlate);
        glTranslatef(0.0f, 16.0f, 0.0f);
        Renderer3D::drawBox(56.0f, 24.0f, 72.0f, colPlaster);
        glTranslatef(0.0f, 16.0f, 0.0f);
        Renderer3D::drawBox(82.0f, 7.0f, 98.0f, colSlate);
        glTranslatef(0.0f, 6.0f, 0.0f);
        Renderer3D::drawBox(14.0f, 6.0f, 86.0f, colGold);
        glPopMatrix();

        // Traditional Village Houses & Tea Pavilions flanking courtyard avenues
        float houseCoords[12][3] = {
            {-430.0f, -72.0f, 1.0f}, {-430.0f,  72.0f, 1.0f}, {-465.0f, -165.0f, 1.15f}, {-465.0f, 165.0f, 1.15f},
            {-545.0f, -95.0f, 0.9f}, {-545.0f,  95.0f, 0.9f}, {-740.0f, -120.0f, 1.25f}, {-740.0f, 120.0f, 1.25f},
            {-860.0f, -65.0f, 1.0f}, {-860.0f,  65.0f, 1.0f}, {-720.0f, -260.0f, 1.1f},  {-720.0f, 260.0f, 1.1f}
        };
        for (int i = 0; i < 12; i++) {
            float hx = houseCoords[i][0], hz = houseCoords[i][1], s = houseCoords[i][2];
            glPushMatrix();
            glTranslatef(hx, 0.0f, hz);
            glTranslatef(0.0f, 11.0f * s, 0.0f);
            Renderer3D::drawBox(38.0f * s, 22.0f * s, 46.0f * s, colPlaster);
            glTranslatef(0.0f, 13.0f * s, 0.0f);
            Renderer3D::drawBox(48.0f * s, 5.0f * s, 56.0f * s, colSlate);
            glTranslatef(0.0f, 5.0f * s, 0.0f);
            Renderer3D::drawBox(18.0f * s, 6.0f * s, 48.0f * s, colTimber);
            glPopMatrix();
        }

        // Lush Bamboo Groves around village courtyard
        for (int b = 0; b < 18; b++) {
            float bx = -395.0f - (float)(b % 6) * 78.0f;
            float bz = (b < 9 ? -1.0f : 1.0f) * (36.0f + (float)((b * 37) % 190));
            for (int st = 0; st < 3; st++) {
                glPushMatrix();
                glTranslatef(bx + (float)st * 3.5f, 14.0f, bz + (float)(st % 2) * 3.2f);
                Renderer3D::drawCylinder(1.0f, 1.2f, 28.0f, 5, colBamboo);
                glTranslatef(0.0f, 14.0f, 0.0f);
                Renderer3D::drawCone(6.5f, 10.0f, 6, Color4(0.20f, 0.46f, 0.22f));
                glPopMatrix();
            }
        }
        glPopMatrix();
    }

    static void drawWuVillageCityDynamic(float animTime) {
        for (int i = -1; i <= 1; i += 2) {
            float sway = std::sin(animTime * 2.5f + (float)i) * 1.1f;
            glPushMatrix();
            glTranslatef(-558.0f, 38.0f, (float)i * 42.0f + sway);
            Renderer3D::setEmissive(Color4(1.0f, 0.35f, 0.14f), 0.75f);
            Renderer3D::drawSphere(3.2f, 6, 6, Color4(1.0f, 0.28f, 0.14f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
    }

    static void drawCityBehindWall(float animTime, bool isWuVillage = false) {
        if (Renderer3D::s_viewCullActive && (Renderer3D::s_viewCamX - Renderer3D::s_viewHalfX > -310.0f)) {
            return;
        }
        static GLuint s_cityList[2] = { 0, 0 };
        static int s_cityWallSkin[2] = { -999, -999 };
        int cIdx = isWuVillage ? 1 : 0;
        int wallSkin = getEquippedWallSkinId();
        if (s_cityList[cIdx] == 0) {
            s_cityList[cIdx] = glGenLists(1);
        }
        if (s_cityList[cIdx] != 0) {
            if (s_cityWallSkin[cIdx] != wallSkin) {
                glNewList(s_cityList[cIdx], GL_COMPILE);
                if (isWuVillage) drawWuVillageCityStatic();
                else             drawCityBehindWallStatic();
                glEndList();
                s_cityWallSkin[cIdx] = wallSkin;
            }
            glCallList(s_cityList[cIdx]);
        } else {
            if (isWuVillage) drawWuVillageCityStatic();
            else             drawCityBehindWallStatic();
        }
        if (isWuVillage) {
            drawWuVillageCityDynamic(animTime);
            return;
        }
        drawCityBehindWallDynamic(animTime);
    }

    static void drawCityBehindWallDynamic(float animTime) {
        // 1. Palace Keep Central Belfry & Corner Turret Pennants (-615, 0)
        glPushMatrix();
        glTranslatef(-615.0f, 143.0f, 0.0f);
        Renderer3D::setGoldMaterial();
        float pennantWave = std::sin(animTime * 5.0f) * 12.0f;
        glRotatef(pennantWave, 0, 1, 0);
        glTranslatef(8.0f, -2.0f, 0.0f);
        Renderer3D::drawBox(16.0f, 6.0f, 0.5f, colBannerRed());
        Renderer3D::resetMaterial();
        glPopMatrix();

        for (float tx : { -24.0f, 24.0f }) {
            for (float tz : { -28.0f, 28.0f }) {
                glPushMatrix();
                glTranslatef(-615.0f + tx + 3.5f, 125.0f, tz);
                glRotatef(std::sin(animTime * 5.5f + tx + tz) * 12.0f, 0, 1, 0);
                Renderer3D::drawBox(7.0f, 3.0f, 0.4f, Color4(0.16f, 0.42f, 0.85f));
                glPopMatrix();
            }
        }

        // 2. Spinning Windmill Sails (-571.2, 44.0, 95.0)
        glPushMatrix();
        glTranslatef(-571.2f, 44.0f, 95.0f);
        glRotatef(animTime * 65.0f, 1, 0, 0);
        for (int s = 0; s < 4; s++) {
            glPushMatrix();
            glRotatef(s * 90.0f, 1, 0, 0);
            glTranslatef(0.0f, 15.0f, 0.0f);
            Renderer3D::drawBox(0.8f, 30.0f, 1.2f, colDarkWood());
            glTranslatef(0.0f, 2.0f, 2.4f);
            Renderer3D::drawBox(0.4f, 22.0f, 4.5f, Color4(0.92f, 0.90f, 0.82f));
            glPopMatrix();
        }
        glPopMatrix();

        // 3. Perimeter Watchtower & West Barbican Pennants
        for (float wallZ : { -265.0f, 265.0f }) {
            for (float wx : { -350.0f, -530.0f, -720.0f, -910.0f }) {
                glPushMatrix();
                glTranslatef(wx + 3.0f, 68.0f, wallZ);
                glRotatef(std::sin(animTime * 4.8f + wx * 0.1f) * 14.0f, 0, 1, 0);
                Renderer3D::drawBox(6.0f, 2.5f, 0.4f, colBannerRed());
                glPopMatrix();
            }
        }
        for (float bz : { -22.0f, 22.0f }) {
            glPushMatrix();
            glTranslatef(-906.5f, 78.5f, bz);
            glRotatef(std::sin(animTime * 5.0f + bz) * 14.0f, 0, 1, 0);
            Renderer3D::drawBox(7.0f, 3.0f, 0.4f, colBannerRed());
            glPopMatrix();
        }

        // 4. Lightweight Animated Smoke Plumes on 6 Foreground Chimneys (instead of 150+ domes/frame)
        struct SmokeSpot { float x, y, z, phase; };
        static const SmokeSpot kSmokes[6] = {
            { -357.2f, 44.5f,  -46.2f, 0.0f },
            { -357.2f, 44.5f,   37.8f, 0.6f },
            { -447.2f, 44.5f,  -46.2f, 1.1f },
            { -502.2f, 44.5f,   37.8f, 1.5f },
            { -667.2f, 44.5f,  -49.2f, 0.5f },
            { -667.2f, 44.5f,   40.8f, 0.9f }
        };
        for (const auto& sp : kSmokes) {
            for (int sm = 0; sm < 2; sm++) {
                float smT = std::fmod((animTime + sp.phase) * 1.8f + sm * 0.95f, 2.0f);
                float smAlpha = 0.36f * (1.0f - smT * 0.5f);
                glPushMatrix();
                glTranslatef(sp.x + std::sin(smT * 2.0f) * 1.4f, sp.y + smT * 8.0f, sp.z + std::cos(smT * 1.5f) * 1.1f);
                Renderer3D::drawDome(1.4f + smT * 1.1f, 3, 5, Color4(0.85f, 0.85f, 0.88f, smAlpha));
                glPopMatrix();
            }
        }

        // 5. Realistic Animated Garrison Patrols, Drill Yard Soldiers & Fountain Water Plume Behind the Wall
        // A. Central Fountain Cascading Water Jet (-490, 0)
        glPushMatrix();
        glTranslatef(-490.0f, 14.5f, 0.0f);
        float jetPulse = 1.0f + 0.18f * std::sin(animTime * 8.5f);
        Renderer3D::drawCone(2.6f * jetPulse, 5.5f * jetPulse, 8, Color4(0.55f, 0.88f, 1.0f, 0.78f));
        glPopMatrix();

        // B. Blacksmith Forge Pulsing Hearth Glow (-415, 110)
        glPushMatrix();
        glTranslatef(-415.0f, 5.2f, 108.0f);
        float forgeGlow = 0.85f + 0.15f * std::sin(animTime * 11.0f);
        Renderer3D::setEmissive(Color4(1.0f, 0.42f, 0.08f), forgeGlow);
        Renderer3D::drawDome(2.8f * forgeGlow, 5, 6, Color4(1.0f, 0.48f, 0.10f));
        Renderer3D::clearEmissive();
        glPopMatrix();

        // C. Articulated 3D Townspeople, Merchants, Nobles, Scholars, Maids & Royal Sentries Walking Clearly Behind the Wall
        {
            struct CitizenRoute {
                float x0, z0, x1, z1;
                float speed;
                float phase;
                bool isFemale;
                bool isGuard;
                int roleKind; // 0=Merchant/Basket, 1=Noble/Cape, 2=Scholar/Scroll, 3=Maid/Lantern, 4=RoyalSentry/Halberd
                int seedId;
            };
            static const CitizenRoute kRoutes[40] = {
                // Main Royal Boulevard right behind the Castle Wall (X = -375 to -600, Z = -28 to +28) — immediately visible!
                { -378.0f, -14.0f, -590.0f, -14.0f, 0.060f, 0.05f, true,  false, 0, 9101 },
                { -585.0f,  14.0f, -380.0f,  14.0f, 0.058f, 0.22f, false, false, 1, 9102 },
                { -385.0f,  -8.0f, -540.0f,  -8.0f, 0.065f, 0.41f, true,  false, 3, 9103 },
                { -560.0f,   8.0f, -382.0f,   8.0f, 0.055f, 0.63f, false, true,  4, 9104 },
                { -392.0f, -22.0f, -575.0f, -22.0f, 0.062f, 0.79f, false, false, 2, 9105 },
                { -570.0f,  22.0f, -388.0f,  22.0f, 0.064f, 0.14f, true,  false, 1, 9106 },
                // East Gate Plaza & Market Promenade (X = -380, Z = -220 to +220)
                { -382.0f, -210.0f, -382.0f,  210.0f, 0.045f, 0.10f, true,  false, 0, 9107 },
                { -390.0f,  200.0f, -390.0f, -200.0f, 0.048f, 0.35f, false, false, 2, 9108 },
                { -376.0f, -140.0f, -376.0f,  140.0f, 0.054f, 0.58f, false, true,  4, 9109 },
                { -396.0f,  155.0f, -396.0f, -155.0f, 0.052f, 0.82f, true,  false, 3, 9110 },
                // North & South Plazas inside the Halved Rear City (X = -385 to -1380, Z = +/-315 to +/-425)
                { -395.0f, -315.0f, -790.0f, -315.0f, 0.046f, 0.18f, true,  false, 1, 9111 },
                { -780.0f, -325.0f, -400.0f, -325.0f, 0.049f, 0.52f, false, false, 0, 9112 },
                { -395.0f,  315.0f, -790.0f,  315.0f, 0.047f, 0.27f, true,  false, 3, 9113 },
                { -780.0f,  325.0f, -400.0f,  325.0f, 0.050f, 0.71f, false, true,  4, 9114 },
                { -820.0f, -315.0f,-1380.0f, -315.0f, 0.044f, 0.33f, true,  false, 0, 9115 },
                { -1360.0f, 315.0f, -820.0f,  315.0f, 0.045f, 0.66f, false, false, 2, 9116 },
                { -440.0f, -425.0f, -960.0f, -425.0f, 0.042f, 0.12f, true,  false, 1, 9117 },
                { -950.0f,  425.0f, -440.0f,  425.0f, 0.043f, 0.49f, false, false, 0, 9118 },
                // North & South Inner Avenues (Z = -70, +70, -160, +160)
                { -385.0f,  -70.0f, -840.0f,  -70.0f, 0.048f, 0.08f, true,  false, 3, 9119 },
                { -835.0f,  -76.0f, -390.0f,  -76.0f, 0.046f, 0.44f, false, false, 1, 9120 },
                { -385.0f,   70.0f, -840.0f,   70.0f, 0.049f, 0.21f, false, false, 0, 9121 },
                { -835.0f,   76.0f, -390.0f,   76.0f, 0.047f, 0.67f, true,  false, 2, 9122 },
                { -390.0f, -160.0f, -860.0f, -160.0f, 0.045f, 0.39f, true,  false, 0, 9123 },
                { -855.0f,  160.0f, -390.0f,  160.0f, 0.046f, 0.85f, false, true,  4, 9124 },
                // Cross-Avenues (X = -445, -530, -680, -810, -960, -1120, -1280)
                { -445.0f, -240.0f, -445.0f,  240.0f, 0.046f, 0.15f, true,  false, 1, 9125 },
                { -452.0f,  235.0f, -452.0f, -235.0f, 0.048f, 0.56f, false, false, 0, 9126 },
                { -530.0f, -245.0f, -530.0f,  245.0f, 0.044f, 0.29f, true,  false, 3, 9127 },
                { -536.0f,  240.0f, -536.0f, -240.0f, 0.047f, 0.74f, false, false, 2, 9128 },
                { -680.0f, -340.0f, -680.0f,  340.0f, 0.040f, 0.19f, true,  false, 0, 9129 },
                { -810.0f,  340.0f, -810.0f, -340.0f, 0.041f, 0.61f, false, true,  4, 9130 },
                // Western Metropolis Quarter (X = -660 to -1420, Z = -425 to +425)
                { -665.0f,  -16.0f, -1410.0f, -16.0f, 0.040f, 0.11f, true,  false, 1, 9131 },
                { -1400.0f,  16.0f,  -665.0f,  16.0f, 0.041f, 0.47f, false, false, 2, 9132 },
                { -920.0f, -160.0f, -1410.0f,-160.0f, 0.044f, 0.26f, true,  false, 3, 9133 },
                { -1400.0f, 160.0f,  -920.0f, 160.0f, 0.045f, 0.69f, false, false, 0, 9134 },
                { -960.0f, -380.0f,  -960.0f, 380.0f, 0.039f, 0.32f, true,  false, 1, 9135 },
                { -1120.0f, 380.0f, -1120.0f,-380.0f, 0.040f, 0.77f, false, true,  4, 9136 },
                { -900.0f,  -70.0f, -1410.0f, -70.0f, 0.043f, 0.17f, true,  false, 0, 9137 },
                { -1400.0f,  70.0f,  -900.0f,  70.0f, 0.044f, 0.59f, false, false, 1, 9138 },
                { -1280.0f,-400.0f, -1280.0f, 400.0f, 0.038f, 0.42f, true,  false, 3, 9139 },
                { -1390.0f, 400.0f, -1390.0f,-400.0f, 0.039f, 0.88f, false, true,  4, 9140 }
            };

            static AnimeAppearance s_citizenApps[40];
            static bool s_citizenAppsReady = false;
            if (!s_citizenAppsReady) {
                s_citizenAppsReady = true;
                for (int p = 0; p < 40; p++) {
                    const CitizenRoute& rt = kRoutes[p];
                    Color4 basePrim = rt.isGuard ? Color4(0.18f, 0.36f, 0.74f) : Color4(0.82f, 0.34f, 0.22f);
                    Color4 baseTrim = colGold();
                    Color4 baseCloth = Color4(0.94f, 0.88f, 0.74f);
                    AnimeAppearance app = AnimeCharacterComposer::makeDiverseVariant(
                        rt.seedId, rt.isFemale ? AnimeGender::Female : AnimeGender::Male,
                        basePrim, baseTrim, baseCloth,
                        false, false, false, false, false, false, false);
                    app.scale = rt.isGuard ? 1.24f : (rt.isFemale ? 1.18f : 1.22f);
                    if (rt.isGuard) {
                        app.outfitStyle = 0;
                        app.headgear = 1;
                        app.pauldronStyle = 1;
                        app.armorCol = Color4(0.18f, 0.36f, 0.74f);
                        app.secondaryCol = colSteel();
                        app.clothCol = colKnightCloth();
                        app.trimCol = colGold();
                        app.armorMetal = true;
                    } else if (rt.roleKind == 0) {
                        app.outfitStyle = rt.isFemale ? 6 : 2;
                        app.headgear = (p % 2 == 0) ? 7 : 0;
                        app.pauldronStyle = 0;
                        app.backProp = 0;
                        app.armorCol = (p % 2 == 0) ? Color4(0.82f, 0.34f, 0.22f) : Color4(0.24f, 0.62f, 0.36f);
                        app.secondaryCol = Color4(0.45f, 0.28f, 0.16f);
                        app.clothCol = Color4(0.94f, 0.88f, 0.74f);
                        app.trimCol = Color4(0.88f, 0.70f, 0.26f);
                        app.armorMetal = false;
                    } else if (rt.roleKind == 1) {
                        app.outfitStyle = rt.isFemale ? 4 : 3;
                        app.headgear = rt.isFemale ? 3 : 0;
                        app.pauldronStyle = 5;
                        app.backProp = 1;
                        app.armorCol = (p % 2 == 0) ? Color4(0.56f, 0.18f, 0.68f) : Color4(0.18f, 0.44f, 0.76f);
                        app.secondaryCol = Color4(0.28f, 0.16f, 0.38f);
                        app.clothCol = Color4(0.96f, 0.92f, 0.82f);
                        app.trimCol = colGold();
                        app.armorMetal = false;
                    } else if (rt.roleKind == 2) {
                        app.outfitStyle = 1;
                        app.headgear = 0;
                        app.pauldronStyle = 0;
                        app.backProp = 0;
                        app.armorCol = Color4(0.22f, 0.48f, 0.68f);
                        app.secondaryCol = Color4(0.16f, 0.32f, 0.48f);
                        app.clothCol = Color4(0.90f, 0.88f, 0.80f);
                        app.trimCol = Color4(0.92f, 0.78f, 0.32f);
                        app.armorMetal = false;
                    } else {
                        app.outfitStyle = 6;
                        app.headgear = 4;
                        app.pauldronStyle = 0;
                        app.backProp = 6;
                        app.armorCol = Color4(0.90f, 0.36f, 0.52f);
                        app.secondaryCol = Color4(0.72f, 0.22f, 0.38f);
                        app.clothCol = Color4(0.98f, 0.95f, 0.90f);
                        app.trimCol = colGold();
                        app.armorMetal = false;
                    }
                    s_citizenApps[p] = app;
                }
            }

            bool savedCrowdLod = Renderer3D::s_crowdLodMode;
            Renderer3D::s_crowdLodMode = (!Renderer3D::s_viewCullActive || Renderer3D::s_viewHalfX > 420.0f);

            for (int p = 0; p < 40; p++) {
                const CitizenRoute& rt = kRoutes[p];
                float cycle = std::fmod(animTime * rt.speed + rt.phase, 1.0f);
                bool forward = (cycle < 0.5f);
                float t = forward ? (cycle * 2.0f) : ((1.0f - cycle) * 2.0f);
                float px = rt.x0 + (rt.x1 - rt.x0) * t;
                float pz = rt.z0 + (rt.z1 - rt.z0) * t;
                if (!Renderer3D::isPointInViewXZ(px, pz, 28.0f)) continue;
                float dx = forward ? (rt.x1 - rt.x0) : (rt.x0 - rt.x1);
                float dz = forward ? (rt.z1 - rt.z0) : (rt.z0 - rt.z1);
                float yaw = -std::atan2(dz, dx) * 57.29578f;
                const AnimeAppearance& app = s_citizenApps[p];

                float localAnim = animTime * 1.45f + (float)p * 0.63f;
                BipedalPose pose = computeBipedalPose(localAnim, 0.0f, true);
                AnimePoseAngles ap = toAnimePose(pose);

                glPushMatrix();
                glTranslatef(px, 0.35f, pz);
                glRotatef(yaw, 0.0f, 1.0f, 0.0f);
                Renderer3D::drawContactShadow(0.0f, 0.0f, 4.4f, 4.4f, 0.42f);

                AnimeCharacterComposer::drawAnimeBodyAndCostume(
                    app, localAnim, 0.0f, true, [&]() { return ap; },
                    // Left Hand Prop
                    [&]() {},
                    // Right Hand Prop
                    [&]() {
                        if (rt.isGuard) {
                            // Royal Halberd
                            glRotatef(90.0f, 0, 0, 1);
                            Renderer3D::drawCylinder(0.24f, 0.24f, 12.5f, 6, colDarkWood());
                            glTranslatef(0.0f, 6.2f, 0.0f);
                            Renderer3D::setMetalMaterial();
                            Renderer3D::drawBox(1.2f, 2.6f, 0.28f, colSteel());
                            Renderer3D::drawCone(0.45f, 2.2f, 4, colGold());
                            Renderer3D::resetMaterial();
                        } else if (rt.roleKind == 0) {
                            // Woven Market Basket with Golden Bread & Apples
                            glTranslatef(0.4f, -0.8f, 0.5f);
                            Renderer3D::drawCylinder(1.25f, 0.95f, 1.6f, 8, Color4(0.72f, 0.54f, 0.28f));
                            glTranslatef(0.0f, 0.9f, 0.0f);
                            Renderer3D::drawSphere(0.55f, 6, 6, Color4(0.92f, 0.22f, 0.18f));
                            glTranslatef(0.45f, 0.0f, 0.25f);
                            Renderer3D::drawSphere(0.52f, 6, 6, Color4(0.95f, 0.78f, 0.30f));
                        } else if (rt.roleKind == 2) {
                            // Rolled Parchment Scroll / Ledger Tome
                            Renderer3D::drawBox(0.9f, 1.4f, 0.35f, Color4(0.58f, 0.22f, 0.16f));
                            Renderer3D::drawBox(0.8f, 1.3f, 0.42f, Color4(0.96f, 0.92f, 0.78f));
                        } else if (rt.roleKind == 3) {
                            // Warm Glowing Town Street Lantern
                            Renderer3D::drawCylinder(0.14f, 0.14f, 2.2f, 5, colDarkWood());
                            glTranslatef(0.0f, -1.2f, 0.0f);
                            Renderer3D::setEmissive(Color4(1.0f, 0.76f, 0.28f), 0.75f);
                            Renderer3D::drawBox(0.95f, 1.25f, 0.95f, Color4(1.0f, 0.82f, 0.34f));
                            Renderer3D::clearEmissive();
                        }
                    },
                    // Head Extra
                    [&]() {},
                    // Torso Extra
                    [&]() {}
                );
                glPopMatrix();
            }

            Renderer3D::s_crowdLodMode = savedCrowdLod;
        }
    }

    static void drawCityBehindWallStatic() {
        glPushMatrix();

        // 1. Urban Cobblestone Foundation & Royal Avenue Network (Expanded 2x deeper & wider behind the Castle Wall!)
        // Base paved district slab covering the entire urban metropolis (X = -340 to -1480, Z = -490 to +490)
        glPushMatrix();
        glTranslatef(-910.0f, -0.2f, 0.0f);
        Renderer3D::drawBox(1160.0f, 1.0f, 990.0f, colCobblestone());
        glPopMatrix();

        // Grand Royal Avenue (From Fortress Gate X = -340 westward to Citadel Palace X = -610 and West Wall X = -1480)
        glPushMatrix();
        glTranslatef(-910.0f, 0.25f, 0.0f);
        Renderer3D::drawBox(1120.0f, 0.5f, 36.0f, colAvenueCobble());
        // Curbstones
        glTranslatef(0.0f, 0.3f, 18.5f);
        Renderer3D::drawBox(1120.0f, 0.8f, 1.4f, colStoneDark());
        glTranslatef(0.0f, 0.0f, -37.0f);
        Renderer3D::drawBox(1120.0f, 0.8f, 1.4f, colStoneDark());
        glPopMatrix();

        // East-West Parallel Boulevards across North & South Royal Quarters
        for (float az : { -70.0f, -160.0f, -315.0f, -425.0f,
                           70.0f,  160.0f,  315.0f,  425.0f }) {
            glPushMatrix();
            glTranslatef(-910.0f, 0.2f, az);
            Renderer3D::drawBox(1110.0f, 0.5f, 22.0f, colAvenueCobble());
            glPopMatrix();
        }

        // North-South connecting cross-avenues spanning the width behind the wall (Z = -465..+465)
        for (float ax : { -385.0f, -445.0f, -530.0f, -680.0f, -810.0f, -960.0f, -1120.0f, -1280.0f, -1390.0f }) {
            glPushMatrix();
            glTranslatef(ax, 0.2f, 0.0f);
            Renderer3D::drawBox(22.0f, 0.5f, 930.0f, colAvenueCobble());
            glPopMatrix();
        }

        // 2. Grand Royal Citadel Palace Keep (Center West: X = -615, Z = 0)
        glPushMatrix();
        glTranslatef(-615.0f, 0.0f, 0.0f);
        Renderer3D::drawContactShadow(0, 0, 54.0f, 54.0f, 0.65f);
        // Stepped Ashlar Plinth
        glPushMatrix();
        glTranslatef(0.0f, 4.0f, 0.0f);
        Renderer3D::drawBox(58.0f, 8.0f, 64.0f, colStoneDark());
        glPopMatrix();

        // Main Keep Body with Vertical Buttresses & Illuminated Lancet Windows
        glPushMatrix();
        glTranslatef(0.0f, 34.0f, 0.0f);
        Renderer3D::drawBox(52.0f, 64.0f, 58.0f, colStone());
        for (float bz : { -18.0f, 0.0f, 18.0f }) {
            glPushMatrix();
            glTranslatef(26.5f, -4.0f, bz);
            Renderer3D::drawBox(3.0f, 52.0f, 4.5f, colStoneDark());
            glPopMatrix();
        }
        // Warm Royal Hall Arched Windows
        for (float wz : { -14.0f, 14.0f }) {
            glPushMatrix();
            glTranslatef(26.2f, 10.0f, wz);
            Renderer3D::drawBox(0.8f, 12.0f, 5.0f, colWarmWindow());
            glPopMatrix();
        }
        // Machicolation Row + Gilded Filigree Trim
        glTranslatef(0.0f, 33.0f, 0.0f);
        Renderer3D::drawBox(56.0f, 5.0f, 62.0f, colStoneDark());
        Renderer3D::setGoldMaterial();
        Renderer3D::drawBox(57.0f, 1.2f, 63.0f, colGold());
        Renderer3D::resetMaterial();
        for (int bz = -28; bz <= 28; bz += 14) {
            glPushMatrix();
            glTranslatef(26.0f, 6.0f, (float)bz);
            Renderer3D::drawBox(4.0f, 8.0f, 8.0f, colStone());
            glPopMatrix();
        }
        glPopMatrix();

        // Central Palace Belfry & High Gilded Spire
        glPushMatrix();
        glTranslatef(0.0f, 72.0f, 0.0f);
        Renderer3D::drawBox(26.0f, 35.0f, 26.0f, colStone());
        // Belfry Arched Windows
        for (float ang : { 0.0f, 90.0f, 180.0f, 270.0f }) {
            glPushMatrix();
            glRotatef(ang, 0, 1, 0);
            glTranslatef(13.2f, 2.0f, 0.0f);
            Renderer3D::drawBox(0.8f, 12.0f, 7.0f, colWarmWindow());
            glPopMatrix();
        }
        glTranslatef(0.0f, 28.0f, 0.0f);
        Renderer3D::setGoldMaterial();
        Renderer3D::drawCone(18.0f, 42.0f, 8, colGold());
        glTranslatef(0.0f, 43.0f, 0.0f);
        Renderer3D::drawDome(3.0f, 6, 8, colGold());
        Renderer3D::resetMaterial();
        glPopMatrix();

        // 4 Corner Round Turrets with Slate Spires (banners drawn dynamically)
        for (float tx : { -24.0f, 24.0f }) {
            for (float tz : { -28.0f, 28.0f }) {
                glPushMatrix();
                glTranslatef(tx, 46.0f, tz);
                Renderer3D::drawCylinder(9.5f, 8.2f, 92.0f, 12, colStoneDark());
                glTranslatef(0.0f, 47.0f, 0.0f);
                Renderer3D::drawCylinder(10.5f, 10.5f, 3.0f, 12, colStone());
                glTranslatef(0.0f, 3.0f, 0.0f);
                Renderer3D::drawCone(11.5f, 26.0f, 12, colSlate());
                glTranslatef(0.0f, 26.5f, 0.0f);
                Renderer3D::drawCylinder(0.4f, 0.4f, 9.0f, 6, colGold());
                glPopMatrix();
            }
        }

        // Grand Arched Palace Gate & Porch (Facing East)
        glPushMatrix();
        glTranslatef(27.0f, 13.0f, 0.0f);
        Renderer3D::drawBox(6.0f, 26.0f, 20.0f, colStoneDark());
        glTranslatef(1.5f, -1.0f, 0.0f);
        Renderer3D::drawBox(3.5f, 22.0f, 15.0f, colDarkWood());
        glTranslatef(2.0f, 0.0f, 0.0f);
        Renderer3D::drawBox(0.8f, 18.0f, 10.0f, colWarmWindow());
        glPopMatrix();
        glPopMatrix(); // End Palace Keep

        // 3. Gothic City Cathedral (North Quarter: X = -500, Z = -95)
        glPushMatrix();
        glTranslatef(-500.0f, 0.0f, -95.0f);
        Renderer3D::drawContactShadow(0, 0, 36.0f, 26.0f, 0.60f);
        // Main Nave + Stone Flying Buttress Ribs + Glowing Stained Windows
        glPushMatrix();
        glTranslatef(0.0f, 20.0f, 0.0f);
        Renderer3D::drawBox(54.0f, 40.0f, 32.0f, colStone());
        for (float bx : { -18.0f, -6.0f, 6.0f, 18.0f }) {
            for (float bz : { -17.0f, 17.0f }) {
                glPushMatrix();
                glTranslatef(bx, -2.0f, bz);
                Renderer3D::drawBox(3.5f, 36.0f, 3.0f, colStoneDark());
                glPopMatrix();
            }
            for (float bz : { -16.2f, 16.2f }) {
                glPushMatrix();
                glTranslatef(bx + 6.0f, 2.0f, bz);
                Renderer3D::drawBox(2.5f, 14.0f, 0.6f, Color4(0.35f, 0.72f, 1.0f));
                glPopMatrix();
            }
        }
        // Proper Twin-Pitched Nave Slate Roof (clean triangular profile!)
        glPushMatrix();
        glTranslatef(0.0f, 24.5f, 0.0f);
        for (float side : { -1.0f, 1.0f }) {
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, side * 9.0f);
            glRotatef(side * -38.0f, 1, 0, 0);
            Renderer3D::drawBox(56.0f, 1.8f, 22.0f, colSlate());
            glPopMatrix();
        }
        glTranslatef(0.0f, 6.8f, 0.0f);
        Renderer3D::drawBox(57.0f, 2.2f, 2.5f, colStoneDark());
        glPopMatrix();
        glPopMatrix();

        // High Gothic Bell Tower (West end)
        glPushMatrix();
        glTranslatef(-22.0f, 44.0f, 0.0f);
        Renderer3D::drawBox(18.0f, 88.0f, 18.0f, colStoneDark());
        glTranslatef(0.0f, 46.0f, 0.0f);
        Renderer3D::drawBox(16.0f, 12.0f, 16.0f, Color4(0.12f, 0.12f, 0.15f));
        glTranslatef(0.0f, 12.0f, 0.0f);
        Renderer3D::drawCone(13.0f, 28.0f, 4, Color4(0.18f, 0.35f, 0.32f));
        glTranslatef(0.0f, 30.0f, 0.0f);
        Renderer3D::setGoldMaterial();
        Renderer3D::drawBox(1.5f, 9.0f, 1.5f, colGold());
        glTranslatef(0.0f, 1.5f, 0.0f);
        Renderer3D::drawBox(6.0f, 1.5f, 1.5f, colGold());
        Renderer3D::resetMaterial();
        glPopMatrix();

        // Stained Glass Rose Window on East Facade with Gold Tracery Frame
        glPushMatrix();
        glTranslatef(27.2f, 28.0f, 0.0f);
        Renderer3D::drawDome(7.2f, 8, 12, colStoneDark());
        glTranslatef(0.3f, 0.0f, 0.0f);
        Renderer3D::drawDome(5.8f, 8, 12, Color4(0.92f, 0.42f, 0.18f));
        glPopMatrix();
        glPopMatrix(); // End Cathedral

        // 4. Working Windmill & Flour Mill Yard (South Quarter: X = -580, Z = 95)
        glPushMatrix();
        glTranslatef(-580.0f, 0.0f, 95.0f);
        Renderer3D::drawContactShadow(0, 0, 19.0f, 19.0f, 0.52f);
        glPushMatrix();
        glTranslatef(0.0f, 3.0f, 0.0f);
        Renderer3D::drawCylinder(13.0f, 12.0f, 6.0f, 10, colStoneDark());
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 21.0f, 0.0f);
        Renderer3D::drawTaperedLimb(11.0f, 8.2f, 42.0f, 10, colStone());
        // Timber Balcony Gallery Deck
        glPushMatrix();
        glTranslatef(0.0f, -6.0f, 0.0f);
        Renderer3D::drawCylinder(13.2f, 13.2f, 1.6f, 10, colDarkWood());
        glPopMatrix();
        glTranslatef(0.0f, 25.0f, 0.0f);
        Renderer3D::drawCone(10.5f, 14.5f, 8, colDarkWood());
        glTranslatef(8.8f, -2.0f, 0.0f);
        Renderer3D::drawCylinder(1.5f, 1.5f, 4.0f, 6, colIron());
        glPopMatrix();
        // Stacked Grain Sacks outside door
        glPushMatrix();
        glTranslatef(12.5f, 2.2f, 4.0f);
        Renderer3D::drawBox(4.0f, 3.6f, 4.5f, Color4(0.76f, 0.68f, 0.48f));
        glTranslatef(0.5f, 2.8f, -1.2f);
        Renderer3D::drawBox(3.2f, 2.6f, 3.6f, Color4(0.82f, 0.74f, 0.54f));
        glPopMatrix();
        glPopMatrix(); // End Windmill

        // 5. Bustling Town Market Square & Stone Citadel Fountain (X = -410, Z = 25)
        glPushMatrix();
        glTranslatef(-410.0f, 0.0f, 25.0f);
        struct MarketStall {
            float x, z;
            Color4 canopyCol;
        };
        MarketStall stalls[3] = {
            { -15.0f, -12.0f, Color4(0.85f, 0.20f, 0.20f) },
            {   0.0f,   8.0f, Color4(0.20f, 0.45f, 0.85f) },
            {  15.0f, -10.0f, Color4(0.88f, 0.75f, 0.15f) }
        };
        for (const auto& st : stalls) {
            glPushMatrix();
            glTranslatef(st.x, 0.0f, st.z);
            glTranslatef(0.0f, 4.0f, 0.0f);
            Renderer3D::drawBox(12.0f, 7.5f, 8.0f, colWood());
            for (float px : { -5.5f, 5.5f }) {
                for (float pz : { -3.5f, 3.5f }) {
                    glPushMatrix();
                    glTranslatef(px, 4.0f, pz);
                    Renderer3D::drawCylinder(0.35f, 0.35f, 10.0f, 4, colDarkWood());
                    glPopMatrix();
                }
            }
            glTranslatef(0.0f, 9.5f, 0.0f);
            glPushMatrix();
            glRotatef(8.0f, 0, 0, 1);
            Renderer3D::drawBox(14.0f, 1.0f, 9.5f, st.canopyCol);
            Renderer3D::drawBox(14.2f, 0.8f, 2.4f, Color4(0.94f, 0.92f, 0.86f));
            glPopMatrix();
            glTranslatef(0.0f, -3.5f, 0.0f);
            Renderer3D::drawBox(4.0f, 2.8f, 3.5f, colDarkWood());
            glPopMatrix();
        }
        // Wooden Cargo Wagon with Spoked Wheels
        glPushMatrix();
        glTranslatef(-32.0f, 3.5f, 0.0f);
        Renderer3D::drawBox(18.0f, 6.0f, 10.0f, colDarkWood());
        for (float wx : { -6.5f, 6.5f }) {
            for (float wz : { -5.6f, 5.6f }) {
                glPushMatrix();
                glTranslatef(wx, -1.0f, wz);
                glRotatef(90.0f, 1, 0, 0);
                Renderer3D::drawCylinder(3.2f, 3.2f, 0.8f, 8, colWood());
                glPopMatrix();
            }
        }
        glTranslatef(0.0f, 4.0f, 0.0f);
        Renderer3D::drawCylinder(2.5f, 2.5f, 5.0f, 8, colWood());
        glPopMatrix();
        glPopMatrix(); // End Market Square

        // Central Royal Avenue Stone Fountain Plaza (X = -490, Z = 0)
        glPushMatrix();
        glTranslatef(-490.0f, 0.0f, 0.0f);
        Renderer3D::drawCylinder(14.0f, 14.5f, 1.5f, 10, colStoneDark());
        glTranslatef(0.0f, 2.0f, 0.0f);
        Renderer3D::drawCylinder(11.0f, 11.5f, 3.0f, 10, colStone());
        glTranslatef(0.0f, 1.2f, 0.0f);
        Renderer3D::drawCylinder(9.6f, 9.6f, 0.6f, 10, Color4(0.18f, 0.56f, 0.82f));
        glTranslatef(0.0f, 5.5f, 0.0f);
        Renderer3D::drawCylinder(2.2f, 1.5f, 10.0f, 8, colStone());
        glTranslatef(0.0f, 5.5f, 0.0f);
        Renderer3D::setGoldMaterial();
        Renderer3D::drawDome(1.6f, 5, 8, colGold());
        Renderer3D::resetMaterial();
        glPopMatrix();

        // 6. Upgraded Half-Timbered Medieval Tudor Houses (Clean Pitched Gables, Timber Framing & Shutters)
        auto drawTudorHouse = [](float hx, float hz, float rotY, Color4 roofCol, float /*animT*/) {
            int variant = std::abs((int)hx + (int)hz * 3) % 3;
            glPushMatrix();
            glTranslatef(hx, 0.0f, hz);
            glRotatef(rotY, 0, 1, 0);
            Renderer3D::drawContactShadow(0, 0, 19.0f, 16.0f, 0.55f);

            // Stone Plinth Foundation
            glPushMatrix();
            glTranslatef(0.0f, 1.5f, 0.0f);
            Renderer3D::drawBox(21.5f, 3.0f, 17.5f, colStoneDark());
            glPopMatrix();

            // Ground Floor: Plaster & Timber Frame
            glPushMatrix();
            glTranslatef(0.0f, 10.0f, 0.0f);
            Renderer3D::drawBox(20.0f, 16.0f, 16.0f, colPlaster());
            for (float tx : { -9.8f, 0.0f, 9.8f }) {
                for (float tz : { -7.8f, 7.8f }) {
                    glPushMatrix();
                    glTranslatef(tx, 0.0f, tz);
                    Renderer3D::drawBox(1.1f, 16.2f, 1.1f, colDarkWood());
                    glPopMatrix();
                }
            }
            // Front Door + Stone Step + Warm Doorway Awning & Lantern
            glPushMatrix();
            glTranslatef(0.0f, -3.2f, 8.2f);
            Renderer3D::drawBox(4.8f, 9.5f, 0.6f, colDarkWood());
            glTranslatef(0.0f, -4.5f, 1.2f);
            Renderer3D::drawBox(6.2f, 1.2f, 2.2f, colStone());
            glTranslatef(0.0f, 9.6f, 0.3f);
            glRotatef(-18.0f, 1, 0, 0);
            Renderer3D::drawBox(6.5f, 0.8f, 3.2f, roofCol);
            glPopMatrix();
            glPopMatrix();

            // Jettied Overhanging Second Floor (or Taller Variant 2 Townhouse)
            float upperH = (variant == 2) ? 16.5f : 13.5f;
            float upperCenterY = 18.0f + upperH * 0.5f;
            glPushMatrix();
            glTranslatef(0.0f, upperCenterY, 0.0f);
            Renderer3D::drawBox(22.8f, upperH, 18.8f, colPlaster());

            // Rich Half-Timber Framing on Front & Back Walls + Shuttered Lit Windows
            for (float side : { -9.5f, 9.5f }) {
                glPushMatrix();
                glTranslatef(0.0f, 0.0f, side);
                // Top & bottom horizontal timber rails
                Renderer3D::drawBox(23.0f, 1.1f, 0.6f, colDarkWood());
                glPushMatrix();
                glTranslatef(0.0f, upperH * 0.46f, 0.0f);
                Renderer3D::drawBox(23.2f, 1.2f, 0.7f, colDarkWood());
                glPopMatrix();
                // Vertical timber studs
                for (float vx : { -10.8f, -5.2f, 0.0f, 5.2f, 10.8f }) {
                    glPushMatrix();
                    glTranslatef(vx, 0.0f, 0.0f);
                    Renderer3D::drawBox(1.0f, upperH, 0.6f, colDarkWood());
                    glPopMatrix();
                }
                // Lit Amber Windows with Dark Timber Shutters
                for (float wx : { -6.0f, 6.0f }) {
                    glPushMatrix();
                    glTranslatef(wx, 0.8f, (side > 0 ? 0.25f : -0.25f));
                    Renderer3D::drawBox(4.2f, 4.8f, 0.5f, colWarmWindow());
                    Renderer3D::drawBox(4.8f, 0.6f, 0.7f, colDarkWood()); // Sill
                    glPopMatrix();
                }
                glPopMatrix();
            }
            // Side Timber Beams
            for (float xside : { -11.5f, 11.5f }) {
                glPushMatrix();
                glTranslatef(xside, 0.0f, 0.0f);
                Renderer3D::drawBox(0.6f, 1.1f, 19.0f, colDarkWood());
                glPopMatrix();
            }
            glPopMatrix();

            // Clean Pitched Double-Slope Gable Roof (No awkward rotated cube sticking out!)
            float eaveY = 18.0f + upperH;
            float roofH = (variant == 1) ? 12.0f : 10.5f;
            glPushMatrix();
            glTranslatef(0.0f, eaveY, 0.0f);
            // Triangular Wooden-Timbered Gable Ends (stacked stepped profile so clean from every angle!)
            for (int step = 0; step < 5; step++) {
                float frac = (float)step / 5.0f;
                float gw = 18.2f * (1.0f - frac);
                float gy = frac * roofH + 1.0f;
                glPushMatrix();
                glTranslatef(0.0f, gy, 0.0f);
                Renderer3D::drawBox(22.2f, roofH * 0.24f, gw, colPlaster());
                glPopMatrix();
            }
            // Left & Right Pitched Shingle Slopes with Overhang
            for (float side : { -1.0f, 1.0f }) {
                glPushMatrix();
                glTranslatef(0.0f, roofH * 0.52f, side * 5.6f);
                glRotatef(side * -42.0f, 1, 0, 0);
                Renderer3D::drawBox(25.2f, 1.4f, 15.2f, roofCol);
                glPopMatrix();
            }
            // Carved Dark Oak Roof Ridge Beam
            glPushMatrix();
            glTranslatef(0.0f, roofH + 0.6f, 0.0f);
            Renderer3D::drawBox(25.8f, 1.6f, 1.8f, colDarkWood());
            glPopMatrix();

            // Dormer Window (Variant 0 & 1)
            if (variant != 2) {
                glPushMatrix();
                glTranslatef(-3.5f, 3.8f, 5.8f);
                Renderer3D::drawBox(4.4f, 5.2f, 4.5f, colPlaster());
                glTranslatef(0.0f, 0.3f, 2.3f);
                Renderer3D::drawBox(2.6f, 2.6f, 0.4f, colWarmWindow());
                glTranslatef(0.0f, 2.8f, -2.1f);
                Renderer3D::drawCone(3.4f, 3.2f, 4, roofCol);
                glPopMatrix();
            }
            glPopMatrix();

            // Stone Chimney Stack with Crown Cap (lightweight smoke plumes rendered dynamically)
            glPushMatrix();
            glTranslatef(7.8f, eaveY + 4.0f, -4.2f);
            Renderer3D::drawBox(3.6f, 16.0f, 3.6f, colStoneDark());
            glPushMatrix();
            glTranslatef(0.0f, 8.2f, 0.0f);
            Renderer3D::drawBox(4.6f, 1.4f, 4.6f, colStone());
            glPopMatrix();
            glPopMatrix();

            glPopMatrix();
        };

        // --- EXPANDED RESIDENTIAL, ARTISAN & CITADEL QUARTERS (50+ HOUSES) ---
        const float animTime = 0.0f; // Unused inside static display list; animations run in drawCityBehindWallDynamic
        // 1. East Gate Urban District (Right behind Aldric's Fortress Wall: X = -365 to -430)
        drawTudorHouse(-365.0f,  -42.0f,   0.0f, colRoofTile(), animTime);
        drawTudorHouse(-365.0f,  -95.0f,   0.0f, colSlate(), animTime + 0.4f);
        drawTudorHouse(-365.0f, -145.0f, 180.0f, colRoofTile(), animTime + 0.9f);
        drawTudorHouse(-365.0f, -195.0f, 180.0f, colSlate(), animTime + 1.3f);
        drawTudorHouse(-365.0f, -235.0f,   0.0f, colRoofTile(), animTime + 0.6f);

        drawTudorHouse(-365.0f,   42.0f, 180.0f, colSlate(), animTime + 0.2f);
        drawTudorHouse(-365.0f,   95.0f,   0.0f, colRoofTile(), animTime + 0.7f);
        drawTudorHouse(-365.0f,  145.0f,   0.0f, colSlate(), animTime + 1.1f);
        drawTudorHouse(-365.0f,  195.0f, 180.0f, colRoofTile(), animTime + 1.5f);
        drawTudorHouse(-365.0f,  235.0f, 180.0f, colSlate(), animTime + 0.8f);

        // East Cross-Alley Artisan Cottages (X = -410)
        drawTudorHouse(-410.0f, -145.0f,  90.0f, colRoofTile(), animTime + 0.5f);
        drawTudorHouse(-410.0f, -195.0f,  90.0f, colSlate(), animTime + 1.2f);
        drawTudorHouse(-410.0f, -235.0f,  90.0f, colRoofTile(), animTime + 0.3f);

        drawTudorHouse(-410.0f,  145.0f, -90.0f, colSlate(), animTime + 0.9f);
        drawTudorHouse(-410.0f,  195.0f, -90.0f, colRoofTile(), animTime + 1.4f);
        drawTudorHouse(-410.0f,  235.0f, -90.0f, colSlate(), animTime + 0.4f);

        // 2. Central Residential Quarters (Flanking Cathedral & Mill: X = -455 to -565)
        drawTudorHouse(-455.0f,  -42.0f,   0.0f, colRoofTile(), animTime + 1.1f);
        drawTudorHouse(-455.0f, -145.0f, 180.0f, colRoofTile(), animTime + 0.3f);
        drawTudorHouse(-455.0f, -195.0f, 180.0f, colSlate(), animTime + 0.8f);
        drawTudorHouse(-455.0f, -235.0f,   0.0f, colRoofTile(), animTime + 1.6f);

        drawTudorHouse(-455.0f,   42.0f, 180.0f, colSlate(), animTime + 0.8f);
        drawTudorHouse(-455.0f,  105.0f,   0.0f, colRoofTile(), animTime + 1.2f);
        drawTudorHouse(-455.0f,  150.0f,   0.0f, colSlate(), animTime + 0.4f);
        drawTudorHouse(-455.0f,  195.0f, 180.0f, colRoofTile(), animTime + 1.0f);
        drawTudorHouse(-455.0f,  235.0f, 180.0f, colSlate(), animTime + 1.7f);

        drawTudorHouse(-510.0f,  -42.0f,   0.0f, colSlate(), animTime + 1.7f);
        drawTudorHouse(-510.0f, -150.0f,  90.0f, colSlate(), animTime + 0.5f);
        drawTudorHouse(-510.0f, -195.0f,  90.0f, colRoofTile(), animTime + 1.1f);
        drawTudorHouse(-510.0f, -240.0f,  90.0f, colSlate(), animTime + 0.7f);

        drawTudorHouse(-510.0f,   42.0f, 180.0f, colSlate(), animTime + 1.5f);
        drawTudorHouse(-510.0f,  150.0f, -90.0f, colRoofTile(), animTime + 0.6f);
        drawTudorHouse(-510.0f,  195.0f, -90.0f, colSlate(), animTime + 1.3f);
        drawTudorHouse(-510.0f,  240.0f, -90.0f, colRoofTile(), animTime + 0.2f);

        drawTudorHouse(-555.0f, -150.0f, 180.0f, colSlate(), animTime + 1.4f);
        drawTudorHouse(-555.0f, -200.0f, 180.0f, colRoofTile(), animTime + 0.4f);
        drawTudorHouse(-555.0f, -245.0f,   0.0f, colSlate(), animTime + 1.0f);

        drawTudorHouse(-555.0f,  150.0f,   0.0f, colRoofTile(), animTime + 0.8f);
        drawTudorHouse(-555.0f,  200.0f,   0.0f, colSlate(), animTime + 1.5f);
        drawTudorHouse(-555.0f,  245.0f, 180.0f, colRoofTile(), animTime + 0.3f);

        // 3. West Citadel Noble District & Barracks (Behind Palace Keep: X = -670 to -875)
        drawTudorHouse(-675.0f,  -45.0f,   0.0f, colSlate(), animTime + 0.5f);
        drawTudorHouse(-675.0f,  -95.0f,   0.0f, colRoofTile(), animTime + 1.2f);
        drawTudorHouse(-675.0f, -145.0f, 180.0f, colSlate(), animTime + 0.7f);
        drawTudorHouse(-675.0f, -195.0f, 180.0f, colRoofTile(), animTime + 1.4f);
        drawTudorHouse(-675.0f, -240.0f,   0.0f, colSlate(), animTime + 0.9f);

        drawTudorHouse(-675.0f,   45.0f, 180.0f, colRoofTile(), animTime + 0.3f);
        drawTudorHouse(-675.0f,   95.0f,   0.0f, colSlate(), animTime + 1.0f);
        drawTudorHouse(-675.0f,  145.0f,   0.0f, colRoofTile(), animTime + 1.6f);
        drawTudorHouse(-675.0f,  195.0f, 180.0f, colSlate(), animTime + 0.4f);
        drawTudorHouse(-675.0f,  240.0f, 180.0f, colRoofTile(), animTime + 1.1f);

        drawTudorHouse(-735.0f,  -45.0f,  90.0f, colRoofTile(), animTime + 0.8f);
        drawTudorHouse(-735.0f,  -95.0f,  90.0f, colSlate(), animTime + 1.5f);
        drawTudorHouse(-735.0f, -145.0f,  90.0f, colRoofTile(), animTime + 0.2f);
        drawTudorHouse(-735.0f, -195.0f,  90.0f, colSlate(), animTime + 0.9f);
        drawTudorHouse(-735.0f, -240.0f,  90.0f, colRoofTile(), animTime + 1.3f);

        drawTudorHouse(-735.0f,   45.0f, -90.0f, colSlate(), animTime + 0.6f);
        drawTudorHouse(-735.0f,   95.0f, -90.0f, colRoofTile(), animTime + 1.3f);
        drawTudorHouse(-735.0f,  145.0f, -90.0f, colSlate(), animTime + 0.5f);
        drawTudorHouse(-735.0f,  195.0f, -90.0f, colRoofTile(), animTime + 1.0f);
        drawTudorHouse(-735.0f,  240.0f, -90.0f, colSlate(), animTime + 1.7f);

        drawTudorHouse(-800.0f,  -45.0f,   0.0f, colSlate(), animTime + 0.4f);
        drawTudorHouse(-800.0f,  -95.0f,   0.0f, colRoofTile(), animTime + 1.1f);
        drawTudorHouse(-800.0f, -145.0f, 180.0f, colSlate(), animTime + 0.7f);
        drawTudorHouse(-800.0f, -195.0f, 180.0f, colRoofTile(), animTime + 1.4f);

        drawTudorHouse(-800.0f,   45.0f, 180.0f, colRoofTile(), animTime + 0.9f);
        drawTudorHouse(-800.0f,   95.0f,   0.0f, colSlate(), animTime + 0.2f);
        drawTudorHouse(-800.0f,  145.0f,   0.0f, colRoofTile(), animTime + 1.6f);
        drawTudorHouse(-800.0f,  195.0f, 180.0f, colSlate(), animTime + 0.8f);

        drawTudorHouse(-860.0f,  -45.0f,  90.0f, colRoofTile(), animTime + 0.6f);
        drawTudorHouse(-860.0f,  -95.0f,  90.0f, colSlate(), animTime + 1.3f);
        drawTudorHouse(-860.0f, -145.0f,  90.0f, colRoofTile(), animTime + 0.5f);

        drawTudorHouse(-860.0f,   45.0f, -90.0f, colSlate(), animTime + 1.0f);
        drawTudorHouse(-860.0f,   95.0f, -90.0f, colRoofTile(), animTime + 0.3f);
        drawTudorHouse(-860.0f,  145.0f, -90.0f, colSlate(), animTime + 1.5f);

        // 4. Expanded North, South & Western Royal Metropolis Districts (X = -370 to -1420, Z = -460 to +460)
        for (float hx : { -370.0f, -455.0f, -555.0f, -675.0f, -800.0f, -930.0f, -1060.0f, -1200.0f, -1340.0f }) {
            for (float hz : { -455.0f, -370.0f, -270.0f, 270.0f, 370.0f, 455.0f }) {
                int hHash = std::abs((int)(hx * 7 + hz * 13));
                Color4 rCol = (hHash % 2 == 0) ? colRoofTile() : colSlate();
                float rYaw = (hz < 0.0f) ? 0.0f : 180.0f;
                drawTudorHouse(hx, hz, rYaw, rCol, animTime);
            }
        }
        // Western Inner Blocks (X = -930 to -1380, Z = -220 to +220)
        for (float hx : { -930.0f, -1060.0f, -1200.0f, -1340.0f }) {
            for (float hz : { -215.0f, -115.0f, -46.0f, 46.0f, 115.0f, 215.0f }) {
                int hHash = std::abs((int)(hx * 5 + hz * 11));
                Color4 rCol = (hHash % 2 == 0) ? colSlate() : colRoofTile();
                float rYaw = (hHash % 3 == 0) ? 90.0f : ((hz < 0.0f) ? 0.0f : 180.0f);
                drawTudorHouse(hx, hz, rYaw, rCol, animTime);
            }
        }
        // Grand Imperial Fountains across the Halved Rear City
        for (float fx : { -490.0f, -960.0f }) {
            for (float fz : { -315.0f, 315.0f }) {
                glPushMatrix();
                glTranslatef(fx, 0.0f, fz);
                Renderer3D::drawCylinder(14.0f, 14.5f, 1.5f, 10, colStoneDark());
                glTranslatef(0.0f, 2.0f, 0.0f);
                Renderer3D::drawCylinder(11.0f, 11.5f, 3.0f, 10, colStone());
                glTranslatef(0.0f, 1.2f, 0.0f);
                Renderer3D::drawCylinder(9.6f, 9.6f, 0.6f, 10, Color4(0.18f, 0.56f, 0.82f));
                glTranslatef(0.0f, 5.5f, 0.0f);
                Renderer3D::drawCylinder(2.2f, 1.5f, 10.0f, 8, colStone());
                glPopMatrix();
            }
        }

        // --- 7. LUSH TREES & GARDENS INSIDE THE CITY WALLS ---
        // A. Cathedral Cloister Gardens (around Cathedral at X = -500, Z = -95)
        for (float cx : { -465.0f, -535.0f }) {
            glPushMatrix();
            glTranslatef(cx, 0.0f, -60.0f);
            Renderer3D::drawMedievalBroadleafTree(24.0f, 13.0f, colDarkWood(), Color4(0.20f, 0.45f, 0.16f));
            glPopMatrix();

            glPushMatrix();
            glTranslatef(cx, 0.0f, -135.0f);
            Renderer3D::drawMedievalBroadleafTree(22.0f, 12.0f, colDarkWood(), Color4(0.24f, 0.48f, 0.18f));
            glPopMatrix();
        }
        glPushMatrix();
        glTranslatef(-500.0f, 0.0f, -42.0f);
        Renderer3D::drawMedievalPine(26.0f, 12.0f, colDarkWood(), Color4(0.16f, 0.36f, 0.18f));
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-500.0f, 0.0f, -145.0f);
        Renderer3D::drawMedievalPine(26.0f, 12.0f, colDarkWood(), Color4(0.16f, 0.36f, 0.18f));
        glPopMatrix();
        // Cathedral hedges
        for (float hx : { -480.0f, -520.0f }) {
            glPushMatrix();
            glTranslatef(hx, 0.0f, -62.0f);
            Renderer3D::drawMedievalBush(5.0f, Color4(0.22f, 0.46f, 0.17f));
            glPopMatrix();
            glPushMatrix();
            glTranslatef(hx, 0.0f, -128.0f);
            Renderer3D::drawMedievalBush(5.0f, Color4(0.22f, 0.46f, 0.17f));
            glPopMatrix();
        }

        // B. Grand Palace Courtyard Promenade & Royal Gardens (around Keep at X = -615, Z = 0)
        for (float pz : { -36.0f, 36.0f }) {
            glPushMatrix();
            glTranslatef(-580.0f, 0.0f, pz);
            Renderer3D::drawMedievalBroadleafTree(25.0f, 14.0f, colWood(), Color4(0.22f, 0.46f, 0.16f));
            glPopMatrix();

            glPushMatrix();
            glTranslatef(-650.0f, 0.0f, pz);
            Renderer3D::drawMedievalPine(27.0f, 13.0f, colDarkWood(), Color4(0.18f, 0.38f, 0.19f));
            glPopMatrix();
        }
        // Palace entrance garden shrubs
        glPushMatrix();
        glTranslatef(-590.0f, 0.0f, -16.0f);
        Renderer3D::drawMedievalBush(6.0f, Color4(0.25f, 0.50f, 0.20f));
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-590.0f, 0.0f, 16.0f);
        Renderer3D::drawMedievalBush(6.0f, Color4(0.25f, 0.50f, 0.20f));
        glPopMatrix();

        // C. Windmill Grassy Orchard (around Windmill at X = -580, Z = 95)
        for (float wx : { -555.0f, -605.0f }) {
            glPushMatrix();
            glTranslatef(wx, 0.0f, 70.0f);
            Renderer3D::drawMedievalBroadleafTree(20.0f, 11.5f, colWood(), Color4(0.26f, 0.52f, 0.20f));
            glPopMatrix();

            glPushMatrix();
            glTranslatef(wx, 0.0f, 125.0f);
            Renderer3D::drawMedievalBroadleafTree(21.0f, 12.0f, colWood(), Color4(0.24f, 0.49f, 0.18f));
            glPopMatrix();
        }
        glPushMatrix();
        glTranslatef(-580.0f, 0.0f, 66.0f);
        Renderer3D::drawMedievalBush(6.0f, Color4(0.28f, 0.54f, 0.21f));
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-580.0f, 0.0f, 128.0f);
        Renderer3D::drawMedievalBush(6.0f, Color4(0.28f, 0.54f, 0.21f));
        glPopMatrix();

        // D. Residential Courtyard Trees throughout the City
        for (float tx : { -395.0f, -440.0f, -490.0f, -670.0f, -725.0f, -780.0f }) {
            // North Courtyards
            glPushMatrix();
            glTranslatef(tx, 0.0f, -170.0f);
            Renderer3D::drawMedievalBroadleafTree(20.0f, 11.0f, colWood(), Color4(0.23f, 0.47f, 0.17f));
            glPopMatrix();

            glPushMatrix();
            glTranslatef(tx + 8.0f, 0.0f, -162.0f);
            Renderer3D::drawMedievalBush(4.5f, Color4(0.25f, 0.48f, 0.18f));
            glPopMatrix();

            // South Courtyards
            glPushMatrix();
            glTranslatef(tx, 0.0f, 170.0f);
            Renderer3D::drawMedievalBroadleafTree(20.0f, 11.0f, colWood(), Color4(0.22f, 0.46f, 0.16f));
            glPopMatrix();

            glPushMatrix();
            glTranslatef(tx - 8.0f, 0.0f, 162.0f);
            Renderer3D::drawMedievalBush(4.5f, Color4(0.24f, 0.47f, 0.17f));
            glPopMatrix();
        }

        // Far West Courtyard Trees (near West Wall)
        for (float wz : { -75.0f, -125.0f, 75.0f, 125.0f }) {
            glPushMatrix();
            glTranslatef(-830.0f, 0.0f, wz);
            Renderer3D::drawMedievalBroadleafTree(22.0f, 12.0f, colDarkWood(), Color4(0.21f, 0.44f, 0.16f));
            glPopMatrix();
        }

        // --- 8. WROUGHT IRON STREET LANTERNS ALONG ROYAL AVENUE ---
        for (float lx = -365.0f; lx >= -1440.0f; lx -= 60.0f) {
            for (float lz : { -20.0f, 20.0f }) {
                glPushMatrix();
                glTranslatef(lx, 0.0f, lz);
                Renderer3D::drawCylinder(1.2f, 1.2f, 3.0f, 6, colStoneDark());
                glTranslatef(0.0f, 8.5f, 0.0f);
                Renderer3D::drawCylinder(0.35f, 0.25f, 14.0f, 6, colIron());
                glTranslatef(0.0f, 7.5f, 0.0f);
                Renderer3D::drawBox(1.8f, 2.6f, 1.8f, colWarmWindow());
                glTranslatef(0.0f, 1.6f, 0.0f);
                Renderer3D::drawCone(1.6f, 1.5f, 4, colIron());
                glPopMatrix();
            }
        }

        // --- 9. GRAND FORTIFIED CITY PERIMETER WALLS, BUTTRESSES & WATCHTOWERS (Halved to X = -1480, Z = +/-490) ---
        for (float wallZ : { -490.0f, 490.0f }) {
            glPushMatrix();
            glTranslatef(-910.0f, 13.0f, wallZ);
            Renderer3D::drawBox(1140.0f, 26.0f, 9.5f, colStoneDark());
            glTranslatef(0.0f, 14.0f, 0.0f);
            Renderer3D::drawBox(1140.0f, 4.2f, 11.5f, colStone());
            glPopMatrix();

            // Crenellated Merlons along North/South Walls
            for (float mx = -1460.0f; mx <= -370.0f; mx += 36.0f) {
                glPushMatrix();
                glTranslatef(mx, 31.0f, wallZ);
                Renderer3D::drawBox(16.0f, 5.5f, 6.5f, colStone());
                glPopMatrix();
            }

            // Fortified Watchtowers with Lit Slits & Waving Pennants
            for (float wx : { -350.0f, -630.0f, -910.0f, -1195.0f, -1480.0f }) {
                glPushMatrix();
                glTranslatef(wx, 23.0f, wallZ);
                Renderer3D::drawCylinder(10.5f, 9.0f, 46.0f, 10, colStoneDark());
                glPushMatrix();
                glTranslatef(0.0f, 8.0f, (wallZ < 0 ? -9.4f : 9.4f));
                Renderer3D::drawBox(1.8f, 6.0f, 0.8f, colWarmWindow());
                glPopMatrix();
                glTranslatef(0.0f, 24.0f, 0.0f);
                Renderer3D::drawCylinder(11.5f, 11.5f, 3.0f, 10, colStone());
                glTranslatef(0.0f, 3.0f, 0.0f);
                Renderer3D::drawCone(12.0f, 20.0f, 10, colSlate());
                glTranslatef(0.0f, 19.0f, 0.0f);
                Renderer3D::drawCylinder(0.35f, 0.35f, 7.0f, 6, colGold());
                glPopMatrix();
            }
        }

        // West Rear Defense Wall (X = -1480, Z from -490 to +490)
        glPushMatrix();
        glTranslatef(-1480.0f, 13.0f, 0.0f);
        Renderer3D::drawBox(9.5f, 26.0f, 980.0f, colStoneDark());
        glTranslatef(0.0f, 14.0f, 0.0f);
        Renderer3D::drawBox(11.5f, 4.2f, 980.0f, colStone());
        glPopMatrix();
        for (float mz = -465.0f; mz <= 465.0f; mz += 36.0f) {
            if (std::abs(mz) < 34.0f) continue;
            glPushMatrix();
            glTranslatef(-1480.0f, 31.0f, mz);
            Renderer3D::drawBox(6.5f, 5.5f, 16.0f, colStone());
            glPopMatrix();
        }

        // West Barbican Grand Gate Towers (Flanking Royal Avenue exit at X = -1480, Z = 0)
        for (float bz : { -24.0f, 24.0f }) {
            glPushMatrix();
            glTranslatef(-1480.0f, 26.0f, bz);
            Renderer3D::drawCylinder(12.5f, 10.5f, 52.0f, 10, colStoneDark());
            glTranslatef(0.0f, 27.0f, 0.0f);
            Renderer3D::drawCylinder(13.2f, 13.2f, 3.0f, 10, colStone());
            glTranslatef(0.0f, 3.0f, 0.0f);
            Renderer3D::drawCone(13.8f, 24.0f, 10, colSlate());
            glTranslatef(0.0f, 23.0f, 0.0f);
            Renderer3D::drawCylinder(0.4f, 0.4f, 8.0f, 6, colGold());
            glPopMatrix();
        }

        // --- 10. REALISTIC INNER-WALL RAMPART STAIRS, MILITARY TRAINING YARD, BLACKSMITH FORGE, STABLES & AQUEDUCT ---
        // A. Twin Inner-Wall Stone Rampart Staircases (X = -352, Z = +/-82) connecting City Plaza to Y=53 Battlements
        for (float side : { -1.0f, 1.0f }) {
            glPushMatrix();
            glTranslatef(-352.0f, 0.0f, side * 82.0f);
            for (int st = 0; st < 14; st++) {
                float frac = (float)st / 13.0f;
                float stepH = 3.8f + frac * 49.0f;
                float stepZ = side * (st * 2.8f);
                glPushMatrix();
                glTranslatef(0.0f, stepH * 0.5f, stepZ);
                Renderer3D::drawBox(12.0f, stepH, 3.0f, (st % 2 == 0) ? colStone() : colStoneDark());
                glPopMatrix();
            }
            glPopMatrix();
        }

        // B. Royal Military Barracks Armory & Archery/Melee Training Yard (X = -415, Z = -85)
        glPushMatrix();
        glTranslatef(-415.0f, 0.0f, -85.0f);
        // Paved drill courtyard
        Renderer3D::drawBox(44.0f, 0.8f, 38.0f, colStoneDark());
        // Timber Weapon Racks with Halberds & Broadswords
        for (float rx : { -14.0f, 14.0f }) {
            glPushMatrix();
            glTranslatef(rx, 4.5f, -12.0f);
            Renderer3D::drawBox(10.0f, 8.0f, 2.2f, colDarkWood());
            for (int w = -3; w <= 3; w += 2) {
                glPushMatrix();
                glTranslatef((float)w * 1.2f, 2.5f, 0.0f);
                Renderer3D::drawCylinder(0.22f, 0.22f, 9.5f, 5, colSteel());
                glPopMatrix();
            }
            glPopMatrix();
        }
        // 3 Straw Archery Target Butts & 2 Wooden Combat Pells (Training Dummies)
        for (int t = -1; t <= 1; t++) {
            glPushMatrix();
            glTranslatef(-12.0f + t * 12.0f, 5.5f, 10.0f);
            Renderer3D::drawCylinder(0.6f, 0.6f, 8.0f, 6, colDarkWood());
            glTranslatef(0.0f, 1.5f, 0.0f);
            Renderer3D::drawCylinder(3.2f, 3.2f, 1.4f, 10, Color4(0.86f, 0.74f, 0.36f));
            Renderer3D::drawCylinder(1.8f, 1.8f, 1.6f, 10, Color4(0.85f, 0.20f, 0.18f));
            glPopMatrix();
        }
        for (float dx : { -6.0f, 6.0f }) {
            glPushMatrix();
            glTranslatef(dx, 5.0f, -1.0f);
            Renderer3D::drawCylinder(1.1f, 1.1f, 9.0f, 8, colWood());
            Renderer3D::drawBox(5.2f, 1.0f, 1.0f, colDarkWood());
            glTranslatef(0.0f, 4.8f, 0.0f);
            Renderer3D::drawSphere(1.4f, 6, 6, Color4(0.78f, 0.68f, 0.48f));
            glPopMatrix();
        }
        glPopMatrix();

        // C. Dwarven Blacksmith Forge, Smelter Furnace & Siege Foundry (X = -415, Z = 110)
        glPushMatrix();
        glTranslatef(-415.0f, 0.0f, 110.0f);
        Renderer3D::drawBox(38.0f, 1.0f, 32.0f, colStoneDark());
        // Stone Smelter Furnace & Chimney
        glPushMatrix();
        glTranslatef(-8.0f, 9.0f, -2.0f);
        Renderer3D::drawBox(12.0f, 18.0f, 12.0f, colStoneDark());
        glTranslatef(0.0f, 12.0f, 0.0f);
        Renderer3D::drawCylinder(3.2f, 2.6f, 14.0f, 8, colStone());
        glPopMatrix();
        // Iron Anvil on Oak Stump & Water Quench Barrel
        glPushMatrix();
        glTranslatef(5.0f, 2.2f, 2.0f);
        Renderer3D::drawCylinder(2.2f, 2.4f, 4.0f, 8, colDarkWood());
        glTranslatef(0.0f, 2.6f, 0.0f);
        Renderer3D::drawBox(4.5f, 2.2f, 2.4f, colIron());
        glPopMatrix();
        glPushMatrix();
        glTranslatef(11.0f, 2.8f, -3.0f);
        Renderer3D::drawCylinder(2.2f, 2.2f, 5.2f, 8, colWood());
        glPopMatrix();
        // Stacked Iron Cannonball Pyramid
        for (int c = 0; c < 3; c++) {
            glPushMatrix();
            glTranslatef(10.0f + c * 2.4f, 1.8f, 8.0f);
            Renderer3D::drawSphere(1.6f, 6, 6, colIron());
            glPopMatrix();
        }
        glPopMatrix();

        // D. Royal Cavalry Stables & Warhorse Paddock (X = -540, Z = 112)
        glPushMatrix();
        glTranslatef(-540.0f, 0.0f, 112.0f);
        Renderer3D::drawBox(36.0f, 11.0f, 16.0f, colDarkWood());
        glPushMatrix();
        glTranslatef(0.0f, 11.5f, 0.0f);
        Renderer3D::drawBox(38.0f, 2.5f, 18.5f, colRoofTile());
        glPopMatrix();
        // Hay bales & water trough
        glPushMatrix();
        glTranslatef(-10.0f, 2.0f, 12.0f);
        Renderer3D::drawBox(8.0f, 3.2f, 3.6f, Color4(0.88f, 0.76f, 0.34f));
        glTranslatef(18.0f, -0.4f, 0.0f);
        Renderer3D::drawBox(9.0f, 2.4f, 3.4f, colWood());
        glPopMatrix();
        glPopMatrix();

        // E. Elevated Romanesque Stone Aqueduct Arcade (X = -490, Z = -255..-25)
        for (float az = -245.0f; az <= -35.0f; az += 30.0f) {
            glPushMatrix();
            glTranslatef(-490.0f, 18.0f, az);
            Renderer3D::drawBox(5.5f, 36.0f, 5.5f, colStoneDark());
            glTranslatef(0.0f, 19.0f, 15.0f);
            Renderer3D::drawBox(6.2f, 4.5f, 30.5f, colStone());
            glTranslatef(0.0f, 2.4f, 0.0f);
            Renderer3D::drawBox(3.8f, 1.0f, 30.5f, Color4(0.20f, 0.62f, 0.88f));
            glPopMatrix();
        }

        glPopMatrix();
    }

    // --- 3. 3D GOLD ORE MINE NODE ---
    static void drawOreMine(float animTime) {
        static GLuint s_mineList = 0;
        static int s_mineWallSkin = -999;
        int wallSkin = getEquippedWallSkinId();
        if (s_mineList == 0) {
            s_mineList = glGenLists(1);
        }
        glPushMatrix();
        if (s_mineList != 0) {
            if (s_mineWallSkin != wallSkin) {
                glNewList(s_mineList, GL_COMPILE);
                drawOreMineStatic();
                glEndList();
                s_mineWallSkin = wallSkin;
            }
            glCallList(s_mineList);
        } else {
            drawOreMineStatic();
        }

        // Shimmering Golden Quartz Crystal Spires (dynamic pulse)
        float pulse = 0.88f + 0.12f * std::sin(animTime * 4.0f);
        Color4 goldGlow(0.98f * pulse, 0.82f * pulse, 0.20f, 1.0f);
        Color4 goldBright(1.0f, 0.94f, 0.38f, 1.0f);

        Renderer3D::setGoldMaterial(95.0f);

        glPushMatrix();
        glTranslatef(-2.0f, 12.5f, 1.5f);
        glRotatef(12.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(25.0f, 0.0f, 1.0f, 0.0f);
        Renderer3D::drawTaperedLimb(4.2f, 3.0f, 15.0f, 6, goldGlow);
        glTranslatef(0.0f, 8.2f, 0.0f);
        Renderer3D::drawCone(3.8f, 6.5f, 6, goldBright);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(8.5f, 10.0f, -4.5f);
        glRotatef(-20.0f, 1.0f, 0.0f, 0.0f);
        Renderer3D::drawTaperedLimb(3.2f, 2.2f, 11.0f, 5, goldGlow);
        glTranslatef(0.0f, 6.0f, 0.0f);
        Renderer3D::drawCone(3.0f, 5.2f, 5, goldBright);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-8.0f, 9.0f, -6.5f);
        glRotatef(18.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::drawTaperedLimb(3.4f, 2.4f, 10.0f, 5, goldGlow);
        glTranslatef(0.0f, 5.5f, 0.0f);
        Renderer3D::drawCone(3.2f, 4.8f, 5, goldBright);
        glPopMatrix();

        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    static void drawOreMineStatic() {
        Renderer3D::drawContactShadow(0, 0, 20.0f, 20.0f, 0.55f);
        Renderer3D::drawCraggyBoulder(15.0f, 5.0f, 15.0f, 42, colStoneDark());
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(side * 11.5f, 9.5f, 0.0f);
            Renderer3D::drawCylinder(1.5f, 1.3f, 19.0f, 6, colDarkWood());
            glPopMatrix();
        }
        glPushMatrix();
        glTranslatef(0.0f, 18.5f, 0.0f);
        Renderer3D::drawCylinder(1.5f, 1.5f, 27.0f, 6, colDarkWood());
        glTranslatef(0, -3.2f, 0);
        Renderer3D::drawCylinder(3.4f, 3.4f, 1.2f, 12, colIron());
        glPopMatrix();

        // Iron Mine Cart with Freshly Dug Gold
        glPushMatrix();
        glTranslatef(7.5f, 4.2f, 8.5f);
        Renderer3D::drawBox(10.5f, 6.2f, 7.8f, colIron());
        glTranslatef(0.0f, 4.6f, 0.0f);
        Renderer3D::drawBox(8.8f, 3.2f, 6.8f, colGold());
        glPopMatrix();
    }

    // =========================================================================
    // --- LOGICAL SKELETAL KINEMATICS & ANATOMICAL RIGGING HELPERS ---
    // Coordinate convention: +X = Forward, +Y = Up, +Z = Right (-Z = Left)
    // Positive Z rotation swings downward limb FORWARD (+X).
    // Human knees bend BACKWARD (kneeAng <= 0). Human elbows bend FORWARD (elbAng >= 0).
    // =========================================================================
    struct BipedalPose {
        float hipBob;
        float torsoLean;   // Forward pitch around Z (negative leans +X forward)
        float torsoTwist;  // Yaw around Y
        float hipL, kneeL, ankleL;
        float hipR, kneeR, ankleR;
        float shPitchL, shRollL, elbL;
        float shPitchR, shRollR, elbR;
        float headPitch, headYaw, headRoll;
    };

    static BipedalPose computeBipedalPose(float animTime, float attackSwing, bool isMoving, float strideFreq = 5.5f, float hunchLean = 0.0f) {
        BipedalPose p{};
        p.headRoll = 0.0f;
        float breath = std::sin(animTime * 2.4f);

        if (isMoving) {
            float phaseL = animTime * strideFreq;
            float phaseR = phaseL + 3.14159265f;
            float sL = std::sin(phaseL), cL = std::cos(phaseL);
            float sR = std::sin(phaseR), cR = std::cos(phaseR);

            p.hipBob = std::abs(cL) * 0.55f - 0.25f;
            p.torsoLean = -6.0f - hunchLean + std::sin(phaseL * 2.0f) * 1.5f;
            p.torsoTwist = -sL * 7.5f;

            // Hip swings forward (+26) and back (-22)
            p.hipL = sL * 24.0f + 2.0f;
            p.hipR = sR * 24.0f + 2.0f;
            // Knee bends backward (<= 0) especially during forward swing phase (c > 0)
            p.kneeL = -6.0f - std::max(0.0f, cL) * 40.0f - std::max(0.0f, -sL) * 12.0f;
            p.kneeR = -6.0f - std::max(0.0f, cR) * 40.0f - std::max(0.0f, -sR) * 12.0f;
            // Ankle keeps boot relatively level on ground
            p.ankleL = std::clamp(-(p.hipL + p.kneeL) * 0.65f, -20.0f, 22.0f);
            p.ankleR = std::clamp(-(p.hipR + p.kneeR) * 0.65f, -20.0f, 22.0f);

            // Counter-swinging arms with natural elbow bend (>= 0)
            p.shPitchL = -sL * 22.0f + 8.0f;
            p.shPitchR = -sR * 22.0f + 8.0f;
            p.shRollL = -6.0f;
            p.shRollR = 6.0f;
            p.elbL = 26.0f + std::max(0.0f, -sL) * 18.0f;
            p.elbR = 26.0f + std::max(0.0f, -sR) * 18.0f;

            p.headPitch = 4.0f + hunchLean * 0.45f;
            p.headYaw = -p.torsoTwist * 0.75f;
        } else if (s_dlgPose.active) {
            // Lifelike Conversational Idle & Speaking Stance: relaxed contrapposto weight shift, open gesture arms, natural eye/head lead
            float ws = s_dlgPose.weightShift;
            float tg = s_dlgPose.talkGesture;
            p.hipBob = breath * 0.16f - std::abs(ws) * 0.12f;
            p.torsoLean = -1.5f + s_dlgPose.torsoLeanBias + breath * 1.1f;
            p.torsoTwist = s_dlgPose.torsoTwistBias + ws * 3.8f;

            p.hipL = 5.5f + ws * 2.8f;  p.kneeL = -9.0f - std::max(0.0f, -ws) * 5.0f; p.ankleL = 3.5f + breath * 0.6f;
            p.hipR = -5.5f - ws * 2.8f; p.kneeR = -9.0f - std::max(0.0f,  ws) * 5.0f; p.ankleR = 8.0f - breath * 0.6f;

            p.shPitchL = 6.0f + s_dlgPose.leftArmPitch + breath * 2.0f + tg * 14.0f;
            p.shPitchR = 5.0f + s_dlgPose.rightArmPitch - breath * 2.0f + tg * 16.0f;
            p.shRollL = -6.5f - tg * 6.5f;
            p.shRollR =  6.5f + tg * 7.5f;
            p.elbL = std::clamp(22.0f + s_dlgPose.elbowFlexL + tg * 28.0f + breath * 2.5f, 12.0f, 82.0f);
            p.elbR = std::clamp(20.0f + s_dlgPose.elbowFlexR + tg * 32.0f - breath * 2.5f, 12.0f, 82.0f);

            p.headPitch = s_dlgPose.headPitch + breath * 0.9f;
            p.headYaw = s_dlgPose.headYaw;
            p.headRoll = s_dlgPose.headRoll;
        } else {
            // Lively combat-ready idle stance: gentle weight shift, shield/weapon poise & alert gaze
            float guardSway = std::sin(animTime * 1.15f);
            p.hipBob = breath * 0.20f;
            p.torsoLean = -3.5f - hunchLean + breath * 1.4f;
            p.torsoTwist = 6.0f + guardSway * 4.2f;

            p.hipL = 9.0f + guardSway * 1.6f;  p.kneeL = -13.0f - breath * 1.5f; p.ankleL = 4.0f + breath * 1.0f;
            p.hipR = -9.0f - guardSway * 1.6f; p.kneeR = -9.0f + breath * 1.5f;  p.ankleR = 16.0f - breath * 1.0f;

            p.shPitchL = 16.0f + breath * 3.2f;
            p.shPitchR = 11.0f - breath * 3.2f + guardSway * 2.5f;
            p.shRollL = -9.0f - guardSway * 1.8f;
            p.shRollR = 9.0f + guardSway * 1.8f;
            p.elbL = 40.0f + breath * 3.6f;
            p.elbR = 34.0f + breath * 3.6f;

            p.headPitch = hunchLean * 0.35f + breath * 1.2f;
            p.headYaw = -p.torsoTwist * 0.55f + guardSway * 3.5f;
        }

        // Multi-stage fluid Attack Overlay: Smooth Windup -> Explosive Slash -> Elastic Recovery
        if (attackSwing > 0.001f) {
            float t = std::clamp(attackSwing, 0.0f, 1.0f);
            float stanceBlend = std::sin(t * 3.1415926f); // 0 at start & end -> zero snap!
            float windup = 0.0f;
            float strike = 0.0f;
            if (t < 0.28f) {
                float u = t / 0.28f;
                float smoothU = u * u * (3.0f - 2.0f * u);
                windup = smoothU;
            } else if (t < 0.62f) {
                float u = (t - 0.28f) / 0.34f;
                float smoothU = u * u * (3.0f - 2.0f * u);
                windup = 1.0f - smoothU;
                strike = std::sin(smoothU * 1.5708f);
            } else {
                float u = (t - 0.62f) / 0.38f;
                float smoothU = u * u * (3.0f - 2.0f * u);
                strike = std::cos(smoothU * 1.5708f);
            }

            // Smoothly blend into wide planted combat lunge and back out cleanly
            p.hipL = p.hipL * (1.0f - stanceBlend) + 16.0f * stanceBlend;
            p.kneeL = p.kneeL * (1.0f - stanceBlend) + (-20.0f) * stanceBlend;
            p.ankleL = p.ankleL * (1.0f - stanceBlend) + 4.0f * stanceBlend;
            p.hipR = p.hipR * (1.0f - stanceBlend) + (-16.0f) * stanceBlend;
            p.kneeR = p.kneeR * (1.0f - stanceBlend) + (-11.0f) * stanceBlend;
            p.ankleR = p.ankleR * (1.0f - stanceBlend) + 26.0f * stanceBlend;
            p.hipBob -= 0.42f * strike;

            // Torso coils back on windup, drives forward explosively on strike
            p.torsoTwist += -22.0f * windup + 28.0f * strike;
            p.torsoLean += 7.0f * windup - 18.0f * strike;

            // Right weapon arm: fluid shoulder-to-elbow arc without snapping
            float swingWeight = std::clamp(windup + strike, 0.0f, 1.0f);
            float targetPitchR = -62.0f * windup + 86.0f * strike;
            float targetRollR  = 10.0f + 18.0f * windup - 20.0f * strike;
            float targetElbR   = 32.0f + 64.0f * windup - 20.0f * strike;
            p.shPitchR = p.shPitchR * (1.0f - swingWeight) + targetPitchR;
            p.shRollR  = p.shRollR  * (1.0f - swingWeight) + targetRollR  * swingWeight;
            p.elbR     = p.elbR     * (1.0f - swingWeight) + targetElbR   * swingWeight;

            // Left off-hand balances / braces shield forward
            p.shPitchL += 15.0f * windup + 24.0f * strike;
            p.elbL = std::clamp(p.elbL + 18.0f * strike, 15.0f, 88.0f);

            p.headYaw = -p.torsoTwist * 0.78f; // Head stays focused on enemy target
        }

        return p;
    }

    static AnimePoseAngles toAnimePose(const BipedalPose& p) {
        AnimePoseAngles a;
        a.hipBob = p.hipBob;
        a.torsoLean = p.torsoLean;
        a.torsoTwist = p.torsoTwist;
        a.hipL = p.hipL; a.kneeL = p.kneeL;
        a.hipR = p.hipR; a.kneeR = p.kneeR;
        a.shPitchL = p.shPitchL; a.shRollL = p.shRollL; a.elbL = p.elbL;
        a.shPitchR = p.shPitchR; a.shRollR = p.shRollR; a.elbR = p.elbR;
        a.headYaw = p.headYaw; a.headPitch = p.headPitch; a.headRoll = p.headRoll;
        return a;
    }

    static void drawJointedLeg(
        float hipX, float hipY, float hipZ,
        float hipAng, float kneeAng, float ankleAng,
        float thighLen, float shinLen,
        float rHip, float rKnee, float rAnkle,
        const Color4& thighCol, const Color4& shinCol, const Color4& bootCol,
        bool hasKneePlate = true, bool isArmored = true
    ) {
        glPushMatrix();
        glTranslatef(hipX, hipY, hipZ);
        glRotatef(hipAng, 0, 0, 1);

        // Thigh segment from hip (0,0,0) down to knee (0,-thighLen,0)
        if (isArmored) Renderer3D::setMetalMaterial();
        else Renderer3D::setClothMaterial();
        Renderer3D::drawBoneSegment(rHip, rKnee, thighLen, 8, thighCol);

        // Knee Joint
        glTranslatef(0.0f, -thighLen, 0.0f);
        if (hasKneePlate) {
            Renderer3D::setMetalMaterial(85.0f);
            glPushMatrix();
            glTranslatef(rKnee * 0.85f, 0.0f, 0.0f);
            Renderer3D::drawSphere(rKnee * 0.82f, 5, 8, colPolishedSteel());
            glPopMatrix();
        }
        glRotatef(kneeAng, 0, 0, 1);

        // Shin / Greave segment from knee (0,0,0) down to ankle (0,-shinLen,0)
        if (isArmored) Renderer3D::setMetalMaterial();
        else Renderer3D::setLeatherMaterial();
        Renderer3D::drawBoneSegment(rKnee * 0.95f, rAnkle, shinLen, 8, shinCol);

        // Ankle & Foot / Sabaton
        glTranslatef(0.0f, -shinLen, 0.0f);
        glRotatef(ankleAng, 0, 0, 1);
        Renderer3D::setLeatherMaterial();
        glTranslatef(rAnkle * 0.85f, -0.45f, 0.0f);
        Renderer3D::drawBox(rAnkle * 2.8f, 1.1f, rAnkle * 1.9f, bootCol);
        // Armored toe cap
        if (isArmored) {
            Renderer3D::setMetalMaterial();
            glTranslatef(rAnkle * 0.85f, 0.05f, 0.0f);
            Renderer3D::drawBox(rAnkle * 1.2f, 0.95f, rAnkle * 1.7f, colPolishedSteel());
        }
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    template <typename HandDrawFn>
    static void withArticulatedArm(
        float shX, float shY, float shZ,
        float shPitchZ, float shRollX, float shYawY,
        float upperLen, float elbowAng, float foreLen,
        float rSh, float rElb, float rWrist,
        const Color4& upperCol, const Color4& foreCol, const Color4& handCol,
        bool hasPauldron, const Color4& pauldronCol, const Color4& trimCol,
        HandDrawFn&& drawInHand
    ) {
        glPushMatrix();
        glTranslatef(shX, shY, shZ);
        glRotatef(shYawY, 0, 1, 0);
        glRotatef(shRollX, 1, 0, 0);
        glRotatef(shPitchZ, 0, 0, 1);

        // Shoulder Pauldron (follows upper arm smoothly)
        if (hasPauldron) {
            Renderer3D::setMetalMaterial(80.0f);
            glPushMatrix();
            glScalef(1.1f, 0.9f, 1.15f);
            Renderer3D::drawSphere(rSh * 1.38f, 5, 8, pauldronCol);
            glPopMatrix();
            Renderer3D::setGoldMaterial();
            glPushMatrix();
            glTranslatef(0.0f, -rSh * 0.35f, (shZ >= 0 ? rSh * 0.45f : -rSh * 0.45f));
            Renderer3D::drawBox(rSh * 2.1f, 0.55f, rSh * 1.3f, trimCol);
            glPopMatrix();
            Renderer3D::resetMaterial();
        }

        // Upper Arm
        Renderer3D::drawBoneSegment(rSh, rElb, upperLen, 8, upperCol);

        // Elbow Joint (bends forward around Z)
        glTranslatef(0.0f, -upperLen, 0.0f);
        glRotatef(std::max(0.0f, elbowAng), 0, 0, 1);

        // Elbow Couter / Cap
        if (hasPauldron) {
            Renderer3D::setMetalMaterial();
            glPushMatrix();
            glTranslatef(-rElb * 0.45f, 0.0f, 0.0f);
            Renderer3D::drawSphere(rElb * 0.85f, 4, 6, colPolishedSteel());
            glPopMatrix();
        }

        // Forearm / Vambrace
        Renderer3D::drawBoneSegment(rElb * 0.95f, rWrist, foreLen, 8, foreCol);

        // Wrist & Gauntlet Hand
        glTranslatef(0.0f, -foreLen, 0.0f);
        Renderer3D::drawSphere(rWrist * 1.15f, 4, 6, handCol);

        // Weapon / Shield / Staff held in Hand!
        drawInHand();

        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    static void drawHipScabbard(float hipX, float hipY, float hipZ, bool isWeaponInside, const Color4& beltCol, const Color4& trimCol, const Color4& weaponMetal) {
        glPushMatrix();
        glTranslatef(hipX, hipY, hipZ);
        // Angled backward along flank like a medieval sword scabbard
        glRotatef(-36.0f, 0, 0, 1);
        glRotatef((hipZ < 0.0f ? -10.0f : 10.0f), 1, 0, 0);

        Renderer3D::setLeatherMaterial();
        Renderer3D::drawBox(1.15f, 11.2f, 0.72f, beltCol);
        Renderer3D::setGoldMaterial();
        // Locket & Chape Tip
        glPushMatrix();
        glTranslatef(0.0f, 5.1f, 0.0f);
        Renderer3D::drawBox(1.32f, 1.15f, 0.85f, trimCol);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, -5.6f, 0.0f);
        glRotatef(180.0f, 1, 0, 0);
        Renderer3D::drawCone(0.62f, 1.6f, 6, trimCol);
        glPopMatrix();

        // Sword hilt protruding when sheathed
        if (isWeaponInside) {
            glPushMatrix();
            glTranslatef(0.0f, 5.9f, 0.0f);
            Renderer3D::drawCylinder(0.42f, 0.42f, 4.4f, 8, trimCol);
            glTranslatef(0.0f, 1.55f, 0.0f);
            Renderer3D::setLeatherMaterial();
            Renderer3D::drawCylinder(0.44f, 0.44f, 2.5f, 6, colDarkLeather());
            glTranslatef(0.0f, 1.45f, 0.0f);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawSphere(0.85f, 6, 6, weaponMetal);
            glPopMatrix();
        }
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    // --- 4. ARTICULATED ANATOMICAL STANDARD KNIGHT ---
    static void drawKnight(float walkAnim, float attackSwing = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        glPushMatrix();
        BipedalPose p = computeBipedalPose(walkAnim, attackSwing, isMoving, 5.5f, 0.0f);
        Renderer3D::drawContactShadow(0, 0, 5.6f, 5.6f, 0.52f);
        bool isDrawn = (weaponDrawBlend >= 0.48f);
        float reachBlend = (weaponDrawBlend > 0.04f && weaponDrawBlend < 0.96f) ? std::sin(weaponDrawBlend * 3.14159f) : 0.0f;

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.08f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.24f, 0.18f, 0.14f);
        app.hairTipCol = Color4(0.38f, 0.28f, 0.20f);
        app.armorCol = colSteel();
        app.secondaryCol = colHeavyArmor();
        app.clothCol = colKnightCloth();
        app.trimCol = colGold();
        app.eyeCol = Color4(0.22f, 0.45f, 0.88f);
        app.hairStyle = 5;
        app.headgear = 1;
        app.outfitStyle = 0;
        app.pauldronStyle = 1;
        app.backProp = 1;
        app.armorMetal = true;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = (isDrawn ? p.shPitchR : (p.shPitchR * 0.45f - 6.0f)) - reachBlend * 22.0f;
        ap.shRollR  = p.shRollR - reachBlend * 42.0f;
        ap.elbR     = isDrawn ? p.elbR : (14.0f + reachBlend * 44.0f);

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                glTranslatef(0.75f, 0.6f, -1.1f);
                glRotatef(108.0f, 0, 1, 0);
                drawStyledShield(7.2f, 11.2f, 1.9f, walkAnim, colKnightCloth());
            },
            [&]() {
                if (isDrawn) {
                    glRotatef(-72.0f, 0, 0, 1);
                    drawStyledSword(14.8f, 1.50f, walkAnim);
                }
            },
            [&]() {},
            [&]() {
                drawHipScabbard(-0.6f, 6.2f, -2.1f, !isDrawn, colDarkLeather(), colGold(), colGold());
                drawArmorSkinFlourishes(12.2f, 2.2f, walkAnim);
            }
        );
        glPopMatrix();
    }

    // --- 5. ARTICULATED HEAVY GOTHIC BULWARK JUGGERNAUT ---
    static void drawHeavyKnight(float walkAnim, float attackSwing = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        glPushMatrix();
        BipedalPose p = computeBipedalPose(walkAnim, attackSwing, isMoving, 4.0f, 2.0f);
        Renderer3D::drawContactShadow(0, 0, 8.6f, 8.6f, 0.58f);
        bool isDrawn = (weaponDrawBlend >= 0.48f);
        float reachBlend = (weaponDrawBlend > 0.04f && weaponDrawBlend < 0.96f) ? std::sin(weaponDrawBlend * 3.14159f) : 0.0f;

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.28f;
        app.widthScale = 1.18f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.18f, 0.14f, 0.12f);
        app.hairTipCol = colIron();
        app.armorCol = colHeavyArmor();
        app.secondaryCol = colIron();
        app.clothCol = colBannerRed();
        app.trimCol = colGold();
        app.eyeCol = Color4(0.95f, 0.72f, 0.25f);
        app.hairStyle = 15;
        app.headgear = 2;
        app.outfitStyle = 1;
        app.pauldronStyle = 2;
        app.backProp = 1;
        app.armorMetal = true;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = (isDrawn ? p.shPitchR : p.shPitchR * 0.4f) - reachBlend * 28.0f;
        ap.shRollR  = p.shRollR - reachBlend * 35.0f;
        ap.elbR     = (isDrawn ? p.elbR : 16.0f) + reachBlend * 35.0f;
        ap.shPitchL = p.shPitchL + 22.0f;
        ap.elbL     = p.elbL + 15.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                glTranslatef(1.1f, 0.6f, -1.4f);
                glRotatef(104.0f, 0, 1, 0);
                drawStyledShield(12.2f, 17.5f, 2.6f, walkAnim, colHeavyArmor());
            },
            [&]() {
                if (isDrawn) {
                    glRotatef(-74.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.6f, 0.0f);
                    drawStyledHammer(13.8f, 0.92f, walkAnim);
                }
            },
            [&]() {},
            [&]() {
                drawHipScabbard(-0.7f, 6.2f, 2.3f, false, colDarkLeather(), colGold(), colPolishedSteel());
                if (!isDrawn) {
                    glPushMatrix();
                    glTranslatef(-1.6f, 9.6f, -1.0f);
                    glRotatef(28.0f, 0, 0, 1);
                    Renderer3D::setLeatherMaterial();
                    Renderer3D::drawCylinder(0.45f, 0.45f, 10.5f, 6, colDarkWood());
                    glTranslatef(0.0f, 4.8f, 0.0f);
                    Renderer3D::setMetalMaterial(90.0f);
                    Renderer3D::drawBox(3.0f, 2.4f, 2.4f, colSteel());
                    glPopMatrix();
                }
                drawArmorSkinFlourishes(12.5f, 2.8f, walkAnim);
            }
        );
        glPopMatrix();
    }

    // --- 6. ARTICULATED GOLD MINER ---
    static void drawMiner(float workAnim, float attackSwing = 0.0f, int oreCarried = 0, int maxBackpackCapacity = 50, bool isMoving = true) {
        glPushMatrix();
        float burden = (oreCarried > 0) ? 10.0f : 3.0f;
        BipedalPose p = computeBipedalPose(workAnim, attackSwing, isMoving, 5.2f, burden);
        Renderer3D::drawContactShadow(0, 0, 5.0f, 5.0f, 0.48f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 0.98f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.42f, 0.26f, 0.14f);
        app.hairTipCol = Color4(0.58f, 0.38f, 0.22f);
        app.armorCol = colDarkWood();
        app.secondaryCol = Color4(0.32f, 0.20f, 0.12f);
        app.clothCol = Color4(0.45f, 0.28f, 0.14f);
        app.trimCol = colGold();
        app.eyeCol = Color4(0.35f, 0.24f, 0.12f);
        app.hairStyle = 11;
        app.headgear = 0;
        app.outfitStyle = 4;
        app.pauldronStyle = 0;
        app.backProp = 0;
        app.armorMetal = false;

        AnimePoseAngles ap = toAnimePose(p);
        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, workAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {},
            [&]() {
                glRotatef(-72.0f, 0, 0, 1);
                glTranslatef(0.0f, 3.6f, 0.0f);
                drawStyledHammer(11.8f, 0.78f, workAnim, nullptr, true);
            },
            [&]() {
                // Miner Headlamp Helmet Dome & Glowing Carbide Lamp
                glPushMatrix();
                glTranslatef(-0.08f, 1.95f, 0.0f);
                Renderer3D::setLeatherMaterial();
                Renderer3D::drawDome(1.42f, 6, 10, Color4(0.55f, 0.38f, 0.22f));
                glTranslatef(1.32f, 0.12f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(0.48f, 0.62f, 0.75f, 8, colGold());
                glTranslatef(0.38f, 0.0f, 0.0f);
                Renderer3D::setEmissive(Color4(1.0f, 0.95f, 0.45f), 0.95f);
                Renderer3D::drawDome(0.46f, 4, 8, Color4(1.0f, 0.95f, 0.45f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            },
            [&]() {
                glPushMatrix();
                if (oreCarried > 0) {
                    float fillPct = std::clamp((float)oreCarried / (float)std::max(1, maxBackpackCapacity), 0.1f, 1.0f);
                    float sackR = 2.0f + 1.1f * fillPct;
                    glTranslatef(-2.1f - sackR * 0.2f, 9.8f, 0.0f);
                    Renderer3D::setLeatherMaterial();
                    Renderer3D::drawCapsule(sackR, sackR * 1.15f, 10, Color4(0.56f, 0.38f, 0.22f));
                    glTranslatef(0.2f, sackR * 0.65f, 0.0f);
                    Renderer3D::setGoldMaterial();
                    Renderer3D::drawOctahedron(sackR * 0.62f, colGold());
                } else {
                    glTranslatef(-1.85f, 9.8f, 0.0f);
                    Renderer3D::setLeatherMaterial();
                    Renderer3D::drawCapsule(1.5f, 2.8f, 8, colDarkLeather());
                }
                glPopMatrix();
            }
        );
        glPopMatrix();
    }

    // =========================================================================
    // --- LOGICAL 4-BEAT EQUINE SKELETON RIG (LIVING WARHORSE & NIGHTMARE STEED) ---
    // True anatomical hierarchy:
    //   Foreleg: Shoulder(Scapula) -> Elbow/UpperArm -> Carpus(bends BACKWARD <=0) -> Cannon -> Fetlock -> Pastern/Hoof
    //   Hindleg: Pelvis(Femur forward) -> Stifle/Gaskin(backward) -> Hock(protrudes backward, bends forward) -> Cannon -> Fetlock -> Hoof
    //   Spine/Neck/Head: Thoracic Barrel + Haunches -> Cervical Neck -> Poll -> Muzzle/Skull -> Articulated Ears
    // =========================================================================
    struct EquineGallopPose {
        float bodyBob;
        float bodyPitch;
        float neckNod;
        float headPitch;
        float tailPitch;
        float tailYaw;
        // Forelegs (Left, Right): shoulder, carpus (backward <=0), fetlock
        float fSh[2], fCarp[2], fFet[2];
        // Hindlegs (Left, Right): hip/femur, stifle, hock, fetlock
        float hHip[2], hStifle[2], hHock[2], hFet[2];
    };

    static EquineGallopPose computeEquineGallopPose(float animTime, bool isMoving) {
        EquineGallopPose g{};
        if (!isMoving) {
            float breath = std::sin(animTime * 2.2f);
            g.bodyBob = breath * 0.18f;
            g.bodyPitch = breath * 0.6f;
            g.neckNod = breath * 2.0f;
            g.headPitch = -breath * 1.5f;
            g.tailPitch = 28.0f + breath * 4.0f;
            g.tailYaw = std::sin(animTime * 1.6f) * 8.0f;
            for (int i = 0; i < 2; i++) {
                g.fSh[i] = (i == 0) ? 4.0f : -3.0f;
                g.fCarp[i] = -3.0f;
                g.fFet[i] = 4.0f;
                g.hHip[i] = (i == 0) ? 18.0f : 22.0f;
                g.hStifle[i] = -42.0f;
                g.hHock[i] = 28.0f;
                g.hFet[i] = -4.0f;
            }
            return g;
        }

        // True asymmetric 4-beat gallop phase offsets:
        // Hind Trailing (0.0), Hind Leading (1.25 rad), Fore Trailing (3.05 rad), Fore Leading (4.20 rad)
        float speed = animTime * 8.8f;
        g.bodyBob = (std::sin(speed - 0.6f) * 0.5f + 0.5f) * 2.2f;
        g.bodyPitch = std::sin(speed) * 6.5f;
        g.neckNod = -std::sin(speed - 0.4f) * 9.0f; // Head & neck counterbalance the stride
        g.headPitch = std::sin(speed - 0.4f) * 6.0f;
        g.tailPitch = 36.0f + std::sin(speed * 0.9f) * 14.0f;
        g.tailYaw = std::sin(speed * 0.5f) * 14.0f;

        const float fPhase[2] = { speed + 3.05f, speed + 4.20f };
        for (int i = 0; i < 2; i++) {
            float s = std::sin(fPhase[i]), c = std::cos(fPhase[i]);
            g.fSh[i] = s * 36.0f + 4.0f;
            // Foreleg carpus ("knee") bends BACKWARD (<= 0) sharply during forward swing!
            float lift = std::max(0.0f, c);
            g.fCarp[i] = -5.0f - lift * 66.0f;
            g.fFet[i] = 10.0f - lift * 32.0f;
        }

        const float hPhase[2] = { speed + 0.0f, speed + 1.25f };
        for (int i = 0; i < 2; i++) {
            float s = std::sin(hPhase[i]), c = std::cos(hPhase[i]);
            g.hHip[i] = 20.0f + s * 30.0f;
            // Stifle bends backward (-), Hock bends forward (+) during drive & recovery
            float gather = std::max(0.0f, s);
            g.hStifle[i] = -42.0f - gather * 18.0f + std::max(0.0f, -s) * 16.0f;
            g.hHock[i] = 28.0f + gather * 26.0f - std::max(0.0f, -c) * 14.0f;
            g.hFet[i] = -6.0f - std::max(0.0f, c) * 18.0f;
        }
        return g;
    }

    static void drawEquineSkeletonRig(
        float animTime, const EquineGallopPose& g, bool isSkeletal,
        const Color4& bodyCol, const Color4& maneCol, const Color4& bardingCol, const Color4& trimCol
    ) {
        glPushMatrix();
        glTranslatef(0.0f, g.bodyBob, 0.0f);
        glRotatef(g.bodyPitch, 0, 0, 1);

        if (isSkeletal) {
            // --- SKELETAL NIGHTMARE STEED TORSO ---
            Renderer3D::setBoneMaterial();
            // Cervical-Lumbar Spine Column
            glPushMatrix();
            glTranslatef(0.0f, 13.6f, 0.0f);
            glRotatef(-90.0f, 0, 0, 1);
            Renderer3D::drawTaperedLimb(1.1f, 1.0f, 15.8f, 8, bodyCol);
            glPopMatrix();

            // Dark Necrotic Core & Pulsing Crimson Soulfire
            glPushMatrix();
            glTranslatef(1.8f, 12.6f, 0.0f);
            float soulPulse = 0.5f + 0.35f * std::sin(animTime * 6.0f);
            Renderer3D::setCrystalMaterial(90.0f);
            Renderer3D::drawSphere(2.4f, 6, 8, Color4(0.90f, 0.12f, 0.14f, soulPulse));
            Renderer3D::resetMaterial();
            glPopMatrix();

            // Curved Ribcage Pairs
            Renderer3D::setBoneMaterial();
            for (int r = -2; r <= 2; r++) {
                float rx = (float)r * 2.1f + 1.8f;
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(rx, 13.5f, (float)s * 1.4f);
                    glRotatef((float)s * 28.0f, 1, 0, 0);
                    Renderer3D::drawBoneSegment(0.50f, 0.35f, 4.4f, 6, bodyCol);
                    glPopMatrix();
                }
            }

            // Pelvis Iliac Crest & Shoulder Scapula
            glPushMatrix();
            glTranslatef(-5.6f, 13.0f, 0.0f);
            Renderer3D::drawBox(4.2f, 2.8f, 5.4f, bodyCol);
            glPopMatrix();
            glPushMatrix();
            glTranslatef(5.6f, 13.0f, 0.0f);
            Renderer3D::drawBox(3.4f, 3.2f, 4.8f, bodyCol);
            glPopMatrix();

            // Spiked Iron War Barding & Saddle
            glPushMatrix();
            glTranslatef(-0.5f, 14.6f, 0.0f);
            Renderer3D::setMetalMaterial();
            Renderer3D::drawBox(9.2f, 3.4f, 7.6f, bardingCol);
            for (int sp = -3; sp <= 3; sp += 3) {
                for (int sz = -1; sz <= 1; sz += 2) {
                    glPushMatrix();
                    glTranslatef((float)sp, -1.0f, (float)sz * 3.9f);
                    Renderer3D::drawCone(0.5f, 1.8f, 4, trimCol);
                    glPopMatrix();
                }
            }
            Renderer3D::resetMaterial();
            glPopMatrix();
        } else {
            // --- MUSCULAR ROYAL WARHORSE TORSO ---
            Renderer3D::setLeatherMaterial();
            // Thoracic Barrel (Elliptical cross-section: deeper vertically than wide laterally)
            glPushMatrix();
            glTranslatef(1.8f, 13.4f, 0.0f);
            glRotatef(-90.0f, 0, 0, 1);
            Renderer3D::drawTaperedLimb(4.4f, 4.1f, 10.2f, 12, bodyCol);
            glPopMatrix();

            // Muscular Croup & Haunches
            glPushMatrix();
            glTranslatef(-4.6f, 13.5f, 0.0f);
            glScalef(1.15f, 0.95f, 0.95f);
            Renderer3D::drawSphere(4.45f, 6, 12, bodyCol);
            glPopMatrix();

            // Pectoral Chest Bulge
            glPushMatrix();
            glTranslatef(6.2f, 13.0f, 0.0f);
            glScalef(1.0f, 1.0f, 0.88f);
            Renderer3D::drawSphere(4.25f, 6, 12, bodyCol);
            glPopMatrix();

            // Royal Caparison Barding & Golden Hem
            Renderer3D::setClothMaterial();
            glPushMatrix();
            glTranslatef(-0.5f, 14.3f, 0.0f);
            Renderer3D::drawBox(11.2f, 4.0f, 8.6f, bardingCol);
            glTranslatef(0.0f, -1.9f, 0.0f);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawBox(11.5f, 0.55f, 8.8f, trimCol);
            Renderer3D::resetMaterial();
            glPopMatrix();

            // Deep Padded War Saddle (Pommel & Cantle)
            Renderer3D::setLeatherMaterial();
            glPushMatrix();
            glTranslatef(-0.8f, 15.8f, 0.0f);
            Renderer3D::drawBox(6.4f, 1.6f, 7.0f, colDarkLeather());
            glTranslatef(2.9f, 1.1f, 0.0f);
            Renderer3D::drawBox(1.4f, 2.0f, 4.4f, colDarkLeather());
            glTranslatef(-5.8f, 0.5f, 0.0f);
            Renderer3D::drawBox(1.5f, 2.6f, 4.8f, colDarkLeather());
            glPopMatrix();

            // Stirrup Leathers & Iron Stirrups
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(-0.4f, 15.2f, (float)s * 4.3f);
                Renderer3D::drawBoneSegment(0.28f, 0.25f, 5.2f, 6, colDarkLeather());
                glTranslatef(0.0f, -5.2f, 0.0f);
                Renderer3D::setMetalMaterial();
                Renderer3D::drawCylinder(1.2f, 1.2f, 0.5f, 8, colSteel());
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
        }

        // --- HIERARCHICAL ARCHED NECK -> POLL -> EQUINE HEAD ---
        glPushMatrix();
        glTranslatef(6.0f, 14.4f, 0.0f); // Withers pivot
        glRotatef(-50.0f + g.neckNod, 0, 0, 1); // +Y points up/forward along neck!

        if (isSkeletal) Renderer3D::setBoneMaterial();
        else Renderer3D::setLeatherMaterial();

        // Cervical Neck extending from (0,0,0) UP to (0, +8.4, 0)
        glPushMatrix();
        glTranslatef(0.0f, 8.4f, 0.0f);
        Renderer3D::drawBoneSegment(isSkeletal ? 1.8f : 2.5f, isSkeletal ? 2.4f : 3.6f, 8.4f, 10, bodyCol);
        glPopMatrix();

        // Flowing Crest Mane / Cervical Spines
        if (!isSkeletal) {
            Renderer3D::setClothMaterial();
            glPushMatrix();
            glTranslatef(-2.2f, 4.4f, 0.0f);
            Renderer3D::drawBox(1.5f, 7.8f, 1.1f, maneCol);
            glPopMatrix();
        } else {
            Renderer3D::setMetalMaterial();
            for (int v = 1; v <= 3; v++) {
                glPushMatrix();
                glTranslatef(-1.6f, (float)v * 2.1f, 0.0f);
                glRotatef(65.0f, 0, 0, 1);
                Renderer3D::drawCone(0.45f, 1.8f, 4, colIron());
                glPopMatrix();
            }
        }

        // Poll Joint (Atlanto-occipital) at top of neck -> Head angles downward naturally
        glTranslatef(0.2f, 8.4f, 0.0f);
        glRotatef(74.0f + g.headPitch, 0, 0, 1);

        // Cranium & Cheek / Jowl
        if (isSkeletal) Renderer3D::setBoneMaterial();
        else Renderer3D::setLeatherMaterial();
        Renderer3D::drawSphere(isSkeletal ? 2.1f : 2.4f, 6, 10, bodyCol);

        // Tapered Muzzle / Nasal Bridge extending downward in head frame (to -5.4)
        Renderer3D::drawBoneSegment(isSkeletal ? 1.85f : 2.25f, isSkeletal ? 1.0f : 1.35f, 5.2f, 8, bodyCol);

        // Muzzle / Nostrils / Snarling Equine Jaw
        glPushMatrix();
        glTranslatef(0.0f, -5.2f, 0.0f);
        Renderer3D::drawSphere(isSkeletal ? 1.1f : 1.38f, 5, 8, isSkeletal ? bodyCol : Color4(0.14f, 0.10f, 0.08f));
        glPopMatrix();

        // Pointed Ears
        for (int e = -1; e <= 1; e += 2) {
            glPushMatrix();
            glTranslatef(-0.9f, 1.5f, (float)e * 1.25f);
            glRotatef(22.0f, 0, 0, 1);
            glRotatef((float)e * -14.0f, 1, 0, 0);
            Renderer3D::drawCone(0.58f, 2.2f, 6, bodyCol);
            glPopMatrix();
        }

        // Steel Chamfron (Warhorse) or Burning Hellfire Eyes (Nightmare)
        if (!isSkeletal) {
            Renderer3D::setMetalMaterial(85.0f);
            glPushMatrix();
            glTranslatef(1.25f, -2.0f, 0.0f);
            Renderer3D::drawBox(0.9f, 4.2f, 2.4f, colSteel());
            glTranslatef(0.6f, 0.8f, 0.0f);
            Renderer3D::setGoldMaterial();
            glRotatef(-90.0f, 0, 0, 1);
            Renderer3D::drawCone(0.52f, 1.9f, 6, trimCol);
            glPopMatrix();
        } else {
            Renderer3D::setCrystalMaterial(95.0f);
            for (int eye = -1; eye <= 1; eye += 2) {
                glPushMatrix();
                glTranslatef(1.0f, -1.2f, (float)eye * 1.35f);
                Renderer3D::drawSphere(0.55f, 4, 6, Color4(1.0f, 0.14f, 0.14f));
                glPopMatrix();
            }
        }
        Renderer3D::resetMaterial();
        glPopMatrix(); // End Neck & Head

        // --- ARTICULATED FORELEGS (Shoulder -> Carpus -> Cannon -> Fetlock -> Hoof) ---
        for (int f = 0; f < 2; f++) {
            float fz = (f == 0) ? -2.7f : 2.7f;
            glPushMatrix();
            glTranslatef(5.2f, 12.2f, fz);
            glRotatef(g.fSh[f], 0, 0, 1);

            if (isSkeletal) Renderer3D::setBoneMaterial();
            else Renderer3D::setLeatherMaterial();
            Renderer3D::drawBoneSegment(isSkeletal ? 1.45f : 2.0f, isSkeletal ? 1.0f : 1.35f, 4.8f, 8, bodyCol);

            // Carpus ("Horse Knee") - bends BACKWARD (g.fCarp <= 0)
            glTranslatef(0.0f, -4.8f, 0.0f);
            glRotatef(g.fCarp[f], 0, 0, 1);
            Renderer3D::drawBoneSegment(isSkeletal ? 0.95f : 1.25f, isSkeletal ? 0.78f : 1.0f, 4.3f, 8, bodyCol);

            // Fetlock -> Pastern -> Hoof
            glTranslatef(0.0f, -4.3f, 0.0f);
            glRotatef(g.fFet[f], 0, 0, 1);
            Renderer3D::drawBoneSegment(isSkeletal ? 0.78f : 0.98f, isSkeletal ? 0.85f : 1.1f, 2.0f, 8, bodyCol);

            glTranslatef(0.25f, -2.0f, 0.0f);
            Renderer3D::setMetalMaterial();
            Renderer3D::drawCylinder(1.25f, 1.05f, 1.15f, 8, Color4(0.14f, 0.11f, 0.09f));
            Renderer3D::resetMaterial();
            glPopMatrix();
        }

        // --- ARTICULATED HINDLEGS (Hip -> Femur -> Stifle -> Tibia -> Hock -> Cannon -> Fetlock -> Hoof) ---
        for (int b = 0; b < 2; b++) {
            float bz = (b == 0) ? -2.85f : 2.85f;
            glPushMatrix();
            glTranslatef(-5.6f, 12.6f, bz);
            glRotatef(g.hHip[b], 0, 0, 1); // Femur angles forward-down

            if (isSkeletal) Renderer3D::setBoneMaterial();
            else Renderer3D::setLeatherMaterial();
            Renderer3D::drawBoneSegment(isSkeletal ? 1.65f : 2.35f, isSkeletal ? 1.15f : 1.65f, 4.6f, 8, bodyCol);

            // Stifle Joint -> Tibia/Gaskin (angles backward-down to Hock)
            glTranslatef(0.0f, -4.6f, 0.0f);
            glRotatef(g.hStifle[b], 0, 0, 1);
            Renderer3D::drawBoneSegment(isSkeletal ? 1.1f : 1.6f, isSkeletal ? 0.85f : 1.15f, 4.0f, 8, bodyCol);

            // Hock Joint (prominent backward heel point!) -> Hind Cannon Bone
            glTranslatef(0.0f, -4.0f, 0.0f);
            glRotatef(g.hHock[b], 0, 0, 1);
            Renderer3D::drawBoneSegment(isSkeletal ? 0.85f : 1.15f, isSkeletal ? 0.72f : 0.95f, 3.7f, 8, bodyCol);

            // Fetlock -> Pastern -> Rear Hoof
            glTranslatef(0.0f, -3.7f, 0.0f);
            glRotatef(g.hFet[b], 0, 0, 1);
            Renderer3D::drawBoneSegment(isSkeletal ? 0.72f : 0.92f, isSkeletal ? 0.82f : 1.08f, 1.8f, 8, bodyCol);

            glTranslatef(0.25f, -1.8f, 0.0f);
            Renderer3D::setMetalMaterial();
            Renderer3D::drawCylinder(1.25f, 1.05f, 1.15f, 8, Color4(0.14f, 0.11f, 0.09f));
            Renderer3D::resetMaterial();
            glPopMatrix();
        }

        // --- FLOWING TAIL ---
        glPushMatrix();
        glTranslatef(-8.6f, 13.6f, 0.0f);
        glRotatef(-g.tailPitch, 0, 0, 1);
        glRotatef(g.tailYaw, 0, 1, 0);
        Renderer3D::drawBoneSegment(1.3f, 0.45f, 9.2f, 8, maneCol);
        glPopMatrix();

        glPopMatrix(); // End Horse Body
    }

    // --- 7. ARTICULATED MOUNTED CAVALRY WARHORSE & KNIGHT ---
    static void drawMountedKnight(float gallopAnim, float attackSwing = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        glPushMatrix();
        EquineGallopPose g = computeEquineGallopPose(gallopAnim, isMoving);
        Renderer3D::drawContactShadow(0, 0, 18.0f + g.bodyBob * 0.4f, 8.5f, 0.56f);
        bool isDrawn = (weaponDrawBlend >= 0.48f);
        float reachBlend = (weaponDrawBlend > 0.04f && weaponDrawBlend < 0.96f) ? std::sin(weaponDrawBlend * 3.14159f) : 0.0f;

        // A. Articulated Royal Warhorse
        drawEquineSkeletonRig(gallopAnim, g, false, colHorse(), Color4(0.12f, 0.08f, 0.05f), colKnightCloth(), colGold());

        // B. Male Anime Cavalier seated in Saddle
        float strike = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) : 0.0f;
        glPushMatrix();
        glTranslatef(-0.8f, 15.8f + g.bodyBob * 0.75f, 0.0f);
        glRotatef(-8.0f - g.bodyPitch * 0.35f - strike * 12.0f, 0, 0, 1);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.05f;
        app.seatedOnMount = true;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.28f, 0.20f, 0.14f);
        app.hairTipCol = Color4(0.45f, 0.34f, 0.22f);
        app.armorCol = colSteel();
        app.secondaryCol = colHeavyArmor();
        app.clothCol = colKnightCloth();
        app.trimCol = colGold();
        app.eyeCol = Color4(0.20f, 0.45f, 0.85f);
        app.hairStyle = 2;
        app.headgear = 1;
        app.outfitStyle = 0;
        app.pauldronStyle = 1;
        app.backProp = 1;
        app.armorMetal = true;

        float armElevation = isDrawn ? (24.0f + strike * 45.0f) : (-4.0f - reachBlend * 24.0f);
        float armElbow = isDrawn ? (58.0f - strike * 46.0f) : (26.0f + reachBlend * 40.0f);
        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, gallopAnim, attackSwing, isMoving,
            [&]() {
                AnimePoseAngles ap;
                ap.hipL = 52.0f; ap.kneeL = -72.0f;
                ap.hipR = 52.0f; ap.kneeR = -72.0f;
                ap.shPitchL = 38.0f; ap.shRollL = -10.0f; ap.elbL = 48.0f;
                ap.shPitchR = armElevation; ap.shRollR = 8.0f - reachBlend * 26.0f; ap.elbR = armElbow;
                return ap;
            },
            [&]() {
                Renderer3D::setLeatherMaterial();
                glRotatef(-18.0f, 0, 0, 1);
                glTranslatef(3.6f, 0.6f, 0.9f);
                Renderer3D::drawBox(7.8f, 0.22f, 0.22f, colDarkLeather());
            },
            [&]() {
                if (isDrawn) {
                    glRotatef(-80.0f - strike * 6.0f, 0, 0, 1);
                    glTranslatef(0.0f, 5.2f, 0.0f);
                    drawStyledPolearm(25.0f, gallopAnim);
                }
            },
            [&]() {},
            [&]() {
                drawHipScabbard(-0.9f, 6.8f, -2.5f, !isDrawn, colDarkLeather(), colGold(), colGold());
                drawArmorSkinFlourishes(12.2f, 2.2f, gallopAnim);
            }
        );
        glPopMatrix(); // End Rider
        glPopMatrix();
    }

    // --- 8. ARTICULATED FROST MAGE ---
    static void drawFrostMage(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        BipedalPose p = computeBipedalPose(animTime, attackSwing, isMoving, 4.8f, 0.0f);
        Renderer3D::drawContactShadow(0, 0, 5.5f, 5.5f, 0.48f);

        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.04f;
        app.skinCol = Color4(0.96f, 0.86f, 0.80f);
        app.hairCol = Color4(0.68f, 0.88f, 1.0f);
        app.hairTipCol = Color4(0.32f, 0.68f, 0.96f);
        app.armorCol = colFrostRobe();
        app.secondaryCol = Color4(0.08f, 0.22f, 0.46f);
        app.clothCol = colFrostRobe();
        app.trimCol = colIceCrystal();
        app.eyeCol = Color4(0.35f, 0.88f, 1.0f);
        app.auraCol = colIceCrystal();
        app.hairStyle = 0;
        app.headgear = 11;
        app.outfitStyle = 6;
        app.pauldronStyle = 5;
        app.backProp = 9;
        app.eyeStyle = 1;
        app.armorMetal = false;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = p.shPitchR + 28.0f;
        ap.elbR = std::max(28.0f, p.elbR);
        ap.shPitchL = p.shPitchL + (attackSwing > 0.001f ? 42.0f : 12.0f);

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                if (attackSwing > 0.001f) {
                    Renderer3D::setCrystalMaterial();
                    Renderer3D::drawOctahedron(0.85f, colIceCrystal());
                }
            },
            [&]() {
                glRotatef(-45.0f, 0, 0, 1);
                glTranslatef(0.0f, 4.2f, 0.0f);
                drawStyledStaff(18.5f, animTime, attackSwing);
            },
            [&]() {},
            [&]() {}
        );
        glPopMatrix();
    }

    // --- 9. ARTICULATED SHADOW ASSASSIN ---
    static void drawAssassin(float attackSwing = 0.0f, float animTime = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        glPushMatrix();
        BipedalPose p = computeBipedalPose(animTime, attackSwing, isMoving, 7.2f, 10.0f);
        Renderer3D::drawContactShadow(0, 0, 4.6f, 4.6f, 0.48f);
        bool isDrawn = (weaponDrawBlend >= 0.48f);
        float reachBlend = (weaponDrawBlend > 0.04f && weaponDrawBlend < 0.96f) ? std::sin(weaponDrawBlend * 3.14159f) : 0.0f;

        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.02f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.12f, 0.12f, 0.16f);
        app.hairTipCol = Color4(0.45f, 0.18f, 0.24f);
        app.armorCol = colAssassin();
        app.secondaryCol = Color4(0.06f, 0.07f, 0.09f);
        app.clothCol = colAssassin();
        app.trimCol = Color4(0.88f, 0.22f, 0.28f);
        app.eyeCol = Color4(1.0f, 0.75f, 0.2f);
        app.hairStyle = 2;
        app.headgear = 11;
        app.outfitStyle = 4;
        app.pauldronStyle = 0;
        app.backProp = 1;
        app.eyeStyle = 1;
        app.armorMetal = false;

        AnimePoseAngles ap = toAnimePose(p);
        float lAtk = (attackSwing > 0.001f ? 55.0f * std::sin(attackSwing * 3.14159f) : 0.0f);
        ap.shPitchR = (isDrawn ? p.shPitchR : p.shPitchR * 0.45f) - reachBlend * 22.0f;
        ap.shPitchL = (isDrawn ? (p.shPitchL + lAtk) : (p.shPitchL * 0.45f)) - reachBlend * 22.0f;
        ap.elbR = (isDrawn ? p.elbR : 14.0f) + reachBlend * 38.0f;
        ap.elbL = (isDrawn ? p.elbL : 14.0f) + reachBlend * 38.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                if (isDrawn) {
                    glRotatef(-76.0f, 0, 0, 1);
                    drawStyledSword(8.8f, 1.0f, animTime, nullptr, true);
                }
            },
            [&]() {
                if (isDrawn) {
                    glRotatef(-76.0f, 0, 0, 1);
                    drawStyledSword(8.8f, 1.0f, animTime, nullptr, true);
                }
            },
            [&]() {},
            [&]() {
                drawHipScabbard(-0.5f, 6.2f, -1.8f, !isDrawn, colDarkLeather(), colIron(), colPolishedSteel());
                drawHipScabbard(-0.5f, 6.2f,  1.8f, !isDrawn, colDarkLeather(), colIron(), colPolishedSteel());
            }
        );
        glPopMatrix();
    }

    // --- 10. EXPLOSIVE BARREL ---
    static void drawBarrel(float animTime) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.8f, 5.8f, 0.50f);

        glTranslatef(0, 6.2f, 0);
        // Bulging stave keg
        Renderer3D::drawTaperedLimb(5.0f, 5.8f, 6.0f, 12, colWood());
        glTranslatef(0, 6.0f, 0);
        Renderer3D::drawTaperedLimb(5.8f, 5.0f, 6.0f, 12, colWood());

        // Iron Hoops
        Renderer3D::setMetalMaterial();
        Renderer3D::drawCylinder(5.85f, 5.85f, 1.4f, 12, colIron());
        Renderer3D::resetMaterial();

        // Sputtering Fuse with Spark
        glTranslatef(0, 3.5f, 0);
        Renderer3D::drawCylinder(0.45f, 0.45f, 3.5f, 6, colDarkWood());
        float sparkScale = 1.0f + 0.35f * std::sin(animTime * 16.0f);
        glTranslatef(0.8f, 2.2f, 0);
        Renderer3D::drawDome(1.5f * sparkScale, 4, 8, Color4(1.0f, 0.35f, 0.05f));
        glPopMatrix();
    }

    // --- 11. HORRIFYING UNDEAD ZOMBIE (Dark Fantasy Mesh) ---
    static void drawZombie(float walkAnim, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 4.8f, 4.8f, 0.50f);
        BipedalPose p = computeBipedalPose(walkAnim, attackSwing, isMoving, 4.6f, 16.0f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.02f;
        app.hipHunch = 14.0f;
        app.isUndead = true;
        app.skinCol = colZombieFlesh();
        app.hairCol = Color4(0.16f, 0.22f, 0.14f);
        app.hairTipCol = colZombieDarkFlesh();
        app.armorCol = colZombieCloth();
        app.secondaryCol = Color4(0.14f, 0.14f, 0.12f);
        app.clothCol = Color4(0.20f, 0.24f, 0.18f);
        app.trimCol = colBone();
        app.eyeCol = Color4(1.0f, 0.85f, 0.12f);
        app.hairStyle = 15;
        app.headgear = 0;
        app.outfitStyle = 8;
        app.pauldronStyle = 6;
        app.backProp = 1;
        app.eyeStyle = 2;
        app.armorMetal = false;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 42.0f + p.shPitchR * 0.65f;
        ap.shPitchL = 36.0f + p.shPitchL * 0.65f;
        ap.elbR = std::max(14.0f, p.elbR);
        ap.elbL = std::max(14.0f, p.elbL);

        auto drawClaws = [&]() {
            Renderer3D::setBoneMaterial();
            for (int c = -1; c <= 1; c++) {
                glPushMatrix();
                glTranslatef(0.25f, -0.25f, (float)c * 0.28f);
                glRotatef(-75.0f, 0, 0, 1);
                Renderer3D::drawCone(0.18f, 1.25f, 4, colBone());
                glPopMatrix();
            }
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            drawClaws, drawClaws, [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- 12. SKELETAL ARCHER ZOMBIE ---
    static void drawArcherZombie(float walkAnim, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 4.5f, 4.5f, 0.48f);
        BipedalPose p = computeBipedalPose(walkAnim, 0.0f, isMoving, 4.6f, 4.0f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 0.98f;
        app.hipHunch = 4.0f;
        app.isUndead = true;
        app.skinCol = colBone();
        app.hairCol = Color4(0.16f, 0.14f, 0.18f);
        app.hairTipCol = colBone();
        app.armorCol = colBone();
        app.secondaryCol = colDarkLeather();
        app.clothCol = Color4(0.16f, 0.14f, 0.18f);
        app.trimCol = Color4(0.85f, 0.18f, 0.18f);
        app.eyeCol = Color4(1.0f, 0.18f, 0.18f);
        app.hairStyle = 6;
        app.headgear = 11;
        app.outfitStyle = 8;
        app.pauldronStyle = 6;
        app.backProp = 0;
        app.eyeStyle = 2;
        app.armorMetal = false;

        float bowDraw = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 2.4f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 76.0f; ap.shRollR = 5.0f; ap.elbR = 14.0f;
        ap.shPitchL = 68.0f - bowDraw * 12.0f; ap.shRollL = -10.0f; ap.elbL = 38.0f + bowDraw * 18.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                if (attackSwing > 0.001f) {
                    glPushMatrix();
                    glRotatef(-75.0f, 0, 0, 1);
                    Renderer3D::drawBoneSegment(0.12f, 0.10f, 6.8f, 4, Color4(0.85f, 0.80f, 0.65f));
                    glPopMatrix();
                }
            },
            [&]() {
                glRotatef(12.0f, 0, 0, 1);
                glTranslatef(0.35f, 0.25f, 0.0f);
                drawStyledBow(walkAnim, attackSwing, nullptr, false, 0.85f);
            },
            [&]() {},
            [&]() {
                Renderer3D::setLeatherMaterial();
                glPushMatrix();
                glTranslatef(-1.6f, 10.6f, -0.4f);
                glRotatef(25.0f, 0, 0, 1);
                Renderer3D::drawCylinder(0.85f, 0.70f, 5.8f, 8, colDarkLeather());
                glPopMatrix();
            }
        );
        glPopMatrix();
    }

    // --- 13. MOUNTED ZOMBIE KNIGHT (Skeletal Nightmare Steed & Death Knight) ---
    static void drawMountedZombieKnight(bool isMounted, float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.08f;
        app.isUndead = true;
        app.skinCol = colZombieDarkFlesh();
        app.hairCol = Color4(0.12f, 0.12f, 0.15f);
        app.hairTipCol = colBone();
        app.armorCol = colHeavyArmor();
        app.secondaryCol = colIron();
        app.clothCol = Color4(0.22f, 0.06f, 0.08f);
        app.trimCol = colBone();
        app.eyeCol = Color4(1.0f, 0.15f, 0.15f);
        app.hairStyle = 13;
        app.headgear = 8;
        app.outfitStyle = 1;
        app.pauldronStyle = 2;
        app.backProp = 1;
        app.eyeStyle = 2;
        app.armorMetal = true;

        if (isMounted) {
            EquineGallopPose g = computeEquineGallopPose(animTime, isMoving);
            float mountLunge = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 6.5f : 0.0f;
            Renderer3D::drawContactShadow(mountLunge * 0.5f, 0, 18.0f, 8.0f, 0.55f);

            glPushMatrix();
            glTranslatef(mountLunge, 0.0f, 0.0f);
            drawEquineSkeletonRig(animTime, g, true, colBone(), Color4(0.15f, 0.18f, 0.15f), colHeavyArmor(), colIron());

            float swordSlash = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 78.0f : 0.0f;
            glPushMatrix();
            glTranslatef(-0.8f, 15.8f + g.bodyBob, 0.0f);
            glRotatef(g.bodyPitch * 0.45f + 8.0f, 0, 0, 1);

            app.seatedOnMount = true;
            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                app, animTime, attackSwing, isMoving,
                [&]() {
                    AnimePoseAngles ap;
                    ap.hipL = 52.0f; ap.kneeL = -72.0f;
                    ap.hipR = 52.0f; ap.kneeR = -72.0f;
                    ap.shPitchL = 44.0f; ap.shRollL = -10.0f; ap.elbL = 36.0f;
                    ap.shPitchR = 32.0f + swordSlash; ap.shRollR = 10.0f; ap.elbR = 42.0f - swordSlash * 0.25f;
                    return ap;
                },
                [&]() {},
                [&]() {
                    glRotatef(-58.0f, 0, 0, 1);
                    drawStyledSword(17.5f, 1.8f, animTime);
                },
                [&]() {},
                [&]() {}
            );
            glPopMatrix();
            glPopMatrix();
        } else {
            Renderer3D::drawContactShadow(0, 0, 6.5f, 6.5f, 0.55f);
            BipedalPose p = computeBipedalPose(animTime, attackSwing, isMoving, 5.2f, 2.0f);
            AnimePoseAngles ap = toAnimePose(p);
            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                app, animTime, attackSwing, isMoving, [&]() { return ap; },
                [&]() {},
                [&]() {
                    glRotatef(-58.0f, 0, 0, 1);
                    drawStyledSword(17.5f, 1.8f, animTime);
                },
                [&]() {},
                [&]() {}
            );
        }

        glPopMatrix();
    }

    // --- 14. WIZARD ZOMBIE (Wu Xing Five Elements) ---
    static void drawWizardZombie(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.8f, 5.8f, 0.50f);
        BipedalPose p = computeBipedalPose(animTime, 0.0f, isMoving, 4.2f, 3.0f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.04f;
        app.isUndead = true;
        app.skinCol = colBone();
        app.hairCol = Color4(0.18f, 0.08f, 0.26f);
        app.hairTipCol = Color4(0.88f, 0.25f, 0.98f);
        app.armorCol = colWarlockRobe();
        app.secondaryCol = Color4(0.16f, 0.05f, 0.22f);
        app.clothCol = colWarlockRobe();
        app.trimCol = colGold();
        app.eyeCol = Color4(0.92f, 0.22f, 1.0f);
        app.auraCol = Color4(0.88f, 0.25f, 0.98f);
        app.hairStyle = 10;
        app.headgear = 3;
        app.outfitStyle = 6;
        app.pauldronStyle = 5;
        app.backProp = 5;
        app.eyeStyle = 2;
        app.armorMetal = false;

        float staffCast = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 34.0f + staffCast * 42.0f + p.shPitchR * 0.35f;
        ap.elbR = 36.0f - staffCast * 18.0f;
        ap.shPitchL = 24.0f + staffCast * 55.0f + p.shPitchL * 0.35f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {},
            [&]() {
                glRotatef(-42.0f, 0, 0, 1);
                glTranslatef(0.0f, 5.2f, 0.0f);
                drawStyledStaff(18.0f, animTime, attackSwing);
            },
            [&]() {},
            [&]() {}
        );

        // 5 Orbiting Wu Xing Elemental Runes
        Color4 elemColors[5] = {
            Color4(1.0f, 0.25f, 0.05f), Color4(0.1f, 0.75f, 1.0f),
            Color4(0.8f, 0.55f, 0.25f), Color4(0.2f, 0.9f, 0.35f), Color4(0.98f, 0.88f, 0.3f)
        };
        float runeSpeedMult = (attackSwing > 0.001f) ? 5.0f : 2.4f;
        for (int i = 0; i < 5; i++) {
            float angle = (float)i / 5.0f * 2.0f * 3.14159f + animTime * runeSpeedMult;
            float rx = std::cos(angle) * (8.2f + (attackSwing > 0.001f ? 2.2f : 0.0f));
            float rz = std::sin(angle) * (8.2f + (attackSwing > 0.001f ? 2.2f : 0.0f));
            float ry = 14.5f + std::sin(animTime * 3.0f + i) * 1.6f;
            glPushMatrix();
            glTranslatef(rx, ry, rz);
            Renderer3D::setCrystalMaterial(85.0f);
            Renderer3D::drawOctahedron(1.35f, elemColors[i]);
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        glPopMatrix();
    }

    // Smooth lofted multi-ring curve helper for Xuan Yu's anatomical torso & draped garments
    static void drawXuanYuLoftedBody(const float* yRing, const float* rxRing, const float* rzRing,
        const float* cxRing, const float* bustRing, int numRings, int radialSegs, const Color4& baseCol) {
        auto evalPoint = [&](int ri, float theta, float& px, float& py, float& pz) {
            float c = std::cos(theta);
            float s = std::sin(theta);
            float bustBump = (c > 0.0f && bustRing)
                ? bustRing[ri] * std::pow(c, 1.4f) * (0.55f + 0.45f * std::pow(std::sin(theta * 2.0f), 2.0f))
                : 0.0f;
            px = cxRing[ri] + (rxRing[ri] + bustBump) * c;
            py = yRing[ri];
            pz = rzRing[ri] * s;
        };
        for (int r = 0; r < numRings - 1; ++r) {
            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= radialSegs; ++i) {
                float theta = (float)i / (float)radialSegs * 6.2831853f;
                for (int k = 0; k <= 1; ++k) {
                    int idx = r + k;
                    float px, py, pz, tpx, tpy, tpz, dpx, dpy, dpz, bpx, bpy, bpz;
                    evalPoint(idx, theta, px, py, pz);
                    evalPoint(idx, theta + 0.05f, tpx, tpy, tpz);
                    int nIdx = std::min(numRings - 1, idx + 1);
                    int pIdx = std::max(0, idx - 1);
                    evalPoint(nIdx, theta, dpx, dpy, dpz);
                    evalPoint(pIdx, theta, bpx, bpy, bpz);
                    float tx = tpx - px, ty = tpy - py, tz = tpz - pz;
                    float bx = dpx - bpx, by = dpy - bpy, bz = dpz - bpz;
                    float nx = by * tz - bz * ty;
                    float ny = bz * tx - bx * tz;
                    float nz = bx * ty - by * tx;
                    float nLen = std::sqrt(nx * nx + ny * ny + nz * nz);
                    if (nLen > 1e-5f) { nx /= nLen; ny /= nLen; nz /= nLen; }
                    else { nx = std::cos(theta); ny = 0.0f; nz = std::sin(theta); }
                    glNormal3f(nx, ny, nz);
                    glColor4f(baseCol.r, baseCol.g, baseCol.b, baseCol.a);
                    glVertex3f(px, py, pz);
                }
            }
            glEnd();
        }
    }

    // Smooth continuous silky curtain mesh for Xuan Yu's flowing honey-blonde hair (ZERO segmented sticks)
    static void drawXuanYuSilkHairCanopy(float animTime, float castBlend,
        const Color4& colBase, const Color4& colHighlight, const Color4& colInnerShadow) {
        const int V_SEGS = 16;
        const int U_SEGS = 22;
        const float maxAngle = 2.38f;

        auto hairPos = [&](float uFrac, float vFrac, float layerOffset, float& ox, float& oy, float& oz) {
            float angle = (uFrac * 2.0f - 1.0f) * maxAngle;
            float absA = std::abs(angle) / maxAngle;
            float lockShape = 0.5f + 0.5f * std::sin(uFrac * 31.4159f + 0.7f);
            float lenTotal = 12.6f - absA * 1.45f - lockShape * 1.15f;

            float crownR = 1.04f + layerOffset;
            float shoulderSpread = std::pow(std::min(1.0f, vFrac * 1.45f), 1.4f) * 0.65f;
            float waistFlare = std::pow(vFrac, 1.6f) * (1.22f + castBlend * 0.45f);
            float r = crownR + shoulderSpread + waistFlare;

            float waveX = std::sin(animTime * 2.15f - vFrac * 3.6f + uFrac * 3.1f) * (vFrac * vFrac) * (0.24f + castBlend * 0.28f);
            float waveZ = std::cos(animTime * 1.75f - vFrac * 3.1f + uFrac * 2.5f) * (vFrac * vFrac) * (0.20f + castBlend * 0.22f);
            float backSweep = -0.26f * vFrac - (vFrac * vFrac) * (0.58f + absA * 0.35f);

            ox = -0.16f - std::cos(angle) * (r * 0.78f) + backSweep + waveX;
            oy = 0.65f - vFrac * lenTotal - absA * 0.20f;
            oz = std::sin(angle) * (r * 0.98f) + waveZ;
        };

        auto renderCanopyLayer = [&](float layerOffset, bool flipNormal, const Color4& cA, const Color4& cB) {
            for (int v = 0; v < V_SEGS; ++v) {
                float v0 = (float)v / (float)V_SEGS;
                float v1 = (float)(v + 1) / (float)V_SEGS;
                glBegin(GL_QUAD_STRIP);
                for (int u = 0; u <= U_SEGS; ++u) {
                    float uf = (float)u / (float)U_SEGS;
                    float sheen = 0.5f + 0.5f * std::sin(uf * 26.0f + v0 * 1.4f);
                    float topFade = std::min(1.0f, v0 * 2.2f);
                    for (int k = 0; k <= 1; ++k) {
                        float vf = (k == 0) ? v0 : v1;
                        float px, py, pz, ux, uy, uz, vx, vy, vz;
                        hairPos(uf, vf, layerOffset, px, py, pz);
                        hairPos(std::min(1.0f, uf + 0.02f), vf, layerOffset, ux, uy, uz);
                        hairPos(uf, std::min(1.0f, vf + 0.02f), layerOffset, vx, vy, vz);
                        float tx = ux - px, ty = uy - py, tz = uz - pz;
                        float bx = vx - px, by = vy - py, bz = vz - pz;
                        float nx = by * tz - bz * ty;
                        float ny = bz * tx - bx * tz;
                        float nz = bx * ty - by * tx;
                        if (flipNormal) { nx = -nx; ny = -ny; nz = -nz; }
                        float len = std::sqrt(nx * nx + ny * ny + nz * nz);
                        if (len > 1e-5f) { nx /= len; ny /= len; nz /= len; }
                        else { nx = flipNormal ? 1.0f : -1.0f; ny = 0.0f; nz = 0.0f; }

                        float blend = sheen * (0.35f + 0.55f * (1.0f - vf * 0.35f)) * topFade;
                        Color4 col(cA.r * (1.0f - blend) + cB.r * blend,
                                   cA.g * (1.0f - blend) + cB.g * blend,
                                   cA.b * (1.0f - blend) + cB.b * blend);
                        glNormal3f(nx, ny, nz);
                        glColor4f(col.r, col.g, col.b, 1.0f);
                        glVertex3f(px, py, pz);
                    }
                }
                glEnd();
            }
        };

        renderCanopyLayer(-0.04f, true, colInnerShadow, colBase);
        renderCanopyLayer(0.03f, false, colBase, colHighlight);
    }

    // Curved silky Hime side-lock ribbon framing temple & collarbone
    static void drawXuanYuSideLock(float sideSign, float animTime, float castBlend, const Color4& colA, const Color4& colB) {
        const int SEGS = 10;
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= SEGS; ++i) {
            float t = (float)i / (float)SEGS;
            float halfW = (0.28f * std::sin(std::min(1.0f, t * 1.2f) * 2.2f + 0.4f)) * (1.0f - t * 0.78f) + 0.02f;
            float px = 0.34f + std::sin(t * 2.6f) * 0.20f - t * 0.10f;
            float py = 0.24f - t * 5.6f;
            float pz = sideSign * (0.88f - std::sin(t * 1.9f) * 0.06f + t * t * (0.24f + castBlend * 0.14f))
                     + std::sin(animTime * 2.3f - t * 2.8f + sideSign) * t * 0.10f;
            Color4 col(colA.r * (1.0f - t * 0.35f) + colB.r * (t * 0.35f),
                       colA.g * (1.0f - t * 0.35f) + colB.g * (t * 0.35f),
                       colA.b * (1.0f - t * 0.35f) + colB.b * (t * 0.35f));
            glNormal3f(0.55f, 0.08f, sideSign * 0.82f);
            glColor4f(col.r, col.g, col.b, 1.0f);
            glVertex3f(px - halfW, py, pz);
            glVertex3f(px + halfW, py, pz - sideSign * 0.05f);
        }
        glEnd();
    }

    // Tailored golden-crimson curved skirt talisman panel
    static void drawXuanYuSkirtApron(float widthTop, float widthMid, float length, float curveArch,
        const Color4& colGold, const Color4& colBorder, const Color4& colDarkLin) {
        const int ROWS = 4;
        float rowY[5] = { 0.0f, -length * 0.28f, -length * 0.62f, -length * 0.84f, -length };
        float rowW[5] = { widthTop, widthMid * 0.94f, widthMid, widthMid * 0.62f, 0.02f };
        float rowX[5] = { 0.0f, curveArch * 0.55f, curveArch, curveArch * 0.96f, curveArch * 0.88f };

        for (int r = 0; r < ROWS; ++r) {
            glBegin(GL_QUAD_STRIP);
            for (int c = -2; c <= 2; ++c) {
                float u = (float)c * 0.5f;
                for (int k = 0; k <= 1; ++k) {
                    int ri = r + k;
                    float z = u * rowW[ri];
                    float x = rowX[ri] - (u * u) * 0.14f;
                    bool isRim = (std::abs(c) == 2 || ri >= 3);
                    const Color4& col = isRim ? colBorder : colGold;
                    glNormal3f(0.95f, 0.06f, u * 0.30f);
                    glColor4f(col.r, col.g, col.b, 1.0f);
                    glVertex3f(x + 0.03f, rowY[ri], z);
                }
            }
            glEnd();
            glBegin(GL_QUAD_STRIP);
            for (int c = 2; c >= -2; --c) {
                float u = (float)c * 0.5f;
                for (int k = 0; k <= 1; ++k) {
                    int ri = r + k;
                    float z = u * rowW[ri];
                    float x = rowX[ri] - (u * u) * 0.14f;
                    glNormal3f(-0.95f, -0.05f, -u * 0.25f);
                    glColor4f(colDarkLin.r, colDarkLin.g, colDarkLin.b, 1.0f);
                    glVertex3f(x - 0.02f, rowY[ri], z);
                }
            }
            glEnd();
        }
        Renderer3D::setClothMaterial();
        for (int g = 0; g < 3; ++g) {
            float gy = -length * (0.20f + (float)g * 0.21f);
            float gx = curveArch * (0.78f + (float)g * 0.08f) + 0.045f;
            glPushMatrix();
            glTranslatef(gx, gy, 0.0f);
            Renderer3D::drawBox(0.03f, 0.09f, widthMid * 0.55f, colBorder);
            Renderer3D::drawBox(0.03f, length * 0.14f, 0.07f, colBorder);
            glPopMatrix();
        }
        Renderer3D::setGoldMaterial(62.0f);
    }

    // --- MINI-BOSS: ZOMBIE QUEEN (DAOIST ZOMBIE EMPRESS XUAN YU) ---
    // Faithful sculptural anime 3D sovereign model matching Reference Artwork 1:
    // - Smooth continuous silky golden-blonde hair curtain, feathered arched bangs & soft hime locks
    // - Sculpted anatomical female torso & sloping shoulders wrapped in seamless X-halter gold-red sashes
    // - Open fanned golden Daoist diadem crown over exposed blonde hair + hanging center forehead talisman
    // - Expressive warm amber anime eyes & gentle porcelain V-chin facial proportions
    // - Prayer Mudra palms clasped in stillness -> smooth Taiji Seal Qi Invocation & Crescent Waves
    static void drawZombieQueen(float animTime, float castAnim = 0.0f, float attackSwing = 0.0f, bool isMoving = true, bool isAllied = false) {
        glPushMatrix();
        const VrmSlot xSlot = isAllied ? VrmSlot::XuanYuAllied : VrmSlot::XuanYu;
        if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(xSlot)) {
            Renderer3D::drawContactShadow(0, 0, 8.2f, 8.2f, 0.50f);
            float strideFreq = isAllied ? 5.6f : 5.0f;
            BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, strideFreq, isAllied ? 1.5f : 3.5f);
            float breathe = std::sin(animTime * 2.4f);
            float hoverY = 0.0f;

            // Distinct Regal Movement Animation for BOTH Forms (smooth stride/glide, proper backward knee flex <= 0, forward lean < 0)
            if (isMoving) {
                float phaseL = animTime * strideFreq;
                float phaseR = phaseL + 3.14159265f;
                float sL = std::sin(phaseL), sR = std::sin(phaseR);
                float cL = std::cos(phaseL), cR = std::cos(phaseR);
                if (isAllied) {
                    // Redeemed Celestial Empress: Buoyant Sky-Dance Glide + Airy Ribbon Arm Flow
                    hoverY        = 0.85f + 0.42f * std::sin(animTime * 4.6f) + bp.hipBob * 0.45f;
                    bp.torsoLean  = -11.5f + std::sin(phaseL * 2.0f) * 1.8f;
                    bp.torsoTwist = -sL * 9.0f;
                    bp.hipL       =  sL * 22.0f + 4.0f;
                    bp.hipR       =  sR * 22.0f + 4.0f;
                    bp.kneeL      = -10.0f - std::max(0.0f, cL) * 34.0f;
                    bp.kneeR      = -10.0f - std::max(0.0f, cR) * 34.0f;
                    bp.shPitchL   = -sL * 26.0f + 4.0f;
                    bp.shPitchR   = -sR * 26.0f + 4.0f;
                    bp.shRollL    = -13.0f - std::cos(animTime * 3.2f) * 3.5f;
                    bp.shRollR    =  13.0f + std::cos(animTime * 3.2f) * 3.5f;
                    bp.elbL       =  24.0f + std::max(0.0f, -sL) * 20.0f;
                    bp.elbR       =  24.0f + std::max(0.0f, -sR) * 20.0f;
                    bp.headPitch  =  3.5f;
                    bp.headYaw    = -bp.torsoTwist * 0.78f;
                    bp.headRoll   =  std::sin(animTime * 2.3f) * 3.0f;
                } else {
                    // Undead Sovereign Xuan Yu: Predatory Crimson-Qi Floating Stride + Swept Claws/Sleeves
                    hoverY        = 0.58f + 0.34f * std::sin(animTime * 4.0f) + bp.hipBob * 0.40f;
                    bp.torsoLean  = -13.5f + std::sin(phaseL * 2.0f) * 2.0f;
                    bp.torsoTwist = -sL * 8.0f;
                    bp.hipL       =  sL * 26.0f + 2.0f;
                    bp.hipR       =  sR * 26.0f + 2.0f;
                    bp.kneeL      = -8.0f - std::max(0.0f, cL) * 38.0f - std::max(0.0f, -sL) * 10.0f;
                    bp.kneeR      = -8.0f - std::max(0.0f, cR) * 38.0f - std::max(0.0f, -sR) * 10.0f;
                    bp.shPitchL   = -12.0f - sL * 22.0f;
                    bp.shPitchR   = -12.0f - sR * 22.0f;
                    bp.shRollL    = -11.0f;
                    bp.shRollR    =  11.0f;
                    bp.elbL       =  30.0f + std::max(0.0f, -sL) * 18.0f;
                    bp.elbR       =  30.0f + std::max(0.0f, -sR) * 18.0f;
                    bp.headPitch  =  5.0f;
                    bp.headYaw    = -bp.torsoTwist * 0.75f;
                    bp.headRoll   = -std::sin(animTime * 2.0f) * 2.5f;
                }
            } else {
                // Imperial Sovereign / Celestial Qi Graceful Hovering Idle Animation (No stiff T-pose!)
                float qSway   = std::sin(animTime * 1.65f);
                float qBreath = std::sin(animTime * 2.45f);
                hoverY        = (isAllied ? 0.85f : 0.62f) + 0.38f * qBreath;
                bp.torsoLean  = -5.5f + qBreath * 2.2f;
                bp.torsoTwist =  qSway * 8.5f;
                bp.hipL       =  11.0f + qSway * 4.0f;
                bp.hipR       = -10.0f - qSway * 4.0f;
                bp.kneeL      = -18.0f - qBreath * 3.5f;
                bp.kneeR      = -24.0f + qBreath * 3.5f;
                bp.shPitchL   =  18.0f + qBreath * 6.5f;
                bp.shPitchR   =  32.0f - qBreath * 6.5f;
                bp.shRollL    = -9.0f - qSway * 3.5f;
                bp.shRollR    =  9.0f + qSway * 3.5f;
                bp.elbL       =  54.0f + qBreath * 8.0f;
                bp.elbR       =  62.0f - qBreath * 8.0f;
                bp.headYaw    = -bp.torsoTwist * 0.55f + std::sin(animTime * 1.25f) * 5.0f;
                bp.headPitch  =  3.0f + qBreath * 1.5f;
                bp.headRoll   =  4.0f * qSway;
            }

            // Qi Invocation / Spell-Cast & Attack Overlay (works fluidly both standing and moving)
            float castEnv = std::clamp(castAnim, 0.0f, 1.0f);
            float atkEnv  = (attackSwing > 0.001f) ? std::sin(std::clamp(attackSwing, 0.0f, 1.0f) * 3.14159265f) : 0.0f;
            float shPitchL = bp.shPitchL + castEnv * 34.0f + atkEnv * 22.0f;
            float shPitchR = bp.shPitchR + castEnv * 34.0f + atkEnv * 54.0f;
            float shRollL  = bp.shRollL - castEnv * 14.0f;
            float shRollR  = bp.shRollR + castEnv * 14.0f + atkEnv * 16.0f;
            float elbL     = std::clamp(bp.elbL + castEnv * 28.0f, 14.0f, 92.0f);
            float elbR     = std::clamp(bp.elbR + castEnv * 28.0f + atkEnv * 36.0f, 14.0f, 96.0f);
            hoverY        += castEnv * 0.85f;

            VrmBoneMat34 M[(int)AnimeBodyPart::Count];
            GlbCharacterRegistry::buildPoseMatrices(
                *VM,
                bp.torsoTwist, bp.torsoLean,
                bp.headYaw, bp.headPitch, bp.headRoll,
                shPitchL, shRollL, elbL,
                shPitchR, shRollR, elbR,
                bp.hipL, bp.kneeL, bp.hipR, bp.kneeR, M, 1.0f);

            float expr[(int)VrmExpr::Count]{};
            expr[(int)VrmExpr::Blink] = (std::fmod(animTime, 3.8f) > 3.65f) ? 1.0f : 0.0f;
            expr[(int)VrmExpr::Angry] = std::clamp(atkEnv * 1.0f + (isAllied ? 0.0f : 0.30f), 0.0f, 1.0f);
            expr[(int)VrmExpr::Happy] = isAllied ? 0.42f : 0.0f;

            glPushMatrix();
            glTranslatef(0.0f, std::max(0.0f, hoverY), 0.0f);
            glScalef(1.06f, 1.06f, 1.06f);
            Renderer3D::setMaterial(0.12f, 0.12f, 0.12f, 16.0f);
            GlbCharacterRegistry::instance().drawVrmSlotSkinned(xSlot, M, expr, 0.0f, animTime);
            glPopMatrix();

            // Orbiting Imperial Arcane Grimoire (Spellbook) beside Allied Empress Xuan Yu
            if (isAllied) {
                glPushMatrix();
                float bookBob = std::sin(animTime * 2.8f) * 0.42f;
                glTranslatef(3.8f, 9.8f + hoverY + bookBob, 2.2f);
                glRotatef(-22.0f + std::sin(animTime * 1.9f) * 6.0f, 0.0f, 1.0f, 0.0f);
                glRotatef(26.0f, 1.0f, 0.0f, 0.0f);
                Renderer3D::setCrystalMaterial(90.0f);
                Color4 coverCol(0.14f, 0.44f, 0.92f);
                Color4 goldRim(0.96f, 0.80f, 0.28f);
                Color4 pageCol(0.86f, 0.96f, 1.00f);
                // Left & Right open Grimoire covers + glowing parchment leaves
                glPushMatrix();
                glRotatef(28.0f, 0.0f, 0.0f, 1.0f);
                glTranslatef(-0.85f, 0.0f, 0.0f);
                Renderer3D::drawBox(1.55f, 0.14f, 2.15f, coverCol);
                glTranslatef(0.0f, 0.11f, 0.0f);
                Renderer3D::setEmissive(Color4(0.32f, 0.82f, 1.00f), 0.45f);
                Renderer3D::drawBox(1.36f, 0.08f, 1.92f, pageCol);
                Renderer3D::clearEmissive();
                glPopMatrix();
                glPushMatrix();
                glRotatef(-28.0f, 0.0f, 0.0f, 1.0f);
                glTranslatef(0.85f, 0.0f, 0.0f);
                Renderer3D::drawBox(1.55f, 0.14f, 2.15f, coverCol);
                glTranslatef(0.0f, 0.11f, 0.0f);
                Renderer3D::setEmissive(Color4(0.32f, 0.82f, 1.00f), 0.45f);
                Renderer3D::drawBox(1.36f, 0.08f, 1.92f, pageCol);
                Renderer3D::clearEmissive();
                glPopMatrix();
                Renderer3D::drawBox(0.30f, 0.22f, 2.22f, goldRim);
                Renderer3D::setEmissive(goldRim, 0.65f);
                glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
                Renderer3D::drawTorus(1.85f, 0.06f, 8, 20, goldRim);
                Renderer3D::clearEmissive();
                Renderer3D::resetMaterial();
                glPopMatrix();
            }

            // Imperial Qi / Azure Spirit Aura Halo
            glPushMatrix();
            glTranslatef(0.0f, 0.35f, 0.0f);
            glRotatef(animTime * (isMoving ? 82.0f : 48.0f), 0.0f, 1.0f, 0.0f);
            Color4 auraCol = isAllied ? Color4(0.18f, 0.68f, 1.00f, 0.55f) : Color4(0.95f, 0.72f, 0.20f, 0.55f);
            Renderer3D::setEmissive(auraCol, isAllied ? 0.85f : 0.70f);
            Renderer3D::drawTorus(8.4f + (isMoving ? 0.45f * std::sin(animTime * 6.0f) : 0.0f), 0.22f, 18, 8, auraCol);
            Renderer3D::clearEmissive();
            glPopMatrix();

            glPopMatrix();
            return;
        }

        float burstCast = std::max(
            (castAnim > 0.001f) ? std::sin(std::min(1.0f, castAnim) * 3.14159f) : 0.0f,
            (attackSwing > 0.001f) ? std::sin(std::min(1.0f, attackSwing) * 3.14159f) : 0.0f
        );
        float idleFlourish = std::max(0.0f, std::sin(animTime * 0.78f)) * 0.45f;
        float castBlend = std::min(1.0f, std::max(burstCast, idleFlourish));
        float moveWeight = isMoving ? 1.0f : 0.42f;

        Renderer3D::drawContactShadow(0, 0, 4.6f, 4.6f, 0.36f);
        glPushMatrix();
        glTranslatef(0.0f, 0.05f, 0.0f);
        float sealPulse = 0.82f + 0.18f * std::sin(animTime * 3.5f);
        Renderer3D::setCrystalMaterial(85.0f);
        Color4 ringGlow = isAllied ? Color4(0.18f, 0.78f, 1.0f, (0.42f + castBlend * 0.30f) * sealPulse)
                                   : Color4(0.92f, 0.15f, 0.22f, (0.38f + castBlend * 0.30f) * sealPulse);
        Renderer3D::drawTorus(4.0f + castBlend * 0.35f, 0.09f, 12, 28, ringGlow);
        Renderer3D::resetMaterial();
        glPopMatrix();

        float floatBob = 0.85f + std::sin(animTime * 2.3f) * 0.48f + castBlend * 0.32f;
        float floatSwayZ = std::cos(animTime * 1.15f) * 0.25f * moveWeight;
        float floatPitchZ = (isMoving ? -2.8f : 0.0f) + std::sin(animTime * 2.0f) * 1.4f;
        glTranslatef(0.0f, floatBob, floatSwayZ);
        glRotatef(floatPitchZ, 0, 0, 1);
        glRotatef(std::sin(animTime * 1.5f) * 1.8f, 1, 0, 0);

        Color4 colSkin(0.86f, 0.72f, 0.63f);
        Color4 colSkinShadow(0.75f, 0.59f, 0.51f);
        Color4 colBlush(0.88f, 0.60f, 0.58f);
        Color4 colHair(0.72f, 0.53f, 0.29f);
        Color4 colHairLight(0.83f, 0.65f, 0.36f);
        Color4 colHairShadow(0.54f, 0.37f, 0.18f);
        Color4 colGold = isAllied ? Color4(0.90f, 0.76f, 0.30f) : Color4(0.84f, 0.62f, 0.18f);
        Color4 colGoldBright = isAllied ? Color4(0.96f, 0.86f, 0.44f) : Color4(0.92f, 0.72f, 0.24f);
        // Redeemed Allied Outfit: Royal Sapphire & Pearl-White Silk replacing Undead Crimson & Dark Shorts
        Color4 colRedSilk = isAllied ? Color4(0.14f, 0.46f, 0.90f) : Color4(0.58f, 0.11f, 0.14f);
        Color4 colCrimson = isAllied ? Color4(0.20f, 0.75f, 1.0f)  : Color4(0.86f, 0.14f, 0.22f);
        Color4 colCrimsonTip = isAllied ? Color4(0.76f, 0.96f, 1.0f) : Color4(0.96f, 0.44f, 0.48f);
        Color4 colShorts = isAllied ? Color4(0.92f, 0.95f, 0.99f) : Color4(0.11f, 0.11f, 0.14f);
        Color4 colEyeAmber = isAllied ? Color4(0.24f, 0.66f, 0.96f) : Color4(0.68f, 0.46f, 0.12f);

        // If Allied Kingdom General: Add shimmering Royal Azure-Gold Shoulder Mantle & Celestial Lotus Halo behind back
        if (isAllied) {
            glPushMatrix();
            glTranslatef(-1.45f, 11.4f, 0.0f);
            float capeFlutter = std::sin(animTime * 2.8f) * 5.0f;
            glRotatef(18.0f + capeFlutter, 0, 0, 1);
            Renderer3D::setClothMaterial();
            glPushMatrix();
            glScalef(0.22f, 4.6f, 1.85f);
            Renderer3D::drawBox(1.0f, 1.0f, 1.0f, Color4(0.12f, 0.36f, 0.82f));
            glPopMatrix();
            glPushMatrix();
            glTranslatef(-0.18f, 2.2f, 0.0f);
            Renderer3D::setCrystalMaterial(90.0f);
            Renderer3D::drawTorus(1.85f, 0.09f, 10, 24, Color4(0.96f, 0.82f, 0.32f, 0.90f));
            Renderer3D::resetMaterial();
            glPopMatrix();
            glPopMatrix();
        }

        // 1. Twin Swirling Translucent Blood-Red Crescent Qi Ribbons around ankles & calves
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glDepthMask(GL_FALSE);
        for (int r = 0; r < 2; ++r) {
            glPushMatrix();
            float ringY = 1.65f + (float)r * 2.25f + std::sin(animTime * 2.9f + (float)r * 1.7f) * 0.35f;
            glTranslatef(0.0f, ringY, 0.0f);
            glRotatef(animTime * (r == 0 ? 110.0f : -130.0f) + castBlend * 65.0f, 0, 1, 0);
            glRotatef(r == 0 ? 22.0f : -24.0f, 1, 0, 0);
            glRotatef(r == 0 ? -12.0f : 14.0f, 0, 0, 1);

            const int SEGS = 32;
            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= SEGS; ++i) {
                float u = (float)i / (float)SEGS;
                float a = u * 4.05f;
                float rad = 3.95f + std::sin(u * 3.14159f) * (0.55f + castBlend * 0.35f);
                float halfW = std::sin(u * 3.14159f) * 0.38f + 0.02f;
                float cx = std::cos(a) * rad;
                float cz = std::sin(a) * rad;
                float alpha = (0.26f + 0.58f * std::sin(u * 3.14159f)) * (0.85f + 0.25f * castBlend);
                glColor4f(colCrimson.r, colCrimson.g, colCrimson.b, alpha);
                glVertex3f(cx, halfW, cz);
                glColor4f(colCrimsonTip.r, colCrimsonTip.g, colCrimsonTip.b, alpha * 0.45f);
                glVertex3f(cx * 0.93f, -halfW, cz * 0.93f);
            }
            glEnd();
            glBegin(GL_QUAD_STRIP);
            for (int i = 0; i <= SEGS; ++i) {
                float u = (float)i / (float)SEGS;
                float a = u * 3.65f + 0.14f;
                float rad = 3.90f + std::sin(u * 3.14159f) * 0.48f;
                float halfW = std::sin(u * 3.14159f) * 0.11f + 0.01f;
                float cx = std::cos(a) * rad;
                float cz = std::sin(a) * rad;
                float alpha = 0.55f + 0.38f * std::sin(u * 3.14159f);
                glColor4f(1.0f, 0.85f, 0.80f, alpha);
                glVertex3f(cx, halfW, cz);
                glColor4f(colCrimson.r, colCrimson.g + 0.08f, colCrimson.b, alpha * 0.8f);
                glVertex3f(cx * 0.96f, -halfW, cz * 0.96f);
            }
            glEnd();
            glPopMatrix();
        }
        glDepthMask(GL_TRUE);
        glEnable(GL_LIGHTING);

        // 2. Female GLB Anime Sovereign Rig (Empress Xuan Yu: Long Silky Blonde Hair + X-Halter Gold/Red Top + Black Shorts + Daoist Diadem Crown)
        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.06f;
        app.isUndead = !isAllied;
        app.isBoss = true;
        app.isWuVillage = true;
        app.skinCol = colSkin;
        app.hairCol = colHair;
        app.hairTipCol = colHairLight;
        app.armorCol = colRedSilk;
        app.secondaryCol = colShorts;
        app.clothCol = colRedSilk;
        app.trimCol = colGoldBright;
        app.eyeCol = colEyeAmber;
        app.auraCol = colCrimson;
        app.hairStyle = 0;
        app.headgear = 0;
        app.outfitStyle = 6;
        app.pauldronStyle = 5;
        app.backProp = isAllied ? 9 : 0;
        app.eyeStyle = 0;
        app.armorMetal = false;
        app.bareArms = !isAllied;
        app.bareLegs = !isAllied;
        app.customHair = true;
        app.customHeadgear = true;
        app.customOutfit = !isAllied;
        app.armTalismanBands = !isAllied;

        AnimePoseAngles ap;
        ap.hipBob = std::sin(animTime * 2.2f) * 0.14f;
        ap.torsoTwist = std::sin(animTime * 1.45f) * -3.0f;
        ap.torsoLean = std::sin(animTime * 2.4f) * 1.0f;
        ap.hipL = 2.0f + std::sin(animTime * 2.2f) * (2.0f + castBlend * 2.2f);
        ap.kneeL = -5.0f - std::abs(ap.hipL) * 0.3f;
        ap.hipR = 9.0f + std::sin(animTime * 2.2f + 1.8f) * (2.2f + castBlend * 2.0f);
        ap.kneeR = -14.0f - std::abs(ap.hipR) * 0.35f;
        float shLift = castBlend * 24.0f + std::sin(animTime * 2.5f) * 1.8f + (s_dlgPose.active ? (s_dlgPose.talkGesture * 14.0f + s_dlgPose.rightArmPitch * 0.40f) : 0.0f);
        float elOpen = castBlend * 28.0f + (s_dlgPose.active ? s_dlgPose.talkGesture * 22.0f : 0.0f);
        // Natural open silhouette pose matching reference artwork (gracefully lowered outward-forward arms)
        ap.shPitchL = 10.0f + shLift * 0.72f; ap.shRollL = -16.0f; ap.elbL = std::max(14.0f, 22.0f + elOpen * 0.5f);
        ap.shPitchR = 10.0f + shLift * 0.72f; ap.shRollR =  16.0f; ap.elbR = std::max(14.0f, 22.0f + elOpen * 0.5f);
        ap.headYaw = s_dlgPose.active ? s_dlgPose.headYaw : (std::sin(animTime * 0.95f) * 4.5f);
        ap.headPitch = s_dlgPose.active ? s_dlgPose.headPitch : 0.0f;
        ap.headRoll = s_dlgPose.active ? s_dlgPose.headRoll : (std::sin(animTime * 1.45f) * 2.5f);

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, false, [&]() { return ap; },
            [&]() {}, [&]() {},
            [&]() {
                // Silky Honey-Blonde Hair Canopy + Bangs + Hime Side-Locks + Dark Lashes + Fanned Golden Crown + Talisman
                glPushMatrix();
                glTranslatef(-0.08f, 1.15f, 0.0f);

                // Expressive subtle dark eyelashes & warm amber pupils flush on the girl GLB face
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(0.90f, -0.10f, (float)s * 0.31f);
                    Renderer3D::setClothMaterial();
                    Renderer3D::drawBox(0.03f, 0.14f, 0.17f, Color4(0.28f, 0.20f, 0.14f)); // Soft dark lash frame
                    glTranslatef(0.015f, -0.02f, 0.0f);
                    Renderer3D::drawBox(0.025f, 0.10f, 0.12f, colEyeAmber);
                    glPopMatrix();
                }

                Renderer3D::setClothMaterial();
                // Full honey-blonde cranial cap covering crown, hairline, temples & behind-ears completely (zero bald spots!)
                glPushMatrix();
                glTranslatef(-0.18f, 0.22f, 0.0f);
                glScalef(1.06f, 0.94f, 1.06f);
                Renderer3D::drawSphere(0.98f, 12, 14, colHair);
                glPopMatrix();
                // Nape & behind-ear volume so 3/4 and side views show solid silky hair
                glPushMatrix();
                glTranslatef(-0.36f, -0.22f, 0.0f);
                glScalef(0.92f, 0.88f, 1.02f);
                Renderer3D::drawSphere(0.94f, 10, 12, colHair);
                glPopMatrix();

                glPushMatrix();
                glTranslatef(0.02f, 0.22f, 0.0f);
                glScalef(0.86f, 0.86f, 0.88f);
                drawXuanYuSilkHairCanopy(animTime, castBlend, colHair, colHairLight, colHairShadow);
                drawXuanYuSideLock(-1.0f, animTime, castBlend, colHair, colHairLight);
                drawXuanYuSideLock(+1.0f, animTime, castBlend, colHair, colHairLight);

                // Lush full feathered straight golden bangs across entire forehead & temples
                for (int b = -5; b <= 5; ++b) {
                    if (b == 0) continue;
                    glPushMatrix();
                    float zOff = (float)b * 0.17f;
                    float xOff = 0.92f - std::abs(b) * 0.07f;
                    glTranslatef(xOff, 0.28f, zOff);
                    glRotatef(12.0f + (float)b * 2.0f, 0, 0, 1);
                    glRotatef(180.0f, 1, 0, 0);
                    Renderer3D::drawCone(0.18f, 0.90f, 6, (b % 2 == 0) ? colHair : colHairLight);
                    glPopMatrix();
                }
                // Temple-to-ear hair drape locks covering sides of skull cleanly
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(0.24f, -0.05f, (float)s * 0.96f);
                    glRotatef((float)s * 6.0f, 1, 0, 0);
                    Renderer3D::drawTaperedLimb(0.16f, 0.26f, 1.45f, 7, colHair);
                    glPopMatrix();
                }
                glPopMatrix();

                // Open Fanned Golden Imperial Daoist Diadem Crown over exposed anime face & hair
                Renderer3D::setGoldMaterial(68.0f);
                glPushMatrix();
                glTranslatef(-0.06f, 0.80f, 0.0f);

                const float crownBandY[3]  = { -0.05f, 0.06f, 0.18f };
                const float crownBandRx[3] = { 0.84f, 0.87f, 0.89f };
                const float crownBandRz[3] = { 0.88f, 0.91f, 0.93f };
                const float crownBandCx[3] = { 0.0f, 0.0f, 0.0f };
                drawXuanYuLoftedBody(crownBandY, crownBandRx, crownBandRz, crownBandCx, nullptr, 3, 20, colGold);

                for (int sp = -3; sp <= 3; ++sp) {
                    glPushMatrix();
                    float ang = (float)sp * 19.0f;
                    float absSp = (float)std::abs(sp);
                    float bladeH = (sp == 0) ? 1.24f : ((absSp == 1) ? 0.92f : ((absSp == 2) ? 0.76f : 0.62f));
                    float bladeW = (sp == 0) ? 0.32f : 0.24f;
                    glRotatef(ang, 0, 1, 0);
                    glRotatef(-8.0f, 0, 0, 1);
                    glTranslatef(0.88f, 0.14f, 0.0f);

                    glBegin(GL_QUAD_STRIP);
                    glNormal3f(1.0f, 0.0f, 0.0f);
                    glColor4f(colGoldBright.r, colGoldBright.g, colGoldBright.b, 1.0f);
                    glVertex3f(0.03f, 0.0f, -bladeW * 0.45f);
                    glVertex3f(0.03f, 0.0f,  bladeW * 0.45f);
                    glVertex3f(0.03f, bladeH * 0.72f, -bladeW * 0.55f);
                    glVertex3f(0.03f, bladeH * 0.72f,  bladeW * 0.55f);
                    glVertex3f(0.03f, bladeH, -0.02f);
                    glVertex3f(0.03f, bladeH,  0.02f);
                    glEnd();
                    glBegin(GL_QUAD_STRIP);
                    glNormal3f(-1.0f, 0.0f, 0.0f);
                    glColor4f(colGold.r * 0.75f, colGold.g * 0.75f, colGold.b * 0.75f, 1.0f);
                    glVertex3f(-0.02f, 0.0f,  bladeW * 0.45f);
                    glVertex3f(-0.02f, 0.0f, -bladeW * 0.45f);
                    glVertex3f(-0.02f, bladeH * 0.72f,  bladeW * 0.55f);
                    glVertex3f(-0.02f, bladeH * 0.72f, -bladeW * 0.55f);
                    glVertex3f(-0.02f, bladeH,  0.02f);
                    glVertex3f(-0.02f, bladeH, -0.02f);
                    glEnd();

                    Renderer3D::setClothMaterial();
                    glPushMatrix();
                    glTranslatef(0.045f, bladeH * 0.44f, 0.0f);
                    Renderer3D::drawBox(0.02f, bladeH * 0.52f, 0.05f, colRedSilk);
                    glTranslatef(0.0f, bladeH * 0.08f, 0.0f);
                    Renderer3D::drawBox(0.02f, 0.05f, bladeW * 0.46f, colRedSilk);
                    glPopMatrix();
                    Renderer3D::setGoldMaterial(68.0f);
                    glPopMatrix();
                }

                for (int w = -1; w <= 1; w += 2) {
                    glPushMatrix();
                    glTranslatef(0.16f, 0.12f, (float)w * 0.90f);
                    glRotatef((float)w * 32.0f, 1, 0, 0);
                    glRotatef(-10.0f, 0, 0, 1);
                    glBegin(GL_QUAD_STRIP);
                    glNormal3f(0.4f, 0.2f, (float)w * 0.9f);
                    glColor4f(colGoldBright.r, colGoldBright.g, colGoldBright.b, 1.0f);
                    glVertex3f(-0.16f, 0.0f, 0.0f);
                    glVertex3f( 0.16f, 0.0f, 0.0f);
                    glVertex3f(-0.10f, 0.68f, (float)w * 0.04f);
                    glVertex3f( 0.10f, 0.68f, (float)w * 0.04f);
                    glVertex3f( 0.0f,  1.15f, (float)w * 0.02f);
                    glVertex3f( 0.01f, 1.15f, (float)w * 0.02f);
                    glEnd();
                    glPopMatrix();
                }

                // Hanging Central Golden-Paper Forehead Talisman
                glPushMatrix();
                glTranslatef(0.92f, -0.32f, 0.0f);
                glRotatef(std::sin(animTime * 2.4f) * 1.8f, 0, 0, 1);
                Renderer3D::drawBox(0.04f, 0.80f, 0.23f, colGoldBright);
                Renderer3D::setClothMaterial();
                glTranslatef(0.025f, 0.0f, 0.0f);
                Renderer3D::drawBox(0.02f, 0.62f, 0.055f, colRedSilk);
                glTranslatef(0.0f, 0.14f, 0.0f);
                Renderer3D::drawBox(0.02f, 0.045f, 0.13f, colRedSilk);
                glTranslatef(0.0f, -0.26f, 0.0f);
                Renderer3D::drawBox(0.02f, 0.045f, 0.13f, colRedSilk);
                glPopMatrix();

                Renderer3D::resetMaterial();
                glPopMatrix(); // End Crown
                glPopMatrix(); // End HeadCenter
            },
            [&]() {
                // Anchored cleanly to actual Female GLB Torso & Hip frame (full modest silk coverage matching photo!)
                if (!isAllied) {
                    // 1. Tailored Seamless Golden Silk X-Halter Bodice wrapping cleanly from underbust up to halter neck!
                    Renderer3D::setClothMaterial();
                    const float topY[6]    = { 10.55f, 10.95f, 11.42f, 11.90f, 12.42f, 13.02f };
                    const float topRx[6]   = {  0.78f,  0.90f,  1.15f,  1.18f,  0.86f,  0.58f };
                    const float topRz[6]   = {  0.92f,  1.04f,  1.16f,  1.19f,  0.89f,  0.60f };
                    const float topCx[6]   = {  0.28f,  0.24f,  0.25f,  0.20f,  0.14f,  0.10f };
                    const float topBust[6] = {  0.04f,  0.10f,  0.16f,  0.14f,  0.04f,  0.00f };
                    drawXuanYuLoftedBody(topY, topRx, topRz, topCx, topBust, 6, 18, colGold);

                    // Crimson-gold V-pointed Underbust Waistband framing bottom of halter top
                    glPushMatrix();
                    glTranslatef(0.27f, 10.60f, 0.0f);
                    glScalef(0.86f, 1.0f, 1.00f);
                    Renderer3D::drawCylinder(0.95f, 0.97f, 0.22f, 16, colRedSilk);
                    Renderer3D::drawCylinder(0.965f, 0.985f, 0.09f, 16, colGoldBright);
                    glPopMatrix();

                    // Continuous Crimson X-Halter Calligraphy Ribbons hugging flush along slope from neck to underbust
                    for (int s = -1; s <= 1; s += 2) {
                        glPushMatrix();
                        glTranslatef(0.88f, 12.02f, (float)s * 0.20f);
                        glRotatef((float)s * 34.0f, 1, 0, 0);
                        glRotatef(+24.0f, 0, 0, 1); // Tilts top BACKWARD along chest-to-neck slope!
                        Renderer3D::drawBox(0.14f, 2.35f, 0.15f, colRedSilk);
                        glPopMatrix();
                    }
                    // Halter Neck Collar Trim
                    glPushMatrix();
                    glTranslatef(0.10f, 13.00f, 0.0f);
                    Renderer3D::drawCylinder(0.58f, 0.64f, 0.20f, 14, colRedSilk);
                    Renderer3D::drawCylinder(0.595f, 0.655f, 0.08f, 14, colGoldBright);
                    glPopMatrix();

                    // 2. Solid Opaque Fitted Black Shorts completely enclosing pelvis, glutes & hips (zero skin bleed!)
                    Renderer3D::setClothMaterial();
                    const float shY[4]  = { 7.22f, 7.66f, 8.10f, 8.56f };
                    const float shRx[4] = { 0.78f, 0.84f, 0.90f, 0.92f };
                    const float shRz[4] = { 1.52f, 1.48f, 1.48f, 1.42f };
                    const float shCx[4] = { -0.02f, -0.06f, -0.12f, -0.14f };
                    drawXuanYuLoftedBody(shY, shRx, shRz, shCx, nullptr, 4, 18, colShorts);

                    // 3. Flush V-Dipped Golden-Red Waist Belt over top rim of black shorts
                    Renderer3D::setGoldMaterial(40.0f);
                    glPushMatrix();
                    glTranslatef(-0.14f, 8.42f, 0.0f);
                    glScalef(0.95f, 1.0f, 1.44f);
                    Renderer3D::drawCylinder(0.98f, 0.96f, 0.34f, 16, colGold);
                    Renderer3D::drawCylinder(1.00f, 0.98f, 0.11f, 16, colRedSilk);
                    glPopMatrix();
                    // Flush Crimson-Gold Waist Flank Ribbons hugging the hip-to-waist contour cleanly
                    for (int s = -1; s <= 1; s += 2) {
                        glPushMatrix();
                        glTranslatef(0.24f, 8.76f, (float)s * 0.72f);
                        glRotatef((float)s * -42.0f, 1, 0, 0);
                        glRotatef(18.0f, 0, 0, 1);
                        Renderer3D::drawBox(0.24f, 0.12f, 0.92f, colRedSilk);
                        Renderer3D::drawBox(0.26f, 0.05f, 0.92f, colGoldBright);
                        glPopMatrix();
                    }
                    // Center Front Inverted Triangular Golden-Red Belt Buckle
                    glPushMatrix();
                    glTranslatef(0.76f, 8.28f, 0.0f);
                    Renderer3D::drawBox(0.16f, 0.46f, 0.56f, colGoldBright);
                    Renderer3D::drawBox(0.18f, 0.30f, 0.38f, colRedSilk);
                    glPopMatrix();
                }

                // 4. Draped Pointed Golden Center Talisman Apron + Flared Side Hip Plates (at ACTUAL hipY = 8.20f!)
                float frontWave = 4.0f + std::sin(animTime * 2.6f) * 2.5f + castBlend * 6.0f;
                glPushMatrix();
                glTranslatef(0.76f, 8.20f, 0.0f);
                glRotatef(frontWave, 0, 0, 1);
                drawXuanYuSkirtApron(0.58f, 0.76f, 3.95f, 0.14f, colGold, colRedSilk, Color4(0.24f, 0.10f, 0.08f));
                glPopMatrix();

                for (int s = -1; s <= 1; s += 2) {
                    float sideFlutter = std::sin(animTime * 2.4f + (float)s * 0.9f) * (2.0f + castBlend * 3.5f);
                    glPushMatrix();
                    glTranslatef(-0.12f, 8.25f, (float)s * 1.38f);
                    glRotatef((float)s * 90.0f, 0, 1, 0);
                    glRotatef(14.0f + castBlend * 4.0f + sideFlutter * (float)s, 0, 0, 1);
                    drawXuanYuSkirtApron(0.84f, 1.04f, 3.05f, 0.16f, colGold, colRedSilk, Color4(0.22f, 0.09f, 0.07f));
                    glPopMatrix();
                }

                if (burstCast > 0.08f) {
                    glPushMatrix();
                    glTranslatef(2.45f + burstCast * 0.55f, 11.2f + std::sin(animTime * 4.0f) * 0.15f, 0.0f);
                    glRotatef(90.0f, 0, 0, 1);
                    glRotatef(animTime * 110.0f, 0, 1, 0);
                    float qSz = burstCast * 0.92f;
                    Renderer3D::setCrystalMaterial(105.0f);
                    Renderer3D::drawOctahedron(qSz * 0.72f, colCrimsonTip);
                    Renderer3D::drawTorus(qSz * 1.45f, 0.06f, 8, 20, Color4(0.98f, 0.78f, 0.24f, 0.85f));
                    for (int t = 0; t < 4; ++t) {
                        glPushMatrix();
                        glRotatef((float)t * 90.0f + animTime * 75.0f, 0, 1, 0);
                        glTranslatef(qSz * 1.55f, 0.0f, 0.0f);
                        Renderer3D::drawBox(0.16f, 0.48f, 0.06f, colGold);
                        glPopMatrix();
                    }
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
            }
        );
        glPopMatrix(); // End Zombie Queen
    }

    // --- SUMMONED MUTANT: UNDEAD BULWARK TITAN (HP 2000, DMG 100) ---
    static void drawZombieTank(float animTime, float swing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 6.2f, 6.2f, 0.55f);
        BipedalPose p = computeBipedalPose(animTime, swing, isMoving, 4.0f, 8.0f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.24f;
        app.widthScale = 1.18f;
        app.hipHunch = 8.0f;
        app.isUndead = true;
        app.skinCol = Color4(0.18f, 0.24f, 0.16f);
        app.hairCol = Color4(0.14f, 0.14f, 0.16f);
        app.hairTipCol = Color4(0.85f, 0.15f, 0.15f);
        app.armorCol = Color4(0.24f, 0.25f, 0.28f);
        app.secondaryCol = Color4(0.16f, 0.16f, 0.18f);
        app.clothCol = Color4(0.22f, 0.12f, 0.12f);
        app.trimCol = Color4(0.85f, 0.15f, 0.15f);
        app.eyeCol = Color4(1.0f, 0.15f, 0.15f);
        app.auraCol = Color4(0.85f, 0.15f, 0.15f);
        app.hairStyle = 15;
        app.headgear = 9;
        app.outfitStyle = 1;
        app.pauldronStyle = 2;
        app.backProp = 8;
        app.eyeStyle = 2;
        app.armorMetal = true;

        float slam = (swing > 0.001f) ? std::sin(swing * 3.14159f) * 78.0f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 18.0f + slam + p.shPitchR * 0.55f;
        ap.shPitchL = 18.0f + slam + p.shPitchL * 0.55f;

        auto drawIronFist = [&]() {
            Renderer3D::setMetalMaterial();
            Renderer3D::drawBox(1.15f, 1.25f, 1.15f, Color4(0.24f, 0.25f, 0.28f));
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, swing, isMoving, [&]() { return ap; },
            drawIronFist, drawIronFist, [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- SUMMONED MUTANT: PHANTOM GHOUL SPRINTER (FAST SPRINT, DMG 100) ---
    static void drawZombieSprint(float animTime, float swing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 4.2f, 4.2f, 0.40f);
        BipedalPose p = computeBipedalPose(animTime, swing, isMoving, 11.5f, 6.0f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 0.96f;
        app.hipHunch = 12.0f;
        app.isUndead = true;
        app.skinCol = Color4(0.25f, 0.38f, 0.32f);
        app.hairCol = Color4(0.08f, 0.08f, 0.10f);
        app.hairTipCol = Color4(0.95f, 0.20f, 0.20f);
        app.armorCol = Color4(0.12f, 0.14f, 0.18f);
        app.secondaryCol = Color4(0.08f, 0.09f, 0.12f);
        app.clothCol = Color4(0.14f, 0.14f, 0.18f);
        app.trimCol = Color4(0.95f, 0.2f, 0.2f);
        app.eyeCol = Color4(1.0f, 0.3f, 0.2f);
        app.hairStyle = 10;
        app.headgear = 0;
        app.outfitStyle = 8;
        app.pauldronStyle = 0;
        app.backProp = 0;
        app.eyeStyle = 2;
        app.armorMetal = false;

        float clawSlash = (swing > 0.001f) ? std::sin(swing * 3.14159f) * 68.0f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 38.0f + clawSlash + p.shPitchR * 0.65f;
        ap.shPitchL = 38.0f + clawSlash + p.shPitchL * 0.65f;
        ap.elbR = 36.0f - clawSlash * 0.25f;
        ap.elbL = 36.0f - clawSlash * 0.25f;

        auto drawClaw = [&]() {
            Renderer3D::setBoneMaterial();
            for (int c = -1; c <= 1; c += 2) {
                glPushMatrix();
                glTranslatef(0.10f, -0.55f, (float)c * 0.18f);
                glRotatef(-105.0f, 0, 0, 1);
                Renderer3D::drawCone(0.16f, 1.45f, 4, Color4(0.88f, 0.18f, 0.18f));
                glPopMatrix();
            }
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, swing, isMoving, [&]() { return ap; },
            drawClaw, drawClaw, [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- SUMMONED MUTANT: CURSED BONE SNIPER (RANGE 320, DMG 100) ---
    static void drawZombieSniper(float animTime, float swing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 4.5f, 4.5f, 0.42f);
        BipedalPose p = computeBipedalPose(animTime, 0.0f, isMoving, 4.2f, 3.0f);

        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.00f;
        app.isUndead = true;
        app.skinCol = Color4(0.82f, 0.80f, 0.72f);
        app.hairCol = Color4(0.18f, 0.14f, 0.22f);
        app.hairTipCol = Color4(0.85f, 0.15f, 1.0f);
        app.armorCol = Color4(0.18f, 0.14f, 0.22f);
        app.secondaryCol = colDarkLeather();
        app.clothCol = Color4(0.18f, 0.14f, 0.22f);
        app.trimCol = Color4(0.95f, 0.85f, 0.3f);
        app.eyeCol = Color4(0.85f, 0.15f, 1.0f);
        app.auraCol = Color4(0.85f, 0.15f, 1.0f);
        app.hairStyle = 2;
        app.headgear = 9;
        app.outfitStyle = 4;
        app.pauldronStyle = 5;
        app.backProp = 1;
        app.eyeStyle = 4;
        app.armorMetal = false;

        float bowDraw = (swing > 0.001f) ? std::sin(swing * 3.14159f) * 2.5f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 78.0f; ap.shRollR = 5.0f; ap.elbR = 14.0f;
        ap.shPitchL = 68.0f - bowDraw * 12.0f; ap.shRollL = -10.0f; ap.elbL = 40.0f + bowDraw * 18.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, swing, isMoving, [&]() { return ap; },
            [&]() {},
            [&]() {
                glRotatef(12.0f, 0, 0, 1);
                glTranslatef(0.35f, 0.25f, 0.0f);
                drawStyledBow(animTime, swing, nullptr, false, 0.92f);
            },
            [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- 16. PALADIN CRUSADER (HOLY RADIANCE AOE HEAL & UNDEAD SMITE) ---
    static void drawPaladin(float walkAnim, float attackSwing = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 6.2f, 6.2f, 0.52f);
        bool isDrawn = (weaponDrawBlend >= 0.48f);
        float reachBlend = (weaponDrawBlend > 0.04f && weaponDrawBlend < 0.96f) ? std::sin(weaponDrawBlend * 3.14159f) : 0.0f;

        glPushMatrix();
        glTranslatef(0, 0.12f, 0);
        float auraPulse = 0.8f + 0.2f * std::sin(walkAnim * 4.0f);
        Renderer3D::setGoldMaterial(70.0f);
        Renderer3D::drawTorus(8.5f, 0.25f, 12, 20, Color4(1.0f, 0.88f, 0.3f, 0.5f * auraPulse));
        Renderer3D::resetMaterial();
        glPopMatrix();

        BipedalPose p = computeBipedalPose(walkAnim, attackSwing, isMoving, 5.2f, 2.0f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.14f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.92f, 0.78f, 0.44f);
        app.hairTipCol = colBrightGold();
        app.armorCol = colSteel();
        app.secondaryCol = colGold();
        app.clothCol = Color4(0.95f, 0.95f, 0.98f);
        app.trimCol = colBrightGold();
        app.eyeCol = Color4(0.2f, 0.45f, 0.85f);
        app.auraCol = colBrightGold();
        app.hairStyle = 6;
        app.headgear = 13;
        app.outfitStyle = 10;
        app.pauldronStyle = 3;
        app.backProp = 2;
        app.armorMetal = true;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = (isDrawn ? (24.0f + p.shPitchR) : (p.shPitchR * 0.4f - 6.0f)) - reachBlend * 24.0f;
        ap.shRollR  = p.shRollR - reachBlend * 38.0f;
        ap.elbR     = (isDrawn ? p.elbR : 14.0f) + reachBlend * 40.0f;
        ap.shPitchL = 22.0f + p.shPitchL;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                glTranslatef(0.9f, 0.6f, -1.2f);
                glRotatef(108.0f, 0, 1, 0);
                drawStyledShield(7.2f, 10.8f, 1.8f, walkAnim, Color4(0.95f, 0.95f, 0.98f));
            },
            [&]() {
                if (isDrawn) {
                    glRotatef(-48.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.5f, 0.0f);
                    drawStyledHammer(15.5f, 0.90f, walkAnim);
                }
            },
            [&]() {
                glTranslatef(0.0f, 2.8f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawTorus(1.8f, 0.22f, 8, 16, colBrightGold());
            },
            [&]() {
                drawHipScabbard(-0.6f, 6.6f, -2.4f, !isDrawn, colDarkLeather(), colGold(), colBrightGold());
                drawArmorSkinFlourishes(12.2f, 2.4f, walkAnim);
            }
        );
        glPopMatrix();
    }

    // --- 17. GREEK PYROMANCER (GREEK FIRE CONE & LINGERING GROUND BURN HAZARD) ---
    static void drawPyromancer(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.0f, 5.0f, 0.48f);
        BipedalPose p = computeBipedalPose(animTime, 0.0f, isMoving, 4.8f, 2.0f);

        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.02f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.86f, 0.26f, 0.14f);
        app.hairTipCol = Color4(1.0f, 0.65f, 0.16f);
        app.armorCol = Color4(0.65f, 0.15f, 0.12f);
        app.secondaryCol = Color4(0.32f, 0.08f, 0.06f);
        app.clothCol = Color4(0.65f, 0.15f, 0.12f);
        app.trimCol = colGold();
        app.eyeCol = Color4(0.95f, 0.45f, 0.1f);
        app.auraCol = Color4(1.0f, 0.45f, 0.05f);
        app.hairStyle = 1;
        app.headgear = 3;
        app.outfitStyle = 5;
        app.pauldronStyle = 4;
        app.backProp = 1;
        app.eyeStyle = 1;
        app.armorMetal = false;

        float castBoost = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 48.0f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 32.0f + castBoost + p.shPitchR * 0.4f;
        ap.elbR = 38.0f - castBoost * 0.3f;
        ap.shPitchL = 18.0f + castBoost * 0.8f + p.shPitchL * 0.4f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                Renderer3D::setEmissive(Color4(1.0f, 0.45f, 0.05f), 0.8f);
                Renderer3D::drawSphere(0.75f, 6, 6, Color4(1.0f, 0.55f, 0.12f));
                Renderer3D::clearEmissive();
            },
            [&]() {
                glRotatef(-40.0f, 0, 0, 1);
                glTranslatef(0.0f, 4.8f, 0.0f);
                drawStyledStaff(18.0f, animTime, attackSwing, nullptr, true);
            },
            [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- 18. ROYAL STANDARD BEARER (WAR BANNER & ARMY MORALE AURA) ---
    static void drawStandardBearer(float walkAnim, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.8f, 5.8f, 0.50f);

        glPushMatrix();
        glTranslatef(0, 0.12f, 0);
        float moralePulse = 0.85f + 0.15f * std::sin(walkAnim * 4.5f);
        Renderer3D::setGoldMaterial(70.0f);
        Renderer3D::drawTorus(9.5f, 0.25f, 12, 24, Color4(1.0f, 0.82f, 0.2f, 0.45f * moralePulse));
        Renderer3D::resetMaterial();
        glPopMatrix();

        BipedalPose p = computeBipedalPose(walkAnim, attackSwing, isMoving, 5.0f, 2.0f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.08f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.36f, 0.24f, 0.16f);
        app.hairTipCol = colGold();
        app.armorCol = colPolishedSteel();
        app.secondaryCol = colSteel();
        app.clothCol = colKnightCloth();
        app.trimCol = colGold();
        app.eyeCol = Color4(0.18f, 0.32f, 0.65f);
        app.hairStyle = 6;
        app.headgear = 1;
        app.outfitStyle = 10;
        app.pauldronStyle = 3;
        app.backProp = 6;
        app.armorMetal = true;

        float inspireRaise = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 24.0f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchL = 28.0f + inspireRaise; ap.elbL = 42.0f;
        ap.shPitchR = 16.0f + inspireRaise * 1.4f + p.shPitchR * 0.4f; ap.elbR = 32.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                glPushMatrix();
                glRotatef(-42.0f, 0, 0, 1);
                glTranslatef(0.0f, 6.8f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(0.55f, 0.50f, 25.0f, 8, colGold());
                glTranslatef(0.0f, 13.0f, 0.0f);
                Renderer3D::drawDome(1.5f, 6, 8, colGold());
                float windWave = std::sin(walkAnim * 6.0f) * 12.0f;
                glTranslatef(-7.0f, -5.6f, 0.0f);
                glRotatef(windWave, 0, 1, 0);
                Renderer3D::setClothMaterial();
                Renderer3D::drawBox(14.0f, 8.8f, 0.40f, colKnightCloth());
                Renderer3D::setGoldMaterial();
                Renderer3D::drawDiamondBlade(2.8f, 4.0f, 0.3f, colGold(), colBrightGold());
                glPopMatrix();
            },
            [&]() {
                glRotatef(-55.0f, 0, 0, 1);
                drawStyledSword(10.8f, 1.3f, walkAnim);
            },
            [&]() {},
            [&]() { drawArmorSkinFlourishes(12.0f, 2.3f, walkAnim); }
        );
        glPopMatrix();
    }

    // --- 19. DARK LICH NECROMANCER (CORPSE RAISER & SOULFIRE CASTER) ---
    static void drawNecromancer(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.8f, 5.8f, 0.52f);
        Color4 colSoulGreen(0.15f, 0.95f, 0.35f);

        glPushMatrix();
        glTranslatef(0, 0.12f, 0);
        float circlePulse = 0.8f + 0.2f * std::sin(animTime * 5.0f);
        Renderer3D::setCrystalMaterial(85.0f);
        Renderer3D::drawTorus(8.0f, 0.22f, 12, 20, Color4(0.2f, 0.9f, 0.4f, 0.5f * circlePulse));
        Renderer3D::resetMaterial();
        glPopMatrix();

        BipedalPose p = computeBipedalPose(animTime, 0.0f, isMoving, 4.2f, 3.0f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.06f;
        app.isUndead = true;
        app.skinCol = Color4(0.25f, 0.34f, 0.22f);
        app.hairCol = Color4(0.12f, 0.14f, 0.16f);
        app.hairTipCol = colSoulGreen;
        app.armorCol = Color4(0.12f, 0.14f, 0.16f);
        app.secondaryCol = Color4(0.08f, 0.10f, 0.12f);
        app.clothCol = Color4(0.12f, 0.14f, 0.16f);
        app.trimCol = colSoulGreen;
        app.eyeCol = colSoulGreen;
        app.auraCol = colSoulGreen;
        app.hairStyle = 10;
        app.headgear = 8;
        app.outfitStyle = 6;
        app.pauldronStyle = 6;
        app.backProp = 5;
        app.eyeStyle = 2;
        app.armorMetal = false;

        float scytheCast = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 52.0f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 32.0f + scytheCast + p.shPitchR * 0.3f;
        ap.elbR = 38.0f - scytheCast * 0.3f;
        ap.shPitchL = 22.0f + scytheCast * 0.8f + p.shPitchL * 0.3f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {},
            [&]() {
                glPushMatrix();
                glRotatef(-42.0f, 0, 0, 1);
                glTranslatef(0.0f, 5.2f, 0.0f);
                Renderer3D::setBoneMaterial();
                Renderer3D::drawCylinder(0.55f, 0.55f, 20.0f, 6, colBone());
                glTranslatef(0.0f, 10.8f, 0.0f);
                Renderer3D::drawCapsule(1.45f, 1.3f, 8, colBone());
                glTranslatef(1.2f, 0.4f, 0.0f);
                glRotatef(65.0f, 0, 0, 1);
                Renderer3D::setMetalMaterial();
                Renderer3D::drawDiamondBlade(2.1f, 12.0f, 0.5f, Color4(0.18f, 0.22f, 0.20f), colSoulGreen);
                glPopMatrix();
            },
            [&]() {}, [&]() {}
        );

        for (int s = 0; s < 3; s++) {
            float sAngle = (float)s / 3.0f * 2.0f * 3.14159f + animTime * 3.2f;
            glPushMatrix();
            glTranslatef(std::cos(sAngle) * 6.5f, 7.0f + std::sin(animTime * 4.0f + s) * 1.5f, std::sin(sAngle) * 6.5f);
            Renderer3D::setCrystalMaterial(90.0f);
            Renderer3D::drawOctahedron(1.25f, colSoulGreen);
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        glPopMatrix();
    }

    // --- 17. STATIONARY ACT BOSS: OVERLORD MALAKOR (STAGE 1-10) & PRIMORDIAL LICH LORD VAELGOR (STAGE 2-10) ---
    static void drawOverlordBoss(float animTime, float attackSwing = 0.0f, int phase = 1, bool isFrostLich = false) {
        glPushMatrix();
        float hoverFloat = std::sin(animTime * 2.2f) * 1.5f;
        glTranslatef(0, hoverFloat, 0);

        Color4 runeColor;
        if (isFrostLich) {
            runeColor = (phase >= 5) ? Color4(0.95f, 0.25f, 0.95f, 0.92f) :
                        (phase >= 4) ? Color4(0.45f, 0.95f, 1.0f, 0.90f) :
                        (phase >= 3) ? Color4(0.25f, 0.72f, 1.0f, 0.88f) :
                        (phase >= 2) ? Color4(0.18f, 0.52f, 0.95f, 0.84f) : Color4(0.35f, 0.85f, 1.0f, 0.82f);
        } else {
            runeColor = (phase >= 5) ? Color4(1.0f, 0.1f, 0.1f, 0.9f) :
                        (phase >= 4) ? Color4(1.0f, 0.4f, 0.1f, 0.85f) :
                        (phase >= 3) ? Color4(0.8f, 0.1f, 0.9f, 0.85f) :
                        (phase >= 2) ? Color4(0.4f, 0.1f, 0.8f, 0.8f) : Color4(0.15f, 0.5f, 0.9f, 0.8f);
        }
        Color4 robeCol = isFrostLich ? Color4(0.08f, 0.14f, 0.24f) : Color4(0.12f, 0.08f, 0.16f);
        Color4 trimCol = isFrostLich ? Color4(0.55f, 0.88f, 0.98f) : colGold();
        Color4 skullCol = isFrostLich ? Color4(0.78f, 0.88f, 0.94f) : Color4(0.85f, 0.82f, 0.76f);

        glPushMatrix();
        glTranslatef(0, 1.2f, 0);
        Renderer3D::drawCylinder(16.0f, 18.0f, 3.5f, 16, isFrostLich ? Color4(0.14f, 0.20f, 0.28f) : Color4(0.18f, 0.16f, 0.20f));
        Renderer3D::setCrystalMaterial(85.0f);
        Renderer3D::drawTorus(17.2f, 0.6f, 12, 24, runeColor);
        Renderer3D::resetMaterial();
        glPopMatrix();

        for (int p = 0; p < 5; ++p) {
            float pa = (float)p / 5.0f * 6.28318f;
            glPushMatrix();
            glTranslatef(std::cos(pa) * 15.5f, 3.2f, std::sin(pa) * 15.5f);
            Color4 stoneCol = (p < phase) ? runeColor : Color4(0.3f, 0.3f, 0.35f);
            Renderer3D::drawCapsule(1.8f, 1.6f, 6, stoneCol);
            glPopMatrix();
        }

        glPushMatrix();
        glTranslatef(0.0f, 3.0f, 0.0f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.95f;
        app.widthScale = 1.12f;
        app.isUndead = true;
        app.isBoss = true;
        app.skinCol = skullCol;
        app.hairCol = isFrostLich ? Color4(0.45f, 0.82f, 0.98f) : Color4(0.20f, 0.12f, 0.28f);
        app.hairTipCol = runeColor;
        app.armorCol = robeCol;
        app.secondaryCol = Color4(0.22f, 0.22f, 0.26f);
        app.clothCol = robeCol;
        app.trimCol = trimCol;
        app.eyeCol = runeColor;
        app.auraCol = runeColor;
        app.hairStyle = 13;
        app.headgear = 13;
        app.outfitStyle = 10;
        app.pauldronStyle = 2;
        app.backProp = 5;
        app.eyeStyle = 2;
        app.armorMetal = true;

        float staffCast = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 52.0f : 0.0f;
        AnimePoseAngles ap;
        ap.shPitchR = 28.0f + staffCast; ap.elbR = 34.0f - staffCast * 0.25f;
        ap.shPitchL = 24.0f + staffCast * 0.85f; ap.elbL = 42.0f;
        if (s_dlgPose.active) {
            ap.headYaw = s_dlgPose.headYaw; ap.headPitch = s_dlgPose.headPitch; ap.headRoll = s_dlgPose.headRoll;
        }

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, false, [&]() { return ap; },
            [&]() {
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::drawOctahedron(1.35f + (staffCast > 1.0f ? 0.5f : 0.0f), runeColor);
            },
            [&]() {
                glPushMatrix();
                glRotatef(-36.0f, 0, 0, 1);
                glTranslatef(0.0f, 5.2f, 0.0f);
                Renderer3D::setMetalMaterial();
                Renderer3D::drawCylinder(0.65f, 0.65f, 22.0f, 8, Color4(0.25f, 0.22f, 0.28f));
                glTranslatef(0.0f, 11.8f, 0.0f);
                Renderer3D::setCrystalMaterial(95.0f);
                Renderer3D::drawOctahedron(2.2f, runeColor);
                Renderer3D::resetMaterial();
                glPopMatrix();
            },
            [&]() {}, [&]() {}
        );
        glPopMatrix();

        for (int o = 0; o < 5; ++o) {
            float orbAngle = (float)o / 5.0f * 6.28318f + animTime * 2.4f;
            glPushMatrix();
            glTranslatef(std::cos(orbAngle) * 12.0f, 14.0f + std::sin(animTime * 3.5f + (float)o * 1.2f) * 3.0f, std::sin(orbAngle) * 12.0f);
            Renderer3D::setCrystalMaterial(90.0f);
            Color4 oCol = (o < phase) ? runeColor : Color4(0.35f, 0.35f, 0.4f, 0.4f);
            Renderer3D::drawOctahedron(1.8f, oCol);
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        glPopMatrix();
    }

    // --- AERIAL TROOPS: SKY GRIFFIN RIDER (Articulated Griffin + Jointed Knight Rider) ---
    static void drawSkyRider(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        float hoverY = std::sin(animTime * 3.5f) * 2.0f;
        glTranslatef(0, hoverY, 0);

        float wingAngle = std::sin(animTime * 7.5f) * (isMoving ? 28.0f : 18.0f);
        float wingOuterFold = std::sin(animTime * 7.5f - 0.65f) * (isMoving ? 22.0f : 12.0f);
        Color4 colLionFur(0.72f, 0.55f, 0.28f);
        Color4 colLionDark(0.62f, 0.45f, 0.22f);

        // 1. Griffin Anatomical Chest & Torso (Oriented horizontally along +X)
        Renderer3D::setLeatherMaterial();
        glPushMatrix();
        glRotatef(-90.0f, 0, 0, 1);
        Renderer3D::drawTaperedLimb(3.4f, 4.4f, 13.5f, 10, colLionFur);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(4.5f, 0.5f, 0.0f);
        glScalef(1.15f, 0.95f, 0.92f);
        Renderer3D::drawSphere(4.4f, 7, 10, Color4(0.84f, 0.78f, 0.68f));
        glPopMatrix();

        // Hindquarters & Sweeping Lion Tail
        glPushMatrix();
        glTranslatef(-6.5f, 0.2f, 0.0f);
        Renderer3D::drawSphere(3.4f, 6, 8, colLionDark);
        glTranslatef(-2.8f, 0.4f, 0.0f);
        glRotatef(std::sin(animTime * 4.0f) * 16.0f, 0, 1, 0);
        glRotatef(65.0f, 0, 0, 1);
        Renderer3D::drawBoneSegment(0.65f, 0.40f, 5.2f, 6, colLionDark);
        glTranslatef(0.0f, -5.2f, 0.0f);
        Renderer3D::drawSphere(1.2f, 5, 6, Color4(0.85f, 0.70f, 0.35f));
        glPopMatrix();

        // Articulated Griffin Fore-Talons & Hind-Paws (tucked cleanly in flight)
        float talonCycle = std::sin(animTime * 5.0f) * 10.0f;
        for (int s = -1; s <= 1; s += 2) {
            drawJointedLeg(4.2f, -2.5f, (float)s * 2.6f, 26.0f + talonCycle, -68.0f, 18.0f, 3.2f, 3.2f, 1.1f, 0.85f, 0.65f,
                colLionFur, Color4(0.92f, 0.74f, 0.18f), Color4(0.15f, 0.14f, 0.12f), false, false);
            drawJointedLeg(-5.5f, -2.2f, (float)s * 2.6f, -22.0f - talonCycle, 34.0f, -15.0f, 3.4f, 3.2f, 1.25f, 0.9f, 0.68f,
                colLionDark, colLionDark, Color4(0.22f, 0.18f, 0.12f), false, false);
        }

        // Griffin Eagle Head, Neck & Hooked Beak
        glPushMatrix();
        glTranslatef(6.2f, 2.2f, 0.0f);
        glRotatef(-24.0f, 0, 0, 1);
        Renderer3D::drawBoneSegment(2.6f, 2.2f, 4.2f, 8, Color4(0.88f, 0.85f, 0.80f));
        glTranslatef(0.0f, -4.2f, 0.0f); // No, upward neck! Let's build up with -rotation or translate up:
        glPopMatrix();
        glPushMatrix();
        glTranslatef(6.8f, 3.8f, 0.0f);
        Renderer3D::drawSphere(2.85f, 6, 10, Color4(0.90f, 0.88f, 0.84f));
        glTranslatef(2.6f, -0.5f, 0.0f);
        glRotatef(-95.0f, 0, 0, 1);
        Renderer3D::setGoldMaterial();
        Renderer3D::drawCone(1.5f, 3.8f, 6, Color4(0.96f, 0.77f, 0.15f));
        Renderer3D::resetMaterial();
        glPopMatrix();

        // 2. Two-Jointed Articulated Wings (Inner Scapular + Outer Primary Feather Pinion)
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(1.8f, 2.2f, (float)side * 2.8f);
            glRotatef((float)side * wingAngle, 1, 0, 0);
            glRotatef((float)side * 16.0f, 0, 1, 0);
            Renderer3D::setClothMaterial();
            Renderer3D::drawBox(3.4f, 1.1f, (float)side * 9.5f, Color4(0.78f, 0.62f, 0.32f));

            // Wrist Wing Joint -> Outer Primary Pinion
            glTranslatef(0.0f, 0.0f, (float)side * 9.2f);
            glRotatef((float)side * wingOuterFold, 1, 0, 0);
            for (int f = 0; f < 5; f++) {
                glPushMatrix();
                glTranslatef((float)f * -1.4f, -0.2f, (float)side * ((float)f * 2.1f + 3.2f));
                Color4 featherCol = (f % 2 == 0) ? Color4(0.95f, 0.90f, 0.80f) : Color4(0.96f, 0.77f, 0.24f);
                Renderer3D::drawBox(2.6f, 0.55f, 6.2f, featherCol);
                glPopMatrix();
            }
            glPopMatrix();
        }

        // 3. Female Anime Sky-Valkyrie Rider in Royal Armor on Griffin Saddle
        glPushMatrix();
        glTranslatef(-0.2f, 3.8f, 0.0f);
        Renderer3D::setLeatherMaterial();
        Renderer3D::drawBox(5.2f, 1.4f, 4.4f, Color4(0.25f, 0.18f, 0.12f));

        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 0.98f;
        app.seatedOnMount = true;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.95f, 0.82f, 0.44f);
        app.hairTipCol = colBrightGold();
        app.armorCol = colPolishedSteel();
        app.secondaryCol = colSteel();
        app.clothCol = colKnightCloth();
        app.trimCol = colGold();
        app.eyeCol = Color4(0.2f, 0.45f, 0.85f);
        app.hairStyle = 2;
        app.headgear = 7;
        app.outfitStyle = 9;
        app.pauldronStyle = 1;
        app.backProp = 1;
        app.armorMetal = true;

        float lanceThrust = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 32.0f : 0.0f;
        AnimePoseAngles ap;
        ap.hipL = 50.0f; ap.kneeL = -72.0f;
        ap.hipR = 50.0f; ap.kneeR = -72.0f;
        ap.shPitchR = 34.0f + lanceThrust; ap.elbR = 38.0f - lanceThrust * 0.4f;
        ap.shPitchL = 24.0f; ap.elbL = 44.0f;
        if (s_dlgPose.active) {
            ap.headYaw = s_dlgPose.headYaw; ap.headPitch = s_dlgPose.headPitch; ap.headRoll = s_dlgPose.headRoll;
        }

        glTranslatef(0.0f, 0.6f, 0.0f);
        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                glTranslatef(0.75f, 0.6f, -1.0f);
                glRotatef(106.0f, 0, 1, 0);
                drawStyledShield(5.6f, 8.2f, 1.3f, animTime, colKnightCloth());
            },
            [&]() {
                glRotatef(-82.0f, 0, 0, 1);
                glTranslatef(0.0f, 4.0f, 0.0f);
                drawStyledPolearm(17.5f, animTime);
            },
            [&]() {}, [&]() {}
        );

        glPopMatrix(); // End Rider
        glPopMatrix(); // End SkyRider
    }

    // =========================================================================
    // --- 24. MILITARY OUTPOST TENT (ENDLESS MODE REINFORCEMENT GARRISON) ---
    // =========================================================================
    static void drawMilitaryTent(float animTime, float hpPct = 1.0f) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 16.0f, 16.0f, 0.65f);

        // 1. Wooden Perimeter Ground Stakes & Guy Ropes
        for (int r = 0; r < 4; r++) {
            float ang = (float)r * 1.57079f + 0.78539f;
            float sx = std::cos(ang) * 14.5f;
            float sz = std::sin(ang) * 14.5f;
            glPushMatrix();
            glTranslatef(sx, 1.2f, sz);
            Renderer3D::drawCone(0.8f, 2.8f, 5, colDarkWood());
            glPopMatrix();
        }

        // 2. Central Timber Support Pole
        glPushMatrix();
        glTranslatef(0, 10.0f, 0);
        Renderer3D::drawCylinder(0.8f, 0.8f, 20.0f, 8, colDarkWood());
        glPopMatrix();

        // 3. Conical / Pyramidal Royal Blue Canvas Pavilion
        glPushMatrix();
        glTranslatef(0, 2.5f, 0);
        // Base canvas wall
        Renderer3D::drawCylinder(12.5f, 10.5f, 5.0f, 8, Color4(0.18f, 0.35f, 0.75f));
        // Golden brocade horizontal trim
        glTranslatef(0, 4.8f, 0);
        Renderer3D::drawCylinder(10.6f, 10.6f, 0.8f, 8, colGold());
        // Sloped conical roof
        glTranslatef(0, 0.4f, 0);
        Renderer3D::drawCone(11.2f, 14.5f, 8, Color4(0.22f, 0.42f, 0.85f));
        glPopMatrix();

        // 4. Front Entrance Opening (Folded Canvas Flaps)
        glPushMatrix();
        glTranslatef(10.8f, 2.2f, 0);
        Renderer3D::drawBox(0.8f, 5.2f, 4.8f, Color4(0.06f, 0.08f, 0.12f)); // Dark interior
        // Flap folds
        glTranslatef(0.2f, 0, -2.8f);
        glRotatef(35.0f, 0, 1, 0);
        Renderer3D::drawBox(0.4f, 5.0f, 2.2f, Color4(0.26f, 0.48f, 0.92f));
        glTranslatef(0, 0, 5.6f);
        glRotatef(-70.0f, 0, 1, 0);
        Renderer3D::drawBox(0.4f, 5.0f, 2.2f, Color4(0.26f, 0.48f, 0.92f));
        glPopMatrix();

        // 5. Crown Pennant on Ridge Pole
        glPushMatrix();
        glTranslatef(0, 20.2f, 0);
        Renderer3D::setGoldMaterial();
        Renderer3D::drawSphere(0.9f, 6, 6, colGold());
        Renderer3D::resetMaterial();
        // Golden Swallowtail Pennant fluttering
        glTranslatef(1.2f, 0.2f, 0);
        glRotatef(std::sin(animTime * 2.8f) * 18.0f, 0, 1, 0);
        Renderer3D::drawBox(3.4f, 1.4f, 0.2f, colGold());
        glPopMatrix();

        // 6. Camp Supply Gear: Wood Crate & Brass Lantern
        glPushMatrix();
        glTranslatef(-8.5f, 2.2f, 8.5f);
        Renderer3D::drawBox(4.2f, 4.2f, 4.2f, colDarkWood());
        glTranslatef(0.5f, 2.2f, 0);
        Renderer3D::drawBox(3.6f, 0.6f, 3.6f, Color4(0.28f, 0.18f, 0.10f));
        // Hanging brass lantern
        glTranslatef(4.5f, 3.5f, -2.0f);
        Renderer3D::drawCylinder(0.2f, 0.2f, 4.0f, 6, colIron());
        glTranslatef(0, -2.5f, 0);
        Renderer3D::drawBox(1.4f, 2.2f, 1.4f, Color4(1.0f, 0.85f, 0.35f, 0.95f)); // Glow core
        glPopMatrix();

        glPopMatrix();
    }

    // =========================================================================
    // --- 25. THE 10 DEDICATED SUPPORT UNITS ---
    // =========================================================================

    template <typename TorsoExtraFn, typename HeadExtraFn, typename RightHandFn, typename LeftHandFn>
    static void drawSupportAnimeRig(
        const AnimeAppearance& app,
        float animTime, float attackSwing, bool isMoving, float shadowRadius,
        float rightArmPitch, float rightElbow, float leftArmPitch, float leftElbow,
        TorsoExtraFn&& drawTorsoExtra, HeadExtraFn&& drawHeadExtra,
        RightHandFn&& drawRightHand, LeftHandFn&& drawLeftHand
    ) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, shadowRadius, shadowRadius, 0.46f);

        BipedalPose p = computeBipedalPose(animTime, 0.0f, isMoving, 4.6f, 2.0f);
        float atkSwing = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = rightArmPitch + atkSwing * 38.0f + p.shPitchR * 0.35f;
        ap.elbR = std::max(0.0f, rightElbow - atkSwing * 14.0f);
        ap.shPitchL = leftArmPitch + p.shPitchL * 0.35f;
        ap.elbL = std::max(0.0f, leftElbow);

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            std::forward<LeftHandFn>(drawLeftHand),
            std::forward<RightHandFn>(drawRightHand),
            std::forward<HeadExtraFn>(drawHeadExtra),
            std::forward<TorsoExtraFn>(drawTorsoExtra)
        );
        glPopMatrix();
    }

    template <typename TorsoExtraFn, typename HeadExtraFn, typename RightHandFn, typename LeftHandFn>
    static void drawSupportHumanoidRig(
        float animTime, float attackSwing, bool isMoving,
        float shadowRadius, float hipY, const Color4& legCol, const Color4& bootCol,
        const Color4& torsoCol, const Color4& foreCol, const Color4& eyeCol,
        float rightArmPitch, float rightElbow, float leftArmPitch, float leftElbow,
        TorsoExtraFn&& drawTorsoExtra, HeadExtraFn&& drawHeadExtra,
        RightHandFn&& drawRightHand, LeftHandFn&& drawLeftHand
    ) {
        (void)hipY; (void)bootCol; (void)foreCol;
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.04f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.24f, 0.18f, 0.14f);
        app.hairTipCol = Color4(0.40f, 0.28f, 0.20f);
        app.armorCol = torsoCol;
        app.secondaryCol = legCol;
        app.clothCol = torsoCol;
        app.trimCol = colGold();
        app.eyeCol = eyeCol;
        app.hairStyle = 5;
        app.headgear = 0;
        app.outfitStyle = 6;
        app.pauldronStyle = 1;
        app.backProp = 1;
        app.armorMetal = false;
        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, shadowRadius,
            rightArmPitch, rightElbow, leftArmPitch, leftElbow,
            std::forward<TorsoExtraFn>(drawTorsoExtra),
            std::forward<HeadExtraFn>(drawHeadExtra),
            std::forward<RightHandFn>(drawRightHand),
            std::forward<LeftHandFn>(drawLeftHand));
    }

    // 1. HOLY LIGHT PRIEST
    static void drawPriest(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 whiteCassock(0.95f, 0.95f, 0.98f);
        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.04f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.92f, 0.84f, 0.56f);
        app.hairTipCol = Color4(1.0f, 0.95f, 0.78f);
        app.armorCol = whiteCassock;
        app.secondaryCol = Color4(0.86f, 0.88f, 0.95f);
        app.clothCol = whiteCassock;
        app.trimCol = colBrightGold();
        app.eyeCol = Color4(0.25f, 0.58f, 0.95f);
        app.hairStyle = 6;
        app.headgear = 5;
        app.outfitStyle = 6;
        app.pauldronStyle = 5;
        app.backProp = 9;
        app.eyeStyle = 1;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.5f,
            26.0f, 36.0f, 18.0f, 32.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.42f, 3.2f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawBox(0.28f, 5.2f, 1.05f, colGold());
                glPopMatrix();
            },
            [&]() {
                glTranslatef(0.0f, 2.6f, 0.0f);
                float haloPulse = 1.0f + 0.08f * std::sin(animTime * 4.0f);
                glScalef(haloPulse, haloPulse, haloPulse);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawTorus(1.85f, 0.20f, 8, 16, colBrightGold());
            },
            [&]() {
                glPushMatrix();
                glRotatef(-42.0f, 0, 0, 1);
                glTranslatef(0.0f, 4.5f, 0.0f);
                drawStyledStaff(16.5f, animTime, attackSwing);
                glPopMatrix();
            },
            [&]() {}
        );
    }

    // 2. COMBAT BATTLE MEDIC
    static void drawBattleMedic(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 medicCoat(0.92f, 0.93f, 0.96f);
        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.02f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.92f, 0.52f, 0.58f);
        app.hairTipCol = Color4(1.0f, 0.78f, 0.82f);
        app.armorCol = medicCoat;
        app.secondaryCol = Color4(0.24f, 0.30f, 0.38f);
        app.clothCol = medicCoat;
        app.trimCol = Color4(0.95f, 0.22f, 0.25f);
        app.eyeCol = Color4(0.22f, 0.72f, 0.58f);
        app.hairStyle = 2;
        app.headgear = 9;
        app.outfitStyle = 4;
        app.pauldronStyle = 5;
        app.backProp = 0;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.5f,
            28.0f, 44.0f, 16.0f, 28.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.52f, 3.2f, 0.0f);
                Renderer3D::drawBox(0.25f, 0.55f, 1.7f, Color4(0.95f, 0.15f, 0.15f));
                Renderer3D::drawBox(0.25f, 1.7f, 0.55f, Color4(0.95f, 0.15f, 0.15f));
                glPopMatrix();
                glPushMatrix();
                glTranslatef(-0.8f, 0.6f, -1.8f);
                Renderer3D::setLeatherMaterial();
                Renderer3D::drawBox(1.2f, 1.6f, 1.1f, Color4(0.35f, 0.20f, 0.10f));
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                Renderer3D::setCrystalMaterial();
                Renderer3D::drawSphere(0.95f, 6, 6, Color4(0.25f, 0.95f, 0.5f, 0.85f));
                glTranslatef(0.0f, 0.85f, 0.0f);
                Renderer3D::drawCylinder(0.25f, 0.25f, 0.8f, 6, Color4(0.8f, 0.6f, 0.4f));
            },
            [&]() {}
        );
    }

    // 3. RUNESMITH SHIELD ENCHANTER
    static void drawShieldSmith(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.08f;
        app.widthScale = 1.14f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.68f, 0.26f, 0.14f);
        app.hairTipCol = Color4(0.92f, 0.45f, 0.18f);
        app.armorCol = colSteel();
        app.secondaryCol = colDarkLeather();
        app.clothCol = Color4(0.38f, 0.24f, 0.14f);
        app.trimCol = colGold();
        app.eyeCol = Color4(0.95f, 0.65f, 0.20f);
        app.hairStyle = 8;
        app.headgear = 11;
        app.outfitStyle = 7;
        app.pauldronStyle = 2;
        app.backProp = 0;
        app.armorMetal = true;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.8f,
            30.0f, 45.0f, 26.0f, 42.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.45f, 2.2f, 0.0f);
                Renderer3D::setLeatherMaterial();
                Renderer3D::drawBox(0.55f, 5.2f, 2.4f, Color4(0.38f, 0.24f, 0.14f));
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                glPushMatrix();
                glRotatef(-65.0f, 0, 0, 1);
                glTranslatef(0.0f, 2.2f, 0.0f);
                drawStyledHammer(6.2f, 0.55f, animTime);
                glPopMatrix();
            },
            [&]() {
                glPushMatrix();
                glTranslatef(0.8f, 0.6f, -1.1f);
                glRotatef(104.0f, 0, 1, 0);
                drawStyledShield(6.4f, 10.2f, 1.6f, animTime, colSteel());
                glPopMatrix();
            }
        );
    }

    // 4. ROYAL WAR DRUMMER
    static void drawWarDrummer(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 coatCol(0.85f, 0.18f, 0.18f);
        float beatL = std::sin(animTime * 9.0f) * 14.0f;
        float beatR = std::cos(animTime * 9.0f) * 14.0f;
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.05f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.16f, 0.14f, 0.18f);
        app.hairTipCol = Color4(0.85f, 0.22f, 0.22f);
        app.armorCol = coatCol;
        app.secondaryCol = colDarkLeather();
        app.clothCol = coatCol;
        app.trimCol = colGold();
        app.eyeCol = Color4(0.95f, 0.55f, 0.18f);
        app.hairStyle = 10;
        app.headgear = 8;
        app.outfitStyle = 3;
        app.pauldronStyle = 1;
        app.backProp = 0;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.5f,
            40.0f + beatR, 58.0f, 40.0f + beatL, 58.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.45f, 3.2f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawBox(0.35f, 3.8f, 2.2f, colGold());
                glPopMatrix();
                glPushMatrix();
                glTranslatef(2.4f, 0.8f, 0.0f);
                for (int d = -1; d <= 1; d += 2) {
                    glPushMatrix();
                    glTranslatef(0.0f, 0.0f, (float)d * 1.65f);
                    Renderer3D::setLeatherMaterial();
                    Renderer3D::drawCylinder(1.35f, 1.35f, 2.4f, 8, colDarkWood());
                    glTranslatef(0.0f, 1.3f, 0.0f);
                    Renderer3D::drawCylinder(1.25f, 1.25f, 0.2f, 8, Color4(0.95f, 0.92f, 0.85f));
                    glPopMatrix();
                }
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                glRotatef(-55.0f, 0, 0, 1);
                Renderer3D::drawCylinder(0.18f, 0.18f, 4.2f, 4, colGold());
            },
            [&]() {
                glRotatef(-55.0f, 0, 0, 1);
                Renderer3D::drawCylinder(0.18f, 0.18f, 4.2f, 4, colGold());
            }
        );
    }

    // 5. AEGIS KNIGHT SANCTUARY GUARDIAN
    static void drawAegisKnight(float animTime, float attackSwing = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        bool isDrawn = (weaponDrawBlend >= 0.48f);
        float reachBlend = (weaponDrawBlend > 0.04f && weaponDrawBlend < 0.96f) ? std::sin(weaponDrawBlend * 3.14159f) : 0.0f;
        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.08f;
        app.widthScale = 1.06f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.76f, 0.84f, 0.96f);
        app.hairTipCol = Color4(0.45f, 0.78f, 1.0f);
        app.armorCol = colPolishedSteel();
        app.secondaryCol = colSteel();
        app.clothCol = Color4(0.18f, 0.56f, 0.88f);
        app.trimCol = colGold();
        app.eyeCol = Color4(0.25f, 0.82f, 1.0f);
        app.hairStyle = 4;
        app.headgear = 5;
        app.outfitStyle = 0;
        app.pauldronStyle = 3;
        app.backProp = 1;
        app.armorMetal = true;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 5.2f,
            (isDrawn ? 20.0f : -4.0f) - reachBlend * 24.0f,
            (isDrawn ? 32.0f : 14.0f) + reachBlend * 36.0f,
            26.0f, 40.0f,
            [&]() {
                drawHipScabbard(-0.6f, 0.0f, -2.1f, !isDrawn, colDarkLeather(), colGold(), colGold());
                glPushMatrix();
                glTranslatef(0.0f, 1.5f, 0.0f);
                float domePulse = 1.0f + 0.05f * std::sin(animTime * 3.5f);
                glScalef(domePulse, domePulse, domePulse);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::drawDome(9.2f, 6, 12, Color4(0.25f, 0.85f, 1.0f, 0.24f));
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                if (isDrawn) {
                    glPushMatrix();
                    glRotatef(-70.0f, 0, 0, 1);
                    drawStyledSword(9.2f, 1.15f, animTime);
                    glPopMatrix();
                }
            },
            [&]() {
                glPushMatrix();
                glTranslatef(0.85f, 0.6f, -1.15f);
                glRotatef(104.0f, 0, 1, 0);
                drawStyledShield(7.8f, 11.4f, 2.0f, animTime, colPolishedSteel());
                glPopMatrix();
            }
        );
    }

    // 6. GRAND ALCHEMIST
    static void drawAlchemist(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 coatCol(0.12f, 0.35f, 0.22f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.03f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.68f, 0.84f, 0.74f);
        app.hairTipCol = Color4(0.22f, 0.88f, 0.45f);
        app.armorCol = coatCol;
        app.secondaryCol = Color4(0.18f, 0.16f, 0.14f);
        app.clothCol = coatCol;
        app.trimCol = colGold();
        app.eyeCol = Color4(0.25f, 0.92f, 0.48f);
        app.hairStyle = 11;
        app.headgear = 11;
        app.outfitStyle = 3;
        app.pauldronStyle = 5;
        app.backProp = 0;
        app.eyeStyle = 1;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.5f,
            28.0f, 44.0f, 16.0f, 26.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.42f, 2.6f, 0.0f);
                Renderer3D::setGoldMaterial();
                for (float b = -0.9f; b <= 0.9f; b += 0.9f) {
                    glPushMatrix();
                    glTranslatef(0.0f, b, b * 0.65f);
                    Renderer3D::drawCylinder(0.26f, 0.26f, 1.25f, 6, colGold());
                    glPopMatrix();
                }
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                Renderer3D::setCrystalMaterial();
                Renderer3D::drawSphere(1.05f, 6, 6, Color4(0.2f, 0.85f, 0.4f, 0.88f));
                glTranslatef(0.0f, 1.15f, 0.0f);
                Renderer3D::drawCylinder(0.28f, 0.4f, 1.3f, 6, Color4(0.9f, 0.9f, 0.95f, 0.6f));
            },
            [&]() {}
        );
    }

    // 7. MARCH BANNERMAN (HERALD)
    static void drawBannerman(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 blueTabard(0.2f, 0.35f, 0.85f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.07f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.32f, 0.22f, 0.16f);
        app.hairTipCol = colGold();
        app.armorCol = colSteel();
        app.secondaryCol = colDarkLeather();
        app.clothCol = blueTabard;
        app.trimCol = colGold();
        app.eyeCol = Color4(0.28f, 0.56f, 0.96f);
        app.hairStyle = 5;
        app.headgear = 1;
        app.outfitStyle = 0;
        app.pauldronStyle = 1;
        app.backProp = 1;
        app.armorMetal = true;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.5f,
            28.0f, 40.0f, 16.0f, 28.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.45f, 2.8f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawBox(0.35f, 4.4f, 1.1f, colGold());
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                glPushMatrix();
                glRotatef(-42.0f, 0, 0, 1);
                glTranslatef(0.0f, 6.2f, 0.0f);
                Renderer3D::setLeatherMaterial();
                Renderer3D::drawCylinder(0.32f, 0.32f, 20.5f, 6, colDarkWood());
                glTranslatef(0.0f, 10.8f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCone(0.8f, 2.4f, 6, colGold());
                glTranslatef(-2.2f, -3.2f, 0.0f);
                glRotatef(std::sin(animTime * 3.5f) * 22.0f, 0, 1, 0);
                Renderer3D::setClothMaterial();
                Renderer3D::drawBox(4.5f, 4.0f, 0.25f, Color4(0.2f, 0.45f, 0.95f));
                glPopMatrix();
            },
            [&]() {}
        );
    }

    // 8. EXORCIST CHAPLAIN
    static void drawChaplain(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 cassockCol(0.15f, 0.12f, 0.22f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.05f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.82f, 0.84f, 0.92f);
        app.hairTipCol = Color4(0.55f, 0.45f, 0.85f);
        app.armorCol = cassockCol;
        app.secondaryCol = Color4(0.10f, 0.08f, 0.16f);
        app.clothCol = cassockCol;
        app.trimCol = colSteel();
        app.eyeCol = Color4(0.75f, 0.52f, 1.0f);
        app.hairStyle = 13;
        app.headgear = 3;
        app.outfitStyle = 6;
        app.pauldronStyle = 5;
        app.backProp = 4;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.5f,
            30.0f, 42.0f, 26.0f, 48.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.48f, 3.0f, 0.0f);
                Renderer3D::setMetalMaterial();
                Renderer3D::drawBox(0.28f, 2.2f, 0.35f, colSteel());
                Renderer3D::drawBox(0.28f, 0.35f, 1.6f, colSteel());
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                float swingAngle = std::sin(animTime * 3.0f) * 22.0f;
                glPushMatrix();
                glRotatef(swingAngle, 0, 0, 1);
                glTranslatef(0.0f, -1.8f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(0.1f, 0.1f, 4.0f, 4, colGold());
                glTranslatef(0.0f, -2.0f, 0.0f);
                Renderer3D::drawOctahedron(1.1f, colGold());
                glPopMatrix();
            },
            [&]() {
                glPushMatrix();
                glTranslatef(0.6f, 0.2f, 0.0f);
                glRotatef(-45.0f, 0, 0, 1);
                Renderer3D::setLeatherMaterial();
                Renderer3D::drawBox(1.7f, 0.65f, 2.6f, Color4(0.42f, 0.22f, 0.12f));
                glTranslatef(0.0f, 0.40f, 0.0f);
                Renderer3D::drawBox(1.4f, 0.20f, 2.2f, Color4(0.95f, 0.92f, 0.82f));
                glPopMatrix();
            }
        );
    }

    // 9. SUPPLY QUARTERMASTER
    static void drawSupplyQuartermaster(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 haulerCol(0.35f, 0.24f, 0.16f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.08f;
        app.widthScale = 1.10f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.28f, 0.18f, 0.10f);
        app.hairTipCol = Color4(0.45f, 0.32f, 0.18f);
        app.armorCol = haulerCol;
        app.secondaryCol = Color4(0.22f, 0.16f, 0.10f);
        app.clothCol = haulerCol;
        app.trimCol = colGold();
        app.eyeCol = Color4(0.85f, 0.65f, 0.28f);
        app.hairStyle = 9;
        app.headgear = 2;
        app.outfitStyle = 2;
        app.pauldronStyle = 0;
        app.backProp = 0;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 5.0f,
            26.0f, 36.0f, 14.0f, 24.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(-1.8f, 3.0f, 0.0f);
                Renderer3D::setLeatherMaterial();
                Renderer3D::drawBox(1.6f, 4.6f, 3.8f, colDarkWood());
                glTranslatef(-0.9f, 0.8f, 0.0f);
                Renderer3D::drawBox(1.8f, 2.2f, 3.2f, Color4(0.45f, 0.32f, 0.18f));
                glTranslatef(0.2f, 2.1f, 0.0f);
                Renderer3D::drawSphere(1.25f, 6, 6, Color4(0.85f, 0.72f, 0.35f));
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                glPushMatrix();
                glTranslatef(0.3f, -1.0f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawBox(1.1f, 1.9f, 1.1f, colGold());
                glPopMatrix();
            },
            [&]() {}
        );
    }

    // 10. HOLY WATER & FLASH BOMB SUPPORT THROWER
    static void drawSupportThrower(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 scoutCol(0.24f, 0.38f, 0.45f);
        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.01f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.24f, 0.62f, 0.82f);
        app.hairTipCol = Color4(0.65f, 0.94f, 1.0f);
        app.armorCol = scoutCol;
        app.secondaryCol = Color4(0.18f, 0.22f, 0.28f);
        app.clothCol = scoutCol;
        app.trimCol = colIceCrystal();
        app.eyeCol = Color4(0.35f, 0.88f, 1.0f);
        app.hairStyle = 1;
        app.headgear = 12;
        app.outfitStyle = 4;
        app.pauldronStyle = 5;
        app.backProp = 1;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.5f,
            32.0f, 48.0f, 16.0f, 26.0f,
            [&]() {
                glPushMatrix();
                glTranslatef(1.42f, 2.8f, 0.0f);
                Renderer3D::setCrystalMaterial();
                for (int i = -1; i <= 1; i++) {
                    glPushMatrix();
                    glTranslatef(0.0f, (float)i * 0.9f, (float)i * 0.65f);
                    Renderer3D::drawCylinder(0.26f, 0.26f, 1.15f, 6, Color4(0.4f, 0.85f, 1.0f, 0.9f));
                    glPopMatrix();
                }
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                Renderer3D::setCrystalMaterial();
                Renderer3D::drawSphere(0.95f, 6, 6, Color4(0.35f, 0.85f, 1.0f, 0.9f));
                glTranslatef(0.0f, 0.85f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(0.25f, 0.25f, 0.75f, 6, colGold());
            },
            [&]() {}
        );
    }

    // 11. DWARVEN GOLD CARAVAN (ARMORED ORE WAGON + ESCORT HAULER)
    static void drawGoldCaravan(float animTime, float attackSwing = 0.0f, int oreCarried = 0, int maxCap = 180, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0.0f, 0.0f, 10.5f, 7.5f, 0.55f);

        float rollAngle = isMoving ? animTime * 360.0f : 0.0f;
        float bobY = isMoving ? std::abs(std::sin(animTime * 9.0f)) * 0.45f : 0.0f;

        // Iron-rimmed Cart Chassis & Heavy Oak Wagon Bed (centered behind escort)
        glPushMatrix();
        glTranslatef(-2.4f, 4.2f + bobY, 0.0f);
        Renderer3D::setLeatherMaterial();
        Renderer3D::drawBox(11.5f, 2.2f, 7.4f, colDarkWood());
        // Side Wooden Plank Rails + Iron Straps
        for (float sz : { -3.4f, 3.4f }) {
            glPushMatrix();
            glTranslatef(0.0f, 2.2f, sz);
            Renderer3D::drawBox(11.0f, 2.6f, 0.65f, colWood());
            for (float ix : { -3.8f, 0.0f, 3.8f }) {
                glPushMatrix();
                glTranslatef(ix, 0.0f, (sz < 0 ? -0.36f : 0.36f));
                Renderer3D::setMetalMaterial();
                Renderer3D::drawBox(0.8f, 2.8f, 0.25f, colIron());
                glPopMatrix();
            }
            glPopMatrix();
        }
        glPushMatrix();
        glTranslatef(-5.3f, 2.2f, 0.0f);
        Renderer3D::drawBox(0.7f, 2.6f, 7.2f, colWood());
        glPopMatrix();

        // Glittering Gold Bullion & Ore Heap (scales smoothly with load or showcase default)
        float fill = (oreCarried > 0) ? std::clamp((float)oreCarried / (float)std::max(1, maxCap), 0.2f, 1.0f) : 0.72f;
        Renderer3D::setGoldMaterial();
        glPushMatrix();
        glTranslatef(-0.3f, 1.8f + fill * 1.1f, 0.0f);
        Renderer3D::drawBox(8.6f, 1.6f + fill * 1.8f, 5.4f, colGold());
        for (int g = -1; g <= 1; g++) {
            glPushMatrix();
            glTranslatef((float)g * 2.4f, 1.2f + fill * 0.8f, (float)((g % 2) * 1.1f));
            Renderer3D::drawOctahedron(1.25f + fill * 0.45f, Color4(1.0f, 0.88f, 0.28f));
            glPopMatrix();
        }
        glPopMatrix();

        // 4 Rotating Spoked Cart Wheels
        Renderer3D::setLeatherMaterial();
        for (float wx : { -3.8f, 3.8f }) {
            for (float wz : { -4.1f, 4.1f }) {
                glPushMatrix();
                glTranslatef(wx, -1.6f - bobY * 0.5f, wz);
                glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
                glRotatef(rollAngle, 0.0f, 1.0f, 0.0f);
                Renderer3D::drawCylinder(2.5f, 2.5f, 0.85f, 10, colDarkWood());
                Renderer3D::setMetalMaterial();
                Renderer3D::drawCylinder(2.65f, 2.65f, 0.45f, 10, colIron());
                Renderer3D::drawBox(4.6f, 0.55f, 0.45f, colGold());
                glPopMatrix();
            }
        }
        // Pull Shafts forward to Royal Escort Hauler
        for (float sz : { -2.2f, 2.2f }) {
            glPushMatrix();
            glTranslatef(7.6f, 0.2f, sz);
            Renderer3D::drawBox(5.2f, 0.55f, 0.55f, colDarkWood());
            glPopMatrix();
        }
        glPopMatrix();

        // Armored Escort Hauler in Front (+X)
        glPushMatrix();
        glTranslatef(6.2f, 0.0f, 0.0f);
        drawMiner(animTime, attackSwing, 0, 1, isMoving);
        glPopMatrix();

        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    // 12. ROYAL TREASURY MINT STEWARD (+95G PASSIVE MINT & HAULER HASTE)
    static void drawTreasuryMint(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        Color4 royalVelvet(0.42f, 0.16f, 0.54f);
        Color4 goldTrim(0.98f, 0.82f, 0.26f);
        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.06f;
        app.skinCol = colSkin();
        app.hairCol = Color4(0.18f, 0.62f, 0.52f);
        app.hairTipCol = goldTrim;
        app.armorCol = royalVelvet;
        app.secondaryCol = Color4(0.28f, 0.14f, 0.36f);
        app.clothCol = royalVelvet;
        app.trimCol = goldTrim;
        app.eyeCol = Color4(1.0f, 0.82f, 0.28f);
        app.hairStyle = 12;
        app.headgear = 5;
        app.outfitStyle = 7;
        app.pauldronStyle = 6;
        app.backProp = 1;
        app.eyeStyle = 1;
        app.armorMetal = false;

        drawSupportAnimeRig(app, animTime, attackSwing, isMoving, 4.6f,
            28.0f, 44.0f, 14.0f, 26.0f,
            [&]() {
                float floatY = 4.2f + std::sin(animTime * 4.5f) * 0.7f;
                glPushMatrix();
                glTranslatef(-2.4f, floatY, 0.0f);
                glRotatef(animTime * 95.0f, 0.0f, 1.0f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(1.05f, 1.45f, 2.4f, 8, colGold());
                glTranslatef(0.0f, 1.8f, 0.0f);
                Renderer3D::setEmissive(Color4(1.0f, 0.85f, 0.25f), 0.7f);
                Renderer3D::drawOctahedron(1.15f, Color4(1.0f, 0.94f, 0.45f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                glPushMatrix();
                glRotatef(-36.0f, 0, 0, 1);
                glTranslatef(0.0f, 3.0f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(0.26f, 0.26f, 11.5f, 6, colGold());
                glTranslatef(0.0f, 6.2f, 0.0f);
                Renderer3D::setEmissive(Color4(1.0f, 0.85f, 0.22f), 0.65f);
                Renderer3D::drawOctahedron(1.35f, colGold());
                Renderer3D::clearEmissive();
                glPopMatrix();
            },
            [&]() {
                glPushMatrix();
                glTranslatef(0.4f, 0.2f, 0.4f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawBox(1.8f, 0.6f, 2.2f, colGold());
                glPopMatrix();
            }
        );
    }

    // 12C. MAGICAL AERIAL MINING BALLOON (ArcaneAirship: flies overhead & extracts 220G ore via sky beam)
    static void drawArcaneBalloon(float animTime, float attackSwing = 0.0f, int oreCarried = 0, int maxCap = 220, bool isMoving = true, bool isMining = false) {
        (void)attackSwing;
        glPushMatrix();
        float bobY = std::sin(animTime * 2.8f) * 1.4f;
        float tiltZ = isMoving ? -6.5f : std::sin(animTime * 2.0f) * 2.2f;
        glTranslatef(0.0f, bobY, 0.0f);
        glRotatef(tiltZ, 0.0f, 0.0f, 1.0f);

        // 1. Enchanted Striped Sapphire-Violet Envelope Balloon Dome
        glPushMatrix();
        glTranslatef(0.0f, 8.8f, 0.0f);
        glScalef(1.18f, 1.28f, 1.05f);
        Renderer3D::drawSphere(7.2f, 12, 16, Color4(0.16f, 0.34f, 0.72f));
        Renderer3D::setGoldMaterial(85.0f);
        Renderer3D::drawTorus(7.05f, 0.32f, 8, 18, colGold());
        glPushMatrix();
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        Renderer3D::drawTorus(7.08f, 0.26f, 8, 18, colGold());
        glPopMatrix();
        glPushMatrix();
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        Renderer3D::drawTorus(7.08f, 0.26f, 8, 18, colBrightGold());
        glPopMatrix();
        // Glowing Runic Apex Beacon
        glTranslatef(0.0f, 7.6f, 0.0f);
        Renderer3D::setEmissive(Color4(0.35f, 0.94f, 1.0f), 0.75f);
        Renderer3D::drawOctahedron(1.4f, Color4(0.35f, 0.94f, 1.0f));
        Renderer3D::clearEmissive();
        Renderer3D::resetMaterial();
        glPopMatrix();

        // 2. Brass Rigging Ropes & Glowing Aether Burner Flame
        Renderer3D::setMetalMaterial();
        for (float rx : { -3.4f, 3.4f }) {
            for (float rz : { -2.4f, 2.4f }) {
                glPushMatrix();
                glTranslatef(rx * 0.78f, 0.5f, rz * 0.78f);
                Renderer3D::drawCylinder(0.14f, 0.14f, 6.6f, 5, colGold());
                glPopMatrix();
            }
        }
        Renderer3D::setEmissive(Color4(0.35f, 0.88f, 1.0f), 0.85f);
        glPushMatrix();
        glTranslatef(0.0f, 0.2f, 0.0f);
        Renderer3D::drawSphere(1.45f, 8, 10, Color4(0.40f, 0.96f, 1.0f));
        glPopMatrix();
        Renderer3D::clearEmissive();
        Renderer3D::resetMaterial();

        // 3. Suspended Timber & Gold Airship Gondola Basket + Anime Sky-Pilot + Propellers
        glPushMatrix();
        glTranslatef(0.0f, -4.4f, 0.0f);
        Renderer3D::drawBox(6.8f, 2.8f, 4.6f, colDarkWood());
        Renderer3D::setGoldMaterial();
        Renderer3D::drawBox(7.2f, 0.6f, 5.0f, colGold());
        Renderer3D::resetMaterial();

        // Animated Anime Female Sky-Aeronaut Captain inside Gondola
        glPushMatrix();
        glTranslatef(1.2f, -3.2f, 0.0f);
        AnimeAppearance pilotApp;
        pilotApp.gender = AnimeGender::Female;
        pilotApp.scale = 0.72f;
        pilotApp.skinCol = colSkin();
        pilotApp.hairCol = Color4(0.88f, 0.62f, 0.24f);
        pilotApp.hairTipCol = Color4(0.98f, 0.84f, 0.42f);
        pilotApp.armorCol = Color4(0.16f, 0.34f, 0.72f);
        pilotApp.secondaryCol = colDarkLeather();
        pilotApp.clothCol = Color4(0.20f, 0.44f, 0.82f);
        pilotApp.trimCol = colGold();
        pilotApp.eyeCol = Color4(0.28f, 0.82f, 0.98f);
        pilotApp.hairStyle = 1;
        pilotApp.headgear = 11;
        pilotApp.outfitStyle = 4;
        pilotApp.pauldronStyle = 5;
        pilotApp.backProp = 1;
        pilotApp.armorMetal = false;
        AnimePoseAngles pap;
        pap.shPitchR = 46.0f; pap.elbR = 32.0f;
        pap.shPitchL = 46.0f; pap.elbL = 32.0f;
        pap.headYaw = std::sin(animTime * 1.4f) * 18.0f;
        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            pilotApp, animTime, 0.0f, false, [&]() { return pap; },
            [&]() {}, [&]() {}, [&]() {}, [&]() {}
        );
        glPopMatrix();

        // Gold Ore Bin Fill Level Inside Gondola
        float fillFrac = (maxCap > 0) ? std::clamp((float)oreCarried / (float)maxCap, 0.0f, 1.0f) : 0.0f;
        if (fillFrac > 0.05f) {
            glPushMatrix();
            glTranslatef(0.0f, 1.1f, 0.0f);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawBox(4.8f, 1.2f + fillFrac * 1.4f, 3.2f, colBrightGold());
            Renderer3D::resetMaterial();
            glPopMatrix();
        }

        // Aft & Twin Lateral Spinning Brass Propellers
        float propSpin = animTime * 720.0f;
        for (float pz : { -2.9f, 2.9f }) {
            glPushMatrix();
            glTranslatef(-2.6f, 0.2f, pz);
            glRotatef(propSpin, 1.0f, 0.0f, 0.0f);
            Renderer3D::drawBox(0.3f, 3.2f, 0.55f, colGold());
            Renderer3D::drawBox(0.3f, 0.55f, 3.2f, colGold());
            glPopMatrix();
        }

        // 4. Downward Arcane Extraction Beam (pulses brightly to terrain at y=-32 when mining ore!)
        if (isMining) {
            float beamPulse = 0.65f + 0.35f * std::sin(animTime * 12.0f);
            glPushMatrix();
            glTranslatef(0.0f, -15.5f, 0.0f);
            Renderer3D::setEmissive(Color4(0.30f, 0.96f, 1.0f), 0.95f * beamPulse);
            Renderer3D::drawCylinder(2.6f * beamPulse, 0.7f, 28.0f, 10, Color4(0.35f, 0.96f, 1.0f, 0.68f));
            glTranslatef(0.0f, -13.0f, 0.0f);
            Renderer3D::drawTorus(4.4f * beamPulse, 0.38f, 6, 16, colBrightGold());
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        glPopMatrix();

        glPopMatrix();
    }

    // 12D. 20-METER (100U) ALLIED TITAN CYCLOPS (10,000G | 600S CD | 10 BILLION DAMAGE | STAGE 5-1+ ONLY)
    static void drawCyclops(float walkAnim, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0.0f, 0.0f, 22.0f, 22.0f, 0.65f);

        // Ground Colossal Titan Aura Ring
        glPushMatrix();
        glTranslatef(0.0f, 0.25f, 0.0f);
        glRotatef(walkAnim * 28.0f, 0.0f, 1.0f, 0.0f);
        Renderer3D::setEmissive(Color4(1.0f, 0.35f, 0.16f), 0.72f);
        Renderer3D::drawTorus(22.0f, 0.65f, 8, 24, Color4(1.0f, 0.42f, 0.16f, 0.85f));
        Renderer3D::clearEmissive();
        glPopMatrix();

        Color4 titanSkin(0.54f, 0.42f, 0.34f);
        Color4 titanHide(0.32f, 0.22f, 0.16f);
        Color4 bronzeArmor(0.68f, 0.50f, 0.22f);

        BipedalPose p = computeBipedalPose(walkAnim, attackSwing, isMoving, 4.2f, 1.8f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 5.10f;
        app.widthScale = 1.24f;
        app.isBoss = true;
        app.skinCol = titanSkin;
        app.hairCol = Color4(0.18f, 0.12f, 0.10f);
        app.hairTipCol = Color4(1.0f, 0.35f, 0.16f);
        app.armorCol = bronzeArmor;
        app.secondaryCol = titanHide;
        app.clothCol = titanHide;
        app.trimCol = colGold();
        app.eyeCol = Color4(1.0f, 0.35f, 0.12f);
        app.auraCol = Color4(1.0f, 0.42f, 0.16f);
        app.hairStyle = 15;
        app.headgear = 7;
        app.outfitStyle = 8;
        app.pauldronStyle = 2;
        app.backProp = 0;
        app.eyeStyle = 1;
        app.armorMetal = true;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchL = p.shPitchL * 0.7f;
        ap.shPitchR = p.shPitchR * 1.1f + attackSwing * 55.0f;
        ap.elbR = 22.0f + attackSwing * 28.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                Renderer3D::setMetalMaterial();
                Renderer3D::drawBox(1.8f, 2.0f, 1.8f, colIron());
                Renderer3D::resetMaterial();
            },
            [&]() {
                glRotatef(-72.0f, 0, 0, 1);
                glTranslatef(0.0f, 5.2f, 0.0f);
                Renderer3D::drawCylinder(0.65f, 1.65f, 11.5f, 8, colDarkWood());
                Renderer3D::setMetalMaterial();
                glTranslatef(0.0f, 4.8f, 0.0f);
                Renderer3D::drawTorus(1.65f, 0.34f, 6, 12, colIron());
                glTranslatef(0.0f, 1.3f, 0.0f);
                Renderer3D::setEmissive(Color4(1.0f, 0.35f, 0.14f), 0.75f);
                Renderer3D::drawOctahedron(1.55f, Color4(1.0f, 0.55f, 0.18f));
                Renderer3D::clearEmissive();
                Renderer3D::resetMaterial();
            },
            [&]() {
                // Single Central Blazing Crimson-Gold Cyclops Eye!
                glPushMatrix();
                glTranslatef(1.05f, 1.32f, 0.0f);
                Renderer3D::setEmissive(Color4(1.0f, 0.28f, 0.10f), 1.15f);
                Renderer3D::drawSphere(0.46f, 8, 8, Color4(1.0f, 0.85f, 0.25f));
                glTranslatef(0.28f, 0.0f, 0.0f);
                Renderer3D::drawSphere(0.26f, 6, 6, Color4(1.0f, 0.16f, 0.12f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            },
            [&]() {}
        );
        glPopMatrix();
    }

    // 13. ASCENDED SOVEREIGN KNIGHT (100-SACRIFICE APEX EVOLUTION OF STAGE 1-1 KNIGHT: 5X ATK / 4X TANK)
    static void drawAscendedKnight(float walkAnim, float attackSwing = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 8.2f, 8.2f, 0.58f);
        bool isDrawn = (weaponDrawBlend >= 0.48f);
        float reachBlend = (weaponDrawBlend > 0.04f && weaponDrawBlend < 0.96f) ? std::sin(weaponDrawBlend * 3.14159f) : 0.0f;

        // Dual Rotating Sacred Gold-White Runic Ground Rings
        float auraPulse = 0.85f + 0.15f * std::sin(walkAnim * 5.0f);
        glPushMatrix();
        glTranslatef(0.0f, 0.16f, 0.0f);
        glRotatef(walkAnim * 40.0f, 0.0f, 1.0f, 0.0f);
        Renderer3D::setEmissive(Color4(1.0f, 0.86f, 0.24f), 0.55f);
        Renderer3D::drawTorus(9.4f, 0.30f, 10, 24, Color4(1.0f, 0.88f, 0.28f, 0.65f * auraPulse));
        Renderer3D::drawTorus(6.2f, 0.20f, 8, 18, Color4(0.95f, 0.96f, 1.0f, 0.55f * auraPulse));
        Renderer3D::clearEmissive();
        glPopMatrix();

        BipedalPose p = computeBipedalPose(walkAnim, attackSwing, isMoving, 5.4f, 2.4f);
        Color4 royalWhite(0.96f, 0.96f, 0.99f);
        Color4 crimsonRoyal(0.76f, 0.12f, 0.16f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.38f;
        app.widthScale = 1.12f;
        app.isBoss = true;
        app.skinCol = colSkin();
        app.hairCol = colBrightGold();
        app.hairTipCol = royalWhite;
        app.armorCol = colGold();
        app.secondaryCol = royalWhite;
        app.clothCol = crimsonRoyal;
        app.trimCol = colBrightGold();
        app.eyeCol = Color4(0.25f, 0.65f, 1.0f);
        app.auraCol = colBrightGold();
        app.hairStyle = 13;
        app.headgear = 5;
        app.outfitStyle = 0;
        app.pauldronStyle = 3;
        app.backProp = 2;
        app.eyeStyle = 1;
        app.armorMetal = true;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = (isDrawn ? (24.0f + p.shPitchR) : (p.shPitchR * 0.4f - 6.0f)) - reachBlend * 24.0f;
        ap.shRollR  = p.shRollR - reachBlend * 40.0f;
        ap.elbR     = (isDrawn ? p.elbR : 14.0f) + reachBlend * 40.0f;
        ap.shPitchL = 22.0f + p.shPitchL;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, walkAnim, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                glPushMatrix();
                glTranslatef(0.9f, 0.6f, -1.35f);
                glRotatef(108.0f, 0, 1, 0);
                drawStyledShield(9.0f, 13.4f, 2.2f, walkAnim, colGold());
                glPopMatrix();
            },
            [&]() {
                if (isDrawn) {
                    glPushMatrix();
                    glRotatef(-68.0f, 0, 0, 1);
                    Renderer3D::setEmissive(Color4(1.0f, 0.82f, 0.22f), 0.35f);
                    drawStyledSword(21.5f, 1.25f, walkAnim);
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                }
            },
            [&]() {
                glPushMatrix();
                glTranslatef(-1.6f, 2.2f, 0.0f);
                glRotatef(90.0f, 0, 0, 1);
                Renderer3D::setEmissive(Color4(1.0f, 0.88f, 0.28f), 0.80f);
                Renderer3D::drawTorus(2.4f, 0.25f, 8, 18, colBrightGold());
                Renderer3D::clearEmissive();
                glPopMatrix();
            },
            [&]() {
                drawHipScabbard(-0.6f, 6.2f, -2.5f, !isDrawn, colDarkLeather(), colGold(), colBrightGold());
                drawArmorSkinFlourishes(12.4f, 2.6f, walkAnim);
            }
        );
        glPopMatrix();
    }

    // --- 22. ENDLESS MODE MINI-BOSS 1: GRAVE TITAN GOLEM (DAY 5, 30...) ---
    static void drawMiniBossGraveTitan(float animTime, float attackSwing = 0.0f, bool isMoving = true, bool isWindup = false) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 11.5f, 11.5f, 0.62f);

        BipedalPose p = computeBipedalPose(animTime, isWindup ? 0.0f : attackSwing, isMoving && !isWindup, 3.2f, 4.0f);
        Color4 stoneMain(0.26f, 0.25f, 0.27f);
        Color4 stoneDark(0.18f, 0.18f, 0.20f);
        Color4 mossAccent(0.15f, 0.30f, 0.18f);
        Color4 runeGreen(0.25f, 0.98f, 0.42f, 0.95f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.75f;
        app.widthScale = 1.24f;
        app.hipHunch = 8.0f;
        app.isUndead = true;
        app.isBoss = true;
        app.skinCol = stoneMain;
        app.hairCol = mossAccent;
        app.hairTipCol = runeGreen;
        app.armorCol = stoneDark;
        app.secondaryCol = stoneMain;
        app.clothCol = mossAccent;
        app.trimCol = runeGreen;
        app.eyeCol = runeGreen;
        app.auraCol = runeGreen;
        app.hairStyle = 15;
        app.headgear = 4;
        app.outfitStyle = 8;
        app.pauldronStyle = 2;
        app.backProp = 0;
        app.eyeStyle = 1;
        app.armorMetal = true;

        float slam = isWindup ? (115.0f + std::sin(animTime * 14.0f) * 8.0f)
                              : ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 85.0f : 0.0f);
        AnimePoseAngles ap = toAnimePose(p);
        ap.torsoLean = isWindup ? -14.0f : p.torsoLean * 0.5f;
        ap.shPitchL = 22.0f + slam + p.shPitchL * 0.35f;
        ap.shPitchR = 22.0f + slam + p.shPitchR * 0.35f;
        ap.elbL = 28.0f; ap.elbR = 28.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving && !isWindup, [&]() { return ap; },
            [&]() {
                Renderer3D::setMetalMaterial(20.0f);
                Renderer3D::drawBox(2.8f, 2.6f, 2.8f, stoneDark);
            },
            [&]() {
                Renderer3D::setMetalMaterial(20.0f);
                Renderer3D::drawBox(2.8f, 2.6f, 2.8f, stoneDark);
            },
            [&]() {
                glPushMatrix();
                glTranslatef(1.05f, 1.32f, 0.0f);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::drawSphere(0.55f, 6, 6, runeGreen);
                Renderer3D::resetMaterial();
                glPopMatrix();
            },
            [&]() {
                glPushMatrix();
                glTranslatef(1.25f, 10.6f, 0.0f);
                Renderer3D::setCrystalMaterial(85.0f);
                Renderer3D::drawSphere(1.15f, 8, 8, runeGreen);
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
        );
        glPopMatrix();
    }

    // --- 23. ENDLESS MODE MINI-BOSS 2: ABYSSAL JUGGERNAUT BUTCHER (DAY 10, 35...) ---
    static void drawMiniBossAbyssalButcher(float animTime, float attackSwing = 0.0f, bool isMoving = true, bool isWindup = false) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 11.0f, 11.0f, 0.62f);

        BipedalPose p = computeBipedalPose(animTime, isWindup ? 0.0f : attackSwing, isMoving && !isWindup, 4.0f, 6.0f);
        Color4 bloodIron(0.22f, 0.14f, 0.14f);
        Color4 darkGreave(0.18f, 0.16f, 0.16f);
        Color4 crimsonGlow(1.0f, 0.12f, 0.12f, 0.95f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.70f;
        app.widthScale = 1.20f;
        app.hipHunch = 10.0f;
        app.isUndead = true;
        app.isBoss = true;
        app.skinCol = Color4(0.35f, 0.22f, 0.22f);
        app.hairCol = Color4(0.14f, 0.06f, 0.06f);
        app.hairTipCol = crimsonGlow;
        app.armorCol = bloodIron;
        app.secondaryCol = darkGreave;
        app.clothCol = Color4(0.45f, 0.08f, 0.08f);
        app.trimCol = crimsonGlow;
        app.eyeCol = crimsonGlow;
        app.auraCol = crimsonGlow;
        app.hairStyle = 10;
        app.headgear = 7;
        app.outfitStyle = 8;
        app.pauldronStyle = 2;
        app.backProp = 0;
        app.eyeStyle = 2;
        app.armorMetal = true;

        float cleave = isWindup ? 72.0f : ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 85.0f : 0.0f);
        AnimePoseAngles ap = toAnimePose(p);
        ap.torsoLean = isWindup ? -22.0f : p.torsoLean * 0.7f;
        ap.shPitchL = 24.0f + cleave + p.shPitchL * 0.4f;
        ap.shPitchR = 24.0f + cleave + p.shPitchR * 0.4f;
        ap.elbL = 32.0f; ap.elbR = 32.0f;

        auto drawCleaver = [&]() {
            glPushMatrix();
            glRotatef(-58.0f, 0, 0, 1);
            glTranslatef(0.0f, 4.2f, 0.0f);
            Renderer3D::setMetalMaterial(70.0f);
            Renderer3D::drawBox(3.4f, 8.8f, 0.7f, Color4(0.45f, 0.40f, 0.42f));
            glTranslatef(1.8f, -0.4f, 0.0f);
            Renderer3D::drawBox(0.9f, 7.2f, 0.55f, Color4(0.68f, 0.12f, 0.12f));
            glPopMatrix();
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving && !isWindup, [&]() { return ap; },
            drawCleaver, drawCleaver, [&]() {},
            [&]() {
                Renderer3D::setMetalMaterial(60.0f);
                for (int c = 0; c < 3; ++c) {
                    glPushMatrix();
                    glTranslatef(0.0f, 9.2f + (float)c * 1.1f, 0.0f);
                    Renderer3D::drawTorus(1.45f, 0.18f, 6, 14, Color4(0.35f, 0.35f, 0.38f));
                    glPopMatrix();
                }
            }
        );
        glPopMatrix();
    }

    // --- 24. ENDLESS MODE MINI-BOSS 3: DREAD REVENANT WARLORD (DAY 15, 40...) ---
    static void drawMiniBossDreadRevenant(float animTime, float attackSwing = 0.0f, bool isMoving = true, bool isWindup = false) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 10.5f, 10.5f, 0.60f);

        BipedalPose p = computeBipedalPose(animTime, isWindup ? 0.0f : attackSwing, isMoving && !isWindup, 3.6f, 3.0f);
        Color4 plateCol(0.14f, 0.18f, 0.28f);
        Color4 cyanSoul(0.25f, 0.9f, 1.0f, 0.95f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.65f;
        app.widthScale = 1.12f;
        app.isUndead = true;
        app.isBoss = true;
        app.skinCol = colBone();
        app.hairCol = Color4(0.16f, 0.45f, 0.78f);
        app.hairTipCol = cyanSoul;
        app.armorCol = plateCol;
        app.secondaryCol = colIron();
        app.clothCol = Color4(0.10f, 0.25f, 0.45f);
        app.trimCol = colGold();
        app.eyeCol = cyanSoul;
        app.auraCol = cyanSoul;
        app.hairStyle = 13;
        app.headgear = 13;
        app.outfitStyle = 0;
        app.pauldronStyle = 3;
        app.backProp = 1;
        app.eyeStyle = 2;
        app.armorMetal = true;

        float slash = isWindup ? 115.0f : ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 86.0f : 0.0f);
        AnimePoseAngles ap = toAnimePose(p);
        ap.torsoLean = isWindup ? 12.0f : p.torsoLean * 0.6f;
        ap.shPitchL = 24.0f + p.shPitchL * 0.3f; ap.elbL = 38.0f;
        ap.shPitchR = 28.0f + slash + p.shPitchR * 0.3f; ap.elbR = 34.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving && !isWindup, [&]() { return ap; },
            [&]() {
                glPushMatrix();
                glTranslatef(0.9f, 0.8f, -1.1f);
                glRotatef(104.0f, 0, 1, 0);
                drawStyledShield(6.0f, 11.0f, 1.2f, animTime, Color4(0.16f, 0.20f, 0.30f));
                glPopMatrix();
            },
            [&]() {
                glPushMatrix();
                glRotatef(-62.0f, 0, 0, 1);
                glTranslatef(0.0f, 2.2f, 0.0f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawCylinder(0.35f, 0.35f, 4.2f, 6, colGold());
                glTranslatef(0.0f, 2.2f, 0.0f);
                Renderer3D::drawBox(3.8f, 0.6f, 0.6f, colGold());
                glTranslatef(0.0f, 6.2f, 0.0f);
                Renderer3D::setCrystalMaterial(85.0f);
                Renderer3D::drawDiamondBlade(1.9f, 12.0f, 0.55f, Color4(0.3f, 0.85f, 1.0f, 0.95f), cyanSoul);
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                glPushMatrix();
                glTranslatef(1.25f, 10.6f, 0.0f);
                Renderer3D::setCrystalMaterial(85.0f);
                Renderer3D::drawSphere(0.95f, 8, 8, cyanSoul);
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
        );
        glPopMatrix();
    }

    // --- 25. ENDLESS MODE MINI-BOSS 4: BLIGHT BEHEMOTH (DAY 20, 45...) ---
    static void drawMiniBossBlightBehemoth(float animTime, float attackSwing = 0.0f, bool isMoving = true, bool isWindup = false) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 12.0f, 12.0f, 0.62f);

        BipedalPose p = computeBipedalPose(animTime, isWindup ? 0.0f : attackSwing, isMoving && !isWindup, 2.8f, 5.0f);
        Color4 blightSkin(0.26f, 0.36f, 0.18f);
        Color4 blightDark(0.20f, 0.28f, 0.14f);
        Color4 acidGlow(0.4f, 1.0f, 0.18f, 0.95f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.78f;
        app.widthScale = 1.32f;
        app.hipHunch = 14.0f;
        app.isUndead = true;
        app.isBoss = true;
        app.skinCol = blightSkin;
        app.hairCol = blightDark;
        app.hairTipCol = acidGlow;
        app.armorCol = blightDark;
        app.secondaryCol = blightSkin;
        app.clothCol = blightDark;
        app.trimCol = acidGlow;
        app.eyeCol = acidGlow;
        app.auraCol = acidGlow;
        app.hairStyle = 14;
        app.headgear = 0;
        app.outfitStyle = 8;
        app.pauldronStyle = 2;
        app.backProp = 0;
        app.eyeStyle = 2;
        app.armorMetal = false;

        float slam = isWindup ? 95.0f : ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 72.0f : 0.0f);
        AnimePoseAngles ap = toAnimePose(p);
        ap.torsoLean = isWindup ? -18.0f : p.torsoLean * 0.5f;
        ap.shPitchL = 20.0f + slam + p.shPitchL * 0.35f;
        ap.shPitchR = 20.0f + slam + p.shPitchR * 0.35f;
        ap.elbL = 30.0f; ap.elbR = 30.0f;

        auto drawBoneClub = [&]() {
            glPushMatrix();
            glRotatef(-58.0f, 0, 0, 1);
            glTranslatef(0.0f, 3.0f, 0.0f);
            Renderer3D::setBoneMaterial();
            Renderer3D::drawCylinder(1.2f, 0.85f, 7.0f, 6, colBone());
            glPopMatrix();
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving && !isWindup, [&]() { return ap; },
            drawBoneClub, drawBoneClub, [&]() {},
            [&]() {
                glPushMatrix();
                glTranslatef(0.35f, 9.6f, 0.0f);
                Renderer3D::setClothMaterial();
                Renderer3D::drawSphere(1.85f, 8, 8, blightSkin);
                for (int b = 0; b < 6; ++b) {
                    float ba = (float)b * 1.05f;
                    glPushMatrix();
                    glTranslatef(std::cos(ba) * 1.75f, (float)(b % 3) * 0.7f - 0.5f, std::sin(ba) * 1.75f);
                    Renderer3D::setCrystalMaterial(80.0f);
                    Renderer3D::drawSphere(0.46f, 6, 6, acidGlow);
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
                glPopMatrix();
            }
        );
        glPopMatrix();
    }

    // --- 26. ENDLESS MODE MINI-BOSS 5: NETHER VOID COLOSSUS (DAY 25, 50...) ---
    static void drawMiniBossNetherColossus(float animTime, float attackSwing = 0.0f, bool isMoving = true, bool isWindup = false) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 12.5f, 12.5f, 0.65f);

        float hoverBob = 1.6f + std::sin(animTime * 2.5f) * 1.5f + (isWindup ? 1.8f : 0.0f);
        glTranslatef(0, hoverBob, 0);

        Color4 voidArmor(0.12f, 0.08f, 0.18f);
        Color4 netherPurple(0.92f, 0.18f, 1.0f, 0.95f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.85f;
        app.widthScale = 1.16f;
        app.isUndead = true;
        app.isBoss = true;
        app.skinCol = voidArmor;
        app.hairCol = netherPurple;
        app.hairTipCol = Color4(0.65f, 0.12f, 0.95f);
        app.armorCol = voidArmor;
        app.secondaryCol = Color4(0.20f, 0.12f, 0.28f);
        app.clothCol = voidArmor;
        app.trimCol = netherPurple;
        app.eyeCol = netherPurple;
        app.auraCol = netherPurple;
        app.hairStyle = 7;
        app.headgear = 7;
        app.outfitStyle = 10;
        app.pauldronStyle = 2;
        app.backProp = 5;
        app.eyeStyle = 1;
        app.armorMetal = true;

        float hoverTilt = isMoving ? -10.0f : 0.0f;
        float hammerSwing = isWindup ? 122.0f : ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 82.0f : 0.0f);
        AnimePoseAngles ap;
        ap.hipL = hoverTilt - 6.0f; ap.kneeL = -16.0f;
        ap.hipR = hoverTilt + 6.0f; ap.kneeR = -16.0f;
        ap.torsoLean = isWindup ? 14.0f : hoverTilt * 0.4f;
        ap.shPitchL = isWindup ? 105.0f : 24.0f; ap.elbL = 38.0f;
        ap.shPitchR = 26.0f + hammerSwing; ap.elbR = 32.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, false, [&]() { return ap; },
            [&]() {
                Renderer3D::setCrystalMaterial(95.0f);
                Renderer3D::drawOctahedron(1.55f, netherPurple);
            },
            [&]() {
                glPushMatrix();
                glRotatef(-58.0f, 0, 0, 1);
                glTranslatef(0.0f, 4.2f, 0.0f);
                Renderer3D::setMetalMaterial();
                Renderer3D::drawCylinder(0.45f, 0.45f, 14.0f, 6, Color4(0.2f, 0.15f, 0.25f));
                glTranslatef(0.0f, 6.8f, 0.0f);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::drawBox(4.5f, 3.8f, 6.2f, Color4(0.18f, 0.10f, 0.28f));
                glTranslatef(0.0f, 0.0f, 3.2f);
                Renderer3D::drawBox(4.0f, 3.2f, 0.7f, netherPurple);
                glTranslatef(0.0f, 0.0f, -6.4f);
                Renderer3D::drawBox(4.0f, 3.2f, 0.7f, netherPurple);
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                float corePulse = 1.0f + 0.18f * std::sin(animTime * (isWindup ? 12.0f : 5.0f));
                glPushMatrix();
                glTranslatef(1.25f, 10.8f, 0.0f);
                glScalef(corePulse, corePulse, corePulse);
                Renderer3D::setCrystalMaterial(95.0f);
                Renderer3D::drawSphere(1.0f, 8, 8, netherPurple);
                Renderer3D::resetMaterial();
                glPopMatrix();

                for (int o = 0; o < 4; ++o) {
                    float oa = animTime * (isWindup ? 5.0f : 2.0f) + (float)o * 1.57f;
                    glPushMatrix();
                    glTranslatef(std::cos(oa) * 3.6f, 11.4f + std::sin(oa * 1.5f) * 0.9f, std::sin(oa) * 3.6f);
                    Renderer3D::setCrystalMaterial(90.0f);
                    Renderer3D::drawOctahedron(0.75f, netherPurple);
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
            }
        );
        glPopMatrix();
    }

    // --- ACT V: VAMPIRE DOMINION FACTION SHARED BUILDERS & 6 ARTICULATED MODELS ---
    static void drawVampireHead(float yOff, Color4 hairCol, bool hasCrown = false, Color4 crownCol = Color4(0.85f, 0.15f, 0.22f)) {
        Color4 paleSkin(0.76f, 0.74f, 0.78f);
        Color4 eyeGlow(1.0f, 0.12f, 0.15f);
        Color4 fangWhite(0.98f, 0.96f, 0.95f);

        glPushMatrix();
        glTranslatef(0.15f, yOff, 0.0f);
        if (s_dlgPose.active) {
            glRotatef(s_dlgPose.headYaw, 0, 1, 0);
            glRotatef(s_dlgPose.headPitch, 0, 0, 1);
            glRotatef(s_dlgPose.headRoll, 1, 0, 0);
        }
        // Sculpted Aristocratic Pale Skull
        Renderer3D::drawSphere(1.95f, 12, 12, paleSkin);
        // Pointed Vampire Ears
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(-0.2f, 0.15f, (float)s * 1.95f);
            glRotatef((float)s * 65.0f, 1, 0, 0);
            Renderer3D::drawCone(0.42f, 1.35f, 5, paleSkin);
            glPopMatrix();
        }
        // Flowing Swept Gothic Hair
        glPushMatrix();
        glTranslatef(-0.55f, 0.25f, 0.0f);
        Renderer3D::drawSphere(1.9f, 10, 10, hairCol);
        glPopMatrix();
        // Glowing Crimson Vampire Eyes (+X)
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(1.82f, 0.35f, (float)s * 0.65f);
            Renderer3D::setCrystalMaterial(90.0f);
            Renderer3D::drawSphere(0.28f, 6, 6, eyeGlow);
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        // Sharp White Fangs
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(1.75f, -0.78f, (float)s * 0.42f);
            glRotatef(180.0f, 1, 0, 0);
            Renderer3D::drawCone(0.16f, 0.55f, 4, fangWhite);
            glPopMatrix();
        }
        if (hasCrown) {
            glPushMatrix();
            glTranslatef(0.0f, 1.75f, 0.0f);
            Renderer3D::setMetalMaterial(85.0f);
            Renderer3D::drawCylinder(1.65f, 1.35f, 0.85f, 8, crownCol);
            for (int k = 0; k < 5; k++) {
                float ang = (float)k * 1.2566f;
                glPushMatrix();
                glTranslatef(std::cos(ang) * 1.45f, 0.9f, std::sin(ang) * 1.45f);
                Renderer3D::drawCone(0.32f, 1.3f, 4, Color4(0.95f, 0.22f, 0.28f));
                glPopMatrix();
            }
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawVampireHighCollar(float yOff, float scaleW, Color4 capeCol, Color4 trimCol) {
        glPushMatrix();
        glTranslatef(-1.4f, yOff, 0.0f);
        // Sweeping Gothic Draped Cape behind back (-X)
        glPushMatrix();
        glRotatef(-18.0f, 0, 0, 1);
        glTranslatef(-1.2f, -3.5f * scaleW, 0.0f);
        Renderer3D::drawBox(0.75f, 8.2f * scaleW, 5.8f * scaleW, capeCol);
        glPopMatrix();
        // High Flared Dracula Collar framing neck
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(0.35f, 1.4f * scaleW, (float)s * 1.9f * scaleW);
            glRotatef((float)s * 18.0f, 1, 0, 0);
            glRotatef(-20.0f, 0, 0, 1);
            Renderer3D::drawBox(1.8f * scaleW, 2.8f * scaleW, 0.45f, trimCol);
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawVampireBatWings(float animTime, float yOff, float spanScale, float flapAmp, Color4 boneCol, Color4 memCol) {
        float flap = std::sin(animTime * 4.5f) * flapAmp;
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(-1.6f, yOff, (float)s * 1.2f);
            glRotatef((float)s * (26.0f + flap), 0, 1, 0);
            glRotatef((float)s * (-12.0f + flap * 0.4f), 1, 0, 0);
            // Wing Bone Rib
            glPushMatrix();
            glTranslatef(-2.2f * spanScale, 1.8f * spanScale, (float)s * 2.5f * spanScale);
            glRotatef((float)s * 35.0f, 1, 0, 0);
            Renderer3D::drawCylinder(0.30f * spanScale, 0.18f * spanScale, 5.8f * spanScale, 6, boneCol);
            glPopMatrix();
            // Dark Crimson Leathery Wing Membrane
            glPushMatrix();
            glTranslatef(-2.0f * spanScale, 0.4f * spanScale, (float)s * 2.8f * spanScale);
            glRotatef((float)s * 18.0f, 0, 1, 0);
            Renderer3D::drawBox(0.28f, 4.4f * spanScale, 5.4f * spanScale, memCol);
            glPopMatrix();
            glPopMatrix();
        }
    }

    // --- VAMPIRE 1: BLOOD THRALL (Fast Lifesteal Melee Skirmisher) ---
    static void drawVampireThrall(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.5f, 5.5f, 0.45f);
        Color4 darkCloak(0.14f, 0.07f, 0.10f);
        Color4 crimson(0.65f, 0.10f, 0.16f);
        Color4 skin(0.74f, 0.72f, 0.76f);

        BipedalPose p = computeBipedalPose(animTime, attackSwing, isMoving, 6.4f, 8.0f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.04f;
        app.hipHunch = isMoving ? 9.0f : 3.0f;
        app.isVampire = true;
        app.skinCol = skin;
        app.hairCol = Color4(0.10f, 0.08f, 0.10f);
        app.hairTipCol = crimson;
        app.armorCol = darkCloak;
        app.secondaryCol = Color4(0.09f, 0.06f, 0.08f);
        app.clothCol = darkCloak;
        app.trimCol = crimson;
        app.eyeCol = Color4(1.0f, 0.12f, 0.15f);
        app.hairStyle = 9;
        app.headgear = 0;
        app.outfitStyle = 3;
        app.pauldronStyle = 0;
        app.backProp = 3;
        app.eyeStyle = 3;
        app.armorMetal = false;

        float stride = isMoving ? std::sin(animTime * 4.4f) * 32.0f : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchL = ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 78.0f : -stride * 0.6f) + 28.0f;
        ap.shPitchR = ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 85.0f :  stride * 0.6f) + 28.0f;
        ap.elbL = 32.0f; ap.elbR = 32.0f;

        auto drawClaws = [&]() {
            Renderer3D::setMetalMaterial(80.0f);
            for (int c = -1; c <= 1; c++) {
                glPushMatrix();
                glTranslatef(0.7f, 0.0f, (float)c * 0.30f);
                glRotatef(-75.0f, 0, 0, 1);
                Renderer3D::drawCone(0.14f, 1.55f, 4, Color4(0.85f, 0.16f, 0.22f));
                glPopMatrix();
            }
            Renderer3D::resetMaterial();
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            drawClaws, drawClaws, [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- VAMPIRE 2: NOSFERATU BAT STALKER (Winged Swooping Predator) ---
    static void drawVampireBatStalker(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 6.2f, 6.2f, 0.42f);
        float hover = 3.2f + std::sin(animTime * 4.2f) * 1.4f;
        glTranslatef(0.0f, hover, 0.0f);

        Color4 obsCol(0.11f, 0.10f, 0.15f);
        Color4 wingMem(0.45f, 0.06f, 0.12f, 0.92f);
        Color4 skin(0.70f, 0.68f, 0.74f);

        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.02f;
        app.hipHunch = 14.0f;
        app.isVampire = true;
        app.skinCol = skin;
        app.hairCol = Color4(0.06f, 0.06f, 0.08f);
        app.hairTipCol = wingMem;
        app.armorCol = obsCol;
        app.secondaryCol = obsCol;
        app.clothCol = Color4(0.22f, 0.08f, 0.14f);
        app.trimCol = Color4(0.92f, 0.20f, 0.25f);
        app.eyeCol = Color4(1.0f, 0.14f, 0.18f);
        app.hairStyle = 2;
        app.headgear = 11;
        app.outfitStyle = 4;
        app.pauldronStyle = 5;
        app.backProp = 3;
        app.eyeStyle = 3;
        app.armorMetal = false;

        float pAngle = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 90.0f : 35.0f;
        AnimePoseAngles ap;
        ap.hipL = -15.0f + std::sin(animTime * 4.0f) * 8.0f; ap.kneeL = -24.0f;
        ap.hipR = -15.0f + std::sin(animTime * 4.0f) * 8.0f; ap.kneeR = -24.0f;
        ap.shPitchL = pAngle; ap.elbL = 28.0f;
        ap.shPitchR = pAngle; ap.elbR = 28.0f;

        auto drawTalon = [&]() {
            glPushMatrix();
            glRotatef(-85.0f, 0, 0, 1);
            Renderer3D::drawCone(0.20f, 2.4f, 4, Color4(0.92f, 0.2f, 0.25f));
            glPopMatrix();
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, false, [&]() { return ap; },
            drawTalon, drawTalon, [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- VAMPIRE 3: CRIMSON ARBALEST (Gothic Blood Crossbowman) ---
    static void drawVampireCrossbow(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.8f, 5.8f, 0.46f);
        Color4 velvet(0.28f, 0.06f, 0.10f);
        Color4 darkMetal(0.18f, 0.18f, 0.22f);
        Color4 skin(0.78f, 0.75f, 0.80f);

        BipedalPose p = computeBipedalPose(animTime, attackSwing, isMoving, 5.0f, 0.0f);
        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 1.05f;
        app.isVampire = true;
        app.skinCol = skin;
        app.hairCol = Color4(0.75f, 0.75f, 0.82f);
        app.hairTipCol = velvet;
        app.armorCol = velvet;
        app.secondaryCol = darkMetal;
        app.clothCol = velvet;
        app.trimCol = Color4(0.85f, 0.15f, 0.20f);
        app.eyeCol = Color4(1.0f, 0.14f, 0.20f);
        app.hairStyle = 13;
        app.headgear = 2;
        app.outfitStyle = 3;
        app.pauldronStyle = 5;
        app.backProp = 3;
        app.eyeStyle = 3;
        app.armorMetal = true;

        float aimLift = (attackSwing > 0.001f) ? 18.0f * std::sin(attackSwing * 3.14159f) : 0.0f;
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchL = 55.0f + aimLift; ap.elbL = 22.0f;
        ap.shPitchR = 60.0f + aimLift; ap.elbR = 20.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {},
            [&]() {
                glPushMatrix();
                glTranslatef(1.6f, 0.2f, -0.8f);
                Renderer3D::setMetalMaterial(75.0f);
                Renderer3D::drawBox(5.2f, 0.75f, 0.85f, Color4(0.24f, 0.10f, 0.12f));
                glTranslatef(1.8f, 0.0f, 0.0f);
                Renderer3D::drawBox(0.75f, 0.5f, 5.2f, darkMetal);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::drawBox(3.4f, 0.35f, 0.35f, Color4(1.0f, 0.18f, 0.22f));
                Renderer3D::resetMaterial();
                glPopMatrix();
            },
            [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- VAMPIRE 4: DREAD VAMPIRE NIGHTMARE KNIGHT (Mounted Shadow Steed & Lance) ---
    static void drawVampireNightmare(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 9.5f, 9.5f, 0.56f);
        float gallop = isMoving ? std::sin(animTime * 5.0f) : 0.0f;
        float bob = isMoving ? std::abs(gallop) * 1.1f : 0.0f;

        Color4 steedObsidian(0.08f, 0.07f, 0.10f);
        Color4 crimsonPlate(0.45f, 0.08f, 0.14f);
        Color4 glowingRed(1.0f, 0.14f, 0.18f);

        // Nightmare Steed Body (+X)
        glPushMatrix();
        glTranslatef(0.0f, 7.8f + bob, 0.0f);
        Renderer3D::drawBox(11.5f, 4.6f, 4.4f, steedObsidian);
        glPushMatrix();
        glTranslatef(0.5f, -0.4f, 0.0f);
        Renderer3D::drawBox(8.6f, 3.2f, 4.8f, crimsonPlate);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(5.4f, 3.0f, 0.0f);
        glRotatef(-28.0f, 0, 0, 1);
        Renderer3D::drawBox(2.6f, 4.8f, 2.4f, steedObsidian);
        glTranslatef(1.8f, 2.4f, 0.0f);
        glRotatef(42.0f, 0, 0, 1);
        Renderer3D::drawBox(3.4f, 2.0f, 2.1f, steedObsidian);
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(1.3f, 0.35f, (float)s * 0.95f);
            Renderer3D::setCrystalMaterial(90.0f);
            Renderer3D::drawSphere(0.26f, 6, 6, glowingRed);
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        glPopMatrix();
        for (int lx = -1; lx <= 1; lx += 2) {
            for (int lz = -1; lz <= 1; lz += 2) {
                float legSwing = gallop * ((lx > 0) ? 28.0f : -28.0f) * (float)lz * 0.7f;
                drawJointedLeg((float)lx * 4.2f, -1.6f, (float)lz * 1.55f, legSwing, -std::abs(legSwing) * 0.4f, 0.0f,
                    3.3f, 3.3f, 0.85f, 0.65f, 0.55f, steedObsidian, steedObsidian, glowingRed, false, false);
            }
        }

        // Winged Nightmare Steed & Seated Dread Vampire Knight Anime Rider
        drawVampireBatWings(animTime, 2.4f, 1.55f, 18.0f, steedObsidian, Color4(0.42f, 0.05f, 0.10f, 0.92f));
        glPushMatrix();
        glTranslatef(-0.5f, 2.5f, 0.0f);
        AnimeAppearance rider;
        rider.gender = AnimeGender::Male;
        rider.scale = 1.05f;
        rider.seatedOnMount = true;
        rider.isVampire = true;
        rider.skinCol = Color4(0.75f, 0.75f, 0.78f);
        rider.hairCol = Color4(0.08f, 0.07f, 0.09f);
        rider.hairTipCol = glowingRed;
        rider.armorCol = Color4(0.14f, 0.12f, 0.18f);
        rider.secondaryCol = steedObsidian;
        rider.clothCol = crimsonPlate;
        rider.trimCol = glowingRed;
        rider.eyeCol = glowingRed;
        rider.hairStyle = 13;
        rider.headgear = 5;
        rider.outfitStyle = 0;
        rider.pauldronStyle = 3;
        rider.backProp = 1;
        rider.eyeStyle = 3;
        rider.armorMetal = true;

        float lancePitch = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 38.0f : 0.0f;
        AnimePoseAngles rap;
        rap.hipL = 36.0f; rap.kneeL = -58.0f;
        rap.hipR = 36.0f; rap.kneeR = -58.0f;
        rap.shPitchL = 32.0f; rap.elbL = 35.0f;
        rap.shPitchR = 45.0f + lancePitch; rap.elbR = 22.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            rider, animTime, attackSwing, false, [&]() { return rap; },
            [&]() {},
            [&]() {
                glPushMatrix();
                glRotatef(-88.0f, 0, 0, 1);
                glTranslatef(0.0f, 5.5f, 0.0f);
                Renderer3D::setMetalMaterial(85.0f);
                Renderer3D::drawCylinder(0.25f, 0.42f, 16.5f, 8, Color4(0.22f, 0.10f, 0.14f));
                glTranslatef(0.0f, 8.8f, 0.0f);
                Renderer3D::drawCone(0.65f, 3.4f, 4, glowingRed);
                Renderer3D::resetMaterial();
                glPopMatrix();
            },
            [&]() {}, [&]() {}
        );
        glPopMatrix();
        glPopMatrix();
        glPopMatrix();
    }

    // --- VAMPIRE 5: SANGUINE BLOOD COUNTESS (Levitating Blood Warlock) ---
    static void drawVampireBloodMage(float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        (void)isMoving;
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 6.2f, 6.2f, 0.45f);
        float floatY = 1.6f + std::sin(animTime * 3.0f) * 0.9f;
        glTranslatef(0.0f, floatY, 0.0f);

        Color4 gownCol(0.36f, 0.04f, 0.12f);
        Color4 trimGold(0.88f, 0.68f, 0.24f);
        Color4 rubyCol(1.0f, 0.15f, 0.28f);

        AnimeAppearance app;
        app.gender = AnimeGender::Female;
        app.scale = 1.08f;
        app.isVampire = true;
        app.skinCol = Color4(0.82f, 0.78f, 0.82f);
        app.hairCol = Color4(0.10f, 0.06f, 0.10f);
        app.hairTipCol = rubyCol;
        app.armorCol = gownCol;
        app.secondaryCol = Color4(0.16f, 0.03f, 0.08f);
        app.clothCol = gownCol;
        app.trimCol = trimGold;
        app.eyeCol = rubyCol;
        app.auraCol = rubyCol;
        app.hairStyle = 0;
        app.headgear = 5;
        app.outfitStyle = 6;
        app.pauldronStyle = 6;
        app.backProp = 3;
        app.eyeStyle = 3;
        app.armorMetal = false;

        float castLift = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 55.0f : 15.0f;
        AnimePoseAngles ap;
        ap.hipL = -8.0f; ap.kneeL = -16.0f;
        ap.hipR = -4.0f; ap.kneeR = -12.0f;
        ap.shPitchL = 42.0f + castLift; ap.elbL = 22.0f;
        ap.shPitchR = 32.0f + castLift * 0.5f; ap.elbR = 24.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, false, [&]() { return ap; },
            [&]() {
                Renderer3D::setCrystalMaterial(95.0f);
                Renderer3D::drawSphere(1.25f, 10, 10, rubyCol);
                Renderer3D::resetMaterial();
            },
            [&]() {
                glPushMatrix();
                glRotatef(-36.0f, 0, 0, 1);
                glTranslatef(0.0f, 4.0f, 0.0f);
                Renderer3D::drawCylinder(0.28f, 0.28f, 13.5f, 8, Color4(0.18f, 0.06f, 0.10f));
                glTranslatef(0.0f, 7.2f, 0.0f);
                Renderer3D::setCrystalMaterial(95.0f);
                Renderer3D::drawOctahedron(1.45f, rubyCol);
                Renderer3D::resetMaterial();
                glPopMatrix();
            },
            [&]() {}, [&]() {}
        );
        glPopMatrix();
    }

    // --- VAMPIRE FACTION BOSS (STAGE 5-20): LORD VLADRIK, CRIMSON VAMPIRE SOVEREIGN ---
    static void drawVampireLordBoss(float animTime, float attackSwing = 0.0f, int phase = 1, bool isWindup = false) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 13.5f, 13.5f, 0.68f);

        float floatY = ((phase >= 6) ? 2.8f : 2.0f) + std::sin(animTime * 2.6f) * 1.2f + (isWindup ? 2.2f : 0.0f);
        glTranslatef(0.0f, floatY * 2.0f, 0.0f);

        VrmSlot vSlot = (phase >= 6) ? VrmSlot::VladNene
                      : ((phase >= 3) ? VrmSlot::VladForm2 : VrmSlot::VladForm1);
        if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(vSlot)) {
            bool isPossessedNene = (vSlot == VrmSlot::VladNene);
            float hoverBreath = std::sin(animTime * 2.6f);
            float hoverSway   = std::sin(animTime * 1.65f);
            float atkEnv      = (attackSwing > 0.001f) ? std::sin(std::clamp(attackSwing, 0.0f, 1.0f) * 3.14159265f) : 0.0f;

            // Signed shoulder rolls: ArmLU flares out when shRollL < 0, ArmRU flares out when shRollR > 0!
            float shPitchL = isPossessedNene ? (18.0f + hoverBreath * 9.0f + (isWindup ? 30.0f : 0.0f) + atkEnv * 18.0f)
                                             : (12.0f + hoverBreath * 6.0f + (isWindup ? 36.0f : 0.0f));
            float shPitchR = isPossessedNene ? (32.0f - hoverBreath * 9.0f + (isWindup ? 38.0f : 0.0f) - atkEnv * 68.0f)
                                             : (16.0f - hoverBreath * 5.0f + (isWindup ? 42.0f : -attackSwing * 86.0f));
            float shRollL  = isPossessedNene ? (-10.0f - hoverSway * 4.0f - (isWindup ? 10.0f : 0.0f))
                                             : (-10.0f - (isWindup ? 14.0f : 0.0f));
            float shRollR  = isPossessedNene ? (+11.0f + hoverSway * 4.0f + (isWindup ? 12.0f : 0.0f))
                                             : (+10.0f + (isWindup ? 16.0f : 0.0f));
            float elbL     = isPossessedNene ? (54.0f + hoverBreath * 10.0f) : (36.0f + hoverBreath * 6.0f);
            float elbR     = isPossessedNene ? (60.0f + hoverSway * 9.0f + atkEnv * 28.0f) : (36.0f + attackSwing * 40.0f);
            float torsoLean  = (isPossessedNene ? -6.5f : -4.0f) + hoverBreath * 3.2f - atkEnv * 14.0f + (isWindup ? 8.0f : 0.0f);
            float torsoTwist = (isPossessedNene ? hoverSway * 9.5f : hoverSway * 5.0f) + atkEnv * 28.0f;
            float hipL       = isPossessedNene ? (18.0f + hoverSway * 5.0f) : (10.0f + hoverBreath * 4.0f);
            float kneeL      = isPossessedNene ? (-26.0f - hoverBreath * 5.0f) : (-14.0f - hoverBreath * 3.0f);
            float hipR       = isPossessedNene ? (6.0f - hoverSway * 4.5f) : (-12.0f - hoverBreath * 4.0f);
            float kneeR      = isPossessedNene ? (-16.0f + hoverBreath * 5.0f) : (-18.0f + hoverBreath * 3.0f);

            VrmBoneMat34 M[(int)AnimeBodyPart::Count];
            GlbCharacterRegistry::buildPoseMatrices(
                *VM,
                torsoTwist, torsoLean,
                -torsoTwist * 0.45f + hoverSway * 6.0f, -3.5f + hoverBreath * 3.2f, isPossessedNene ? 5.5f * hoverSway : 0.0f,
                shPitchL, shRollL, elbL,
                shPitchR, shRollR, elbR,
                hipL, kneeL, hipR, kneeR,
                M, 1.0f);

            float expr[(int)VrmExpr::Count]{};
            if (isPossessedNene) {
                expr[(int)VrmExpr::Angry] = 0.78f;
                expr[(int)VrmExpr::Happy] = 0.30f;
                expr[(int)VrmExpr::Aa]    = 0.12f; // Resting base already carries fangs-out smirk
            } else {
                expr[(int)VrmExpr::Angry] = 0.85f;
            }
            expr[(int)VrmExpr::Blink] = (std::fmod(animTime, 4.4f) > 4.25f) ? 1.0f : 0.0f;

            glPushMatrix();
            const float vladScale = isPossessedNene ? 1.24f : 1.18f;
            glScalef(vladScale, vladScale, vladScale);
            Renderer3D::setMaterial(0.14f, 0.10f, 0.14f, 20.0f);
            GlbCharacterRegistry::instance().drawVrmSlotSkinned(vSlot, M, expr, isPossessedNene ? 0.22f : 0.0f, animTime);
            glPopMatrix();

            // Orbiting Crimson Blood Orbs around towering Lord Vladrik / Possessed Nene
            int nOrbs = (phase >= 6) ? 6 : ((phase >= 3) ? 6 : 3);
            for (int oi = 0; oi < nOrbs; ++oi) {
                float a = animTime * 2.2f + oi * (6.28318f / nOrbs);
                float ox = std::cos(a) * 11.5f;
                float oz = std::sin(a) * 11.5f;
                float oy = 14.0f + std::sin(animTime * 3.5f + oi) * 2.5f;
                glPushMatrix();
                glTranslatef(ox, oy, oz);
                Color4 bloodOrb = (phase >= 6) ? ((oi % 2 == 0) ? Color4(1.0f, 0.14f, 0.48f) : Color4(0.95f, 0.08f, 0.22f))
                                : ((phase >= 3) ? Color4(1.0f, 0.22f, 0.14f) : Color4(0.88f, 0.08f, 0.18f));
                Renderer3D::setEmissive(bloodOrb, 0.9f);
                Renderer3D::drawSphere(1.1f, 8, 8, bloodOrb);
                Renderer3D::clearEmissive();
                glPopMatrix();
            }

            glPopMatrix();
            return;
        }

        Color4 obsidianPlate(0.10f, 0.08f, 0.12f);
        Color4 bloodVelvet(0.55f, 0.04f, 0.10f);
        Color4 sovereignGold(0.95f, 0.76f, 0.22f);
        Color4 crimsonGlow(1.0f, 0.12f, 0.22f);

        AnimeAppearance app;
        app.gender = AnimeGender::Male;
        app.scale = 2.0f;
        app.widthScale = 1.12f;
        app.isVampire = true;
        app.isBoss = true;
        app.skinCol = Color4(0.82f, 0.78f, 0.84f);
        app.hairCol = Color4(0.90f, 0.90f, 0.95f);
        app.hairTipCol = crimsonGlow;
        app.armorCol = obsidianPlate;
        app.secondaryCol = Color4(0.16f, 0.12f, 0.20f);
        app.clothCol = bloodVelvet;
        app.trimCol = sovereignGold;
        app.eyeCol = crimsonGlow;
        app.auraCol = crimsonGlow;
        app.hairStyle = 13;
        app.headgear = 5;
        app.outfitStyle = 10;
        app.pauldronStyle = 2;
        app.backProp = 3;
        app.eyeStyle = 3;
        app.armorMetal = true;

        float slash = isWindup ? 105.0f : ((attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 85.0f : 0.0f);
        AnimePoseAngles ap;
        ap.hipL = -6.0f; ap.kneeL = -12.0f;
        ap.hipR = 6.0f; ap.kneeR = -12.0f;
        ap.shPitchL = 28.0f + slash; ap.elbL = 24.0f;
        ap.shPitchR = 28.0f + slash; ap.elbR = 24.0f;
        if (s_dlgPose.active) {
            ap.headYaw = s_dlgPose.headYaw; ap.headPitch = s_dlgPose.headPitch; ap.headRoll = s_dlgPose.headRoll;
        }

        auto drawBloodBlade = [&]() {
            glPushMatrix();
            glRotatef(-68.0f, 0, 0, 1);
            glTranslatef(0.0f, 4.6f, 0.0f);
            Renderer3D::setMetalMaterial(90.0f);
            Renderer3D::drawBox(0.9f, 9.6f, 0.35f, crimsonGlow);
            glTranslatef(0.0f, -4.4f, 0.0f);
            Renderer3D::drawBox(0.5f, 0.6f, 2.4f, sovereignGold);
            Renderer3D::resetMaterial();
            glPopMatrix();
        };

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, false, [&]() { return ap; },
            drawBloodBlade, drawBloodBlade, [&]() {},
            [&]() {
                glPushMatrix();
                glTranslatef(1.45f, 3.0f, 0.0f);
                Renderer3D::drawBox(0.6f, 3.8f, 2.4f, bloodVelvet);
                Renderer3D::drawBox(0.75f, 1.1f, 1.1f, crimsonGlow);
                glPopMatrix();

                int orbCount = std::min(6, 2 + phase);
                for (int o = 0; o < orbCount; o++) {
                    float oa = animTime * (isWindup ? 5.2f : 2.2f) + (float)o * (6.28318f / (float)orbCount);
                    glPushMatrix();
                    glTranslatef(std::cos(oa) * 3.8f, 3.8f + std::sin(oa * 2.0f) * 0.7f, std::sin(oa) * 3.8f);
                    Renderer3D::setCrystalMaterial(95.0f);
                    Renderer3D::drawSphere(0.45f, 8, 8, crimsonGlow);
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
            }
        );
        glPopMatrix();
    }

    static void drawAlliedEmpressXuanYu(float animTime, float castAnim = 0.0f, float attackSwing = 0.0f, bool isMoving = true) {
        drawZombieQueen(animTime, castAnim, attackSwing, isMoving, true);
    }

    // --- 8 SPECIALIZED DEFENDER UNITS (Acts I-II Distinct Utility Roster) ---
    static void drawSpecialistDefender(UnitType type, float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        if (type == UnitType::Ballista) {
            // Stationary/Slow Mounted Repeating Siege Ballista with Twin Bow Arms + Anime Gunner!
            glPushMatrix();
            Renderer3D::drawContactShadow(0, 0, 7.5f, 6.0f, 0.42f);
            Color4 oakWood(0.42f, 0.24f, 0.12f);
            Color4 steelRim(0.68f, 0.72f, 0.78f);
            Color4 brassCol(0.92f, 0.75f, 0.26f);
            Renderer3D::setMetalMaterial(60.0f);
            for (int lz = -1; lz <= 1; lz += 2) {
                for (int lx = -1; lx <= 1; lx += 2) {
                    glPushMatrix();
                    glTranslatef((float)lx * 3.0f, 1.5f, (float)lz * 2.5f);
                    glRotatef(90.0f, 1, 0, 0);
                    Renderer3D::drawCylinder(1.4f, 1.4f, 0.7f, 12, oakWood);
                    Renderer3D::drawSphere(0.55f, 6, 6, brassCol);
                    glPopMatrix();
                }
            }
            glTranslatef(0.0f, 2.8f, 0.0f);
            Renderer3D::drawBox(7.2f, 1.4f, 4.4f, oakWood);
            float recoil = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 1.4f : 0.0f;
            glPushMatrix();
            glTranslatef(1.0f - recoil * 0.4f, 2.0f, 0.0f);
            Renderer3D::drawBox(7.0f, 0.9f, 1.2f, oakWood);
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(2.6f, 0.0f, (float)s * 3.2f);
                glRotatef((float)s * (-18.0f + recoil * 8.0f), 0, 1, 0);
                Renderer3D::drawBox(0.9f, 0.8f, 6.2f, steelRim);
                glPopMatrix();
            }
            // Loaded Iron Bolt
            glPushMatrix();
            glTranslatef(2.4f - recoil, 0.65f, 0.0f);
            Renderer3D::drawBox(6.8f, 0.35f, 0.35f, brassCol);
            glTranslatef(3.6f, 0.0f, 0.0f);
            glRotatef(-90.0f, 0, 0, 1);
            Renderer3D::drawCone(0.55f, 1.4f, 6, steelRim);
            glPopMatrix();
            glPopMatrix();

            // Anime Siege Engineer operating the Ballista trigger behind carriage
            glPushMatrix();
            glTranslatef(-4.6f, -2.8f, 1.6f);
            AnimeAppearance engApp;
            engApp.gender = AnimeGender::Male;
            engApp.scale = 0.86f;
            engApp.skinCol = colSkin();
            engApp.hairCol = Color4(0.28f, 0.18f, 0.12f);
            engApp.hairTipCol = brassCol;
            engApp.armorCol = steelRim;
            engApp.secondaryCol = oakWood;
            engApp.clothCol = Color4(0.22f, 0.34f, 0.24f);
            engApp.trimCol = brassCol;
            engApp.hairStyle = 8;
            engApp.headgear = 11;
            engApp.outfitStyle = 2;
            engApp.pauldronStyle = 0;
            engApp.armorMetal = false;
            AnimePoseAngles eap;
            eap.shPitchR = 52.0f - recoil * 12.0f; eap.elbR = 30.0f;
            eap.shPitchL = 48.0f - recoil * 10.0f; eap.elbL = 28.0f;
            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                engApp, animTime, attackSwing, false, [&]() { return eap; },
                [&]() {}, [&]() {}, [&]() {}, [&]() {}
            );
            glPopMatrix();

            Renderer3D::resetMaterial();
            glPopMatrix();
            return;
        }

        // Humanoid Specialists sharing articulated Anime GLB rigs & combinatorial wardrobes
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 5.2f, 5.2f, 0.38f);
        float armSwing = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 68.0f : 0.0f;

        Color4 armorCol(0.55f, 0.60f, 0.68f);
        Color4 trimCol(0.92f, 0.74f, 0.25f);
        Color4 cloakCol(0.15f, 0.35f, 0.70f);
        const ExtraTroopSpec* extraSpec = GetExtraTroopSpec(type);
        bool hasWings = (type == UnitType::Valkyrie) || (extraSpec && extraSpec->isFlying);
        int wStyle = -1;

        if (extraSpec) {
            armorCol = extraSpec->armorCol;
            trimCol = extraSpec->trimCol;
            cloakCol = extraSpec->cloakCol;
            wStyle = extraSpec->weaponStyle;
        }

        // SPECIAL DEDICATED 3D MODEL: WU VILLAGE GUARD HOUND (Weakest Villager = 20,000 G Bagua Courtyard Dog!)
        if (type == UnitType::StageTroop017) {
            float run = isMoving ? std::sin(animTime * 15.0f) * 36.0f : std::sin(animTime * 3.0f) * 4.0f;
            float hop = isMoving ? std::abs(std::sin(animTime * 15.0f)) * 1.1f : 0.0f;
            float lunge = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 4.8f : 0.0f;
            glPushMatrix();
            Renderer3D::drawContactShadow(lunge * 0.4f, 0, 7.0f, 3.8f, 0.48f);
            glTranslatef(lunge, hop, 0.0f);
            glPushMatrix();
            glTranslatef(0.0f, 0.25f - hop, 0.0f);
            glRotatef(animTime * 75.0f, 0, 1, 0);
            Renderer3D::setEmissive(trimCol, 0.85f);
            Renderer3D::drawTorus(5.2f, 0.20f, 6, 16, trimCol);
            Renderer3D::clearEmissive();
            glPopMatrix();

            glPushMatrix();
            glTranslatef(0.0f, 4.6f, 0.0f);
            Renderer3D::drawBox(6.6f, 3.0f, 2.8f, armorCol);
            glPushMatrix();
            glTranslatef(2.6f, 0.5f, 0.0f);
            Renderer3D::drawBox(1.1f, 2.4f, 3.1f, cloakCol);
            Renderer3D::setEmissive(trimCol, 0.95f);
            Renderer3D::drawSphere(0.72f, 8, 8, trimCol);
            Renderer3D::clearEmissive();
            glPopMatrix();
            glPushMatrix();
            glTranslatef(4.0f, 1.8f, 0.0f);
            Renderer3D::drawBox(2.4f, 2.2f, 2.2f, armorCol);
            glPushMatrix();
            glTranslatef(1.5f, -0.35f, 0.0f);
            Renderer3D::drawBox(1.4f, 1.1f, 1.3f, Color4(0.92f, 0.78f, 0.42f));
            glPopMatrix();
            for (int e = -1; e <= 1; e += 2) {
                glPushMatrix();
                glTranslatef(-0.3f, 1.4f, e * 0.75f);
                Renderer3D::drawCone(0.45f, 1.35f, 6, armorCol);
                glPopMatrix();
            }
            glPopMatrix();
            glPushMatrix();
            glTranslatef(-3.4f, 1.0f, 0.0f);
            glRotatef(42.0f + std::sin(animTime * 12.0f) * 18.0f, 0, 0, 1);
            Renderer3D::drawBox(0.75f, 2.8f, 0.75f, armorCol);
            glPopMatrix();
            const float dlx[4] = { 2.2f, 2.2f, -2.2f, -2.2f };
            const float dlz[4] = { 1.0f, -1.0f, 1.0f, -1.0f };
            for (int i = 0; i < 4; i++) {
                glPushMatrix();
                glTranslatef(dlx[i], -1.2f, dlz[i]);
                glRotatef((i < 2 ? run : -run), 0, 0, 1);
                glTranslatef(0.0f, -1.6f, 0.0f);
                Renderer3D::drawBox(0.95f, 3.2f, 0.95f, Color4(0.72f, 0.52f, 0.18f));
                glPopMatrix();
            }
            glPopMatrix();
            glPopMatrix();
            glPopMatrix();
            return;
        }

        if (extraSpec && extraSpec->isWuVillage) {
            // === AUTHENTIC TRADITIONAL CHINESE 3D ANIME WU VILLAGE MASTERS (GLB BASE + HANFU/XUANJIA/BAGUA) ===
            bool isFem = extraSpec->isFemale;
            Color4 jadeCol(0.24f, 0.88f, 0.72f);
            Color4 skinCol(0.95f, 0.80f, 0.66f);

            // 1. Golden 8-Fold Bagua Trigram Floor Seal under every Wu Village Master
            glPushMatrix();
            glTranslatef(0.0f, 0.25f, 0.0f);
            glRotatef(animTime * 55.0f, 0, 1, 0);
            Renderer3D::setEmissive(trimCol, 0.82f);
            Renderer3D::drawTorus(6.5f, 0.24f, 6, 8, trimCol);
            Renderer3D::drawTorus(4.2f, 0.14f, 6, 8, jadeCol);
            Renderer3D::clearEmissive();
            glPopMatrix();

            float scaleMul = 1.04f;
            if (type == UnitType::StageTroop018 || type == UnitType::StageTroop037) scaleMul = 0.88f;
            else if (type == UnitType::StageTroop040 || type == UnitType::StageTroop041 || type == UnitType::StageTroop048) scaleMul = 1.22f;

            if (hasWings) {
                glTranslatef(0.0f, 7.2f + std::sin(animTime * 4.5f) * 1.4f, 0.0f);
                glPushMatrix();
                glTranslatef(0.0f, -0.8f, 0.0f);
                Renderer3D::setEmissive(jadeCol, 0.45f);
                Renderer3D::drawTorus(3.8f, 0.42f, 8, 16, Color4(0.96f, 0.96f, 1.0f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }

            bool isBambooHat = (type == UnitType::StageTroop028 || type == UnitType::StageTroop035 ||
                                type == UnitType::StageTroop043 || type == UnitType::StageTroop045 ||
                                type == UnitType::StageTroop048);
            bool isSageCrown = (!isBambooHat && !isFem && (wStyle == 3 || type == UnitType::StageTroop024 ||
                                type == UnitType::StageTroop044 || type == UnitType::StageTroop046));

            AnimeAppearance app = AnimeCharacterComposer::makeDiverseVariant(
                (int)type, isFem ? AnimeGender::Female : AnimeGender::Male,
                armorCol, trimCol, cloakCol,
                false, false, false, (scaleMul > 1.15f), hasWings, (wStyle == 2), (wStyle == 3)
            );
            app.scale = scaleMul;
            app.isWuVillage = true;
            app.skinCol = skinCol;
            app.hairCol = (type == UnitType::StageTroop033 || type == UnitType::StageTroop048)
                ? Color4(0.90f, 0.90f, 0.95f) : Color4(0.12f, 0.11f, 0.16f);
            app.outfitStyle = isFem ? (6 + ((int)type % 2)) : (2 + ((int)type % 2) * 5);
            app.pauldronStyle = 6;
            app.backProp = hasWings ? 9 : (((int)type % 2 == 0) ? 5 : 1);
            if (isBambooHat) app.headgear = 0;
            else if (isFem)  app.headgear = 5;
            else if (isSageCrown) app.headgear = 12;
            else             app.headgear = 4;

            BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, 6.2f, 2.0f);
            AnimePoseAngles ap = toAnimePose(bp);
            ap.shPitchR = 32.0f + armSwing + bp.shPitchR * 0.4f; ap.elbR = 24.0f;
            if (wStyle == 5 || wStyle == 1) { ap.shPitchL = 18.0f; ap.elbL = 22.0f; }

            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                app, animTime, attackSwing, isMoving, [&]() { return ap; },
                [&]() {
                    if (wStyle == 5 || wStyle == 1) {
                        glPushMatrix();
                        glTranslatef(0.8f, 0.4f, -0.8f);
                        glRotatef(90.0f, 0, 0, 1);
                        Renderer3D::drawCylinder(2.55f, 2.05f, 0.52f, 14, Color4(0.74f, 0.54f, 0.22f));
                        Renderer3D::drawTorus(2.55f, 0.20f, 6, 14, trimCol);
                        Renderer3D::setEmissive(jadeCol, 0.65f);
                        Renderer3D::drawSphere(0.70f, 8, 8, trimCol);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                },
                [&]() {
                    glPushMatrix();
                    Renderer3D::setMetalMaterial(84.0f);
                    if (wStyle == 2) {
                        glRotatef(-75.0f, 0, 0, 1);
                        glTranslatef(0.0f, 2.2f, 0.0f);
                        drawStyledBow(animTime, attackSwing, nullptr, false, 0.85f);
                    } else if (wStyle == 1) {
                        glRotatef(-72.0f, 0, 0, 1);
                        glTranslatef(0.0f, 4.0f, 0.0f);
                        Renderer3D::drawCylinder(0.24f, 0.24f, 13.5f, 8, Color4(0.56f, 0.16f, 0.14f));
                        glTranslatef(0.0f, 6.8f, 0.0f);
                        Renderer3D::drawSphere(0.45f, 6, 6, Color4(0.92f, 0.14f, 0.16f));
                        glTranslatef(0.35f, 1.8f, 0.0f);
                        Renderer3D::setEmissive(jadeCol, 0.45f);
                        Renderer3D::drawBox(1.1f, 3.8f, 0.22f, Color4(0.84f, 0.94f, 0.96f));
                        Renderer3D::clearEmissive();
                    } else if (wStyle == 3) {
                        glRotatef(-25.0f, 0, 0, 1);
                        glTranslatef(0.0f, 3.2f, 0.0f);
                        Renderer3D::drawCylinder(0.22f, 0.22f, 11.2f, 8, Color4(0.42f, 0.24f, 0.12f));
                        glTranslatef(0.0f, 6.1f, 0.0f);
                        glRotatef(animTime * 90.0f, 0, 1, 0);
                        Renderer3D::setEmissive(jadeCol, 0.85f);
                        Renderer3D::drawTorus(1.15f, 0.16f, 6, 12, trimCol);
                        Renderer3D::drawSphere(0.58f, 8, 8, jadeCol);
                        Renderer3D::clearEmissive();
                    } else if (wStyle == 4 || wStyle == 6) {
                        glRotatef(-65.0f, 0, 0, 1);
                        glTranslatef(0.0f, 3.2f, 0.0f);
                        Renderer3D::drawCylinder(0.24f, 0.24f, 8.8f, 8, Color4(0.45f, 0.26f, 0.12f));
                        glTranslatef(0.0f, 4.8f, 0.0f);
                        Renderer3D::drawSphere(1.45f, 8, 8, trimCol);
                    } else {
                        glRotatef(-65.0f, 0, 0, 1);
                        glTranslatef(0.0f, 0.8f, 0.0f);
                        Renderer3D::drawBox(0.32f, 2.0f, 0.32f, Color4(0.35f, 0.18f, 0.12f));
                        glTranslatef(0.0f, -1.2f, 0.0f);
                        Renderer3D::drawCone(0.38f, 1.4f, 6, Color4(0.92f, 0.14f, 0.18f));
                        glTranslatef(0.0f, 2.2f, 0.0f);
                        Renderer3D::drawBox(0.95f, 0.45f, 1.45f, trimCol);
                        glTranslatef(0.0f, 3.8f, 0.0f);
                        Renderer3D::setEmissive(jadeCol, 0.35f);
                        Renderer3D::drawBox(0.20f, 7.2f, 0.56f, Color4(0.86f, 0.96f, 0.98f));
                        Renderer3D::clearEmissive();
                    }
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                },
                [&]() {
                    if (isBambooHat) {
                        glPushMatrix();
                        glTranslatef(0.0f, 1.85f, 0.0f);
                        Renderer3D::drawCone(3.4f, 1.35f, 14, Color4(0.84f, 0.68f, 0.30f));
                        Renderer3D::drawTorus(1.85f, 0.12f, 6, 12, trimCol);
                        glPopMatrix();
                        glPushMatrix();
                        glTranslatef(0.95f, 0.35f, 0.0f);
                        Renderer3D::drawCone(0.45f, 1.85f, 6, Color4(0.94f, 0.94f, 0.98f));
                        glPopMatrix();
                    } else if (isFem) {
                        glPushMatrix();
                        glTranslatef(-0.10f, 2.25f, 0.0f);
                        Renderer3D::setEmissive(trimCol, 0.55f);
                        Renderer3D::drawCylinder(0.08f, 0.08f, 3.2f, 6, trimCol);
                        glPopMatrix();
                    } else if (isSageCrown) {
                        glPushMatrix();
                        glTranslatef(0.0f, 2.15f, 0.0f);
                        Renderer3D::drawCylinder(0.65f, 0.55f, 0.95f, 8, trimCol);
                        glRotatef(90.0f, 1, 0, 0);
                        Renderer3D::drawCylinder(0.08f, 0.08f, 2.8f, 6, jadeCol);
                        glPopMatrix();
                    } else {
                        glPushMatrix();
                        glTranslatef(-0.15f, 2.35f, 0.0f);
                        glRotatef(24.0f + std::sin(animTime * 8.0f) * 8.0f, 0, 0, 1);
                        Renderer3D::drawCone(0.48f, 1.9f, 8, Color4(0.92f, 0.14f, 0.16f));
                        glPopMatrix();
                    }
                },
                [&]() {
                    for (int side = -1; side <= 1; side += 2) {
                        glPushMatrix();
                        glTranslatef(-1.2f, 2.8f, (float)side * 1.45f);
                        glRotatef(22.0f + std::sin(animTime * 4.5f + side) * 14.0f, 0, 0, 1);
                        Renderer3D::drawBox(0.20f, 4.8f, 0.52f, cloakCol);
                        glPopMatrix();
                    }
                    glPushMatrix();
                    glTranslatef(1.35f, 0.5f, 0.0f);
                    Renderer3D::setEmissive(jadeCol, 0.65f);
                    Renderer3D::drawDiamond(0.48f, 0.20f, jadeCol);
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                }
            );
            glPopMatrix();
            return;
        }

        if (!extraSpec) {
            if (type == UnitType::Crossbowman)      { armorCol = Color4(0.24f, 0.28f, 0.34f); trimCol = Color4(0.75f, 0.62f, 0.28f); cloakCol = Color4(0.22f, 0.38f, 0.26f); }
            else if (type == UnitType::Halberdier)  { armorCol = Color4(0.62f, 0.66f, 0.72f); trimCol = Color4(0.90f, 0.25f, 0.25f); cloakCol = Color4(0.68f, 0.16f, 0.18f); }
            else if (type == UnitType::TempestMage) { armorCol = Color4(0.18f, 0.26f, 0.56f); trimCol = Color4(0.45f, 0.90f, 1.0f);  cloakCol = Color4(0.14f, 0.45f, 0.85f); }
            else if (type == UnitType::Shieldbreaker){ armorCol = Color4(0.42f, 0.38f, 0.34f); trimCol = Color4(1.0f, 0.55f, 0.18f);  cloakCol = Color4(0.48f, 0.20f, 0.14f); }
            else if (type == UnitType::SunCleric)   { armorCol = Color4(0.92f, 0.88f, 0.78f); trimCol = Color4(1.0f, 0.82f, 0.22f);  cloakCol = Color4(0.98f, 0.65f, 0.16f); }
            else if (type == UnitType::SentinelWarden){ armorCol = Color4(0.26f, 0.44f, 0.24f); trimCol = Color4(0.78f, 0.66f, 0.30f); cloakCol = Color4(0.18f, 0.34f, 0.18f); }
            else if (type == UnitType::Valkyrie)    { armorCol = Color4(0.92f, 0.94f, 0.98f); trimCol = Color4(0.98f, 0.82f, 0.26f); cloakCol = Color4(0.25f, 0.72f, 1.0f); }
        }

        if (hasWings) {
            glTranslatef(0.0f, 7.5f + std::sin(animTime * 4.5f) * 1.4f, 0.0f);
        }

        bool isFem = (extraSpec && extraSpec->isFemale) || (type == UnitType::Valkyrie) || (type == UnitType::SunCleric) || (!extraSpec && ((int)type % 2 == 1));
        bool isHighShop = (extraSpec && extraSpec->shopCoinPrice >= 10000);
        bool isRanged = (type == UnitType::Crossbowman || type == UnitType::ArcaneMusketeer || wStyle == 2);
        bool isMagic  = (type == UnitType::TempestMage || type == UnitType::SunCleric || wStyle == 3);

        AnimeAppearance app = AnimeCharacterComposer::makeDiverseVariant(
            (int)type, isFem ? AnimeGender::Female : AnimeGender::Male,
            armorCol, trimCol, cloakCol,
            false, false, false, isHighShop, hasWings, isRanged, isMagic
        );
        app.scale = (type == UnitType::Shieldbreaker || isHighShop) ? 1.12f : 1.04f;
        app.widthScale = (type == UnitType::Shieldbreaker) ? 1.12f : 1.0f;
        if (hasWings) app.backProp = 2;

        BipedalPose p = computeBipedalPose(animTime, attackSwing, isMoving, 6.2f, 2.0f);
        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 32.0f + armSwing + p.shPitchR * 0.4f; ap.elbR = 22.0f;
        if (type == UnitType::SentinelWarden || type == UnitType::Shieldbreaker || wStyle == 5 || wStyle == 1) {
            ap.shPitchL = 18.0f + p.shPitchL * 0.35f; ap.elbL = 22.0f;
        }

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                if (type == UnitType::SentinelWarden || type == UnitType::Shieldbreaker || wStyle == 5 || wStyle == 1) {
                    glPushMatrix();
                    glTranslatef(0.75f, 0.5f, -0.9f);
                    glRotatef(104.0f, 0, 1, 0);
                    drawStyledShield(4.8f, 7.6f, 1.1f, animTime, armorCol);
                    glPopMatrix();
                }
            },
            [&]() {
                glPushMatrix();
                Renderer3D::setMetalMaterial(82.0f);
                if (type == UnitType::Crossbowman || wStyle == 2) {
                    glRotatef(-75.0f, 0, 0, 1);
                    glTranslatef(0.0f, 2.4f, 0.0f);
                    drawStyledBow(animTime, attackSwing, nullptr, (type == UnitType::Crossbowman || type == UnitType::ArcaneMusketeer), 0.75f);
                } else if (type == UnitType::Halberdier || type == UnitType::Valkyrie || wStyle == 1) {
                    glRotatef(-72.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.2f, 0.0f);
                    drawStyledPolearm(14.0f, animTime, nullptr, (type == UnitType::Halberdier || type == UnitType::DragonHalberdier));
                } else if (type == UnitType::TempestMage || type == UnitType::SunCleric || wStyle == 3) {
                    glRotatef(-25.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.2f, 0.0f);
                    drawStyledStaff(11.5f, animTime, attackSwing);
                } else if (type == UnitType::Shieldbreaker || wStyle == 4 || wStyle == 6) {
                    glRotatef(-65.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.4f, 0.0f);
                    drawStyledHammer(9.5f, 0.65f, animTime);
                } else {
                    glRotatef(-65.0f, 0, 0, 1);
                    glTranslatef(0.0f, 0.6f, 0.0f);
                    drawStyledSword(8.8f, 1.0f, animTime);
                }
                Renderer3D::resetMaterial();
                glPopMatrix();
            },
            [&]() {
                if (extraSpec && extraSpec->shopCoinPrice > 0) {
                    glPushMatrix();
                    glTranslatef(0.0f, 2.2f, 0.0f);
                    Renderer3D::setEmissive(trimCol, 0.85f);
                    Renderer3D::drawTorus(1.45f, 0.16f, 6, 12, trimCol);
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                }
            },
            [&]() {
                drawArmorSkinFlourishes(5.2f, 2.45f, animTime);
            }
        );
        glPopMatrix();
    }

    // --- X-10 / X-20 ULTIMATE SACRIFICE CHAMPIONS ---
    static void drawUltimateChampion(UnitType type, float animTime, float attackSwing = 0.0f, bool isMoving = true, float weaponDrawBlend = 1.0f) {
        if (type == UnitType::AscendedKnight) {
            drawAscendedKnight(animTime, attackSwing, isMoving, weaponDrawBlend);
            return;
        }
        const UltimateTroopSpec* usp = GetUltimateTroopSpec(type);
        Color4 aura = usp ? usp->auraCol : colGold();
        float pulse = 0.84f + 0.16f * std::sin(animTime * 4.8f);

        glPushMatrix();
        // Dual rotating Ultimate Ground Seals
        glPushMatrix();
        glTranslatef(0.0f, 0.18f, 0.0f);
        glRotatef(animTime * 45.0f, 0.0f, 1.0f, 0.0f);
        Renderer3D::setEmissive(aura, 0.55f);
        Renderer3D::drawTorus(11.5f, 0.34f, 10, 24, Color4(aura.r, aura.g, aura.b, 0.68f * pulse));
        Renderer3D::drawTorus(7.6f, 0.22f, 8, 18, Color4(1.0f, 0.96f, 0.78f, 0.55f * pulse));
        Renderer3D::clearEmissive();
        glPopMatrix();

        // Towering 1.42x Sovereign Silhouette + Overhead Crown Halo
        glScalef(1.42f, 1.42f, 1.42f);
        switch (type) {
            case UnitType::UltimateHeavyBulwark:    drawHeavyKnight(animTime, attackSwing, isMoving, weaponDrawBlend); break;
            case UnitType::UltimateFrostArchon:     drawFrostMage(animTime, attackSwing, isMoving); break;
            case UnitType::UltimateCavalryMarshal:  drawMountedKnight(animTime, attackSwing, isMoving, weaponDrawBlend); break;
            case UnitType::UltimatePaladinExarch:   drawPaladin(animTime, attackSwing, isMoving, weaponDrawBlend); break;
            case UnitType::UltimateTempestSovereign:
            case UnitType::UltimateValkyrieSeraph:
            case UnitType::UltimateRunicColossus:
            case UnitType::UltimateDragonEmperor:
            case UnitType::UltimateSeraphArchangel:
                drawSpecialistDefender(usp ? usp->sacrificeBaseType : UnitType::Valkyrie, animTime, attackSwing, isMoving);
                break;
            default:
                drawAscendedKnight(animTime, attackSwing, isMoving, weaponDrawBlend);
                break;
        }
        // Floating Crowned Solar Halo Overhead
        glPushMatrix();
        glTranslatef(0.0f, 16.5f + std::sin(animTime * 3.5f) * 0.45f, 0.0f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(animTime * 60.0f, 0.0f, 0.0f, 1.0f);
        Renderer3D::setEmissive(aura, 0.78f);
        Renderer3D::drawTorus(3.2f, 0.32f, 8, 18, aura);
        Renderer3D::clearEmissive();
        glPopMatrix();
        glPopMatrix();
    }

    // --- UNDEAD VARIANTS (EXTRA + 55 HYPNO + 35 EXTRA BOSSES + 9 JIANGSHIS + ACT6+ UNDEAD) ---
    static void drawExtraUndeadVariant(UnitType type, float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        const ExtraUndeadSpec* sp = GetExtraUndeadSpec(type);
        if (!sp) return;

        float slash = std::sin(attackSwing * 3.14159f) * -78.0f;
        float hover = sp->isFlying ? (std::sin(animTime * 4.8f) * 1.4f) : 0.0f;

        Color4 skin = sp->skinCol;
        Color4 armor = sp->armorCol;
        Color4 glow = sp->glowCol;
        Color4 shadow(0.10f, 0.08f, 0.12f);

        // SPECIAL DEDICATED MODEL: HEADLESS HORSEMAN (Ky Si Khong Dau - Anime Headless Rider on Nightmare Steed!)
        if (sp->archetype == 6) {
            float gallop = isMoving ? std::sin(animTime * 13.0f) * 34.0f : std::sin(animTime * 2.5f) * 4.0f;
            float horseBob = isMoving ? std::abs(std::sin(animTime * 13.0f)) * 1.1f : 0.0f;
            glPushMatrix();
            glScalef(sp->scale, sp->scale, sp->scale);
            glTranslatef(0.0f, horseBob, 0.0f);

            Renderer3D::setMetalMaterial(70.0f);
            glPushMatrix();
            glTranslatef(0.0f, 6.2f, 0.0f);
            Renderer3D::drawBox(9.6f, 4.2f, 4.0f, Color4(0.11f, 0.10f, 0.14f));
            Renderer3D::drawBox(9.9f, 2.0f, 4.3f, Color4(0.24f, 0.10f, 0.16f));
            glPopMatrix();
            glPushMatrix();
            glTranslatef(4.5f, 8.8f, 0.0f);
            glRotatef(-28.0f, 0, 0, 1);
            Renderer3D::drawBox(2.4f, 4.6f, 2.0f, Color4(0.14f, 0.12f, 0.18f));
            glTranslatef(1.0f, 2.5f, 0.0f);
            glRotatef(35.0f, 0, 0, 1);
            Renderer3D::drawBox(3.4f, 2.0f, 2.0f, Color4(0.24f, 0.22f, 0.28f));
            Renderer3D::drawSphere(0.42f, 8, 8, glow);
            glPopMatrix();
            const float lx[4] = { 3.5f, 3.5f, -3.5f, -3.5f };
            const float lz[4] = { 1.4f, -1.4f, 1.4f, -1.4f };
            for (int i = 0; i < 4; i++) {
                glPushMatrix();
                glTranslatef(lx[i], 5.0f, lz[i]);
                glRotatef((i < 2 ? gallop : -gallop) * ((i % 2 == 0) ? 1.0f : -0.7f), 0, 0, 1);
                glTranslatef(0.0f, -2.5f, 0.0f);
                Renderer3D::drawBox(1.0f, 4.8f, 1.0f, Color4(0.12f, 0.11f, 0.16f));
                glTranslatef(0.0f, -2.2f, 0.0f);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::drawBox(1.25f, 0.9f, 1.25f, glow);
                Renderer3D::resetMaterial();
                glPopMatrix();
            }

            // HEADLESS ANIME RIDER ON SADDLE (hideHead = true + neck flame!)
            glPushMatrix();
            glTranslatef(-0.3f, 8.4f, 0.0f);
            AnimeAppearance rider;
            rider.gender = AnimeGender::Male;
            rider.scale = 1.02f;
            rider.seatedOnMount = true;
            rider.hideHead = true;
            rider.isUndead = true;
            rider.isBoss = true;
            rider.skinCol = Color4(0.22f, 0.18f, 0.24f);
            rider.armorCol = armor;
            rider.secondaryCol = Color4(0.14f, 0.10f, 0.18f);
            rider.clothCol = Color4(0.42f, 0.06f, 0.10f);
            rider.trimCol = glow;
            rider.auraCol = glow;
            rider.outfitStyle = 0;
            rider.pauldronStyle = 2;
            rider.backProp = 1;
            rider.armorMetal = true;
            AnimePoseAngles rap;
            rap.hipL = 36.0f; rap.kneeL = -58.0f;
            rap.hipR = 36.0f; rap.kneeR = -58.0f;
            rap.shPitchL = -35.0f; rap.elbL = 16.0f;
            rap.shPitchR = 32.0f + slash; rap.elbR = 22.0f;

            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                rider, animTime, attackSwing, false, [&]() { return rap; },
                [&]() {
                    glPushMatrix();
                    glTranslatef(0.4f, 1.0f, 0.0f);
                    Renderer3D::setCrystalMaterial(98.0f);
                    Renderer3D::drawSphere(1.35f, 10, 10, Color4(1.0f, 0.45f, 0.08f));
                    Renderer3D::drawOctahedron(0.8f, glow);
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                },
                [&]() {
                    glPushMatrix();
                    glRotatef(-72.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.4f, 0.0f);
                    Renderer3D::drawCylinder(0.28f, 0.28f, 14.5f, 8, Color4(0.22f, 0.16f, 0.20f));
                    glTranslatef(0.0f, 6.2f, 0.0f);
                    Renderer3D::setMetalMaterial(95.0f);
                    Renderer3D::drawBox(3.4f, 4.2f, 0.35f, Color4(0.75f, 0.85f, 0.88f));
                    Renderer3D::setCrystalMaterial(96.0f);
                    Renderer3D::drawBox(3.6f, 0.8f, 0.42f, glow);
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                },
                [&]() {
                    Renderer3D::drawCylinder(0.65f, 0.85f, 0.9f, 10, Color4(0.30f, 0.08f, 0.10f));
                    Renderer3D::setCrystalMaterial(96.0f);
                    float pulse = 0.85f + 0.25f * std::sin(animTime * 10.0f);
                    glTranslatef(0.0f, 0.7f, 0.0f);
                    Renderer3D::drawCone(0.75f * pulse, 2.2f * pulse, 8, glow);
                    Renderer3D::resetMaterial();
                },
                [&]() {}
            );
            glPopMatrix();
            glPopMatrix();
            return;
        }

        // SPECIAL DEDICATED MODELS: 55 HYPNOTIC UNDEAD (1..8) & 35 UNDEAD BOSSES (9..14) -> NON-REPEATING ANIME GLB!
        if (sp->isBossUnit || (sp->hypnoVisual >= 1 && sp->hypnoVisual <= 14)) {
            int hv = sp->hypnoVisual;
            bool isBossModel = sp->isBossUnit || hv >= 9;
            float bossLift = sp->isFlying ? (4.5f + std::sin(animTime * 4.0f) * 1.6f) : 0.0f;

            glPushMatrix();
            Renderer3D::drawContactShadow(0, 0, (isBossModel ? 11.5f : 6.2f) * sp->scale, (isBossModel ? 11.5f : 6.2f) * sp->scale, 0.52f);
            glScalef(sp->scale, sp->scale, sp->scale);
            glTranslatef(0.0f, bossLift, 0.0f);

            glPushMatrix();
            glTranslatef(0.0f, 0.30f - bossLift, 0.0f);
            glRotatef(animTime * (isBossModel ? 38.0f : 72.0f), 0, 1, 0);
            Renderer3D::setEmissive(glow, 0.85f);
            Renderer3D::drawTorus(isBossModel ? 7.8f : 4.8f, isBossModel ? 0.32f : 0.18f, 6, 16, glow);
            Renderer3D::drawTorus(isBossModel ? 5.2f : 2.8f, 0.14f, 6, 12, Color4(1.0f, 0.85f, 0.28f));
            Renderer3D::clearEmissive();
            glPopMatrix();

            bool isFemHypno = !isBossModel && (hv == 5 || hv == 7 || ((int)type % 3 == 0));
            AnimeAppearance app = AnimeCharacterComposer::makeDiverseVariant(
                (int)type, isFemHypno ? AnimeGender::Female : AnimeGender::Male,
                armor, glow, skin,
                true, false, true, isBossModel, sp->isFlying, false, (hv == 1 || hv == 2 || hv == 3 || hv == 6)
            );
            app.scale = isBossModel ? 1.48f : 1.04f;
            app.widthScale = isBossModel ? 1.16f : 1.0f;
            app.hipHunch = isBossModel ? 4.0f : 9.0f;
            app.eyeStyle = 4; // Hypnotic Spiral eyes!
            if (isBossModel) {
                app.headgear = 13;
                app.pauldronStyle = 2;
                app.backProp = (hv % 2 == 0) ? 5 : 3;
            } else if (hv == 5 || hv == 7) {
                app.outfitStyle = 6;
                app.backProp = 9;
            }

            BipedalPose hp = computeBipedalPose(animTime, attackSwing, isMoving, isBossModel ? 4.5f : 7.0f, isBossModel ? 6.5f : 11.0f);
            AnimePoseAngles ap = toAnimePose(hp);
            ap.shPitchL = 28.0f; ap.elbL = 22.0f;
            ap.shPitchR = 34.0f + slash; ap.elbR = 22.0f;

            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                app, animTime, attackSwing, isMoving, [&]() { return ap; },
                [&]() {
                    glPushMatrix();
                    if (hv == 1) {
                        float pSwing = std::sin(animTime * 5.5f) * 32.0f;
                        glRotatef(pSwing, 1, 0, 0);
                        Renderer3D::drawCylinder(0.08f, 0.08f, 4.4f, 6, Color4(0.85f, 0.85f, 0.90f));
                        glTranslatef(0.0f, -2.5f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.95f);
                        Renderer3D::drawOctahedron(1.15f, glow);
                        Renderer3D::clearEmissive();
                    } else if (hv == 2 || hv == 13) {
                        glTranslatef(0.0f, -1.8f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.85f);
                        Renderer3D::drawCylinder(1.25f, 0.95f, 1.85f, 8, Color4(0.92f, 0.74f, 0.24f));
                        Renderer3D::drawSphere(0.75f, 8, 8, glow);
                        Renderer3D::clearEmissive();
                    } else if (hv == 5) {
                        glRotatef(90.0f, 0, 0, 1);
                        Renderer3D::setEmissive(glow, 0.90f);
                        Renderer3D::drawCylinder(2.6f, 2.6f, 0.35f, 14, glow);
                        Renderer3D::drawTorus(2.65f, 0.22f, 6, 14, Color4(1.0f, 0.88f, 0.30f));
                        Renderer3D::clearEmissive();
                    } else if (hv == 7) {
                        glTranslatef(0.0f, -1.5f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.80f);
                        Renderer3D::drawCone(1.55f, 2.6f, 10, Color4(0.96f, 0.80f, 0.26f));
                        Renderer3D::clearEmissive();
                    } else if (hv == 8 || isBossModel) {
                        Renderer3D::setEmissive(glow, 0.90f);
                        Renderer3D::drawOctahedron(0.95f, glow);
                        Renderer3D::clearEmissive();
                    }
                    glPopMatrix();
                },
                [&]() {
                    glPushMatrix();
                    if (hv == 4) {
                        glRotatef(90.0f, 1, 0, 0);
                        Renderer3D::setEmissive(glow, 0.75f);
                        Renderer3D::drawCylinder(0.24f, 0.20f, 6.4f, 8, Color4(0.92f, 0.90f, 0.80f));
                        Renderer3D::clearEmissive();
                    } else if (isBossModel) {
                        glRotatef(-58.0f, 0, 0, 1);
                        glTranslatef(0.0f, 4.6f, 0.0f);
                        Renderer3D::drawCylinder(0.28f, 0.28f, 14.5f, 8, armor);
                        glTranslatef(1.4f, 6.4f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.75f);
                        if (hv % 2 == 0) {
                            glRotatef(90.0f, 0, 0, 1);
                            Renderer3D::drawDiamondBlade(2.0f, 6.8f, 0.42f, glow, armor);
                        } else {
                            Renderer3D::drawBox(2.0f, 7.0f, 0.42f, glow);
                        }
                        Renderer3D::clearEmissive();
                    } else {
                        glRotatef(-48.0f, 0, 0, 1);
                        glTranslatef(0.0f, 5.2f, 0.0f);
                        drawStyledStaff(10.5f, animTime, attackSwing);
                    }
                    glPopMatrix();
                },
                [&]() {
                    if (hv == 3) {
                        glTranslatef(0.0f, 2.4f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.95f);
                        Renderer3D::drawOctahedron(0.85f, glow);
                        Renderer3D::clearEmissive();
                    }
                },
                [&]() {
                    if (hv == 6) {
                        glPushMatrix();
                        glTranslatef(-1.4f, 6.2f, 0.0f);
                        Renderer3D::drawBox(0.55f, 0.55f, 6.8f, Color4(0.42f, 0.26f, 0.16f));
                        for (int ps = -1; ps <= 1; ps += 2) {
                            glPushMatrix();
                            glTranslatef(0.0f, -2.4f, (float)ps * 2.8f);
                            Renderer3D::setEmissive(glow, 0.95f);
                            Renderer3D::drawCylinder(0.08f, 0.08f, 4.8f, 6, glow);
                            Renderer3D::clearEmissive();
                            glPopMatrix();
                        }
                        glPopMatrix();
                    }
                }
            );
            glPopMatrix();
            return;
        }

        // SPECIAL DEDICATED MODELS: 9 CANONICAL CHINESE QING-DYNASTY JIANGSHIS (Authentic Hats, Robes, Talismans, Prayer Beads, Shackles, Bells & Halberds!)
        if (sp->archetype >= 7 && sp->archetype <= 15) {
            bool isFlyer = (sp->archetype == 14);
            // Authentic Mr. Vampire stiff hop-pause-hop cadence (brief compression on ground, crisp arched leap)
            float hopRate = (sp->archetype == 10) ? 7.4f : ((sp->archetype == 11) ? 8.2f : 6.2f);
            float cycle = std::fmod(animTime * hopRate, 6.283185f);
            float hopWave = isMoving ? std::max(0.0f, std::sin(cycle)) : 0.0f;
            float hop = isFlyer ? 0.0f : (std::pow(hopWave, 0.72f) * 2.85f);
            float squatDeg = (!isFlyer && isMoving && hopWave <= 0.05f) ? 14.0f : 0.0f;
            float floatLift = isFlyer ? (5.8f + std::sin(animTime * 3.8f) * 1.4f) : 0.0f;

            glPushMatrix();
            Renderer3D::drawContactShadow(0, 0, 7.6f * sp->scale, 4.8f * sp->scale, isFlyer ? 0.36f : 0.48f);
            glScalef(sp->scale, sp->scale, sp->scale);
            glTranslatef(0.0f, hop + floatLift, 0.0f);
            if (isFlyer) {
                glRotatef(14.0f, 0, 0, 1); // Forward swooping ghost glide
            } else if (sp->archetype == 10) {
                glRotatef(8.0f * std::sin(animTime * 6.5f), 1, 0, 0); // Crooked plague sway
            }

            AnimeAppearance jApp = AnimeCharacterComposer::makeDiverseVariant(
                (int)type, (sp->archetype == 10 || sp->archetype == 14) ? AnimeGender::Female : AnimeGender::Male,
                armor, glow, skin, true, false, false, (sp->archetype == 15), isFlyer, false,
                (sp->archetype == 9 || sp->archetype == 13 || sp->archetype == 14 || sp->archetype == 15)
            );
            jApp.scale = 1.06f;
            jApp.hipHunch = isFlyer ? 6.0f : 9.0f;
            jApp.armorMetal = (sp->archetype == 8 || sp->archetype == 12);
            // Authentic Qing Official Robes (7) / Imperial Dragon Armor (10) / Furred Berserker Shroud (8)
            jApp.outfitStyle = (sp->archetype == 12 || sp->archetype == 15) ? 10 : ((sp->archetype == 11) ? 8 : 7);
            // Authentic Qing Mandarin Hat + Forehead Talisman (9), Bagua Taoist Crown (4), Shaggy Mane (0), Drought Halo (13)
            jApp.headgear = (sp->archetype == 11) ? 0 : ((sp->archetype == 13) ? 4 : ((sp->archetype == 15) ? 13 : 9));
            jApp.eyeStyle = (sp->archetype == 11 || sp->archetype == 15) ? 3 : 2;
            jApp.pauldronStyle = (sp->archetype == 8 || sp->archetype == 12 || sp->archetype == 15) ? 2 : 0;
            if (isFlyer) jApp.backProp = 3; // Spectral ghost shroud wings

            AnimePoseAngles jap;
            float armBounce = isMoving ? (hopWave * 10.0f - (squatDeg * 0.3f)) : std::sin(animTime * 2.2f) * 3.0f;
            jap.torsoLean = isFlyer ? -10.0f : (-4.0f - hopWave * 4.5f + squatDeg * 0.25f);
            jap.hipL = isFlyer ? -14.0f : (hopWave > 0.05f ? -10.0f : squatDeg * 0.6f);
            jap.hipR = jap.hipL;
            jap.kneeL = isFlyer ? 18.0f : (hopWave > 0.05f ? 14.0f : -squatDeg);
            jap.kneeR = jap.kneeL;
            jap.shPitchL = 82.0f + armBounce;
            jap.shPitchR = 82.0f + armBounce + slash * 0.55f;
            jap.elbL = 4.0f;
            jap.elbR = 4.0f;
            jap.headPitch = isFlyer ? -8.0f : (-4.0f + hopWave * 5.0f);

            auto drawClaws = [&](const Color4& clawCol) {
                glPushMatrix();
                for (int f = -1; f <= 1; f++) {
                    glPushMatrix();
                    glTranslatef(0.35f, 0.0f, (float)f * 0.22f);
                    glRotatef(-86.0f, 0, 0, 1);
                    Renderer3D::drawCone(0.09f, 1.35f, 5, clawCol);
                    glPopMatrix();
                }
                glPopMatrix();
            };

            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                jApp, animTime, attackSwing, false, [&]() { return jap; },
                [&]() {
                    // Left Hand: Claws + Variant Specific Kit
                    drawClaws(sp->archetype == 10 ? Color4(0.32f, 0.92f, 0.34f) : Color4(0.14f, 0.14f, 0.18f));
                    if (sp->archetype == 9) { // Heijiang Heavy Wrist Shackle + Hanging Iron Chain
                        glPushMatrix();
                        Renderer3D::setMetalMaterial(70.0f);
                        Renderer3D::drawTorus(0.45f, 0.11f, 6, 10, Color4(0.28f, 0.30f, 0.36f));
                        for (int lk = 1; lk <= 4; lk++) {
                            glTranslatef(0.0f, -0.58f, 0.0f);
                            Renderer3D::drawTorus(0.26f, 0.08f, 5, 8, Color4(0.22f, 0.24f, 0.30f));
                        }
                        Renderer3D::resetMaterial();
                        glPopMatrix();
                    } else if (sp->archetype == 13) { // Yinjia Bagua Eight-Trigram Shield Mirror
                        glPushMatrix();
                        glTranslatef(0.45f, 0.25f, 0.0f);
                        glRotatef(90.0f, 0, 0, 1);
                        Renderer3D::setEmissive(glow, 0.85f);
                        Renderer3D::drawCylinder(1.55f, 1.55f, 0.22f, 8, Color4(0.84f, 0.88f, 0.96f));
                        Renderer3D::drawTorus(1.62f, 0.14f, 6, 8, glow);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                },
                [&]() {
                    // Right Hand: Claws + Signature Folkloric Prop Attached Cleanly to Palm
                    drawClaws(sp->archetype == 11 ? Color4(0.88f, 0.18f, 0.20f) : Color4(0.14f, 0.14f, 0.18f));
                    if (sp->archetype == 8) { // Tongjia Bronze Temple Bell Slammer
                        glPushMatrix();
                        glTranslatef(0.55f, -0.35f, 0.0f);
                        Renderer3D::setMetalMaterial(86.0f);
                        Renderer3D::drawCylinder(0.85f, 1.45f, 2.25f, 10, armor);
                        Renderer3D::drawTorus(1.42f, 0.16f, 6, 10, glow);
                        Renderer3D::resetMaterial();
                        glPopMatrix();
                    } else if (sp->archetype == 9) { // Heijiang Wrist Shackle + Chain
                        glPushMatrix();
                        Renderer3D::setMetalMaterial(70.0f);
                        Renderer3D::drawTorus(0.45f, 0.11f, 6, 10, Color4(0.28f, 0.30f, 0.36f));
                        for (int lk = 1; lk <= 4; lk++) {
                            glTranslatef(0.0f, -0.58f, 0.0f);
                            Renderer3D::drawTorus(0.26f, 0.08f, 5, 8, Color4(0.22f, 0.24f, 0.30f));
                        }
                        Renderer3D::resetMaterial();
                        glPopMatrix();
                    } else if (sp->archetype == 12) { // Jinjia Royal Coffin Soul-Bell Staff
                        glPushMatrix();
                        glRotatef(-78.0f, 0, 0, 1);
                        glTranslatef(0.0f, 3.2f, 0.0f);
                        Renderer3D::drawCylinder(0.18f, 0.22f, 10.5f, 8, Color4(0.42f, 0.22f, 0.12f));
                        glTranslatef(0.0f, 5.4f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.90f);
                        Renderer3D::drawCylinder(0.65f, 1.05f, 1.55f, 8, Color4(1.0f, 0.84f, 0.24f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    } else if (sp->archetype == 13) { // Yinjia Cursed Yellow Talisman Fan
                        glPushMatrix();
                        glTranslatef(0.60f, 0.2f, 0.0f);
                        for (int t = -1; t <= 1; t++) {
                            glPushMatrix();
                            glRotatef((float)t * 22.0f, 1, 0, 0);
                            Renderer3D::setEmissive(glow, 0.75f);
                            Renderer3D::drawBox(0.10f, 1.45f, 0.45f, Color4(0.98f, 0.86f, 0.22f));
                            Renderer3D::clearEmissive();
                            glPopMatrix();
                        }
                        glPopMatrix();
                    } else if (sp->archetype == 14) { // Feijiang Cyan Ghost-Fire Lantern Hung from Rod
                        glPushMatrix();
                        glTranslatef(0.5f, 0.2f, 0.0f);
                        Renderer3D::drawCylinder(0.12f, 0.12f, 3.6f, 6, Color4(0.24f, 0.18f, 0.14f));
                        glTranslatef(1.2f, -1.5f, 0.0f);
                        Renderer3D::setEmissive(glow, 1.0f);
                        Renderer3D::drawCylinder(0.95f, 0.85f, 1.85f, 8, glow);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    } else if (sp->archetype == 15) { // Hanba Imperial Qing Halberd
                        glPushMatrix();
                        glRotatef(-76.0f, 0, 0, 1);
                        glTranslatef(0.0f, 3.8f, 0.0f);
                        Renderer3D::drawCylinder(0.24f, 0.24f, 13.0f, 8, Color4(0.28f, 0.16f, 0.12f));
                        glTranslatef(0.0f, 6.6f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.75f);
                        Renderer3D::drawDiamondBlade(1.55f, 5.2f, 0.44f, Color4(0.96f, 0.78f, 0.24f), glow);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                },
                [&]() {
                    // Clean Per-Variant Head Accents (NO overlapping box over headgear 9's talisman!)
                    if (sp->archetype == 11) {
                        // Maojiang: Wild Shaggy Crimson Fur Mane + Half-Torn Tilted Talisman Seal!
                        glPushMatrix();
                        glTranslatef(-0.25f, 0.35f, 0.0f);
                        for (int s = 0; s < 5; s++) {
                            float ang = -60.0f + (float)s * 30.0f;
                            glPushMatrix();
                            glRotatef(ang, 0, 1, 0);
                            glTranslatef(-0.95f, 0.15f, 0.0f);
                            glRotatef(115.0f, 0, 0, 1);
                            Renderer3D::drawCone(0.45f, 1.75f, 6, Color4(0.44f, 0.14f, 0.16f));
                            glPopMatrix();
                        }
                        glPopMatrix();
                        glPushMatrix();
                        glTranslatef(1.18f, 0.32f, 0.36f);
                        glRotatef(34.0f + std::sin(animTime * 9.0f) * 14.0f, 1, 0, 0);
                        Renderer3D::drawBox(0.08f, 0.95f, 0.38f, Color4(0.98f, 0.84f, 0.22f));
                        glPopMatrix();
                    } else if (sp->archetype == 15) {
                        // Hanba: Blazing Drought Crown Forehead Seal
                        glPushMatrix();
                        glTranslatef(1.22f, 0.22f, 0.0f);
                        Renderer3D::setEmissive(glow, 0.95f);
                        Renderer3D::drawBox(0.10f, 1.15f, 0.46f, Color4(1.0f, 0.38f, 0.12f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                },
                [&]() {
                    // Torso Chest Accents: Qing Mandarin Rank Square (Buzi) + Court Prayer Beads (Chaozhu)
                    glPushMatrix();
                    glTranslatef(1.26f, 12.1f, 0.0f);
                    Renderer3D::drawBox(0.10f, 1.35f, 1.45f, (sp->archetype == 12 || sp->archetype == 15) ? Color4(0.98f, 0.82f, 0.22f) : glow);
                    glPopMatrix();
                    // Qing Court Bead Necklace draped around collar
                    glPushMatrix();
                    glTranslatef(0.28f, 13.6f, 0.0f);
                    glRotatef(74.0f, 0, 0, 1);
                    Renderer3D::drawTorus(1.12f, 0.12f, 6, 12, Color4(0.86f, 0.72f, 0.30f));
                    glPopMatrix();

                    if (sp->archetype == 7) { // Baijiang White Frost-Mold Shoulder Tufts
                        for (float side : { -1.0f, 1.0f }) {
                            glPushMatrix();
                            glTranslatef(0.0f, 14.0f, side * 1.65f);
                            Renderer3D::drawSphere(0.55f, 7, 7, Color4(0.90f, 0.94f, 0.96f));
                            glPopMatrix();
                        }
                    } else if (sp->archetype == 10) { // Lyujiang Waist Corpse-Plague Censer + Toxic Aura
                        glPushMatrix();
                        glTranslatef(0.6f, 8.8f, 1.45f);
                        Renderer3D::drawCylinder(0.55f, 0.45f, 0.95f, 8, Color4(0.22f, 0.34f, 0.24f));
                        Renderer3D::setEmissive(glow, 0.95f);
                        Renderer3D::drawSphere(0.45f, 7, 7, glow);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    } else if (sp->archetype == 12) { // Jinjia Imperial Coffin-Seal Back Banner
                        glPushMatrix();
                        glTranslatef(-1.35f, 13.8f, 0.0f);
                        Renderer3D::drawBox(0.22f, 5.2f, 1.45f, Color4(0.32f, 0.14f, 0.08f));
                        Renderer3D::setEmissive(glow, 0.80f);
                        Renderer3D::drawBox(0.26f, 4.2f, 0.72f, Color4(1.0f, 0.84f, 0.24f));
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    } else if (sp->archetype == 15) { // Hanba Ground Drought Crack Ring
                        glPushMatrix();
                        glTranslatef(0.0f, 0.35f - hop, 0.0f);
                        glRotatef(animTime * 42.0f, 0, 1, 0);
                        Renderer3D::setEmissive(glow, 0.90f);
                        Renderer3D::drawTorus(4.6f, 0.20f, 6, 16, glow);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                }
            );
            glPopMatrix();
            return;
        }

        // Mounted Undead Lancer / Spectral Cavalier / Elite Dread Outrider (archetype == 5)
        if (sp->archetype == 5) {
            EquineGallopPose g = computeEquineGallopPose(animTime, isMoving);
            float mountLunge = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 5.2f : 0.0f;
            glPushMatrix();
            Renderer3D::drawContactShadow(mountLunge * 0.45f, 0, 15.0f * sp->scale, 6.8f * sp->scale, 0.50f);
            glScalef(sp->scale, sp->scale, sp->scale);
            glTranslatef(mountLunge, 0.0f, 0.0f);

            drawEquineSkeletonRig(animTime, g, true, skin, shadow, armor, glow);
            glPushMatrix();
            glTranslatef(-0.5f, 15.6f + g.bodyBob, 0.0f);
            glRotatef(g.bodyPitch * 0.4f + 6.0f, 0, 0, 1);

            AnimeAppearance rider = AnimeCharacterComposer::makeDiverseVariant(
                (int)type, AnimeGender::Male, armor, glow, shadow, true, false, false, sp->isElite, false, false, false
            );
            rider.seatedOnMount = true;
            rider.headgear = 7;
            rider.backProp = 1;
            AnimePoseAngles rap;
            rap.hipL = 38.0f; rap.kneeL = -64.0f;
            rap.hipR = 38.0f; rap.kneeR = -64.0f;
            rap.shPitchL = 42.0f; rap.elbL = 30.0f;
            rap.shPitchR = 30.0f + slash; rap.elbR = 32.0f;

            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                rider, animTime, attackSwing, false, [&]() { return rap; },
                [&]() {},
                [&]() {
                    glPushMatrix();
                    glRotatef(-76.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.8f, 0.0f);
                    Renderer3D::drawCylinder(0.24f, 0.24f, 16.0f, 8, armor);
                    glTranslatef(0.0f, 8.2f, 0.0f);
                    Renderer3D::setEmissive(glow, 0.60f);
                    Renderer3D::drawCone(0.85f, 3.4f, 5, glow);
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                },
                [&]() {}, [&]() {}
            );
            glPopMatrix();
            glPopMatrix();
            return;
        }

        // Beast / Quadruped / Armored Hellhound & Carrion Hound (archetype == 4 && !isFlying)
        if (sp->archetype == 4 && !sp->isFlying) {
            float run = isMoving ? std::sin(animTime * 14.0f) * 34.0f : 0.0f;
            glPushMatrix();
            Renderer3D::drawContactShadow(0, 0, 6.2f * sp->scale, 4.5f * sp->scale, 0.48f);
            glScalef(sp->scale, sp->scale, sp->scale);
            glTranslatef(0.0f, std::abs(std::sin(animTime * 14.0f)) * 0.7f, 0.0f);
            glPushMatrix();
            glTranslatef(0.0f, 4.0f, 0.0f);
            Renderer3D::setMetalMaterial(55.0f);
            Renderer3D::drawLoftedTorso(1.5f, 1.9f, 1.8f, 2.2f, 2.0f, 2.4f, 5.8f, 8, skin);
            Renderer3D::drawBox(5.2f, 1.8f, 3.4f, armor);
            for (int r = -1; r <= 1; r++) {
                glPushMatrix();
                glTranslatef((float)r * 1.5f, 1.4f, 0.0f);
                Renderer3D::setEmissive(glow, 0.50f);
                Renderer3D::drawCone(0.48f, 2.1f, 4, glow);
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
            glPopMatrix();
            glPushMatrix();
            glTranslatef(3.8f, 5.0f, 0.0f);
            Renderer3D::drawBox(2.8f, 1.9f, 2.2f, armor);
            glTranslatef(1.2f, -0.3f, 0.0f);
            Renderer3D::drawBox(1.8f, 1.1f, 1.6f, skin);
            Renderer3D::setEmissive(glow, 0.80f);
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(-0.2f, 0.65f, (float)s * 0.65f);
                Renderer3D::drawSphere(0.32f, 6, 6, glow);
                glPopMatrix();
            }
            if (sp->isElite) {
                for (int s = -1; s <= 1; s += 2) {
                    glPushMatrix();
                    glTranslatef(-1.1f, 1.2f, (float)s * 0.9f);
                    glRotatef(-35.0f * (float)s, 1, 0, 0);
                    Renderer3D::drawCone(0.35f, 1.9f, 4, glow);
                    glPopMatrix();
                }
            }
            Renderer3D::clearEmissive();
            glPopMatrix();
            const float hx[4] = { 2.3f, 2.3f, -2.3f, -2.3f };
            const float hz[4] = { 1.2f, -1.2f, 1.2f, -1.2f };
            for (int i = 0; i < 4; i++) {
                glPushMatrix();
                glTranslatef(hx[i], 3.2f, hz[i]);
                glRotatef(i < 2 ? run : -run, 0, 0, 1);
                glTranslatef(0.0f, -1.6f, 0.0f);
                Renderer3D::drawBox(0.95f, 3.2f, 0.95f, armor);
                glTranslatef(0.0f, -1.5f, 0.0f);
                Renderer3D::drawBox(1.1f, 0.6f, 1.1f, glow);
                glPopMatrix();
            }
            glPopMatrix();
            return;
        }

        // All Remaining Extra Undead (5,000 HP Juggernauts / Act 6+ Undead / Mages / Gargoyles / Berserkers) -> Non-Repeating Anime GLB!
        bool isJugg = sp->isArmoredJuggernaut;
        bool isHeavy = (sp->archetype == 1 || isJugg);
        BipedalPose p = computeBipedalPose(animTime, attackSwing, isMoving, isHeavy ? 4.0f : 7.5f, isHeavy ? 6.0f : 12.0f);

        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, (isJugg ? 7.8f : (isHeavy ? 6.2f : 4.6f)) * sp->scale, (isJugg ? 7.8f : (isHeavy ? 6.2f : 4.6f)) * sp->scale, 0.50f);
        glScalef(sp->scale, sp->scale, sp->scale);
        glTranslatef(0.0f, hover, 0.0f);

        bool isFem = (!isJugg && !isHeavy && ((int)type % 4 == 0));
        AnimeAppearance app = AnimeCharacterComposer::makeDiverseVariant(
            (int)type, isFem ? AnimeGender::Female : AnimeGender::Male,
            armor, glow, shadow,
            true, false, false, isJugg || sp->isElite, sp->isFlying, (sp->archetype == 2), (sp->archetype == 3)
        );
        app.scale = isJugg ? 1.24f : (isHeavy ? 1.14f : 1.02f);
        app.widthScale = isJugg ? 1.24f : (isHeavy ? 1.14f : 1.0f);
        app.hipHunch = isHeavy ? 6.0f : 12.0f;
        app.skinCol = skin;

        AnimePoseAngles ap = toAnimePose(p);
        ap.shPitchR = 28.0f + slash + p.shPitchR * 0.4f;
        ap.elbR = std::max(16.0f, p.elbR);

        bool carryShield = isJugg || type == UnitType::UndeadBoneShielder || type == UnitType::UndeadObsidianKnight || type == UnitType::UndeadEliteShieldWall;
        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                if (carryShield) {
                    glPushMatrix();
                    glTranslatef(0.8f, 0.4f, -1.0f);
                    glRotatef(104.0f, 0, 1, 0);
                    float shH = isJugg ? 7.6f : 5.8f;
                    float shW = isJugg ? 4.8f : 3.6f;
                    drawStyledShield(shW, shH, 0.85f, animTime, armor);
                    glPopMatrix();
                } else if (type == UnitType::UndeadEliteBerserker || type == UnitType::UndeadEliteShadowAssassin) {
                    glPushMatrix();
                    glRotatef(-65.0f, 0, 0, 1);
                    glTranslatef(0.0f, 2.8f, 0.0f);
                    Renderer3D::drawDiamondBlade(1.4f, 6.2f, 0.45f, glow, armor);
                    glPopMatrix();
                }
            },
            [&]() {
                glPushMatrix();
                if (sp->archetype == 2) {
                    glRotatef(-86.0f, 0, 0, 1);
                    glTranslatef(0.0f, 2.4f, 0.0f);
                    Renderer3D::setMetalMaterial(70.0f);
                    Renderer3D::drawBox(0.95f, 5.2f, 3.6f, armor);
                    Renderer3D::setEmissive(glow, 0.70f);
                    Renderer3D::drawOctahedron(0.95f, glow);
                    Renderer3D::clearEmissive();
                } else if (sp->archetype == 3) {
                    glRotatef(-25.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.2f, 0.0f);
                    Renderer3D::drawCylinder(0.26f, 0.24f, 13.0f, 8, armor);
                    glTranslatef(0.0f, 6.8f, 0.0f);
                    Renderer3D::setCrystalMaterial(98.0f);
                    Renderer3D::setEmissive(glow, 0.75f);
                    Renderer3D::drawOctahedron(1.55f, glow);
                    Renderer3D::drawTorus(1.8f, 0.16f, 6, 12, glow);
                    Renderer3D::clearEmissive();
                    Renderer3D::resetMaterial();
                } else if (type == UnitType::UndeadEliteReaper) {
                    glRotatef(-58.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.8f, 0.0f);
                    Renderer3D::drawCylinder(0.24f, 0.24f, 13.5f, 8, armor);
                    glTranslatef(1.8f, 6.4f, 0.0f);
                    glRotatef(90.0f, 0, 0, 1);
                    Renderer3D::setEmissive(glow, 0.60f);
                    Renderer3D::drawDiamondBlade(1.8f, 6.8f, 0.4f, glow, armor);
                    Renderer3D::clearEmissive();
                } else if (isHeavy) {
                    glRotatef(-60.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.2f, 0.0f);
                    Renderer3D::drawCylinder(0.30f, 0.30f, 10.0f, 8, armor);
                    glTranslatef(0.0f, 4.6f, 0.0f);
                    Renderer3D::setMetalMaterial(90.0f);
                    Renderer3D::drawBox(3.4f, 2.8f, 2.2f, armor);
                    Renderer3D::setEmissive(glow, 0.60f);
                    Renderer3D::drawBox(3.6f, 0.9f, 2.4f, glow);
                    Renderer3D::clearEmissive();
                } else {
                    glRotatef(-62.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.8f, 0.0f);
                    Renderer3D::drawDiamondBlade(1.45f, 8.8f, 0.50f, sp->isElite ? glow : Color4(0.75f, 0.78f, 0.82f), armor);
                }
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                glPushMatrix();
                glTranslatef(1.15f, 10.6f, 0.0f);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::setEmissive(glow, 0.65f);
                Renderer3D::drawOctahedron(isJugg ? 1.10f : (sp->isElite ? 0.80f : 0.55f), glow);
                Renderer3D::clearEmissive();
                Renderer3D::resetMaterial();
                glPopMatrix();

                if (sp->explodesOnDeath) {
                    glPushMatrix();
                    glTranslatef(0.45f, 9.6f, 0.0f);
                    Renderer3D::setCrystalMaterial(95.0f);
                    Renderer3D::setEmissive(glow, 0.75f);
                    Renderer3D::drawSphere(1.45f, 10, 10, glow);
                    Renderer3D::clearEmissive();
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
            }
        );
        glPopMatrix();
    }

    // --- 150 VAMPIRE DOMINION VARIANTS (80 BLOODLINES + 70 HYPNOTIC VAMPIRES -> NON-REPEATING ANIME GLB!) ---
    static void drawExtraVampireVariant(UnitType type, float animTime, float attackSwing = 0.0f, bool isMoving = true) {
        const ExtraVampireSpec* sp = GetExtraVampireSpec(type);
        if (!sp) return;

        Color4 armor = sp->primaryCol;
        Color4 trim  = sp->secondaryCol;
        Color4 glow  = sp->glowCol;
        Color4 membrane(std::min(1.0f, armor.r + 0.14f), 0.04f, std::min(1.0f, armor.b + 0.10f), 0.92f);
        float slash = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 65.0f : 0.0f;

        // NOVEL HYPNOTIC VAMPIRE 3D ARCHETYPES (70 VampireHypno variants: Parasol, Opera Hat, Chandelier, Moth-Wings, Harp, Coffin Shrine, Geisha Fans, Gargoyle Mirror)
        if (sp->hypnoVisual >= 1 && sp->hypnoVisual <= 8) {
            int vv = sp->hypnoVisual;
            float hoverBob = 2.2f + std::sin(animTime * 4.2f) * 0.95f;
            glPushMatrix();
            Renderer3D::drawContactShadow(0, 0, 7.2f * sp->scale, 7.2f * sp->scale, 0.46f);
            glScalef(sp->scale, sp->scale, sp->scale);
            glTranslatef(0.0f, hoverBob, 0.0f);

            glPushMatrix();
            glTranslatef(0.0f, 0.25f - hoverBob, 0.0f);
            glRotatef(animTime * 75.0f, 0, 1, 0);
            Renderer3D::setEmissive(glow, 0.88f);
            Renderer3D::drawTorus(5.4f, 0.20f, 6, 16, glow);
            Renderer3D::clearEmissive();
            glPopMatrix();

            bool vFem = (vv == 1 || vv == 4 || vv == 5 || vv == 7 || ((int)type % 2 == 0));
            AnimeAppearance app = AnimeCharacterComposer::makeDiverseVariant(
                (int)type, vFem ? AnimeGender::Female : AnimeGender::Male,
                armor, trim, glow, false, true, true, (vv == 3 || vv == 6), true, false, true
            );
            app.scale = 1.06f;
            app.eyeStyle = 4; // Hypnotic crimson-violet eyes!
            app.backProp = (vv == 4) ? 7 : 3;
            app.outfitStyle = (vv == 1 || vv == 5 || vv == 7) ? 6 : app.outfitStyle;

            BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, 5.2f, 2.0f);
            AnimePoseAngles ap = toAnimePose(bp);
            ap.shPitchL = 32.0f + slash * 0.5f; ap.elbL = 22.0f;
            ap.shPitchR = 34.0f + slash; ap.elbR = 22.0f;

            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                app, animTime, attackSwing, isMoving, [&]() { return ap; },
                [&]() {
                    if (vv == 5) {
                        Renderer3D::setEmissive(glow, 0.85f);
                        Renderer3D::drawTorus(2.2f, 0.22f, 6, 12, trim);
                        Renderer3D::clearEmissive();
                    } else if (vv == 7) {
                        Renderer3D::drawCone(2.6f, 0.35f, 10, glow);
                    } else if (vv == 8) {
                        glRotatef(90.0f, 0, 0, 1);
                        Renderer3D::setEmissive(glow, 0.85f);
                        Renderer3D::drawCylinder(2.5f, 2.5f, 0.35f, 8, glow);
                        Renderer3D::clearEmissive();
                    } else {
                        Renderer3D::setEmissive(glow, 0.90f);
                        Renderer3D::drawSphere(1.05f, 8, 8, glow);
                        Renderer3D::clearEmissive();
                    }
                },
                [&]() {
                    if (vv == 1) {
                        glTranslatef(0.0f, 4.8f, 0.0f);
                        Renderer3D::drawCylinder(0.18f, 0.18f, 8.5f, 6, trim);
                        glTranslatef(0.0f, 4.4f, 0.0f);
                        glRotatef(animTime * 65.0f, 0, 1, 0);
                        Renderer3D::setEmissive(glow, 0.55f);
                        Renderer3D::drawCone(4.4f, 1.85f, 12, armor);
                        Renderer3D::drawTorus(4.4f, 0.16f, 6, 12, glow);
                        Renderer3D::clearEmissive();
                    } else if (vv == 7) {
                        Renderer3D::drawCone(2.6f, 0.35f, 10, trim);
                    } else {
                        glRotatef(-25.0f, 0, 0, 1);
                        glTranslatef(0.0f, 3.8f, 0.0f);
                        drawStyledStaff(12.5f, animTime, attackSwing);
                    }
                },
                [&]() {
                    if (vv == 2) {
                        glPushMatrix();
                        glTranslatef(0.0f, 1.85f, 0.0f);
                        Renderer3D::drawCylinder(2.4f, 2.4f, 0.30f, 12, Color4(0.12f, 0.08f, 0.16f));
                        Renderer3D::drawCylinder(1.25f, 1.50f, 2.0f, 10, Color4(0.12f, 0.08f, 0.16f));
                        Renderer3D::drawCone(0.42f, 2.3f, 6, glow);
                        glPopMatrix();
                    } else if (vv == 3) {
                        glPushMatrix();
                        glTranslatef(0.0f, 3.2f, 0.0f);
                        glRotatef(animTime * 45.0f, 0, 1, 0);
                        Renderer3D::drawTorus(3.0f, 0.18f, 6, 14, trim);
                        for (int c = 0; c < 6; c++) {
                            float a = (float)c * 60.0f;
                            glPushMatrix();
                            glRotatef(a, 0, 1, 0);
                            glTranslatef(3.0f, 0.55f, 0.0f);
                            Renderer3D::setEmissive(glow, 0.95f);
                            Renderer3D::drawCylinder(0.16f, 0.16f, 0.95f, 6, glow);
                            Renderer3D::clearEmissive();
                            glPopMatrix();
                        }
                        glPopMatrix();
                    }
                },
                [&]() {
                    if (vv == 6) {
                        glPushMatrix();
                        glTranslatef(-1.75f, 10.2f, 0.0f);
                        Renderer3D::drawBox(1.1f, 7.6f, 3.6f, Color4(0.14f, 0.08f, 0.14f));
                        Renderer3D::setEmissive(glow, 0.75f);
                        Renderer3D::drawBox(0.28f, 6.6f, 2.7f, glow);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                }
            );
            glPopMatrix();
            return;
        }

        if (sp->archetype == 4 || sp->isMounted) {
            EquineGallopPose g = computeEquineGallopPose(animTime, isMoving);
            float mountLunge = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 5.2f : 0.0f;
            glPushMatrix();
            Renderer3D::drawContactShadow(mountLunge * 0.45f, 0, 15.0f * sp->scale, 6.8f * sp->scale, 0.45f);
            glScalef(sp->scale, sp->scale, sp->scale);
            glTranslatef(mountLunge, 0.0f, 0.0f);
            drawEquineSkeletonRig(animTime, g, true, Color4(0.14f, 0.06f, 0.10f), trim, armor, glow);
            drawVampireBatWings(animTime, 12.2f + g.bodyBob, 1.48f, 18.0f, armor, membrane);

            glPushMatrix();
            glTranslatef(-0.5f, 15.6f + g.bodyBob, 0.0f);
            glRotatef(g.bodyPitch * 0.4f + 6.0f, 0, 0, 1);
            AnimeAppearance rider = AnimeCharacterComposer::makeDiverseVariant(
                (int)type, ((int)type % 3 == 0) ? AnimeGender::Female : AnimeGender::Male,
                armor, trim, glow, false, true, false, false, false, false, false
            );
            rider.seatedOnMount = true;
            rider.backProp = 3;
            AnimePoseAngles rap;
            rap.hipL = 38.0f; rap.kneeL = -64.0f;
            rap.hipR = 38.0f; rap.kneeR = -64.0f;
            rap.shPitchL = 34.0f; rap.elbL = 32.0f;
            rap.shPitchR = 34.0f + slash; rap.elbR = 22.0f;
            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                rider, animTime, attackSwing, false, [&]() { return rap; },
                [&]() {},
                [&]() {
                    glRotatef(-74.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.0f, 0.0f);
                    drawStyledPolearm(14.5f, animTime);
                },
                [&]() {}, [&]() {}
            );
            glPopMatrix();
            glPopMatrix();
            return;
        }

        float hoverBob = 1.6f + std::sin(animTime * 3.6f) * 0.85f;
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 6.8f * sp->scale, 6.8f * sp->scale, 0.44f);
        glScalef(sp->scale, sp->scale, sp->scale);
        glTranslatef(0.0f, hoverBob, 0.0f);

        bool vFem = (sp->archetype == 2 || ((int)type % 3 == 1));
        AnimeAppearance app = AnimeCharacterComposer::makeDiverseVariant(
            (int)type, vFem ? AnimeGender::Female : AnimeGender::Male,
            armor, trim, glow, false, true, false, (sp->archetype == 5), true, sp->isRanged, (sp->archetype == 2)
        );
        app.scale = (sp->archetype == 5) ? 1.18f : ((sp->archetype == 3) ? 1.10f : 1.04f);
        app.widthScale = (sp->archetype == 3 || sp->archetype == 5) ? 1.12f : 1.0f;
        app.backProp = 3;
        if (sp->archetype == 2) app.outfitStyle = 6;

        BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, 5.4f, 2.0f);
        AnimePoseAngles ap = toAnimePose(bp);
        ap.shPitchL = 34.0f + slash * 0.6f; ap.elbL = 22.0f;
        ap.shPitchR = 34.0f + slash; ap.elbR = 22.0f;

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                if (sp->archetype == 2 || sp->archetype == 0) {
                    Renderer3D::setEmissive(glow, 0.90f);
                    Renderer3D::drawSphere(sp->archetype == 2 ? 1.25f : 0.85f, 8, 8, glow);
                    Renderer3D::clearEmissive();
                }
            },
            [&]() {
                glPushMatrix();
                if (sp->isRanged && sp->archetype == 1) {
                    glRotatef(-88.0f, 0, 0, 1);
                    Renderer3D::drawBox(0.95f, 4.4f, 0.95f, armor);
                    Renderer3D::drawBox(0.45f, 0.70f, 4.8f, glow);
                } else if (sp->archetype == 2) {
                    glRotatef(-22.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.0f, 0.0f);
                    drawStyledStaff(13.0f, animTime, attackSwing);
                } else if (sp->archetype == 3) {
                    glRotatef(-65.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.8f, 0.0f);
                    drawStyledHammer(10.5f, 0.85f, animTime);
                } else {
                    glRotatef(-60.0f, 0, 0, 1);
                    glTranslatef(0.0f, 1.0f, 0.0f);
                    drawStyledSword(sp->archetype == 5 ? 11.5f : 9.0f, 1.1f, animTime);
                }
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                if (sp->archetype == 5) {
                    glPushMatrix();
                    glTranslatef(-1.45f, 10.8f, 0.0f);
                    glRotatef(90.0f, 0, 1, 0);
                    glRotatef(animTime * 65.0f, 0, 0, 1);
                    Renderer3D::setEmissive(glow, 0.95f);
                    Renderer3D::drawTorus(2.8f, 0.20f, 6, 14, glow);
                    Renderer3D::clearEmissive();
                    glPopMatrix();
                }
            }
        );
        glPopMatrix();
    }

    // --- PLAYABLE ACT V ALLIED GENERALS (Sir Galahad, Lady Zephyr, Captain Lyra, Grim Ironbeard, Lord Aldric -> ANIME GLB HEROES!) ---
    static void drawSinglePlayingCard(float w, float h, int suitIdx, float alpha = 1.0f) {
        // Crisp 2-sided ivory playing card with gilded frame & bold Suit Pip (Heart / Diamond / Spade / Club)
        const Color4 ivory(0.98f, 0.96f, 0.90f, alpha);
        const Color4 goldEdge(0.96f, 0.78f, 0.22f, alpha);
        const bool isRed = (suitIdx % 2 == 0); // 0: Diamond, 2: Heart -> Red; 1: Spade, 3: Club -> Midnight Ink
        const Color4 suitCol = isRed ? Color4(0.88f, 0.14f, 0.22f, alpha) : Color4(0.12f, 0.14f, 0.24f, alpha);
        const Color4 backCol(0.18f, 0.12f, 0.36f, alpha);

        // Card base & crisp border frame
        Renderer3D::setMaterial(0.16f, 0.14f, 0.12f, 36.0f);
        Renderer3D::drawBox(w, 0.12f, h, goldEdge);
        Renderer3D::drawBox(w * 0.92f, 0.16f, h * 0.92f, ivory);
        // Decorative cosmic-royal back backing strip & center emblem visible on underside flip
        glPushMatrix();
        glTranslatef(0.0f, -0.055f, 0.0f);
        Renderer3D::drawBox(w * 0.80f, 0.07f, h * 0.80f, backCol);
        glPopMatrix();

        // Thin inner suit border lines
        Renderer3D::drawBox(w * 0.84f, 0.175f, 0.12f, suitCol);
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, h * 0.40f);
        Renderer3D::drawBox(w * 0.84f, 0.175f, 0.10f, suitCol);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, -h * 0.40f);
        Renderer3D::drawBox(w * 0.84f, 0.175f, 0.10f, suitCol);
        glPopMatrix();

        // Corner suit pips (top-left & bottom-right)
        for (int c = -1; c <= 1; c += 2) {
            glPushMatrix();
            glTranslatef((float)c * w * 0.31f, 0.095f, (float)c * h * 0.31f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::drawBox(w * 0.13f, 0.05f, w * 0.13f, suitCol);
            glPopMatrix();
        }

        // Bold Center Suit Emblem on Top Face
        glPushMatrix();
        glTranslatef(0.0f, 0.095f, 0.0f);
        Renderer3D::setEmissive(suitCol, 0.35f);
        int suit = ((suitIdx % 4) + 4) % 4;
        if (suit == 0) {
            // Red Diamond (♦)
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
            glScalef(w * 0.28f, 0.06f, w * 0.28f);
            Renderer3D::drawBox(1.0f, 1.0f, 1.0f, suitCol);
        } else if (suit == 2) {
            // Red Heart (♥): two top lobes + rotated diamond point
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef((float)s * w * 0.10f, 0.0f, w * 0.08f);
                Renderer3D::drawSphere(w * 0.12f, 8, 8, suitCol);
                glPopMatrix();
            }
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, -w * 0.03f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::drawBox(w * 0.22f, 0.06f, w * 0.22f, suitCol);
            glPopMatrix();
        } else if (suit == 1) {
            // Royal Spade (♠): inverted pointed diamond + stem base
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, w * 0.04f);
            glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::drawBox(w * 0.23f, 0.06f, w * 0.23f, suitCol);
            glPopMatrix();
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, -w * 0.14f);
            Renderer3D::drawBox(w * 0.09f, 0.06f, w * 0.15f, suitCol);
            glPopMatrix();
        } else {
            // Midnight Club (♣): trefoil of 3 crisp spheres + stem
            for (int k = 0; k < 3; ++k) {
                float a = (float)k * 2.094395f + 1.570796f;
                glPushMatrix();
                glTranslatef(std::cos(a) * w * 0.11f, 0.0f, std::sin(a) * w * 0.11f);
                Renderer3D::drawSphere(w * 0.105f, 8, 8, suitCol);
                glPopMatrix();
            }
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, -w * 0.15f);
            Renderer3D::drawBox(w * 0.08f, 0.06f, w * 0.14f, suitCol);
            glPopMatrix();
        }
        Renderer3D::clearEmissive();
        glPopMatrix();
        Renderer3D::resetMaterial();
    }

    // Crisp King of Spades (K♠) Playing Card held by Nene in cutscenes & finishing moves!
    static void drawKingOfSpadesCard(float w = 3.2f, float h = 2.2f) {
        drawSinglePlayingCard(w, h, 1, 1.0f);
        const Color4 inkCol(0.08f, 0.10f, 0.18f, 1.0f);
        const Color4 goldK(0.95f, 0.78f, 0.18f, 1.0f);
        // Bold 3D 'K' + mini Spade markers on top-left & bottom-right corners (visible both front & angle)
        for (int c = -1; c <= 1; c += 2) {
            glPushMatrix();
            glTranslatef((float)c * w * 0.28f, 0.115f, (float)c * h * 0.24f);
            if (c < 0) glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            // Vertical stem of 'K'
            glPushMatrix();
            glTranslatef(-w * 0.055f, 0.0f, 0.0f);
            Renderer3D::drawBox(w * 0.042f, 0.045f, h * 0.26f, inkCol);
            glPopMatrix();
            // Upper diagonal of 'K'
            glPushMatrix();
            glTranslatef(w * 0.015f, 0.0f, h * 0.058f);
            glRotatef(-42.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::drawBox(w * 0.14f, 0.045f, h * 0.045f, inkCol);
            glPopMatrix();
            // Lower diagonal of 'K'
            glPushMatrix();
            glTranslatef(w * 0.015f, 0.0f, -h * 0.058f);
            glRotatef(42.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::drawBox(w * 0.14f, 0.045f, h * 0.045f, inkCol);
            glPopMatrix();
            // Golden King Crown Accent bar above 'K'
            glPushMatrix();
            glTranslatef(-w * 0.01f, 0.015f, h * 0.155f);
            Renderer3D::drawBox(w * 0.14f, 0.04f, h * 0.04f, goldK);
            glPopMatrix();
            glPopMatrix();
        }
        Renderer3D::resetMaterial();
    }

    static void drawFlyingChronoCard(float animTime) {
        // Multi-card Playing Card Swarm ("biến thành những lá bài") darting forward (+X) when running!
        glPushMatrix();
        Renderer3D::drawContactShadow(0.0f, -4.8f, 7.6f, 6.4f, 0.34f);

        // 1) Lead Ace / Joker Glider Card spearheading the dash along +X
        glPushMatrix();
        glTranslatef(2.6f, 1.4f + std::sin(animTime * 7.2f) * 0.45f, 0.0f);
        glRotatef(-16.0f + std::sin(animTime * 9.0f) * 8.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(std::sin(animTime * 5.8f) * 22.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(animTime * 190.0f, 0.0f, 1.0f, 0.0f);
        drawSinglePlayingCard(5.8f, 3.9f, 2, 0.98f);
        glPopMatrix();

        // 2) Swirling Aerodynamic Trail of 8 Fluttering Playing Cards sweeping back toward -X
        for (int i = 0; i < 8; ++i) {
            float u = (float)i / 7.0f;
            float phase = animTime * 7.4f - (float)i * 0.85f;
            float rad = 1.85f + u * 2.35f + 0.45f * std::sin(animTime * 4.5f + (float)i);
            float cx = 1.4f - u * 11.2f + std::sin(phase * 0.6f) * 0.65f;
            float cy = 1.2f + std::sin(phase) * rad * 0.72f + (0.5f - u) * 0.8f;
            float cz = std::cos(phase) * rad;

            glPushMatrix();
            glTranslatef(cx, cy, cz);
            glRotatef(-20.0f + std::sin(phase * 1.4f) * 28.0f, 0.0f, 0.0f, 1.0f);
            glRotatef(phase * 62.0f + (float)i * 45.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(std::cos(phase * 1.3f) * 34.0f, 1.0f, 0.0f, 0.0f);
            float sc = 1.05f - u * 0.34f;
            glScalef(sc, sc, sc);
            drawSinglePlayingCard(4.6f, 3.1f, i, std::clamp(1.0f - u * 0.25f, 0.65f, 1.0f));
            glPopMatrix();

            // Chronal card-dust diamond sparks woven through the wake
            if (i % 2 == 0) {
                glPushMatrix();
                glTranslatef(cx - 0.8f, cy, cz);
                glRotatef(animTime * 220.0f + (float)i * 30.0f, 0.4f, 1.0f, 0.2f);
                Color4 spCol = (i % 4 == 0) ? Color4(0.35f, 0.95f, 1.0f, 0.82f) : Color4(0.96f, 0.32f, 0.56f, 0.82f);
                Renderer3D::setEmissive(spCol, 0.90f);
                Renderer3D::drawOctahedron(0.44f - u * 0.14f, spCol);
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        }
        glPopMatrix();
    }

    static void drawBunnyGiftBox3D(float animTime, float fuseRem, int rarity) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0.0f, 0.0f, 5.2f, 5.2f, 0.44f);
        // Excitable bouncy gacha hop that speeds up right before popping open
        float urgency = 1.0f + std::clamp((3.2f - fuseRem) * 1.4f, 0.0f, 4.5f);
        float hop = std::abs(std::sin(animTime * (4.2f + urgency * 1.6f))) * (0.95f + 0.35f * urgency);
        float wobble = std::sin(animTime * 9.5f * (1.0f + 0.25f * urgency)) * (6.0f + 4.0f * urgency);
        glTranslatef(0.0f, 2.7f + hop, 0.0f);
        glRotatef(animTime * 48.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(wobble, 0.0f, 0.0f, 1.0f);

        Color4 boxCol(0.96f, 0.45f, 0.58f);   // N: Prank Coral-Pink
        Color4 ribCol(0.98f, 0.94f, 0.88f);
        if (rarity == 1) { boxCol = Color4(0.24f, 0.84f, 0.98f); ribCol = Color4(1.00f, 0.86f, 0.30f); } // R
        if (rarity == 2) { boxCol = Color4(0.72f, 0.30f, 0.98f); ribCol = Color4(1.00f, 0.84f, 0.24f); } // SR
        if (rarity >= 3) { boxCol = Color4(1.00f, 0.82f, 0.16f); ribCol = Color4(0.32f, 0.96f, 1.00f); } // SSR

        Renderer3D::setMaterial(0.16f, 0.16f, 0.18f, 48.0f);
        if (rarity >= 2) Renderer3D::setEmissive(boxCol, rarity >= 3 ? 0.52f : 0.26f);
        Renderer3D::drawBox(5.6f, 4.6f, 5.6f, boxCol);

        // Lid lifts slightly right before bursting
        float lidLift = (fuseRem < 0.85f) ? (1.0f - fuseRem / 0.85f) * 1.4f : 0.0f;
        glPushMatrix();
        glTranslatef(0.0f, 2.55f + lidLift, 0.0f);
        glRotatef(lidLift * 14.0f, 1.0f, 0.0f, 0.3f);
        Renderer3D::drawBox(6.2f, 1.15f, 6.2f, boxCol);

        // Silk Cross-Ribbon + Giant Bow
        Renderer3D::setEmissive(ribCol, 0.42f);
        Renderer3D::drawBox(6.35f, 1.25f, 1.15f, ribCol);
        Renderer3D::drawBox(1.15f, 1.25f, 6.35f, ribCol);

        // Pair of tall cute Bunny Ears rising out of the ribbon bow!
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(0.0f, 2.25f, (float)s * 1.15f);
            glRotatef((float)s * (14.0f + std::sin(animTime * 6.0f) * 5.0f), 1.0f, 0.0f, 0.0f);
            Renderer3D::drawBox(0.75f, 3.6f, 0.92f, Color4(0.98f, 0.97f, 1.0f));
            glTranslatef(0.24f, 0.0f, 0.0f);
            Renderer3D::drawBox(0.40f, 2.7f, 0.52f, Color4(1.0f, 0.52f, 0.72f));
            glPopMatrix();
        }
        glPopMatrix();

        // Cross ribbon around crate body
        Renderer3D::drawBox(5.75f, 4.65f, 1.05f, ribCol);
        Renderer3D::drawBox(1.05f, 4.65f, 5.75f, ribCol);

        if (rarity >= 3) {
            Renderer3D::setEmissive(Color4(0.42f, 0.96f, 1.0f), 0.95f);
            glPushMatrix();
            glTranslatef(0.0f, 4.8f, 0.0f);
            glRotatef(animTime * 160.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::drawOctahedron(1.25f, Color4(0.42f, 0.96f, 1.0f, 0.92f));
            glPopMatrix();
        }
        Renderer3D::clearEmissive();
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    static void drawBunnyGachaAccessory(float animTime, int rarity, bool isMiner) {
        Color4 rCol(0.98f, 0.54f, 0.74f); // N: Pink
        if (rarity == 1) rCol = Color4(0.32f, 0.94f, 1.00f); // R: Cyan
        if (rarity == 2) rCol = Color4(0.84f, 0.42f, 1.00f); // SR: Violet
        if (rarity >= 3) rCol = Color4(1.00f, 0.86f, 0.22f); // SSR: Gold

        // Soft Gacha Rarity Ring on turf
        glPushMatrix();
        glTranslatef(0.0f, 0.16f, 0.0f);
        Renderer3D::setEmissive(rCol, rarity >= 2 ? 0.80f : 0.45f);
        Renderer3D::drawTorus(3.9f, rarity >= 3 ? 0.19f : 0.12f, 8, 22, Color4(rCol.r, rCol.g, rCol.b, 0.82f));
        Renderer3D::clearEmissive();
        glPopMatrix();

        // Twin Tall Bunny Ears on Head/Helmet
        float headY = isMiner ? 9.6f : 11.4f;
        for (int s = -1; s <= 1; s += 2) {
            glPushMatrix();
            glTranslatef(-0.2f, headY, (float)s * 0.95f);
            glRotatef((float)s * (11.0f + std::sin(animTime * 5.2f + (float)s) * 4.5f), 1.0f, 0.0f, 0.0f);
            glRotatef(-8.0f, 0.0f, 0.0f, 1.0f);
            Renderer3D::drawBox(0.55f, 3.2f, 0.72f, Color4(0.98f, 0.97f, 1.00f));
            glTranslatef(0.18f, 0.0f, 0.0f);
            Renderer3D::drawBox(0.28f, 2.3f, 0.42f, rCol);
            glPopMatrix();
        }
        // Cute Spinning Star on SR / SSR Bunny Units
        if (rarity >= 2) {
            glPushMatrix();
            glTranslatef(0.0f, headY + 4.1f, 0.0f);
            glRotatef(animTime * 120.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::setEmissive(rCol, 0.90f);
            Renderer3D::drawOctahedron(0.85f, rCol);
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
        // Fluffy Bunny Pom-Pom Tail at Lower Back
        glPushMatrix();
        glTranslatef(-2.1f, 4.4f, 0.0f);
        Renderer3D::drawSphere(0.72f, 8, 8, Color4(0.98f, 0.97f, 1.00f));
        if (isMiner) {
            // Orange glowing carrot crystal badge on miner backpack
            glTranslatef(-0.55f, 1.6f, 0.0f);
            Renderer3D::setEmissive(Color4(1.0f, 0.52f, 0.10f), 0.70f);
            Renderer3D::drawCylinder(0.42f, 0.08f, 1.5f, 8, Color4(1.0f, 0.50f, 0.08f));
            Renderer3D::clearEmissive();
        }
        glPopMatrix();
    }

    static constexpr float kChronoActStarts[4] = { 0.0f, 9.2f, 18.6f, 28.0f };
    static constexpr float kChronoActDurs[4]   = { 9.2f, 9.4f,  9.4f, 10.0f };
    static int rollChronoGachaIdleAct(int prevAct, float timeSeed) {
        static uint32_t s_rng = 0x5A17C39Du;
        LARGE_INTEGER qpc{};
        QueryPerformanceCounter(&qpc);
        s_rng ^= static_cast<uint32_t>(qpc.QuadPart) ^ static_cast<uint32_t>(GetTickCount64()) ^ static_cast<uint32_t>(timeSeed * 1337.0f);
        s_rng = s_rng * 1664525u + 1013904223u;
        int cand = static_cast<int>((s_rng >> 16) % 4u);
        if (prevAct >= 0 && cand == prevAct) {
            cand = (cand + 1 + static_cast<int>((s_rng >> 24) % 3u)) % 4;
        }
        return cand;
    }

    static void drawCarrot3D(float biteTrim = 0.0f) {
        // Note: Renderer3D::drawTaperedLimb centers geometry at y in [-h/2 .. +h/2] along +Y.
        // Disable backface culling for procedurally wound cylinders/spheres so no shell surface vanishes!
        glPushAttrib(GL_ENABLE_BIT);
        glDisable(GL_CULL_FACE);
        Renderer3D::setMaterial(0.18f, 0.14f, 0.06f, 24.0f);
        const Color4 orangeMain(0.99f, 0.48f, 0.06f, 1.0f);
        const Color4 orangeTip(0.98f, 0.42f, 0.05f, 1.0f);
        const Color4 orangeCore(1.00f, 0.74f, 0.26f, 1.0f);
        const Color4 orangeRing(0.84f, 0.30f, 0.03f, 1.0f);
        const Color4 leafGreen(0.18f, 0.80f, 0.24f, 1.0f);
        const Color4 leafDark(0.12f, 0.62f, 0.18f, 1.0f);

        // Monotonic bite progress: 0.0 = whole pointed carrot; 0.29/0.58/0.86 = progressively shorter bitten stub
        float eaten = std::clamp(biteTrim, 0.0f, 0.90f);
        float topY  = (eaten < 0.08f) ? 0.98f : std::clamp(1.48f - eaten * 1.18f, 0.48f, 1.38f);
        float topR  = std::clamp(0.24f - (topY / 1.48f) * 0.205f, 0.045f, 0.22f);

        glPushMatrix();
        // Shift -0.44 along +Z so Nene's curled right fist grips the steady lower barrel (y = 0.44),
        // with leafy crown protruding cleanly below pinky (-Z) and bitten/pointed end toward mouth (+Z)!
        glTranslatef(0.0f, 0.0f, -0.44f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // Local +Y -> World +Z (palm -> mouth)

        // Rounded shoulder cap at grip base (y = 0.00)
        Renderer3D::drawSphere(0.24f, 10, 10, orangeMain);

        // Main tapered carrot root spanning y = 0.00 .. topY
        glPushMatrix();
        glTranslatef(0.0f, topY * 0.5f, 0.0f);
        Renderer3D::drawTaperedLimb(0.24f, (eaten < 0.08f) ? 0.115f : topR, topY, 12, orangeMain);
        glPopMatrix();

        if (eaten < 0.08f) {
            // Whole pointed nose cone spanning y = 0.96 .. 1.48 + tip cap
            glPushMatrix();
            glTranslatef(0.0f, 1.22f, 0.0f);
            Renderer3D::drawTaperedLimb(0.118f, 0.032f, 0.52f, 12, orangeTip);
            glTranslatef(0.0f, 0.26f, 0.0f);
            Renderer3D::drawSphere(0.034f, 8, 8, orangeTip);
            glPopMatrix();
        } else {
            // Crisp tooth-bitten cross-section at y = topY showing bright crunchy carrot pith core!
            glPushMatrix();
            glTranslatef(0.0f, topY, 0.0f);
            Renderer3D::drawCylinder(topR * 0.98f, topR * 0.94f, 0.032f, 12, orangeTip);
            glTranslatef(0.0f, 0.012f, 0.0f);
            Renderer3D::drawCylinder(topR * 0.54f, topR * 0.50f, 0.024f, 10, orangeCore);
            glPopMatrix();
        }

        // Flush organic horizontal ring bands (only drawn where carrot remains intact)
        for (const auto& seg : std::array<std::pair<float, float>, 3>{{ {0.30f, 0.202f}, {0.58f, 0.165f}, {0.84f, 0.132f} }}) {
            if (seg.first > topY - 0.05f) continue;
            glPushMatrix();
            glTranslatef(0.0f, seg.first, 0.0f);
            Renderer3D::drawTorus(seg.second, 0.017f, 6, 14, orangeRing);
            glPopMatrix();
        }

        // Attached green leafy crown extending out -Y (-Z side below hand grip)
        glPushMatrix();
        glTranslatef(0.0f, -0.09f, 0.0f);
        Renderer3D::drawSphere(0.11f, 8, 8, leafDark);
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        for (int k = 0; k < 4; ++k) {
            glPushMatrix();
            glRotatef((float)k * 90.0f + 22.0f, 0.0f, 1.0f, 0.0f);
            glRotatef(22.0f, 1.0f, 0.0f, 0.0f);
            glTranslatef(0.0f, 0.26f, 0.0f);
            Renderer3D::drawTaperedLimb(0.058f, 0.014f, 0.52f, 7, (k % 2 == 0) ? leafGreen : leafDark);
            glTranslatef(0.0f, 0.26f, 0.0f);
            Renderer3D::drawSphere(0.019f, 6, 6, leafGreen);
            glPopMatrix();
        }
        glPopMatrix();

        glPopMatrix();
        Renderer3D::resetMaterial();
        glPopAttrib();
    }

    static void drawChronoTravelerGeneral(
        float animTime,
        float attackSwing = 0.0f,
        bool isMoving = true,
        bool isShowcase = false,
        float introRem = 0.0f,
        float introDur = 3.6f,
        int skillSlot = -1,
        float skillProg = 0.0f,
        bool isCardFlight = false,
        float idleWaitSec = 180.0f,
        float walkPhase = -1.0f,
        float walkBlend = -1.0f) {
        if (isCardFlight) {
            drawFlyingChronoCard(animTime);
            return;
        }
        auto& reg = GlbCharacterRegistry::instance();
        const VrmTexturedModel* VM = reg.getVrmSampleE();

        glPushMatrix();

        float slash = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 74.0f : 0.0f;

        BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, 6.2f, 0.0f);
        AnimePoseAngles ap = toAnimePose(bp);
        float effWalkBlend = (walkBlend >= 0.0f) ? std::clamp(walkBlend, 0.0f, 1.0f) : (isMoving ? 1.0f : 0.0f);
        float effWalkPhase = (walkPhase >= 0.0f) ? walkPhase : (animTime * 6.2f);
        float walkPelvisRoll = 0.0f;
        float hoverY = 0.0f;
        float posX = 0.0f;
        float charScale = 1.0f;
        float extraSpinYaw = 0.0f;
        float rootFallDeg = 0.0f;
        float rootFallForwardX = 0.0f;
        float carrotShowAmt = 0.0f;
        float carrotBiteTrim = 0.0f;
        float rightHandGrip = 0.0f;
        float miniRiftAmt = 0.0f;
        bool  miniRiftClosing = false;
        float carrotPullOffset = 0.0f; // 0 = seated in fist; negative/forward pulls out of pocket rift!
        float juggleShowAmt = 0.0f;
        float juggleCycTime = 0.0f;
        float cardThrowHandBlend = 0.0f; // > 0 during basic attack windup to show fan of throwing cards in right hand
        float cardThrowSnapFlash = 0.0f;

        float expr[(int)VrmExpr::Count] = {};
        // Natural automatic periodic eye blink every ~3.4s
        float blinkCycle = std::fmod(std::max(0.0f, animTime), 3.4f);
        float autoBlink = (blinkCycle < 0.16f) ? std::sin((blinkCycle / 0.16f) * 3.14159265f) : 0.0f;
        expr[(int)VrmExpr::Blink] = autoBlink;

        // Logical Space-Time Portal Gates (Entrance & Exit only exist while actively open/opening/closing)
        float entPortalX = -4.2f;
        float extPortalX =  3.2f;
        float entOpen = 0.0f;
        bool  entClosing = false;
        float extOpen = 0.0f;
        bool  extClosing = false;

        auto drawSpatialRiftGate = [&](float px, float py, float pz, float baseR, float openAmt, bool isClosing, float rotDegY, float tSec, bool drawGroundPool) {
            if (openAmt <= 0.015f) return;
            float rEase = isClosing ? (openAmt * openAmt) : std::pow(std::clamp(openAmt, 0.0f, 1.0f), 0.72f);
            float spinBoost = isClosing ? 3.2f : (1.0f + (1.0f - openAmt) * 1.4f);
            float flareW = isClosing
                ? std::max(0.0f, 1.0f - std::abs(openAmt - 0.18f) / 0.18f)
                : std::max(0.0f, 1.0f - std::abs(openAmt - 0.22f) / 0.22f);

            glPushMatrix();
            glTranslatef(px, py, pz);
            glDepthMask(GL_FALSE);

            // Ground chronal light projection so the portal anchors logically into the ground plane
            if (drawGroundPool) {
                glPushMatrix();
                glTranslatef(0.0f, -py + 0.16f, 0.0f);
                glDisable(GL_LIGHTING);
                glColor4f(0.28f, 0.88f, 1.00f, 0.28f * rEase);
                glBegin(GL_TRIANGLE_FAN);
                glVertex3f(0.0f, 0.0f, 0.0f);
                for (int i = 0; i <= 20; ++i) {
                    float a = (float)i / 20.0f * 6.2831853f;
                    glVertex3f(std::cos(a) * 3.6f * rEase, 0.0f, std::sin(a) * 6.4f * rEase);
                }
                glEnd();
                glEnable(GL_LIGHTING);
                glPopMatrix();
            }

            glRotatef(rotDegY, 0.0f, 1.0f, 0.0f);
            // Rotate local XZ ring to stand upright facing +X (X_local -> World Y height, Z_local -> World Z width)
            glRotatef(90.0f, 0.0f, 0.0f, 1.0f);

            float mainR = 8.4f * baseR;
            float ringH = std::max(0.02f, rEase) * 1.16f;
            float ringW = std::max(0.02f, rEase) * 0.64f;

            // 1) Deep Space-Time Event Horizon Core Disc
            glPushMatrix();
            glScalef(ringH, 1.0f, ringW);
            glDisable(GL_LIGHTING);
            glColor4f(0.04f, 0.02f, 0.13f, 0.88f * std::min(1.0f, openAmt * 1.35f));
            glBegin(GL_TRIANGLE_FAN);
            glVertex3f(0.0f, 0.0f, 0.0f);
            for (int i = 0; i <= 24; ++i) {
                float a = (float)i / 24.0f * 6.2831853f;
                glVertex3f(std::cos(a) * mainR * 0.88f, 0.0f, std::sin(a) * mainR * 0.88f);
            }
            glEnd();

            // Inner Cyan Swirling Vortex Ring
            glPushMatrix();
            glRotatef(-tSec * 120.0f * spinBoost, 0.0f, 1.0f, 0.0f);
            Renderer3D::setEmissive(Color4(0.28f, 0.94f, 1.00f), 0.95f);
            Renderer3D::drawTorus(mainR * 0.78f, 0.20f * baseR, 8, 24, Color4(0.32f, 0.92f, 1.00f, 0.85f * openAmt));
            glPopMatrix();

            // Outer Golden Chronal Clockwork Ring + 12 Hour Tick Runes
            glPushMatrix();
            glRotatef(tSec * 72.0f * spinBoost, 0.0f, 1.0f, 0.0f);
            Renderer3D::setEmissive(Color4(1.00f, 0.80f, 0.24f), 0.88f);
            Renderer3D::drawTorus(mainR * 0.96f, 0.26f * baseR, 8, 24, Color4(1.00f, 0.84f, 0.28f, 0.94f * openAmt));
            for (int k = 0; k < 12; ++k) {
                float ka = (float)k * 0.5235988f;
                glPushMatrix();
                glRotatef(ka * 57.29578f, 0.0f, 1.0f, 0.0f);
                glTranslatef(mainR * 0.87f, 0.0f, 0.0f);
                glScalef(0.85f * baseR, 0.14f * baseR, 0.22f * baseR);
                Color4 tk = (k % 3 == 0) ? Color4(0.45f, 0.96f, 1.00f, 0.95f * openAmt)
                                         : Color4(1.00f, 0.84f, 0.28f, 0.88f * openAmt);
                Renderer3D::drawBox(1.0f, 1.0f, 1.0f, tk);
                glPopMatrix();
            }
            glPopMatrix();

            // Rotating Translucent Clock Hands inside the Chronal Portal
            for (int hand = 0; hand < 2; ++hand) {
                glPushMatrix();
                float hAng = tSec * (hand == 0 ? 55.0f : 210.0f) * spinBoost;
                glRotatef(hAng, 0.0f, 1.0f, 0.0f);
                glTranslatef(mainR * (hand == 0 ? 0.30f : 0.42f), 0.0f, 0.0f);
                glScalef(mainR * (hand == 0 ? 0.55f : 0.78f), 0.08f * baseR, (hand == 0 ? 0.22f : 0.14f) * baseR);
                Renderer3D::drawBox(1.0f, 1.0f, 1.0f, Color4(0.58f, 0.96f, 1.00f, 0.42f * openAmt));
                glPopMatrix();
            }
            glPopMatrix();

            // 2) Ignition / Implosion Starburst Cross-Flare during Open/Close transitions
            if (flareW > 0.02f) {
                Renderer3D::setEmissive(Color4(0.75f, 0.98f, 1.00f), 1.0f);
                for (int r = 0; r < 2; ++r) {
                    glPushMatrix();
                    glRotatef((float)r * 90.0f + (isClosing ? tSec * 240.0f : 0.0f), 0.0f, 1.0f, 0.0f);
                    glScalef(10.5f * baseR * flareW, 0.18f * baseR, 0.45f * baseR * flareW);
                    Renderer3D::drawOctahedron(1.0f, Color4(0.85f, 0.98f, 1.00f, 0.92f * flareW));
                    glPopMatrix();
                }
            }

            Renderer3D::clearEmissive();
            Renderer3D::resetMaterial();
            glEnable(GL_LIGHTING);
            glDepthMask(GL_TRUE);
            glPopMatrix();
        };

        auto smoothBell = [](float x, float a, float b) -> float {
            if (x <= a || x >= b) return 0.0f;
            float u = (x - a) / (b - a);
            float s = std::sin(u * 3.14159265f);
            return s * s * (3.0f - 2.0f * s);
        };
        auto smoothStep01 = [](float x, float a, float b) -> float {
            if (x <= a) return 0.0f;
            if (x >= b) return 1.0f;
            float u = (x - a) / (b - a);
            return u * u * (3.0f - 2.0f * u);
        };

        if (introRem > 0.0f && introDur > 0.1f) {
            // AAA Movie-Logic Spawn Intro:
            //   1) Portal tears open FIRST (0.00..0.18) while character is still behind the rift
            //   2) Emerges cleanly THROUGH the open threshold plane x = entPortalX (-4.2 -> 0.0) (0.15..0.36)
            //   3) Portal snaps shut AFTER clearance (0.35..0.47, isClosing = true)
            //   4) Clumsy forward trip -> flat faceplant -> dizzy shake -> hops cheerily back up!
            float p = std::clamp(1.0f - introRem / introDur, 0.0f, 1.0f);
            entPortalX = -4.2f;
            if (p < 0.47f) {
                if (p < 0.17f) {
                    entOpen = smoothStep01(p, 0.00f, 0.17f);
                    entClosing = false;
                } else if (p < 0.35f) {
                    entOpen = 1.0f;
                    entClosing = false;
                } else {
                    entOpen = 1.0f - smoothStep01(p, 0.35f, 0.47f);
                    entClosing = true;
                }
            }
            // Only visible once the portal opens wide enough to step through the plane
            charScale = smoothStep01(p, 0.14f, 0.22f);
            float stepOutT = smoothStep01(p, 0.15f, 0.36f);
            posX = entPortalX * (1.0f - stepOutT);

            BipedalPose wk = computeBipedalPose(p * 14.0f, 0.0f, true, 1.0f, 0.0f);
            float walkEnv = smoothBell(p, 0.14f, 0.35f);

            // Clumsy trip (0.29..0.46), flat faceplant sprawl (0.37..0.73), hop back up (0.76..0.98)
            float tripEnv   = smoothBell(p, 0.28f, 0.46f);
            float flatEnv   = smoothStep01(p, 0.36f, 0.46f) * (1.0f - smoothStep01(p, 0.72f, 0.88f));
            float pushUpEnv = smoothBell(p, 0.63f, 0.81f);
            float getUpHop  = smoothBell(p, 0.82f, 0.98f);

            rootFallDeg      = flatEnv * (83.0f - pushUpEnv * 22.0f) + tripEnv * 24.0f;
            rootFallForwardX = flatEnv * 4.5f;
            hoverY           = getUpHop * 2.1f + flatEnv * 0.45f;
            ap.hipBob        = walkEnv * wk.hipBob;
            ap.torsoLean     = walkEnv * 10.0f + tripEnv * 18.0f;
            ap.torsoTwist    = tripEnv * 22.0f * std::sin(p * 34.0f) + flatEnv * 10.0f * std::sin(p * 42.0f);

            ap.hipL  = walkEnv * wk.hipL * 1.15f + tripEnv * 22.0f - flatEnv * 10.0f + getUpHop * 12.0f;
            ap.kneeL = walkEnv * wk.kneeL * 1.15f - flatEnv * (34.0f + 16.0f * std::sin(p * 38.0f)) - getUpHop * 26.0f;
            ap.hipR  = walkEnv * wk.hipR * 1.15f - tripEnv * 26.0f + flatEnv * 8.0f  - getUpHop * 10.0f;
            ap.kneeR = walkEnv * wk.kneeR * 1.15f - flatEnv * (28.0f - 16.0f * std::sin(p * 38.0f)) - getUpHop * 26.0f;

            ap.shPitchL = walkEnv * wk.shPitchL * 1.3f + tripEnv * 92.0f + flatEnv * (74.0f - pushUpEnv * 20.0f) + getUpHop * 42.0f;
            ap.shRollL  = -5.0f - tripEnv * 36.0f - flatEnv * 18.0f - getUpHop * 20.0f;
            ap.elbL     = 24.0f + flatEnv * (36.0f - pushUpEnv * 24.0f) + getUpHop * 28.0f;

            ap.shPitchR = walkEnv * wk.shPitchR * 1.3f + tripEnv * 88.0f + flatEnv * (74.0f - pushUpEnv * 20.0f) + getUpHop * 44.0f;
            ap.shRollR  =  5.0f + tripEnv * 36.0f + flatEnv * 18.0f + getUpHop * 20.0f;
            ap.elbR     = 24.0f + flatEnv * (36.0f - pushUpEnv * 24.0f) + getUpHop * 28.0f;

            ap.headPitch = flatEnv * 38.0f - tripEnv * 10.0f + getUpHop * 8.0f;
            ap.headRoll  = flatEnv * 22.0f * std::sin(p * 40.0f) + getUpHop * 12.0f;
            ap.headYaw   = flatEnv * 18.0f * std::cos(p * 32.0f);

            float shockW   = smoothBell(p, 0.28f, 0.50f);
            float grimaceW = smoothStep01(p, 0.37f, 0.48f) * (1.0f - smoothStep01(p, 0.72f, 0.85f));
            float recoverW = smoothStep01(p, 0.76f, 0.90f);
            expr[(int)VrmExpr::Surprised] = shockW;
            expr[(int)VrmExpr::Sad]       = grimaceW * 0.90f;
            expr[(int)VrmExpr::Blink]     = std::max(autoBlink, grimaceW * 0.78f);
            expr[(int)VrmExpr::Aa]        = std::min(1.0f, shockW * 0.92f + grimaceW * 0.45f);
            expr[(int)VrmExpr::Relaxed]   = recoverW * 0.72f;
            expr[(int)VrmExpr::Happy]     = smoothBell(p, 0.15f, 0.30f) * 0.80f + recoverW * 0.55f;
        } else if (skillSlot >= 0 && skillProg > 0.001f && skillProg < 0.999f) {
            // Dedicated Action Animations for Skill [1], [2], [3] + Fierce Spell Expressions
            float env = std::sin(skillProg * 3.14159265f);
            expr[(int)VrmExpr::Angry] = 0.88f * env;
            expr[(int)VrmExpr::Aa]    = 0.78f * smoothBell(skillProg, 0.08f, 0.75f);
            if (skillSlot == 0) {
                float wind = smoothBell(skillProg, 0.0f, 0.35f);
                float clap = smoothStep01(skillProg, 0.25f, 0.48f) * (1.0f - smoothStep01(skillProg, 0.72f, 1.0f));
                hoverY       = 1.8f * env;
                ap.torsoLean = -10.0f * wind + 16.0f * clap;
                ap.hipL      = 12.0f * env;  ap.kneeL = -22.0f * env;
                ap.hipR      = -10.0f * env; ap.kneeR = -18.0f * env;
                ap.shPitchL  = 18.0f * wind + 86.0f * clap;
                ap.shPitchR  = 18.0f * wind + 86.0f * clap;
                ap.shRollL   = -4.5f - 46.0f * wind + 20.0f * clap;
                ap.shRollR   =  4.5f + 46.0f * wind - 20.0f * clap;
                ap.elbL      = 24.0f + 44.0f * clap;
                ap.elbR      = 24.0f + 44.0f * clap;
                ap.headPitch = 10.0f * wind - 10.0f * clap;
            } else if (skillSlot == 1) {
                hoverY       = 4.8f * env;
                ap.torsoLean = -14.0f * env;
                ap.hipL      = -12.0f * env; ap.kneeL = -36.0f * env;
                ap.hipR      =  10.0f * env; ap.kneeR = -28.0f * env;
                ap.shPitchL  = 108.0f * env;
                ap.shPitchR  = 108.0f * env;
                ap.shRollL   = -4.5f - 36.0f * env;
                ap.shRollR   =  4.5f + 36.0f * env;
                ap.elbL      = 16.0f;
                ap.elbR      = 16.0f;
                ap.headPitch = 18.0f * env;
                expr[(int)VrmExpr::Oh] = 0.65f * env;
                expr[(int)VrmExpr::Aa] = 0.20f * env;
            } else {
                extraSpinYaw = 360.0f * smoothStep01(skillProg, 0.06f, 0.88f);
                hoverY       = 5.4f * env;
                float swingT = smoothStep01(skillProg, 0.25f, 0.65f);
                ap.torsoLean = -10.0f * (1.0f - swingT) + 20.0f * swingT * env;
                ap.torsoTwist = -22.0f * (1.0f - swingT) + 28.0f * swingT * env;
                ap.hipL      = 14.0f * env;  ap.kneeL = -30.0f * env;
                ap.hipR      = -14.0f * env; ap.kneeR = -34.0f * env;
                ap.shPitchR  = 142.0f * (1.0f - swingT) - 22.0f * swingT;
                ap.shPitchL  = 45.0f * env;
                ap.shRollL   = -28.0f * env;
                ap.shRollR   =  32.0f * env;
                ap.elbL      = 24.0f;
                ap.elbR      = 18.0f;
            }
        } else if (!isMoving && effWalkBlend <= 0.02f && attackSwing <= 0.001f && idleWaitSec < 180.0f) {
            // 3 Minutes Calm Poised Standing ("3 phút đứng yên") — natural breathing & eye blinks
            float breath = std::sin(animTime * 2.1f);
            float microSway = std::sin(animTime * 0.85f);
            posX = 0.0f;
            hoverY = 0.0f;
            charScale = 1.0f;
            ap.hipBob     = breath * 0.09f;
            ap.torsoLean  = 1.2f + breath * 0.8f;
            ap.torsoTwist = microSway * 2.6f;
            ap.hipL       =  3.0f + microSway * 0.8f;
            ap.kneeL      = -5.5f - breath * 0.6f;
            ap.hipR       = -3.0f - microSway * 0.8f;
            ap.kneeR      = -5.0f + breath * 0.6f;
            ap.shPitchL   =  2.5f + breath * 1.1f;
            ap.shRollL    = -4.5f;
            ap.elbL       = 15.0f + breath * 1.2f;
            ap.shPitchR   =  2.5f - breath * 1.1f;
            ap.shRollR    =  4.5f;
            ap.elbR       = 15.0f - breath * 1.2f;
            ap.headYaw    = -microSway * 2.2f + std::sin(animTime * 0.45f) * 3.5f;
            ap.headPitch  = -breath * 0.8f;
            ap.headRoll   = microSway * 1.6f;
            expr[(int)VrmExpr::Relaxed] = 0.28f;
        } else if (!isMoving && effWalkBlend <= 0.02f && attackSwing <= 0.001f && animTime > 0.02f) {
            // After 3 Minutes: 4-Act AAA Jester Waiting Showcase (38.0s seamless loop centered at posX=0, ZERO teleport!)
            //   Act 0 ( 0.0 -  9.2s): Mini Pocket Rift Summons Carrot -> Crunchy Nibble -> Bunny-Ear Jester Hops
            //   Act 1 ( 9.2 - 18.6s): AAA Jester Idle #1 — Chrono-Orb Circus Juggling (3 parabolic orbs)
            //   Act 2 (18.6 - 28.0s): AAA Jester Idle #2 — One-Leg Tightrope Wobble + 360° Spin & Theatrical Jester Court Bow
            //   Act 3 (28.0 - 38.0s): AAA Jester Idle #3 — Peek-a-Boo Time-Portal Magic Act (open -> jump in -> close -> open return -> close!)
            float waitElapsed = std::max(0.0f, idleWaitSec - 180.0f);
            float clockBase = (isShowcase && waitElapsed <= 0.0001f) ? animTime : waitElapsed;
            float cyc = std::fmod(clockBase, 38.0f);
            float breath = std::sin(animTime * 2.5f);
            float sway   = std::sin(animTime * 1.5f);

            // Base calm standing posture blended cleanly across all 4 acts
            float shPitchL_base = 8.0f + breath * 1.8f;
            float shRollL_base  = -5.0f;
            float elbL_base     = 18.0f;
            float shPitchR_base = 8.0f - breath * 1.8f;
            float shRollR_base  = 5.0f;
            float elbR_base     = 18.0f;

            posX = 0.0f;
            charScale = 1.0f;
            BipedalPose walkPose = computeBipedalPose(animTime, 0.0f, true, 6.0f, 0.0f);

            // ---- Act 0 (0.0..9.2s): Logical Pocket-Rift Carrot Pull -> 3 Clear Crunchy Bites -> Toss Stub Back -> Bunny Hops ----
            // Stage A (0.05..0.52): Open pocket rift beside extended right hand
            // Stage B (0.52..1.25): Reach into open rift -> pull whole solid carrot out cleanly -> close rift (1.25..1.70)
            // Stage C (1.65..5.25): Three distinct Bite -> Chomp -> Pull-Down & Chew cycles (carrot shrinks irreversibly per bite!)
            // Stage D (5.25..6.25): Open return rift -> drop leftover leafy stub back through portal -> close rift -> hop!
            float phSummon = smoothBell(cyc, 0.05f, 1.55f);
            float phReturn = smoothBell(cyc, 5.20f, 6.20f);
            if (cyc >= 0.08f && cyc <= 1.70f) {
                if (cyc < 0.52f)      { miniRiftAmt = smoothStep01(cyc, 0.08f, 0.52f); miniRiftClosing = false; }
                else if (cyc < 1.25f) { miniRiftAmt = 1.0f; miniRiftClosing = false; }
                else                  { miniRiftAmt = 1.0f - smoothStep01(cyc, 1.25f, 1.70f); miniRiftClosing = true; }
            } else if (cyc >= 5.20f && cyc <= 6.25f) {
                if (cyc < 5.55f)      { miniRiftAmt = smoothStep01(cyc, 5.20f, 5.55f); miniRiftClosing = false; }
                else if (cyc < 5.90f) { miniRiftAmt = 1.0f; miniRiftClosing = false; }
                else                  { miniRiftAmt = 1.0f - smoothStep01(cyc, 5.90f, 6.25f); miniRiftClosing = true; }
            }

            float pullIn  = smoothStep01(cyc, 0.55f, 1.15f);
            float pushOut = smoothStep01(cyc, 5.50f, 5.88f);
            carrotShowAmt = smoothStep01(cyc, 0.52f, 0.72f) * (1.0f - smoothStep01(cyc, 5.75f, 5.92f));
            carrotPullOffset = (1.0f - pullIn) * 1.45f + pushOut * 1.50f;
            float phCarrot = smoothBell(cyc, 1.30f, 5.45f);
            rightHandGrip  = std::clamp(carrotShowAmt * 1.15f + phSummon * 0.55f, 0.0f, 1.0f);

            // Compute 3 clear, distinct Bite Cycles in [1.65 .. 5.25s] (1.20s per bite)
            float bringToMouth = 0.0f;
            float chompImpulse = 0.0f;
            float chewWave     = 0.0f;
            float openMouthChomp = 0.0f;
            carrotBiteTrim = 0.0f;
            for (int b = 0; b < 3; ++b) {
                float t0 = 1.65f + (float)b * 1.20f;
                float t1 = t0 + 1.20f;
                if (cyc >= t0) {
                    float u = std::clamp((cyc - t0) / 1.20f, 0.0f, 1.0f);
                    // Irreversible bite progression ONLY when chomp lands (u in 0.30..0.46)
                    carrotBiteTrim += 0.29f * smoothStep01(u, 0.30f, 0.46f);
                }
                if (cyc >= t0 && cyc < t1) {
                    float u = (cyc - t0) / 1.20f;
                    // Lift carrot tip into mouth (0.00..0.48), then lower hand away (0.48..0.72) to reveal shorter bitten carrot!
                    bringToMouth   = smoothStep01(u, 0.02f, 0.28f) * (1.0f - smoothStep01(u, 0.48f, 0.74f));
                    openMouthChomp = smoothStep01(u, 0.14f, 0.30f) * (1.0f - smoothStep01(u, 0.34f, 0.46f));
                    chompImpulse   = smoothBell(u, 0.28f, 0.48f);
                    float chewEnv  = smoothStep01(u, 0.46f, 0.56f) * (1.0f - smoothStep01(u, 0.90f, 1.00f));
                    chewWave       = std::sin((u - 0.46f) * 26.0f) * chewEnv;
                }
            }
            float admireCarrot = smoothBell(cyc, 1.15f, 1.80f) + smoothBell(cyc, 5.15f, 5.70f);
            float biteBob = std::max(0.0f, chewWave);

            float phHopEnv = smoothBell(cyc, 6.20f, 8.95f);
            float hopPhase = (cyc >= 6.20f && cyc <= 8.95f) ? ((cyc - 6.20f) / 2.75f) : 0.0f;
            float hopArc   = std::pow(std::max(0.0f, std::sin(hopPhase * 6.2831853f)), 2.0f) * phHopEnv;

            // ---- Act 1 (9.2..18.6s): Authentic Circus Clown 3-Ball Cascade Juggling ----
            // Real 3-ball cascade math: L & R hands 180 deg out of phase execute outward-catch -> down-cushion -> inward-up scoop!
            float phJuggle      = smoothBell(cyc, 9.20f, 18.60f);
            float phJuggleReady = smoothBell(cyc, 9.20f, 9.85f);
            juggleShowAmt       = smoothStep01(cyc, 9.22f, 9.55f) * (1.0f - smoothStep01(cyc, 17.85f, 18.30f));
            juggleCycTime       = std::max(0.0f, cyc - 9.65f);
            float jBeat         = juggleCycTime * 2.05f; // ~2.05 throws/sec (classic crisp circus cascade rhythm)
            float jPlayEnv      = smoothStep01(cyc, 9.60f, 9.95f) * (1.0f - smoothStep01(cyc, 17.45f, 17.80f));
            float jBounce       = std::abs(std::sin(jBeat * 3.14159265f)) * jPlayEnv;
            float phClap        = smoothBell(cyc, 17.75f, 18.55f);

            // Hand scoop trajectory helper over p in [0, 1):
            //   p = 0.00: throw release (inward & high)
            //   p = 0.00..0.45: empty recovery sweeping outward
            //   p = 0.45: ball catch (outward & mid-high)
            //   p = 0.45..0.72: dwell cushion downward absorbing fall
            //   p = 0.72..1.00: inward-upward scoop launch to release!
            auto evalHandScoop = [](float phase01, float& outPitch, float& outSpreadOut, float& outElbow) {
                float p = phase01 - std::floor(phase01);
                const float PI = 3.14159265f;
                // Smooth figure-8 / J-curve using harmonically locked scoop waves
                float liftWave = std::cos(p * 2.0f * PI);           // +1 at throw (0.0), drops to -1 around cushion (~0.5..0.6)
                float throwSnap = std::exp(-std::pow((p > 0.5f ? (1.0f - p) : p) / 0.14f, 2.0f));
                float outWave  = std::sin(p * 2.0f * PI);           // +outward on catch recovery (0.0..0.5), -inward on scoop throw (0.5..1.0)
                outPitch     = 38.0f + 22.0f * liftWave + 16.0f * throwSnap;
                outSpreadOut = 14.0f + 13.0f * outWave;
                outElbow     = 52.0f + 14.0f * liftWave + 8.0f * throwSnap;
            };
            float lPitchJ = 42.0f, lOutJ = 14.0f, lElbJ = 56.0f;
            float rPitchJ = 42.0f, rOutJ = 14.0f, rElbJ = 56.0f;
            evalHandScoop(std::fmod(jBeat, 2.0f) * 0.5f, lPitchJ, lOutJ, lElbJ);
            evalHandScoop(std::fmod(jBeat + 1.0f, 2.0f) * 0.5f, rPitchJ, rOutJ, rElbJ);
            float lHeadTrack = std::sin(jBeat * 3.14159265f) * jPlayEnv;

            // ---- Act 2 (18.6..28.0s): AAA Jester Idle #2 — Tightrope One-Foot Balance + 360 Spin & Court Bow ----
            float phBal    = smoothBell(cyc, 18.65f, 24.90f);
            float wobWave  = std::sin((cyc - 18.65f) * 3.8f) + 0.45f * std::sin((cyc - 18.65f) * 7.2f);
            float wobAlarm = smoothBell(cyc, 21.40f, 24.20f);
            float spinEnv  = smoothBell(cyc, 24.75f, 25.95f);
            if (cyc >= 24.80f && cyc <= 25.90f) {
                extraSpinYaw = 360.0f * smoothStep01(cyc, 24.80f, 25.90f);
            }
            float phBow    = smoothBell(cyc, 25.75f, 28.05f);

            // ---- Act 3 (28.0..38.0s): AAA Jester Idle #3 — Peek-a-Boo Time-Portal Magic Act ----
            float phLook     = smoothBell(cyc, 28.00f, 29.25f);
            float phCastOut  = smoothBell(cyc, 28.20f, 29.10f);
            float phWalkJump = smoothBell(cyc, 29.15f, 31.15f);
            float phWalkRet  = smoothBell(cyc, 33.40f, 35.65f);
            float phSnapClos = smoothBell(cyc, 35.60f, 36.45f);
            float phCheeky   = smoothBell(cyc, 36.35f, 37.90f);

            entPortalX = -3.2f;
            extPortalX =  3.2f;
            // Exit Portal (#1 at +3.2f): opens (28.2..29.1) -> stays open (29.1..31.2) -> closes after entry (31.2..32.1)
            if (cyc >= 28.20f && cyc <= 32.10f) {
                if (cyc < 29.10f)      { extOpen = smoothStep01(cyc, 28.20f, 29.10f); extClosing = false; }
                else if (cyc < 31.20f) { extOpen = 1.0f; extClosing = false; }
                else                   { extOpen = 1.0f - smoothStep01(cyc, 31.20f, 32.10f); extClosing = true; }
            }
            // Entry Portal (#2 at -3.2f): opens BEFORE return (32.5..33.4) -> stays open (33.4..35.7) -> closes on finger snap (35.7..36.6)
            if (cyc >= 32.50f && cyc <= 36.65f) {
                if (cyc < 33.45f)      { entOpen = smoothStep01(cyc, 32.50f, 33.45f); entClosing = false; }
                else if (cyc < 35.70f) { entOpen = 1.0f; entClosing = false; }
                else                   { entOpen = 1.0f - smoothStep01(cyc, 35.70f, 36.65f); entClosing = true; }
            }

            if (cyc >= 29.15f && cyc <= 35.70f) {
                float intoT = smoothStep01(cyc, 29.15f, 31.10f);
                float outT  = smoothStep01(cyc, 33.45f, 35.60f);
                if (cyc < 32.30f) {
                    posX = extPortalX * intoT;
                    charScale = 1.0f - smoothStep01(cyc, 30.45f, 31.12f);
                } else {
                    posX = entPortalX * (1.0f - outT);
                    charScale = smoothStep01(cyc, 33.42f, 34.15f);
                }
            }

            float wB = std::clamp(phWalkJump + phWalkRet, 0.0f, 1.0f);
            float iB = 1.0f - wB;

            ap.hipBob = wB * walkPose.hipBob + iB * (
                breath * 0.14f
                - phJuggle * (0.28f * jBounce)
                - phBow * 0.85f
                + phCarrot * 0.15f * std::abs(chewWave)
            );
            hoverY = hopArc * 1.55f + phBal * 0.35f + spinEnv * 0.90f
                   + phWalkJump * (0.85f * std::sin(smoothStep01(cyc, 29.15f, 31.10f) * 3.14159f));

            ap.torsoLean = wB * 8.5f + iB * (
                1.5f + breath * 1.1f
                + phJuggle * (-2.0f + 3.2f * jBounce)
                + phBal * (3.5f + wobWave * 4.5f)
                + phBow * 34.0f
                - hopArc * 4.5f
                + phCheeky * 5.0f
            );
            ap.torsoTwist = wB * (walkPose.torsoTwist * 1.15f) + iB * (
                sway * 4.0f
                - phCarrot * 8.0f
                + phJuggle * (5.5f * lHeadTrack)
                + phBal * (wobWave * 16.0f)
                + phBow * 12.0f
                + phLook * (18.0f * std::sin((cyc - 28.0f) * 4.2f))
            );

            ap.hipL  = wB * walkPose.hipL * 1.18f + iB * ( 4.0f + sway * 1.8f + hopArc * 10.0f + phJuggle * 6.0f - phBal * 6.0f + phBow * 18.0f + phCheeky * 5.0f);
            ap.kneeL = wB * walkPose.kneeL * 1.18f + iB * (-7.0f - breath * 1.0f - hopArc * 26.0f - phJuggle * (14.0f * jBounce) - phBal * 8.0f - phBow * 32.0f);
            ap.hipR  = wB * walkPose.hipR * 1.18f + iB * (-4.0f - sway * 1.8f + hopArc * 8.0f + phJuggle * 6.0f + phBal * 44.0f - phBow * 14.0f - phCheeky * 5.0f);
            ap.kneeR = wB * walkPose.kneeR * 1.18f + iB * (-6.0f + breath * 1.0f - hopArc * 28.0f - phJuggle * (14.0f * jBounce) - phBal * 86.0f - phBow * 12.0f);

            float jBlendL = phJuggle * (1.0f - phClap);
            ap.shPitchL = wB * (walkPose.shPitchL * 1.55f) + iB * (
                shPitchL_base * (1.0f - jBlendL) + jBlendL * (jPlayEnv * lPitchJ + (1.0f - jPlayEnv) * 40.0f)
                + phCarrot * 10.0f
                + phHopEnv * 46.0f
                + phClap * 52.0f
                + phBal * (30.0f + wobWave * 16.0f)
                - phBow * 32.0f
                + phSnapClos * 56.0f
                + phCheeky * 12.0f
            );
            ap.shRollL = shRollL_base * (1.0f - jBlendL) - jBlendL * (jPlayEnv * lOutJ + (1.0f - jPlayEnv) * 14.0f)
                - phCarrot * 18.0f
                + phHopEnv * 11.0f
                + phClap * 24.0f
                - phBal * (68.0f + wobWave * 14.0f)
                - phBow * 52.0f
                - phSnapClos * 26.0f
                - phCheeky * 28.0f;
            ap.elbL = wB * walkPose.elbL + iB * (
                elbL_base * (1.0f - jBlendL) + jBlendL * (jPlayEnv * lElbJ + (1.0f - jPlayEnv) * 60.0f)
                + phCarrot * 52.0f
                + phHopEnv * 64.0f
                + phClap * 35.0f
                + phBal * 14.0f
                + phBow * 18.0f
                + phCheeky * 62.0f
            );

            float rightArmPose = shPitchR_base * (1.0f - jBlendL) + jBlendL * (jPlayEnv * rPitchJ + (1.0f - jPlayEnv) * 40.0f)
                + (phSummon + phReturn) * 46.0f
                + phHopEnv * 46.0f
                + phClap * 52.0f
                + phBal * (30.0f - wobWave * 16.0f)
                + phBow * 56.0f
                + phCastOut * 66.0f
                + phCheeky * 12.0f;
            float carrotArmPitch = 26.0f + bringToMouth * 22.0f + admireCarrot * 6.0f;
            float carrotArmRoll  = -22.0f - bringToMouth * 34.0f;
            float carrotElb      = 82.0f + bringToMouth * 42.0f;
            ap.shPitchR = wB * (walkPose.shPitchR * 1.55f) + iB * (rightArmPose * (1.0f - phCarrot) + phCarrot * carrotArmPitch);
            ap.shRollR  = (shRollR_base * (1.0f - jBlendL) + jBlendL * (jPlayEnv * rOutJ + (1.0f - jPlayEnv) * 14.0f) - phHopEnv * 11.0f - phClap * 24.0f
                         + phBal * (68.0f + wobWave * 14.0f) - phBow * 38.0f + phCastOut * 16.0f + phCheeky * 28.0f - (phSummon + phReturn) * 18.0f) * (1.0f - phCarrot)
                         + phCarrot * carrotArmRoll;
            ap.elbR = wB * walkPose.elbR + iB * ((elbR_base * (1.0f - jBlendL) + jBlendL * (jPlayEnv * rElbJ + (1.0f - jPlayEnv) * 60.0f)
                         + (phSummon + phReturn) * 26.0f
                         + phHopEnv * 64.0f
                         + phClap * 35.0f
                         + phBal * 14.0f
                         + phBow * 92.0f
                         + phCheeky * 62.0f) * (1.0f - phCarrot) + phCarrot * carrotElb);

            ap.headYaw = -ap.torsoTwist * 0.42f - phCarrot * (8.0f + bringToMouth * 6.0f) + phJuggle * (-9.0f * lHeadTrack)
                       + phBal * (-14.0f * wobWave) + phBow * 12.0f + phLook * (24.0f * std::sin((cyc - 28.0f) * 4.2f));
            ap.headPitch = -wB * 3.0f - iB * (breath * 1.4f + phCarrot * (-4.0f - bringToMouth * 12.0f - chompImpulse * 7.0f + biteBob * 3.5f) - hopArc * 6.0f
                       - phJuggle * (18.0f + 5.0f * jBounce - phJuggleReady * 10.0f) - phBow * 18.0f + phCheeky * 4.0f);
            ap.headRoll = iB * (sway * 3.5f - phCarrot * (5.0f + chompImpulse * 5.0f) + phHopEnv * (11.0f * std::sin(animTime * 5.4f))
                       + phJuggle * (6.5f * lHeadTrack) + phBal * (18.0f * wobWave) + phBow * 14.0f - phCheeky * 12.0f);

            // Rich AAA Jester Facial Expressions across all 4 acts
            float bowWink = smoothBell(cyc, 26.6f, 27.2f);
            expr[(int)VrmExpr::Happy]     = std::clamp(phCarrot * (0.55f + 0.45f * std::max(0.0f, 1.0f - openMouthChomp)) + phHopEnv * 1.0f + phJuggle * 0.94f + phBow * 0.95f + phCheeky * 0.92f, 0.0f, 1.0f);
            expr[(int)VrmExpr::Relaxed]   = std::clamp(wB * 0.40f + phLook * 0.65f, 0.0f, 1.0f);
            expr[(int)VrmExpr::Surprised] = std::clamp(wobAlarm * 0.92f + phJuggle * 0.22f * jBounce, 0.0f, 1.0f);
            expr[(int)VrmExpr::Aa]        = std::clamp(openMouthChomp * 0.92f + biteBob * 0.45f + phClap * 0.45f, 0.0f, 1.0f);
            expr[(int)VrmExpr::Oh]        = std::clamp(chompImpulse * 0.42f + std::max(0.0f, -chewWave) * 0.32f + phHopEnv * 0.25f + wobAlarm * 0.68f + phJuggle * 0.30f * jBounce, 0.0f, 1.0f);
            expr[(int)VrmExpr::Blink]     = std::max(autoBlink, std::max(chompImpulse * 0.48f, bowWink * 0.88f));
        } else {
            // Active Movement and/or Distinct Card-Throwing Combat Animation!
            // Smooth biomechanical gait locked to ground stride distance + idle<->walk blend (zero conveyor-belt skate!)
            float w = effWalkBlend;
            float breath = std::sin(animTime * 2.1f);
            float microSway = std::sin(animTime * 0.9f);

            // Battle-ready athletic idle stance target
            float idleTorsoLean  = 5.0f + breath * 0.8f;
            float idleTorsoTwist = microSway * 2.5f;
            float idleHipBob     = breath * 0.08f;
            float idleHipL       =  8.0f + microSway * 0.8f;
            float idleKneeL      = -11.5f - breath * 0.6f;
            float idleHipR       = -8.0f - microSway * 0.8f;
            float idleKneeR      = -10.5f + breath * 0.6f;
            float idleShPitchL   = -6.0f + breath * 1.1f;
            float idleShPitchR   = 20.0f - breath * 1.1f;
            float idleShRollL    = -5.0f;
            float idleShRollR    =  5.0f;
            float idleElbL       = 24.0f + breath * 1.0f;
            float idleElbR       = 30.0f - breath * 1.0f;
            float idleHeadYaw    = -microSway * 1.8f;
            float idleHeadPitch  = -breath * 0.7f;
            float idleHeadRoll   = microSway * 1.2f;

            // Ground-matched bipedal gait (dual-harmonic stride + C1 knee swing lift + stance leg ground-pin)
            float phiL = effWalkPhase;
            float phiR = phiL + 3.14159265f;
            float sL = std::sin(phiL), cL = std::cos(phiL);
            float sR = -sL, cR = -cL;

            float wkHipL = sL * 27.5f + std::sin(phiL * 2.0f - 0.35f) * 2.4f + 2.0f;
            float wkHipR = sR * 27.5f + std::sin(phiR * 2.0f - 0.35f) * 2.4f + 2.0f;
            float swL = 0.5f + 0.5f * cL;
            float swR = 0.5f + 0.5f * cR;
            float ldL = 0.5f + 0.5f * std::sin(phiL - 0.65f);
            float ldR = 0.5f + 0.5f * std::sin(phiR - 0.65f);
            float wkKneeL = -5.5f - 45.0f * (swL * swL) - 8.5f * (ldL * ldL);
            float wkKneeR = -5.5f - 45.0f * (swR * swR) - 8.5f * (ldR * ldR);

            // Compute exact vertical stance leg drop so grounded foot never floats or sinks into floor
            float thL = VM ? VM->thighLen : 3.78f;
            float shL = VM ? VM->shinLen  : 5.70f;
            float d2r = 0.0174532925f;
            float dropL = thL * std::cos(wkHipL * d2r) + shL * std::cos((wkHipL + wkKneeL) * d2r);
            float dropR = thL * std::cos(wkHipR * d2r) + shL * std::cos((wkHipR + wkKneeR) * d2r);
            float groundPinBob = std::clamp((std::max(dropL, dropR) - (thL + shL)) * 1.26f, -1.65f, 0.35f);
            float wkHipBob = groundPinBob + (0.12f - 0.14f * std::abs(sL));

            float wkTorsoLean  = 7.2f + std::sin(phiL * 2.0f) * 1.3f;
            float wkTorsoTwist = -sL * 8.2f;
            walkPelvisRoll     = cL * 2.6f * w;

            float wkShPitchL = -sL * 24.0f + 5.0f;
            float wkShPitchR = -sR * 24.0f + 5.0f;
            float wkShRollL  = -5.8f - std::abs(cL) * 1.4f;
            float wkShRollR  =  5.8f + std::abs(cR) * 1.4f;
            float wkElbL     = std::clamp(22.0f + std::max(0.0f, -sL) * 20.0f + cL * 3.0f, 14.0f, 48.0f);
            float wkElbR     = std::clamp(22.0f + std::max(0.0f, -sR) * 20.0f + cR * 3.0f, 14.0f, 48.0f);
            float wkHeadYaw   = -wkTorsoTwist * 0.76f;
            float wkHeadPitch = -2.2f - std::sin(phiL * 2.0f) * 1.4f;
            float wkHeadRoll  = -cL * 2.0f;

            auto mixF = [&](float a, float b) -> float { return a + (b - a) * w; };
            ap.torsoLean  = mixF(idleTorsoLean,  wkTorsoLean);
            ap.torsoTwist = mixF(idleTorsoTwist, wkTorsoTwist);
            ap.hipBob     = mixF(idleHipBob,     wkHipBob);
            ap.hipL       = mixF(idleHipL,       wkHipL);
            ap.kneeL      = mixF(idleKneeL,      wkKneeL);
            ap.hipR       = mixF(idleHipR,       wkHipR);
            ap.kneeR      = mixF(idleKneeR,      wkKneeR);
            ap.shPitchL   = mixF(idleShPitchL,   wkShPitchL);
            ap.shPitchR   = mixF(idleShPitchR,   wkShPitchR);
            ap.shRollL    = mixF(idleShRollL,    wkShRollL);
            ap.shRollR    = mixF(idleShRollR,    wkShRollR);
            ap.elbL       = mixF(idleElbL,       wkElbL);
            ap.elbR       = mixF(idleElbR,       wkElbR);
            ap.headYaw    = mixF(idleHeadYaw,    wkHeadYaw);
            ap.headPitch  = mixF(idleHeadPitch,  wkHeadPitch);
            ap.headRoll   = mixF(idleHeadRoll,   wkHeadRoll);
            hoverY = 0.0f;
            if (w > 0.1f) {
                expr[(int)VrmExpr::Relaxed] = 0.40f * w;
            }

            if (attackSwing > 0.001f) {
                // Crisp 2-Stage Card-Slinger Whip Throw (0..0.34 backswing coil -> 0.34..0.68 explosive wrist-snap release -> follow-through)
                float u = std::clamp(attackSwing, 0.0f, 1.0f);
                float env  = std::sin(u * 3.14159265f);
                float wind = smoothStep01(u, 0.00f, 0.28f) * (1.0f - smoothStep01(u, 0.28f, 0.44f));
                float snap = smoothStep01(u, 0.28f, 0.48f) * (1.0f - smoothStep01(u, 0.68f, 0.98f));

                ap.torsoTwist = ap.torsoTwist * 0.25f - wind * 40.0f + snap * 46.0f;
                ap.torsoLean  = (8.0f + (ap.torsoLean - 8.0f) * 0.4f) - wind * 12.0f + snap * 18.0f;
                if (w <= 0.15f) {
                    ap.hipL  = 16.0f * env;
                    ap.kneeL = -24.0f * env;
                    ap.hipR  = -16.0f * env;
                    ap.kneeR = -18.0f * env;
                    ap.hipBob = -0.35f * snap;
                }
                // Right throwing arm pulls wide back with card fan -> whips across & snaps forward!
                ap.shPitchR = 22.0f * (1.0f - env) + wind * 16.0f + snap * 94.0f;
                ap.shRollR  = 5.0f * (1.0f - env) - wind * 62.0f + snap * 26.0f;
                ap.elbR     = 32.0f * (1.0f - env) + wind * 96.0f + snap * 10.0f;
                // Left aim/counterbalance arm points forward during wind-up -> sweeps back on release!
                ap.shPitchL = -8.0f * (1.0f - env) + wind * 62.0f - snap * 20.0f;
                ap.shRollL  = -5.0f - wind * 16.0f - snap * 26.0f;
                ap.elbL     = 26.0f * (1.0f - env) + wind * 16.0f + snap * 44.0f;
                // Keep eyes & smile locked forward at target across torso rotation
                ap.headYaw   = -ap.torsoTwist * 0.72f;
                ap.headPitch = -snap * 6.0f;
                ap.headRoll  = -wind * 6.0f + snap * 8.0f;

                rightHandGrip      = std::max(rightHandGrip, wind * 0.85f + snap * 0.25f);
                cardThrowHandBlend = std::clamp(wind * 1.15f + (1.0f - smoothStep01(u, 0.38f, 0.50f)) * env, 0.0f, 1.0f);
                cardThrowSnapFlash = smoothBell(u, 0.34f, 0.62f);

                expr[(int)VrmExpr::Angry] = std::clamp(env * 0.92f, 0.0f, 1.0f);
                expr[(int)VrmExpr::Happy] = std::clamp(snap * 0.35f, 0.0f, 1.0f);
                expr[(int)VrmExpr::Aa]    = std::clamp(snap * 0.72f, 0.0f, 1.0f);
            }
        }

        // Draw Movie-Grade Chronal Space-Time Portals when open/opening/closing
        drawSpatialRiftGate(entPortalX, 10.6f, 0.0f, 1.0f, entOpen, entClosing, 0.0f, animTime, true);
        drawSpatialRiftGate(extPortalX, 10.6f, 0.0f, 1.0f, extOpen, extClosing, 180.0f, animTime + 1.4f, true);

        if (charScale > 0.02f) {
            glPushMatrix();
            glTranslatef(posX, 0.0f, 0.0f);
            Renderer3D::drawContactShadow(rootFallForwardX, 0, 7.6f * charScale, 7.6f * charScale, 0.46f * charScale);

            if (VM) {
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
                auto mulPt = [](const Mat34& A, const Vec3& p) -> Vec3 {
                    return Vec3(
                        A.m[0] * p.x + A.m[1] * p.y + A.m[2]  * p.z + A.m[3],
                        A.m[4] * p.x + A.m[5] * p.y + A.m[6]  * p.z + A.m[7],
                        A.m[8] * p.x + A.m[9] * p.y + A.m[10] * p.z + A.m[11]
                    );
                };
                auto rotAround = [&](const Vec3& piv, const Mat34& R) -> Mat34 {
                    return matMul(matTrans(piv.x, piv.y, piv.z), matMul(R, matTrans(-piv.x, -piv.y, -piv.z)));
                };

                Mat34 M[(int)AnimeBodyPart::Count];
                for (int i = 0; i < (int)AnimeBodyPart::Count; ++i) M[i] = matId();

                Vec3 hipCenter(0.0f, VM->hipPivotL.y, 0.0f);
                Mat34 torsoRot = matMul(matRotY(ap.torsoTwist), matMul(matRotZ(-std::clamp(ap.torsoLean, -45.0f, 88.0f)), matRotX(walkPelvisRoll)));
                M[(int)AnimeBodyPart::Torso] = rotAround(hipCenter, torsoRot);

                Mat34 headRot = matMul(matRotY(ap.headYaw), matMul(matRotZ(ap.headPitch), matRotX(ap.headRoll)));
                M[(int)AnimeBodyPart::Head] = matMul(M[(int)AnimeBodyPart::Torso], rotAround(VM->neckPivot, headRot));

                Mat34 armLURot = matMul(matRotZ(ap.shPitchL), matRotX(-73.0f - ap.shRollL));
                M[(int)AnimeBodyPart::ArmLU] = matMul(M[(int)AnimeBodyPart::Torso], rotAround(VM->shPivotL, armLURot));
                M[(int)AnimeBodyPart::ArmLF] = matMul(M[(int)AnimeBodyPart::ArmLU], rotAround(VM->shPivotL + VM->elOffL, matRotY(-ap.elbL)));

                Mat34 armRURot = matMul(matRotZ(ap.shPitchR), matRotX(+73.0f - ap.shRollR));
                M[(int)AnimeBodyPart::ArmRU] = matMul(M[(int)AnimeBodyPart::Torso], rotAround(VM->shPivotR, armRURot));
                M[(int)AnimeBodyPart::ArmRF] = matMul(M[(int)AnimeBodyPart::ArmRU], rotAround(VM->shPivotR + VM->elOffR, matRotY(+ap.elbR)));

                float legMult = (introRem > 0.0f || isMoving || effWalkBlend > 0.02f) ? 1.0f : 0.72f;
                M[(int)AnimeBodyPart::LegLU] = rotAround(VM->hipPivotL, matRotZ(ap.hipL * legMult));
                M[(int)AnimeBodyPart::LegLL] = matMul(M[(int)AnimeBodyPart::LegLU], rotAround(VM->hipPivotL + VM->kneeOffL, matRotZ(ap.kneeL * legMult)));

                M[(int)AnimeBodyPart::LegRU] = rotAround(VM->hipPivotR, matRotZ(ap.hipR * legMult));
                M[(int)AnimeBodyPart::LegRL] = matMul(M[(int)AnimeBodyPart::LegRU], rotAround(VM->hipPivotR + VM->kneeOffR, matRotZ(ap.kneeR * legMult)));

                const float vrmScale = 1.26f * charScale;
                glPushMatrix();
                glTranslatef(0.0f, hoverY + ap.hipBob, 0.0f);
                if (rootFallDeg > 0.1f) {
                    glTranslatef(0.0f, 1.0f, 0.0f);
                    glRotatef(-rootFallDeg, 0.0f, 0.0f, 1.0f);
                    glTranslatef(0.0f, -1.0f, 0.0f);
                }
                glRotatef(extraSpinYaw, 0.0f, 1.0f, 0.0f);
                glScalef(vrmScale, vrmScale, vrmScale);
                Renderer3D::setMaterial(0.10f, 0.10f, 0.10f, 16.0f);
                reg.drawVrmSkinned(M, expr, rightHandGrip, animTime);

                // Attach Solid 3D Carrot cleanly inside Right Hand curled palm/fingers & pointing straight to Mouth!
                Vec3 handL_W = mulPt(M[(int)AnimeBodyPart::ArmLF], VM->shPivotL + VM->elOffL + Vec3(0.0f, -0.06f, -2.65f));
                Vec3 handR_W = mulPt(M[(int)AnimeBodyPart::ArmRF], VM->shPivotR + VM->elOffR + Vec3(0.02f, -0.22f,  2.65f));

                if (miniRiftAmt > 0.02f) {
                    drawSpatialRiftGate(handR_W.x + 1.15f, handR_W.y + 0.35f, handR_W.z + 0.10f,
                                        0.24f, miniRiftAmt, miniRiftClosing, 25.0f, animTime * 1.6f, false);
                }

                if (carrotShowAmt > 0.02f) {
                    Vec3 mouthW = mulPt(M[(int)AnimeBodyPart::Head], Vec3(1.06f, 15.72f, 0.03f));
                    Vec3 dir = mouthW - handR_W;
                    float dl = dir.length();
                    if (dl > 0.05f) {
                        dir = dir / dl;
                        float yawRad = std::atan2(dir.x, dir.z);
                        float pitchRad = -std::asin(std::clamp(dir.y, -0.99f, 0.99f));
                        glPushMatrix();
                        glTranslatef(handR_W.x + carrotPullOffset * 0.95f, handR_W.y + carrotPullOffset * 0.25f, handR_W.z);
                        glRotatef(yawRad * 57.29578f, 0.0f, 1.0f, 0.0f);
                        glRotatef(pitchRad * 57.29578f, 1.0f, 0.0f, 0.0f);
                        float cSc = 0.96f * carrotShowAmt;
                        glScalef(cSc, cSc, cSc);
                        drawCarrot3D(carrotBiteTrim);
                        glPopMatrix();
                    }
                }

                // Held 3-Card Throwing Fan in Right Hand during Combat Wind-Up + Snap Release Arc
                if (cardThrowHandBlend > 0.04f) {
                    glPushMatrix();
                    glTranslatef(handR_W.x, handR_W.y + 0.15f, handR_W.z);
                    for (int fc = -1; fc <= 1; ++fc) {
                        glPushMatrix();
                        glRotatef((float)fc * 24.0f, 0.0f, 1.0f, 0.0f);
                        glRotatef(75.0f, 1.0f, 0.0f, 0.0f);
                        glTranslatef((float)fc * 0.25f, 0.0f, 0.65f);
                        float sc = 0.34f * cardThrowHandBlend;
                        glScalef(sc, sc, sc);
                        drawSinglePlayingCard(3.4f, 2.3f, fc + 2, 0.96f);
                        glPopMatrix();
                    }
                    glPopMatrix();
                }
                if (cardThrowSnapFlash > 0.05f) {
                    glPushMatrix();
                    glTranslatef(handR_W.x + 1.2f, handR_W.y + 0.2f, handR_W.z);
                    glRotatef(cardThrowSnapFlash * 90.0f, 0.0f, 1.0f, 0.0f);
                    Renderer3D::setEmissive(Color4(0.42f, 0.96f, 1.0f), 0.95f);
                    glScalef(1.8f * cardThrowSnapFlash, 0.18f, 0.55f * cardThrowSnapFlash);
                    Renderer3D::drawOctahedron(1.0f, Color4(0.96f, 0.36f, 0.72f, cardThrowSnapFlash));
                    Renderer3D::clearEmissive();
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }

                // Act 1 AAA Circus Clown Prop: True Siteswap-3 3-Ball Cascade (parabolic flights + palm dwell + scoop catch/throw!)
                if (juggleShowAmt > 0.02f) {
                    glPushAttrib(GL_ENABLE_BIT);
                    glDisable(GL_CULL_FACE);
                    const Color4 orbCols[3] = {
                        Color4(0.98f, 0.18f, 0.24f, 1.0f), // Clown Ruby Red
                        Color4(1.00f, 0.84f, 0.16f, 1.0f), // Circus Imperial Gold
                        Color4(0.22f, 0.88f, 1.00f, 1.0f)  // Chrono Cyan
                    };
                    const Color4 bandCols[3] = {
                        Color4(1.00f, 0.96f, 0.88f, 1.0f),
                        Color4(0.88f, 0.14f, 0.22f, 1.0f),
                        Color4(0.98f, 0.82f, 0.22f, 1.0f)
                    };
                    Vec3 palmL = handL_W + Vec3(0.0f, 0.36f, 0.0f);
                    Vec3 palmR = handR_W + Vec3(0.0f, 0.36f, 0.0f);
                    float rawBeat = juggleCycTime * 2.05f;
                    // Smooth catch-and-hold cap (~15.5..16 beats total before applauding)
                    const float kCatchStopBeat = 15.8f;

                    auto evalCascadeBall = [&](int b, float beatVal, bool& outInAir) -> Vec3 {
                        // Staggered launch from hands: b=0 launches at beat 0 (L), b=1 at beat 1 (R), b=2 at beat 2 (L)
                        float bLaunch = (float)b;
                        if (beatVal <= bLaunch) {
                            outInAir = false;
                            return (b == 1) ? palmR : palmL;
                        }
                        if (beatVal >= kCatchStopBeat - (float)(2 - b) * 0.5f) {
                            // Cleanly catch and hold all 3 balls in hands right before applause!
                            outInAir = false;
                            return (b == 1) ? palmR : palmL;
                        }
                        float phase6 = std::fmod(beatVal + 2.0f * (float)b, 6.0f);
                        if (phase6 < 1.90f) {
                            // Flight L -> R (true parabolic gravity arc peaking smoothly above eye level)
                            outInAir = true;
                            float t = phase6 / 1.90f;
                            float arcH = 8.4f * 4.0f * t * (1.0f - t);
                            return Vec3(
                                palmL.x + (palmR.x - palmL.x) * t + 1.05f * 4.0f * t * (1.0f - t),
                                palmL.y + (palmR.y - palmL.y) * t + arcH,
                                palmL.z + (palmR.z - palmL.z) * t
                            );
                        } else if (phase6 < 3.00f) {
                            // Dwells securely nestled inside R palm while R scoops down -> in -> up
                            outInAir = false;
                            return palmR;
                        } else if (phase6 < 4.90f) {
                            // Flight R -> L
                            outInAir = true;
                            float t = (phase6 - 3.00f) / 1.90f;
                            float arcH = 8.4f * 4.0f * t * (1.0f - t);
                            return Vec3(
                                palmR.x + (palmL.x - palmR.x) * t + 1.05f * 4.0f * t * (1.0f - t),
                                palmR.y + (palmL.y - palmR.y) * t + arcH,
                                palmR.z + (palmL.z - palmR.z) * t
                            );
                        } else {
                            // Dwells securely nestled inside L palm while L scoops down -> in -> up
                            outInAir = false;
                            return palmL;
                        }
                    };

                    for (int b = 0; b < 3; ++b) {
                        bool inAir = false;
                        Vec3 pos = evalCascadeBall(b, rawBeat, inAir);
                        if (inAir) {
                            for (int tr = 1; tr <= 2; ++tr) {
                                bool trAir = false;
                                Vec3 tp = evalCascadeBall(b, std::max(0.0f, rawBeat - (float)tr * 0.11f), trAir);
                                if (!trAir) continue;
                                glPushMatrix();
                                glTranslatef(tp.x, tp.y, tp.z);
                                float trA = (0.38f - 0.12f * (float)tr) * juggleShowAmt;
                                Color4 tc(orbCols[b].r, orbCols[b].g, orbCols[b].b, trA);
                                Renderer3D::setEmissive(tc, 0.55f);
                                Renderer3D::drawSphere((0.36f - 0.08f * (float)tr) * juggleShowAmt, 8, 8, tc);
                                Renderer3D::clearEmissive();
                                glPopMatrix();
                            }
                        }
                        glPushMatrix();
                        glTranslatef(pos.x, pos.y, pos.z);
                        glRotatef(inAir ? (animTime * 280.0f + (float)b * 75.0f) : (float)b * 60.0f, 0.4f, 1.0f, 0.3f);
                        float br = 0.62f * juggleShowAmt;
                        Renderer3D::setEmissive(orbCols[b], inAir ? 0.52f : 0.30f);
                        Renderer3D::drawSphere(br, 12, 12, orbCols[b]);
                        Renderer3D::setEmissive(bandCols[b], 0.62f);
                        Renderer3D::drawTorus(br * 0.96f, br * 0.16f, 8, 16, bandCols[b]);
                        Renderer3D::clearEmissive();
                        glPopMatrix();
                    }
                    glPopAttrib();
                }
                Renderer3D::resetMaterial();
                glPopMatrix();
            } else {
                AnimeAppearance app;
                app.gender = AnimeGender::Female;
                app.scale = 1.32f * charScale;
                app.armorCol = Color4(0.24f, 0.28f, 0.42f);
                app.trimCol = Color4(0.35f, 0.95f, 1.0f);
                AnimeCharacterComposer::drawAnimeBodyAndCostume(
                    app, animTime, attackSwing, isMoving, [&]() { return ap; },
                    [&]() {}, [&]() {}, [&]() {}, [&]() {}
                );
            }
            glPopMatrix();
        }
        glPopMatrix();
    }

    static void drawHeroGeneral(UnitType type, float animTime, float attackSwing = 0.0f, bool isMoving = true, bool isShowcase = false, float idleWaitSec = 180.0f) {
        if (type == UnitType::HeroEmpressXuanYu) {
            glPushMatrix();
            float hs = GetGeneralHeightScale(type);
            glScalef(hs, hs, hs);
            drawAlliedEmpressXuanYu(animTime, attackSwing, attackSwing, isMoving);
            glPopMatrix();
            return;
        }
        if (type == UnitType::HeroChronoTraveler) {
            glPushMatrix();
            float hs = GetGeneralHeightScale(type);
            glScalef(hs, hs, hs);
            drawChronoTravelerGeneral(animTime, attackSwing, isMoving, isShowcase, 0.0f, 3.6f, -1, 0.0f, false, idleWaitSec);
            glPopMatrix();
            return;
        }
        if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(type)) {
            glPushMatrix();
            Renderer3D::drawContactShadow(0, 0, 7.6f * sp->heightScale, 7.6f * sp->heightScale, 0.50f);
            glPushMatrix();
            glTranslatef(0.0f, 0.12f, 0.0f);
            Renderer3D::setCrystalMaterial(90.0f);
            Color4 ringCol(sp->auraCol.r, sp->auraCol.g, sp->auraCol.b, 0.88f);
            Renderer3D::drawTorus(5.0f * sp->heightScale, 0.14f, 10, 28, ringCol);
            Renderer3D::resetMaterial();
            glPopMatrix();

            BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, 6.2f, 2.0f);
            AnimePoseAngles ap = toAnimePose(bp);
            float fWave = std::sin(animTime * 2.25f + (float)static_cast<int>(type) * 0.4f);
            float fSway = std::sin(animTime * 1.45f + (float)static_cast<int>(type) * 0.3f);
            float slash = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 78.0f : 0.0f;

            if (!isMoving && attackSwing < 0.01f) {
                ap.torsoTwist = (sp->isFemale ? 7.0f : -6.0f) + fSway * 5.0f;
                ap.torsoLean  = -4.0f + fWave * 2.2f;
                ap.shPitchL   = (sp->hasShield ? 28.0f : 14.0f) + fWave * 6.5f;
                ap.shRollL    = -7.0f - fSway * 2.5f;
                ap.elbL       = (sp->hasShield ? 54.0f : 38.0f) + fWave * 5.5f;
                ap.shPitchR   = (sp->weaponKind == 2 ? 26.0f : 22.0f) - fWave * 6.5f;
                ap.shRollR    = 8.0f + fSway * 2.5f;
                ap.elbR       = 46.0f - fWave * 5.5f;
                ap.hipL       = 10.0f + fSway * 3.2f;
                ap.kneeL      = -15.0f - fWave * 2.5f;
                ap.hipR       = -9.0f - fSway * 3.2f;
                ap.kneeR      = -12.0f + fWave * 2.5f;
                ap.headYaw    = -ap.torsoTwist * 0.50f + fSway * 5.5f;
                ap.headPitch  = 2.0f + fWave * 1.8f;
                ap.headRoll   = (sp->isFemale ? 3.5f : -2.5f) * fSway;
            } else {
                ap.shPitchR = 32.0f + slash + bp.shPitchR * 0.45f;
                ap.elbR     = 34.0f + std::abs(slash) * 0.25f;
                if (sp->hasShield) { ap.shPitchL = 22.0f + bp.shPitchL * 0.35f; ap.elbL = 42.0f; }
            }

            // Dedicated bespoke .vrm per Off-Banner 5* General (all outfits, races, heights built directly in assets/*.vrm)
            VrmSlot offVSlot = VrmSlot::OffMale01;
            switch (type) {
                case UnitType::HeroOffFem01:  offVSlot = VrmSlot::OffFem01;  break;
                case UnitType::HeroOffFem02:  offVSlot = VrmSlot::OffFem02;  break;
                case UnitType::HeroOffFem03:  offVSlot = VrmSlot::OffFem03;  break;
                case UnitType::HeroOffFem04:  offVSlot = VrmSlot::OffFem04;  break;
                case UnitType::HeroOffFem05:  offVSlot = VrmSlot::OffFem05;  break;
                case UnitType::HeroOffMale01: offVSlot = VrmSlot::OffMale01; break;
                case UnitType::HeroOffMale02: offVSlot = VrmSlot::OffMale02; break;
                case UnitType::HeroOffMale03: offVSlot = VrmSlot::OffMale03; break;
                case UnitType::HeroOffMale04: offVSlot = VrmSlot::OffMale04; break;
                case UnitType::HeroOffMale05: offVSlot = VrmSlot::OffMale05; break;
                case UnitType::HeroOffMale06: offVSlot = VrmSlot::OffMale06; break;
                case UnitType::HeroOffMale07: offVSlot = VrmSlot::OffMale07; break;
                case UnitType::HeroOffMale08: offVSlot = VrmSlot::OffMale08; break;
                case UnitType::HeroOffMale09: offVSlot = VrmSlot::OffMale09; break;
                case UnitType::HeroOffMale10: offVSlot = VrmSlot::OffMale10; break;
                case UnitType::HeroOffMale11: offVSlot = VrmSlot::OffMale11; break;
                case UnitType::HeroOffMale12: offVSlot = VrmSlot::OffMale12; break;
                default: break;
            }

            if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(offVSlot)) {
                VrmBoneMat34 M[(int)AnimeBodyPart::Count];
                GlbCharacterRegistry::buildPoseMatrices(
                    *VM,
                    ap.torsoTwist, ap.torsoLean,
                    ap.headYaw, ap.headPitch, ap.headRoll,
                    ap.shPitchL, ap.shRollL, ap.elbL,
                    ap.shPitchR, ap.shRollR, ap.elbR,
                    ap.hipL, ap.kneeL, ap.hipR, ap.kneeR,
                    M, 1.0f);

                float expr[(int)VrmExpr::Count]{};
                float bPhase = std::fmod(animTime * 0.29f + static_cast<float>(static_cast<int>(type)) * 0.37f, 1.0f);
                expr[(int)VrmExpr::Blink] = (bPhase > 0.94f) ? std::sin(((bPhase - 0.94f) / 0.06f) * 3.14159f) : 0.0f;
                expr[(int)VrmExpr::Angry] = (attackSwing > 0.05f) ? std::min(1.0f, attackSwing * 1.4f) : 0.14f;
                expr[(int)VrmExpr::Aa]    = (attackSwing > 0.18f) ? std::sin(std::min(1.0f, attackSwing) * 3.14159f) * 0.50f : 0.0f;
                if (isShowcase && attackSwing < 0.01f) {
                    expr[(int)(sp->isFemale ? VrmExpr::Happy : VrmExpr::Relaxed)] = 0.42f;
                }

                auto toGlColMajor = [](const VrmBoneMat34& B, float out[16]) {
                    out[0] = B.m[0]; out[4] = B.m[1]; out[8]  = B.m[2];  out[12] = B.m[3];
                    out[1] = B.m[4]; out[5] = B.m[5]; out[9]  = B.m[6];  out[13] = B.m[7];
                    out[2] = B.m[8]; out[6] = B.m[9]; out[10] = B.m[10]; out[14] = B.m[11];
                    out[3] = 0.0f;   out[7] = 0.0f;   out[11] = 0.0f;    out[15] = 1.0f;
                };

                const float heroScale = 1.10f;
                glPushMatrix();
                glTranslatef(0.0f, std::max(0.0f, ap.hipBob), 0.0f);
                glScalef(heroScale, heroScale, heroScale);
                Renderer3D::setMaterial(0.12f, 0.12f, 0.12f, 18.0f);
                GlbCharacterRegistry::instance().drawVrmSlotSkinned(offVSlot, M, expr, 0.95f, animTime);

                // Shield for Vanguard Tank Off-Banner Generals
                if (sp->hasShield) {
                    float glArmL[16];
                    toGlColMajor(M[(int)AnimeBodyPart::ArmLF], glArmL);
                    Vec3 armLSock = VM->shPivotL + VM->elOffL + Vec3(0.0f, 0.0f, -VM->foreArmLen * 0.78f);
                    glPushMatrix();
                    glMultMatrixf(glArmL);
                    glTranslatef(armLSock.x + 0.6f, armLSock.y - 0.9f, armLSock.z);
                    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
                    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
                    glScalef(0.84f, 0.84f, 0.84f);
                    drawStyledShield(5.0f, 7.8f, 1.1f, animTime, sp->clothCol);
                    glPopMatrix();
                }

                // Right-Hand Weapon
                {
                    float glArmR[16];
                    toGlColMajor(M[(int)AnimeBodyPart::ArmRF], glArmR);
                    Vec3 armRSock = VM->shPivotR + VM->elOffR + Vec3(0.0f, -0.10f, VM->foreArmLen * 1.10f);
                    glPushMatrix();
                    glMultMatrixf(glArmR);
                    glTranslatef(armRSock.x, armRSock.y, armRSock.z);
                    Renderer3D::setMetalMaterial(90.0f);
                    if (sp->weaponKind == 1) { // Bow
                        glRotatef(-75.0f, 0.0f, 0.0f, 1.0f);
                        glTranslatef(0.0f, 2.2f, 0.0f);
                        drawStyledBow(animTime, attackSwing, nullptr, false, 0.86f);
                    } else if (sp->weaponKind == 2) { // Staff
                        glRotatef(-25.0f, 1.0f, 0.0f, 0.0f);
                        glRotatef(-72.0f, 0.0f, 0.0f, 1.0f);
                        glTranslatef(0.0f, 2.2f, 0.0f);
                        glScalef(0.86f, 0.86f, 0.86f);
                        drawStyledStaff(11.8f, animTime, attackSwing);
                    } else if (sp->weaponKind == 3) { // Hammer
                        glRotatef(-68.0f, 0.0f, 0.0f, 1.0f);
                        glRotatef(-28.0f, 1.0f, 0.0f, 0.0f);
                        glTranslatef(0.0f, 2.8f, 0.0f);
                        glScalef(0.86f, 0.86f, 0.86f);
                        drawStyledHammer(10.2f, 0.76f, animTime);
                    } else if (sp->weaponKind == 4) { // Polearm
                        glRotatef(-78.0f, 0.0f, 0.0f, 1.0f);
                        glRotatef(-22.0f, 1.0f, 0.0f, 0.0f);
                        glTranslatef(0.0f, 2.8f, 0.0f);
                        glScalef(0.86f, 0.86f, 0.86f);
                        drawStyledPolearm(14.0f, animTime);
                    } else { // Sword
                        glRotatef(-68.0f, 0.0f, 0.0f, 1.0f);
                        glRotatef(-25.0f, 1.0f, 0.0f, 0.0f);
                        glTranslatef(0.0f, 0.5f, 0.0f);
                        glScalef(0.88f, 0.88f, 0.88f);
                        drawStyledSword(10.2f, 1.10f, animTime);
                    }
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
                glPopMatrix();

                glPopMatrix();
                return;
            }

            AnimeAppearance app;
            app.gender = sp->isFemale ? AnimeGender::Female : AnimeGender::Male;
            app.scale = 1.32f * sp->heightScale;
            app.widthScale = sp->widthScale;
            app.isBoss = true;
            app.skinCol = Color4(0.95f, 0.82f, 0.72f);
            app.armorCol = sp->armorCol;
            app.secondaryCol = Color4(0.18f, 0.20f, 0.28f);
            app.clothCol = sp->clothCol;
            app.trimCol = sp->trimCol;
            app.auraCol = sp->auraCol;
            app.hairCol = sp->hairCol;
            app.hairTipCol = sp->hairTipCol;
            app.hairStyle = sp->hairStyle;
            app.headgear = sp->headgear;
            app.outfitStyle = sp->outfitStyle;
            app.backProp = sp->backProp;
            app.armorMetal = !sp->isFemale || (sp->roleCat == UnitRoleCat::SubDps);
            app.pauldronStyle = (sp->isFemale && sp->heightCm <= 150) ? 1 : 3;
            app.eyeStyle = 1;

            AnimeCharacterComposer::drawAnimeBodyAndCostume(
                app, animTime, attackSwing, isMoving, [&]() { return ap; },
                [&]() {
                    if (sp->hasShield) {
                        glPushMatrix();
                        glTranslatef(0.85f, 0.5f, -0.95f);
                        glRotatef(104.0f, 0, 1, 0);
                        drawStyledShield(5.0f, 7.8f, 1.1f, animTime, sp->clothCol);
                        glPopMatrix();
                    }
                },
                [&]() {
                    glPushMatrix();
                    Renderer3D::setMetalMaterial(90.0f);
                    if (sp->weaponKind == 1) { // Bow
                        glRotatef(-75.0f, 0, 0, 1);
                        glTranslatef(0.0f, 2.4f, 0.0f);
                        drawStyledBow(animTime, attackSwing, nullptr, false, 0.85f);
                    } else if (sp->weaponKind == 2) { // Staff
                        glRotatef(-24.0f, 0, 0, 1);
                        glTranslatef(0.0f, 3.2f, 0.0f);
                        drawStyledStaff(11.5f, animTime, attackSwing);
                    } else if (sp->weaponKind == 3) { // Hammer
                        glRotatef(-65.0f, 0, 0, 1);
                        glTranslatef(0.0f, 3.6f, 0.0f);
                        drawStyledHammer(10.0f, 0.72f, animTime);
                    } else if (sp->weaponKind == 4) { // Polearm
                        glRotatef(-74.0f, 0, 0, 1);
                        glTranslatef(0.0f, 4.2f, 0.0f);
                        drawStyledPolearm(14.0f, animTime);
                    } else { // Sword
                        glRotatef(-62.0f, 0, 0, 1);
                        glTranslatef(0.0f, 0.7f, 0.0f);
                        drawStyledSword(9.8f, 1.08f, animTime);
                    }
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                },
                [&]() {},
                [&]() {
                    drawArmorSkinFlourishes(5.6f, 2.55f, animTime);
                }
            );
            glPopMatrix();
            return;
        }

        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 8.0f, 8.0f, 0.52f);
        // Radiant Command Ring under Player-Controlled Hero
        glPushMatrix();
        glTranslatef(0.0f, 0.12f, 0.0f);
        Renderer3D::setCrystalMaterial(90.0f);
        Color4 ringCol = (type == UnitType::HeroYume) ? Color4(0.98f, 0.56f, 0.78f, 0.85f) : Color4(0.28f, 0.88f, 1.0f, 0.85f);
        Renderer3D::drawTorus(5.2f, 0.14f, 10, 28, ringCol);
        Renderer3D::resetMaterial();
        glPopMatrix();

        float slash = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 80.0f : 0.0f;

        Color4 plateCol(0.84f, 0.88f, 0.94f);
        Color4 goldTrim(0.98f, 0.80f, 0.24f);
        Color4 capeCol(0.16f, 0.36f, 0.85f);
        if (type == UnitType::HeroLadyZephyr)    { plateCol = Color4(0.28f, 0.62f, 0.94f); goldTrim = Color4(0.70f, 0.96f, 1.0f); capeCol = Color4(0.12f, 0.30f, 0.72f); }
        if (type == UnitType::HeroCaptainLyra)   { plateCol = Color4(0.95f, 0.96f, 0.99f); goldTrim = Color4(1.0f, 0.84f, 0.28f); capeCol = Color4(0.25f, 0.76f, 1.0f); }
        if (type == UnitType::HeroGrimIronbeard) { plateCol = Color4(0.55f, 0.44f, 0.30f); goldTrim = Color4(1.0f, 0.62f, 0.18f); capeCol = Color4(0.55f, 0.18f, 0.14f); }
        if (type == UnitType::HeroLordDave)      { plateCol = Color4(0.96f, 0.84f, 0.32f); goldTrim = Color4(0.32f, 0.86f, 1.0f); capeCol = Color4(0.75f, 0.14f, 0.18f); }
        if (type == UnitType::HeroYume)          { plateCol = Color4(0.36f, 0.37f, 0.40f); goldTrim = Color4(0.98f, 0.62f, 0.80f); capeCol = Color4(0.28f, 0.20f, 0.18f); }

        if (type == UnitType::HeroCaptainLyra) {
            glTranslatef(0.0f, 3.8f + std::sin(animTime * 4.2f) * 1.1f, 0.0f);
        }

        // Render high-detail textured VRM 1.0 Hero General when available
        VrmSlot heroVSlot = VrmSlot::Count;
        if (type == UnitType::HeroSirGalahad)         heroVSlot = VrmSlot::SirGalahad;
        else if (type == UnitType::HeroLadyZephyr)    heroVSlot = VrmSlot::LadyZephyr;
        else if (type == UnitType::HeroCaptainLyra)   heroVSlot = VrmSlot::CaptainLyra;
        else if (type == UnitType::HeroGrimIronbeard) heroVSlot = VrmSlot::GrimIronbeard;
        else if (type == UnitType::HeroLordDave)      heroVSlot = VrmSlot::LordDave;
        else if (type == UnitType::HeroYume)          heroVSlot = VrmSlot::Yume;

        if (heroVSlot != VrmSlot::Count) {
            if (const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(heroVSlot)) {
                BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, 6.2f, 2.0f);
                AnimePoseAngles ap = toAnimePose(bp);
                float fWave = std::sin(animTime * 2.25f);
                float fSway = std::sin(animTime * 1.45f);
                ap.shPitchR = 26.0f + slash + bp.shPitchR * 0.45f;
                ap.shRollR  = 8.0f + std::max(0.0f, slash) * 0.15f;
                ap.elbR     = 46.0f + std::abs(slash) * 0.30f;
                if (type == UnitType::HeroSirGalahad) {
                    if (!isMoving && attackSwing < 0.01f) {
                        // Noble Paladin Shield-Guard Stance: rhythmic chest breathing, raised shield left, sword ready right
                        ap.torsoTwist = -7.0f + fSway * 5.0f;
                        ap.torsoLean  = -4.5f + fWave * 2.0f;
                        ap.shPitchL   = 28.0f + fWave * 6.5f;
                        ap.shRollL    = -8.0f - fSway * 2.5f;
                        ap.elbL       = 56.0f + fWave * 5.0f;
                        ap.shPitchR   = 24.0f - fWave * 6.0f;
                        ap.shRollR    = 9.0f + fSway * 2.5f;
                        ap.elbR       = 50.0f + fWave * 5.0f;
                        ap.hipL       = 10.0f + fSway * 3.0f;
                        ap.kneeL      = -16.0f - fWave * 2.5f;
                        ap.hipR       = -9.0f - fSway * 3.0f;
                        ap.kneeR      = -12.0f + fWave * 2.5f;
                        ap.headYaw    = -ap.torsoTwist * 0.55f + fSway * 5.5f;
                        ap.headPitch  = 2.0f + fWave * 1.8f;
                        ap.headRoll   = 2.5f * fSway;
                    } else {
                        ap.shPitchL = 18.0f + bp.shPitchL * 0.35f;
                        ap.shRollL  = -8.0f;
                        ap.elbL     = 44.0f;
                    }
                } else if (type == UnitType::HeroLordDave) {
                    if (!isMoving && attackSwing < 0.01f) {
                        // Royal Monarch Greatsword Ready-Stance: regal commanding sway, raised shield & blade poise
                        ap.torsoTwist = 8.0f + fSway * 5.5f;
                        ap.torsoLean  = -5.0f + fWave * 2.2f;
                        ap.shPitchL   = 24.0f + fWave * 6.0f;
                        ap.shRollL    = -9.0f - fSway * 3.0f;
                        ap.elbL       = 52.0f + fWave * 5.0f;
                        ap.shPitchR   = 30.0f - fWave * 7.5f;
                        ap.shRollR    = 10.0f + fSway * 3.0f;
                        ap.elbR       = 54.0f - fWave * 6.0f;
                        ap.hipL       = 11.0f + fSway * 3.2f;
                        ap.kneeL      = -15.0f - fWave * 2.5f;
                        ap.hipR       = -10.0f - fSway * 3.2f;
                        ap.kneeR      = -13.0f + fWave * 2.5f;
                        ap.headYaw    = -ap.torsoTwist * 0.50f + fSway * 6.0f;
                        ap.headPitch  = 1.5f + fWave * 1.5f;
                        ap.headRoll   = -3.0f * fSway;
                    } else {
                        ap.shPitchL = 18.0f + bp.shPitchL * 0.35f;
                        ap.shRollL  = -8.0f;
                        ap.elbL     = 44.0f;
                    }
                } else if (type == UnitType::HeroGrimIronbeard && !isMoving && attackSwing < 0.01f) {
                    // Dwarf Berserker Battle-Ready Idle: wide planted stance, heavy breathing, twin-weapon pump
                    ap.torsoTwist = fSway * 7.0f;
                    ap.torsoLean  = -7.0f + fWave * 2.8f;
                    ap.shPitchL   = 18.0f + fWave * 8.0f;
                    ap.shRollL    = -12.0f - fSway * 3.0f;
                    ap.elbL       = 52.0f + fWave * 6.0f;
                    ap.shPitchR   = 22.0f - fWave * 8.0f;
                    ap.shRollR    = 12.0f + fSway * 3.0f;
                    ap.elbR       = 56.0f - fWave * 6.0f;
                    ap.hipL       = 14.0f + fSway * 3.5f;
                    ap.kneeL      = -24.0f - fWave * 3.5f;
                    ap.hipR       = -12.0f - fSway * 3.5f;
                    ap.kneeR      = -20.0f + fWave * 3.5f;
                    ap.headYaw    = -ap.torsoTwist * 0.45f + fSway * 5.0f;
                    ap.headPitch  = 3.0f + fWave * 2.5f;
                    ap.headRoll   = 3.5f * fSway;
                } else {
                    if (type == UnitType::HeroLadyZephyr && !isMoving && attackSwing < 0.01f) {
                        // Cryomancer Heroic Idle: Graceful mage poise, curved staff hand & glowing off-hand gesture
                        ap.torsoTwist = 9.0f + fSway * 5.0f;
                        ap.torsoLean  = -4.5f + fWave * 1.8f;
                        ap.shPitchL   = 26.0f + fWave * 7.5f;
                        ap.shRollL    = -7.0f - fSway * 3.0f;
                        ap.elbL       = 58.0f + fWave * 8.0f;
                        ap.shPitchR   = 28.0f - fWave * 6.5f;
                        ap.shRollR    =  8.0f + fSway * 3.0f;
                        ap.elbR       = 54.0f - fWave * 6.5f;
                        ap.hipL       = 11.0f + fSway * 3.5f;
                        ap.kneeL      = -16.0f - fWave * 2.5f;
                        ap.hipR       = -9.0f - fSway * 3.5f;
                        ap.kneeR      = -10.0f + fWave * 2.5f;
                        ap.headYaw    = -ap.torsoTwist * 0.55f + fSway * 4.5f;
                        ap.headRoll   = 3.5f * fSway;
                    } else if (type == UnitType::HeroCaptainLyra && !isMoving && attackSwing < 0.01f) {
                        // Celestial Valkyrie Idle: Agile hovering spear guard & balanced off-hand
                        ap.torsoTwist = -8.0f + fSway * 6.0f;
                        ap.torsoLean  = -8.0f + fWave * 2.4f;
                        ap.shPitchL   = 14.0f + fWave * 8.0f;
                        ap.shRollL    = -8.0f - fSway * 3.5f;
                        ap.elbL       = 48.0f + fWave * 7.5f;
                        ap.shPitchR   = 24.0f - fWave * 6.5f;
                        ap.shRollR    =  8.0f + fSway * 3.0f;
                        ap.elbR       = 56.0f;
                        ap.hipL       = 14.0f + fSway * 4.0f;
                        ap.kneeL      = -24.0f - fWave * 4.0f;
                        ap.hipR       = -10.0f - fSway * 4.0f;
                        ap.kneeR      = -15.0f + fWave * 4.0f;
                        ap.headYaw    = -ap.torsoTwist * 0.5f + fSway * 5.0f;
                        ap.headRoll   = -4.0f * fSway;
                    } else if (type == UnitType::HeroYume && !isMoving && attackSwing < 0.01f) {
                        // Lively relaxed standing idle: arms naturally lowered at sides, expressive breathing & gentle hand sway
                        ap.torsoTwist = 5.5f + fSway * 5.0f;
                        ap.torsoLean  = -3.0f + fWave * 2.0f;
                        ap.shPitchL   = 6.0f + fWave * 6.5f;
                        ap.shRollL    = -5.5f - fSway * 2.5f;
                        ap.elbL       = 28.0f + fWave * 7.0f;
                        ap.shPitchR   = 10.0f - fWave * 6.5f;
                        ap.shRollR    = 5.5f + fSway * 2.5f;
                        ap.elbR       = 34.0f - fWave * 7.0f;
                        ap.hipL       = 9.0f + fSway * 3.0f;
                        ap.kneeL      = -12.0f - fWave * 2.5f;
                        ap.hipR       = -7.0f - fSway * 3.0f;
                        ap.kneeR      = -9.0f + fWave * 2.5f;
                        ap.headYaw    = -ap.torsoTwist * 0.50f + fSway * 5.5f;
                        ap.headPitch  = 2.5f + fWave * 2.0f;
                        ap.headRoll   = 4.8f * fSway;
                    }
                }
                VrmBoneMat34 M[(int)AnimeBodyPart::Count];
                GlbCharacterRegistry::buildPoseMatrices(
                    *VM,
                    ap.torsoTwist, ap.torsoLean,
                    ap.headYaw, ap.headPitch, ap.headRoll,
                    ap.shPitchL, ap.shRollL, ap.elbL,
                    ap.shPitchR, ap.shRollR, ap.elbR,
                    ap.hipL, ap.kneeL, ap.hipR, ap.kneeR,
                    M, 1.0f);

                float expr[(int)VrmExpr::Count]{};
                float bPhase = std::fmod(animTime * 0.29f + static_cast<float>(static_cast<int>(type)) * 0.37f, 1.0f);
                expr[(int)VrmExpr::Blink] = (bPhase > 0.94f) ? std::sin(((bPhase - 0.94f) / 0.06f) * 3.14159f) : 0.0f;
                if (type == UnitType::HeroYume) {
                    auto env = [](float t, float a, float b, float fade) -> float {
                        if (t <= a || t >= b) return 0.0f;
                        float u = 1.0f;
                        if (t < a + fade) u = (t - a) / fade;
                        else if (t > b - fade) u = (b - t) / fade;
                        u = std::clamp(u, 0.0f, 1.0f);
                        return u * u * (3.0f - 2.0f * u);
                    };
                    if (attackSwing > 0.08f) {
                        expr[(int)VrmExpr::SmileMouth] = 0.65f;
                        expr[(int)VrmExpr::Happy]      = 0.25f;
                        expr[(int)VrmExpr::Aa]         = std::sin(std::min(1.0f, attackSwing) * 3.14159f) * 0.42f;
                    } else {
                        // Calm neutral resting face by default (~43% of cycle) + smooth transitions across 7 diverse expressions
                        float cyc = std::fmod(std::max(0.0f, animTime), 28.0f);
                        float wSmile = env(cyc, 6.0f, 9.2f, 0.55f);
                        float wWink  = env(cyc, 12.2f, 15.0f, 0.45f);
                        float wSurp  = env(cyc, 15.0f, 17.6f, 0.45f);
                        float wRelax = env(cyc, 20.4f, 23.0f, 0.55f);
                        float wPout  = env(cyc, 23.0f, 25.4f, 0.45f);
                        float wPuff  = env(cyc, 25.4f, 28.0f, 0.45f);

                        expr[(int)VrmExpr::SmileMouth] = 0.62f * wSmile + 0.52f * wWink + 0.36f * wRelax;
                        expr[(int)VrmExpr::Relaxed]    = 0.14f * wSmile + 0.54f * wRelax;
                        expr[(int)VrmExpr::WinkL]      = 0.92f * wWink;
                        expr[(int)VrmExpr::Surprised]  = 0.44f * wSurp;
                        expr[(int)VrmExpr::Oh]         = 0.28f * wSurp;
                        expr[(int)VrmExpr::Sad]        = 0.34f * wPout;
                        expr[(int)VrmExpr::Angry]      = 0.28f * wPuff;
                        expr[(int)VrmExpr::PoutMouth]  = 0.50f * wPout + 0.45f * wPuff;
                    }
                    expr[(int)VrmExpr::Blink] *= std::max(0.0f, 1.0f - std::max(expr[(int)VrmExpr::WinkL], expr[(int)VrmExpr::WinkR]));
                } else {
                    expr[(int)VrmExpr::Angry] = (attackSwing > 0.05f) ? std::min(1.0f, attackSwing * 1.4f) : 0.18f;
                    expr[(int)VrmExpr::Aa]    = (attackSwing > 0.18f) ? std::sin(std::min(1.0f, attackSwing) * 3.14159f) * 0.55f : 0.0f;
                    if (isShowcase && attackSwing < 0.01f) expr[(int)VrmExpr::Happy] = 0.45f;
                }

                auto toGlColMajor = [](const VrmBoneMat34& B, float out[16]) {
                    out[0] = B.m[0]; out[4] = B.m[1]; out[8]  = B.m[2];  out[12] = B.m[3];
                    out[1] = B.m[4]; out[5] = B.m[5]; out[9]  = B.m[6];  out[13] = B.m[7];
                    out[2] = B.m[8]; out[6] = B.m[9]; out[10] = B.m[10]; out[14] = B.m[11];
                    out[3] = 0.0f;   out[7] = 0.0f;   out[11] = 0.0f;    out[15] = 1.0f;
                };

                const float heroScale = 1.10f * GetGeneralHeightScale(type);
                const float handGrip = (type == UnitType::HeroYume) ? 0.14f : 0.95f;
                glPushMatrix();
                glTranslatef(0.0f, std::max(0.0f, ap.hipBob), 0.0f);
                glScalef(heroScale, heroScale, heroScale);
                Renderer3D::setMaterial(0.12f, 0.12f, 0.12f, 18.0f);
                GlbCharacterRegistry::instance().drawVrmSlotSkinned(heroVSlot, M, expr, handGrip, animTime);

                // Left-forearm mounted Shield for Paladin/Monarch Generals (Yume keeps natural clean bare hands)
                if (type == UnitType::HeroSirGalahad || type == UnitType::HeroLordDave) {
                    float glArmL[16];
                    toGlColMajor(M[(int)AnimeBodyPart::ArmLF], glArmL);
                    Vec3 armLSock = VM->shPivotL + VM->elOffL + Vec3(0.0f, 0.0f, -VM->foreArmLen * 0.78f);
                    glPushMatrix();
                    glMultMatrixf(glArmL);
                    glTranslatef(armLSock.x + 0.6f, armLSock.y - 0.9f, armLSock.z);
                    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
                    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
                    glScalef(0.85f, 0.85f, 0.85f);
                    drawStyledShield(5.2f, 8.2f, 1.1f, animTime, capeCol);
                    glPopMatrix();
                }

                // Right-hand gripped Signature Weapon inside closed ArmRF palm (Yume only shows subtle blossom halo during active skill cast)
                if (type != UnitType::HeroYume || attackSwing > 0.14f) {
                    float glArmR[16];
                    toGlColMajor(M[(int)AnimeBodyPart::ArmRF], glArmR);
                    Vec3 armRSock = VM->shPivotR + VM->elOffR + Vec3(0.0f, -0.10f, VM->foreArmLen * 1.10f);
                    glPushMatrix();
                    glMultMatrixf(glArmR);
                    glTranslatef(armRSock.x, armRSock.y, armRSock.z);
                    if (type == UnitType::HeroYume) {
                        Renderer3D::setEmissive(Color4(1.0f, 0.62f, 0.84f), 0.55f);
                        Renderer3D::drawTorus(0.28f, 0.045f, 8, 16, Color4(1.0f, 0.76f, 0.90f, 0.55f));
                        Renderer3D::clearEmissive();
                    } else {
                    Renderer3D::setMetalMaterial(92.0f);
                    if (type == UnitType::HeroLadyZephyr) {
                        glRotatef(-25.0f, 1.0f, 0.0f, 0.0f);
                        glRotatef(-72.0f, 0.0f, 0.0f, 1.0f);
                        glTranslatef(0.0f, 2.2f, 0.0f);
                        glScalef(0.86f, 0.86f, 0.86f);
                        drawStyledStaff(12.0f, animTime, attackSwing);
                    } else if (type == UnitType::HeroGrimIronbeard) {
                        glRotatef(-68.0f, 0.0f, 0.0f, 1.0f);
                        glRotatef(-28.0f, 1.0f, 0.0f, 0.0f);
                        glTranslatef(0.0f, 2.8f, 0.0f);
                        glScalef(0.88f, 0.88f, 0.88f);
                        drawStyledHammer(10.5f, 0.78f, animTime);
                    } else if (type == UnitType::HeroCaptainLyra) {
                        glRotatef(-78.0f, 0.0f, 0.0f, 1.0f);
                        glRotatef(-22.0f, 1.0f, 0.0f, 0.0f);
                        glTranslatef(0.0f, 2.8f, 0.0f);
                        glScalef(0.86f, 0.86f, 0.86f);
                        drawStyledPolearm(14.0f, animTime);
                    } else {
                        glRotatef(-68.0f, 0.0f, 0.0f, 1.0f);
                        glRotatef(-25.0f, 1.0f, 0.0f, 0.0f);
                        glTranslatef(0.0f, 0.5f, 0.0f);
                        glScalef(0.88f, 0.88f, 0.88f);
                        drawStyledSword(10.6f, 1.12f, animTime);
                    }
                    }
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
                glPopMatrix();

                glPopMatrix();
                return;
            }
        }

        AnimeAppearance app;
        app.gender = (type == UnitType::HeroLadyZephyr || type == UnitType::HeroCaptainLyra) ? AnimeGender::Female : AnimeGender::Male;
        app.scale = 1.32f * GetGeneralHeightScale(type);
        app.widthScale = (type == UnitType::HeroGrimIronbeard) ? 1.18f : 1.06f;
        app.isBoss = true;
        app.skinCol = Color4(0.92f, 0.78f, 0.66f);
        app.armorCol = plateCol;
        app.secondaryCol = Color4(0.20f, 0.22f, 0.28f);
        app.clothCol = capeCol;
        app.trimCol = goldTrim;
        app.auraCol = goldTrim;
        app.armorMetal = true;
        app.pauldronStyle = 3;
        app.eyeStyle = 1;

        if (type == UnitType::HeroLadyZephyr) {
            app.hairCol = Color4(0.55f, 0.88f, 1.0f); app.hairTipCol = Color4(0.88f, 0.98f, 1.0f);
            app.hairStyle = 0; app.headgear = 5; app.outfitStyle = 6; app.backProp = 9; app.armorMetal = false;
        } else if (type == UnitType::HeroCaptainLyra) {
            app.hairCol = Color4(0.98f, 0.86f, 0.42f); app.hairTipCol = plateCol;
            app.hairStyle = 4; app.headgear = 5; app.outfitStyle = 0; app.backProp = 2;
        } else if (type == UnitType::HeroGrimIronbeard) {
            app.hairCol = Color4(0.85f, 0.38f, 0.14f); app.hairTipCol = goldTrim;
            app.hairStyle = 15; app.headgear = 7; app.outfitStyle = 7; app.backProp = 1;
        } else if (type == UnitType::HeroLordDave) {
            app.hairCol = Color4(0.22f, 0.16f, 0.12f); app.hairTipCol = goldTrim;
            app.hairStyle = 13; app.headgear = 5; app.outfitStyle = 10; app.backProp = 1;
        } else { // HeroSirGalahad
            app.hairCol = Color4(0.86f, 0.88f, 0.94f); app.hairTipCol = goldTrim;
            app.hairStyle = 5; app.headgear = 1; app.outfitStyle = 0; app.backProp = 1;
        }

        BipedalPose bp = computeBipedalPose(animTime, attackSwing, isMoving, 6.2f, 2.0f);
        AnimePoseAngles ap = toAnimePose(bp);
        ap.shPitchR = 34.0f + slash + bp.shPitchR * 0.4f; ap.elbR = 22.0f;
        if (type == UnitType::HeroSirGalahad || type == UnitType::HeroLordDave) {
            ap.shPitchL = 20.0f + bp.shPitchL * 0.35f; ap.elbL = 22.0f;
        }

        AnimeCharacterComposer::drawAnimeBodyAndCostume(
            app, animTime, attackSwing, isMoving, [&]() { return ap; },
            [&]() {
                if (type == UnitType::HeroSirGalahad || type == UnitType::HeroLordDave) {
                    glPushMatrix();
                    glTranslatef(0.9f, 0.5f, -1.0f);
                    glRotatef(104.0f, 0, 1, 0);
                    drawStyledShield(5.2f, 8.2f, 1.1f, animTime, capeCol);
                    glPopMatrix();
                }
            },
            [&]() {
                glPushMatrix();
                Renderer3D::setMetalMaterial(92.0f);
                if (type == UnitType::HeroLadyZephyr) {
                    glRotatef(-20.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.6f, 0.0f);
                    drawStyledStaff(12.5f, animTime, attackSwing);
                } else if (type == UnitType::HeroGrimIronbeard) {
                    glRotatef(-65.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.0f, 0.0f);
                    drawStyledHammer(11.0f, 0.78f, animTime);
                } else if (type == UnitType::HeroCaptainLyra) {
                    glRotatef(-78.0f, 0, 0, 1);
                    glTranslatef(0.0f, 4.6f, 0.0f);
                    drawStyledPolearm(15.0f, animTime);
                } else {
                    glRotatef(-62.0f, 0, 0, 1);
                    glTranslatef(0.0f, 0.8f, 0.0f);
                    drawStyledSword(10.8f, 1.15f, animTime);
                }
                Renderer3D::resetMaterial();
                glPopMatrix();
            },
            [&]() {},
            [&]() {
                drawArmorSkinFlourishes(5.9f, 2.75f, animTime);
            }
        );
        glPopMatrix();
    }

    // --- 12 DISTINCT MULTI-HEADED (>2 HEADS), 4-ARMED RAID BOSSES (I .. XII) ---
    static void drawRaidBossWeapon(int weaponStyle, int armSlot, float animTime, float attackSwing,
                                   const Color4& primaryCol, const Color4& accentCol, const Color4& glowCol) {
        bool isUpper = (armSlot < 2);
        glPushMatrix();
        Renderer3D::setMetalMaterial(85.0f);
        switch (weaponStyle % 12) {
            case 0: // Cerberon: Quad Jagged Bone Cleavers / Claws
                glRotatef(-58.0f, 0, 0, 1);
                glTranslatef(0.0f, 1.5f, 0.0f);
                drawStyledSword(isUpper ? 8.2f : 6.4f, 1.35f, animTime);
                break;
            case 1: // Vexara: Venom Serpentine Staves + Acid Orbs
                glRotatef(-28.0f, 0, 0, 1);
                glTranslatef(0.0f, 3.0f, 0.0f);
                Renderer3D::drawTaperedLimb(0.32f, 0.24f, isUpper ? 10.5f : 8.0f, 6, accentCol);
                glTranslatef(0.0f, isUpper ? 10.5f : 8.0f, 0.0f);
                Renderer3D::setCrystalMaterial(95.0f);
                Renderer3D::setEmissive(glowCol, 0.7f);
                Renderer3D::drawOctahedron(isUpper ? 1.15f : 0.85f, glowCol);
                Renderer3D::resetMaterial();
                break;
            case 2: // Kragmor: Quad Seismic Warhammers
                glRotatef(-60.0f, 0, 0, 1);
                glTranslatef(0.0f, 3.0f, 0.0f);
                drawStyledHammer(isUpper ? 9.5f : 7.4f, isUpper ? 0.92f : 0.72f, animTime);
                break;
            case 3: // Glacior: Quad Cryo Katanas
                glRotatef(-64.0f, 0, 0, 1);
                glTranslatef(0.0f, 1.2f, 0.0f);
                drawStyledSword(isUpper ? 9.8f : 7.8f, 0.82f, animTime);
                Renderer3D::setCrystalMaterial(95.0f);
                Renderer3D::setEmissive(glowCol, 0.45f);
                glTranslatef(0.0f, 4.5f, 0.0f);
                Renderer3D::drawDiamond(0.45f, 0.18f, glowCol);
                Renderer3D::resetMaterial();
                break;
            case 4: // Pyroclast: Quad Molten Siege Axes
                glRotatef(-62.0f, 0, 0, 1);
                glTranslatef(0.0f, 2.2f, 0.0f);
                Renderer3D::drawTaperedLimb(0.34f, 0.28f, isUpper ? 9.5f : 7.5f, 6, primaryCol);
                glTranslatef(0.0f, isUpper ? 7.8f : 6.0f, 0.0f);
                Renderer3D::setEmissive(glowCol, 0.55f);
                Renderer3D::drawBox(2.8f, 2.2f, 0.55f, accentCol);
                Renderer3D::drawBox(0.9f, 2.5f, 0.65f, glowCol);
                Renderer3D::resetMaterial();
                break;
            case 5: // Tempestus: Quad Storm Scepters & Arc Prongs
                glRotatef(-32.0f, 0, 0, 1);
                glTranslatef(0.0f, 2.6f, 0.0f);
                drawStyledStaff(isUpper ? 10.0f : 7.8f, animTime, attackSwing);
                break;
            case 6: // Sanguinis: Quad Crimson Reaping Scythes
                glRotatef(-54.0f, 0, 0, 1);
                glTranslatef(0.0f, 2.8f, 0.0f);
                Renderer3D::drawTaperedLimb(0.28f, 0.24f, isUpper ? 10.8f : 8.5f, 6, primaryCol);
                glTranslatef(0.0f, isUpper ? 10.2f : 8.0f, 0.0f);
                glRotatef(68.0f, 0, 0, 1);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::setEmissive(glowCol, 0.5f);
                Renderer3D::drawDiamondBlade(1.4f, isUpper ? 5.6f : 4.2f, 0.3f, glowCol, accentCol);
                Renderer3D::resetMaterial();
                break;
            case 7: // Netherox: Twin Void Spears (Upper) + Twin Singularity Orbs (Lower)
                if (isUpper) {
                    glRotatef(-72.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.6f, 0.0f);
                    drawStyledPolearm(12.2f, animTime);
                } else {
                    glTranslatef(0.0f, 1.4f, 0.0f);
                    Renderer3D::setCrystalMaterial(100.0f);
                    Renderer3D::setEmissive(glowCol, 0.8f);
                    Renderer3D::drawOctahedron(1.25f, glowCol);
                    Renderer3D::drawTorus(1.8f, 0.16f, 6, 12, accentCol);
                    Renderer3D::resetMaterial();
                }
                break;
            case 8: // Aurelion: Quad Radiant Solar Halberds
                glRotatef(-68.0f, 0, 0, 1);
                glTranslatef(0.0f, 3.2f, 0.0f);
                drawStyledPolearm(isUpper ? 12.0f : 9.0f, animTime, nullptr, true);
                break;
            case 9: // Chronovex: Quad Astral Chrono-Scepters + Clock Rings
                glRotatef(-36.0f, 0, 0, 1);
                glTranslatef(0.0f, 2.4f, 0.0f);
                Renderer3D::drawTaperedLimb(0.3f, 0.22f, isUpper ? 10.2f : 8.0f, 6, accentCol);
                glTranslatef(0.0f, isUpper ? 10.2f : 8.0f, 0.0f);
                glRotatef(animTime * (isUpper ? 90.0f : -90.0f), 0, 1, 0);
                Renderer3D::setCrystalMaterial(100.0f);
                Renderer3D::setEmissive(glowCol, 0.7f);
                Renderer3D::drawTorus(1.5f, 0.2f, 6, 14, glowCol);
                Renderer3D::drawOctahedron(0.85f, primaryCol);
                Renderer3D::resetMaterial();
                break;
            case 10: // Malakor-Apex: Quad Eclipse Greatswords
                glRotatef(-60.0f, 0, 0, 1);
                glTranslatef(0.0f, 1.5f, 0.0f);
                drawStyledSword(isUpper ? 11.4f : 8.8f, 1.45f, animTime);
                break;
            default: // Omnivorus: Twin Cosmic Halberds + Twin Star-Crown Relics
                if (isUpper) {
                    glRotatef(-66.0f, 0, 0, 1);
                    glTranslatef(0.0f, 3.4f, 0.0f);
                    drawStyledPolearm(13.0f, animTime, nullptr, true);
                } else {
                    glRotatef(-34.0f, 0, 0, 1);
                    glTranslatef(0.0f, 2.6f, 0.0f);
                    drawStyledStaff(9.2f, animTime, attackSwing);
                }
                break;
        }
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    static void drawRaidBoss(int raidBossIdx, float animTime, float attackSwing = 0.0f, bool isMoving = true, bool isWindup = false) {
        const RaidBossSpec& sp = GetRaidBossSpec(raidBossIdx);
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 13.5f * (sp.modelScale / 1.6f), 13.5f * (sp.modelScale / 1.6f), 0.68f);

        // Ground Raid Boss Authority Aura Ring
        glPushMatrix();
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glDepthMask(GL_FALSE);
        glTranslatef(0.0f, 0.18f, 0.0f);
        glRotatef(90.0f, 1, 0, 0);
        glRotatef(animTime * (isWindup ? 95.0f : 32.0f), 0, 0, 1);
        Renderer3D::drawTorus(10.5f * (sp.modelScale / 1.6f), 0.28f, 6, 24,
                            Color4(sp.glowCol.r, sp.glowCol.g, sp.glowCol.b, isWindup ? 0.85f : 0.45f));
        glDepthMask(GL_TRUE);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_LIGHTING);
        glPopMatrix();

        float hoverBob = sp.isRanged ? (1.4f + std::sin(animTime * 2.6f) * 1.1f) : 0.0f;
        glTranslatef(0.0f, hoverBob, 0.0f);
        glScalef(sp.modelScale, sp.modelScale, sp.modelScale);

        BipedalPose bp = computeBipedalPose(animTime, isWindup ? 0.0f : attackSwing, isMoving && !isWindup && !sp.isRanged, 3.0f, 5.0f);
        float legLen = 4.9f;
        float torsoH = 6.2f;
        float pelvisY = legLen + 0.5f;
        float torsoTopY = pelvisY + torsoH;

        // 1. Massive Armored Legs / Greaves
        for (int s = -1; s <= 1; s += 2) {
            float hipAng = (s < 0) ? bp.hipL : bp.hipR;
            float kneeAng = (s < 0) ? bp.kneeL : bp.kneeR;
            glPushMatrix();
            glTranslatef(0.0f, pelvisY, (float)s * 1.95f);
            glRotatef(hipAng * 0.7f, 0, 0, 1);
            Renderer3D::setMetalMaterial(60.0f);
            Renderer3D::drawTaperedLimb(0.95f, 1.15f, -2.5f, 8, sp.secondaryCol);
            glTranslatef(0.0f, -2.5f, 0.0f);
            glRotatef(kneeAng * 0.7f, 0, 0, 1);
            Renderer3D::drawTaperedLimb(1.10f, 0.88f, -2.5f, 8, sp.primaryCol);
            glTranslatef(0.35f, -2.5f, 0.0f);
            Renderer3D::drawBox(2.2f, 0.9f, 1.45f, sp.accentCol);
            glPopMatrix();
        }

        // 2. Heavy Lofted Torso + Glowing Chest Core + Dorsal Silhouette
        glPushMatrix();
        glTranslatef(0.0f, pelvisY, 0.0f);
        float lean = isWindup ? -12.0f : (bp.torsoLean * 0.45f);
        glRotatef(lean, 0, 0, 1);

        Renderer3D::setMetalMaterial(72.0f);
        Renderer3D::drawLoftedTorso(2.15f, 2.45f, 1.85f, 2.05f, 3.05f, 4.15f, torsoH, 10, sp.primaryCol);
        // Chest Armor Plates & Glowing Core
        glPushMatrix();
        glTranslatef(2.35f, torsoH * 0.56f, 0.0f);
        Renderer3D::drawBox(1.3f, 2.8f, 4.6f, sp.secondaryCol);
        glTranslatef(0.65f, 0.2f, 0.0f);
        Renderer3D::setCrystalMaterial(100.0f);
        Renderer3D::setEmissive(sp.glowCol, isWindup ? 0.95f : 0.68f);
        Renderer3D::drawOctahedron(1.1f + 0.14f * std::sin(animTime * 5.0f), sp.glowCol);
        Renderer3D::resetMaterial();
        glPopMatrix();

        // Dorsal Back Architecture (varies by sp.backStyle)
        glPushMatrix();
        glTranslatef(-2.2f, torsoH * 0.65f, 0.0f);
        if (sp.backStyle == 0 || sp.backStyle == 1) {
            // Spiked Bone / Magma Dorsal Ridge
            for (int k = -2; k <= 2; k++) {
                glPushMatrix();
                glTranslatef((float)(std::abs(k)) * 0.25f, (float)(2 - std::abs(k)) * 0.9f, (float)k * 1.15f);
                glRotatef(-48.0f, 0, 0, 1);
                Renderer3D::setMetalMaterial(55.0f);
                Renderer3D::drawCone(0.68f, 3.2f, 6, (k == 0) ? sp.glowCol : sp.accentCol);
                glPopMatrix();
            }
        } else if (sp.backStyle == 2 || sp.backStyle == 4) {
            // Jagged War Wings / Crystal Fan
            for (int s = -1; s <= 1; s += 2) {
                for (int f = 0; f < 3; f++) {
                    glPushMatrix();
                    glTranslatef(-0.5f, 0.8f + (float)f * 0.9f, (float)s * (1.8f + (float)f * 1.4f));
                    glRotatef((float)s * (26.0f + (float)f * 14.0f), 1, 0, 0);
                    glRotatef(-25.0f, 0, 0, 1);
                    Renderer3D::setCrystalMaterial(90.0f);
                    Renderer3D::setEmissive(sp.glowCol, 0.45f);
                    Renderer3D::drawBox(0.45f, 4.4f - (float)f * 0.6f, 1.15f, (f == 0) ? sp.accentCol : sp.glowCol);
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
            }
        } else {
            // Void / Chrono / Cosmic Floating Halo Ring behind shoulders
            glPushMatrix();
            glTranslatef(-0.8f, 1.8f, 0.0f);
            glRotatef(90.0f, 0, 1, 0);
            glRotatef(animTime * 42.0f, 0, 0, 1);
            Renderer3D::setCrystalMaterial(100.0f);
            Renderer3D::setEmissive(sp.glowCol, 0.72f);
            Renderer3D::drawTorus(4.4f, 0.28f, 8, 20, sp.glowCol);
            for (int n = 0; n < 6; n++) {
                float a = (float)n * 1.0472f;
                glPushMatrix();
                glTranslatef(std::cos(a) * 4.4f, std::sin(a) * 4.4f, 0.0f);
                Renderer3D::drawOctahedron(0.62f, sp.accentCol);
                glPopMatrix();
            }
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        glPopMatrix();

        // 3. STRICTLY > 2 HEADS (3..7 Distinct Heads on Articulated Necks!)
        int headCnt = std::max(3, sp.headCount);
        for (int h = 0; h < headCnt; h++) {
            float zSpread = 0.0f;
            float yLift = 2.6f;
            float xFwd = 0.75f;
            float headScale = 1.0f;
            if (h == 0) {
                // Dominant Center Alpha Head
                zSpread = 0.0f;
                yLift = 3.15f;
                xFwd = 0.95f;
                headScale = 1.15f;
            } else {
                int sideIdx = (h - 1) / 2;           // 0, 1, 2
                float sideSign = ((h % 2) == 1) ? -1.0f : 1.0f;
                zSpread = sideSign * (2.65f + (float)sideIdx * 1.85f);
                yLift = 2.25f - (float)sideIdx * 0.48f;
                xFwd = 1.15f + (float)sideIdx * 0.25f;
                headScale = 0.86f - (float)sideIdx * 0.05f;
            }
            float neckSway = std::sin(animTime * 2.5f + (float)h * 1.15f) * 6.0f;
            float lunge = (attackSwing > 0.001f) ? std::sin(attackSwing * 3.14159f) * 14.0f : (isWindup ? -10.0f : 0.0f);

            glPushMatrix();
            glTranslatef(0.35f, torsoH - 0.35f, zSpread * 0.42f);
            glRotatef(neckSway + lunge, 0, 0, 1);
            glRotatef(-zSpread * 5.2f, 1, 0, 0);
            // Segmented armored neck leading out to clearly separated head
            float neckLen = std::hypot(yLift, zSpread * 0.58f);
            Renderer3D::setMetalMaterial(50.0f);
            Renderer3D::drawTaperedLimb(0.72f * headScale, 0.56f * headScale, neckLen, 6, sp.secondaryCol);
            glTranslatef(xFwd * 0.65f, yLift, zSpread * 0.58f);
            glScalef(headScale, headScale, headScale);

            // Skull + Armored Maw + Glowing Undead Eyes + Horns/Crown
            Renderer3D::setBoneMaterial();
            Renderer3D::drawSphere(1.42f, 10, 10, sp.primaryCol);
            glPushMatrix();
            glRotatef(-90.0f, 0, 1, 0);
            Renderer3D::drawUndeadFace(0.86f, sp.primaryCol, sp.glowCol, isWindup ? 0.5f : 0.15f);
            glPopMatrix();

            // Twin Swept Horns + Crown Crest on each Head
            for (int hs = -1; hs <= 1; hs += 2) {
                glPushMatrix();
                glTranslatef(-0.15f, 1.05f, (float)hs * 0.92f);
                glRotatef((float)hs * 28.0f, 1, 0, 0);
                glRotatef(-18.0f, 0, 0, 1);
                Renderer3D::setCrystalMaterial(85.0f);
                Renderer3D::setEmissive(sp.glowCol, (h == 0) ? 0.55f : 0.30f);
                Renderer3D::drawCone(0.36f, (h == 0) ? 2.4f : 1.7f, 6, (h == 0) ? sp.glowCol : sp.accentCol);
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
            if (h == 0) {
                glPushMatrix();
                glTranslatef(0.2f, 1.55f, 0.0f);
                Renderer3D::setGoldMaterial(90.0f);
                Renderer3D::drawCone(0.55f, 1.8f, 6, sp.accentCol);
                glPopMatrix();
            }
            glPopMatrix();
        }

        // 4. EXACTLY 4 ARTICULATED ARMS (2 Upper Shoulder Arms + 2 Lower Ribcage Arms)
        for (int armSlot = 0; armSlot < 4; armSlot++) {
            bool isUpper = (armSlot < 2);
            float sideSign = (armSlot % 2 == 0) ? -1.0f : 1.0f;
            float shY = isUpper ? (torsoH - 0.65f) : (torsoH - 3.35f);
            float shZ = sideSign * (isUpper ? 3.95f : 3.25f);
            float shX = isUpper ? 0.2f : 0.65f;

            float swingArc = isWindup
                ? (isUpper ? 108.0f : 72.0f)
                : ((attackSwing > 0.001f)
                    ? std::sin(attackSwing * 3.14159f + (isUpper ? 0.0f : 0.65f)) * (isUpper ? 88.0f : 74.0f)
                    : std::sin(animTime * 2.8f + (float)armSlot * 1.55f) * 14.0f);

            glPushMatrix();
            glTranslatef(shX, shY, shZ);
            // Shoulder Pauldron
            Renderer3D::setMetalMaterial(75.0f);
            Renderer3D::drawSphere(isUpper ? 1.25f : 0.96f, 8, 8, sp.accentCol);
            glRotatef(sideSign * (isUpper ? 14.0f : 30.0f), 1, 0, 0);
            glRotatef(26.0f + swingArc, 0, 0, 1);

            // Upper Arm
            float upLen = isUpper ? 3.2f : 2.65f;
            Renderer3D::drawTaperedLimb(0.68f, 0.56f, -upLen, 7, sp.secondaryCol);
            glTranslatef(0.0f, -upLen, 0.0f);

            // Elbow Joint + Bend
            Renderer3D::drawSphere(0.58f, 6, 6, sp.glowCol);
            glRotatef(isUpper ? 34.0f : 44.0f, 0, 0, 1);

            // Forearm + Clawed Gauntlet
            float foreLen = isUpper ? 3.1f : 2.55f;
            Renderer3D::drawTaperedLimb(0.54f, 0.44f, -foreLen, 7, sp.primaryCol);
            glTranslatef(0.0f, -foreLen, 0.0f);
            Renderer3D::drawBox(0.95f, 0.95f, 0.95f, sp.accentCol);

            // Boss-Themed Weapon on Each of the 4 Hands
            drawRaidBossWeapon(sp.weaponStyle, armSlot, animTime, attackSwing, sp.primaryCol, sp.accentCol, sp.glowCol);
            glPopMatrix();
        }

        glPopMatrix(); // end torso
        glPopMatrix(); // end root
        Renderer3D::resetMaterial();
    }
};

} // namespace MedievalTD
