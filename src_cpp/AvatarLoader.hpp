#pragma once

#include "Common.hpp"
#include "Models.hpp"
#include <gdiplus.h>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace MedievalTD {

class AvatarLoader {
private:
    static bool ensureGdiplusStarted() {
        static bool s_started = false;
        static ULONG_PTR s_token = 0;
        if (!s_started) {
            Gdiplus::GdiplusStartupInput input;
            if (Gdiplus::GdiplusStartup(&s_token, &input, nullptr) == Gdiplus::Ok) {
                s_started = true;
            }
        }
        return s_started;
    }

public:
    static const char* getCustomAvatarFilename(UnitType t) {
        switch (t) {
            // 1. Empress Xuan Yu BEFORE defecting
            case UnitType::ZombieQueen:            return "assets/avatars/zombie_queen.jpg";

            // 2. First 15 core units (Soldier Armory + early battle)
            case UnitType::Knight:                 return "assets/avatars/knight.jpg";
            case UnitType::HeavyKnight:            return "assets/avatars/heavy_knight.jpg";
            case UnitType::Crossbowman:            return "assets/avatars/crossbowman.jpg";
            case UnitType::IceMage:                return "assets/avatars/ice_mage.jpg";
            case UnitType::Paladin:                return "assets/avatars/paladin.jpg";
            case UnitType::Pyromancer:             return "assets/avatars/pyromancer.jpg";
            case UnitType::Assassin:               return "assets/avatars/assassin.jpg";
            case UnitType::MountedKnight:          return "assets/avatars/mounted_knight.jpg";
            case UnitType::StandardBearer:         return "assets/avatars/standard_bearer.jpg";
            case UnitType::SkyRider:               return "assets/avatars/sky_rider.jpg";
            case UnitType::Halberdier:             return "assets/avatars/halberdier.jpg";
            case UnitType::TempestMage:            return "assets/avatars/tempest_mage.jpg";
            case UnitType::Shieldbreaker:          return "assets/avatars/shieldbreaker.jpg";
            case UnitType::SunCleric:              return "assets/avatars/sun_cleric.jpg";
            case UnitType::Ballista:               return "assets/avatars/ballista.jpg";

            // 3. Remaining Stages 1-1 .. 2-20 troops, economy, artillery & 1-10..2-20 Ultimates
            case UnitType::Miner:                  return "assets/avatars/miner.jpg";
            case UnitType::ExplosiveBarrel:        return "assets/avatars/explosive_barrel.jpg";
            case UnitType::ArcaneAirship:          return "assets/avatars/arcane_airship.jpg";
            case UnitType::GoldCaravan:            return "assets/avatars/gold_caravan.jpg";
            case UnitType::Cannonball:             return "assets/avatars/cannonball.jpg";
            case UnitType::TreasuryMint:           return "assets/avatars/treasury_mint.jpg";
            case UnitType::BattleMedic:            return "assets/avatars/battle_medic.jpg";
            case UnitType::Priest:                 return "assets/avatars/priest.jpg";
            case UnitType::ShieldSmith:            return "assets/avatars/shield_smith.jpg";
            case UnitType::WarDrummer:             return "assets/avatars/war_drummer.jpg";
            case UnitType::AegisKnight:            return "assets/avatars/aegis_knight.jpg";
            case UnitType::Alchemist:              return "assets/avatars/alchemist.jpg";
            case UnitType::Bannerman:              return "assets/avatars/bannerman.jpg";
            case UnitType::Chaplain:               return "assets/avatars/chaplain.jpg";
            case UnitType::SupplyQuartermaster:    return "assets/avatars/supply_quartermaster.jpg";
            case UnitType::SupportThrower:         return "assets/avatars/support_thrower.jpg";
            case UnitType::SentinelWarden:         return "assets/avatars/sentinel_warden.jpg";
            case UnitType::Valkyrie:               return "assets/avatars/valkyrie.jpg";
            case UnitType::AscendedKnight:         return "assets/avatars/ascended_knight.jpg";
            case UnitType::UltimateHeavyBulwark:   return "assets/avatars/ultimate_heavy_bulwark.jpg";
            case UnitType::UltimateFrostArchon:    return "assets/avatars/ultimate_frost_archon.jpg";
            case UnitType::UltimateCavalryMarshal: return "assets/avatars/ultimate_cavalry_marshal.jpg";

            // 4. Playable Allied Generals (Yume keeps dedicated 2D anime portrait; all other 24 Generals bake crisp 128x128 3D head-and-shoulders portraits)
            case UnitType::HeroYume:               return "assets/avatars/hero_yume.jpg";

            default:                               return nullptr;
        }
    }

    static bool isSharedPortraitTexture(UnitType t) {
        return getCustomAvatarFilename(t) != nullptr || IsGeneralUnitType(t);
    }

    static VrmSlot getGeneralVrmSlot(UnitType t) {
        switch (t) {
            case UnitType::HeroEmpressXuanYu:  return VrmSlot::XuanYuAllied;
            case UnitType::HeroChronoTraveler: return VrmSlot::ChronoNene;
            case UnitType::HeroSirGalahad:     return VrmSlot::SirGalahad;
            case UnitType::HeroLadyZephyr:     return VrmSlot::LadyZephyr;
            case UnitType::HeroCaptainLyra:    return VrmSlot::CaptainLyra;
            case UnitType::HeroGrimIronbeard:  return VrmSlot::GrimIronbeard;
            case UnitType::HeroLordDave:       return VrmSlot::LordDave;
            case UnitType::HeroYume:           return VrmSlot::Yume;
            case UnitType::HeroOffFem01:       return VrmSlot::OffFem01;
            case UnitType::HeroOffFem02:       return VrmSlot::OffFem02;
            case UnitType::HeroOffFem03:       return VrmSlot::OffFem03;
            case UnitType::HeroOffFem04:       return VrmSlot::OffFem04;
            case UnitType::HeroOffFem05:       return VrmSlot::OffFem05;
            case UnitType::HeroOffMale01:      return VrmSlot::OffMale01;
            case UnitType::HeroOffMale02:      return VrmSlot::OffMale02;
            case UnitType::HeroOffMale03:      return VrmSlot::OffMale03;
            case UnitType::HeroOffMale04:      return VrmSlot::OffMale04;
            case UnitType::HeroOffMale05:      return VrmSlot::OffMale05;
            case UnitType::HeroOffMale06:      return VrmSlot::OffMale06;
            case UnitType::HeroOffMale07:      return VrmSlot::OffMale07;
            case UnitType::HeroOffMale08:      return VrmSlot::OffMale08;
            case UnitType::HeroOffMale09:      return VrmSlot::OffMale09;
            case UnitType::HeroOffMale10:      return VrmSlot::OffMale10;
            case UnitType::HeroOffMale11:      return VrmSlot::OffMale11;
            case UnitType::HeroOffMale12:      return VrmSlot::OffMale12;
            default:                           return VrmSlot::Count;
        }
    }

    static float getPortraitSafeAnimTime(UnitType t) {
        float ph = std::fmod(static_cast<float>(static_cast<int>(t)) * 0.37f, 1.0f);
        return (ph > 0.88f) ? 0.55f : 0.0f;
    }

    static void getGeneralPortraitFraming(UnitType t, float animT, float& outTargetY, float& outBustSpan) {
        float yOff = (t == UnitType::HeroCaptainLyra) ? (3.8f + std::sin(animT * 4.2f) * 1.1f) : 0.0f;
        float modelScale = 1.10f * GetGeneralHeightScale(t);
        if (t == UnitType::HeroEmpressXuanYu) {
            modelScale = 1.06f * GetGeneralHeightScale(t);
        } else if (t == UnitType::HeroChronoTraveler) {
            modelScale = 1.26f * GetGeneralHeightScale(t);
        } else if (IsOffBannerGeneral(t)) {
            modelScale = 1.10f;
        }

        const VrmTexturedModel* VM = GlbCharacterRegistry::instance().getVrmModel(getGeneralVrmSlot(t));
        float neckY = 0.0f;
        float headTopY = 0.0f;
        if (VM) {
            neckY = yOff + VM->neckPivot.y * modelScale;
            headTopY = yOff + VM->normHeight * modelScale;
        } else {
            float totalH = 20.5f * GetGeneralHeightScale(t);
            neckY = yOff + totalH * 0.81f;
            headTopY = yOff + totalH;
        }
        float headSpan = std::clamp(headTopY - neckY, 2.2f, 6.2f);
        outBustSpan = headSpan * 2.30f;
        outTargetY = neckY + headSpan * 0.26f;
    }

    static GLuint getOrBakeGeneralPortraitTexture(UnitType t, int screenW, int screenH, bool allowBake = true) {
        if (GLuint customTex = getOrLoadCustomAvatarTexture(t)) {
            return customTex;
        }
        static std::unordered_map<int, GLuint> s_genPortraitCache;
        int key = static_cast<int>(t);
        auto it = s_genPortraitCache.find(key);
        if (it != s_genPortraitCache.end()) return it->second;
        if (!allowBake || screenW < 128 || screenH < 128) return 0;

        const int sz = 128;
        GeneralElementInfo el = GetGeneralElementInfo(t);

        glEnable(GL_SCISSOR_TEST);
        glScissor(0, screenH - sz, sz, sz);
        glViewport(0, screenH - sz, sz, sz);

        // 1. Clean 2D studio portrait backdrop with radial halo so dark hair & silhouettes pop clearly
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_LIGHTING);
        glDisable(GL_FOG);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        glOrtho(0, sz, sz, 0, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        glBegin(GL_QUADS);
        glColor4f(0.06f + 0.10f * el.color.r, 0.07f + 0.10f * el.color.g, 0.11f + 0.12f * el.color.b, 1.0f);
        glVertex2f(0.0f, 0.0f);
        glVertex2f((float)sz, 0.0f);
        glColor4f(0.11f + 0.26f * el.color.r, 0.12f + 0.26f * el.color.g, 0.16f + 0.26f * el.color.b, 1.0f);
        glVertex2f((float)sz, (float)sz);
        glVertex2f(0.0f, (float)sz);
        glEnd();

        float cx = sz * 0.5f;
        float cy = sz * 0.46f;
        float rad = sz * 0.58f;
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.75f + 0.25f * el.color.r, 0.75f + 0.25f * el.color.g, 0.78f + 0.22f * el.color.b, 0.36f);
        glVertex2f(cx, cy);
        glColor4f(el.color.r * 0.4f, el.color.g * 0.4f, el.color.b * 0.4f, 0.0f);
        for (int s = 0; s <= 24; s++) {
            float a = (float)s * (6.2831853f / 24.0f);
            glVertex2f(cx + std::cos(a) * rad, cy + std::sin(a) * rad);
        }
        glEnd();

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        // 2. Crisp 3D Front-Facing Head-and-Shoulders Bust Render
        glClear(GL_DEPTH_BUFFER_BIT);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(27.0f, 1.0f, 0.5f, 180.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        float animT = getPortraitSafeAnimTime(t);
        float targetY = 16.0f, bustSpan = 8.0f;
        getGeneralPortraitFraming(t, animT, targetY, bustSpan);
        float halfFovTan = std::tan(13.5f * 3.14159265f / 180.0f);
        float camZ = std::max(8.0f, (bustSpan * 0.5f) / halfFovTan);
        gluLookAt(0.0f, targetY + 0.25f, camZ, 0.0f, targetY, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glShadeModel(GL_SMOOTH);
        glDisable(GL_FOG);
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);
        glDisable(GL_LIGHT4);

        glEnable(GL_LIGHT0);
        float kPos[]  = { 7.0f, targetY + 6.0f, camZ + 10.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.98f, 0.95f, 1.0f };
        float kAmb[]  = { 0.56f, 0.56f, 0.60f, 1.0f };
        float kSpec[] = { 0.20f, 0.20f, 0.20f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);
        glLightfv(GL_LIGHT0, GL_SPECULAR, kSpec);

        glEnable(GL_LIGHT1);
        float rPos[]  = { -10.0f, targetY + 8.0f, -10.0f, 1.0f };
        float rDiff[] = { 0.22f + el.color.r * 0.48f, 0.22f + el.color.g * 0.48f, 0.26f + el.color.b * 0.48f, 1.0f };
        float rAmb[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
        glLightfv(GL_LIGHT1, GL_POSITION, rPos);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, rDiff);
        glLightfv(GL_LIGHT1, GL_AMBIENT, rAmb);

        glPushMatrix();
        glRotatef(-84.0f, 0.0f, 1.0f, 0.0f);
        ModelDrawer::drawHeroGeneral(t, animT, 0.0f, false, true, 0.0f);
        Renderer3D::clearEmissive();
        Renderer3D::resetMaterial();
        glPopMatrix();

        glDisable(GL_LIGHT1);
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        std::vector<uint8_t> px((size_t)sz * sz * 4);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, screenH - sz, sz, sz, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);

        GLuint texId = 0;
        glGenTextures(1, &texId);
        glBindTexture(GL_TEXTURE_2D, texId);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, sz, sz, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
        glBindTexture(GL_TEXTURE_2D, 0);

        s_genPortraitCache[key] = texId;
        return texId;
    }

    // Loads PNG/JPG/BMP portrait via Windows GDI+ into an OpenGL RGBA texture (bottom-up rows for glTexCoord V=1 top).
    // Returns 0 if no custom portrait exists on disk for UnitType t.
    static GLuint getOrLoadCustomAvatarTexture(UnitType t) {
        static std::unordered_map<int, GLuint> s_cache;
        int key = static_cast<int>(t);
        auto it = s_cache.find(key);
        if (it != s_cache.end()) return it->second;

        const char* relPath = getCustomAvatarFilename(t);
        GLuint texId = relPath ? getOrLoadImageTexture(relPath) : 0;
        s_cache[key] = texId;
        return texId;
    }

    static GLuint getOrLoadImageTexture(const char* relPath) {
        static std::unordered_map<std::string, GLuint> s_pathCache;
        if (!relPath) return 0;
        std::string key(relPath);
        auto it = s_pathCache.find(key);
        if (it != s_pathCache.end()) return it->second;

        if (!ensureGdiplusStarted()) {
            s_pathCache[key] = 0;
            return 0;
        }

        int wLen = MultiByteToWideChar(CP_UTF8, 0, relPath, -1, nullptr, 0);
        if (wLen <= 0) {
            s_pathCache[key] = 0;
            return 0;
        }
        std::wstring wPath((size_t)wLen, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, relPath, -1, &wPath[0], wLen);

        Gdiplus::Bitmap bmp(wPath.c_str());
        if (bmp.GetLastStatus() != Gdiplus::Ok || bmp.GetWidth() == 0 || bmp.GetHeight() == 0) {
            s_pathCache[key] = 0;
            return 0;
        }

        UINT w = bmp.GetWidth();
        UINT h = bmp.GetHeight();
        Gdiplus::Rect rect(0, 0, (INT)w, (INT)h);
        Gdiplus::BitmapData bd{};
        if (bmp.LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bd) != Gdiplus::Ok) {
            s_pathCache[key] = 0;
            return 0;
        }

        // Convert top-down ARGB (BGRA bytes) -> bottom-up RGBA for OpenGL textures
        std::vector<uint8_t> rgba((size_t)w * h * 4);
        const uint8_t* base = static_cast<const uint8_t*>(bd.Scan0);
        for (UINT y = 0; y < h; y++) {
            UINT srcY = h - 1 - y;
            const uint8_t* srcRow = base + (size_t)srcY * (size_t)std::abs(bd.Stride);
            uint8_t* dstRow = rgba.data() + (size_t)y * w * 4;
            for (UINT x = 0; x < w; x++) {
                dstRow[x * 4 + 0] = srcRow[x * 4 + 2]; // R
                dstRow[x * 4 + 1] = srcRow[x * 4 + 1]; // G
                dstRow[x * 4 + 2] = srcRow[x * 4 + 0]; // B
                dstRow[x * 4 + 3] = srcRow[x * 4 + 3]; // A
            }
        }
        bmp.UnlockBits(&bd);

        GLuint texId = 0;
        glGenTextures(1, &texId);
        glBindTexture(GL_TEXTURE_2D, texId);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, (GLsizei)w, (GLsizei)h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
        glBindTexture(GL_TEXTURE_2D, 0);

        s_pathCache[key] = texId;
        return texId;
    }
};

} // namespace MedievalTD
