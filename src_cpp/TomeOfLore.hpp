#pragma once

#include "Common.hpp"
#include "Models.hpp"
#include "UI.hpp"
#include "UpgradeManager.hpp"
#include "AvatarLoader.hpp"
#include "NeneChronicleLore.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <cstdio>

namespace MedievalTD {

struct TomeEntry {
    UnitType type = UnitType::Knight;
    std::string name;
    std::string title;
    std::string subClass;        // Clear category stamp (e.g. "SOLDIER: MELEE", "UNDEAD: APEX CAVALRY")
    std::string quote;
    std::string role;
    std::string hp;
    std::string armor;
    std::string damage;
    std::string range;
    std::string speed;
    std::string costOrBounty;
    std::string special;
    std::string lore;
    int unlockStage = 1;
    std::string unlockRequirement = "Unlocked at Stage 1-1";
    int subFilterKey = 0;        // Chapter sub-filter tag
    int sourceKind = 0;          // 0=Bestiary(Always visible), 1=Soldier, 2=General, 3=MilestoneShop, 4=BoutiqueItem
    int skinItemId = 0;          // Non-zero for Boutique / Milestone Shop entries
    int variantBossMode = 0;     // 0=Default, 1=Lich Vaelgor variant of OverlordBoss
    bool isFlyingPreview = false;
    bool isSolarDragonhawk = false;
    int sortOrder = 0;
};

class TomeOfLoreView {
public:
    // 7 Book Chapters in Codex (+ Tab 7 reserved strictly for Standalone Tier List screen):
    // 0 = SOLDIERS, 1 = GENERALS, 2 = SHOP & x-5/20, 3 = UNDEAD, 4 = VAMPIRES, 5 = BOSSES, 6 = ULTIMATES, 7 = TIER LIST (Standalone Only)
    int currentTab = 0;
    bool standaloneTierMode = false;
    bool inChapterMenu = true;
    const UpgradeManager* lastUpgrades = nullptr;
    int currentSubFilter = 0;
    int currentTierFilter = -1;  // Tab 7 only: -1 = ALL, 0..8 = D..SSS
    int tierPhaseMode = 0;       // Tab 7 only: 0 = OVERALL, 1 = EARLY, 2 = MID, 3 = END
    int tierRoleFilter = -1;     // Tab 7 only: -1 = ALL ROLES, 0..5 = UnitRoleCat
    float tierScrollY = 0.0f;
    float tierMaxScrollY = 0.0f;
    float inspScrollY = 0.0f;
    float inspMaxScrollY = 0.0f;
    float rightDocScrollY = 0.0f;
    float rightDocMaxScrollY = 0.0f;
    float rightDocBoxY = 0.0f;
    float rightDocBoxH = 0.0f;
    bool isDraggingTierScroll = false;
    bool isDraggingRightScroll = false;
    float tierDragStartY = 0.0f;
    float tierDragStartScroll = 0.0f;
    float rightDragStartY = 0.0f;
    float rightDragStartScroll = 0.0f;

    struct CachedBioLine {
        std::string text;
        float fontSize = 12.0f;
        float stepY = 17.5f;
        Color4 color;
        bool isChapterHdr = false;
    };
    int cachedBioTab = -1, cachedBioSel = -1, cachedBioFilter = -1, cachedBioPhase = -1;
    bool cachedBioUnl = false;
    float cachedBioW = -1.0f;
    std::vector<CachedBioLine> cachedBioLines;
    float cachedBioTotalH = 0.0f;

    int cachedInspTab = -1, cachedInspSel = -1, cachedInspFilter = -1, cachedInspPhase = -1, cachedInspRole = -1, cachedInspTier = -2;
    bool cachedInspUnl = false;
    float cachedInspW = -1.0f;
    std::vector<CachedBioLine> cachedInspLines;
    float cachedInspTotalH = 0.0f;
    std::unordered_map<uint64_t, GLuint> tierThumbCache;
    mutable int cachedFiltTab = -1, cachedFiltSub = -1, cachedFiltTier = -2, cachedFiltPhase = -1, cachedFiltRole = -2;
    mutable uint64_t cachedFiltSig = 0;
    mutable std::vector<size_t> cachedFiltVec;
    int selectedIndex = 0;       // Index inside filteredEntries
    int rosterScrollRow = 0;
    float modelRotationY = -86.0f;
    float modelRotationX = 0.0f;
    float modelZoom = 1.0f;
    bool isDragging = false;
    int lastMouseX = 0;
    int lastMouseY = 0;
    int hoverMouseX = 0;
    int hoverMouseY = 0;
    bool pendingFlipSfx = false;
    float codexWaitTimer = 0.0f;
    int   codexGachaAct = -1;
    float codexGachaTimer = 0.0f;
    float prevRenderAnimTime = -1.0f;
    int pendingCodexVoice = 0;
    float codexVoiceCooldown = 0.0f;

    bool consumeFlipSfx() {
        bool v = pendingFlipSfx;
        pendingFlipSfx = false;
        return v;
    }

    int consumeCodexVoice() {
        int v = pendingCodexVoice;
        pendingCodexVoice = 0;
        return v;
    }

    void openCodexHome() {
        standaloneTierMode = false;
        inChapterMenu = true;
        if (currentTab < 0 || currentTab >= 7) currentTab = 0;
        isDragging = false;
        isDraggingTierScroll = false;
        isDraggingRightScroll = false;
    }

    std::vector<TomeEntry> soldiers;
    std::vector<TomeEntry> generals;
    std::vector<TomeEntry> shopItems;
    std::vector<TomeEntry> undead;
    std::vector<TomeEntry> vampires;
    std::vector<TomeEntry> bosses;
    std::vector<TomeEntry> ultimates;
    std::vector<TomeEntry> tierList;

    struct BookLayout {
        float coverX, coverY, coverW, coverH;
        float pageTopY, pageBottomY;
        float leftPageX, leftPageW, spineX, rightPageX, rightPageW;
        float vpBoxX, vpBoxY, vpBoxW, vpBoxH;
        float filterY, filterH;
        float tierFilterY, tierFilterH;
        float rosterX, rosterY, rosterW, rosterH;
        float colW, colGap, rowH, rowGap;
        int gridCols, visibleRows;
        float footerY;
    };

    const std::vector<TomeEntry>& getChapterList(int tab) const {
        switch (tab) {
            case 0: return soldiers;
            case 1: return generals;
            case 2: return shopItems;
            case 3: return undead;
            case 4: return vampires;
            case 5: return bosses;
            case 6: return ultimates;
            case 7: return tierList;
            default: return ultimates;
        }
    }

    const std::vector<size_t>& getFilteredIndices(const UpgradeManager* upgrades = nullptr) const {
        const UpgradeManager* upg = upgrades ? upgrades : lastUpgrades;
        uint64_t uSig = (currentTab == 1 && upg) ? upg->getUnlockStateSignature() : 0ULL;
        if (cachedFiltTab == currentTab && cachedFiltSub == currentSubFilter &&
            cachedFiltTier == currentTierFilter && cachedFiltPhase == tierPhaseMode &&
            cachedFiltRole == tierRoleFilter && cachedFiltSig == uSig) {
            return cachedFiltVec;
        }
        const auto& src = getChapterList(currentTab);
        std::vector<size_t> out;
        out.reserve(src.size());
        for (size_t i = 0; i < src.size(); i++) {
            if (currentTab == 7) {
                int fKind = GetUnitFactionKind(src[i].type);
                bool factionOk = (currentSubFilter == 0) ||
                                 (currentSubFilter == 1 && fKind == 0) ||
                                 (currentSubFilter == 2 && fKind == 1) ||
                                 (currentSubFilter == 3 && fKind == 2);
                int rCat = static_cast<int>(GetUnitKuroRoleInfo(src[i].type).category);
                bool roleOk = (tierRoleFilter < 0) || (rCat == tierRoleFilter);
                int tr = static_cast<int>(GetUnitTierRankForPhase(src[i].type, tierPhaseMode, src[i].variantBossMode));
                bool tierOk = (currentTierFilter < 0) || (tr == currentTierFilter);
                if (factionOk && roleOk && tierOk) out.push_back(i);
                continue;
            }
            if (currentTab == 1) {
                bool genOwned = (upg != nullptr) && upg->isGeneralUnlocked(src[i].type);
                if (currentSubFilter == 0) out.push_back(i);
                else if (currentSubFilter == 1) { if (genOwned) out.push_back(i); }
                else if (currentSubFilter == 2) { if (!genOwned) out.push_back(i); }
                else if (currentSubFilter == 3) { if (src[i].subFilterKey == 1) out.push_back(i); }
                else if (currentSubFilter == 4) { if (src[i].subFilterKey == 2) out.push_back(i); }
                continue;
            }
            if (currentSubFilter == 0) {
                out.push_back(i);
            } else if (currentTab == 0 && currentSubFilter == 5) {
                if (IsWuVillageUnit(src[i].type)) out.push_back(i);
            } else if (currentTab == 3 && currentSubFilter == 4) {
                if (src[i].type >= UnitType::UndeadWuWeakestJiangshi && src[i].type <= UnitType::UndeadWuAncestralGeneral) {
                    out.push_back(i);
                }
            } else if (src[i].subFilterKey == currentSubFilter) {
                out.push_back(i);
            }
        }
        if (out.empty() && !src.empty() && currentTab != 1 && currentTab != 7) {
            for (size_t i = 0; i < src.size(); i++) out.push_back(i);
        }
        cachedFiltTab = currentTab;
        cachedFiltSub = currentSubFilter;
        cachedFiltTier = currentTierFilter;
        cachedFiltPhase = tierPhaseMode;
        cachedFiltRole = tierRoleFilter;
        cachedFiltSig = uSig;
        cachedFiltVec = std::move(out);
        return cachedFiltVec;
    }

    static bool isEntryUnlocked(const TomeEntry& entry, const UpgradeManager& upgrades) {
        if (entry.sourceKind == 0) return true; // Undead, Vampires & Bosses are always studyable in Bestiary
        if (entry.sourceKind == 2) return upgrades.isGeneralUnlocked(entry.type);
        if (entry.sourceKind == 3 || entry.sourceKind == 4) {
            for (const auto& s : g_skins.skins) {
                if (s.id == entry.skinItemId) {
                    if (entry.sourceKind == 3) {
                        return g_skins.isMilestoneStocked(s, upgrades.maxUnlockedStage);
                    }
                    return s.isOwned || (s.milestoneStage > 0 && g_skins.isMilestoneStocked(s, upgrades.maxUnlockedStage));
                }
            }
            return false;
        }
        // SourceKind == 1 (Soldier)
        return upgrades.isSupportUnlocked(entry.type);
    }

    BookLayout computeBookLayout(int screenW, int screenH) const {
        BookLayout B{};
        B.coverX = 24.0f;
        B.coverY = 18.0f;
        B.coverW = (float)screenW - 48.0f;
        B.coverH = (float)screenH - 34.0f;

        B.pageTopY = B.coverY + 54.0f;
        B.pageBottomY = B.coverY + B.coverH - 18.0f;
        B.spineX = B.coverX + B.coverW * 0.44f;

        B.leftPageX = B.coverX + 20.0f;
        B.leftPageW = (B.spineX - 12.0f) - B.leftPageX;
        B.rightPageX = B.spineX + 14.0f;
        B.rightPageW = (B.coverX + B.coverW - 20.0f) - B.rightPageX;

        // Left Page: Royal Almanac Card Grid
        B.filterY = B.pageTopY + 32.0f;
        B.filterH = 22.0f;
        B.tierFilterY = B.filterY + B.filterH + 5.0f;
        B.tierFilterH = 20.0f;
        B.footerY = B.pageBottomY - 28.0f;

        B.rosterX = B.leftPageX + 14.0f;
        B.rosterY = (currentTab == 7) ? (B.tierFilterY + B.tierFilterH + 8.0f) : (B.filterY + B.filterH + 10.0f);
        B.rosterW = B.leftPageW - 38.0f; // Reserve right margin for brass parchment scrollbar
        B.rosterH = std::max(120.0f, B.footerY - B.rosterY - 8.0f);

        B.gridCols = (B.rosterW >= 430.0f) ? 4 : 3;
        B.colGap = 8.0f;
        B.rowGap = 8.0f;
        B.colW = (B.rosterW - B.colGap * (float)(B.gridCols - 1)) / (float)B.gridCols;
        B.rowH = std::clamp(B.colW * 0.88f, 76.0f, 108.0f);
        B.visibleRows = std::max(2, (int)((B.rosterH + B.rowGap) / (B.rowH + B.rowGap)));

        // Right Page Top: Live 3D Character Diorama Showcase (balanced to leave ample comfortable reading room!)
        B.vpBoxX = B.rightPageX + 14.0f;
        B.vpBoxW = B.rightPageW - 28.0f;
        B.vpBoxY = B.pageTopY + 10.0f;
        float rightInnerH = B.pageBottomY - B.vpBoxY - 30.0f;
        B.vpBoxH = std::clamp(rightInnerH * 0.40f, 205.0f, 270.0f);
        return B;
    }

    struct TierBoardGeom {
        float outerX, outerY, outerW, outerH;
        float boardX, boardY, boardW, boardH;
        float factionY, factionH;
        float phaseY, phaseH;
        float roleY, roleH;
        float tierChipY, tierChipH;
        float rowsX, rowsY, rowsW, rowsH;
        float footerY;
        float labelW;
        float tileW, tileH, tileGap;
        int colsPerLane;
        float inspX, inspY, inspW, inspH;
        float inspVpX, inspVpY, inspVpW, inspVpH;
    };

    struct TierRowBox {
        int tierIdx;
        int count;
        float y, h;
    };

    struct TierTileBox {
        size_t filteredPos;
        float x, y, w, h;
    };

    struct TierBoardData {
        std::vector<TierRowBox> rows;
        std::vector<TierTileBox> tiles;
        float totalContentH = 0.0f;
    };

    static uint64_t makeTierThumbKey(const TomeEntry& e) {
        if (e.sourceKind >= 3 && e.skinItemId > 0) {
            return (1ULL << 56) | static_cast<uint64_t>(static_cast<uint32_t>(e.skinItemId));
        }
        return (static_cast<uint64_t>(static_cast<uint32_t>(e.type)) << 8) |
               static_cast<uint64_t>(e.variantBossMode & 0xFF);
    }

    static Color4 getTierMakerRowColor(TierRank r) {
        switch (r) {
            case TierRank::SSS:   return Color4(1.00f, 0.24f, 0.42f, 1.0f); // Radiant Ruby
            case TierRank::SS:    return Color4(0.98f, 0.40f, 0.38f, 1.0f); // Crimson Coral
            case TierRank::SPlus: return Color4(1.00f, 0.56f, 0.26f, 1.0f); // Flame Orange
            case TierRank::S:     return Color4(1.00f, 0.74f, 0.22f, 1.0f); // Amber Gold
            case TierRank::APlus: return Color4(0.98f, 0.88f, 0.26f, 1.0f); // Sunny Yellow
            case TierRank::A:     return Color4(0.62f, 0.88f, 0.28f, 1.0f); // Fresh Lime
            case TierRank::B:     return Color4(0.24f, 0.82f, 0.92f, 1.0f); // Cyan Teal
            case TierRank::C:     return Color4(0.38f, 0.62f, 0.98f, 1.0f); // Sky Blue
            case TierRank::D:     return Color4(0.60f, 0.66f, 0.74f, 1.0f); // Cool Slate
            default:              return Color4(0.60f, 0.66f, 0.74f, 1.0f);
        }
    }

    TierBoardGeom computeTierBoardGeom(int screenW, int screenH) const {
        TierBoardGeom G{};
        if (standaloneTierMode) {
            G.outerX = 14.0f;
            G.outerY = 56.0f;
            G.outerW = std::max(600.0f, (float)screenW - 28.0f);
            G.outerH = std::max(400.0f, (float)screenH - 68.0f);

            G.boardX = G.outerX + 4.0f;
            G.boardY = G.outerY + 4.0f;
            G.boardW = std::floor(G.outerW * 0.680f);
            G.boardH = G.outerH - 8.0f;
        } else {
            BookLayout B = computeBookLayout(screenW, screenH);
            G.outerX = B.coverX + 14.0f;
            G.outerY = B.pageTopY - 2.0f;
            G.outerW = B.coverW - 28.0f;
            G.outerH = B.pageBottomY - B.pageTopY + 8.0f;

            G.boardX = G.outerX + 10.0f;
            G.boardY = G.outerY + 8.0f;
            G.boardW = std::floor(G.outerW * 0.610f);
            G.boardH = G.outerH - 16.0f;
        }

        G.factionY = G.boardY + 25.0f;
        G.factionH = 22.0f;
        G.phaseY = G.factionY + G.factionH + 4.0f;
        G.phaseH = 20.0f;
        G.roleY = G.phaseY + G.phaseH + 4.0f;
        G.roleH = 20.0f;
        G.tierChipY = G.roleY + G.roleH + 4.0f;
        G.tierChipH = 20.0f;

        G.footerY = G.boardY + G.boardH - 28.0f;
        G.rowsX = G.boardX + 4.0f;
        G.rowsY = G.tierChipY + G.tierChipH + 6.0f;
        G.rowsW = G.boardW - 20.0f; // Reserve 12px for scrollbar
        G.rowsH = std::max(140.0f, G.footerY - G.rowsY - 6.0f);

        G.labelW = standaloneTierMode ? 68.0f : 60.0f;
        G.tileW = standaloneTierMode ? 84.0f : 68.0f;
        G.tileH = standaloneTierMode ? 98.0f : 78.0f;
        G.tileGap = standaloneTierMode ? 6.0f : 5.0f;
        float laneInnerW = std::max(120.0f, G.rowsW - G.labelW - 14.0f);
        G.colsPerLane = std::max(3, (int)((laneInnerW + G.tileGap) / (G.tileW + G.tileGap)));

        G.inspX = G.boardX + G.boardW + 12.0f;
        G.inspY = G.boardY;
        G.inspW = (G.outerX + G.outerW - 6.0f) - G.inspX;
        G.inspH = G.boardH;

        G.inspVpX = G.inspX + 12.0f;
        G.inspVpY = G.inspY + 10.0f;
        G.inspVpW = G.inspW - 24.0f;
        G.inspVpH = std::clamp(G.inspH * 0.42f, 220.0f, 300.0f);
        return G;
    }

    TierBoardData buildTierBoardData(const TierBoardGeom& G, const std::vector<size_t>& filtered) const {
        TierBoardData data;
        std::vector<size_t> buckets[9];
        for (size_t fp = 0; fp < filtered.size(); fp++) {
            const TomeEntry& e = tierList[filtered[fp]];
            int tr = std::clamp(static_cast<int>(GetUnitTierRankForPhase(e.type, tierPhaseMode, e.variantBossMode)), 0, 8);
            buckets[tr].push_back(fp);
        }

        float curY = G.rowsY;
        float laneStartX = G.rowsX + G.labelW + 8.0f;
        for (int tr = 8; tr >= 0; tr--) {
            if (buckets[tr].empty()) continue;
            // Group characters inside each Tier row by Tactical Role so users clearly see which Role sits in each Tier
            std::stable_sort(buckets[tr].begin(), buckets[tr].end(), [&](size_t a, size_t b) {
                int rA = static_cast<int>(GetUnitKuroRoleInfo(tierList[filtered[a]].type).category);
                int rB = static_cast<int>(GetUnitKuroRoleInfo(tierList[filtered[b]].type).category);
                return rA < rB;
            });
            int cnt = (int)buckets[tr].size();
            int subRows = std::max(1, (cnt + G.colsPerLane - 1) / G.colsPerLane);
            float rowH = std::max(G.tileH + 12.0f, (float)subRows * G.tileH + (float)(subRows - 1) * G.tileGap + 12.0f);
            data.rows.push_back({ tr, cnt, curY, rowH });

            for (int k = 0; k < cnt; k++) {
                int r = k / G.colsPerLane;
                int c = k % G.colsPerLane;
                float tx = laneStartX + (float)c * (G.tileW + G.tileGap);
                float ty = curY + 6.0f + (float)r * (G.tileH + G.tileGap);
                data.tiles.push_back({ buckets[tr][k], tx, ty, G.tileW, G.tileH });
            }
            curY += rowH + 4.0f;
        }
        data.totalContentH = std::max(0.0f, curY - G.rowsY);
        return data;
    }

    GLuint bakeSingleTierThumb(int screenW, int screenH, const TomeEntry& entry, float animTime) {
        if (IsGeneralUnitType(entry.type) && !(entry.sourceKind >= 3 && entry.skinItemId > 0)) {
            return AvatarLoader::getOrBakeGeneralPortraitTexture(entry.type, screenW, screenH, true);
        }
        if (!(entry.sourceKind >= 3 && entry.skinItemId > 0)) {
            if (GLuint customTex = AvatarLoader::getOrLoadCustomAvatarTexture(entry.type)) {
                return customTex;
            }
        }
        const int sz = 80;
        if (screenW < sz || screenH < sz) return 0;
        int fKind = GetUnitFactionKind(entry.type);
        glEnable(GL_SCISSOR_TEST);
        glScissor(0, screenH - sz, sz, sz);
        if (fKind == 2)      glClearColor(0.22f, 0.08f, 0.14f, 1.0f);
        else if (fKind == 1) glClearColor(0.11f, 0.14f, 0.24f, 1.0f);
        else                 glClearColor(0.18f, 0.34f, 0.50f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_SCISSOR_TEST);

        render3DAvatarInBox(screenW, screenH, entry, animTime, true, 0, 0, sz, sz, -24.0f);

        uint8_t px[sz * sz * 4];
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, screenH - sz, sz, sz, GL_RGBA, GL_UNSIGNED_BYTE, px);

        GLuint texId = 0;
        glGenTextures(1, &texId);
        glBindTexture(GL_TEXTURE_2D, texId);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, sz, sz, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
        glBindTexture(GL_TEXTURE_2D, 0);
        return texId;
    }

    static std::string makeUnlockLabel(UnitType t, const char* fallbackOverride = nullptr) {
        if (fallbackOverride) return fallbackOverride;
        int unlockSt = UpgradeManager::getTroopUnlockStage(t);
        if (unlockSt <= 1) return "Starter Troop (Stage 1-1)";
        return "Clear Stage " + FormatStageCode(unlockSt - 1);
    }

    void init() {
        soldiers.clear();
        generals.clear();
        shopItems.clear();
        undead.clear();
        vampires.clear();
        bosses.clear();
        tierList.clear();
        ultimates.clear();

        // =========================================================================
        // CHAPTER I: SOLDIERS (ALL 65 PLAYABLE DEFENDERS, SPECIALISTS & SIEGE)
        // Sub-filters: 1=Melee, 2=Ranged, 3=Support, 4=Siege/Aerial
        // =========================================================================
        soldiers.push_back({
            UnitType::Knight, "STANDARD KNIGHT", "STEADFAST CITADEL VANGUARD", "SOLDIER: MELEE INFANTRY",
            "\"FOR ALDRIC AND THE REALM! HOLD THE SHIELDWALL!\"",
            "FRONT-LINE 3-MAN SQUAD", "500 HP", "100 ARMOR (10% MIT.)", "45 PHYSICAL SLASH",
            "115 VISION / 22PX MELEE", "28 UNITS/S", "100 GOLD CR (3 KNIGHTS)",
            "SQUAD DEPLOYMENT & SHIELDWALL:\n"
            "- Deploys as an arrowhead formation of 3 Citadel Knights per card.\n"
            "- Intercepts approaching Undead across lanes and rallies +50% ATK near Standard Bearers.\n"
            "- Veteran starter infantry unlocked at Stage 1-1.",
            "The indomitable backbone of Aldric's Citadel garrison. Forged steel plate and heater shields\n"
            "emblazoned with the golden lion hold the gatehouse plaza while support crews deploy.",
            1, "Starter Troop (Stage 1-1)", 1, 1
        });

        for (const auto& usp : GetUltimateTroopSpecs()) {
            int subFilter = (usp.category == CardCategory::Ranged) ? 2 : (usp.isFlying ? 4 : 1);
            int mitPct = (int)std::min(95.0f, usp.armor * 0.1f);
            std::string hpStr = formatCurrency((int)usp.maxHp) + " HP";
            std::string armStr = std::to_string((int)usp.armor) + " ARMOR (" + std::to_string(mitPct) + "% MIT.)";
            std::string dmgStr = formatCurrency((int)usp.damage) + " DMG (" + std::to_string((int)std::lround(usp.attackSpeed * 100.0f) / 100) + "S)";
            char spdBuf[48];
            std::snprintf(spdBuf, sizeof(spdBuf), "%.0f U/S | 10-15S SKILL", usp.moveSpeed);
            std::string costStr = formatCurrency(usp.goldCost) + "G + " + std::to_string(usp.sacrificeCount) + "x " + usp.sacBaseName;
            std::string specialStr =
                "DETAILED ULTIMATE DOSSIER (STAGE " + FormatStageCode(usp.unlockStage) + " MILESTONE):\n"
                "- ASCENSION SCALE: " + std::string(usp.statScaleNote) + " | 70% Blast Resistance.\n"
                "- SAME-TYPE SACRIFICE RITUAL: Unlocks ONLY after clearing Stage " + FormatStageCode(usp.unlockStage) + ". Requires "
                + formatCurrency(usp.goldCost) + "G + sacrificing " + std::to_string(usp.sacrificeCount) + " living " + usp.sacBaseName
                + " on the battlefield (= 1 Ultimate Champion). Blocked if <" + std::to_string(usp.sacrificeCount) + " on field!\n"
                "- SKILL I (10-15s) SOVEREIGN CATACLYSM: " + formatCurrency((int)usp.skill1EnemyDmg)
                + " AoE DMG (88u) + Knockback + 1.2s Stun | Allies (90u): +" + formatCurrency((int)usp.skill1AllyHeal)
                + " Heal (w/ " + std::to_string((int)usp.skill1AllyDmg) + " friendly shockwave -> strong net heal!).\n"
                "- SKILL II (10-15s) IMPERIAL AEGIS NOVA: " + formatCurrency((int)usp.skill2EnemyDmg)
                + " AoE DMG (95u) | +" + formatCurrency((int)usp.skill2AllyHeal) + " Self & Ally Heal (w/ "
                + std::to_string((int)usp.skill2AllyDmg) + " friendly recoil) + +150 Armor & +35% ATK (6.0s)!";
            ultimates.push_back({
                usp.type, usp.fullTitle, usp.roleSubtitle, "CHAPTER VII: MYTHIC ULTIMATE",
                usp.quote,
                "DUAL AOE DMG + ALLY HEAL", hpStr, armStr, dmgStr,
                std::to_string((int)usp.vision) + " VIS / " + std::to_string((int)usp.range) + " REACH",
                spdBuf, costStr, specialStr, usp.lore,
                usp.unlockStage + 1, "Clear Stage " + FormatStageCode(usp.unlockStage) + " ONLY", subFilter, 1
            });
        }

        soldiers.push_back({
            UnitType::ArcaneAirship, "ARCANE HARVEST BALLOON", "AERIAL SKY-MINER GONDOLA", "SOLDIER: AERIAL ECONOMY",
            "\"FLY OVER RIVERS AND BONES - EXTRACT GOLD STRAIGHT FROM THE CLOUDS!\"",
            "AERIAL 220G SKY-MINER", "750 HP", "140 ARMOR", "0 DMG (NON-COMBAT SKY-MINER)",
            "75 VISION / SKY BEAM", "30 UNITS/S (FLYING)", "220 GOLD CR",
            "AERIAL ARCANE EXTRACTION:\n"
            "- Levitates at high altitude (32u), flying directly over rivers, walls & ground traffic.\n"
            "- Projects an arcane beam (+55 ore / 0.70s -> 220G load) & drops gold into Castle Vault.\n"
            "- Unlocks automatically after Stage 1-3 or early via Citadel Exchange (200 CR).",
            "Enchanted sapphire sky-balloons commissioned by Lord Aldric so royal harvesters soar above\n"
            "congested siege bridges and extract deep-vein gold swiftly from above.",
            UpgradeManager::getTroopUnlockStage(UnitType::ArcaneAirship), "Clear 1-3 or Buy Contract (200 CR)", 4, 1
        });

        soldiers.push_back({
            UnitType::Miner, "ROYAL GOLD MINER", "TREASURY EXPEDITION DELVER", "SOLDIER: ECONOMIC SUPPORT",
            "\"GOLD IN THE EARTH, STEEL ON THE RAMPARTS!\"",
            "ORE HARVEST & LOGISTICS", "420 HP", "75 ARMOR", "0 DMG (NON-COMBAT)",
            "45 VISION / 22U MINE", "15 UNITS/S", "80 GOLD CR",
            "MINERAL VEIN HAULING:\n"
            "- Marches quickly to gold veins across the forecourt to mine raw ore chunks.\n"
            "- Carries up to 80 ore (4 swings) back inside the Castle Gate for instant Gold.\n"
            "- Speed boosted +35% inside a Royal Mint Steward's aura!",
            "Appointed by Guildmaster Grim Ironbeard from the Iron Crags Guilds. Equipped with pickaxes\n"
            "and reinforced rucksacks, Miners keep the Kingdom treasury overflowing during long sieges.",
            UpgradeManager::getTroopUnlockStage(UnitType::Miner), makeUnlockLabel(UnitType::Miner), 3, 1
        });

        soldiers.push_back({
            UnitType::GoldCaravan, "DWARVEN GOLD CARAVAN", "HEAVY ARMORED ORE WAGON", "SOLDIER: ECONOMIC HAULER",
            "\"STEEL WHEELS ROLL EVEN THROUGH ARROWS!\"",
            "180G HEAVY CONVOY", "900 HP", "200 ARMOR (20% MIT.)", "0 DMG (ARMORED CART)",
            "45 VISION / 22U MINE", "24 UNITS/S", "180 GOLD CR",
            "HIGH-CAPACITY ARMORED CONVOY:\n"
            "- Heavily plated mining cart rolling at 24 units/s across gold veins.\n"
            "- Mines +45 ore per swing and carries 180 Gold per trip inside Castle Gates!\n"
            "- Unlocks automatically after Stage 1-5 or early via Citadel Exchange (250 CR).",
            "Forged in the Royal Foundry to replace vulnerable foot miners during mid- and late-campaign sieges.",
            UpgradeManager::getTroopUnlockStage(UnitType::GoldCaravan), "Clear 1-5 or Buy Contract (250 CR)", 3, 1
        });

        soldiers.push_back({
            UnitType::TreasuryMint, "ROYAL MINT STEWARD", "SOVEREIGN ALCHEMICAL TREASURER", "SOLDIER: PASSIVE GOLD & HASTE",
            "\"EVERY SECOND, NEW SOVEREIGN GOLD IS MINTED FOR THE CROWN!\"",
            "+95G / 6S + +35% HASTE", "1,100 HP", "200 ARMOR", "55 GILDED BOLT (180U)",
            "200 VISION / 220U AURA", "20 UNITS/S", "260 GOLD CR",
            "PHILOSOPHER'S CRUCIBLE & HAULER HASTE:\n"
            "- Generates +95 Gold CR every 6.0 seconds safely behind the frontline.\n"
            "- Accelerates nearby Miners & Gold Caravans by +35% speed within 220u!\n"
            "- Unlocks automatically after Stage 1-10 or early via Citadel Exchange (450 CR).",
            "High stewards of the Crown Exchequer bearing portable philosopher crucibles through 100-stage campaigns.",
            UpgradeManager::getTroopUnlockStage(UnitType::TreasuryMint), "Clear 1-10 or Buy Contract (450 CR)", 3, 1
        });

        soldiers.push_back({
            UnitType::HeavyKnight, "HEAVY BULWARK KNIGHT", "INDOMITABLE TITAN DEFENDER", "SOLDIER: HEAVY MELEE TANK",
            "\"NONE SHALL PASS. NO BLADE SHALL PIERCE THIS STEEL.\"",
            "ULTRA-HEAVY ARMORED TANK", "10,000 HP", "500 ARMOR (50% MIT.)", "90 CRUSHING POLEAXE",
            "180 VISION / 22PX MELEE", "15 UNITS/S", "90 GOLD CR",
            "TITAN BULWARK DOCTRINE:\n"
            "- Colossal 10,000 HP wall with 500 Armor cutting incoming physical damage in half.\n"
            "- Anchors chokepoints against Bosses, Juggernauts, and Dread Cavalry charges.",
            "Clad in interlocking Gothic plate with an iron tower pavise shield, a single Heavy Bulwark\n"
            "can stall an entire wave of undead horrors long enough for artillery to level the field.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeavyKnight), makeUnlockLabel(UnitType::HeavyKnight), 1, 1
        });

        soldiers.push_back({
            UnitType::ColossusCyclops, "20M IRON CYCLOPS", "1-USE ACT V WAR-TITAN", "SOLDIER: 1-USE CATACLYSM TITAN",
            "\"ONE SINGLE EYE SEES THE HORDE - ONE SINGLE STRIKE ERASES THEM ALL!\"",
            "20M 1-USE | 10B + KNOCKBACK", "500,000 HP", "900 ARMOR (90% MIT.)", "10,000,000,000 (10B) SWEEP",
            "GLOBAL HUNT / 220U WIPE", "28 UNITS/S", "10,000G | 600S COOLDOWN",
            "SINGLE-USE 5-1+ APOCALYPSE CLEAVER:\n"
            "- Towering 20-meter (100u) horned bronze Cyclops available strictly from Stage 5-1+ onward.\n"
            "- Costs 10,000 Gold per deploy with a massive 600-second summon cooldown.\n"
            "- Strikes ONCE in a 220u shockwave dealing 10 Billion damage, knocking back nearby allies, and immediately departs!",
            "Awakened beneath Act V's obsidian citadels for one earth-shattering blow before striding back into the abyss.",
            UpgradeManager::getTroopUnlockStage(UnitType::ColossusCyclops), "Stage 5-1+ ONLY (10,000G / 600s CD)", 4, 1
        });

        soldiers.push_back({
            UnitType::ExplosiveBarrel, "VOLATILE POWDER KEG", "ALCHEMICAL BLACK POWDER TRAP", "SOLDIER: SIEGE DEMOLITION",
            "\"LIGHT THE SIZZLING FUSE AND CLEAR ALL ALLIES!\"",
            "LOBBED 35M EXPLOSIVE KEG", "200 HP", "0 ARMOR", "2,000 EXPLOSIVE AOE",
            "35M (175U) BLAST / 45S CD", "STATIONARY TRAP", "45 GOLD CR",
            "BALLISTIC 35M KEG DETONATION:\n"
            "- Hurled from fortress ramparts (45s recharge cooldown to prevent spam).\n"
            "- Detonates in a colossal 35m (175u) AoE for 2,000 blast damage!\n"
            "- WARNING: Friendly Fire! Allied soldiers caught inside the 35m blast radius take full explosion damage and can die.",
            "Constructed from aged oak staves packed with volatile black powder, powder kegs\n"
            "obliterate entire undead columns—and any careless allies standing too close.",
            UpgradeManager::getTroopUnlockStage(UnitType::ExplosiveBarrel), makeUnlockLabel(UnitType::ExplosiveBarrel), 4, 1
        });

        soldiers.push_back({
            UnitType::IceMage, "FROST ARCHMAGE", "HIGH GLACIAL CRYOMANCER", "SOLDIER: RANGED CONTROL",
            "\"LET WINTER'S CHILL FREEZE THEIR ROTTED MARROW.\"",
            "RANGED SLOW CRYOMANCER", "320 HP", "40 ARMOR (4% MIT.)", "40 FROST MAGIC",
            "240 VISION / 220PX RANGE", "20 UNITS/S", "165 GOLD CR",
            "DEEP FREEZE SHARDS:\n"
            "- Launches chilled crystal bolts that cut enemy move & attack speed for 4.0s.\n"
            "- Hard-counters fast Ghoul Sprinters and Mounted Dread Knights.",
            "Mages of the Northern Boreal Spire who conjure jagged permafrost crystals straight from thin air.",
            UpgradeManager::getTroopUnlockStage(UnitType::IceMage), makeUnlockLabel(UnitType::IceMage), 2, 1
        });

        soldiers.push_back({
            UnitType::Pyromancer, "ALCHEMICAL PYROMANCER", "GREEK FIRE ARTIFICER", "SOLDIER: RANGED AOE MAGE",
            "\"ASHES TO ASHES, LIQUID FLAME CLEANSE THE NIGHT!\"",
            "RANGED NAPHTHA SPLASH", "400 HP", "40 ARMOR (4% MIT.)", "65 GREEK FIRE AOE",
            "260 VISION / 220PX RANGE", "20 UNITS/S", "155 GOLD CR",
            "LIQUID FIRE AMPULES:\n"
            "- Hurls pressurized Greek Fire orbs detonating in 45u flaming clusters.\n"
            "- Leaves burning cinders that melt swarming Undead infantry & Bat Stalkers.",
            "Wielding dragon-headed brass staves and sulfur flasks, Citadel Pyromancers clear massed hordes\n"
            "well before they reach outer gatehouse defenses.",
            UpgradeManager::getTroopUnlockStage(UnitType::Pyromancer), makeUnlockLabel(UnitType::Pyromancer), 2, 1
        });

        soldiers.push_back({
            UnitType::Paladin, "HOLY PALADIN", "CRUSADING SACRED VANGUARD", "SOLDIER: MELEE HEALER",
            "\"THE SACRED FLAME SANCTIFIES THIS SOIL!\"",
            "FRONTLINE SMITER & HEALER", "650 HP", "180 ARMOR (18% MIT.)", "55 HOLY HAMMER",
            "180 VISION / 26PX MELEE", "24 UNITS/S", "160 GOLD CR",
            "CONSECRATED RADIANCE:\n"
            "- Every 3.5s pulses a 110px golden halo healing nearby allies and scorching Undead.\n"
            "- Anchors mid-game frontlines with heavy plate armor and sustained sustain.",
            "Templar crusaders blessed inside the High Cathedral of Dawn, marching with two-handed runic mauls.",
            UpgradeManager::getTroopUnlockStage(UnitType::Paladin), makeUnlockLabel(UnitType::Paladin), 1, 1
        });

        soldiers.push_back({
            UnitType::StandardBearer, "ROYAL STANDARD BEARER", "INSPIRING WAR-HERALD", "SOLDIER: MORALE SUPPORT",
            "\"HOLD HIGH THE LION CREST! VICTORY OR VALHALLA!\"",
            "ARMY +50% ATK AURA", "520 HP", "120 ARMOR (12% MIT.)", "35 PHYSICAL",
            "100 VISION / 27PX MELEE", "26 UNITS/S", "130 GOLD CR",
            "ROYAL LION BANNER:\n"
            "- Projects a constant war-banner aura granting +50% Attack Damage & +25% Speed.\n"
            "- Pairs effortlessly behind Knights, Halberdiers, and Heavy Knights.",
            "Standard Bearers hoist the gold-and-crimson Lion Silk of Aldric's Kingdom above the battle haze.",
            UpgradeManager::getTroopUnlockStage(UnitType::StandardBearer), makeUnlockLabel(UnitType::StandardBearer), 3, 1
        });

        soldiers.push_back({
            UnitType::Cannonball, "SIEGE ARTILLERY CREW", "FORTRESS BOMBARD CANNONADE", "SOLDIER: SIEGE ARTILLERY",
            "\"LIGHT THE MATCHLOCK! SHATTER THEIR BATTALIONS!\"",
            "GLOBAL LONG-RANGE BARRAGE", "WALL BATTERY", "INVULNERABLE RAMPART", "HEAVY CANNONBALL AOE",
            "UNLIMITED TARGETING", "FORTRESS MOUNT", "150 GOLD CR",
            "HEAVY IRON BOMBARDMENT:\n"
            "- Wall artillery loaders haul & fire massive cast-iron cannonballs anywhere across the map.\n"
            "- Obliterates packed necromancer nests, catapult lines, and clustered waves.",
            "Cast in Lord Grim's foundry and mounted along upper fortress parapets, Siege Artillery delivers\n"
            "thunderous long-range iron shells on manual command.",
            UpgradeManager::getTroopUnlockStage(UnitType::Cannonball), makeUnlockLabel(UnitType::Cannonball), 4, 1
        });

        soldiers.push_back({
            UnitType::MountedKnight, "MOUNTED CAVALRY", "ROYAL WARHORSE VANGUARD", "SOLDIER: HEAVY CAVALRY",
            "\"LANCES COUCHED! CHARGE FOR THE REALM!\"",
            "HIGH-SPEED FLANK CHARGER", "850 HP", "150 ARMOR (15% MIT.)", "55 LANCE THRUST",
            "220 VISION / 24PX MELEE", "46 UNITS/S", "200 GOLD CR",
            "THUNDERING LANCE IMPACT:\n"
            "- Charges across lanes at 46 units/s to plug sudden gatehouse breaches.\n"
            "- Crushes Skeletal Archers & Lich Acolytes before ranged fire stacks up.",
            "Armored destriers barded in royal cobalt cloth carrying Kingdom knights into rapid counter-charges.",
            UpgradeManager::getTroopUnlockStage(UnitType::MountedKnight), makeUnlockLabel(UnitType::MountedKnight), 1, 1
        });

        soldiers.push_back({
            UnitType::Assassin, "SHADOW INFILTRATOR", "SILENT VIP EXECUTIONER", "SOLDIER: MELEE ASSASSIN",
            "\"FROM THE SHADOWS BEYOND DEATH, STRIKE TRUE.\"",
            "HIGH-BURST VIP SLAYER", "450 HP", "80 ARMOR (8% MIT.)", "650 EXECUTION CRIT",
            "120 VISION / 25PX MELEE", "44 UNITS/S", "155 GOLD CR",
            "SHADOW STEP & EVASION:\n"
            "- Blazes across the field at 44 units/s and executes priority targets for 650 DMG.\n"
            "- Evades lethal strikes via nocturnal shadow-step dodging.",
            "Clandestine royal bladesmen wielding twin Damascus daggers to silence Necromancers & Snipers.",
            UpgradeManager::getTroopUnlockStage(UnitType::Assassin), makeUnlockLabel(UnitType::Assassin), 1, 1
        });

        soldiers.push_back({
            UnitType::BattleMedic, "COMBAT FIELD MEDIC", "RESTORATIVE SPLASH DOCTOR", "SOLDIER: AOE HEALER",
            "\"KEEP FIGHTING! THESE TONICS WILL STITCH YOUR WOUNDS!\"",
            "AOE ELIXIR SPLASH HEAL", "420 HP", "60 ARMOR", "20 (+140 HP SPLASH)",
            "160 VISION / 100U THROW", "24 UNITS/S", "95 GOLD CR",
            "FIELD TRIAGE FLASKS:\n"
            "- Throws restorative splash elixirs every 3.5s mending multiple frontliners at once.\n"
            "- Ideal paired with dense infantry clusters.",
            "Frontline field surgeons dashing beneath arrow volleys with bandoliers of amber restorative tonics.",
            UpgradeManager::getTroopUnlockStage(UnitType::BattleMedic), makeUnlockLabel(UnitType::BattleMedic), 3, 1
        });

        soldiers.push_back({
            UnitType::Priest, "HOLY LIGHT PRIEST", "SANCTUARY LIGHT HEALER", "SOLDIER: SINGLE-TARGET HEALER",
            "\"MAY HEAVEN'S LIGHT MEND EVERY FALLEN BROTHER.\"",
            "HIGH-RATE SINGLE HEALER", "380 HP", "50 ARMOR", "15 (+65 HP / 1.8S)",
            "180 VISION / 110U HEAL", "22 UNITS/S", "110 GOLD CR",
            "BENEDICTION LIGHT BEAM:\n"
            "- Locks onto the lowest-HP ally and channels radiant mending beams every 1.8s.\n"
            "- Early hire available in Armory Contracts (450 CR) or Stage 1-14.",
            "Cathedral clerics consecrated to keep Heavy Bulwarks and Generals standing against relentless odds.",
            UpgradeManager::getTroopUnlockStage(UnitType::Priest), "Clear 1-14 or Buy Contract (450 CR)", 3, 1
        });

        soldiers.push_back({
            UnitType::ShieldSmith, "RUNESMITH ENCHANTER", "FORTRESS ARTISAN ENGINEER", "SOLDIER: ARMOR & WALL SUPPORT",
            "\"TEMPERED RUNEPLATES NEVER YIELD TO DECAY!\"",
            "ARMOR BUFFER & WALL REPAIR", "700 HP", "220 ARMOR", "45 (+40 ARMOR / +60 WALL)",
            "180 VISION / 90U AURA", "20 UNITS/S", "120 GOLD CR",
            "RUNIC TEMPERING:\n"
            "- Strikes runic hammer every 4.0s granting +40 Bonus Armor and repairing Fortress Walls.\n"
            "- Early hire in Armory Contracts (600 CR) or clear Stage 1-16.",
            "Highland runic armorers forging reactive wards mid-combat right beside frontline shields.",
            UpgradeManager::getTroopUnlockStage(UnitType::ShieldSmith), "Clear 1-16 or Buy Contract (600 CR)", 3, 1
        });

        soldiers.push_back({
            UnitType::WarDrummer, "ROYAL WAR DRUMMER", "SKALD CADENCE HERALD", "SOLDIER: HASTE & ATK SUPPORT",
            "\"STRIKE THE WAR DRUMS! MATCH THE RHYTHM OF STEEL!\"",
            "+45% DMG / +35% ATK SPD", "460 HP", "80 ARMOR", "25 (+45% DMG AURA)",
            "150 VISION / 95U AURA", "24 UNITS/S", "125 GOLD CR",
            "THUNDEROUS WAR CADENCE:\n"
            "- Beats battle drums every 3.0s accelerating nearby allies' Attack Speed & Damage.\n"
            "- Unlock via Minigame 2 or clearing Stage 1-17.",
            "Royal skalds carrying iron-banded parade drums that whip regiments into tireless frenzy.",
            UpgradeManager::getTroopUnlockStage(UnitType::WarDrummer), "Clear 1-17 or Win Minigame 2", 3, 1
        });

        soldiers.push_back({
            UnitType::AegisKnight, "AEGIS GUARDIAN", "SANCTUARY DOME WARDEN", "SOLDIER: BARRIER SUPPORT",
            "\"STAND BENEATH THE SANCTUARY AEGIS!\"",
            "50% DAMAGE SHIELD DOME", "1,200 HP", "300 ARMOR", "40 (-50% DMG TAKEN AURA)",
            "180 VISION / 90U DOME", "18 UNITS/S", "165 GOLD CR",
            "CELESTIAL AEGIS DOME:\n"
            "- Projects a hard-light cyan Sanctuary Dome mitigating 50% of all incoming damage.\n"
            "- Early hire in Armory Contracts (850 CR) or clear Stage 1-18.",
            "Ancient ward-knights carrying runic Aegis kites that deflect cursed arrows and magic blasts alike.",
            UpgradeManager::getTroopUnlockStage(UnitType::AegisKnight), "Clear 1-18 or Buy Contract (850 CR)", 3, 1
        });

        soldiers.push_back({
            UnitType::Alchemist, "GRAND ALCHEMIST", "ELIXIR & ACID ARTIFICER", "SOLDIER: HYBRID HEAL & ACID",
            "\"ONE FLASK TO MEND FLESH, ONE TO DISSOLVE BONE!\"",
            "HEAL VAPOR & ACID SHRED", "390 HP", "50 ARMOR", "30 (ACID -ARMOR / +85 HP)",
            "200 VISION / 160PX RANGE", "22 UNITS/S", "140 GOLD CR",
            "DUAL REAGENT FORMULA:\n"
            "- Tosses Rejuvenation Mist to heal allies or Corrosive Acid to melt undead armor.\n"
            "- Unlock via Minigame 1 (Rolling Kegs) or clearing Stage 1-19.",
            "Master chemists from Citadel Vaults combining healing herbs and biting mineral acids.",
            UpgradeManager::getTroopUnlockStage(UnitType::Alchemist), "Clear 1-19 or Win Minigame 1", 3, 1
        });

        soldiers.push_back({
            UnitType::Bannerman, "MARCH HERALD", "SWIFT FLANKING HERALD", "SOLDIER: MOBILITY SUPPORT",
            "\"DOUBLE TIME TO THE EAST GATE!\"",
            "+50% MOVE SPEED AURA", "500 HP", "100 ARMOR", "30 (+50% SPD AURA)",
            "140 VISION / 110U AURA", "30 UNITS/S", "115 GOLD CR",
            "FORCED MARCH COMMAND:\n"
            "- Grants +50% Movement Speed and fear resistance to nearby reinforcements.\n"
            "- Essential for rushing troops across twin-gate Act II corridors.",
            "Swift couriers carrying Azure Herald pennants across Citadel avenues and battlefields.",
            UpgradeManager::getTroopUnlockStage(UnitType::Bannerman), makeUnlockLabel(UnitType::Bannerman), 3, 1
        });

        soldiers.push_back({
            UnitType::Chaplain, "EXORCIST CHAPLAIN", "TURN-UNDEAD INQUISITOR", "SOLDIER: REPEL SUPPORT",
            "\"BACK TO THE SHADOWS, ACCURSED DEAD!\"",
            "TURN UNDEAD KNOCKBACK", "540 HP", "110 ARMOR", "40 HOLY SMITE",
            "130 VISION / 105U PULSE", "22 UNITS/S", "130 GOLD CR",
            "TURN UNDEAD SHOCKWAVE:\n"
            "- Blasts necrotic packs backward while consecrating allied weapons.\n"
            "- Early hire in Armory Contracts (1,100 CR) or clear Stage 2-2.",
            "Militant Cathedral inquisitors trained to shatter undead hexes at close quarters.",
            UpgradeManager::getTroopUnlockStage(UnitType::Chaplain), "Clear 2-2 or Buy Contract (1,100 CR)", 3, 1
        });

        soldiers.push_back({
            UnitType::SupplyQuartermaster, "LOGISTICS QUARTERMASTER", "FIELD RATION & GOLD COURIER", "SOLDIER: SUPPLY SUPPORT",
            "\"FRESH PROVISIONS AND COIN FOR THE FRONT LINE!\"",
            "+75 HP RATIONS & +40G CRATE", "600 HP", "100 ARMOR", "18 (+75 HP / +40G)",
            "95 VISION / 65U DROP", "22 UNITS/S", "140 GOLD CR",
            "SUPPLY CRATE AIRDROP:\n"
            "- Mints +40 Gold directly into the treasury every 7.5 seconds.\n"
            "- Drops rations healing +75 HP & resetting ally attack cooldowns within 65u!",
            "Veteran quartermasters hauling packed chests from Citadel Market Square to exhausted lines.",
            UpgradeManager::getTroopUnlockStage(UnitType::SupplyQuartermaster), makeUnlockLabel(UnitType::SupplyQuartermaster), 3, 1
        });

        soldiers.push_back({
            UnitType::SupportThrower, "HOLY GRENADIER", "BLESSED FLASHBOMB SAPPER", "SOLDIER: HEAL & STUN SUPPORT",
            "\"SUNLIGHT IN GLASS! BLIND THE ABOMINATIONS!\"",
            "HOLY WATER STUN & HEAL", "420 HP", "60 ARMOR", "35 (+120 HP / 2.5S STUN)",
            "220 VISION / 180PX THROW", "24 UNITS/S", "135 GOLD CR",
            "CONSECRATED FLASH AMPOULE:\n"
            "- Splashes Holy Water that heals injured allies +120 HP while stunning Undead 2.5s.",
            "Sap-grenadiers armed with radiant Cathedral vials shattering Vampire & Ghoul momentum.",
            UpgradeManager::getTroopUnlockStage(UnitType::SupportThrower), makeUnlockLabel(UnitType::SupportThrower), 3, 1
        });

        soldiers.push_back({
            UnitType::SkyRider, "SKY GRIFFIN RIDER", "AERIAL KNIGHT SQUADRON", "SOLDIER: AERIAL CAVALRY",
            "\"FROM ABOVE THE CLOUDS, STRIKE LIKE THUNDER!\"",
            "FLYING RANGED LANCER", "520 HP", "60 ARMOR (FLYING)", "50 SKY JAVELIN",
            "220 VISION / 160PX AERIAL", "36 UNITS/S", "190 GOLD CR",
            "AERIAL IMMUNITY SOVEREIGNTY:\n"
            "- Soars above melee reach; only hostile archers & mages can target Sky Riders.\n"
            "- Unlock via Boutique Flying tab OR clearing Stage 2-6.",
            "Winged royal griffins bred atop Windspire Crags patrolling the skies above the moat.",
            UpgradeManager::getTroopUnlockStage(UnitType::SkyRider), "Clear 2-6 or Unlock in Boutique", 4, 1
        });

        soldiers.push_back({
            UnitType::Crossbowman, "ROYAL ARBALESTIER", "ARMOR-PIERCING MARKSMAN", "SOLDIER: RANGED PIERCER",
            "\"STEEL BOLTS CUT CLEAN THROUGH NECROTIC PLATE!\"",
            "80% ARMOR PIERCE SNIPER", "380 HP", "35 ARMOR", "85 BODKIN BOLT (80% AP)",
            "285 VISION / 270PX RANGE", "20 UNITS/S", "110 GOLD CR",
            "HEAVY CRANK ARBALEST:\n"
            "- Pierces 80% of enemy Armor; shreds Bone Shielders, Obsidian Knights & Vampires.",
            "Steel-prodded Citadel crossbows punching through shields that deflect standard arrows.",
            UpgradeManager::getTroopUnlockStage(UnitType::Crossbowman), makeUnlockLabel(UnitType::Crossbowman), 2, 1
        });

        soldiers.push_back({
            UnitType::Halberdier, "CITADEL HALBERDIER", "ANTI-CAVALRY & BOSS POLEARM", "SOLDIER: POLEARM SPECIALIST",
            "\"LOWER PIKES! SHATTER THE DREAD CHARGERS!\"",
            "+60% VS CAVALRY & BOSSES", "820 HP", "120 ARMOR", "72 HALBERD (+60% BONUS)",
            "120 VISION / 42PX REACH", "24 UNITS/S", "140 GOLD CR",
            "BRACED PIKE FORMATION:\n"
            "- Extended 42px polearm reach hits before melee foes close in.\n"
            "- Inflicts +60% critical damage to Cavalry, Headless Horsemen, and Bosses.",
            "Disciplined Royal Pikemen trained to halt charging nightmares and colossal titans cold.",
            UpgradeManager::getTroopUnlockStage(UnitType::Halberdier), makeUnlockLabel(UnitType::Halberdier), 1, 1
        });

        soldiers.push_back({
            UnitType::TempestMage, "TEMPEST STORMWEAVER", "CHAIN-LIGHTNING ARCANIST", "SOLDIER: RANGED STORM MAGE",
            "\"SKY AND SPARK, ANSWER MY CALL!\"",
            "3-TARGET CHAIN LIGHTNING", "360 HP", "25 ARMOR", "68 ARC LIGHTNING",
            "260 VISION / 240PX RANGE", "18 UNITS/S", "195 GOLD CR",
            "FORKED STORM ARCS:\n"
            "- Jumps across up to 3 enemies per cast, briefly stunning shocked hordes.",
            "Boreal storm-casters harnessing lightning bolts that leap through densely packed graves.",
            UpgradeManager::getTroopUnlockStage(UnitType::TempestMage), makeUnlockLabel(UnitType::TempestMage), 2, 1
        });

        soldiers.push_back({
            UnitType::Shieldbreaker, "SIEGE HAMMERER", "ARMOR-SHATTER MAUL BRUISER", "SOLDIER: ARMOR SHRED MELEE",
            "\"CRACK THEIR RIBS AND THEIR BONE SHIELDS ALIKE!\"",
            "SHREDS -50 ENEMY ARMOR", "1,150 HP", "150 ARMOR", "115 MAUL CRUSH (-50 ARMOR)",
            "110 VISION / 26PX MELEE", "20 UNITS/S", "185 GOLD CR",
            "CONCUSSIVE SUNDER:\n"
            "- Heavy warhammer blows permanently strip enemy Armor plating and knock hordes back.",
            "Armored vanguard crushers from Iron Crags deployed to crack Obsidian & Bone Shield walls.",
            UpgradeManager::getTroopUnlockStage(UnitType::Shieldbreaker), makeUnlockLabel(UnitType::Shieldbreaker), 1, 1
        });

        soldiers.push_back({
            UnitType::SunCleric, "SOLAR SUN-PRIEST", "ANTI-VAMPIRE SOLAR RADIANCE", "SOLDIER: RADIANT CASTER",
            "\"BY DAWN'S LIGHT, NO VAMPIRE ENDURES!\"",
            "+80% VS UNDEAD & VAMPIRES", "440 HP", "40 ARMOR", "95 SOLAR BEAM (+80% BONUS)",
            "270 VISION / 245PX RANGE", "19 UNITS/S", "185 GOLD CR",
            "SOLAR PURIFICATION:\n"
            "- Channels burning sunlight beams dealing +80% bonus damage to Undead & Vampires.\n"
            "- Cleanses darkness and mends nearby wounded defenders.",
            "High Cathedral luminaries indispensable when facing Act V's crimson Vampire Court.",
            UpgradeManager::getTroopUnlockStage(UnitType::SunCleric), makeUnlockLabel(UnitType::SunCleric), 2, 1
        });

        soldiers.push_back({
            UnitType::Ballista, "REPEATING BALLISTA", "MOBILE SIEGE BOLT ENGINE", "SOLDIER: SIEGE TURRET",
            "\"WIND THE TORSION ARMS -- FIRE AT WILL!\"",
            "EXTREME-RANGE SIEGE ENGINE", "1,250 HP", "160 ARMOR", "135 SIEGE BOLT (55% AP)",
            "360 VISION / 345PX RANGE", "10 UNITS/S", "240 GOLD CR",
            "HEAVY TORSION RAILS:\n"
            "- Launches rapid steel-headed bolts 345px across the field, piercing 55% Armor.\n"
            "- Shreds Overlords, Dread Cavaliers, and distant siege casters.",
            "Dwarven-engineered torsion engines rolled across drawbridges to dominate open lanes.",
            UpgradeManager::getTroopUnlockStage(UnitType::Ballista), makeUnlockLabel(UnitType::Ballista), 4, 1
        });

        soldiers.push_back({
            UnitType::SentinelWarden, "IRONWOOD SENTINEL", "THORN-REFLECTING BASTION", "SOLDIER: REFLECT TANK",
            "\"STRIKE MY SHIELD AND BLEED UPON ITS EDGE!\"",
            "35% MELEE THORNS REFLECT", "2,200 HP", "260 ARMOR", "58 BASH + 35% THORNS",
            "100 VISION / 24PX MELEE", "16 UNITS/S", "220 GOLD CR",
            "BARBED IRONWOOD PAVISE:\n"
            "- Reflects 35% of all incoming melee damage right back into attacking Undead/Vampires.",
            "Elven-forged living ironwood bulwarks punishing fast Thralls and Ghouls for every strike.",
            UpgradeManager::getTroopUnlockStage(UnitType::SentinelWarden), makeUnlockLabel(UnitType::SentinelWarden), 1, 1
        });

        soldiers.push_back({
            UnitType::Valkyrie, "CELESTIAL VALKYRIE", "HEAVENLY DIVING LANCER", "SOLDIER: AERIAL CHAMPION",
            "\"SOAR OVER NIGHTFALL AND CLEAVE THE DARK!\"",
            "AERIAL DIVING CLEAVER", "1,100 HP", "90 ARMOR (FLYING)", "130 RADIANT LANCE",
            "230 VISION / 145PX AERIAL", "38 UNITS/S", "250 GOLD CR",
            "VALHALLA SKY SWEEP:\n"
            "- High-altitude winged knight immune to ground melee; sweeps crowds & self-heals.\n"
            "- Represents peak pre-Act III air superiority.",
            "Swan-winged celestial champions descending to hold the breach at Shadow Pass.",
            UpgradeManager::getTroopUnlockStage(UnitType::Valkyrie), makeUnlockLabel(UnitType::Valkyrie), 4, 1
        });

        // Append ALL 35 Progressive Campaign Roster Troops (GetExtraTroopSpecs, Stages 2-17 .. 4-19)!
        for (const auto& sp : GetExtraTroopSpecs()) {
            int subK = 1;
            const char* clsTag = "SOLDIER: MELEE";
            if (sp.isFlying) { subK = 4; clsTag = "SOLDIER: AERIAL"; }
            else if (sp.category == CardCategory::Siege) { subK = 4; clsTag = "SOLDIER: SIEGE"; }
            else if (sp.category == CardCategory::Ranged) { subK = 2; clsTag = "SOLDIER: RANGED"; }
            else if (sp.category == CardCategory::Support) { subK = 3; clsTag = "SOLDIER: SUPPORT"; }

            float effVision = sp.isFlying
                ? std::clamp(sp.vision * 0.60f, 130.0f, 175.0f)
                : ((sp.range > 60.0f)
                    ? std::clamp(sp.vision * 0.52f, 135.0f, 200.0f)
                    : std::clamp(sp.vision * 0.70f, 95.0f, 135.0f));
            float effRange = (sp.range > 60.0f) ? std::min(sp.range, effVision - 8.0f) : sp.range;

            char statsDmg[96], statsSpd[64], statsRange[64];
            std::snprintf(statsDmg, sizeof(statsDmg), "%.0f DMG (%.2fs CD)", sp.damage, sp.attackSpeed);
            std::snprintf(statsRange, sizeof(statsRange), "%.0f VIS / %.0fPX RNG", effVision, effRange);
            std::snprintf(statsSpd, sizeof(statsSpd), "%.0f UNITS/S%s", sp.moveSpeed, sp.isFlying ? " [FLY]" : "");

            bool isShopUnit = (sp.shopCoinPrice > 0);
            std::string traits;
            if (sp.isWuVillage) {
                WuSkillKit wk = GetWuSkillKit(sp.type);
                clsTag = "WU VILLAGE LEGEND";
                traits = "WU VILLAGE LEGEND [RANK " + std::string(wk.rankBadge) + " | MAX 1 | ZERO BUFFS]:\n"
                       + "- ACTIVE 1: " + wk.activeNames[0] + " (" + wk.activeDescs[0] + ")\n"
                       + "- ACTIVE 2: " + wk.activeNames[1] + " (" + wk.activeDescs[1] + ")\n"
                       + "- ACTIVE 3: " + wk.activeNames[2] + " | ACTIVE 4: " + wk.activeNames[3] + "\n"
                       + "- ACTIVE 5: " + wk.activeNames[4] + " (" + wk.activeDescs[4] + ")\n"
                       + "- PASSIVES (4): " + wk.passiveNames[0] + " (" + std::to_string((int)(wk.damageReduction * 100.0f)) + "% DR), "
                       + wk.passiveNames[1] + " (" + std::to_string((int)(wk.thornsReflect * 100.0f)) + "% Reflect), "
                       + wk.passiveNames[2] + " (Stun-Immune + Regen), " + wk.passiveNames[3] + "!";
            } else {
                traits = isShopUnit
                    ? ("SHOP EXCLUSIVE ELITE (" + formatCurrency(sp.shopCoinPrice) + " COINS):\n- " + std::string(sp.roleDesc))
                    : ("CAMPAIGN SPECIALIST DOCTRINE (" + FormatStageCode(sp.unlockStage) + "):\n- " + std::string(sp.roleDesc));
                if (sp.armorPierce > 0.01f) {
                    traits += "\n- Armor Penetration: Ignores " + std::to_string((int)std::lround(sp.armorPierce * 100.0f)) + "% enemy Armor.";
                }
                if (sp.splashRadius > 0.01f) {
                    traits += "\n- Radial AoE Splash: Hits clusters within " + std::to_string((int)sp.splashRadius) + "px blast radius.";
                }
                if (sp.slowRatio > 0.01f) {
                    traits += "\n- Chill / Temporal Slow: Slows affected hostiles by " + std::to_string((int)std::lround(sp.slowRatio * 100.0f)) + "%.";
                }
                if (sp.healsAllies) {
                    traits += isShopUnit
                        ? "\n- War-Rally & Restoration Aura: Heals up to 4 allies & grants +50% DMG / +25% SPD buff."
                        : "\n- Battlefield Medic Aura: Restores vitality to nearby friendly Defenders.";
                }
                if (sp.isFlying) {
                    traits += "\n- Aerial Flight: Elevated above ground melee strikes.";
                }
            }

            std::string reqStr = isShopUnit
                ? ("Buy in Shop (" + formatCurrency(sp.shopCoinPrice) + " COINS)")
                : ("Clear Stage " + FormatStageCode(std::max(1, sp.unlockStage - 1)));
            std::string costStr = isShopUnit
                ? (formatCurrency(sp.shopCoinPrice) + " COINS (" + std::to_string(sp.cost) + "G)")
                : (formatCurrency(sp.cost) + " GOLD CR");
            int sOrd = isShopUnit ? std::min(500000, sp.shopCoinPrice)
                                  : (sp.unlockStage * 100 + (sp.isFemale ? 2 : 0) + (sp.isWuVillage ? 1 : 0));
            TomeEntry builtEntry{
                sp.type,
                sp.unitName,
                sp.cardName,
                clsTag,
                "\"" + std::string(sp.roleDesc) + "\"",
                sp.cardName,
                formatCurrency((int)sp.maxHp) + " HP",
                formatCurrency((int)sp.armor) + " ARMOR",
                statsDmg,
                statsRange,
                statsSpd,
                costStr,
                traits,
                isShopUnit
                    ? (std::string("Shop-exclusive elite unit (") + formatCurrency(sp.shopCoinPrice) + " Silver Coins). " + sp.roleDesc)
                    : (std::string("Unlocked upon clearing Stage ") + FormatStageCode(std::max(1, sp.unlockStage - 1)) +
                       " during the Grand Campaign. Equipped with Citadel Arsenal skins matching weapon class."),
                isShopUnit ? 1 : sp.unlockStage,
                reqStr,
                subK,
                1,
                0,
                0,
                sp.isFlying,
                false,
                sOrd
            };
            if (isShopUnit) {
                TomeEntry shopCopy = builtEntry;
                shopCopy.subFilterKey = 3; // Dedicated Shop Troops sub-filter in Shop chapter
                shopItems.push_back(shopCopy);
            } else {
                soldiers.push_back(builtEntry); // Campaign Stage Troops ONLY (grouped strictly by stage)
            }
        }

        // =========================================================================
        // CHAPTER II: GENERALS (8 CORE + 17 OFF-BANNER 5* RECRUIT GENERALS = 25)
        // Sub-filters: 1 = Core Story & Shop (8), 2 = Recruit 5* Off-Banner (17)
        // =========================================================================
        generals.push_back({
            UnitType::HeroEmpressXuanYu, "ALLIED EMPRESS XUAN YU", "REBORN DAWN SOVEREIGN [SUPPORT GENERAL #1]",
            "SUPPORT GENERAL: ACT IV FINALE [4-20]",
            "\"FROM NETHER JADE TO SAPPHIRE DAWN -- MY TAIJI NOW HEALS & DEFENDS HUMANITY!\"",
            "SUPPORT SANCTUARY COMMANDER (WASD)", "52,000 HP", "0 ARMOR (>5K HP)", "420 TAIJI + SUPPORT AURA",
            "250 VISION / 185U SANCTUARY", "64 UNITS/S", "220 GOLD CR (ALL GENERALS DEPLOYABLE)",
            "CONTROLS & 3 SUPPORT SKILLS (ALL GENERALS CAN DEPLOY TOGETHER):\n"
            "- Move with W/A/S/D or click General. Sanctuary Aura heals + buffs +20% ATK/SPD & +25 ARM.\n"
            "- [1] JADE LOTUS BLESSING (8s CD): 1,600 AoE Jade DMG + 1,100 Ally Heal & Stun Cleanse.\n"
            "- [2] IMPERIAL JADE DECREE (13s CD): Rallies allies + 2,400 Heal + +45% ATK.\n"
            "- [3] NINE-HEAVENS SANCTUARY (22s CD): Huge 3,600 AoE Meteor + 3,200 Team Heal.",
            "Freed from the Nether Pact upon defeat at Stage 4-20, Empress Xuan Yu swore an eternal alliance\n"
            "with Lord Aldric, returning in Ivory-Sapphire regalia as Humanity's Support General.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeroEmpressXuanYu), "Clear Stage 4-20 (Act IV Finale)", 1, 2
        });

        generals.push_back({
            UnitType::HeroSirGalahad, "GENERAL SIR GALAHAD", "HIGH CITADEL PALADIN-MARSHAL [GENERAL #2]",
            "GENERAL: FRONTLINE TANK",
            "\"RAISE THE SILVER STANDARD! EVERY MAN HOLDS WITH ME!\"",
            "VANGUARD TANK GENERAL (WASD)", "60,000 HP", "0 ARMOR (>5K HP)", "385 CLEAVE + 3 SKILLS",
            "230 VISION / 54PX CLEAVE", "58 UNITS/S", "240 GOLD CR (MAX 1 HERO)",
            "CONTROLS & 3 CLICKABLE SKILLS (MAX 1 GENERAL ON FIELD):\n"
            "- [1] LIONHEART CLEAVE (8s CD): 1,732 Cone Shockwave + Armor Break.\n"
            "- [2] IRON PHALANX ORDER (13s CD): Rallies troops + +85 Ally Armor & 2,200 Heal.\n"
            "- [3] IMMORTAL SANCTUARY (22s CD): 3,465 Holy Nova + Full Army Shield.",
            "Highest Knight-Captain of Aldric's Citadel promoted to Supreme Field Marshal when Act V's crimson\n"
            "Vampire Dominion besieged the Eastern Gatehouse.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeroSirGalahad), "Clear Stage 5-1", 1, 2
        });

        generals.push_back({
            UnitType::HeroLadyZephyr, "GENERAL LADY ZEPHYR", "GRAND ARCH-MAGE OF TEMPESTS [GENERAL #3]",
            "GENERAL: ELEMENTAL CASTER",
            "\"GLACIAL WINDS AND LIGHTNING SPEARS -- SHATTER THE BLOOD COURT!\"",
            "CHAIN-STORM GENERAL (WASD)", "49,000 HP", "0 ARMOR (>5K HP)", "435 BOLTS + 3 SKILLS",
            "330 VISION / 180PX RANGE", "58 UNITS/S", "230 GOLD CR (MAX 1 HERO)",
            "CONTROLS & 3 CLICKABLE SKILLS (MAX 1 GENERAL ON FIELD):\n"
            "- [1] GLACIAL SHARD BURST (8s CD): 1,958 Frost AoE + 65% Chill Slow.\n"
            "- [2] FROSTWIND COMMAND (12s CD): Rallies allies + +45% Attack & +35% Move Speed.\n"
            "- [3] ABSOLUTE PERMAFROST (21s CD): 3,915 Blizzard + 3.5s Deep Freeze.",
            "Arch-Magister of Zephyr Hall unifying frost and storm magic to freeze Vampire Nightmare cavalry.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeroLadyZephyr), "Clear Stage 5-2", 1, 2
        });

        generals.push_back({
            UnitType::HeroCaptainLyra, "GENERAL CAPTAIN LYRA", "SKY VANGUARD HIGH RANGER [GENERAL #4]",
            "GENERAL: BOSS SLAYER",
            "\"FROM WATCHTOWER TO COURTYARD, NO BLOOD LORD ESCAPES MY AIM!\"",
            "SWIFT MARKSMAN GENERAL (WASD)", "50,000 HP", "0 ARMOR (>5K HP)", "375 SNIPE + 3 SKILLS",
            "270 VISION / 160PX RANGE", "72 UNITS/S", "230 GOLD CR (MAX 1 HERO)",
            "CONTROLS & 3 CLICKABLE SKILLS (MAX 1 GENERAL ON FIELD):\n"
            "- [1] SKYBREAKER VOLLEY (7.5s CD): 1,688 Piercing Lance Rain.\n"
            "- [2] GALE ADVANCE ORDER (12s CD): Army Charge + +45% DMG & +35% Move Speed.\n"
            "- [3] HEAVEN'S JUDGEMENT (21s CD): 3,375 Orbital Lance Barrage.",
            "Winged commander of the Citadel's sky squadrons wielding sunlit orbital spears.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeroCaptainLyra), "Clear Stage 5-3", 1, 2
        });

        generals.push_back({
            UnitType::HeroGrimIronbeard, "GENERAL GRIM IRONBEARD", "SEISMIC FORGEMASTER WARLORD [GENERAL #5]",
            "GENERAL: HEAVY BREAKER",
            "\"HAMMER AND ANVIL -- CRACK EVERY VAMPIRE LINE IN HALF!\"",
            "SEISMIC MAUL GENERAL (WASD)", "62,000 HP", "0 ARMOR (>5K HP)", "465 MAUL + 3 SKILLS",
            "230 VISION / 58PX CLEAVE", "54 UNITS/S", "250 GOLD CR (MAX 1 HERO)",
            "CONTROLS & 3 CLICKABLE SKILLS (MAX 1 GENERAL ON FIELD):\n"
            "- [1] MAGMA QUAKE SLAM (8.5s CD): 2,092 Seismic AoE + Armor Break.\n"
            "- [2] FORGE BASTION ORDER (14s CD): Rallies allies + +85 Ally Armor & Heal 2,200.\n"
            "- [3] CATACLYSM ANVIL (22s CD): 4,185 Earth-Shattering Shockwave.",
            "Master Guild-Warlord of Iron Crags joining the Citadel Vanguard across Act V.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeroGrimIronbeard), "Clear Stage 5-6", 1, 2
        });

        generals.push_back({
            UnitType::HeroLordDave, "HIGH COMMANDER ALDRIC", "SOVEREIGN OF ALDRIC'S CITADEL [GENERAL #6]",
            "GENERAL: SUPREME MONARCH",
            "\"THIS CASTLE STANDS UNTIL DAWN CLAIMS ETERNAL VICTORY!\"",
            "SUPREME MONARCH (WASD)", "60,000 HP", "0 ARMOR (>5K HP)", "485 EXCALIBUR + 3 SKILLS",
            "270 VISION / 68PX BLADE", "64 UNITS/S", "280 GOLD CR (MAX 1 HERO)",
            "CONTROLS & 3 CLICKABLE SKILLS (MAX 1 GENERAL ON FIELD):\n"
            "- [1] EXCALIBUR SUNWAVE (7.5s CD): 2,182 Sunfire Slash + Burn.\n"
            "- [2] MONARCH CRUSADE (12s CD): Army Rally + +45% DMG + Heal 2,200.\n"
            "- [3] CITADEL SUPERNOVA (22s CD): 4,365 Fieldwide Royal Annihilation.",
            "Monarch of the Citadel riding personally into the crimson storm to duel Lord Vladrik.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeroLordDave), "Clear Stage 5-4", 1, 2
        });

        generals.push_back({
            UnitType::HeroChronoTraveler, "CHRONO SOVEREIGN E", "RABBIT-KIN TIME-TRAVELER FROM THE FUTURE [200M SHOP]",
            "SPECIAL GENERAL: BALANCED TIME-JUGGLER",
            "\"LOOK CAREFULLY NOW! CARDS UP MY SLEEVE, CLOCKWORK ON THE STAGE!\"",
            "SPACE-TIME ARCHMAGE (WASD)", "50,000 HP (10% PHASE EVADE)", "0 ARMOR (>5K HP)", "410 CARDS (35% AP)",
            "205 VISION / 175PX RANGED", "70 UNITS/S", "1,200 GOLD CR (200M COINS)",
            "BALANCED SPACE-TIME KIT (PASSIVE: TIME-DILATION AURA + 40-70s BUNNY GACHA SUMMON!):\n"
            "- [GACHA] Every 40-70s randomly rolls [N/R/SR/SSR]: Bunny Gift Box, Bunny Soldier, or Bunny Miner!\n"
            "- [1] SPATIAL RIFT COLLAPSE (8s CD): Pulls 155u foes -> 2,200 DMG, -35 ARM & 1.8s Stun.\n"
            "- [2] CHRONO STASIS & REWIND (13.5s CD): 2.8s Freeze, erases missiles, heals +35% Ally Buff.\n"
            "- [3] PARADOX HORIZON (22s CD): 4,200 Void DMG (50% AP), pushes +85u East & 2.6s Stun!",
            GetNeneChronicleLore(),
            UpgradeManager::getTroopUnlockStage(UnitType::HeroChronoTraveler), "Citadel Shop: 200,000,000 Coins", 1, 2
        });

        generals.push_back({
            UnitType::HeroYume, "YUME (NENE'S BEST FRIEND)", "COZY DREAMER SUPPORT GENERAL [GENERAL #7]",
            "GENERAL: DEDICATED HEALER & BUFFER",
            "\"STAY CLOSE TO ME, NENE! I'LL PATCH EVERYONE UP AND CHEER YOU ON!\"",
            "PURE SUPPORT HEALER (WASD)", "11,800 BASE HP", "0 BASE ARMOR", "12 ATK (TINY DIRECT DMG!)",
            "220 VISION / 195PX RANGED", "62 UNITS/S", "660 GOLD CR",
            "PURE SUPPORT KIT (TINY DIRECT DMG | MASSIVE TEAM HEAL & +ATK% | NENE BOND):\n"
            "- [PASSIVE] Dream Blossom Aura heals allies & grants +35% DMG (+50% when Nene is near!).\n"
            "- [1] DREAM PETAL MEND (7.5s CD): 1,900+8% HP AoE Heal + Cleanse + +40% Team DMG.\n"
            "- [2] BESTIE CHEER (12s CD): +65% Team DMG (+85% Nene + -2s Nene CD!) + +35% SPD + Heal.\n"
            "- [3] LULLABY SANCTUARY (20s CD): 4,200+18% HP Field Heal + +95% DMG Overdrive (+115% Nene)!",
            "Nene's inseparable best friend from peaceful days before the Undead outbreak. Clad in her cozy\n"
            "off-shoulder charcoal sweater, dark-brown pleated skirt, white socks and Mary Janes, Yume has\n"
            "virtually zero offense of her own (only 12 base ATK), yet nobody matches her gentle healing or\n"
            "how fiercely she amplifies Nene and the entire Royal Army's attack power.",
            UpgradeManager::getTroopUnlockStage(UnitType::HeroYume), "Clear Stage 5-5", 1, 2
        });

        for (const auto& sp : GetOffBannerGeneralSpecs()) {
            GeneralElementInfo el = GetGeneralElementInfoByElem(sp.element);
            std::string upperName = sp.fullName;
            for (char& ch : upperName) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            std::string subTitle = std::string(sp.raceLabel) + "  |  " + std::to_string(sp.heightCm) + " CM  |  5* RECRUIT GENERAL";
            std::string subCls = std::string("5* GENERAL: ") + el.name + "  |  " + sp.roleTitle;
            std::string hpStr = formatCurrency((int)sp.maxHp) + " HP";
            std::string armStr = formatCurrency((int)sp.armor) + " ARMOR";
            std::string dmgStr = formatCurrency((int)sp.damage) + " " + std::string(el.name) + " DMG";
            std::string rngStr = std::to_string((int)sp.visionRange) + " VISION / " + std::to_string((int)sp.meleeRange) + "PX RANGE";
            std::string spdStr = std::to_string((int)sp.moveSpeed) + " UNITS/S";
            std::string costStr = formatCurrency(GetUnitBaseGoldCost(sp.type)) + " GOLD CR";
            char cdBuf[3][16];
            for (int k = 0; k < 3; k++) {
                std::snprintf(cdBuf[k], sizeof(cdBuf[k]), "%.1fs", sp.skillCds[k]);
            }
            std::string mech = std::string("ELEMENTAL RESONANCE: ") + el.resonanceTag + "\n"
                             + "- [1] " + sp.skillNames[0] + " (" + cdBuf[0] + " CD, " + std::to_string((int)sp.basicPct) + "% ATK): " + sp.skillDescs[0] + "\n"
                             + "- [2] " + sp.skillNames[1] + " (" + cdBuf[1] + " CD, " + std::to_string((int)sp.skillPct) + "% ATK): " + sp.skillDescs[1] + "\n"
                             + "- [3] " + sp.skillNames[2] + " (" + cdBuf[2] + " CD, " + std::to_string((int)sp.burstPct) + "% ATK): " + sp.skillDescs[2];
            std::string lore = std::string(sp.fullName) + " is a " + sp.raceLabel + " (" + std::to_string(sp.heightCm) + " cm) 5-star Recruit General wielding "
                             + sp.sigWeaponName + " (" + sp.weaponDisplay + ").\n"
                             + "Tactical Specialties: " + sp.tag1 + " | " + sp.tag2 + " | " + sp.tag3 + ".\n"
                             + "Summonable from the Character Recruit Banner pool to join Aldric's Citadel Vanguard.";
            generals.push_back({
                sp.type, upperName, subTitle, subCls,
                std::string("\"") + sp.tag1 + " — " + sp.tag2 + "!\"",
                sp.roleTitle, hpStr, armStr, dmgStr, rngStr, spdStr, costStr,
                mech, lore, 999, "General Recruit Banner (5* Pool)", 2, 2
            });
        }

        // =========================================================================
        // CHAPTER III: SHOP & x-5/10/15/20 MILESTONES (ALL BOUTIQUE UNITS & REWARDS)
        // Sub-filters: 1=Milestone x-5..x-20 Rewards, 2=Boutique Flying & Support Units
        // =========================================================================
        const auto msIndices = g_skins.getMilestoneOrderedIndices();
        for (size_t idx : msIndices) {
            const SkinItem& sk = g_skins.skins[idx];
            std::string stCode = FormatStageCode(sk.milestoneStage);
            std::string catLabel = "WEAPON";
            UnitType repUnit = UnitType::Knight;
            bool isFly = false, isDrag = false;
            if (sk.category == SkinCategory::Armor) catLabel = "ARMOR REGALIA";
            else if (sk.category == SkinCategory::CastleWall) catLabel = "CITADEL SKIN";
            else if (sk.category == SkinCategory::FlyingSquadron) {
                catLabel = "BOUTIQUE AERIAL";
                isFly = true;
                isDrag = (sk.name.find("Dragonhawk") != std::string::npos);
                repUnit = (sk.name.find("Valkyrie") != std::string::npos) ? UnitType::Valkyrie : UnitType::SkyRider;
            } else if (sk.category == SkinCategory::SupportTroops) {
                catLabel = "BOUTIQUE SUPPORT";
            } else {
                catLabel = std::string("WEAPON: ") + GetWeaponGroupName(sk.weaponGroup);
            }

            shopItems.push_back({
                repUnit,
                sk.name,
                "MILESTONE " + stCode + " SHOP ADDITION [" + sk.getRarityString() + "]",
                "MILESTONE [" + stCode + "]: " + catLabel,
                "\"" + sk.description + "\"",
                catLabel,
                "RELIC / COSMETIC",
                "VFX: " + std::string(GetVfxStyleName(sk.vfxStyle)),
                "RARITY: " + sk.getRarityString(),
                "STAGE " + stCode + " CLEAR",
                "STOCKED IN BOUTIQUE",
                formatCurrency(sk.cost) + " COINS (FREE ON CLEAR)",
                "MILESTONE PROGRESSION UNLOCK:\n"
                "- Clearing Stage " + stCode + " adds this creation to BOTH the Shop AND Codex!\n"
                "- VFX Aura: " + std::string(GetVfxStyleName(sk.vfxStyle)) + "\n"
                "- Awarded immediately on stage clear (or grants 50% Gold rebate if owned).",
                std::string("Exclusive Royal Forge Archive piece unlocked at Campaign Milestone Stage ") + stCode +
                ". Once " + stCode + " is cleared, it permanently expands Boutique inventory and Codex archives.",
                sk.milestoneStage,
                "Clear Milestone Stage " + stCode,
                1, 3, sk.id, 0, isFly, isDrag, 1000000 + sk.milestoneStage
            });
        }

        // Also register ALL 3 Boutique Flying & ALL 10 Boutique Support Characters cleanly in Shop Chapter
        for (const auto& sk : g_skins.skins) {
            if (sk.category != SkinCategory::FlyingSquadron && sk.category != SkinCategory::SupportTroops) continue;
            if (sk.milestoneStage > 0) continue; // Already included above in Milestone sequence!

            UnitType repUnit = UnitType::SkyRider;
            std::string subCls = "BOUTIQUE SUPPORT CONTRACT";
            if (sk.name.find("Priest") != std::string::npos) repUnit = UnitType::Priest;
            else if (sk.name.find("Medic") != std::string::npos) repUnit = UnitType::BattleMedic;
            else if (sk.name.find("Runesmith") != std::string::npos) repUnit = UnitType::ShieldSmith;
            else if (sk.name.find("Drummer") != std::string::npos) repUnit = UnitType::WarDrummer;
            else if (sk.name.find("Aegis") != std::string::npos) repUnit = UnitType::AegisKnight;
            else if (sk.name.find("Alchemist") != std::string::npos) repUnit = UnitType::Alchemist;
            else if (sk.name.find("Herald") != std::string::npos) repUnit = UnitType::Bannerman;
            else if (sk.name.find("Chaplain") != std::string::npos) repUnit = UnitType::Chaplain;
            else if (sk.name.find("Quartermaster") != std::string::npos) repUnit = UnitType::SupplyQuartermaster;
            else if (sk.name.find("Grenadier") != std::string::npos) repUnit = UnitType::SupportThrower;

            shopItems.push_back({
                repUnit,
                sk.name,
                "CITADEL BOUTIQUE CONTRACT [" + sk.getRarityString() + "]",
                subCls,
                "\"" + sk.description + "\"",
                "BOUTIQUE CONTRACT",
                "SEE SOLDIERS TAB",
                "VFX: " + std::string(GetVfxStyleName(sk.vfxStyle)),
                "SUPPORT / AERIAL",
                "BATTLEFIELD READY",
                "ROYAL BOUTIQUE",
                formatCurrency(sk.cost) + " COINS (SHOP)",
                "BOUTIQUE SUPPORT CONTRACT:\n"
                "- Purchase in Cosmetic Boutique / Support Tab to unlock & equip radiant VFX!\n"
                "- Aura Effect: " + std::string(GetVfxStyleName(sk.vfxStyle)),
                sk.description + "\nCataloged inside the Boutique & Citadel Exchange archives.",
                1,
                "Purchase in Boutique (" + formatCurrency(sk.cost) + " COINS)",
                2, 4, sk.id, 0, (sk.category == SkinCategory::FlyingSquadron), false, 2000000 + sk.cost
            });
        }

        // =========================================================================
        // CHAPTER IV: UNDEAD HORDE (9 CORE + ALL 30 NEW VARIANTS = 39 TOTAL!)
        // Sub-filters: 1=Infantry/Swarm, 2=Ranged/Magic, 3=Heavy/Mounted/Aerial
        // =========================================================================
        undead.push_back({
            UnitType::ZombieStandard, "RISEN ZOMBIE FOOTMAN", "CORPSE INFANTRY SHAMBLER", "UNDEAD: INFANTRY",
            "\"BRAINS... BLOOD... BREACH THE GATE...\"",
            "SWARM MELEE INFANTRY", "400 HP", "0 ARMOR", "40 BITE DAMAGE",
            "100 VISION / 22PX MELEE", "18 UNITS/S", "+20 GOLD BOUNTY",
            "RELENTLESS SWARM:\n- Marches relentlessly across lanes to breach Fortress Gates.\n- Appears from Stage 1-1 onward.",
            "Former border militia reanimated by dark Eastern Leylines in tattered chainmail.",
            1, "Stage 1-1", 1, 0
        });
        undead.push_back({
            UnitType::ZombieHorn, "BUGLE WAR-HORN SWARM", "NETHER MARCH CALLER", "UNDEAD: SWARM CALLER",
            "\"SOUND THE CALL OF OBLIVION ACROSS THE HILLS!\"",
            "COORDINATED SWARM WAVE", "400 HP", "0 ARMOR", "40-50 BITE",
            "GLOBAL ALERT / 22PX MELEE", "18-20 UNITS/S", "+20 GOLD BOUNTY",
            "FLAG-WAVE BUGLE SURGE:\n- Alerts a massive staggered wave across every lane.\n- Counter with Powder Kegs or Greek Fire.",
            "Ancient horn-bearers rallying buried legions when huge wave flags rise.",
            1, "Stage 1-1", 1, 0
        });
        undead.push_back({
            UnitType::ZombieArcher, "CURSED BONE ARCHER", "SKELETAL SNIPER MARKSMAN", "UNDEAD: RANGED",
            "\"BONES RATTLE AS THE SHADOW STRING SNAPS.\"",
            "LONG-RANGE HARASSMENT", "450 HP", "20 ARMOR", "30 PIERCING ARROW",
            "260 VISION / 250PX RANGE", "16 UNITS/S", "+20 GOLD BOUNTY",
            "PIERCING VOLLEY:\n- Shoots jagged bone arrows from 250u away, threatening Miners.",
            "Hollow-eyed skeletal bowmen picking off frontline soldiers from safe range.",
            2, "Stage 1-2+", 2, 0
        });
        undead.push_back({
            UnitType::ZombieMounted, "DREAD SKELETAL CAVALRY", "ABYSSAL DEATH RIDER", "UNDEAD: MOUNTED CAVALRY",
            "\"DEATH RIDES A GALLOPING STEED OF BONE.\"",
            "2-PHASE CHARGER", "850 HP (250 STEED + 600 RIDER)", "80 ARMOR", "55 LANCE SLASH",
            "120 VISION / 22PX MELEE", "38 -> 17 UNITS/S", "+20 GOLD BOUNTY",
            "DISMOUNT SECOND WIND:\n- Charges at 38u/s on steed; dismounts as a 600 HP armored knight when mount falls!",
            "Fallen paladins astride barded bone destriers breaking thin pike lines.",
            4, "Stage 1-4+", 3, 0
        });
        undead.push_back({
            UnitType::ZombieWarlock, "WU XING SORCERER", "FIVE-ELEMENTAL DAOIST PRIEST", "UNDEAD: ELEMENTAL MAGE",
            "\"OBEY THE FIVE SACRED PHASES OF NATURE!\"",
            "5-ELEMENT ARTILLERY MAGE", "700 HP", "40 ARMOR", "60 ELEMENTAL BLAST",
            "380 VISION / 375PX RANGE", "15 UNITS/S", "+20 GOLD BOUNTY",
            "WU XING SPELL ROTATION:\n- Fire Burn, Water Slow, Earth Stun, Wood Drain, Metal Armor Rend.",
            "Ancient eastern dynasty sorcerers bound to Empress Xuan Yu's talismanic rituals.",
            5, "Stage 1-5+", 2, 0
        });
        undead.push_back({
            UnitType::Necromancer, "ABYSSAL NECROMANCER", "DARK CORPSE REANIMATOR", "UNDEAD: SUMMONER LICH",
            "\"ARISE, WRETCHED SERVANTS! ARISE FROM THE EARTH!\"",
            "MINION SPAWNER (EVERY 7.5S)", "600 HP", "50 ARMOR", "50 SHADOW BOLT",
            "320 VISION / 260PX RANGE", "14 UNITS/S", "+25 GOLD BOUNTY",
            "CORPSE CALLER:\n- Summons 2 additional Risen Zombies every 7.5s until slain!",
            "Amethyst-robed summoners whose rituals multiply unchecked hordes across lanes.",
            6, "Stage 1-6+", 2, 0
        });
        undead.push_back({
            UnitType::ZombieTank, "BULWARK TITAN", "MUTATED NETHER JUGGERNAUT", "UNDEAD: HEAVY JUGGERNAUT",
            "\"AN IMPENETRABLE WALL OF DECAY AND STEEL.\"",
            "HEAVY STONE-FIST TANK", "2,000 HP", "60 ARMOR", "100 CRUSHING SMASH",
            "140 VISION / 22PX MELEE", "12 UNITS/S", "+25 GOLD BOUNTY",
            "HIGH-HP FRONTLINE ANCHOR:\n- Soaks heavy cannon volleys while shielding enemy snipers & warlocks.",
            "Flesh-forged alchemy colossi breaking timber barricades with stone fists.",
            5, "Stage 1-5+", 3, 0
        });
        undead.push_back({
            UnitType::ZombieSprint, "GHOUL SPRINTER", "PHANTOM LIGHTNING MUTANT", "UNDEAD: BLITZ FLANKER",
            "\"SWIFTER THAN THE NORTH WIND, SHARPER THAN FANGS.\"",
            "TRIPLE-SPEED FLANKER", "400 HP", "10 ARMOR", "90 LETHAL CLAW",
            "160 VISION / 22PX MELEE", "46 UNITS/S", "+20 GOLD BOUNTY",
            "LIGHTNING BLITZ:\n- Bounds across the field at 46u/s; best countered with Frost Mages or Halberdiers.",
            "Talisman-infused ghouls rushing exposed ranged & support crews in seconds.",
            3, "Stage 1-3+", 1, 0
        });
        undead.push_back({
            UnitType::ZombieSniper, "CURSED BONE SNIPER", "EXTREME ARTILLERY SKELETON", "UNDEAD: SIEGE SNIPER",
            "\"NO TARGET ESCAPES THE SHADOW ARROW.\"",
            "320PX LONG-RANGE SNIPER", "500 HP", "20 ARMOR", "100 PIERCING BOLT",
            "360 VISION / 320PX RANGE", "14 UNITS/S", "+20 GOLD BOUNTY",
            "DRAGONBONE GREATBOW:\n- Outranges Citadel ramparts to snipe healers and fortress turrets.",
            "Master bone marksmen suppressed fastest by Shadow Assassins and Longbowmen.",
            7, "Stage 1-7+", 2, 0
        });

        // Append Extra Undead, Folklore Jiangshis & 55 Hypnotic Undead (skip 35 Bosses listed in Chapter VI Bosses)
        for (const auto& sp : GetExtraUndeadSpecs()) {
            if (sp.isBossUnit) continue;
            int subK = 1;
            std::string cls = sp.isElite ? "UNDEAD ELITE: INFANTRY" : "UNDEAD: INFANTRY";
            if (sp.isArmoredJuggernaut) { subK = 3; cls = "UNDEAD ELITE: ARMORED JUGGERNAUT"; }
            else if (sp.archetype == 6) { subK = 3; cls = "UNDEAD: APEX CAVALRY BOSS-TIER"; }
            else if (sp.isMounted || sp.archetype == 5) { subK = 3; cls = sp.isElite ? "UNDEAD ELITE: DREAD CAVALRY" : "UNDEAD: DREAD CAVALRY"; }
            else if (sp.isFlying) { subK = 3; cls = sp.isElite ? "UNDEAD ELITE: AERIAL FIEND" : "UNDEAD: AERIAL FIEND"; }
            else if (sp.archetype == 1) { subK = 3; cls = sp.isElite ? "UNDEAD ELITE: HEAVY JUGGERNAUT" : "UNDEAD: HEAVY JUGGERNAUT"; }
            else if (sp.archetype == 2 || sp.archetype == 3 || sp.isRanged) {
                subK = 2;
                cls = sp.isMagic ? (sp.isElite ? "UNDEAD ELITE: SORCERER / LICH" : "UNDEAD: SORCERER / LICH")
                                 : (sp.isElite ? "UNDEAD ELITE: MARKSMAN" : "UNDEAD: RANGED MARKSMAN");
            } else if (sp.archetype == 4) {
                subK = 1;
                cls = sp.isElite ? "UNDEAD ELITE: FERAL BEAST" : "UNDEAD: FERAL BEAST";
            }

            char dmgBuf[96], rngBuf[64], spdBuf[64];
            std::snprintf(dmgBuf, sizeof(dmgBuf), "%.0f %s (%.2fs CD)", sp.damage, sp.isMagic ? "MAGIC" : "PHYSICAL", sp.attackSpeed);
            std::snprintf(rngBuf, sizeof(rngBuf), "%.0f VIS / %.0fPX %s", sp.visionRange, sp.attackRange, sp.isRanged ? "RNG" : "MELEE");
            std::snprintf(spdBuf, sizeof(spdBuf), "%.1f UNITS/S%s", sp.moveSpeed, sp.isFlying ? " [FLY]" : "");

            std::string traits = "UNDEAD VARIANT ABILITIES (FIRST SEEN: STAGE " + FormatStageCode(sp.minStage) + "):";
            if (const char* jFolklore = GetJiangshiFolkloreSkill(sp.type); jFolklore && jFolklore[0] != '\0') {
                traits = "EAST ASIAN FOLKLORE JIANGSHI:\n- " + std::string(jFolklore);
            }
            if (sp.isArmoredJuggernaut) traits += "\n- TITANIC NON-BOSS FORTRESS: 5,000 HP + 2,000 ARMOR (95% DR)! Spawns 3/stage in Act 2, 10/stage in Act 3, 25/stage in Act 4.";
            else if (sp.isElite) traits += "\n- ELITE RANK: High-speed vanguard unlocked after Stage 1-10 (All Act 2+ Undead become Elites!).";
            if (sp.archetype == 6) traits += "\n- FLAGSHIP APEX RIDER: High HP, Heavy Armor, Blazing Speed & AoE Cleave!";
            if (sp.cleaveRadius > 0.1f) traits += "\n- AoE Melee Cleave (" + std::to_string((int)sp.cleaveRadius) + "px arc hits multiple soldiers).";
            if (sp.splashRadius > 0.1f) traits += "\n- Explosive Splash (" + std::to_string((int)sp.splashRadius) + "px detonation/spell radius).";
            if (sp.lifestealRatio > 0.01f) traits += "\n- Necrotic Lifesteal: Heals " + std::to_string((int)std::lround(sp.lifestealRatio * 100.0f)) + "% of damage dealt.";
            if (sp.armorShred > 0.1f) traits += "\n- Armor Shred: Strips -" + std::to_string((int)sp.armorShred) + " Armor from defenders per hit.";
            if (sp.appliesSlow) traits += "\n- Chilling Touch: Inflicts Frost Movement & Attack Slow.";
            if (sp.appliesBurn) traits += "\n- Hellfire Burn: Ignites defenders with lingering fire damage.";
            if (sp.hasBlastResistance) traits += "\n- Blast Resistance: Takes reduced damage from Powder Kegs.";
            if (sp.explodesOnDeath) traits += "\n- Volatile Corpse: Explodes upon death in a toxic blight cloud!";
            if (sp.isFlying) traits += "\n- Aerial Flight: Soars above ground melee engagement.";
            if (sp.isMounted && sp.archetype != 6) traits += "\n- Mounted Warsteed: High-speed flanking cavalry charge.";

            undead.push_back({
                sp.type,
                sp.name,
                sp.isArmoredJuggernaut
                    ? "5,000 HP / 2,000 ARMOR NON-BOSS JUGGERNAUT"
                    : ((sp.archetype == 6) ? "DREAD RIDER OF ETERNAL HALLOWS"
                        : (sp.isElite ? ("ELITE UNDEAD VARIANT [" + FormatStageCode(sp.minStage) + "+]")
                                      : ("UNDEAD HORDE VARIANT [" + FormatStageCode(sp.minStage) + "+]"))),
                cls,
                sp.isArmoredJuggernaut
                    ? "\"TWO THOUSAND PLATES OF CURSED IRON -- ONLY TRUE ARMOR-SHRED CAN DENT US!\""
                    : ((sp.archetype == 6) ? "\"NO HEAD TO CLEAVE -- ONLY HELLFIRE AND STEEL!\"" : "\"RISEN TO BREAK HUMANITY'S CITADEL!\""),
                cls,
                formatCurrency((int)sp.maxHp) + " HP",
                formatCurrency((int)sp.armor) + " ARMOR",
                dmgBuf,
                rngBuf,
                spdBuf,
                sp.isArmoredJuggernaut ? "+65 TO +120 GOLD CR" : "+20 TO +65 GOLD CR",
                traits,
                sp.isArmoredJuggernaut
                    ? "One of 3 terrifying Heavy-Armored non-boss Juggernauts (5,000 HP, 2,000 Armor -> 95% DR): spawns 3 per stage in Act II, 10 per stage in Act III, and 25 per stage in Act IV!"
                    : ((sp.archetype == 6)
                        ? "The feared Headless Horseman riding a hellfire nightmare steed -- simultaneously tanky (2,600 HP / 190 Armor), blisteringly fast (48u/s), and devastating with 46u AoE Hellfire cleaves!"
                        : (std::string("Special Undead variant joining necrotic waves starting from Campaign Stage ") + FormatStageCode(sp.minStage) + " and scaling across higher Acts and Endless survival.")),
                sp.minStage,
                sp.isArmoredJuggernaut ? "Act II (3/stg) | Act III (10/stg) | Act IV (25/stg)" : ("Encountered from Stage " + FormatStageCode(sp.minStage) + "+"),
                subK, 0
            });
        }

        // =========================================================================
        // CHAPTER V: VAMPIRE DOMINION (ACT V: STAGES 5-1 TO 5-20)
        // =========================================================================
        vampires.push_back({
            UnitType::VampireThrall, "VAMPIRE BLOOD THRALL", "AIRBORNE BLOOD-CURSED VANGUARD", "VAMPIRE: FLYING SKIRMISHER",
            "\"ONE DROP OF LIVING BLOOD FEEDS A HUNDRED NIGHTS!\"",
            "FLYING 8% LIFESTEAL DIVER", "460 HP", "40 ARMOR", "42 WINGED REND (1.45s)",
            "240 VISION / 42PX DOWNWARD", "34 UNITS/S (FLYING)", "+35 GOLD BOUNTY",
            "AIRBORNE DESCENT & 8% LIFESTEAL:\n- Soars on crimson bat wings (22u altitude), diving downward to rend ground defenders.\n- Vulnerable to anti-air Archers, Valkyries, and Sun Clerics (+80% Radiant DMG).",
            "Swift winged duelists awakened from eastern crimson crypts in Act V.",
            81, "Act V: Stage 5-1+", 1, 0
        });
        vampires.push_back({
            UnitType::VampireBatStalker, "NOSFERATU BAT STALKER", "WINGED CRIMSON AMBUSH FIEND", "VAMPIRE: FLYING RAIDER",
            "\"SHADOWS SWOOP FROM ABOVE THE CASTLE BATTLEMENT!\"",
            "40U/S FLYING DIVE RAIDER", "540 HP", "30 ARMOR", "54 TALON DIVE (1.35s)",
            "260 VISION / 44PX DOWNWARD", "40 UNITS/S (FLYING)", "+40 GOLD BOUNTY",
            "SONIC SKY SWOOP & 6% LIFESTEAL:\n- Glides overhead at 40u/s and plunges talons downward onto ground targets, healing 6% of damage.",
            "Nocturnal aerial predators diving straight onto unguarded miners and mages.",
            82, "Act V: Stage 5-2+", 1, 0
        });
        vampires.push_back({
            UnitType::VampireCrossbow, "CRIMSON BLOOD ARBALEST", "AIRBORNE SILVER-BOLT MARKSMAN", "VAMPIRE: FLYING SNIPER",
            "\"MY BOLTS RAIN DOWN THROUGH EVERY CHINK IN YOUR PLATE.\"",
            "FLYING 5% LIFESTEAL SNIPER", "420 HP", "50 ARMOR", "62 DUSK BOLT (2.0s)",
            "280 VISION / 225PX AERIAL", "22 UNITS/S (FLYING)", "+45 GOLD BOUNTY",
            "SKYBORNE REPEATING ARBALEST:\n- Hovers 24u above combat on bat wings, raining crimson bolts downward onto infantry.",
            "Winged sharpshooters hovering above Lord Vladrik's obsidian watchtowers.",
            83, "Act V: Stage 5-3+", 2, 0
        });
        vampires.push_back({
            UnitType::VampireNightmare, "DREAD VAMPIRE CAVALIER", "WINGED HELLFIRE NIGHTMARE KNIGHT", "VAMPIRE: FLYING HEAVY CAVALRY",
            "\"TRAMPLE THE SKY AND RAIN CRIMSON STEEL FROM ABOVE!\"",
            "FLYING 8% LIFESTEAL LANCER", "1,450 HP", "160 CRIMSON PLATE", "95 SKY LANCE (1.8s)",
            "250 VISION / 46PX DOWNWARD", "36 UNITS/S (FLYING)", "+65 GOLD BOUNTY",
            "SKY-STEED DIVE CHARGE & SANGUINE ARMOR:\n- Soars on winged hellfire steeds and strikes downward from above; bring anti-air & Sun Clerics!",
            "Airborne Sovereign Shock Guard of Vladrik soaring on crimson-winged destriers.",
            84, "Act V: Stage 5-4+", 3, 0
        });
        vampires.push_back({
            UnitType::VampireBloodMage, "SANGUINE BLOOD COUNTESS", "AIRBORNE SCARLET COVEN SORCERESS", "VAMPIRE: FLYING COVEN MAGE",
            "\"BLEED FOR THE COVEN FROM THE CRIMSON SKIES ABOVE!\"",
            "FLYING 10% LIFESTEAL + HEAL", "680 HP", "60 ARMOR", "88 BLOOD ORB (2.3s)",
            "270 VISION / 200PX AERIAL", "18 UNITS/S (FLYING)", "+60 GOLD BOUNTY",
            "AIRBORNE BLOOD RAIN & COVEN PULSE:\n- Hovers aloft raining crimson bolts downward while mending nearby Vampires every 7.5s.",
            "Winged Crimson Court sorceresses gliding above battlefields, weaving stolen life essence.",
            85, "Act V: Stage 5-5+", 2, 0
        });

        // Append ALL 80 New Vampire Dominion Types & Variants (GetExtraVampireSpecs)
        for (const auto& vp : GetExtraVampireSpecs()) {
            int subK = 1;
            const char* clsTag = "VAMPIRE: AERIAL SKIRMISHER";
            if (vp.isMounted || vp.archetype == 4 || vp.archetype == 5) {
                subK = 3;
                clsTag = vp.isMounted ? "VAMPIRE: NIGHTMARE CAVALRY" : "VAMPIRE: PROGENITOR ARCHDUKE";
            } else if (vp.isRanged || vp.archetype == 2) {
                subK = 2;
                clsTag = vp.isMagic ? "VAMPIRE: COVEN HEMOMANCER" : "VAMPIRE: BLOOD ARBALEST";
            } else if (vp.archetype == 3) {
                subK = 3;
                clsTag = "VAMPIRE: BLOOD JUGGERNAUT";
            }
            char dmgBuf[96], rngBuf[64], spdBuf[64];
            std::snprintf(dmgBuf, sizeof(dmgBuf), "%.0f %s (%.2fs CD)", vp.damage, vp.isMagic ? "BLOOD MAGIC" : "PHYSICAL", vp.attackSpeed);
            std::snprintf(rngBuf, sizeof(rngBuf), "%.0f VIS / %.0fPX %s", vp.visionRange, vp.attackRange, vp.isRanged ? "RNG" : "DOWNWARD");
            std::snprintf(spdBuf, sizeof(spdBuf), "%.1f UNITS/S [FLY]", vp.moveSpeed);
            std::string traits = "VAMPIRE BLOODLINE DOCTRINE (STAGE " + FormatStageCode(vp.minStage) + "+):"
                                 "\n- Sanguine Lifesteal: Restores " + std::to_string((int)std::lround(vp.lifestealRatio * 100.0f)) + "% of damage dealt."
                                 "\n- Airborne Flight: Dives downward on bat wings (+80% vulnerable to Sun Clerics!).";
            if (vp.cleaveRadius > 0.1f) traits += "\n- Winged Cleave (" + std::to_string((int)vp.cleaveRadius) + "px AoE slash).";
            if (vp.splashRadius > 0.1f) traits += "\n- Blood Detonation (" + std::to_string((int)vp.splashRadius) + "px crimson blast).";
            if (vp.armorShred > 0.1f) traits += "\n- Sanguine Rend: Strips -" + std::to_string((int)vp.armorShred) + " Armor per hit.";
            if (vp.appliesSlow) traits += "\n- Eclipse Chill: Inflicts frost slow on defenders.";
            if (vp.appliesBurn) traits += "\n- Hellfire Bloodflame: Burns armor and flesh.";
            vampires.push_back({
                vp.type, vp.name, "VAMPIRE DOMINION BLOODLINE VARIANT", clsTag,
                "\"BY THE PROGENITOR'S COVEN, NIGHT SHALL SWALLOW THE WALL!\"",
                clsTag,
                formatCurrency((int)vp.maxHp) + " HP",
                formatCurrency((int)vp.armor) + " ARMOR",
                dmgBuf, rngBuf, spdBuf,
                "+50 TO +95 GOLD BOUNTY", traits,
                "Elite Vampire bloodline variant descending across Acts V-XII.",
                vp.minStage, "Encountered from Stage " + FormatStageCode(vp.minStage) + "+", subK, 0
            });
        }

        // =========================================================================
        // CHAPTER VI: BOSSES (ACT SOVEREIGNS & ENDLESS CALAMITY MINI-BOSSES)
        // Sub-filters: 1=Campaign Act Bosses, 2=Endless & Milestone Calamities
        // =========================================================================
        bosses.push_back({
            UnitType::OverlordBoss, "OVERLORD MALAKOR", "ACT I CITADEL ANNIHILATOR [STAGE 1-10]", "ACT I FINAL BOSS",
            "\"KNEEL BEFORE THE ETERNAL ECLIPSE OF LIFE AND BONE!\"",
            "5-PHASE BOSS (STAGE 1-10)", "20,000 HP (5 PHASES)", "40 OBSIDIAN PLATE", "45+ SHADOW CLEAVE / METEOR",
            "450 VISION / 360PX", "STATIONARY / PHASE", "+5,000 CR CLEAR",
            "ACT I 5-PHASE WARFARE:\n- Phase shifts summon skeleton guards, unleash Shadow Novas, and rain meteors on Hard+.\n- Brief invulnerability shield between phases.",
            "Fallen paladin lord who betrayed the Sunstone Covenant, holding the Obsidian Altar at 1-10.",
            10, "Act I Climax (Stage 1-10)", 1, 0, 0, 0
        });

        bosses.push_back({
            UnitType::OverlordBoss, "PRIMORDIAL LICH VAELGOR", "TWIN-GATE FROST SOVEREIGN [STAGE 2-10]", "ACT II BOSS",
            "\"ETERNAL WINTER CONSUMES BOTH GATES!\"",
            "GLACIAL PHYLACTERY BOSS", "SCALED BOSS HP (5 PHASES)", "OBLIVION FROST PLATE", "FROST NOVA + DUAL GATE",
            "450 VISION / 360PX", "STATIONARY / PHASE", "+5,000 CR CLEAR",
            "DUAL GATE PHYLACTERY RIFT:\n- Commands twin Shadow Pass approaches simultaneously with chilling Frost Novas.",
            "Primordial Lich guarding the Twin Gatehouses of Shadow Pass in Stage 2-10.",
            30, "Act II Milestone (Stage 2-10)", 1, 0, 0, 1
        });

        bosses.push_back({
            UnitType::ZombieQueen, "DAOIST EMPRESS XUAN YU", "CELESTIAL SOVEREIGN [STAGE 1-5 & 4-20]", "ACT IV GRAND BOSS",
            "\"MORTALS OF ALDRIC'S CITADEL... BOW BEFORE THE CELESTIAL DAO!\"",
            "TAIJI 5-PHASE ACT IV BOSS", "250,000 HP (STAGE 4-20)", "95 QI BARRIER", "240 TALISMAN + METEORS",
            "460 VISION / 250PX", "14 UNITS/S (LEVITATING)", "RECRUITS HER AT 5-1!",
            "CELESTIAL TAIJI & REFORMATION:\n- Stage 1-5 & 4-5..4-15: Immortal Astral Avatars test your defenses.\n- Stage 4-20: 250,000 HP 5-phase showdown! Defeating her redeems her as General #1 at 5-1!",
            "Ancient eastern Daoist sovereign freed from her Nether curse upon final defeat in Stage 4-20.",
            80, "Stage 1-5 (Avatar) / Stage 4-20 (Official)", 1, 0
        });

        bosses.push_back({
            UnitType::VampireLordBoss, "LORD VLADRIK THE ETERNAL", "SUPREME VAMPIRE SOVEREIGN [STAGE 5-20]", "ACT V FINAL BOSS",
            "\"ALL EMPIRES TURN TO ASH... ONLY THE ETERNAL NIGHT REMAINS!\"",
            "GRAND CAMPAIGN FINAL BOSS", "320,000 HP (STAGE 5-20)", "155 IMMORTAL CARAPACE", "320 CLEAVER + 10% STEAL",
            "460 VISION / 260PX", "STATIONARY / PHASE", "GRAND VICTORY (+5,000 CR)",
            "6-PHASE BLOOD ECLIPSE:\n- 10% innate lifesteal on every strike + Blood Countess & Nightmare reinforcements!\n- PHASE 6 (FINAL RESURRECTION): When Vladrik's HP hits 0, he possesses Rabbit-Kin Nene's body with crimson eyes, fangs & Succubus Crest!\n- Pair Sun Clerics, Armor-Piercers & Act V Generals (`[1][2][3]` Skills) to prevail!",
            "Apex immortal lord of the Crimson Dominion rising after Xuan Yu's seal breaks in Act V Finale.",
            100, "Grand Campaign Finale (Stage 5-20)", 1, 0
        });

        bosses.push_back({
            UnitType::MiniBossGraveTitan, "GRAVE TITAN GOLEM", "CALAMITY DREADNAUGHT", "MINI-BOSS CALAMITY I",
            "\"EARTH CRACKS BENEATH MY COFFIN FISTS.\"",
            "SEISMIC STOMP MINI-BOSS", "7,500+ HP (SCALES)", "75 NECROTIC STONE", "110 EARTHQUAKE SLAM",
            "280 VISION / 28PX", "13 UNITS/S", "+250 GOLD BOUNTY",
            "SEISMIC STOMP & BLAST RESIST:\n- Telegraphs massive tremors that stun and hurl frontliners back.",
            "Catacomb monoliths fused into a walking siege juggernaut on 1-15 / Endless Day 5.",
            15, "Stage 1-15+ & Endless Day 5+", 2, 0
        });

        bosses.push_back({
            UnitType::MiniBossAbyssalButcher, "ABYSSAL JUGGERNAUT BUTCHER", "CLEAVER EXECUTIONER", "MINI-BOSS CALAMITY II",
            "\"FRESH IRON, FRESH BONE -- ALL TO THE BLOCK!\"",
            "BULLDOZER CHARGE MINI-BOSS", "8,800+ HP (SCALES)", "80 CARVED IRON", "130 CLEAVER CHARGE",
            "300 VISION / 26PX", "16 UNITS/S", "+260 GOLD BOUNTY",
            "BULLDOZER CHARGE:\n- Surges forward bowling through crowded infantry lines.",
            "Chained chief headsman of the Black Bastion stalking Endless Day 10+ and Stage 1-20+.",
            20, "Stage 1-20+ & Endless Day 10+", 2, 0
        });

        bosses.push_back({
            UnitType::MiniBossDreadRevenant, "DREAD REVENANT WARLORD", "WINGED DOOM WRAITH", "MINI-BOSS CALAMITY III",
            "\"NO WALL CAN BAR THE ASHEN WIND.\"",
            "WHIRLWIND MINI-BOSS", "7,000+ HP (SCALES)", "85 SPECTRAL MAIL", "105 BLADE TEMPEST",
            "280 VISION / 26PX", "18 UNITS/S", "+280 GOLD BOUNTY",
            "BLADE TEMPEST:\n- Unleashes concussive whirlwind shockwaves & obsidian wing strikes.",
            "Fallen paladin-general twisted into an ashen winged calamity.",
            25, "Stage 2-5+ & Endless Day 15+", 2, 0
        });

        bosses.push_back({
            UnitType::MiniBossBlightBehemoth, "BLIGHT BEHEMOTH", "PLAGUE JUGGERNAUT", "MINI-BOSS CALAMITY IV",
            "\"BREATHE DEEP OF THE GREEN MIASMA.\"",
            "TOXIC ERUPTION MINI-BOSS", "9,500+ HP (SCALES)", "70 OSSIFIED HIDE", "100 CAUSTIC CRUSH",
            "280 VISION / 30PX", "12 UNITS/S", "+300 GOLD BOUNTY",
            "TOXIC SLIME ERUPTION:\n- Bioluminescent blight blasts repel tight melee formations.",
            "Bloated plague monstrosity emerging from sunken swamps beneath the Rift.",
            30, "Stage 2-10+ & Endless Day 20+", 2, 0
        });

        bosses.push_back({
            UnitType::MiniBossNetherColossus, "NETHER VOID COLOSSUS", "STAR-FORGED ABOMINATION", "MINI-BOSS CALAMITY V",
            "\"VOID FIRE ANSWERS ONLY TO ASH.\"",
            "SINGULARITY MINI-BOSS", "11,000+ HP (SCALES)", "90 VOID OBSIDIAN", "145 CATACLYSM",
            "320 VISION / 32PX", "14 UNITS/S", "+350 GOLD BOUNTY",
            "SINGULARITY CATACLYSM:\n- Pulls defenders inward with void gravity before detonating.",
            "Meteor-forged obsidian apex horror crowning Endless Survival escalations.",
            35, "Stage 2-15+ & Endless Day 25+", 2, 0
        });

        for (const auto& sp : GetExtraUndeadSpecs()) {
            if (!sp.isBossUnit) continue;
            std::string hypInfo = (sp.hypnoKind > 0)
                ? ("\n- Inflicts Hypnosis Kind #" + std::to_string(sp.hypnoKind) + " + AoE/Cleave.")
                : "";
            char visBuf[64];
            std::snprintf(visBuf, sizeof(visBuf), "%.0f VISION / %.0fPX", sp.visionRange, sp.attackRange);
            bosses.push_back({
                sp.type, sp.name, "NECROPOLIS OVERLORD", "UNDEAD OVERLORD BOSS",
                "\"KNEEL BEFORE THE ETERNAL NECROPOLIS.\"",
                sp.isRanged ? "RANGED OVERLORD BOSS" : "COLOSSAL MELEE BOSS",
                std::to_string((int)sp.maxHp) + "+ HP (SCALES)",
                std::to_string((int)sp.armor) + " NECRO ARMOR",
                std::to_string((int)sp.damage) + " BOSS STRIKE",
                visBuf,
                std::to_string((int)sp.moveSpeed) + " UNITS/S",
                "+500 GOLD BOUNTY",
                "OVERLORD BOSS ABILITIES:\n- Summoned by Vladrik XII (Stage 12-20) & Acts 6-12 Milestones." + hypInfo,
                "Ancient Undead Warlord Boss serving the Necropolis Horde (Excluded from Queen slot).",
                sp.minStage, "Acts 6-12 & 12-20 Vladrik Summons", 2, 0
            });
        }

        bosses.push_back({
            UnitType::VampireLordBoss, "SUPREME EMPEROR VLADRIK XII", "ACT XII ULTIMATE CAMPAIGN BOSS [12-20]", "ACT XII SUPREME FINALE",
            "\"FORTY-EIGHT MILLION BEATING SHADOWS BOW BEFORE MY THRONE!\"",
            "ACT XII 150X FINALE BOSS", "48,000,000 HP (STAGE 12-20)", "250 ETERNAL CARAPACE", "CRIMSON OBLITERATION",
            "480 VISION / 300PX", "STATIONARY / 5-PHASE", "ULTIMATE CAMPAIGN CLEAR",
            "ACT XII 48,000,000 HP SHOWDOWN (STAGE 12-20):\n- 150x power of Stage 5-20 + Phase 6 Possessed Rabbit-Kin Nene resurrection form! Combine Generals, Ultimates & Wu Village Sages to prevail!",
            "The immortal Progenitor at the apex of Act XII (Stage 12-20).",
            240, "Act XII Finale (Stage 12-20)", 1, 0
        });

        bosses.push_back({
            UnitType::VladNeneBoss, "ECLIPSE SUCCUBUS NENE (VLADRIK POSSESSED)", "BOSS FORM II // CORRUPTED RABBIT-KIN SOVEREIGN [PHASE 6]", "NEW SSS FINALE FORM",
            "\"YOUR LITTLE TIME-BUNNY BELONGS TO THE BLOOD ECLIPSE NOW... BOW AND BLEED FOR ME!\"",
            "POSSESSED SUCCUBUS ARCH-SOVEREIGN", "480,000+ HP (1.55X FORM I // 74.4M+ ON 12-20)", "240+ SUCCUBUS AEGIS", "440+ CORRUPT VOLLEY + 45% STEAL",
            "500 VISION / 290PX", "HOVER / PHASE 6 BOSS", "TRUE BOSS DEFEAT REWARD",
            "CORRUPTED SUCCUBUS ECLIPSE KIT (UPGRADED FORM II):\n- RESURRECTION TANK: 1.55x higher MaxHP, +40% Armor & +35% faster crimson multi-card volleys with 45% lifesteal!\n- [SUCCUBUS CHARM PULL]: Corrupts & pulls top defenders forward, seals skills & siphons their HP!\n- [PARADOX HEAL-CURSE & BACKLINE METEORS]: Inflicts -75% Healing Received, strips banners & rains blood meteors on backline!\n- [ECLIPSE MIRROR COCOON + BAT FLANK]: 4.2s -45% DMG barrier + 4% MaxHP regen + backline Bat Stalker ambushes!",
            "When Vladrik's mortal vessel shatters at Stage 5-20..12-20, his ancient soul hijacks Rabbit-Kin Nene's body — sprouting demon bat wings, her signature succubus belly crest, crimson slit eyes, downward fangs, thigh-high vampire boots & a corrupt left-cheek seal.",
            100, "Stage 5-20..12-20 Phase 6 Possession", 1, 0
        });

        // Sort all Codex chapters strictly: Campaign Stage Order in SOLDIERS (1-1..12-19) & Shop Troops/Relics in SHOP!
        for (auto& e : soldiers) {
            if (e.sortOrder == 0) {
                e.sortOrder = e.unlockStage * 100 + ((e.type == UnitType::ColossusCyclops) ? 5 : 0);
            }
        }
        std::stable_sort(soldiers.begin(), soldiers.end(), [](const TomeEntry& a, const TomeEntry& b) {
            if (a.sortOrder != b.sortOrder) return a.sortOrder < b.sortOrder;
            return static_cast<int>(a.type) < static_cast<int>(b.type);
        });
        std::stable_sort(shopItems.begin(), shopItems.end(), [](const TomeEntry& a, const TomeEntry& b) {
            if (a.sortOrder != b.sortOrder) return a.sortOrder < b.sortOrder;
            return static_cast<int>(a.type) < static_cast<int>(b.type);
        });
        for (auto& e : undead) {
            int wuBonus = (e.type >= UnitType::UndeadWuWeakestJiangshi && e.type <= UnitType::UndeadWuAncestralGeneral) ? 500 : 0;
            e.sortOrder = e.unlockStage * 1000 + wuBonus + (e.subFilterKey * 10);
        }
        std::stable_sort(undead.begin(), undead.end(), [](const TomeEntry& a, const TomeEntry& b) {
            return a.sortOrder < b.sortOrder;
        });
        std::stable_sort(bosses.begin(), bosses.end(), [](const TomeEntry& a, const TomeEntry& b) {
            int sa = (a.type == UnitType::VladNeneBoss) ? 9999 : a.unlockStage;
            int sb = (b.type == UnitType::VladNeneBoss) ? 9999 : b.unlockStage;
            return sa < sb;
        });

        // Build unified Chapter VIII: TIER LIST (SSS -> D) across Human, Undead & Vampire
        auto appendToTier = [&](const std::vector<TomeEntry>& src, bool shopTroopsOnly = false) {
            for (const auto& e : src) {
                if (shopTroopsOnly && e.subFilterKey != 3) continue;
                tierList.push_back(e);
            }
        };
        appendToTier(soldiers);
        appendToTier(generals);
        appendToTier(ultimates);
        appendToTier(shopItems, true);
        appendToTier(undead);
        appendToTier(vampires);
        appendToTier(bosses);

        std::stable_sort(tierList.begin(), tierList.end(), [](const TomeEntry& a, const TomeEntry& b) {
            int ta = static_cast<int>(GetUnitTierRank(a.type, a.variantBossMode));
            int tb = static_cast<int>(GetUnitTierRank(b.type, b.variantBossMode));
            if (ta != tb) return ta > tb; // SSS at top down to D
            int fa = GetUnitFactionKind(a.type);
            int fb = GetUnitFactionKind(b.type);
            if (fa != fb) return fa < fb; // Human -> Undead -> Vampire
            if (a.unlockStage != b.unlockStage) return a.unlockStage > b.unlockStage;
            return static_cast<int>(a.type) < static_cast<int>(b.type);
        });
    }

    static int computeRosterPage(int scrollRow, int totalRows, int visibleRows, int totalPages) {
        int vis = std::max(1, visibleRows);
        int maxScroll = std::max(0, totalRows - vis);
        if (scrollRow <= 0 || totalPages <= 1) return 0;
        if (maxScroll > 0 && scrollRow >= maxScroll) return totalPages - 1;
        return std::clamp((scrollRow + vis - 1) / vis, 0, totalPages - 1);
    }

    void handleMouseWheel(short delta, int screenW = 1280, int screenH = 720, const UpgradeManager* upgrades = nullptr) {
        if (upgrades) lastUpgrades = upgrades;
        if (!standaloneTierMode && currentTab == 7) {
            currentTab = 0;
            inChapterMenu = true;
        }
        if (!standaloneTierMode && inChapterMenu) return;
        if (standaloneTierMode && currentTab == 7) {
            TierBoardGeom G = computeTierBoardGeom(screenW, screenH);
            if (hoverMouseX >= G.inspVpX && hoverMouseX <= G.inspVpX + G.inspVpW &&
                hoverMouseY >= G.inspVpY && hoverMouseY <= G.inspVpY + G.inspVpH) {
                float step = (delta > 0) ? 0.16f : -0.16f;
                modelZoom = std::clamp(modelZoom + step, 0.50f, 3.20f);
                return;
            }
            if (hoverMouseX >= G.inspX && hoverMouseX <= G.inspX + G.inspW &&
                hoverMouseY > G.inspVpY + G.inspVpH && hoverMouseY <= G.inspY + G.inspH) {
                float stepI = (delta > 0) ? -42.0f : 42.0f;
                inspScrollY = std::clamp(inspScrollY + stepI, 0.0f, inspMaxScrollY);
                return;
            }
            const auto& filtered = getFilteredIndices(upgrades);
            TierBoardData data = buildTierBoardData(G, filtered);
            tierMaxScrollY = std::max(0.0f, data.totalContentH - G.rowsH);
            float stepY = (delta > 0) ? -86.0f : 86.0f;
            tierScrollY = std::clamp(tierScrollY + stepY, 0.0f, tierMaxScrollY);
            return;
        }
        BookLayout B = computeBookLayout(screenW, screenH);
        bool overPortrait = (hoverMouseX >= B.vpBoxX && hoverMouseX <= B.vpBoxX + B.vpBoxW &&
                             hoverMouseY >= B.vpBoxY && hoverMouseY <= B.vpBoxY + B.vpBoxH);
        if (overPortrait) {
            float step = (delta > 0) ? 0.16f : -0.16f;
            modelZoom = std::clamp(modelZoom + step, 0.50f, 3.20f);
            return;
        }
        // Scroll the Right-Page Almanac Biography box cleanly when cursor rests on the Right Page!
        if (hoverMouseX >= B.rightPageX && hoverMouseY >= rightDocBoxY && rightDocMaxScrollY > 0.0f) {
            float stepR = (delta > 0) ? -58.0f : 58.0f;
            rightDocScrollY = std::clamp(rightDocScrollY + stepR, 0.0f, rightDocMaxScrollY);
            return;
        }
        // Flip full Codex Pages cleanly with mouse wheel (unless zooming 3D diorama or reading Right Page)
        const auto& filtered = getFilteredIndices(upgrades);
        if (filtered.empty()) return;
        int totalRows = std::max(1, ((int)filtered.size() + B.gridCols - 1) / B.gridCols);
        int maxScroll = std::max(0, totalRows - std::max(1, B.visibleRows));
        int perPage = std::max(1, B.gridCols * B.visibleRows);
        int totalPages = std::max(1, ((int)filtered.size() + perPage - 1) / perPage);
        int curPage = computeRosterPage(rosterScrollRow, totalRows, B.visibleRows, totalPages);
        if (delta > 0) {
            if (curPage > 0) {
                curPage--;
                rosterScrollRow = curPage * B.visibleRows;
                selectedIndex = std::clamp(curPage * perPage, 0, std::max(0, (int)filtered.size() - 1));
                rightDocScrollY = 0.0f;
                pendingFlipSfx = true;
            } else if (rosterScrollRow > 0) {
                rosterScrollRow = 0;
                selectedIndex = 0;
                rightDocScrollY = 0.0f;
                pendingFlipSfx = true;
            }
        } else if (delta < 0 && curPage + 1 < totalPages) {
            curPage++;
            rosterScrollRow = std::min(maxScroll, curPage * B.visibleRows);
            selectedIndex = std::clamp(curPage * perPage, 0, std::max(0, (int)filtered.size() - 1));
            rightDocScrollY = 0.0f;
            pendingFlipSfx = true;
        }
    }

    struct HomeChapterCard {
        float x, y, w, h;
        int tabIdx;
    };

    static std::vector<HomeChapterCard> computeHomeChapterCards(const BookLayout& B) {
        std::vector<HomeChapterCard> cards;
        cards.reserve(7);
        float lx = B.leftPageX + 18.0f;
        float lw = B.leftPageW - 36.0f;
        float lStartY = B.pageTopY + 124.0f;
        float lAvailH = std::max(220.0f, B.pageBottomY - 18.0f - lStartY);

        float rx = B.rightPageX + 18.0f;
        float rw = B.rightPageW - 36.0f;
        float rStartY = B.pageTopY + 68.0f;
        float rAvailH = std::max(260.0f, B.pageBottomY - 18.0f - rStartY);

        float gap = 14.0f;
        float leftMaxSq  = std::min((lw - gap) * 0.5f, (lAvailH - gap) * 0.5f);
        float rightMaxSq = std::min((rw - gap) * 0.5f, (rAvailH - gap) * 0.5f);
        float sq = std::floor(std::clamp(std::min(leftMaxSq, rightMaxSq), 116.0f, 224.0f));

        float gridW = sq * 2.0f + gap;
        float gridH = sq * 2.0f + gap;
        float lGridX = lx + std::max(0.0f, (lw - gridW) * 0.5f);
        float lGridY = lStartY + std::max(0.0f, (lAvailH - gridH) * 0.5f);
        cards.push_back({ lGridX, lGridY, sq, sq, 0 });
        cards.push_back({ lGridX + sq + gap, lGridY, sq, sq, 1 });
        cards.push_back({ lx + (lw - sq) * 0.5f, lGridY + sq + gap, sq, sq, 2 });

        float rGridX = rx + std::max(0.0f, (rw - gridW) * 0.5f);
        float rGridY = rStartY + std::max(0.0f, (rAvailH - gridH) * 0.5f);
        for (int i = 0; i < 4; i++) {
            int col = i % 2;
            int row = i / 2;
            cards.push_back({ rGridX + (float)col * (sq + gap), rGridY + (float)row * (sq + gap), sq, sq, 3 + i });
        }
        return cards;
    }

    void handleMouseDown(int mouseX, int mouseY, int screenW, int screenH, const UpgradeManager* upgrades = nullptr) {
        if (upgrades) lastUpgrades = upgrades;
        BookLayout B = computeBookLayout(screenW, screenH);
        if (!standaloneTierMode && currentTab == 7) {
            currentTab = 0;
            inChapterMenu = true;
        }

        // 0. Codex Home / Table of Contents screen (7 Chapters only; NO Tier List inside Codex!)
        if (!standaloneTierMode && inChapterMenu) {
            auto cards = computeHomeChapterCards(B);
            for (const auto& c : cards) {
                if (mouseX >= c.x && mouseX <= c.x + c.w && mouseY >= c.y && mouseY <= c.y + c.h) {
                    inChapterMenu = false;
                    currentTab = c.tabIdx;
                    currentSubFilter = 0;
                    selectedIndex = 0;
                    rosterScrollRow = 0;
                    rightDocScrollY = 0.0f;
                    inspScrollY = 0.0f;
                    modelZoom = 1.0f;
                    modelRotationX = 0.0f;
                    modelRotationY = (c.tabIdx == 1) ? -86.0f : -26.0f;
                    codexWaitTimer = 0.0f;
                    pendingFlipSfx = true;
                    return;
                }
            }
            return;
        }

        // 1. Top-Left "< CODEX HOME" Return Button inside Chapter View (replaces cluttered top tabs)
        if (!standaloneTierMode) {
            float homeX = B.coverX + 20.0f;
            float homeY = B.coverY + 11.0f;
            float homeW = 178.0f;
            float homeH = 32.0f;
            if (mouseX >= homeX && mouseX <= homeX + homeW && mouseY >= homeY && mouseY <= homeY + homeH) {
                inChapterMenu = true;
                isDragging = false;
                isDraggingRightScroll = false;
                pendingFlipSfx = true;
                return;
            }
        }

        // Dedicated TierMaker Web-Board Interaction (Standalone Tier List Mode Only)
        if (standaloneTierMode && currentTab == 7) {
            TierBoardGeom G = computeTierBoardGeom(screenW, screenH);
            // Faction Filter Chips (ALL FACTIONS | HUMAN | UNDEAD | VAMPIRE)
            float fChipW = (G.boardW - 12.0f - 3.0f * 6.0f) / 4.0f;
            for (int c = 0; c < 4; c++) {
                float cx = G.boardX + 4.0f + (float)c * (fChipW + 6.0f);
                if (mouseX >= cx && mouseX <= cx + fChipW && mouseY >= G.factionY && mouseY <= G.factionY + G.factionH) {
                    if (currentSubFilter != c) pendingFlipSfx = true;
                    currentSubFilter = c;
                    selectedIndex = 0;
                    tierScrollY = 0.0f;
                    return;
                }
            }
            // Phase Switcher Chips (OVERALL | EARLY-GAME | MID-GAME | ENDGAME)
            float pChipW = (G.boardW - 12.0f - 3.0f * 6.0f) / 4.0f;
            for (int p = 0; p < 4; p++) {
                float px = G.boardX + 4.0f + (float)p * (pChipW + 6.0f);
                if (mouseX >= px && mouseX <= px + pChipW && mouseY >= G.phaseY && mouseY <= G.phaseY + G.phaseH) {
                    if (tierPhaseMode != p) pendingFlipSfx = true;
                    tierPhaseMode = p;
                    selectedIndex = 0;
                    tierScrollY = 0.0f;
                    return;
                }
            }
            // Tactical Role Filter Chips (ALL ROLES | TANK | MAIN DPS | SUB-DPS | SUPPORT | CONTROL | ECO)
            float rChipW = (G.boardW - 12.0f - 6.0f * 4.0f) / 7.0f;
            for (int r = 0; r < 7; r++) {
                float rx = G.boardX + 4.0f + (float)r * (rChipW + 4.0f);
                if (mouseX >= rx && mouseX <= rx + rChipW && mouseY >= G.roleY && mouseY <= G.roleY + G.roleH) {
                    int newRole = r - 1;
                    if (tierRoleFilter != newRole) pendingFlipSfx = true;
                    tierRoleFilter = newRole;
                    selectedIndex = 0;
                    tierScrollY = 0.0f;
                    return;
                }
            }
            // Tier Quick-Filter Chips (ALL | SSS..D)
            static const int kTierVals[10] = { -1, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
            float tChipW = (G.boardW - 12.0f - 9.0f * 4.0f) / 10.0f;
            for (int c = 0; c < 10; c++) {
                float tx = G.boardX + 4.0f + (float)c * (tChipW + 4.0f);
                if (mouseX >= tx && mouseX <= tx + tChipW && mouseY >= G.tierChipY && mouseY <= G.tierChipY + G.tierChipH) {
                    if (currentTierFilter != kTierVals[c]) pendingFlipSfx = true;
                    currentTierFilter = kTierVals[c];
                    selectedIndex = 0;
                    tierScrollY = 0.0f;
                    return;
                }
            }
            // Right Inspector 3D Model Drag
            if (mouseX >= G.inspVpX && mouseX <= G.inspVpX + G.inspVpW && mouseY >= G.inspVpY && mouseY <= G.inspVpY + G.inspVpH) {
                isDragging = true;
                lastMouseX = mouseX;
                lastMouseY = mouseY;
                return;
            }
            auto filtered = getFilteredIndices();
            TierBoardData data = buildTierBoardData(G, filtered);
            tierMaxScrollY = std::max(0.0f, data.totalContentH - G.rowsH);
            tierScrollY = std::clamp(tierScrollY, 0.0f, tierMaxScrollY);

            // Scrollbar Track Drag/Jump
            float sbX = G.rowsX + G.rowsW + 2.0f;
            if (tierMaxScrollY > 0.0f && mouseX >= sbX - 4.0f && mouseX <= sbX + 14.0f &&
                mouseY >= G.rowsY && mouseY <= G.rowsY + G.rowsH) {
                isDraggingTierScroll = true;
                tierDragStartY = (float)mouseY;
                float pct = std::clamp(((float)mouseY - G.rowsY) / std::max(1.0f, G.rowsH), 0.0f, 1.0f);
                tierScrollY = pct * tierMaxScrollY;
                tierDragStartScroll = tierScrollY;
                return;
            }
            // Bottom Scroll Buttons (SCROLL UP / SCROLL DOWN)
            float navMidX = G.boardX + G.boardW * 0.5f;
            if (mouseY >= G.footerY - 2.0f && mouseY <= G.footerY + 24.0f) {
                if (mouseX >= navMidX - 180.0f && mouseX <= navMidX - 66.0f) {
                    tierScrollY = std::max(0.0f, tierScrollY - G.rowsH * 0.75f);
                    pendingFlipSfx = true;
                    return;
                }
                if (mouseX >= navMidX + 66.0f && mouseX <= navMidX + 180.0f) {
                    tierScrollY = std::min(tierMaxScrollY, tierScrollY + G.rowsH * 0.75f);
                    pendingFlipSfx = true;
                    return;
                }
            }
            // Unit Tiles Hit Test inside Viewport
            if (mouseY >= G.rowsY && mouseY <= G.rowsY + G.rowsH) {
                float virtY = (float)mouseY + tierScrollY;
                for (const auto& tl : data.tiles) {
                    if (mouseX >= tl.x && mouseX <= tl.x + tl.w && virtY >= tl.y && virtY <= tl.y + tl.h) {
                        if (selectedIndex != (int)tl.filteredPos) {
                            pendingFlipSfx = true;
                            inspScrollY = 0.0f;
                        }
                        selectedIndex = (int)tl.filteredPos;
                        return;
                    }
                }
            }
            return;
        }

        // 2. Check Sub-Filter Chips across Top of Left Page
        float leftInnerW = B.rosterW + 14.0f;
        int numChips = getSubFilterCount(currentTab);
        if (numChips > 1) {
            float chipW = std::min(115.0f, (leftInnerW - (float)(numChips - 1) * 5.0f) / (float)numChips);
            for (int c = 0; c < numChips; c++) {
                float cx = B.rosterX + (float)c * (chipW + 5.0f);
                if (mouseX >= cx && mouseX <= cx + chipW && mouseY >= B.filterY && mouseY <= B.filterY + B.filterH) {
                    if (currentSubFilter != c) pendingFlipSfx = true;
                    currentSubFilter = c;
                    selectedIndex = 0;
                    rosterScrollRow = 0;
                    return;
                }
            }
        }

        // 2B. Check Tier Rank Chips (ALL | SSS | SS | S+ | S | A+ | A | B | C | D) on Tier List Tab
        if (currentTab == 7) {
            static const int kTierVals[10] = { -1, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
            float tChipW = (leftInnerW - 9.0f * 3.0f) / 10.0f;
            for (int c = 0; c < 10; c++) {
                float tx = B.rosterX + (float)c * (tChipW + 3.0f);
                if (mouseX >= tx && mouseX <= tx + tChipW && mouseY >= B.tierFilterY && mouseY <= B.tierFilterY + B.tierFilterH) {
                    if (currentTierFilter != kTierVals[c]) pendingFlipSfx = true;
                    currentTierFilter = kTierVals[c];
                    selectedIndex = 0;
                    rosterScrollRow = 0;
                    return;
                }
            }
        }

        // 3. Check Right-Page 3D Diorama Drag Area (+ Preview Idle Pill)
        const auto& filtered = getFilteredIndices(upgrades);
        int nFiltered = (int)filtered.size();
        if (nFiltered > 0 && mouseX >= B.vpBoxX && mouseX <= B.vpBoxX + B.vpBoxW && mouseY >= B.vpBoxY && mouseY <= B.vpBoxY + B.vpBoxH) {
            if (mouseX >= B.vpBoxX + B.vpBoxW - 150.0f && mouseY >= B.vpBoxY + B.vpBoxH - 23.0f) {
                if (selectedIndex >= 0 && selectedIndex < nFiltered) {
                    const TomeEntry& curE = getChapterList(currentTab)[filtered[selectedIndex]];
                    if (curE.type == UnitType::HeroChronoTraveler) {
                        if (codexWaitTimer < 180.0f) {
                            codexWaitTimer = 180.0f;
                            codexGachaAct = ModelDrawer::rollChronoGachaIdleAct(codexGachaAct, codexWaitTimer + mouseX);
                            codexGachaTimer = 0.0f;
                            static const int kActVoices[4] = { 1, 3, 4, 5 };
                            pendingCodexVoice = kActVoices[codexGachaAct];
                            codexVoiceCooldown = 3.5f;
                        } else {
                            // Clicking again while in showcase either rolls another Gacha act or resets if right-half clicked
                            codexWaitTimer = 0.0f;
                            codexGachaAct = -1;
                            codexGachaTimer = 0.0f;
                        }
                        pendingFlipSfx = true;
                        return;
                    }
                }
            }
            isDragging = true;
            lastMouseX = mouseX;
            lastMouseY = mouseY;
            return;
        }

        // Right-Page Scrollbar Click & Drag for Long Lore Chronicles
        float rxBio = B.rightPageX + 18.0f;
        float rwBio = B.rightPageW - 36.0f;
        float sbRightX = rxBio + rwBio - 16.0f;
        if (nFiltered > 0 && rightDocMaxScrollY > 0.0f && rightDocBoxH > 20.0f &&
            mouseX >= sbRightX - 6.0f && mouseX <= rxBio + rwBio + 6.0f &&
            mouseY >= rightDocBoxY && mouseY <= rightDocBoxY + rightDocBoxH) {
            isDraggingRightScroll = true;
            rightDragStartY = (float)mouseY;
            float pct = std::clamp(((float)mouseY - rightDocBoxY) / std::max(1.0f, rightDocBoxH), 0.0f, 1.0f);
            rightDocScrollY = pct * rightDocMaxScrollY;
            rightDragStartScroll = rightDocScrollY;
            return;
        }

        // 4. Check Bottom-Center Left (<) & Right (>) Page-Turn Arrow Buttons
        int totalRows = std::max(1, (nFiltered + B.gridCols - 1) / B.gridCols);
        int maxScroll = std::max(0, totalRows - std::max(1, B.visibleRows));
        int perPage = std::max(1, B.gridCols * B.visibleRows);
        int totalPages = std::max(1, (nFiltered + perPage - 1) / perPage);
        int curPage = computeRosterPage(rosterScrollRow, totalRows, B.visibleRows, totalPages);
        float navMidX = B.coverX + B.coverW * 0.50f;
        if (nFiltered > 0 && mouseY >= B.footerY - 2.0f && mouseY <= B.footerY + 26.0f) {
            // Left Arrow Button: Turn back to previous page of units
            if (mouseX >= navMidX - 196.0f && mouseX <= navMidX - 64.0f) {
                curPage = (curPage - 1 + totalPages) % totalPages;
                rosterScrollRow = std::min(maxScroll, curPage * B.visibleRows);
                selectedIndex = std::clamp(curPage * perPage, 0, nFiltered - 1);
                rightDocScrollY = 0.0f;
                pendingFlipSfx = true;
                return;
            }
            // Right Arrow Button: Flip forward to next page of units
            if (mouseX >= navMidX + 64.0f && mouseX <= navMidX + 196.0f) {
                curPage = (curPage + 1) % totalPages;
                rosterScrollRow = std::min(maxScroll, curPage * B.visibleRows);
                selectedIndex = std::clamp(curPage * perPage, 0, nFiltered - 1);
                rightDocScrollY = 0.0f;
                pendingFlipSfx = true;
                return;
            }
        }

        // 5. Check Visible Tactical Card Grid Slots on Left Page
        int startIdx = rosterScrollRow * B.gridCols;
        int endIdx = std::min(nFiltered, startIdx + B.visibleRows * B.gridCols);
        for (int idx = startIdx; idx < endIdx; idx++) {
            int rel = idx - startIdx;
            int r = rel / B.gridCols;
            int c = rel % B.gridCols;
            float bx = B.rosterX + (float)c * (B.colW + B.colGap);
            float by = B.rosterY + (float)r * (B.rowH + B.rowGap);
            if (mouseX >= bx && mouseX <= bx + B.colW && mouseY >= by && mouseY <= by + B.rowH) {
                if (selectedIndex != idx) {
                    pendingFlipSfx = true;
                    codexWaitTimer = 0.0f;
                    rightDocScrollY = 0.0f;
                    const TomeEntry& picked = getChapterList(currentTab)[filtered[idx]];
                    if (picked.sourceKind == 2 || IsGeneralUnitType(picked.type)) {
                        modelRotationY = -86.0f;
                        modelRotationX = 0.0f;
                    }
                }
                selectedIndex = idx;
                break;
            }
        }
    }

    void handleMouseMove(int mouseX, int mouseY) {
        hoverMouseX = mouseX;
        hoverMouseY = mouseY;
        if (isDraggingTierScroll && tierMaxScrollY > 0.0f) {
            float dy = (float)mouseY - tierDragStartY;
            tierScrollY = std::clamp(tierDragStartScroll + dy * (tierMaxScrollY / 320.0f), 0.0f, tierMaxScrollY);
        }
        if (isDraggingRightScroll && rightDocMaxScrollY > 0.0f) {
            float dy = (float)mouseY - rightDragStartY;
            float span = std::max(60.0f, rightDocBoxH);
            rightDocScrollY = std::clamp(rightDragStartScroll + dy * (rightDocMaxScrollY / span), 0.0f, rightDocMaxScrollY);
        }
        if (isDragging) {
            int dx = mouseX - lastMouseX;
            int dy = mouseY - lastMouseY;
            modelRotationY += (float)dx * 0.85f;
            modelRotationX = std::clamp(modelRotationX + (float)dy * 0.65f, -55.0f, 65.0f);
            lastMouseX = mouseX;
            lastMouseY = mouseY;
        }
    }

    void handleMouseUp() {
        isDragging = false;
        isDraggingTierScroll = false;
        isDraggingRightScroll = false;
    }

    void ensureSelectedRowVisible(const BookLayout& B) {
        int selRow = selectedIndex / B.gridCols;
        if (selRow < rosterScrollRow) rosterScrollRow = selRow;
        if (selRow >= rosterScrollRow + B.visibleRows) rosterScrollRow = std::max(0, selRow - B.visibleRows + 1);
    }

    static int getSubFilterCount(int tab) {
        if (tab == 0) return 6; // All, Melee, Ranged, Support, Siege/Air, Wu Village
        if (tab == 1) return 5; // All (25), Owned, Unowned, Core (8), 5* Recruit
        if (tab == 2) return 4; // All Shop, x-5..20 Relics, Boutique, Shop Troops (50)
        if (tab == 3) return 5; // All, Infantry, Ranged/Mage, Heavy/Cav/Air, Wu Jiangshi
        if (tab == 4) return 4; // All Vampires, Skirmishers/Flyers, Arbalest/Coven, Cavalry/Dukes
        if (tab == 5) return 3; // All, Act Bosses, Calamities
        if (tab == 6) return 1; // Ultimates chapter header
        if (tab == 7) return 4; // Tier List Factions: All, Human, Undead, Vampire
        return 1;
    }

    static const char* getSubFilterLabel(int tab, int chip) {
        if (tab == 0) {
            static const char* kS[6] = { "ALL", "MELEE", "RANGED", "SUPPORT", "SIEGE/AIR", "WU VILLAGE" };
            return kS[std::clamp(chip, 0, 5)];
        }
        if (tab == 1) {
            static const char* kG[5] = { "ALL (25)", "OWNED", "UNOWNED", "CORE (8)", "5* RECRUIT" };
            return kG[std::clamp(chip, 0, 4)];
        }
        if (tab == 2) {
            static const char* kSh[4] = { "ALL SHOP", "x-5..20 RELICS", "BOUTIQUE", "SHOP TROOPS" };
            return kSh[std::clamp(chip, 0, 3)];
        }
        if (tab == 3) {
            static const char* kU[5] = { "ALL", "INFANTRY", "RANGED/MAGE", "HEAVY/AIR", "WU JIANSHI" };
            return kU[std::clamp(chip, 0, 4)];
        }
        if (tab == 4) {
            static const char* kV[4] = { "ALL VAMPIRES", "THRALL / FLY", "COVEN / ARBALEST", "CAVALRY / LORDS" };
            return kV[std::clamp(chip, 0, 3)];
        }
        if (tab == 5) {
            static const char* kB[3] = { "ALL BOSSES", "CAMPAIGN BOSSES", "CALAMITY MINI-BOSS" };
            return kB[std::clamp(chip, 0, 2)];
        }
        if (tab == 6) {
            return "ALL 10 X-10 / X-20 APEX SACRIFICE ULTIMATES";
        }
        if (tab == 7) {
            static const char* kT[4] = { "ALL FACTIONS", "HUMAN", "UNDEAD", "VAMPIRE" };
            return kT[std::clamp(chip, 0, 3)];
        }
        return "ALL (25) GENERALS";
    }

    static void drawPadlockIcon(float cx, float cy, float size, const Color4& col) {
        float bw = size * 0.72f;
        float bh = size * 0.55f;
        float r = bw * 0.34f;
        float sx = cx;
        float sy = cy - bh * 0.45f;
        glColor4f(col.r, col.g, col.b, col.a);
        glLineWidth(std::max(1.8f, size * 0.12f));
        glBegin(GL_LINE_STRIP);
        for (int s = 0; s <= 12; s++) {
            float ang = 3.14159f * (float)s / 12.0f;
            glVertex2f(sx - std::cos(ang) * r, sy - std::sin(ang) * r * 0.95f);
        }
        glEnd();
        glLineWidth(1.0f);
        UIRenderer::drawRect(cx - bw * 0.5f, cy - bh * 0.45f, bw, bh, col, true, Color4(0.15f, 0.12f, 0.08f, col.a));
        UIRenderer::drawRect(cx - size * 0.07f, cy - bh * 0.22f, size * 0.14f, size * 0.18f, Color4(0.08f, 0.09f, 0.12f, col.a));
    }

    static std::vector<std::string> wrapInkText(const std::string& raw, float maxPx, float fontSize) {
        std::vector<std::string> lines;
        size_t pStart = 0;
        while (pStart < raw.size()) {
            size_t nl = raw.find('\n', pStart);
            if (nl == std::string::npos) nl = raw.size();
            size_t pLen = nl - pStart;
            if (pLen == 0) {
                lines.push_back("");
                pStart = nl + 1;
                continue;
            }
            std::string para = raw.substr(pStart, pLen);
            if (UIRenderer::getStringWidth(para, fontSize) <= maxPx) {
                lines.push_back(para);
                pStart = nl + 1;
                continue;
            }
            std::string indent = (para[0] == '-') ? "  " : "";
            size_t wStart = 0;
            std::string cur;
            while (wStart < para.size()) {
                while (wStart < para.size() && (para[wStart] == ' ' || para[wStart] == '\t' || para[wStart] == '\r')) ++wStart;
                if (wStart >= para.size()) break;
                size_t wEnd = wStart;
                while (wEnd < para.size() && para[wEnd] != ' ' && para[wEnd] != '\t' && para[wEnd] != '\r') ++wEnd;
                std::string word = para.substr(wStart, wEnd - wStart);
                wStart = wEnd;
                std::string candidate = cur.empty() ? word : (cur + " " + word);
                if (!cur.empty() && UIRenderer::getStringWidth(candidate, fontSize) > maxPx) {
                    lines.push_back(cur);
                    cur = indent + word;
                } else {
                    cur = candidate;
                }
            }
            if (!cur.empty()) lines.push_back(cur);
            pStart = nl + 1;
        }
        return lines;
    }

    static void drawWrappedInk(const std::string& raw, float x, float& y, float maxPx, float fontSize, float lineStep, const Color4& col, float maxY) {
        auto lines = wrapInkText(raw, maxPx, fontSize);
        for (const auto& ln : lines) {
            if (y + lineStep > maxY) break;
            if (!ln.empty()) {
                UIRenderer::drawString(ln, x, y, fontSize, col);
            }
            y += lineStep;
        }
    }

    static void drawBrassCornerPlate(float x, float y, float w, float h, int corner) {
        // corner: 0=TL, 1=TR, 2=BL, 3=BR
        Color4 brass(0.84f, 0.66f, 0.24f, 0.96f);
        Color4 rim(0.45f, 0.30f, 0.08f, 1.0f);
        float t = 7.0f;
        if (corner == 0) {
            UIRenderer::drawRect(x, y, w, t, brass, true, rim);
            UIRenderer::drawRect(x, y, t, h, brass, true, rim);
        } else if (corner == 1) {
            UIRenderer::drawRect(x - w, y, w, t, brass, true, rim);
            UIRenderer::drawRect(x - t, y, t, h, brass, true, rim);
        } else if (corner == 2) {
            UIRenderer::drawRect(x, y - t, w, t, brass, true, rim);
            UIRenderer::drawRect(x, y - h, t, h, brass, true, rim);
        } else {
            UIRenderer::drawRect(x - w, y - t, w, t, brass, true, rim);
            UIRenderer::drawRect(x - t, y - h, t, h, brass, true, rim);
        }
    }

    static Color4 getAvatarBackdrop(int tabIdx, const TomeEntry& item) {
        if (tabIdx == 1) return Color4(0.08f, 0.22f, 0.28f, 0.98f); // Generals
        if (tabIdx == 2) return Color4(0.22f, 0.14f, 0.06f, 0.98f); // Shop & Milestones
        if (tabIdx == 3) return Color4(0.08f, 0.16f, 0.11f, 0.98f); // Undead
        if (tabIdx == 4) return Color4(0.26f, 0.07f, 0.10f, 0.98f); // Vampires
        if (tabIdx == 5) return Color4(0.20f, 0.08f, 0.24f, 0.98f); // Bosses
        (void)item;
        return Color4(0.10f, 0.16f, 0.28f, 0.98f);                  // Soldiers
    }

    struct CodexAvatarDraw {
        const TomeEntry* entry;
        bool unlocked;
        float x, y, w, h;
        float yawDeg;
        float boxX, boxY, boxW;
        int rankIndex;
    };

    static std::string compactCostTag(const TomeEntry& item) {
        const std::string& s = item.costOrBounty;
        if (s.empty()) return "";
        if (s.find("FREE") != std::string::npos) return "FREE";
        if (s.find("GOLD") != std::string::npos) {
            size_t sp = s.find(' ');
            return (sp != std::string::npos ? s.substr(0, sp) : s) + "G";
        }
        if (s.find("BOUNTY ") == 0) {
            std::string rest = s.substr(7);
            size_t sp = rest.find(' ');
            return "+" + (sp != std::string::npos ? rest.substr(0, sp) : rest);
        }
        if (s.size() <= 7) return s;
        return s.substr(0, 7);
    }

    void renderTierListWebMode(int screenW, int screenH, float animTime, const UpgradeManager& upgrades,
                               const std::vector<size_t>& filtered, const TierBoardGeom& G, const TierBoardData& data) {
        const TomeEntry& entry = tierList[filtered[selectedIndex]];
        bool isUnlocked = isEntryUnlocked(entry, upgrades);
        int eFaction = GetUnitFactionKind(entry.type);
        bool isNightSide = (eFaction != 0);

        // Dark TierMaker Web Container inside Almanac Cover
        UIRenderer::drawRect(G.outerX, G.outerY, G.outerW, G.outerH, Color4(0.06f, 0.08f, 0.13f, 0.99f), true, Color4(0.86f, 0.68f, 0.24f, 0.85f));
        UIRenderer::drawRect(G.boardX, G.boardY, G.boardW, G.boardH, Color4(0.08f, 0.11f, 0.17f, 0.98f), true, Color4(0.24f, 0.30f, 0.42f, 0.90f));

        // Left Board Header
        UIRenderer::drawString("WEB-STYLE FACTION TIER LIST (SSS -> D)", G.boardX + 6.0f, G.boardY + 6.0f, 12.2f, Color4(0.98f, 0.82f, 0.30f));
        char countHdr[64];
        std::snprintf(countHdr, sizeof(countHdr), "SHOWING %d RANKED SPECIMENS", (int)filtered.size());
        UIRenderer::drawString(countHdr, G.boardX + G.boardW - 205.0f, G.boardY + 7.5f, 9.5f, Color4(0.68f, 0.82f, 0.96f));

        // Row 1: Faction Switcher Bar (ALL FACTIONS | HUMAN | UNDEAD | VAMPIRE)
        static const char* kFactLabels[4] = { "ALL FACTIONS", "HUMAN KINGDOM", "UNDEAD HORDE", "VAMPIRE DOMINION" };
        static const Color4 kFactCols[4] = {
            Color4(0.96f, 0.78f, 0.24f), Color4(0.32f, 0.92f, 0.56f), Color4(0.62f, 0.54f, 1.00f), Color4(1.00f, 0.34f, 0.42f)
        };
        float fChipW = (G.boardW - 12.0f - 3.0f * 6.0f) / 4.0f;
        for (int c = 0; c < 4; c++) {
            float cx = G.boardX + 4.0f + (float)c * (fChipW + 6.0f);
            bool selF = (currentSubFilter == c);
            Color4 fBg = selF ? Color4(kFactCols[c].r * 0.24f, kFactCols[c].g * 0.24f, kFactCols[c].b * 0.24f, 0.98f)
                              : Color4(0.11f, 0.14f, 0.21f, 0.95f);
            Color4 fBd = selF ? kFactCols[c] : Color4(0.28f, 0.34f, 0.46f, 0.85f);
            UIRenderer::drawRect(cx, G.factionY, fChipW, G.factionH, fBg, true, fBd);
            UIRenderer::drawStringCentered(kFactLabels[c], cx + fChipW * 0.5f, G.factionY + 6.0f, 9.0f,
                                           selF ? kFactCols[c] : Color4(0.80f, 0.86f, 0.94f));
        }

        // Row 2: Phase Switcher Bar (OVERALL | EARLY-GAME | MID-GAME | ENDGAME)
        static const char* kPhaseLabels[4] = { "OVERALL META", "EARLY-GAME", "MID-GAME", "ENDGAME" };
        static const Color4 kPhaseCols[4] = {
            Color4(0.96f, 0.84f, 0.34f), Color4(0.45f, 1.0f, 0.62f), Color4(0.42f, 0.88f, 1.0f), Color4(0.96f, 0.45f, 0.85f)
        };
        float pChipW = (G.boardW - 12.0f - 3.0f * 6.0f) / 4.0f;
        for (int p = 0; p < 4; p++) {
            float px = G.boardX + 4.0f + (float)p * (pChipW + 6.0f);
            bool selP = (tierPhaseMode == p);
            Color4 pBg = selP ? Color4(kPhaseCols[p].r * 0.24f, kPhaseCols[p].g * 0.24f, kPhaseCols[p].b * 0.24f, 0.98f)
                              : Color4(0.10f, 0.13f, 0.20f, 0.95f);
            UIRenderer::drawRect(px, G.phaseY, pChipW, G.phaseH, pBg, true, selP ? kPhaseCols[p] : Color4(0.26f, 0.32f, 0.44f));
            UIRenderer::drawStringCentered(kPhaseLabels[p], px + pChipW * 0.5f, G.phaseY + 4.0f, 8.2f,
                                           selP ? kPhaseCols[p] : Color4(0.76f, 0.82f, 0.90f));
        }

        // Row 3: Tactical Role Filter Bar (ALL ROLES | TANK | MAIN DPS | SUB-DPS | SUPPORT | CONTROL | ECO)
        static const char* kRoleLabels[7] = { "ALL ROLES", "TANK", "MAIN DPS", "SUB-DPS", "SUPPORT", "CONTROL", "ECO" };
        static const Color4 kRoleCols[7] = {
            Color4(0.96f, 0.84f, 0.34f), Color4(0.36f, 0.72f, 1.0f), Color4(1.0f, 0.38f, 0.34f),
            Color4(1.0f, 0.62f, 0.24f),  Color4(0.38f, 0.96f, 0.58f), Color4(0.74f, 0.52f, 1.0f), Color4(1.0f, 0.86f, 0.28f)
        };
        float rChipW = (G.boardW - 12.0f - 6.0f * 4.0f) / 7.0f;
        for (int r = 0; r < 7; r++) {
            float rx = G.boardX + 4.0f + (float)r * (rChipW + 4.0f);
            bool selR = (tierRoleFilter == r - 1);
            Color4 rBg = selR ? Color4(kRoleCols[r].r * 0.24f, kRoleCols[r].g * 0.24f, kRoleCols[r].b * 0.24f, 0.98f)
                              : Color4(0.10f, 0.13f, 0.20f, 0.95f);
            UIRenderer::drawRect(rx, G.roleY, rChipW, G.roleH, rBg, true, selR ? kRoleCols[r] : Color4(0.26f, 0.32f, 0.44f));
            UIRenderer::drawStringCentered(kRoleLabels[r], rx + rChipW * 0.5f, G.roleY + 4.0f, 7.6f,
                                           selR ? kRoleCols[r] : Color4(0.76f, 0.82f, 0.90f));
        }

        // Row 4: TierMaker Grade Filter Chips (ALL | SSS | SS | S+ | S | A+ | A | B | C | D)
        static const int kTierVals[10] = { -1, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
        static const char* kTierNames[10] = { "ALL", "SSS", "SS", "S+", "S", "A+", "A", "B", "C", "D" };
        float tChipW = (G.boardW - 12.0f - 9.0f * 4.0f) / 10.0f;
        for (int c = 0; c < 10; c++) {
            float tx = G.boardX + 4.0f + (float)c * (tChipW + 4.0f);
            bool selT = (currentTierFilter == kTierVals[c]);
            Color4 tCol = (kTierVals[c] >= 0) ? getTierMakerRowColor(static_cast<TierRank>(kTierVals[c])) : Color4(0.96f, 0.84f, 0.34f);
            Color4 tBg = selT ? tCol : Color4(0.12f, 0.15f, 0.22f, 0.96f);
            UIRenderer::drawRect(tx, G.tierChipY, tChipW, G.tierChipH, tBg, true, tCol);
            UIRenderer::drawStringCentered(kTierNames[c], tx + tChipW * 0.5f, G.tierChipY + 4.5f, 8.8f,
                                           selT ? Color4(0.06f, 0.08f, 0.12f) : tCol);
        }

        // Scrollable TierMaker Web Rows Viewport
        UIRenderer::drawRect(G.rowsX, G.rowsY, G.rowsW, G.rowsH, Color4(0.05f, 0.07f, 0.11f, 0.98f), true, Color4(0.20f, 0.25f, 0.36f));

        glEnable(GL_SCISSOR_TEST);
        glScissor((int)G.rowsX, screenH - (int)(G.rowsY + G.rowsH), (int)G.rowsW, (int)G.rowsH);

        for (const auto& rb : data.rows) {
            float ry = rb.y - tierScrollY;
            if (ry + rb.h < G.rowsY || ry > G.rowsY + G.rowsH) continue;

            TierRank tr = static_cast<TierRank>(rb.tierIdx);
            Color4 rowHdrCol = getTierMakerRowColor(tr);
            // Tier Row Outer Lane
            UIRenderer::drawRect(G.rowsX + 2.0f, ry, G.rowsW - 4.0f, rb.h, Color4(0.10f, 0.13f, 0.20f, 0.98f), true, Color4(0.22f, 0.27f, 0.38f, 0.95f));
            // Solid Colored TierMaker Grade Block on Left
            UIRenderer::drawRect(G.rowsX + 2.0f, ry, G.labelW, rb.h, rowHdrCol, true, Color4(0.08f, 0.10f, 0.14f, 0.90f));
            if (tr == TierRank::SSS) {
                UIRenderer::drawRect(G.rowsX + 4.0f, ry + 2.0f, G.labelW - 4.0f, 3.0f, Color4(1.0f, 0.92f, 0.40f));
            }
            float lblMidY = std::clamp(ry + rb.h * 0.5f, G.rowsY + 22.0f, G.rowsY + G.rowsH - 22.0f);
            UIRenderer::drawStringCentered(GetTierRankLabel(tr), G.rowsX + 2.0f + G.labelW * 0.5f, lblMidY - 11.0f, 16.0f, Color4(0.07f, 0.08f, 0.11f));
            UIRenderer::drawStringCentered("(" + std::to_string(rb.count) + ")", G.rowsX + 2.0f + G.labelW * 0.5f, lblMidY + 8.0f, 8.5f, Color4(0.12f, 0.14f, 0.18f));
        }

        const TomeEntry* hoveredItem = nullptr;
        for (const auto& tl : data.tiles) {
            float ty = tl.y - tierScrollY;
            if (ty + tl.h < G.rowsY || ty > G.rowsY + G.rowsH) continue;

            const TomeEntry& item = tierList[filtered[tl.filteredPos]];
            bool slotUnlocked = isEntryUnlocked(item, upgrades);
            bool isSel = ((int)tl.filteredPos == selectedIndex);
            bool isHovered = (hoverMouseX >= tl.x && hoverMouseX <= tl.x + tl.w &&
                              hoverMouseY >= ty && hoverMouseY <= ty + tl.h &&
                              hoverMouseY >= G.rowsY && hoverMouseY <= G.rowsY + G.rowsH);
            if (isHovered) hoveredItem = &item;

            Color4 tBg = isSel ? Color4(0.24f, 0.22f, 0.12f, 0.98f) : (isHovered ? Color4(0.16f, 0.21f, 0.31f, 0.98f) : Color4(0.12f, 0.16f, 0.24f, 0.96f));
            Color4 tBd = isSel ? Color4(1.0f, 0.86f, 0.24f, 1.0f) : (isHovered ? Color4(0.55f, 0.80f, 1.0f, 0.95f) : Color4(0.26f, 0.32f, 0.44f, 0.85f));
            UIRenderer::drawRect(tl.x, ty, tl.w, tl.h, tBg, true, tBd);

            // Baked 3D Portrait Quad (Enlarged in standalone Tier List for crisp visibility)
            float avS = std::min(tl.w - 10.0f, tl.h - 24.0f);
            float avX = tl.x + (tl.w - avS) * 0.5f, avY = ty + 3.0f;
            uint64_t tKey = makeTierThumbKey(item);
            auto tIt = tierThumbCache.find(tKey);
            if (tIt != tierThumbCache.end() && tIt->second != 0) {
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, tIt->second);
                if (slotUnlocked) glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                else              glColor4f(0.26f, 0.26f, 0.30f, 0.85f);
                glBegin(GL_QUADS);
                glTexCoord2f(0.0f, 1.0f); glVertex2f(avX, avY);
                glTexCoord2f(1.0f, 1.0f); glVertex2f(avX + avS, avY);
                glTexCoord2f(1.0f, 0.0f); glVertex2f(avX + avS, avY + avS);
                glTexCoord2f(0.0f, 0.0f); glVertex2f(avX, avY + avS);
                glEnd();
                glBindTexture(GL_TEXTURE_2D, 0);
                glDisable(GL_TEXTURE_2D);
            } else {
                UIRenderer::drawRect(avX, avY, avS, avS, Color4(0.14f, 0.18f, 0.26f));
            }
            if (!slotUnlocked) {
                drawPadlockIcon(avX + avS - 6.0f, avY + avS - 6.0f, 10.0f, Color4(0.98f, 0.42f, 0.36f));
            }

            // Tactical Role Mini-Pill anchored cleanly at bottom-left of portrait so it never blocks the head!
            {
                UnitRoleInfo tRole = GetUnitKuroRoleInfo(item.type);
                static const char* kRoleAbbr[6] = { "TNK", "DPS", "SUB", "SUP", "CTL", "ECO" };
                const char* rAbr = kRoleAbbr[std::clamp(static_cast<int>(tRole.category), 0, 5)];
                float badgeW = (tl.w >= 78.0f) ? 26.0f : 22.0f;
                float badgeH = (tl.w >= 78.0f) ? 13.0f : 11.0f;
                float badgeY = avY + avS - badgeH;
                UIRenderer::drawRect(avX + 1.0f, badgeY, badgeW, badgeH, Color4(0.05f, 0.07f, 0.11f, 0.92f), true, tRole.color);
                UIRenderer::drawStringCentered(rAbr, avX + 1.0f + badgeW * 0.5f, badgeY + 1.5f, (tl.w >= 78.0f) ? 7.2f : 6.4f, tRole.color);
            }

            // Phase Rank Shift Indicator (+N / -N vs OVERALL) when viewing Early / Mid / Endgame
            if (tierPhaseMode > 0) {
                int baseRank = static_cast<int>(GetUnitTierRank(item.type, item.variantBossMode));
                int phRank   = static_cast<int>(GetUnitTierRankForPhase(item.type, tierPhaseMode, item.variantBossMode));
                int delta = phRank - baseRank;
                if (delta != 0) {
                    Color4 dCol = (delta > 0) ? Color4(0.35f, 1.0f, 0.55f) : Color4(1.0f, 0.38f, 0.36f);
                    std::string dStr = (delta > 0) ? ("+" + std::to_string(delta)) : std::to_string(delta);
                    UIRenderer::drawRect(tl.x + tl.w - 22.0f, ty + 2.0f, 20.0f, 12.0f, Color4(0.06f, 0.08f, 0.12f, 0.94f), true, dCol);
                    UIRenderer::drawStringCentered(dStr, tl.x + tl.w - 12.0f, ty + 3.5f, 7.0f, dCol);
                }
            }

            // Bottom Tile Caption
            std::string shortNm = item.name;
            size_t maxChars = (tl.w >= 78.0f) ? 12 : 9;
            if (shortNm.size() > maxChars) shortNm = shortNm.substr(0, maxChars - 1) + ".";
            UIRenderer::drawStringCentered(shortNm, tl.x + tl.w * 0.5f, ty + tl.h - 15.0f, (tl.w >= 78.0f) ? 8.2f : 7.3f,
                                           isSel ? Color4(1.0f, 0.92f, 0.45f) : (slotUnlocked ? Color4(0.92f, 0.95f, 1.0f) : Color4(0.60f, 0.64f, 0.72f)));
        }

        glDisable(GL_SCISSOR_TEST);

        if (hoveredItem != nullptr) {
            float tipW = 290.0f;
            float tipH = 74.0f;
            float tipX = std::clamp((float)hoverMouseX + 16.0f, 8.0f, (float)screenW - tipW - 8.0f);
            float tipY = std::clamp((float)hoverMouseY - tipH - 8.0f, 8.0f, (float)screenH - tipH - 8.0f);
            UnitRoleInfo hRole = GetUnitKuroRoleInfo(hoveredItem->type);
            UIRenderer::drawRect(tipX, tipY, tipW, tipH, Color4(0.05f, 0.08f, 0.13f, 0.98f), true, hRole.color);
            UIRenderer::drawString(hoveredItem->name, tipX + 10.0f, tipY + 7.0f, 9.2f, Color4(1.0f, 0.92f, 0.36f));
            UIRenderer::drawString(std::string("ROLE: ") + hRole.roleTitle + "  [" + hRole.tag1 + " | " + hRole.tag2 + "]",
                                   tipX + 10.0f, tipY + 24.0f, 7.6f, hRole.color);
            static const char* kPhShort[4] = { "ALL", "EARLY", "MID", "END" };
            float bxW = (tipW - 20.0f - 12.0f) / 4.0f;
            for (int ph = 0; ph < 4; ph++) {
                TierRank pr = GetUnitTierRankForPhase(hoveredItem->type, ph, hoveredItem->variantBossMode);
                Color4 pc = getTierMakerRowColor(pr);
                float bx = tipX + 10.0f + (float)ph * (bxW + 4.0f);
                float by = tipY + 42.0f;
                UIRenderer::drawRect(bx, by, bxW, 24.0f,
                                     (ph == tierPhaseMode) ? Color4(pc.r * 0.25f, pc.g * 0.25f, pc.b * 0.25f, 0.98f)
                                                           : Color4(0.10f, 0.13f, 0.19f, 0.95f),
                                     true, pc);
                UIRenderer::drawStringCentered(std::string(kPhShort[ph]) + ": " + GetTierRankLabel(pr),
                                               bx + bxW * 0.5f, by + 6.0f, 7.2f, pc);
            }
        }

        // Right Vertical Scrollbar on Tier Board
        float sbX = G.rowsX + G.rowsW + 3.0f;
        UIRenderer::drawRect(sbX, G.rowsY, 9.0f, G.rowsH, Color4(0.12f, 0.16f, 0.24f), true, Color4(0.28f, 0.34f, 0.48f));
        if (tierMaxScrollY > 0.0f) {
            float visFrac = std::clamp(G.rowsH / std::max(1.0f, data.totalContentH), 0.10f, 1.0f);
            float thumbH = G.rowsH * visFrac;
            float thumbY = G.rowsY + (tierScrollY / tierMaxScrollY) * (G.rowsH - thumbH);
            UIRenderer::drawRect(sbX + 1.0f, thumbY, 7.0f, thumbH, Color4(0.96f, 0.76f, 0.24f), true, Color4(1.0f, 0.92f, 0.55f));
        }

        // Bottom Navigation Bar (< SCROLL UP | POSITION | SCROLL DOWN >)
        float navMidX = G.boardX + G.boardW * 0.5f;
        UIRenderer::drawRect(navMidX - 180.0f, G.footerY, 114.0f, 22.0f, Color4(0.14f, 0.20f, 0.30f), true, Color4(0.92f, 0.74f, 0.26f));
        UIRenderer::drawStringCentered("< SCROLL UP", navMidX - 123.0f, G.footerY + 5.0f, 8.8f, Color4(1.0f, 0.94f, 0.76f));

        int pctScroll = (tierMaxScrollY > 1.0f) ? (int)std::lround((tierScrollY / tierMaxScrollY) * 100.0f) : 0;
        char footBuf[48];
        std::snprintf(footBuf, sizeof(footBuf), "%d%% (%d UNITS)", pctScroll, (int)filtered.size());
        UIRenderer::drawStringCentered(footBuf, navMidX, G.footerY + 5.0f, 9.0f, Color4(0.84f, 0.90f, 0.98f));

        UIRenderer::drawRect(navMidX + 66.0f, G.footerY, 114.0f, 22.0f, Color4(0.14f, 0.20f, 0.30f), true, Color4(0.92f, 0.74f, 0.26f));
        UIRenderer::drawStringCentered("SCROLL DOWN >", navMidX + 123.0f, G.footerY + 5.0f, 8.8f, Color4(1.0f, 0.94f, 0.76f));

        // Right Inspector Sidebar (Selected Unit Live 3D Showcase & Full Dossier)
        UIRenderer::drawRect(G.inspX, G.inspY, G.inspW, G.inspH, Color4(0.08f, 0.11f, 0.17f, 0.98f), true, Color4(0.32f, 0.40f, 0.54f, 0.90f));
        UIRenderer::drawRect(G.inspVpX - 2.0f, G.inspVpY - 2.0f, G.inspVpW + 4.0f, G.inspVpH + 4.0f,
                             Color4(0.14f, 0.18f, 0.26f), true, getTierMakerRowColor(GetUnitTierRankForPhase(entry.type, tierPhaseMode, entry.variantBossMode)));
        if (!isUnlocked) {
            UIRenderer::drawRect(G.inspVpX, G.inspVpY, G.inspVpW, G.inspVpH, Color4(0.08f, 0.08f, 0.10f));
        } else if (isNightSide) {
            UIRenderer::drawRect(G.inspVpX, G.inspVpY, G.inspVpW, G.inspVpH, Color4(0.08f, 0.09f, 0.20f));
            UIRenderer::drawRect(G.inspVpX, G.inspVpY + G.inspVpH * 0.58f, G.inspVpW, G.inspVpH * 0.42f, Color4(0.14f, 0.16f, 0.28f));
        } else {
            UIRenderer::drawRect(G.inspVpX, G.inspVpY, G.inspVpW, G.inspVpH, Color4(0.24f, 0.50f, 0.74f));
            UIRenderer::drawRect(G.inspVpX, G.inspVpY + G.inspVpH * 0.58f, G.inspVpW, G.inspVpH * 0.42f, Color4(0.18f, 0.44f, 0.20f));
        }

        // Specimen Full-Text Scrollable Dossier below 3D Diorama (100% Unclipped!)
        float sy = G.inspVpY + G.inspVpH + 8.0f;
        float sx = G.inspX + 10.0f;
        float sw = G.inspW - 20.0f;
        float bodyBottom = G.inspY + G.inspH - 10.0f;
        float bodyH = std::max(100.0f, bodyBottom - sy);

        TierRank eTr = GetUnitTierRankForPhase(entry.type, tierPhaseMode, entry.variantBossMode);
        Color4 trCol = getTierMakerRowColor(eTr);

        auto measureWrapped = [&](const std::string& raw, float widthPx, float fontSz) {
            return wrapInkText(raw, widthPx, fontSz);
        };
        auto nameLines = measureWrapped(isUnlocked ? entry.name : (entry.name + " [LOCKED]"), sw - 64.0f, 13.5f);
        auto subLines  = measureWrapped(std::string(GetUnitRaceLabel(entry.type)) + " | " + entry.title + " | " + entry.subClass, sw - 64.0f, 9.6f);

        float headerH = std::max(38.0f, (float)nameLines.size() * 17.5f + (float)subLines.size() * 14.0f + 8.0f);
        float statH = isUnlocked ? 96.0f : 60.0f;

        if (cachedInspTab != currentTab || cachedInspSel != selectedIndex ||
            cachedInspFilter != currentSubFilter || cachedInspPhase != tierPhaseMode ||
            cachedInspRole != tierRoleFilter || cachedInspTier != currentTierFilter ||
            cachedInspUnl != isUnlocked || std::abs(cachedInspW - sw) > 1.5f) {
            cachedInspTab = currentTab;
            cachedInspSel = selectedIndex;
            cachedInspFilter = currentSubFilter;
            cachedInspPhase = tierPhaseMode;
            cachedInspRole = tierRoleFilter;
            cachedInspTier = currentTierFilter;
            cachedInspUnl = isUnlocked;
            cachedInspW = sw;
            cachedInspLines.clear();
            cachedInspTotalH = 0.0f;

            auto pushSec = [&](const std::string& hdr, const std::string& body, const Color4& hCol, const Color4& bCol) {
                cachedInspLines.push_back({ hdr, 13.5f, 22.0f, hCol, true });
                cachedInspTotalH += 22.0f;
                for (const auto& ln : measureWrapped(body, sw - 26.0f, 12.0f)) {
                    bool isChap = (ln.rfind("===", 0) == 0);
                    float fSz = isChap ? 13.5f : 12.0f;
                    float stp = isChap ? 24.0f : (ln.empty() ? 10.0f : 19.5f);
                    Color4 colUse = isChap ? Color4(1.0f, 0.88f, 0.36f) : bCol;
                    cachedInspLines.push_back({ ln, fSz, stp, colUse, isChap });
                    cachedInspTotalH += stp;
                }
                cachedInspLines.push_back({ "", 12.0f, 10.0f, bCol, false });
                cachedInspTotalH += 10.0f;
            };

            if (isUnlocked && (entry.sourceKind == 1 || entry.sourceKind == 2)) {
                std::string mStr;
                if (upgrades.hasUnitBuff(entry.type, 0)) mStr += "[HARD +10% ATK] ";
                if (upgrades.hasUnitBuff(entry.type, 1)) mStr += "[V.HARD -15% COST] ";
                if (upgrades.hasUnitBuff(entry.type, 2)) mStr += "[NIGHTMARE +25% HP] ";
                if (upgrades.hasUnitBuff(entry.type, 3)) mStr += "[ULT +45% SPD]";
                if (!mStr.empty()) {
                    pushSec("DIFFICULTY MASTERY BUFFS:", mStr, Color4(0.48f, 0.98f, 0.58f), Color4(0.92f, 1.0f, 0.88f));
                }
            }
            if (isUnlocked) {
                pushSec("SPECIAL & TACTICAL TRAITS:", entry.special, Color4(1.0f, 0.56f, 0.50f), Color4(0.94f, 0.96f, 1.00f));
                pushSec("ALMANAC BIOGRAPHY & QUOTE:", entry.lore + "\n\n" + entry.quote, Color4(1.0f, 0.86f, 0.36f), Color4(0.93f, 0.95f, 0.99f));
            } else {
                pushSec("UNLOCK REQUIREMENT:", "- " + entry.unlockRequirement + "\n- Clear campaign stages and bosses to reveal complete combat stats.",
                        Color4(1.0f, 0.48f, 0.44f), Color4(0.94f, 0.96f, 1.00f));
                pushSec("CHRONICLE / FIELD NOTE:", entry.lore + "\n\n" + entry.quote, Color4(1.0f, 0.86f, 0.36f), Color4(0.88f, 0.92f, 0.98f));
            }
        }

        float totalDocH = headerH + 6.0f + statH + 12.0f + cachedInspTotalH + 12.0f;
        inspMaxScrollY = std::max(0.0f, totalDocH - bodyH);
        inspScrollY = std::clamp(inspScrollY, 0.0f, inspMaxScrollY);

        glEnable(GL_SCISSOR_TEST);
        glScissor((int)sx - 2, screenH - (int)(sy + bodyH), (int)sw + 4, (int)bodyH);

        float drawY = sy - inspScrollY;
        // Tier Badge + Full Unclipped Title & Subtitle
        UIRenderer::drawRect(sx, drawY, 52.0f, 30.0f, trCol, true, Color4(1, 1, 1, 0.90f));
        UIRenderer::drawStringCentered(GetTierRankLabel(eTr), sx + 26.0f, drawY + 6.5f, 14.5f, Color4(0.06f, 0.08f, 0.12f));

        float hdrCursor = drawY;
        for (const auto& nl : nameLines) {
            UIRenderer::drawString(nl, sx + 60.0f, hdrCursor, 13.4f, isUnlocked ? Color4(1.0f, 0.97f, 0.88f) : Color4(1.0f, 0.56f, 0.50f));
            hdrCursor += 15.5f;
        }
        for (const auto& sl : subLines) {
            UIRenderer::drawString(sl, sx + 60.0f, hdrCursor, 10.2f, trCol);
            hdrCursor += 13.0f;
        }
        drawY += headerH + 6.0f;

        // Complete 2-Column Stat Box (All 8 Attributes Clearly Visible)
        UIRenderer::drawRect(sx, drawY, sw - 8.0f, statH, Color4(0.11f, 0.15f, 0.23f), true, Color4(0.36f, 0.45f, 0.62f));
        float col2X = sx + (sw - 8.0f) * 0.50f;
        if (!isUnlocked) {
            UIRenderer::drawString("HP: [???]   ARMOR: [???]", sx + 8.0f, drawY + 9.0f, 10.5f, Color4(0.75f, 0.80f, 0.88f));
            UIRenderer::drawString("DMG: [???]  SPEED: [???]", sx + 8.0f, drawY + 26.0f, 10.5f, Color4(0.75f, 0.80f, 0.88f));
            UIRenderer::drawString("UNLOCK: " + entry.unlockRequirement, sx + 8.0f, drawY + 42.0f, 9.8f, Color4(1.0f, 0.66f, 0.58f));
        } else {
            UIRenderer::drawString("HP: " + entry.hp, sx + 8.0f, drawY + 7.0f, 10.2f, Color4(0.46f, 0.98f, 0.60f));
            UIRenderer::drawString("DMG: " + entry.damage, sx + 8.0f, drawY + 24.0f, 10.2f, Color4(1.0f, 0.56f, 0.52f));
            UIRenderer::drawString("RNG: " + entry.range, sx + 8.0f, drawY + 41.0f, 9.8f, Color4(0.90f, 0.94f, 1.0f));
            UIRenderer::drawString("COST: " + entry.costOrBounty, sx + 8.0f, drawY + 58.0f, 9.8f, Color4(1.0f, 0.88f, 0.38f));

            UIRenderer::drawString("ARMOR: " + entry.armor, col2X, drawY + 7.0f, 10.2f, Color4(0.98f, 0.82f, 0.38f));
            UIRenderer::drawString("SPD: " + entry.speed, col2X, drawY + 24.0f, 10.0f, Color4(0.52f, 0.88f, 1.0f));
            UIRenderer::drawString("ROLE: " + entry.role, col2X, drawY + 41.0f, 9.8f, Color4(0.90f, 0.95f, 1.0f));
            UIRenderer::drawString("REQ: " + entry.unlockRequirement, sx + 8.0f, drawY + 75.0f, 9.6f, Color4(0.78f, 0.96f, 0.80f));
        }
        drawY += statH + 12.0f;

        for (const auto& bl : cachedInspLines) {
            if (!bl.text.empty() && drawY + bl.stepY >= sy && drawY <= sy + bodyH) {
                if (bl.isChapterHdr) {
                    UIRenderer::drawRect(sx + 2.0f, drawY + 15.0f, sw - 18.0f, 1.5f, Color4(bl.color.r, bl.color.g, bl.color.b, 0.45f));
                }
                UIRenderer::drawString(bl.text, sx + 4.0f, drawY, bl.fontSize, bl.color);
            }
            drawY += bl.stepY;
        }
        glDisable(GL_SCISSOR_TEST);

        if (inspMaxScrollY > 0.0f) {
            float isbX = G.inspX + G.inspW - 8.0f;
            UIRenderer::drawRect(isbX, sy, 5.0f, bodyH, Color4(0.14f, 0.18f, 0.26f));
            float thF = std::clamp(bodyH / std::max(1.0f, totalDocH), 0.14f, 1.0f);
            float thH = bodyH * thF;
            float thY = sy + (inspScrollY / inspMaxScrollY) * (bodyH - thH);
            UIRenderer::drawRect(isbX, thY, 5.0f, thH, trCol);
        }

        // Live Spinning 3D Model in Inspector Diorama
        render3DModelInBox(screenW, screenH, entry, animTime, isUnlocked, isNightSide,
                           (int)G.inspVpX, (int)G.inspVpY, (int)G.inspVpW, (int)G.inspVpH);
    }

    void drawBookCoverAndPages(int screenW, int screenH, const BookLayout& B) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.07f, 0.11f, 0.06f, 0.98f));
        for (int p = 0; p < 12; p++) {
            float px = (float)p * ((float)screenW / 12.0f);
            UIRenderer::drawRect(px, 0, 2.0f, (float)screenH, Color4(0.14f, 0.18f, 0.09f, 0.45f));
        }

        // Warm Chestnut Leather Book Cover with Gold Trim
        UIRenderer::drawRect(B.coverX, B.coverY, B.coverW, B.coverH, Color4(0.32f, 0.17f, 0.08f, 0.99f), true, Color4(0.88f, 0.68f, 0.24f, 0.95f));
        UIRenderer::drawRect(B.coverX + 4.0f, B.coverY + 4.0f, B.coverW - 8.0f, B.coverH - 8.0f, Color4(0, 0, 0, 0), true, Color4(0.55f, 0.32f, 0.14f, 0.90f));
        drawBrassCornerPlate(B.coverX, B.coverY, 26.0f, 26.0f, 0);
        drawBrassCornerPlate(B.coverX + B.coverW, B.coverY, 26.0f, 26.0f, 1);
        drawBrassCornerPlate(B.coverX, B.coverY + B.coverH, 26.0f, 26.0f, 2);
        drawBrassCornerPlate(B.coverX + B.coverW, B.coverY + B.coverH, 26.0f, 26.0f, 3);

        // Layered Parchment Stack Thickness around Outer Edges & Bottom
        for (int layer = 3; layer >= 1; layer--) {
            float off = (float)layer * 3.5f;
            float shade = 0.64f - (float)layer * 0.08f;
            UIRenderer::drawRect(B.leftPageX - off, B.pageTopY + off * 0.4f,
                                 (B.rightPageX + B.rightPageW + off) - (B.leftPageX - off),
                                 (B.pageBottomY - B.pageTopY) + off * 0.8f,
                                 Color4(shade + 0.16f, shade + 0.10f, shade - 0.02f, 0.95f),
                                 true, Color4(0.38f, 0.26f, 0.14f, 0.85f));
        }

        // Comfort Dark Archival Midnight-Slate Pages
        Color4 vellumBase(0.09f, 0.11f, 0.15f, 1.0f);
        Color4 inkBorder(0.58f, 0.45f, 0.22f, 0.82f);
        UIRenderer::drawRect(B.leftPageX, B.pageTopY, B.leftPageW + 12.0f, B.pageBottomY - B.pageTopY, vellumBase, true, inkBorder);
        UIRenderer::drawRect(B.spineX - 24.0f, B.pageTopY, 24.0f, B.pageBottomY - B.pageTopY, Color4(0.06f, 0.07f, 0.10f, 0.80f));
        UIRenderer::drawRect(B.spineX - 10.0f, B.pageTopY, 10.0f, B.pageBottomY - B.pageTopY, Color4(0.04f, 0.05f, 0.07f, 0.90f));

        UIRenderer::drawRect(B.rightPageX - 14.0f, B.pageTopY, B.rightPageW + 14.0f, B.pageBottomY - B.pageTopY, vellumBase, true, inkBorder);
        UIRenderer::drawRect(B.spineX, B.pageTopY, 24.0f, B.pageBottomY - B.pageTopY, Color4(0.06f, 0.07f, 0.10f, 0.80f));
        UIRenderer::drawRect(B.spineX, B.pageTopY, 10.0f, B.pageBottomY - B.pageTopY, Color4(0.04f, 0.05f, 0.07f, 0.90f));

        // Subtle Gold Archival Inner Page Rules
        UIRenderer::drawRect(B.leftPageX + 8.0f, B.pageTopY + 7.0f, B.leftPageW - 14.0f, B.pageBottomY - B.pageTopY - 14.0f, Color4(0, 0, 0, 0), true, Color4(0.68f, 0.54f, 0.26f, 0.34f));
        UIRenderer::drawRect(B.rightPageX + 6.0f, B.pageTopY + 7.0f, B.rightPageW - 14.0f, B.pageBottomY - B.pageTopY - 14.0f, Color4(0, 0, 0, 0), true, Color4(0.68f, 0.54f, 0.26f, 0.34f));

        // Center Spine Binding + Silk Ribbons
        UIRenderer::drawRect(B.spineX - 5.0f, B.pageTopY - 4.0f, 10.0f, B.pageBottomY - B.pageTopY + 8.0f, Color4(0.22f, 0.11f, 0.05f, 0.98f), true, Color4(0.82f, 0.63f, 0.24f, 0.80f));
        for (float sy : { B.pageTopY + 30.0f, (B.pageTopY + B.pageBottomY) * 0.5f, B.pageBottomY - 30.0f }) {
            UIRenderer::drawRect(B.spineX - 9.0f, sy - 5.0f, 18.0f, 10.0f, Color4(0.88f, 0.68f, 0.24f, 0.95f), true, Color4(0.32f, 0.18f, 0.05f));
        }
        UIRenderer::drawRect(B.spineX - 7.0f, B.pageBottomY, 8.0f, 22.0f, Color4(0.72f, 0.15f, 0.14f, 0.96f), true, Color4(0.94f, 0.74f, 0.24f, 0.85f));
        UIRenderer::drawRect(B.spineX + 3.0f, B.pageBottomY, 7.0f, 17.0f, Color4(0.18f, 0.56f, 0.22f, 0.96f), true, Color4(0.94f, 0.74f, 0.24f, 0.85f));
    }

    static void drawHomeChapterIcon(int tabIdx, float cx, float cy, float r, const Color4& accent) {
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

        switch (tabIdx) {
            case 0: { // Soldiers & Defenders: Heraldic Kite Shield + Diagonal Sword
                glColor4f(accent.r * 0.72f + 0.10f, accent.g * 0.72f + 0.14f, accent.b * 0.72f + 0.10f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx - r * 0.56f, cy - r * 0.62f);
                glVertex2f(cx + r * 0.56f, cy - r * 0.62f);
                glVertex2f(cx + r * 0.52f, cy + r * 0.12f);
                glVertex2f(cx, cy + r * 0.78f);
                glVertex2f(cx - r * 0.52f, cy + r * 0.12f);
                glEnd();
                glColor4f(0.92f, 0.96f, 1.0f, 0.95f);
                glLineWidth(1.8f);
                glBegin(GL_LINE_LOOP);
                glVertex2f(cx - r * 0.56f, cy - r * 0.62f);
                glVertex2f(cx + r * 0.56f, cy - r * 0.62f);
                glVertex2f(cx + r * 0.52f, cy + r * 0.12f);
                glVertex2f(cx, cy + r * 0.78f);
                glVertex2f(cx - r * 0.52f, cy + r * 0.12f);
                glEnd();
                glLineWidth(1.0f);
                // Diagonal Steel Blade
                glColor4f(0.92f, 0.95f, 1.0f, 1.0f);
                glBegin(GL_QUADS);
                glVertex2f(cx - r * 0.68f, cy + r * 0.44f);
                glVertex2f(cx - r * 0.56f, cy + r * 0.56f);
                glVertex2f(cx + r * 0.68f, cy - r * 0.66f);
                glVertex2f(cx + r * 0.54f, cy - r * 0.76f);
                glEnd();
                // Gold Crossguard
                glColor4f(1.0f, 0.84f, 0.26f, 1.0f);
                glBegin(GL_QUADS);
                glVertex2f(cx - r * 0.66f, cy + r * 0.16f);
                glVertex2f(cx - r * 0.56f, cy + r * 0.06f);
                glVertex2f(cx - r * 0.20f, cy + r * 0.44f);
                glVertex2f(cx - r * 0.30f, cy + r * 0.54f);
                glEnd();
                break;
            }
            case 1: { // Allied Generals: 3-Peak Commander Crown + Center Gem
                glColor4f(1.0f, 0.84f, 0.28f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx - r * 0.68f, cy + r * 0.38f);
                glVertex2f(cx - r * 0.60f, cy - r * 0.48f);
                glVertex2f(cx - r * 0.18f, cy + r * 0.12f);
                glVertex2f(cx - r * 0.32f, cy + r * 0.38f);
                glVertex2f(cx,              cy - r * 0.74f);
                glVertex2f(cx + r * 0.32f, cy + r * 0.38f);
                glVertex2f(cx + r * 0.18f, cy + r * 0.12f);
                glVertex2f(cx + r * 0.60f, cy - r * 0.48f);
                glVertex2f(cx + r * 0.68f, cy + r * 0.38f);
                glEnd();
                UIRenderer::drawRect(cx - r * 0.68f, cy + r * 0.32f, r * 1.36f, r * 0.26f, Color4(0.92f, 0.70f, 0.16f), true, Color4(1.0f, 0.96f, 0.74f));
                drawCircle(cx, cy + r * 0.12f, r * 0.18f, accent);
                drawCircle(cx - r * 0.60f, cy - r * 0.50f, r * 0.10f, Color4(0.96f, 0.98f, 1.0f));
                drawCircle(cx,             cy - r * 0.76f, r * 0.12f, accent);
                drawCircle(cx + r * 0.60f, cy - r * 0.50f, r * 0.10f, Color4(0.96f, 0.98f, 1.0f));
                break;
            }
            case 2: { // Shop, Relics & Milestones: Banded Relic Coffer / Treasure Chest
                UIRenderer::drawRect(cx - r * 0.66f, cy - r * 0.22f, r * 1.32f, r * 0.80f, Color4(0.56f, 0.34f, 0.14f), true, Color4(1.0f, 0.84f, 0.28f));
                glColor4f(0.76f, 0.48f, 0.18f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx - r * 0.68f, cy - r * 0.22f);
                glVertex2f(cx - r * 0.52f, cy - r * 0.62f);
                glVertex2f(cx + r * 0.52f, cy - r * 0.62f);
                glVertex2f(cx + r * 0.68f, cy - r * 0.22f);
                glEnd();
                UIRenderer::drawRect(cx - r * 0.46f, cy - r * 0.60f, r * 0.16f, r * 1.18f, Color4(1.0f, 0.84f, 0.26f));
                UIRenderer::drawRect(cx + r * 0.30f, cy - r * 0.60f, r * 0.16f, r * 1.18f, Color4(1.0f, 0.84f, 0.26f));
                UIRenderer::drawRect(cx - r * 0.68f, cy - r * 0.26f, r * 1.36f, r * 0.14f, Color4(1.0f, 0.86f, 0.30f));
                UIRenderer::drawRect(cx - r * 0.16f, cy - r * 0.28f, r * 0.32f, r * 0.34f, Color4(1.0f, 0.92f, 0.44f), true, Color4(0.45f, 0.24f, 0.06f));
                drawCircle(cx, cy - r * 0.12f, r * 0.10f, Color4(0.95f, 0.22f, 0.32f));
                break;
            }
            case 3: { // Undead Horde: Crossed Bones + Skull Cranium
                glColor4f(0.78f, 0.76f, 0.84f, 0.92f);
                glBegin(GL_QUADS);
                glVertex2f(cx - r * 0.72f, cy - r * 0.46f); glVertex2f(cx - r * 0.60f, cy - r * 0.58f);
                glVertex2f(cx + r * 0.72f, cy + r * 0.58f); glVertex2f(cx + r * 0.60f, cy + r * 0.70f);
                glVertex2f(cx - r * 0.72f, cy + r * 0.58f); glVertex2f(cx + r * 0.60f, cy - r * 0.58f);
                glVertex2f(cx + r * 0.72f, cy - r * 0.46f); glVertex2f(cx - r * 0.60f, cy + r * 0.70f);
                glEnd();
                drawCircle(cx, cy - r * 0.10f, r * 0.46f, Color4(0.92f, 0.90f, 0.96f));
                UIRenderer::drawRect(cx - r * 0.26f, cy + r * 0.16f, r * 0.52f, r * 0.36f, Color4(0.92f, 0.90f, 0.96f));
                drawCircle(cx - r * 0.18f, cy - r * 0.06f, r * 0.13f, accent);
                drawCircle(cx + r * 0.18f, cy - r * 0.06f, r * 0.13f, accent);
                UIRenderer::drawRect(cx - r * 0.14f, cy + r * 0.34f, r * 0.07f, r * 0.16f, Color4(0.14f, 0.12f, 0.22f));
                UIRenderer::drawRect(cx - r * 0.03f, cy + r * 0.34f, r * 0.07f, r * 0.16f, Color4(0.14f, 0.12f, 0.22f));
                UIRenderer::drawRect(cx + r * 0.08f, cy + r * 0.34f, r * 0.07f, r * 0.16f, Color4(0.14f, 0.12f, 0.22f));
                break;
            }
            case 4: { // Vampire Dominion: Spread Crimson Bat Wings + Twin Fangs + Blood Ruby
                glColor4f(accent.r, accent.g * 0.85f, accent.b * 0.95f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx, cy); glVertex2f(cx - r * 0.84f, cy - r * 0.42f); glVertex2f(cx - r * 0.56f, cy + r * 0.34f);
                glVertex2f(cx, cy); glVertex2f(cx - r * 0.56f, cy + r * 0.34f); glVertex2f(cx - r * 0.26f, cy + r * 0.14f);
                glVertex2f(cx, cy); glVertex2f(cx + r * 0.84f, cy - r * 0.42f); glVertex2f(cx + r * 0.56f, cy + r * 0.34f);
                glVertex2f(cx, cy); glVertex2f(cx + r * 0.56f, cy + r * 0.34f); glVertex2f(cx + r * 0.26f, cy + r * 0.14f);
                glEnd();
                // Fangs
                glColor4f(0.98f, 0.96f, 0.98f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx - r * 0.32f, cy - r * 0.18f); glVertex2f(cx - r * 0.12f, cy - r * 0.18f); glVertex2f(cx - r * 0.22f, cy + r * 0.26f);
                glVertex2f(cx + r * 0.12f, cy - r * 0.18f); glVertex2f(cx + r * 0.32f, cy - r * 0.18f); glVertex2f(cx + r * 0.22f, cy + r * 0.26f);
                glEnd();
                // Blood Ruby Drop
                glColor4f(1.0f, 0.24f, 0.36f, 1.0f);
                glBegin(GL_QUADS);
                glVertex2f(cx, cy + r * 0.14f); glVertex2f(cx + r * 0.22f, cy + r * 0.44f);
                glVertex2f(cx, cy + r * 0.74f); glVertex2f(cx - r * 0.22f, cy + r * 0.44f);
                glEnd();
                break;
            }
            case 5: { // Act Bosses & Calamities: Horned Overlord Helm + Blazing Eyes
                glColor4f(0.95f, 0.86f, 0.96f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx - r * 0.44f, cy - r * 0.22f); glVertex2f(cx - r * 0.76f, cy - r * 0.74f); glVertex2f(cx - r * 0.24f, cy - r * 0.44f);
                glVertex2f(cx + r * 0.44f, cy - r * 0.22f); glVertex2f(cx + r * 0.76f, cy - r * 0.74f); glVertex2f(cx + r * 0.24f, cy - r * 0.44f);
                glEnd();
                glColor4f(accent.r * 0.78f + 0.14f, accent.g * 0.56f + 0.12f, accent.b * 0.82f + 0.14f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx - r * 0.46f, cy - r * 0.40f);
                glVertex2f(cx,              cy - r * 0.58f);
                glVertex2f(cx + r * 0.46f, cy - r * 0.40f);
                glVertex2f(cx + r * 0.44f, cy + r * 0.32f);
                glVertex2f(cx,              cy + r * 0.72f);
                glVertex2f(cx - r * 0.44f, cy + r * 0.32f);
                glEnd();
                glColor4f(1.0f, 0.86f, 0.22f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx - r * 0.34f, cy - r * 0.08f); glVertex2f(cx - r * 0.10f, cy + r * 0.04f); glVertex2f(cx - r * 0.30f, cy + r * 0.12f);
                glVertex2f(cx + r * 0.34f, cy - r * 0.08f); glVertex2f(cx + r * 0.10f, cy + r * 0.04f); glVertex2f(cx + r * 0.30f, cy + r * 0.12f);
                glEnd();
                UIRenderer::drawRect(cx - r * 0.06f, cy + r * 0.18f, r * 0.12f, r * 0.34f, Color4(0.16f, 0.08f, 0.22f));
                break;
            }
            default: { // Sacrifice Ultimates: 8-Point Radiant Starburst + Incandescent Core
                glColor4f(accent.r, accent.g * 0.82f + 0.14f, accent.b * 0.65f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx, cy - r * 0.82f); glVertex2f(cx + r * 0.18f, cy - r * 0.22f); glVertex2f(cx - r * 0.18f, cy - r * 0.22f);
                glVertex2f(cx, cy + r * 0.82f); glVertex2f(cx + r * 0.18f, cy + r * 0.22f); glVertex2f(cx - r * 0.18f, cy + r * 0.22f);
                glVertex2f(cx - r * 0.82f, cy); glVertex2f(cx - r * 0.22f, cy - r * 0.18f); glVertex2f(cx - r * 0.22f, cy + r * 0.18f);
                glVertex2f(cx + r * 0.82f, cy); glVertex2f(cx + r * 0.22f, cy - r * 0.18f); glVertex2f(cx + r * 0.22f, cy + r * 0.18f);
                glEnd();
                glColor4f(1.0f, 0.90f, 0.38f, 1.0f);
                glBegin(GL_TRIANGLES);
                for (int i = 0; i < 4; i++) {
                    float a = 0.785398f + (float)i * 1.570796f;
                    float dx = std::cos(a), dy = std::sin(a);
                    float px = -dy, py = dx;
                    glVertex2f(cx + dx * r * 0.62f, cy + dy * r * 0.62f);
                    glVertex2f(cx + dx * r * 0.16f + px * r * 0.12f, cy + dy * r * 0.16f + py * r * 0.12f);
                    glVertex2f(cx + dx * r * 0.16f - px * r * 0.12f, cy + dy * r * 0.16f - py * r * 0.12f);
                }
                glEnd();
                glColor4f(1.0f, 0.98f, 0.88f, 1.0f);
                glBegin(GL_QUADS);
                glVertex2f(cx, cy - r * 0.30f); glVertex2f(cx + r * 0.30f, cy);
                glVertex2f(cx, cy + r * 0.30f); glVertex2f(cx - r * 0.30f, cy);
                glEnd();
                break;
            }
        }
    }

    void renderCodexHomeMenu(int screenW, int screenH, const BookLayout& B, const UpgradeManager& upgrades) const {
        drawBookCoverAndPages(screenW, screenH, B);

        // Clean Top Cover Header (Zero Cluttered Chapter Tabs!)
        UIRenderer::drawString("ROYAL CODEX & BESTIARY  --  CHOOSE A CHAPTER", B.coverX + 26.0f, B.coverY + 18.0f, 13.5f, Color4(1.0f, 0.90f, 0.45f));
        UIRenderer::drawRect(screenW - 235.0f, B.coverY + 11.0f, 195.0f, 32.0f, Color4(0.46f, 0.16f, 0.12f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.95f));
        UIRenderer::drawString("CLOSE CODEX [ESC]", screenW - 210.0f, B.coverY + 20.0f, 11.2f, Color4(1.0f, 0.94f, 0.72f));

        auto countUnlockedIn = [&](const std::vector<TomeEntry>& vec) -> int {
            int cnt = 0;
            for (const auto& it : vec) {
                if (isEntryUnlocked(it, upgrades)) cnt++;
            }
            return cnt;
        };

        int uSoldiers  = countUnlockedIn(soldiers);
        int uGenerals  = countUnlockedIn(generals);
        int uShop      = countUnlockedIn(shopItems);
        int uUndead    = (int)undead.size();
        int uVampires  = (int)vampires.size();
        int uBosses    = (int)bosses.size();
        int uUltimates = countUnlockedIn(ultimates);
        int totalAll   = (int)(soldiers.size() + generals.size() + shopItems.size() + undead.size() + vampires.size() + bosses.size() + ultimates.size());
        int totalFound = uSoldiers + uGenerals + uShop + uUndead + uVampires + uBosses + uUltimates;

        // Left Page Header & Overall Progress Banner
        float lx = B.leftPageX + 18.0f;
        float lw = B.leftPageW - 36.0f;
        UIRenderer::drawString("TOME OF LORE  //  ARCHIVAL INDEX", lx, B.pageTopY + 18.0f, 16.0f, Color4(1.0f, 0.88f, 0.38f));
        UIRenderer::drawString("SELECT ANY VOLUME BELOW TO INSPECT 3D MODELS, STATS & LORE", lx, B.pageTopY + 42.0f, 9.6f, Color4(0.80f, 0.86f, 0.94f));

        float progY = B.pageTopY + 66.0f;
        UIRenderer::drawRect(lx, progY, lw, 46.0f, Color4(0.12f, 0.16f, 0.24f, 0.96f), true, Color4(0.68f, 0.54f, 0.24f));
        char sumBuf[128];
        std::snprintf(sumBuf, sizeof(sumBuf), "ARCHIVE: %d / %d DISCOVERED  |  GENERALS: %d / %d (ALL %d PREVIEWABLE)",
                      totalFound, totalAll, uGenerals, (int)generals.size(), (int)generals.size());
        if (UIRenderer::getStringWidth(sumBuf, 9.2f) > lw - 24.0f) {
            std::snprintf(sumBuf, sizeof(sumBuf), "ARCHIVE: %d / %d FOUND  |  GENERALS: %d / %d",
                          totalFound, totalAll, uGenerals, (int)generals.size());
        }
        UIRenderer::drawString(sumBuf, lx + 12.0f, progY + 8.0f, 9.2f, Color4(0.95f, 0.92f, 0.78f));
        float pct = totalAll > 0 ? std::clamp((float)totalFound / (float)totalAll, 0.0f, 1.0f) : 0.0f;
        UIRenderer::drawRect(lx + 12.0f, progY + 27.0f, lw - 24.0f, 10.0f, Color4(0.06f, 0.08f, 0.12f, 0.98f), true, Color4(0.32f, 0.40f, 0.54f));
        UIRenderer::drawRect(lx + 13.0f, progY + 28.0f, std::max(4.0f, (lw - 26.0f) * pct), 8.0f, Color4(0.94f, 0.74f, 0.24f, 0.96f));

        // Right Page Header
        float rx = B.rightPageX + 18.0f;
        UIRenderer::drawString("BESTIARY & APEX ARCHIVES", rx, B.pageTopY + 18.0f, 16.0f, Color4(0.98f, 0.58f, 0.48f));
        UIRenderer::drawString("HOSTILE LEGIONS, CITADEL BOSSES & X-10/X-20 ULTIMATES", rx, B.pageTopY + 42.0f, 9.6f, Color4(0.80f, 0.86f, 0.94f));

        struct HomeChapterMeta {
            const char* roman;
            const char* title;
            const char* desc;
            Color4 col;
            int unlocked;
            int total;
            bool isGenerals;
        };
        HomeChapterMeta meta[7] = {
            { "I",   "SOLDIERS & DEFENDERS",  "Infantry, Rangers & Wu Allies",   Color4(0.24f, 0.72f, 0.34f), uSoldiers,  (int)soldiers.size(),  false },
            { "II",  "ALLIED GENERALS",       "All 25 Heroes (Previewable)",     Color4(0.24f, 0.78f, 0.96f), uGenerals,  (int)generals.size(),  true  },
            { "III", "SHOP & MILESTONES",     "x-5..x-20 Gear & Boutique",       Color4(0.94f, 0.68f, 0.20f), uShop,      (int)shopItems.size(), false },
            { "IV",  "UNDEAD HORDE",          "Corpses, Titans & Jiangshi",      Color4(0.58f, 0.44f, 0.88f), uUndead,    (int)undead.size(),    false },
            { "V",   "VAMPIRE DOMINION",      "Thralls, Coven & Blood Dukes",    Color4(0.90f, 0.26f, 0.34f), uVampires,  (int)vampires.size(),  false },
            { "VI",  "BOSSES & CALAMITIES",   "Overlords & Mini-Bosses",         Color4(0.78f, 0.32f, 0.84f), uBosses,    (int)bosses.size(),    false },
            { "VII", "SACRIFICE ULTIMATES",   "10 Apex x-10/x-20 Legends",       Color4(0.98f, 0.52f, 0.18f), uUltimates, (int)ultimates.size(), false }
        };

        auto cards = computeHomeChapterCards(B);
        for (const auto& c : cards) {
            const auto& m = meta[c.tabIdx];
            bool hov = (hoverMouseX >= c.x && hoverMouseX <= c.x + c.w && hoverMouseY >= c.y && hoverMouseY <= c.y + c.h);
            Color4 bg = hov ? Color4(0.16f, 0.21f, 0.30f, 0.98f) : Color4(0.12f, 0.15f, 0.21f, 0.96f);
            Color4 bd = hov ? Color4(1.0f, 0.86f, 0.32f) : Color4(m.col.r * 0.72f, m.col.g * 0.72f, m.col.b * 0.72f, 0.88f);
            UIRenderer::drawRect(c.x, c.y, c.w, c.h, bg, true, bd);
            UIRenderer::drawRect(c.x, c.y, c.w, hov ? 4.5f : 3.2f, m.col, false);

            // Top-left Roman numeral square badge & Top-right OPEN pill
            float romSz = std::clamp(c.w * 0.15f, 20.0f, 26.0f);
            UIRenderer::drawRect(c.x + 8.0f, c.y + 8.0f, romSz, romSz,
                                 Color4(m.col.r * 0.20f + 0.05f, m.col.g * 0.20f + 0.05f, m.col.b * 0.20f + 0.08f, 0.98f), true, m.col);
            UIRenderer::drawStringCentered(m.roman, c.x + 8.0f + romSz * 0.5f, c.y + 8.0f + (romSz - 12.0f) * 0.5f, 9.6f, Color4(1.0f, 0.96f, 0.84f));

            float openW = std::clamp(c.w * 0.34f, 48.0f, 60.0f);
            float openH = romSz;
            float openX = c.x + c.w - openW - 8.0f;
            float openY = c.y + 8.0f;
            UIRenderer::drawRect(openX, openY, openW, openH,
                                 hov ? Color4(0.24f, 0.46f, 0.28f, 0.98f) : Color4(0.16f, 0.22f, 0.32f, 0.96f),
                                 true, hov ? Color4(1.0f, 0.90f, 0.36f) : Color4(0.55f, 0.72f, 0.92f));
            UIRenderer::drawStringCentered("OPEN >", openX + openW * 0.5f, openY + (openH - 12.0f) * 0.5f, 8.8f, Color4(1.0f, 0.96f, 0.80f));

            // Centered 1:1 square icon emblem frame
            float iconBox = std::floor(std::clamp(c.w * 0.38f, 44.0f, 76.0f));
            float ix = c.x + (c.w - iconBox) * 0.5f;
            float iy = c.y + romSz + std::max(8.0f, (c.h - romSz - iconBox - 62.0f) * 0.36f);
            UIRenderer::drawRect(ix, iy, iconBox, iconBox,
                                 Color4(m.col.r * 0.14f + 0.04f, m.col.g * 0.14f + 0.04f, m.col.b * 0.14f + 0.07f, 0.98f),
                                 true, hov ? Color4(1.0f, 0.92f, 0.42f) : m.col);
            drawHomeChapterIcon(c.tabIdx, ix + iconBox * 0.5f, iy + iconBox * 0.5f, iconBox * 0.36f, m.col);

            // Centered Title & Subtitle beneath icon
            float cxMid = c.x + c.w * 0.5f;
            float titleY = iy + iconBox + 7.0f;
            float titleSz = (UIRenderer::getStringWidth(m.title, 11.8f) <= c.w - 14.0f) ? 11.8f : 10.2f;
            UIRenderer::drawStringCentered(m.title, cxMid, titleY, titleSz, hov ? Color4(1.0f, 0.94f, 0.45f) : Color4(0.95f, 0.95f, 0.92f));
            UIRenderer::drawStringCentered(m.desc, cxMid, titleY + 17.0f, 8.8f, Color4(0.76f, 0.82f, 0.90f));

            // Bottom centered count pill
            char cntBuf[48];
            if (m.isGenerals) {
                std::snprintf(cntBuf, sizeof(cntBuf), "OWNED %d / %d", m.unlocked, m.total);
            } else if (c.tabIdx >= 3 && c.tabIdx <= 5) {
                std::snprintf(cntBuf, sizeof(cntBuf), "%d ENTRIES", m.total);
            } else {
                std::snprintf(cntBuf, sizeof(cntBuf), "FOUND %d / %d", m.unlocked, m.total);
            }
            float pillW = std::min(c.w - 16.0f, UIRenderer::getStringWidth(cntBuf, 8.6f) + 18.0f);
            float pillX = cxMid - pillW * 0.5f;
            float pillY = c.y + c.h - 24.0f;
            UIRenderer::drawRect(pillX, pillY, pillW, 17.0f, Color4(0.08f, 0.11f, 0.16f, 0.95f), true, m.col);
            UIRenderer::drawStringCentered(cntBuf, cxMid, pillY + 2.0f, 8.6f, m.col);
        }
    }

    void render(int screenW, int screenH, float animTime, const UpgradeManager& upgrades) {
        lastUpgrades = &upgrades;
        if (!standaloneTierMode && currentTab == 7) {
            currentTab = 0;
            inChapterMenu = true;
        }
        BookLayout B = computeBookLayout(screenW, screenH);
        if (!standaloneTierMode && inChapterMenu) {
            Renderer3D::setup2DProjection(screenW, screenH);
            renderCodexHomeMenu(screenW, screenH, B, upgrades);
            return;
        }

        const auto& filtered = getFilteredIndices(&upgrades);
        const auto& chapterList = getChapterList(currentTab);
        if (filtered.empty() && currentTab != 1) return;
        if (filtered.empty()) selectedIndex = 0;
        else if (selectedIndex < 0 || selectedIndex >= (int)filtered.size()) selectedIndex = 0;

        float frameDt = (prevRenderAnimTime >= 0.0f && animTime >= prevRenderAnimTime)
                            ? std::min(0.15f, animTime - prevRenderAnimTime)
                            : 0.0f;
        prevRenderAnimTime = animTime;
        codexWaitTimer += frameDt;
        if (codexWaitTimer >= 180.0f) {
            if (codexGachaAct < 0 || codexGachaAct >= 4) {
                codexGachaAct = ModelDrawer::rollChronoGachaIdleAct(-1, animTime + codexWaitTimer);
                codexGachaTimer = 0.0f;
            } else {
                codexGachaTimer += frameDt;
                float dur = ModelDrawer::kChronoActDurs[codexGachaAct];
                if (codexGachaTimer >= dur) {
                    codexGachaAct = ModelDrawer::rollChronoGachaIdleAct(codexGachaAct, animTime + codexWaitTimer);
                    codexGachaTimer = 0.0f;
                }
            }
        } else {
            codexGachaAct = -1;
            codexGachaTimer = 0.0f;
        }
        codexVoiceCooldown = std::max(0.0f, codexVoiceCooldown - frameDt);

        // Pre-bake visible TierMaker 3D thumbnails BEFORE drawing UI backdrop (60+ FPS scroll!)
        TierBoardGeom tierG{};
        TierBoardData tierData{};
        if (standaloneTierMode && currentTab == 7) {
            tierG = computeTierBoardGeom(screenW, screenH);
            tierData = buildTierBoardData(tierG, filtered);
            tierMaxScrollY = std::max(0.0f, tierData.totalContentH - tierG.rowsH);
            tierScrollY = std::clamp(tierScrollY, 0.0f, tierMaxScrollY);
            int bakedNow = 0;
            for (const auto& tl : tierData.tiles) {
                float ty = tl.y - tierScrollY;
                if (ty + tl.h < tierG.rowsY - 60.0f || ty > tierG.rowsY + tierG.rowsH + 60.0f) continue;
                const TomeEntry& item = tierList[filtered[tl.filteredPos]];
                uint64_t k = makeTierThumbKey(item);
                if (tierThumbCache.find(k) == tierThumbCache.end()) {
                    GLuint tex = bakeSingleTierThumb(screenW, screenH, item, animTime);
                    if (tex != 0) tierThumbCache[k] = tex;
                    if (++bakedNow >= 2) break;
                }
            }
        }

        const TomeEntry* entryPtr = filtered.empty() ? nullptr : &chapterList[filtered[selectedIndex]];
        bool isUnlocked = entryPtr ? isEntryUnlocked(*entryPtr, upgrades) : false;
        bool isNightSide = (currentTab == 3 || currentTab == 4 || currentTab == 5 ||
                            (currentTab == 7 && entryPtr && GetUnitFactionKind(entryPtr->type) != 0));

        int totalRows = std::max(1, ((int)filtered.size() + B.gridCols - 1) / B.gridCols);
        int maxScroll = std::max(0, totalRows - B.visibleRows);
        rosterScrollRow = std::clamp(rosterScrollRow, 0, maxScroll);

        // Pre-bake visible General portraits & Chapter card thumbnails BEFORE drawing Almanac cover/desk
        if (!standaloneTierMode && !filtered.empty()) {
            int startIdxPre = rosterScrollRow * B.gridCols;
            int endIdxPre = std::min((int)filtered.size(), startIdxPre + B.visibleRows * B.gridCols);
            int bakedNow = 0;
            for (int idx = startIdxPre; idx < endIdxPre && bakedNow < 3; idx++) {
                const TomeEntry& item = chapterList[filtered[idx]];
                if ((item.sourceKind == 2 || IsGeneralUnitType(item.type)) && !(item.sourceKind >= 3 && item.skinItemId > 0)) {
                    if (AvatarLoader::getOrBakeGeneralPortraitTexture(item.type, screenW, screenH, false) == 0) {
                        if (AvatarLoader::getOrBakeGeneralPortraitTexture(item.type, screenW, screenH, true) != 0) {
                            bakedNow++;
                        }
                    }
                } else {
                    uint64_t k = makeTierThumbKey(item);
                    if (tierThumbCache.find(k) == tierThumbCache.end()) {
                        GLuint tex = bakeSingleTierThumb(screenW, screenH, item, animTime);
                        if (tex != 0) {
                            tierThumbCache[k] = tex;
                            bakedNow++;
                        }
                    }
                }
            }
        }

        Renderer3D::setup2DProjection(screenW, screenH);

        // Standalone Dedicated Web Tier List Screen (no Almanac leather cover or chapter tabs)
        if (standaloneTierMode && currentTab == 7) {
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.04f, 0.05f, 0.09f, 1.0f));
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, 48.0f, Color4(0.07f, 0.09f, 0.15f, 0.98f), true, Color4(0.28f, 0.36f, 0.52f, 0.90f));
            UIRenderer::drawRect(0.0f, 47.0f, (float)screenW, 2.0f, Color4(0.95f, 0.75f, 0.25f, 0.85f));

            // Top-left Back button + Top-right Close button
            UIRenderer::drawRect(14.0f, 9.0f, 148.0f, 30.0f, Color4(0.16f, 0.20f, 0.30f, 0.96f), true, Color4(0.55f, 0.72f, 0.95f));
            UIRenderer::drawString("< MAIN MENU", 28.0f, 17.0f, 11.2f, Color4(0.92f, 0.96f, 1.0f));

            UIRenderer::drawStringCentered("DEDICATED CHARACTER TIER LIST (SSS -> D)  |  ALL FACTIONS, ROLES & GAME PHASES",
                                           (float)screenW * 0.5f, 16.0f, 13.0f, Color4(1.0f, 0.88f, 0.42f));

            UIRenderer::drawRect((float)screenW - 235.0f, 9.0f, 215.0f, 30.0f, Color4(0.46f, 0.16f, 0.12f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.95f));
            UIRenderer::drawString("CLOSE TIER LIST [ESC]", (float)screenW - 216.0f, 17.0f, 11.2f, Color4(1.0f, 0.94f, 0.72f));

            renderTierListWebMode(screenW, screenH, animTime, upgrades, filtered, tierG, tierData);
            return;
        }

        // =========================================================================
        // 1. GARDEN WOODEN DESK & ROYAL ALMANAC COVER
        // =========================================================================
        drawBookCoverAndPages(screenW, screenH, B);

        // =========================================================================
        // 2. CLEAN TOP HEADER BAR (< CODEX HOME | CHAPTER BANNER | CLOSE CODEX)
        // =========================================================================
        struct ChapterHeaderMeta {
            const char* label;
            Color4 col;
            size_t count;
        };
        static const ChapterHeaderMeta kChapHdr[7] = {
            { "CHAPTER I: SOLDIERS & DEFENDERS",     Color4(0.20f, 0.54f, 0.22f, 0.96f), 0 },
            { "CHAPTER II: ALLIED GENERALS",         Color4(0.14f, 0.48f, 0.66f, 0.96f), 0 },
            { "CHAPTER III: SHOP, RELICS & x-5",     Color4(0.78f, 0.52f, 0.12f, 0.96f), 0 },
            { "CHAPTER IV: UNDEAD HORDE",            Color4(0.36f, 0.28f, 0.50f, 0.96f), 0 },
            { "CHAPTER V: VAMPIRE DOMINION",         Color4(0.60f, 0.14f, 0.20f, 0.96f), 0 },
            { "CHAPTER VI: BOSSES & CALAMITIES",     Color4(0.44f, 0.14f, 0.48f, 0.96f), 0 },
            { "CHAPTER VII: SACRIFICE ULTIMATES",    Color4(0.84f, 0.42f, 0.12f, 0.96f), 0 }
        };
        int safeTab = std::clamp(currentTab, 0, 6);
        const auto& hdrMeta = kChapHdr[safeTab];

        float homeX = B.coverX + 20.0f;
        float homeY = B.coverY + 11.0f;
        float homeW = 178.0f;
        float homeH = 32.0f;
        bool homeHov = (hoverMouseX >= homeX && hoverMouseX <= homeX + homeW && hoverMouseY >= homeY && hoverMouseY <= homeY + homeH);
        UIRenderer::drawRect(homeX, homeY, homeW, homeH,
                             homeHov ? Color4(0.24f, 0.34f, 0.48f, 0.98f) : Color4(0.14f, 0.20f, 0.30f, 0.96f),
                             true, Color4(0.96f, 0.78f, 0.28f));
        UIRenderer::drawStringCentered("< CODEX HOME", homeX + homeW * 0.5f, homeY + 9.0f, 10.8f, Color4(1.0f, 0.95f, 0.76f));

        float bannerX = homeX + homeW + 14.0f;
        float bannerW = std::max(220.0f, (screenW - 248.0f) - bannerX);
        std::string chapBanner = std::string(hdrMeta.label) + " (" + std::to_string(chapterList.size()) + " ENTRIES)";
        UIRenderer::drawRect(bannerX, homeY, bannerW, homeH, hdrMeta.col, true, Color4(1.0f, 0.88f, 0.36f, 0.92f));
        UIRenderer::drawStringCentered(chapBanner, bannerX + bannerW * 0.5f, homeY + 8.5f, 11.8f, Color4(1.0f, 0.98f, 0.84f));

        // Top-Right Close Button (Matches main.cpp mx >= width-280 && my <= 60)
        UIRenderer::drawRect(screenW - 235.0f, B.coverY + 11.0f, 195.0f, 32.0f, Color4(0.46f, 0.16f, 0.12f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.95f));
        UIRenderer::drawString("CLOSE CODEX [ESC]", screenW - 210.0f, B.coverY + 20.0f, 11.2f, Color4(1.0f, 0.94f, 0.72f));

        // =========================================================================
        // 3. LEFT PAGE: ARCHIVAL SPECIMEN CARD GRID (LOW-GLARE HIGH CONTRAST)
        // =========================================================================
        Color4 inkBorder(0.58f, 0.45f, 0.22f, 0.82f);
        Color4 darkInk(0.92f, 0.91f, 0.87f, 1.0f);    // Crisp soft ivory primary title/label text
        Color4 crimsonInk(0.96f, 0.54f, 0.46f, 1.0f); // Warm coral-crimson section headers
        Color4 goldInk(0.96f, 0.82f, 0.42f, 1.0f);    // Antique gold headers & subtitles
        Color4 lawnInk(0.56f, 0.88f, 0.62f, 1.0f);    // Calm sage-emerald ally header

        int chapterUnlocked = 0;
        for (const auto& it : chapterList) {
            if (isEntryUnlocked(it, upgrades)) chapterUnlocked++;
        }
        float leftInnerW = B.rosterW + 14.0f;
        UIRenderer::drawString("ROYAL ALMANAC // SELECT A SPECIMEN", B.rosterX, B.pageTopY + 12.0f, 11.0f, isNightSide ? crimsonInk : lawnInk);
        std::string progTxt = (currentTab == 1 ? "OWNED: " : "FOUND: ") + std::to_string(chapterUnlocked) + " / " + std::to_string(chapterList.size());
        UIRenderer::drawString(progTxt, B.rosterX + leftInnerW - UIRenderer::getStringWidth(progTxt, 10.5f) - 4.0f, B.pageTopY + 12.0f, 10.5f, darkInk);

        // Sub-Category Filter Chips across Top of Left Page
        int numChips = getSubFilterCount(currentTab);
        if (numChips > 1) {
            float chipW = std::min(115.0f, (leftInnerW - (float)(numChips - 1) * 5.0f) / (float)numChips);
            for (int c = 0; c < numChips; c++) {
                float cx = B.rosterX + (float)c * (chipW + 5.0f);
                bool selChip = (currentSubFilter == c);
                Color4 chipBg = selChip ? (isNightSide ? Color4(0.46f, 0.16f, 0.24f, 0.96f) : Color4(0.16f, 0.42f, 0.24f, 0.96f))
                                        : Color4(0.15f, 0.18f, 0.25f, 0.95f);
                UIRenderer::drawRect(cx, B.filterY, chipW, B.filterH, chipBg, true,
                                     selChip ? Color4(0.98f, 0.82f, 0.30f) : Color4(0.32f, 0.38f, 0.50f));
                UIRenderer::drawString(getSubFilterLabel(currentTab, c), cx + 6.0f, B.filterY + 4.5f, 8.4f,
                                       selChip ? Color4(1.0f, 0.96f, 0.76f) : Color4(0.84f, 0.88f, 0.94f));
            }
        } else {
            UIRenderer::drawRect(B.rosterX, B.filterY, leftInnerW, B.filterH, Color4(0.15f, 0.18f, 0.25f, 0.94f), true, Color4(0.32f, 0.38f, 0.50f));
            UIRenderer::drawString(getSubFilterLabel(currentTab, 0), B.rosterX + 10.0f, B.filterY + 4.5f, 9.5f, isNightSide ? crimsonInk : lawnInk);
        }

        // Tactical Card Grid (Big Illustrated Seed-Packet Cards with Portrait + Cost Tag + D..SSS Tier Pill)
        std::vector<CodexAvatarDraw> queuedAvatars;
        int nFiltered = (int)filtered.size();
        if (nFiltered == 0) {
            const char* emptyTitle = (currentTab == 1 && currentSubFilter == 2) ? "ALL 25 GENERALS ARE OWNED!" : "NO ENTRIES MATCH THIS FILTER";
            UIRenderer::drawStringCentered(emptyTitle, B.rosterX + B.rosterW * 0.5f, B.rosterY + B.rosterH * 0.44f, 12.0f, goldInk);
            UIRenderer::drawStringCentered("SELECT ANOTHER FILTER ABOVE OR RETURN TO CODEX HOME", B.rosterX + B.rosterW * 0.5f, B.rosterY + B.rosterH * 0.44f + 22.0f, 9.2f, darkInk);
        }
        int startIdx = rosterScrollRow * B.gridCols;
        int endIdx = std::min(nFiltered, startIdx + B.visibleRows * B.gridCols);
        for (int idx = startIdx; idx < endIdx; idx++) {
            const TomeEntry& item = chapterList[filtered[idx]];
            int rel = idx - startIdx;
            int r = rel / B.gridCols;
            int c = rel % B.gridCols;
            float bx = B.rosterX + (float)c * (B.colW + B.colGap);
            float by = B.rosterY + (float)r * (B.rowH + B.rowGap);

            bool slotUnlocked = isEntryUnlocked(item, upgrades);
            bool slotGenPreview = (!slotUnlocked && item.sourceKind == 2);
            bool isSel = (idx == selectedIndex);
            bool itemNight = isNightSide;

            // Dark Archival Specimen Card Packet Frame
            Color4 cardBg = isSel
                ? Color4(0.24f, 0.20f, 0.12f, 0.99f)
                : ((slotUnlocked || slotGenPreview) ? Color4(0.14f, 0.17f, 0.24f, 0.97f) : Color4(0.11f, 0.12f, 0.16f, 0.94f));
            Color4 cardBdr = isSel
                ? Color4(0.98f, 0.76f, 0.22f, 1.0f)
                : (slotGenPreview ? Color4(0.56f, 0.36f, 0.36f, 0.92f) : Color4(0.30f, 0.36f, 0.48f, 0.90f));
            if (isSel) {
                UIRenderer::drawRect(bx - 2.0f, by - 2.0f, B.colW + 4.0f, B.rowH + 4.0f, Color4(0.98f, 0.80f, 0.22f, 0.85f));
            }
            UIRenderer::drawRect(bx, by, B.colW, B.rowH, cardBg, true, cardBdr);

            // Inner Tactical Portrait Window (Day Lawn Sky for Allies / Night Sod for Undead & Vampire)
            float avH = B.rowH - 25.0f;
            float avW = B.colW - 8.0f;
            float avX = bx + 4.0f;
            float avY = by + 4.0f;
            if (slotUnlocked || slotGenPreview) {
                if (itemNight) {
                    UIRenderer::drawRect(avX, avY, avW, avH, Color4(0.10f, 0.11f, 0.22f, 0.98f));
                    UIRenderer::drawRect(avX, avY + avH * 0.66f, avW, avH * 0.34f, Color4(0.15f, 0.24f, 0.16f, 0.98f));
                } else {
                    UIRenderer::drawRect(avX, avY, avW, avH, Color4(0.26f, 0.50f, 0.72f, 0.98f));
                    UIRenderer::drawRect(avX, avY + avH * 0.66f, avW, avH * 0.34f, Color4(0.20f, 0.44f, 0.18f, 0.98f));
                }
            } else {
                UIRenderer::drawRect(avX, avY, avW, avH, Color4(0.09f, 0.10f, 0.13f, 0.98f));
            }
            UIRenderer::drawRect(avX, avY, avW, avH, Color4(0, 0, 0, 0), true,
                                 isSel ? Color4(0.92f, 0.70f, 0.22f, 1.0f) : Color4(0.28f, 0.34f, 0.44f, 0.88f));

            // Keep 3D Avatar square & centered inside the seed-packet window
            float sqSize = std::min(avW - 6.0f, avH - 2.0f);
            float sqX = avX + (avW - sqSize) * 0.5f;
            float sqY = avY + (avH - sqSize) * 0.5f;
            bool isGenEntry = (item.sourceKind == 2 || IsGeneralUnitType(item.type)) && !(item.sourceKind >= 3 && item.skinItemId > 0);
            GLuint cardTex = 0;
            if (isGenEntry) {
                cardTex = AvatarLoader::getOrBakeGeneralPortraitTexture(item.type, screenW, screenH, false);
            } else {
                auto tIt = tierThumbCache.find(makeTierThumbKey(item));
                if (tIt != tierThumbCache.end()) cardTex = tIt->second;
            }
            if (cardTex != 0) {
                if (isGenEntry) {
                    GeneralElementInfo gEl = GetGeneralElementInfo(item.type);
                    UIRenderer::drawRect(avX + 1.0f, avY + 1.0f, avW - 2.0f, avH - 2.0f, gEl.bgColor, false);
                    glEnable(GL_TEXTURE_2D);
                    glBindTexture(GL_TEXTURE_2D, cardTex);
                    glColor4f(slotUnlocked ? 1.0f : 0.86f, slotUnlocked ? 1.0f : 0.88f, slotUnlocked ? 1.0f : 0.96f, 1.0f);
                    glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2f(sqX, sqY);
                    glTexCoord2f(1.0f, 1.0f); glVertex2f(sqX + sqSize, sqY);
                    glTexCoord2f(1.0f, 0.0f); glVertex2f(sqX + sqSize, sqY + sqSize);
                    glTexCoord2f(0.0f, 0.0f); glVertex2f(sqX, sqY + sqSize);
                    glEnd();
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glDisable(GL_TEXTURE_2D);
                    UIRenderer::drawRect(avX + 1.0f, avY + 1.0f, avW - 2.0f, 2.5f, gEl.color, false);
                } else {
                    glEnable(GL_TEXTURE_2D);
                    glBindTexture(GL_TEXTURE_2D, cardTex);
                    if (slotUnlocked) glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                    else              glColor4f(0.24f, 0.24f, 0.28f, 0.90f);
                    glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2f(sqX, sqY);
                    glTexCoord2f(1.0f, 1.0f); glVertex2f(sqX + sqSize, sqY);
                    glTexCoord2f(1.0f, 0.0f); glVertex2f(sqX + sqSize, sqY + sqSize);
                    glTexCoord2f(0.0f, 0.0f); glVertex2f(sqX, sqY + sqSize);
                    glEnd();
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glDisable(GL_TEXTURE_2D);
                }

                char idxTag[12];
                std::snprintf(idxTag, sizeof(idxTag), "%d", idx + 1);
                UIRenderer::drawString(idxTag, avX + 3.0f, avY + 4.0f, 7.6f, Color4(1.0f, 0.96f, 0.80f, 0.92f));

                TierRank itemTier = GetUnitTierRank(item.type, item.variantBossMode);
                const char* tierLbl = GetTierRankLabel(itemTier);
                Color4 tierFg = GetTierRankColor(itemTier);
                Color4 tierBg = GetTierRankBgColor(itemTier);
                float tPillW = (std::strlen(tierLbl) >= 3) ? 25.0f : ((std::strlen(tierLbl) == 2) ? 20.0f : 15.0f);
                float tPillX = avX + avW - tPillW - 2.0f;
                float tPillY = avY + 4.0f;
                UIRenderer::drawRect(tPillX, tPillY, tPillW, 12.5f, tierBg, true, tierFg);
                UIRenderer::drawStringCentered(tierLbl, tPillX + tPillW * 0.5f, tPillY + 1.5f, 7.2f, tierFg);

                if (!slotUnlocked) {
                    if (slotGenPreview) {
                        UIRenderer::drawRect(avX + 2.0f, avY + avH - 13.0f, 38.0f, 11.0f, Color4(0.38f, 0.14f, 0.14f, 0.90f), true, Color4(0.96f, 0.52f, 0.42f));
                        UIRenderer::drawStringCentered("UNOWNED", avX + 21.0f, avY + avH - 12.0f, 5.2f, Color4(1.0f, 0.86f, 0.80f));
                    } else {
                        drawPadlockIcon(sqX + sqSize - 4.0f, sqY + sqSize - 4.0f, 11.0f, Color4(0.98f, 0.42f, 0.36f));
                    }
                }
            } else {
                float fallbackYaw = isGenEntry ? -84.0f : (isSel ? (-24.0f + animTime * 22.0f) : -26.0f);
                queuedAvatars.push_back({ &item, slotUnlocked || slotGenPreview, sqX, sqY, sqSize, sqSize, fallbackYaw, avX, avY, avW, idx + 1 });
            }

            // Tactical Bottom Label Strip: Short Name + Bottom-Right Sun/Gold Cost Tag
            float lblY = by + avH + 7.0f;
            std::string shortNm = item.name;
            size_t maxChars = (B.gridCols >= 4) ? 10 : 13;
            if (shortNm.size() > maxChars) shortNm = shortNm.substr(0, maxChars - 1) + ".";
            UIRenderer::drawString(shortNm, bx + 5.0f, lblY + 2.0f, 8.2f,
                                   slotUnlocked ? darkInk : (slotGenPreview ? Color4(0.88f, 0.82f, 0.78f) : Color4(0.62f, 0.54f, 0.52f)));

            std::string tag;
            if (slotUnlocked) {
                tag = compactCostTag(item);
            } else if (item.sourceKind == 2) {
                if (item.unlockStage >= 900) tag = "5* POOL";
                else if (item.type == UnitType::HeroChronoTraveler) tag = upgrades.isNenePossessed ? "12-20" : "200M";
                else tag = FormatStageCode(std::max(1, item.unlockStage - 1));
            } else {
                tag = (item.unlockStage > 1) ? FormatStageCode(std::max(1, item.unlockStage - (item.sourceKind == 3 ? 0 : 1))) : "LOCK";
            }
            if (!tag.empty()) {
                float pillW = std::min(48.0f, std::max(28.0f, UIRenderer::getStringWidth(tag, 7.2f) + 8.0f));
                float pillX = bx + B.colW - pillW - 3.0f;
                UIRenderer::drawRect(pillX, lblY, pillW, 14.0f,
                                     slotUnlocked ? Color4(0.94f, 0.78f, 0.26f, 0.96f) : Color4(0.44f, 0.20f, 0.18f, 0.95f),
                                     true, Color4(0.30f, 0.22f, 0.08f, 0.85f));
                UIRenderer::drawStringCentered(tag, pillX + pillW * 0.5f, lblY + 1.5f, 7.2f,
                                               slotUnlocked ? Color4(0.14f, 0.09f, 0.02f) : Color4(1.0f, 0.86f, 0.72f));
            }
        }

        // Left-Page Brass Scrollbar
        float sbX = B.rosterX + B.rosterW + 4.0f;
        UIRenderer::drawRect(sbX, B.rosterY, 10.0f, B.rosterH, Color4(0.14f, 0.17f, 0.24f, 0.94f), true, inkBorder);
        if (maxScroll > 0) {
            float thumbFrac = std::clamp((float)B.visibleRows / (float)totalRows, 0.14f, 1.0f);
            float thumbH = B.rosterH * thumbFrac;
            float thumbY = B.rosterY + ((float)rosterScrollRow / (float)maxScroll) * (B.rosterH - thumbH);
            UIRenderer::drawRect(sbX + 1.0f, thumbY, 8.0f, thumbH,
                                 isNightSide ? Color4(0.56f, 0.16f, 0.22f, 0.96f) : Color4(0.20f, 0.54f, 0.20f, 0.96f),
                                 true, Color4(0.96f, 0.77f, 0.24f));
        }

        // Bottom-Center Page Navigation Controls (Left Arrow = Prev Page | PAGE X / Y | Right Arrow = Next Page)
        int perPage = std::max(1, B.gridCols * B.visibleRows);
        int totalPages = std::max(1, (nFiltered + perPage - 1) / perPage);
        int curPage = computeRosterPage(rosterScrollRow, totalRows, B.visibleRows, totalPages);
        float navMidX = B.coverX + B.coverW * 0.50f;

        UIRenderer::drawRect(navMidX - 204.0f, B.footerY - 4.0f, 408.0f, 30.0f,
                             Color4(0.24f, 0.14f, 0.07f, 0.96f), true, Color4(0.92f, 0.72f, 0.24f, 0.92f));

        // Left-pointing Arrow Button (< PREV PAGE)
        UIRenderer::drawRect(navMidX - 196.0f, B.footerY, 132.0f, 22.0f,
                             Color4(0.42f, 0.24f, 0.12f, 0.98f), true, Color4(0.98f, 0.80f, 0.26f));
        glColor4f(1.0f, 0.92f, 0.45f, 1.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(navMidX - 186.0f, B.footerY + 11.0f);
        glVertex2f(navMidX - 174.0f, B.footerY + 4.0f);
        glVertex2f(navMidX - 174.0f, B.footerY + 18.0f);
        glEnd();
        UIRenderer::drawString("PREV PAGE", navMidX - 166.0f, B.footerY + 5.0f, 9.4f, Color4(1.0f, 0.94f, 0.76f));

        char folioBuf[48];
        std::snprintf(folioBuf, sizeof(folioBuf), "PAGE %d / %d (%d)", curPage + 1, totalPages, nFiltered);
        UIRenderer::drawStringCentered(folioBuf, navMidX, B.footerY + 5.0f, 9.6f, Color4(1.0f, 0.94f, 0.76f));

        // Right-pointing Arrow Button (NEXT PAGE >)
        UIRenderer::drawRect(navMidX + 64.0f, B.footerY, 132.0f, 22.0f,
                             Color4(0.42f, 0.24f, 0.12f, 0.98f), true, Color4(0.98f, 0.80f, 0.26f));
        UIRenderer::drawString("NEXT PAGE", navMidX + 76.0f, B.footerY + 5.0f, 9.4f, Color4(1.0f, 0.94f, 0.76f));
        glColor4f(1.0f, 0.92f, 0.45f, 1.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(navMidX + 186.0f, B.footerY + 11.0f);
        glVertex2f(navMidX + 174.0f, B.footerY + 4.0f);
        glVertex2f(navMidX + 174.0f, B.footerY + 18.0f);
        glEnd();

        // =========================================================================
        // 4. RIGHT PAGE: CLASSIC Royal Almanac SPECIMEN SHOWCASE
        // =========================================================================
        if (!entryPtr) {
            float rxEmpty = B.rightPageX + 18.0f;
            float rwEmpty = B.rightPageW - 36.0f;
            UIRenderer::drawRect(rxEmpty, B.vpBoxY, rwEmpty, B.pageBottomY - B.vpBoxY - 24.0f,
                                 Color4(0.10f, 0.12f, 0.17f, 0.96f), true, Color4(0.58f, 0.45f, 0.22f, 0.85f));
            UIRenderer::drawStringCentered("NO SPECIMEN SELECTED", rxEmpty + rwEmpty * 0.5f, B.vpBoxY + 120.0f, 14.0f, goldInk);
            return;
        }
        const TomeEntry& entry = *entryPtr;
        bool isGeneralPreview = (!isUnlocked && entry.sourceKind == 2);
        bool revealDetails = (isUnlocked || isGeneralPreview);

        float rx = B.rightPageX + 18.0f;
        float rw = B.rightPageW - 36.0f;

        // 4A. Top Lawn / Night Graveyard Diorama Window
        UIRenderer::drawRect(B.vpBoxX - 4.0f, B.vpBoxY - 4.0f, B.vpBoxW + 8.0f, B.vpBoxH + 8.0f,
                             Color4(0.42f, 0.26f, 0.12f, 0.96f), true, Color4(0.92f, 0.74f, 0.26f));
        if (!revealDetails) {
            UIRenderer::drawRect(B.vpBoxX, B.vpBoxY, B.vpBoxW, B.vpBoxH, Color4(0.10f, 0.10f, 0.12f, 1.0f), true, Color4(0.75f, 0.28f, 0.26f));
        } else if (isNightSide) {
            // Night Graveyard Twilight Backdrop + Soft Pale Moon Glow
            UIRenderer::drawRect(B.vpBoxX, B.vpBoxY, B.vpBoxW, B.vpBoxH, Color4(0.08f, 0.09f, 0.20f, 1.0f));
            UIRenderer::drawRect(B.vpBoxX, B.vpBoxY + B.vpBoxH * 0.56f, B.vpBoxW, B.vpBoxH * 0.44f, Color4(0.12f, 0.14f, 0.25f, 0.95f));
            UIRenderer::drawRect(B.vpBoxX + B.vpBoxW - 64.0f, B.vpBoxY + 14.0f, 32.0f, 32.0f, Color4(0.94f, 0.90f, 0.72f, 0.82f));
        } else {
            // Cheerful Daytime Tactical Backyard Sky + Distant Garden Haze
            UIRenderer::drawRect(B.vpBoxX, B.vpBoxY, B.vpBoxW, B.vpBoxH, Color4(0.42f, 0.74f, 0.96f, 1.0f));
            UIRenderer::drawRect(B.vpBoxX, B.vpBoxY + B.vpBoxH * 0.52f, B.vpBoxW, B.vpBoxH * 0.48f, Color4(0.66f, 0.88f, 0.98f, 0.95f));
            UIRenderer::drawRect(B.vpBoxX + 26.0f, B.vpBoxY + 18.0f, 64.0f, 16.0f, Color4(1.0f, 1.0f, 1.0f, 0.45f));
            UIRenderer::drawRect(B.vpBoxX + B.vpBoxW - 96.0f, B.vpBoxY + 26.0f, 72.0f, 15.0f, Color4(1.0f, 1.0f, 1.0f, 0.40f));
        }
        UIRenderer::drawRect(B.vpBoxX, B.vpBoxY, B.vpBoxW, B.vpBoxH, Color4(0, 0, 0, 0), true,
                             isUnlocked ? Color4(0.88f, 0.68f, 0.22f, 0.95f)
                                        : (isGeneralPreview ? Color4(0.95f, 0.60f, 0.30f, 0.95f) : Color4(0.82f, 0.30f, 0.28f, 0.95f)));

        // Hint Ribbon along bottom edge of Diorama
        UIRenderer::drawRect(B.vpBoxX + 1.0f, B.vpBoxY + B.vpBoxH - 22.0f, B.vpBoxW - 2.0f, 21.0f, Color4(0.10f, 0.08f, 0.06f, 0.65f));
        char zoomBuf[32];
        std::snprintf(zoomBuf, sizeof(zoomBuf), "%.2fx", modelZoom);
        UIRenderer::drawString("DRAG L/R + UP/DOWN  |  SCROLL TO ZOOM (" + std::string(zoomBuf) + ")",
                               B.vpBoxX + 12.0f, B.vpBoxY + B.vpBoxH - 17.0f, 9.2f, Color4(0.98f, 0.92f, 0.76f));
        if (entry.type == UnitType::HeroChronoTraveler && isUnlocked) {
            if (codexWaitTimer >= 180.0f && codexGachaAct >= 0 && codexGachaAct < 4 && codexVoiceCooldown <= 0.0f) {
                float cyc = ModelDrawer::kChronoActStarts[codexGachaAct] + codexGachaTimer;
                if (cyc >= 2.0f && cyc <= 2.6f) {
                    pendingCodexVoice = 1;
                    codexVoiceCooldown = 4.2f;
                } else if (cyc >= 6.8f && cyc <= 7.4f) {
                    pendingCodexVoice = 2;
                    codexVoiceCooldown = 4.5f;
                } else if (cyc >= 10.6f && cyc <= 11.4f) {
                    pendingCodexVoice = 3;
                    codexVoiceCooldown = 5.0f;
                } else if (cyc >= 20.6f && cyc <= 21.4f) {
                    pendingCodexVoice = 4;
                    codexVoiceCooldown = 5.0f;
                } else if (cyc >= 33.8f && cyc <= 34.5f) {
                    pendingCodexVoice = 5;
                    codexVoiceCooldown = 5.0f;
                }
            }
            float pillW = 152.0f;
            float pillX = B.vpBoxX + B.vpBoxW - pillW - 4.0f;
            float pillY = B.vpBoxY + B.vpBoxH - 21.0f;
            bool inShowcase = (codexWaitTimer >= 180.0f);
            Color4 pBg = inShowcase ? Color4(0.76f, 0.34f, 0.12f, 0.94f) : Color4(0.18f, 0.44f, 0.56f, 0.94f);
            UIRenderer::drawRect(pillX, pillY, pillW, 19.0f, pBg, true, Color4(0.98f, 0.84f, 0.34f));
            char pTxt[40];
            if (inShowcase && codexGachaAct >= 0 && codexGachaAct < 4) {
                static const char* kActLabels[4] = { "CARROT", "JUGGLE", "BALANCE", "PORTAL" };
                std::snprintf(pTxt, sizeof(pTxt), "GACHA:%s [RESET]", kActLabels[codexGachaAct]);
            } else if (inShowcase) {
                std::snprintf(pTxt, sizeof(pTxt), "GACHA IDLE [RESET]");
            } else {
                int rem = std::max(0, 180 - (int)codexWaitTimer);
                std::snprintf(pTxt, sizeof(pTxt), "%d:%02d [GACHA PREVIEW]", rem / 60, rem % 60);
            }
            UIRenderer::drawStringCentered(pTxt, pillX + pillW * 0.5f, pillY + 4.0f, 8.2f, Color4(1.0f, 0.97f, 0.84f));
        }

        // 4B. Tactical Specimen Title & Dynamically Sized Unclipped Race/Tier Badges
        float ry = B.vpBoxY + B.vpBoxH + 8.0f;
        TierRank eTier = GetUnitTierRank(entry.type, entry.variantBossMode);
        const char* eTierLbl = GetTierRankLabel(eTier);
        Color4 eTierFg = GetTierRankColor(eTier);
        Color4 eTierBg = GetTierRankBgColor(eTier);
        const char* eRaceName = GetUnitRaceLabel(entry.type);
        std::string tierPillTxt = std::string("TIER ") + eTierLbl + " | " + eRaceName;
        std::string clsShort = entry.subClass;
        float tRibW = std::min(rw * 0.44f, std::max(128.0f, UIRenderer::getStringWidth(tierPillTxt, 8.8f) + 20.0f));
        float cRibW = std::min(rw * 0.44f, std::max(146.0f, UIRenderer::getStringWidth(clsShort, 8.8f) + 18.0f));
        float maxHdrW = rw - std::max(tRibW, cRibW) - 12.0f;

        auto fitTrunc = [](std::string s, float maxW, float sz) {
            if (UIRenderer::getStringWidth(s, sz) <= maxW) return s;
            while (s.size() > 3 && UIRenderer::getStringWidth(s + "..", sz) > maxW) s.pop_back();
            return s + "..";
        };

        std::string titleDisplay = fitTrunc(isUnlocked ? entry.name : (entry.name + (isGeneralPreview ? " [NOT OWNED]" : " [LOCKED]")), maxHdrW, 17.5f);
        UIRenderer::drawString(titleDisplay, rx, ry, 17.5f, isUnlocked ? darkInk : (isGeneralPreview ? Color4(1.0f, 0.76f, 0.42f) : crimsonInk));

        UIRenderer::drawRect(rx + rw - cRibW, ry + 1.0f, cRibW, 19.0f,
                             isNightSide ? Color4(0.30f, 0.14f, 0.24f, 0.94f) : Color4(0.16f, 0.36f, 0.20f, 0.94f),
                             true, Color4(0.84f, 0.65f, 0.24f));
        UIRenderer::drawStringCentered(fitTrunc(clsShort, cRibW - 10.0f, 8.6f), rx + rw - cRibW * 0.5f, ry + 4.5f, 8.6f, Color4(1.0f, 0.95f, 0.76f));

        UIRenderer::drawRect(rx + rw - tRibW, ry + 22.0f, tRibW, 17.0f, eTierBg, true, eTierFg);
        UIRenderer::drawStringCentered(tierPillTxt, rx + rw - tRibW * 0.5f, ry + 24.5f, 8.8f, eTierFg);

        std::string subLineTxt = fitTrunc(entry.title + "  -  " + entry.role, maxHdrW, 10.2f);
        UIRenderer::drawString(subLineTxt, rx, ry + 23.0f, 10.2f, goldInk);

        // 4C. Calm High-Contrast Slate Stat Card (zero bright glare!)
        float cardY = ry + 43.0f;
        float cardH = 84.0f;
        UIRenderer::drawRect(rx, cardY, rw, cardH, Color4(0.12f, 0.15f, 0.21f, 0.98f), true, Color4(0.62f, 0.48f, 0.22f, 0.92f));
        UIRenderer::drawRect(rx + 2.0f, cardY + 2.0f, rw - 4.0f, cardH - 4.0f, Color4(0, 0, 0, 0), true, Color4(0.30f, 0.38f, 0.52f, 0.55f));

        float col1X = rx + 12.0f;
        float col2X = rx + rw * 0.50f;
        float colWMax = rw * 0.48f - 14.0f;
        if (!revealDetails) {
            UIRenderer::drawString("HP:  [???]", col1X, cardY + 8.0f, 11.0f, Color4(0.68f, 0.72f, 0.78f));
            UIRenderer::drawString("DMG: [???]", col1X, cardY + 26.0f, 11.0f, Color4(0.68f, 0.72f, 0.78f));
            UIRenderer::drawString("ARMOR: [???]", col2X, cardY + 8.0f, 11.0f, Color4(0.68f, 0.72f, 0.78f));
            UIRenderer::drawString("SPEED: [???]", col2X, cardY + 26.0f, 11.0f, Color4(0.68f, 0.72f, 0.78f));
        } else {
            UIRenderer::drawString(fitTrunc("HP: " + entry.hp, colWMax, 11.0f), col1X, cardY + 7.0f, 11.0f, Color4(0.46f, 0.92f, 0.58f));
            UIRenderer::drawString(fitTrunc("DAMAGE: " + entry.damage, colWMax, 11.0f), col1X, cardY + 25.0f, 11.0f, Color4(1.00f, 0.56f, 0.50f));
            UIRenderer::drawString(fitTrunc("RANGE: " + entry.range, colWMax, 10.4f), col1X, cardY + 43.0f, 10.4f, darkInk);

            UIRenderer::drawString(fitTrunc("ARMOR: " + entry.armor, colWMax, 11.0f), col2X, cardY + 7.0f, 11.0f, Color4(0.96f, 0.78f, 0.36f));
            UIRenderer::drawString(fitTrunc("SPEED: " + entry.speed, colWMax, 11.0f), col2X, cardY + 25.0f, 11.0f, Color4(0.48f, 0.82f, 1.00f));
            UIRenderer::drawString(fitTrunc("CLASS: " + entry.role, colWMax, 10.4f), col2X, cardY + 43.0f, 10.4f, darkInk);
        }

        // Bottom Cost & Unlock Ribbon inside Stat Card
        UIRenderer::drawRect(rx + 2.0f, cardY + cardH - 21.0f, rw - 4.0f, 19.0f, Color4(0.08f, 0.10f, 0.14f, 0.98f));
        UIRenderer::drawString(fitTrunc("COST: " + entry.costOrBounty, colWMax, 10.0f), col1X, cardY + cardH - 17.5f, 10.0f, Color4(1.0f, 0.90f, 0.42f));
        UIRenderer::drawString(fitTrunc("UNLOCK: " + entry.unlockRequirement, colWMax, 10.0f), col2X, cardY + cardH - 17.5f, 10.0f, Color4(0.76f, 0.96f, 0.78f));

        // 4D. Mastery / Ultimate Badges & Scrollable Comfort-Reading Dossier
        float nextY = cardY + cardH + 7.0f;
        if (isUnlocked && (entry.sourceKind == 1 || entry.sourceKind == 2)) {
            std::string masteryLine;
            if (upgrades.hasUnitBuff(entry.type, 0)) masteryLine += "[HARD +10% ATK] ";
            if (upgrades.hasUnitBuff(entry.type, 1)) masteryLine += "[V.HARD -15% COST] ";
            if (upgrades.hasUnitBuff(entry.type, 2)) masteryLine += "[NIGHTMARE +25% HP] ";
            if (upgrades.hasUnitBuff(entry.type, 3)) masteryLine += "[ULT +45% SPD]";
            if (!masteryLine.empty()) {
                UIRenderer::drawRect(rx, nextY, rw, 21.0f, Color4(0.13f, 0.28f, 0.14f, 0.96f), true, Color4(0.48f, 0.88f, 0.46f));
                UIRenderer::drawString(fitTrunc("MASTERY: " + masteryLine, rw - 16.0f, 10.0f), rx + 8.0f, nextY + 4.5f, 10.0f, Color4(0.88f, 1.0f, 0.80f));
                nextY += 25.0f;
            }
        }
        if (isUnlocked) {
            if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(entry.type)) {
                UIRenderer::drawRect(rx, nextY, rw, 21.0f, Color4(0.24f, 0.16f, 0.06f, 0.96f), true, Color4(0.95f, 0.76f, 0.24f));
                UIRenderer::drawString(fitTrunc("ULTIMATE: " + std::string(usp->statScaleNote) + " | SAC " + std::to_string(usp->sacrificeCount) + "x " + usp->sacBaseName, rw - 16.0f, 9.8f),
                                       rx + 8.0f, nextY + 4.5f, 9.8f, Color4(1.0f, 0.92f, 0.42f));
                nextY += 25.0f;
            }
        }

        // Scrollable Dark Archival Reading Well (Crisp 15px Normal Prose, Wide Spacing, 0% Clipped!)
        float maxTextY = B.footerY - 6.0f;
        float bioH = std::max(80.0f, maxTextY - nextY);
        rightDocBoxY = nextY;
        rightDocBoxH = bioH;

        UIRenderer::drawRect(rx, nextY, rw, bioH, Color4(0.10f, 0.12f, 0.17f, 0.99f), true, Color4(0.58f, 0.45f, 0.22f, 0.90f));
        float textPadX = 16.0f;
        float textW = std::max(120.0f, rw - 42.0f);

        if (cachedBioTab != currentTab || cachedBioSel != selectedIndex ||
            cachedBioFilter != currentSubFilter || cachedBioUnl != isUnlocked ||
            std::abs(cachedBioW - textW) > 1.5f) {
            cachedBioTab = currentTab;
            cachedBioSel = selectedIndex;
            cachedBioFilter = currentSubFilter;
            cachedBioUnl = isUnlocked;
            cachedBioW = textW;
            cachedBioLines.clear();
            cachedBioTotalH = 0.0f;

            auto pushSection = [&](const std::string& hdr, const std::string& body, const Color4& hCol, const Color4& bCol) {
                cachedBioLines.push_back({ hdr, 13.5f, 24.0f, hCol, true });
                cachedBioTotalH += 24.0f;
                for (const auto& ln : wrapInkText(body, textW, 12.2f)) {
                    bool isChap = (ln.rfind("===", 0) == 0);
                    float fSz = isChap ? 13.5f : 12.2f;
                    float stp = isChap ? 26.0f : (ln.empty() ? 11.0f : 20.5f);
                    Color4 colUse = isChap ? Color4(0.98f, 0.84f, 0.42f, 1.0f) : bCol;
                    cachedBioLines.push_back({ ln, fSz, stp, colUse, isChap });
                    cachedBioTotalH += stp;
                }
                cachedBioLines.push_back({ "", 12.2f, 12.0f, bCol, false });
                cachedBioTotalH += 12.0f;
            };

            Color4 bodyInk(0.91f, 0.89f, 0.84f, 1.0f);
            if (!isUnlocked && !isGeneralPreview) {
                std::string howTxt = "- Requirement: " + entry.unlockRequirement +
                    "\n- Defeat stages and milestone bosses to reveal complete combat stats!";
                pushSection("HOW TO UNLOCK IN ALMANAC:", howTxt, crimsonInk, bodyInk);
                pushSection("CHRONICLE & RUMORED FIELD ARCHIVES:", entry.lore + "\n\n" + entry.quote, goldInk, bodyInk);
            } else {
                if (isGeneralPreview) {
                    GeneralElementInfo gElInfo = GetGeneralElementInfo(entry.type);
                    const char* sigWeap = UpgradeManager::GetGeneralSignatureWeaponName(entry.type);
                    std::string obtainTxt = "- Recruitment / Unlock: " + entry.unlockRequirement
                        + "\n- Element & Resonance: " + std::string(gElInfo.name) + " (" + gElInfo.resonanceTag + ")"
                        + "\n- Signature Weapon: " + std::string(sigWeap ? sigWeap : "Citadel Relic");
                    pushSection("HOW TO OBTAIN / RECRUIT GENERAL:", obtainTxt, Color4(0.45f, 0.90f, 1.0f), bodyInk);
                }
                pushSection("SPECIAL & TACTICAL TRAITS:", entry.special, crimsonInk, bodyInk);
                pushSection("ALMANAC BIOGRAPHY & QUOTE:", entry.lore + "\n\n" + entry.quote, goldInk, bodyInk);
            }
        }

        rightDocMaxScrollY = std::max(0.0f, cachedBioTotalH - (bioH - 18.0f));
        rightDocScrollY = std::clamp(rightDocScrollY, 0.0f, rightDocMaxScrollY);

        glEnable(GL_SCISSOR_TEST);
        glScissor((int)rx + 2, screenH - (int)(nextY + bioH - 2.0f), (int)rw - 18, (int)bioH - 4);
        float bioCursorY = nextY + 10.0f - rightDocScrollY;
        for (const auto& bl : cachedBioLines) {
            if (!bl.text.empty() && bioCursorY + bl.stepY >= nextY && bioCursorY <= nextY + bioH) {
                if (bl.isChapterHdr) {
                    UIRenderer::drawRect(rx + textPadX, bioCursorY + 19.0f, textW - 4.0f, 1.0f, Color4(bl.color.r, bl.color.g, bl.color.b, 0.38f));
                }
                UIRenderer::drawString(bl.text, rx + textPadX, bioCursorY, bl.fontSize, bl.color);
            }
            bioCursorY += bl.stepY;
        }
        glDisable(GL_SCISSOR_TEST);

        if (rightDocMaxScrollY > 0.0f) {
            float sbX = rx + rw - 11.0f;
            float sbTrackY = nextY + 6.0f;
            float sbTrackH = std::max(24.0f, bioH - 12.0f);
            UIRenderer::drawRect(sbX, sbTrackY, 6.0f, sbTrackH, Color4(0.20f, 0.24f, 0.32f, 0.92f));
            float thF = std::clamp(bioH / std::max(1.0f, cachedBioTotalH), 0.10f, 1.0f);
            float thH = std::max(18.0f, sbTrackH * thF);
            float thY = sbTrackY + (rightDocScrollY / rightDocMaxScrollY) * (sbTrackH - thH);
            UIRenderer::drawRect(sbX, thY, 6.0f, thH, Color4(0.84f, 0.64f, 0.22f, 0.96f), true, Color4(1.0f, 0.88f, 0.45f));
        }

        // Right Page Entry Tag + Non-Overlapping Scroll Hint along Page Footer
        char pageNumBuf[96];
        if (rightDocMaxScrollY > 0.0f) {
            std::snprintf(pageNumBuf, sizeof(pageNumBuf), "-- CH %d . ENTRY %d  |  WHEEL TO SCROLL --", currentTab + 1, selectedIndex + 1);
        } else {
            std::snprintf(pageNumBuf, sizeof(pageNumBuf), "-- CHAPTER %d . ENTRY %d --", currentTab + 1, selectedIndex + 1);
        }
        UIRenderer::drawString(pageNumBuf, B.rightPageX + B.rightPageW - UIRenderer::getStringWidth(pageNumBuf, 9.2f) - 16.0f, B.pageBottomY - 17.0f, 9.2f, goldInk);

        // =========================================================================
        // 5. RENDER 3D DIORAMA MODEL (ON LAWN / GRAVEYARD TURF) + CARD PORTRAITS
        // =========================================================================
        render3DModelInBox(screenW, screenH, entry, animTime, isUnlocked, isNightSide,
                           (int)B.vpBoxX, (int)B.vpBoxY, (int)B.vpBoxW, (int)B.vpBoxH);

        for (const auto& av : queuedAvatars) {
            render3DAvatarInBox(screenW, screenH, *av.entry, animTime, av.unlocked,
                                (int)av.x, (int)av.y, (int)av.w, (int)av.h, av.yawDeg);
        }

        Renderer3D::setup2DProjection(screenW, screenH);
        for (size_t i = 0; i < queuedAvatars.size(); i++) {
            const auto& av = queuedAvatars[i];
            // Index # top-left + Tier Badge Pill (D..SSS) top-right crisp over 3D avatar
            char idxTag[12];
            std::snprintf(idxTag, sizeof(idxTag), "%d", av.rankIndex);
            UIRenderer::drawString(idxTag, av.boxX + 3.0f, av.boxY + 2.0f, 7.6f, Color4(1.0f, 0.96f, 0.80f, 0.92f));

            TierRank itemTier = GetUnitTierRank(av.entry->type, av.entry->variantBossMode);
            const char* tierLbl = GetTierRankLabel(itemTier);
            Color4 tierFg = GetTierRankColor(itemTier);
            Color4 tierBg = GetTierRankBgColor(itemTier);
            float tPillW = (std::strlen(tierLbl) >= 3) ? 25.0f : ((std::strlen(tierLbl) == 2) ? 20.0f : 15.0f);
            float tPillX = av.boxX + av.boxW - tPillW - 2.0f;
            float tPillY = av.boxY + 2.0f;
            UIRenderer::drawRect(tPillX, tPillY, tPillW, 12.5f, tierBg, true, tierFg);
            UIRenderer::drawStringCentered(tierLbl, tPillX + tPillW * 0.5f, tPillY + 1.5f, 7.2f, tierFg);

            if (!av.unlocked) {
                drawPadlockIcon(av.x + av.w - 4.0f, av.y + av.h - 4.0f, 11.0f, Color4(0.98f, 0.42f, 0.36f));
            }
        }
    }

    static void getModelFraming(const TomeEntry& entry, float& fitH, float& centerY) {
        if (entry.sourceKind >= 3 && entry.skinItemId > 0) {
            for (const auto& sk : g_skins.skins) {
                if (sk.id == entry.skinItemId) {
                    if (sk.category == SkinCategory::Weapon) { fitH = 19.0f; centerY = 9.0f; return; }
                    if (sk.category == SkinCategory::Armor) { fitH = 22.0f; centerY = 10.2f; return; }
                    if (sk.category == SkinCategory::CastleWall) { fitH = 26.0f; centerY = 12.5f; return; }
                    if (sk.category == SkinCategory::FlyingSquadron) { fitH = 28.0f; centerY = 13.5f; return; }
                }
            }
        }
        switch (entry.type) {
            case UnitType::MountedKnight:
            case UnitType::ZombieMounted:
            case UnitType::UndeadSpectralRider:
            case UnitType::UndeadPhantomLancer:
            case UnitType::UndeadHeadlessHorseman:
            case UnitType::UndeadEliteCavalier:
            case UnitType::ThunderCavalry:
            case UnitType::RoyalDragoon:
                fitH = 26.5f; centerY = 12.2f; break;
            case UnitType::SkyRider:
            case UnitType::AegisPegasus:
            case UnitType::GryphonBomber:
                fitH = 29.0f; centerY = 14.0f; break;
            case UnitType::ZombieQueen:
            case UnitType::HeroEmpressXuanYu:
                fitH = 24.5f; centerY = 11.5f; break;
            case UnitType::Cannonball:
                fitH = 20.0f; centerY = 7.5f; break;
            case UnitType::HeroCaptainLyra:
                fitH = 24.5f; centerY = 14.3f; break;
            case UnitType::Ballista:
            case UnitType::SiegeMortar:
            case UnitType::HeavyCatapult:
            case UnitType::Valkyrie:
            case UnitType::HeroSirGalahad:
            case UnitType::HeroLadyZephyr:
            case UnitType::HeroGrimIronbeard:
            case UnitType::HeroLordDave:
                fitH = 22.5f; centerY = 10.5f; break;
            case UnitType::HeroChronoTraveler:
            case UnitType::HeroYume:
                fitH = 21.0f; centerY = 10.6f; break;
            case UnitType::ZombieTank:
            case UnitType::OverlordBoss:
            case UnitType::MiniBossGraveTitan:
            case UnitType::MiniBossAbyssalButcher:
            case UnitType::MiniBossDreadRevenant:
            case UnitType::MiniBossBlightBehemoth:
            case UnitType::MiniBossNetherColossus:
            case UnitType::UndeadAbominationHulk:
            case UnitType::UndeadRottingJuggernaut:
            case UnitType::UndeadIroncladColossus:
            case UnitType::UndeadDreadBastion:
            case UnitType::UndeadAbyssalBulwark:
                fitH = 27.0f; centerY = 12.5f; break;
            case UnitType::VampireLordBoss:
            case UnitType::VladNeneBoss:
                fitH = 31.0f; centerY = 14.5f; break;
            case UnitType::VampireNightmare:
                fitH = 23.0f; centerY = 11.0f; break;
            case UnitType::StandardBearer:
            case UnitType::Bannerman:
                fitH = 24.5f; centerY = 11.5f; break;
            case UnitType::ExplosiveBarrel:
                fitH = 12.0f; centerY = 4.5f; break;
            default:
                if (IsOffBannerGeneral(entry.type)) {
                    float hs = GetGeneralHeightScale(entry.type);
                    fitH = 22.5f * hs;
                    centerY = 10.6f * hs;
                } else if (const ExtraVampireSpec* evp = GetExtraVampireSpec(entry.type)) {
                    if (evp->isMounted) { fitH = 23.0f; centerY = 11.0f; }
                    else { fitH = 19.5f * evp->scale; centerY = 9.0f * evp->scale; }
                } else {
                    fitH = 19.5f; centerY = 9.0f;
                }
                break;
        }
    }

    static void drawArtilleryCannonShowcase(float animTime) {
        glPushMatrix();
        Renderer3D::drawContactShadow(0, 0, 8.5f, 6.5f, 0.45f);
        Color4 oak(0.42f, 0.24f, 0.12f);
        Color4 bronze(0.55f, 0.44f, 0.24f);
        Color4 brass(0.96f, 0.78f, 0.24f);
        Color4 iron(0.26f, 0.28f, 0.32f);

        Renderer3D::setMetalMaterial(70.0f);
        // Oak Carriage Frame & 4 Iron Wheels
        glTranslatef(0.0f, 2.2f, 0.0f);
        Renderer3D::drawBox(11.0f, 3.2f, 7.2f, oak);
        for (int wx = -4; wx <= 4; wx += 8) {
            for (int wz = -4; wz <= 4; wz += 8) {
                glPushMatrix();
                glTranslatef((float)wx, -0.5f, (float)wz);
                glRotatef(90.0f, 1, 0, 0);
                Renderer3D::drawCylinder(2.2f, 2.2f, 1.1f, 14, iron);
                Renderer3D::drawSphere(0.75f, 6, 6, brass);
                glPopMatrix();
            }
        }
        // Tilted Bronze Bombard Barrel
        glPushMatrix();
        glTranslatef(1.2f, 3.6f, 0.0f);
        glRotatef(-72.0f, 0, 0, 1);
        Renderer3D::drawCylinder(2.6f, 2.0f, 14.5f, 16, bronze);
        glTranslatef(0.0f, 7.2f, 0.0f);
        Renderer3D::drawCylinder(2.35f, 2.35f, 1.4f, 16, brass);
        glPopMatrix();
        // Stacked Iron Cannonballs Beside Carriage
        for (float bx : { -3.5f, -1.6f }) {
            glPushMatrix();
            glTranslatef(bx, 2.2f, 2.6f);
            Renderer3D::drawSphere(1.1f, 10, 10, iron);
            glPopMatrix();
        }
        // Glowing Matchlock Fuse Spark
        float spark = 0.8f + 0.25f * std::sin(animTime * 15.0f);
        glTranslatef(-4.8f, 3.2f, 0.0f);
        Renderer3D::setEmissive(Color4(1.0f, 0.55f, 0.12f), 0.9f);
        Renderer3D::drawSphere(0.75f * spark, 8, 8, Color4(1.0f, 0.72f, 0.18f));
        Renderer3D::resetMaterial();
        glPopMatrix();
    }

    static void drawSkinShowcase(const SkinItem& sk, float animTime) {
        if (sk.category == SkinCategory::Weapon) {
            ModelDrawer::drawWeaponSkinPreview(sk, animTime);
        } else if (sk.category == SkinCategory::Armor) {
            glPushMatrix();
            glScalef(0.88f, 0.88f, 0.88f);
            for (float side : { -1.0f, 1.0f }) {
                ModelDrawer::drawJointedLeg(0.0f, 6.8f, side * 1.65f, 0.0f, 0.0f, 0.0f,
                    3.6f, 3.4f, 1.35f, 1.1f, 0.9f, sk.primaryColor, sk.primaryColor, sk.accentColor, true, true);
            }
            glPushMatrix();
            glTranslatef(0.0f, 6.8f, 0.0f);
            Renderer3D::setMetalMaterial(88.0f);
            Renderer3D::drawLoftedTorso(2.6f, 3.0f, 2.7f, 3.5f, 3.8f, 4.4f, 7.6f, 12, sk.primaryColor);
            glPushMatrix();
            glTranslatef(0.35f, 3.4f, 0.0f);
            Renderer3D::drawBox(3.8f, 6.2f, 3.8f, sk.secondaryColor);
            glPopMatrix();
            glPushMatrix();
            glTranslatef(0.15f, 9.8f, 0.0f);
            Renderer3D::drawHumanFace(1.12f, ModelDrawer::colSkin(), Color4(0.25f, 0.65f, 1.0f), false);
            glPushMatrix();
            glTranslatef(-0.15f, 1.7f, 0.0f);
            Renderer3D::drawDome(3.0f, 6, 12, sk.primaryColor);
            glPopMatrix();
            glPopMatrix();
            ModelDrawer::drawArmorSkinFlourishes(7.2f, 3.9f, animTime, &sk);
            glPopMatrix();
            glPopMatrix();
        } else if (sk.category == SkinCategory::CastleWall) {
            glPushMatrix();
            glTranslatef(0, 1.4f, 0);
            Renderer3D::drawBox(14.0f, 3.0f, 14.0f, sk.secondaryColor);
            glTranslatef(0, 7.0f, 0);
            Renderer3D::drawBox(12.0f, 11.5f, 12.0f, sk.primaryColor);
            glTranslatef(0, 6.8f, 0);
            Renderer3D::drawBox(14.5f, 2.0f, 14.5f, sk.secondaryColor);
            glTranslatef(0, 5.5f, 0);
            Renderer3D::drawCone(9.0f, 10.0f, 14, sk.accentColor);
            if (sk.vfxStyle != SkinVfxStyle::Clean) {
                glTranslatef(0, -12.0f, 0);
                Renderer3D::drawSkinVfxAura(animTime, static_cast<int>(sk.vfxStyle), sk.glowIntensity * 0.8f, sk.primaryColor, sk.accentColor, 9.5f, 16.0f);
            }
            glPopMatrix();
        } else if (sk.category == SkinCategory::FlyingSquadron) {
            if (sk.name.find("Valkyrie") != std::string::npos) {
                ModelDrawer::drawSpecialistDefender(UnitType::Valkyrie, animTime, 0.0f, true);
            } else if (sk.name.find("Dragonhawk") != std::string::npos) {
                ModelDrawer::drawSkyRider(animTime, 0.0f, true);
                glPushMatrix();
                glTranslatef(0.0f, 5.0f, 0.0f);
                Renderer3D::drawSkinVfxAura(animTime, static_cast<int>(SkinVfxStyle::SolarFire), 1.0f, sk.primaryColor, sk.accentColor, 9.0f, 15.0f);
                glPopMatrix();
            } else {
                ModelDrawer::drawSkyRider(animTime, 0.0f, true);
            }
        } else if (sk.category == SkinCategory::SupportTroops) {
            if (sk.name.find("Priest") != std::string::npos) ModelDrawer::drawPriest(animTime, 0.0f, false);
            else if (sk.name.find("Medic") != std::string::npos) ModelDrawer::drawBattleMedic(animTime, 0.0f, false);
            else if (sk.name.find("Runesmith") != std::string::npos) ModelDrawer::drawShieldSmith(animTime, 0.0f, false);
            else if (sk.name.find("Drummer") != std::string::npos) ModelDrawer::drawWarDrummer(animTime, 0.0f, false);
            else if (sk.name.find("Aegis") != std::string::npos) ModelDrawer::drawAegisKnight(animTime, 0.0f, false, 1.0f);
            else if (sk.name.find("Alchemist") != std::string::npos) ModelDrawer::drawAlchemist(animTime, 0.0f, false);
            else if (sk.name.find("Herald") != std::string::npos) ModelDrawer::drawBannerman(animTime, 0.0f, false);
            else if (sk.name.find("Chaplain") != std::string::npos) ModelDrawer::drawChaplain(animTime, 0.0f, false);
            else if (sk.name.find("Quartermaster") != std::string::npos) ModelDrawer::drawSupplyQuartermaster(animTime, 0.0f, false);
            else ModelDrawer::drawSupportThrower(animTime, 0.0f, false);
        }
    }

    static void getAvatarFraming(const TomeEntry& entry, float& fitH, float& focusY) {
        if (IsGeneralUnitType(entry.type)) {
            AvatarLoader::getGeneralPortraitFraming(entry.type, 0.0f, focusY, fitH);
            fitH *= 0.92f;
            return;
        }
        float fullH = 19.5f, centerY = 9.0f;
        getModelFraming(entry, fullH, centerY);
        switch (entry.type) {
            case UnitType::MountedKnight:
            case UnitType::ZombieMounted:
            case UnitType::UndeadSpectralRider:
            case UnitType::UndeadPhantomLancer:
            case UnitType::UndeadHeadlessHorseman:
            case UnitType::UndeadEliteCavalier:
            case UnitType::ThunderCavalry:
            case UnitType::RoyalDragoon:
            case UnitType::VampireNightmare:
            case UnitType::SkyRider:
            case UnitType::AegisPegasus:
            case UnitType::GryphonBomber:
            case UnitType::Ballista:
            case UnitType::SiegeMortar:
            case UnitType::HeavyCatapult:
            case UnitType::Cannonball:
            case UnitType::ExplosiveBarrel:
            case UnitType::UndeadPlagueRat:
            case UnitType::UndeadCryptHound:
            case UnitType::UndeadEliteHellhound:
            case UnitType::UndeadStoneGargoyle:
            case UnitType::UndeadBoneDragonet:
            case UnitType::UndeadEliteGargoyle:
            case UnitType::VampireBatStalker:
                fitH = fullH * 0.64f;
                focusY = centerY * 1.05f;
                break;
            case UnitType::OverlordBoss:
            case UnitType::VampireLordBoss:
            case UnitType::VladNeneBoss:
            case UnitType::ZombieTank:
            case UnitType::MiniBossGraveTitan:
            case UnitType::MiniBossAbyssalButcher:
            case UnitType::MiniBossDreadRevenant:
            case UnitType::MiniBossBlightBehemoth:
            case UnitType::MiniBossNetherColossus:
            case UnitType::UndeadAbominationHulk:
            case UnitType::UndeadRottingJuggernaut:
            case UnitType::UndeadIroncladColossus:
            case UnitType::UndeadDreadBastion:
            case UnitType::UndeadAbyssalBulwark:
                fitH = 13.8f;
                focusY = 16.5f;
                break;
            case UnitType::ZombieQueen:
            case UnitType::HeroEmpressXuanYu:
            case UnitType::HeroSirGalahad:
            case UnitType::HeroLadyZephyr:
            case UnitType::HeroCaptainLyra:
            case UnitType::HeroGrimIronbeard:
            case UnitType::HeroLordDave:
            case UnitType::HeroChronoTraveler:
            case UnitType::HeroYume:
                fitH = 10.6f;
                focusY = 13.2f;
                break;
            default:
                if (entry.sourceKind >= 3 && entry.skinItemId > 0) {
                    fitH = fullH * 0.78f;
                    focusY = centerY * 1.05f;
                } else {
                    fitH = 9.5f;
                    focusY = 12.2f;
                }
                break;
        }
    }

    static void drawEntryModel3D(const TomeEntry& entry, float animTime, bool isShowcase = false, float idleWaitSec = 180.0f) {
        bool drawnCustom = false;
        if (entry.sourceKind >= 3 && entry.skinItemId > 0) {
            for (const auto& sk : g_skins.skins) {
                if (sk.id == entry.skinItemId) {
                    drawSkinShowcase(sk, animTime);
                    drawnCustom = true;
                    break;
                }
            }
        }
        if (drawnCustom) return;

        switch (entry.type) {
            case UnitType::Knight:              ModelDrawer::drawKnight(animTime, 0.0f, false, 1.0f); break;
            case UnitType::AscendedKnight:      ModelDrawer::drawAscendedKnight(animTime, 0.0f, false, 1.0f); break;
            case UnitType::HeavyKnight:         ModelDrawer::drawHeavyKnight(animTime, 0.0f, false, 1.0f); break;
            case UnitType::ColossusCyclops:     glScalef(0.22f, 0.22f, 0.22f); ModelDrawer::drawCyclops(animTime, 0.0f, false); break;
            case UnitType::Miner:               ModelDrawer::drawMiner(animTime, 0.0f, 35, 80, false); break;
            case UnitType::GoldCaravan:         ModelDrawer::drawGoldCaravan(animTime, 0.0f, 130, 180, true); break;
            case UnitType::ArcaneAirship:       ModelDrawer::drawArcaneBalloon(animTime, 0.0f, 140, 220, false, true); break;
            case UnitType::TreasuryMint:        ModelDrawer::drawTreasuryMint(animTime, 0.0f, false); break;
            case UnitType::ExplosiveBarrel:     ModelDrawer::drawBarrel(animTime); break;
            case UnitType::Cannonball:          drawArtilleryCannonShowcase(animTime); break;
            case UnitType::IceMage:             ModelDrawer::drawFrostMage(animTime, 0.0f, false); break;
            case UnitType::Assassin:            ModelDrawer::drawAssassin(0.0f, animTime, false, 1.0f); break;
            case UnitType::MountedKnight:       ModelDrawer::drawMountedKnight(animTime, 0.0f, false, 1.0f); break;
            case UnitType::Paladin:             ModelDrawer::drawPaladin(animTime, 0.0f, false, 1.0f); break;
            case UnitType::Pyromancer:          ModelDrawer::drawPyromancer(animTime, 0.0f, false); break;
            case UnitType::StandardBearer:      ModelDrawer::drawStandardBearer(animTime, 0.0f, false); break;
            case UnitType::SkyRider:            ModelDrawer::drawSkyRider(animTime, 0.0f, true); break;
            case UnitType::Priest:              ModelDrawer::drawPriest(animTime, 0.0f, false); break;
            case UnitType::BattleMedic:         ModelDrawer::drawBattleMedic(animTime, 0.0f, false); break;
            case UnitType::ShieldSmith:         ModelDrawer::drawShieldSmith(animTime, 0.0f, false); break;
            case UnitType::WarDrummer:          ModelDrawer::drawWarDrummer(animTime, 0.0f, false); break;
            case UnitType::AegisKnight:         ModelDrawer::drawAegisKnight(animTime, 0.0f, false, 1.0f); break;
            case UnitType::Alchemist:           ModelDrawer::drawAlchemist(animTime, 0.0f, false); break;
            case UnitType::Bannerman:           ModelDrawer::drawBannerman(animTime, 0.0f, false); break;
            case UnitType::Chaplain:            ModelDrawer::drawChaplain(animTime, 0.0f, false); break;
            case UnitType::SupplyQuartermaster: ModelDrawer::drawSupplyQuartermaster(animTime, 0.0f, false); break;
            case UnitType::SupportThrower:      ModelDrawer::drawSupportThrower(animTime, 0.0f, false); break;
            case UnitType::Crossbowman:
            case UnitType::Halberdier:
            case UnitType::TempestMage:
            case UnitType::Shieldbreaker:
            case UnitType::SunCleric:
            case UnitType::Ballista:
            case UnitType::SentinelWarden:
            case UnitType::Valkyrie:            ModelDrawer::drawSpecialistDefender(entry.type, animTime, 0.0f, true); break;
            case UnitType::HeroEmpressXuanYu:
            case UnitType::HeroSirGalahad:
            case UnitType::HeroLadyZephyr:
            case UnitType::HeroCaptainLyra:
            case UnitType::HeroGrimIronbeard:
            case UnitType::HeroLordDave:
            case UnitType::HeroChronoTraveler:
            case UnitType::HeroYume: ModelDrawer::drawHeroGeneral(entry.type, animTime, 0.0f, false, isShowcase, idleWaitSec); break;
            case UnitType::ZombieStandard:
            case UnitType::ZombieHorn:          ModelDrawer::drawZombie(animTime, 0.0f, true); break;
            case UnitType::ZombieArcher:        ModelDrawer::drawArcherZombie(animTime, 0.0f, true); break;
            case UnitType::ZombieMounted:       ModelDrawer::drawMountedZombieKnight(true, animTime, 0.0f, true); break;
            case UnitType::ZombieWarlock:       ModelDrawer::drawWizardZombie(animTime, 0.0f, true); break;
            case UnitType::Necromancer:         ModelDrawer::drawNecromancer(animTime, 0.0f, true); break;
            case UnitType::ZombieQueen:         ModelDrawer::drawZombieQueen(animTime, 0.0f); break;
            case UnitType::ZombieTank:          ModelDrawer::drawZombieTank(animTime, 0.0f, true); break;
            case UnitType::ZombieSprint:        ModelDrawer::drawZombieSprint(animTime, 0.0f, true); break;
            case UnitType::ZombieSniper:        ModelDrawer::drawZombieSniper(animTime, 0.0f, true); break;
            case UnitType::OverlordBoss:        ModelDrawer::drawOverlordBoss(animTime, 0.0f, 1, entry.variantBossMode == 1); break;
            case UnitType::MiniBossGraveTitan:     ModelDrawer::drawMiniBossGraveTitan(animTime, 0.0f, false, false); break;
            case UnitType::MiniBossAbyssalButcher: ModelDrawer::drawMiniBossAbyssalButcher(animTime, 0.0f, false, false); break;
            case UnitType::MiniBossDreadRevenant:  ModelDrawer::drawMiniBossDreadRevenant(animTime, 0.0f, false, false); break;
            case UnitType::MiniBossBlightBehemoth: ModelDrawer::drawMiniBossBlightBehemoth(animTime, 0.0f, false, false); break;
            case UnitType::MiniBossNetherColossus: ModelDrawer::drawMiniBossNetherColossus(animTime, 0.0f, false, false); break;
            case UnitType::VampireThrall:       ModelDrawer::drawVampireThrall(animTime, 0.0f, true); break;
            case UnitType::VampireBatStalker:   ModelDrawer::drawVampireBatStalker(animTime, 0.0f, true); break;
            case UnitType::VampireCrossbow:     ModelDrawer::drawVampireCrossbow(animTime, 0.0f, true); break;
            case UnitType::VampireNightmare:    ModelDrawer::drawVampireNightmare(animTime, 0.0f, true); break;
            case UnitType::VampireBloodMage:    ModelDrawer::drawVampireBloodMage(animTime, 0.0f, true); break;
            case UnitType::VampireLordBoss:     ModelDrawer::drawVampireLordBoss(animTime, 0.0f, 3, false); break;
            case UnitType::VladNeneBoss:        ModelDrawer::drawVampireLordBoss(animTime, 0.0f, 6, false); break;
            default:
                if (IsOffBannerGeneral(entry.type)) {
                    ModelDrawer::drawHeroGeneral(entry.type, animTime, 0.0f, false, isShowcase, idleWaitSec);
                } else if (GetUltimateTroopSpec(entry.type)) {
                    ModelDrawer::drawUltimateChampion(entry.type, animTime, 0.0f, false, 1.0f);
                } else if (GetExtraTroopSpec(entry.type)) {
                    ModelDrawer::drawSpecialistDefender(entry.type, animTime, 0.0f, true);
                } else if (GetExtraUndeadSpec(entry.type)) {
                    ModelDrawer::drawExtraUndeadVariant(entry.type, animTime, 0.0f, true);
                } else if (GetExtraVampireSpec(entry.type)) {
                    ModelDrawer::drawExtraVampireVariant(entry.type, animTime, 0.0f, true);
                }
                break;
        }
    }

    void render3DAvatarInBox(int screenW, int screenH, const TomeEntry& entry, float animTime,
                             bool isUnlocked, int boxX, int boxY, int boxW, int boxH, float yawDeg) {
        if (boxW < 8 || boxH < 8) return;
        int vpY = screenH - (boxY + boxH);
        glEnable(GL_SCISSOR_TEST);
        glScissor(boxX, vpY, boxW, boxH);
        glViewport(boxX, vpY, boxW, boxH);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();

        float aspect = (float)boxW / (float)boxH;
        float zNear = 0.5f, zFar = 220.0f;
        float fH = std::tan(30.0f / 360.0f * 3.14159f) * zNear;
        float fW = fH * aspect;
        glFrustum(-fW, fW, -fH, fH, zNear, zFar);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);
        glDisable(GL_LIGHT4);
        glShadeModel(GL_SMOOTH);

        if (isUnlocked) {
            glEnable(GL_COLOR_MATERIAL);
            glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        } else {
            glDisable(GL_COLOR_MATERIAL);
            float darkAmb[] = { 0.06f, 0.06f, 0.08f, 1.0f };
            float darkDif[] = { 0.12f, 0.12f, 0.15f, 1.0f };
            float zeroSpec[] = { 0.0f, 0.0f, 0.0f, 1.0f };
            glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, darkAmb);
            glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, darkDif);
            glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zeroSpec);
        }

        float fitH = 9.5f, focusY = 12.2f;
        getAvatarFraming(entry, fitH, focusY);
        float camDist = fitH * 2.10f;
        gluLookAtCustom(0.0f, focusY + fitH * 0.12f, camDist, 0.0f, focusY, 0.0f, 0, 1, 0);

        glEnable(GL_LIGHT0);
        float lightAmbient[]  = { 0.34f, 0.32f, 0.30f, 1.0f };
        float lightDiffuse[]  = { 0.85f, 0.82f, 0.78f, 1.0f };
        float lightSpecular[] = { 0.30f, 0.28f, 0.24f, 1.0f };
        float lightPos[]      = { 14.0f, 28.0f, 24.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        glEnable(GL_LIGHT1);
        float rimAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float rimDiffuse[] = { 0.28f, 0.30f, 0.38f, 1.0f };
        float rimPos[]     = { -14.0f, 18.0f, -18.0f, 1.0f };
        glLightfv(GL_LIGHT1, GL_AMBIENT, rimAmbient);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, rimDiffuse);
        glLightfv(GL_LIGHT1, GL_POSITION, rimPos);

        glPushMatrix();
        glRotatef(yawDeg, 0, 1, 0);
        drawEntryModel3D(entry, animTime);
        Renderer3D::clearEmissive();
        Renderer3D::resetMaterial();
        glPopMatrix();

        glEnable(GL_COLOR_MATERIAL);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, screenW, screenH);
    }

    // Reusable 3D Portrait Avatar renderer for Battle Deck Unit Cards
    void renderUnitTypeAvatar(int screenW, int screenH, UnitType t,
                              int boxX, int boxY, int boxW, int boxH, float yawDeg = 28.0f) {
        if (IsGeneralUnitType(t) && std::abs(yawDeg - 28.0f) < 0.1f) {
            yawDeg = -84.0f;
        }
        for (const auto* list : { &soldiers, &generals, &shopItems }) {
            for (const auto& e : *list) {
                if (e.type == t && e.sourceKind <= 2) {
                    render3DAvatarInBox(screenW, screenH, e, 0.0f, true, boxX, boxY, boxW, boxH, yawDeg);
                    return;
                }
            }
        }
        TomeEntry fallback{};
        fallback.type = t;
        fallback.sourceKind = 0;
        render3DAvatarInBox(screenW, screenH, fallback, 0.0f, true, boxX, boxY, boxW, boxH, yawDeg);
    }

    void render3DModelInBox(int screenW, int screenH, const TomeEntry& entry, float animTime,
                            bool isUnlocked, bool isNightSide, int boxX, int boxY, int boxW, int boxH) {
        int drawH = std::max(60, boxH - 22);
        int vpX = boxX + 2;
        int vpY = screenH - (boxY + drawH);
        int vpW = std::max(60, boxW - 4);
        int vpH = drawH;

        glEnable(GL_SCISSOR_TEST);
        glScissor(vpX, vpY, vpW, vpH);
        glViewport(vpX, vpY, vpW, vpH);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();

        float aspect = (float)vpW / (float)(vpH > 0 ? vpH : 1);
        float zNear = 0.5f, zFar = 260.0f;
        float fH = std::tan(32.0f / 360.0f * 3.14159f) * zNear;
        float fW = fH * aspect;
        glFrustum(-fW, fW, -fH, fH, zNear, zFar);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);
        glDisable(GL_LIGHT4);
        glShadeModel(GL_SMOOTH);

        float fitH = 19.5f, centerY = 9.0f;
        getModelFraming(entry, fitH, centerY);
        float camDist = (fitH * ((entry.sourceKind == 2 || IsGeneralUnitType(entry.type)) ? 1.88f : 2.15f)) / std::max(0.45f, modelZoom);
        gluLookAtCustom(0.0f, centerY + fitH * 0.08f, camDist, 0.0f, centerY, 0.0f, 0, 1, 0);

        glEnable(GL_LIGHT0);
        float lightAmbient[]  = { 0.32f, 0.30f, 0.28f, 1.0f };
        float lightDiffuse[]  = { 0.80f, 0.78f, 0.74f, 1.0f };
        float lightSpecular[] = { 0.34f, 0.32f, 0.28f, 1.0f };
        float lightPos[]      = { 16.0f, 34.0f, 28.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        glEnable(GL_LIGHT1);
        float rimAmbient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float rimDiffuse[] = { 0.24f, 0.24f, 0.32f, 1.0f };
        float rimPos[]     = { -18.0f, 22.0f, -24.0f, 1.0f };
        glLightfv(GL_LIGHT1, GL_AMBIENT, rimAmbient);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, rimDiffuse);
        glLightfv(GL_LIGHT1, GL_POSITION, rimPos);

        // Tactical Backyard Grass Sod Patch (or Moonlit Graveyard Turf Patch)
        bool isGenPreview = (!isUnlocked && entry.sourceKind == 2);
        bool renderFullColor3D = (isUnlocked || isGenPreview);
        Renderer3D::resetMaterial();
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glPushMatrix();
        glTranslatef(0.0f, -0.70f, 0.0f);
        Renderer3D::drawBox(14.5f, 0.95f, 11.5f, renderFullColor3D ? Color4(0.36f, 0.23f, 0.12f) : Color4(0.16f, 0.14f, 0.14f));
        Color4 grassA = renderFullColor3D ? (isNightSide ? Color4(0.16f, 0.30f, 0.20f) : Color4(0.22f, 0.62f, 0.18f)) : Color4(0.12f, 0.16f, 0.12f);
        Color4 grassB = renderFullColor3D ? (isNightSide ? Color4(0.22f, 0.36f, 0.25f) : Color4(0.30f, 0.72f, 0.24f)) : Color4(0.15f, 0.19f, 0.15f);
        for (int gx = -1; gx <= 1; gx += 2) {
            for (int gz = -1; gz <= 1; gz += 2) {
                glPushMatrix();
                glTranslatef(gx * 3.55f, 0.52f, gz * 2.80f);
                Renderer3D::drawBox(7.05f, 0.24f, 5.55f, ((gx + gz) == 0) ? grassA : grassB);
                glPopMatrix();
            }
        }
        glPopMatrix();

        if (!renderFullColor3D) {
            glDisable(GL_COLOR_MATERIAL);
            float darkAmb[] = { 0.05f, 0.05f, 0.07f, 1.0f };
            float darkDif[] = { 0.09f, 0.10f, 0.13f, 1.0f };
            float zeroSpec[] = { 0.0f, 0.0f, 0.0f, 1.0f };
            glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, darkAmb);
            glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, darkDif);
            glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, zeroSpec);
        }

        // Manual player rotation only (drag or reset); never spin continuously on its own.

        glPushMatrix();
        glTranslatef(0.0f, centerY, 0.0f);
        glRotatef(modelRotationX, 1, 0, 0);
        glTranslatef(0.0f, -centerY, 0.0f);
        glRotatef(modelRotationY, 0, 1, 0);
        float showClock = (codexWaitTimer >= 180.0f && codexGachaAct >= 0 && codexGachaAct < 4)
            ? (180.0f + ModelDrawer::kChronoActStarts[codexGachaAct] + codexGachaTimer)
            : codexWaitTimer;
        drawEntryModel3D(entry, animTime, true, showClock);
        glPopMatrix();

        glEnable(GL_COLOR_MATERIAL);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, screenW, screenH);

        if (isGenPreview) {
            Renderer3D::setup2DProjection(screenW, screenH);
            std::string bannerTxt = "UNOWNED GENERAL PREVIEW  |  " + entry.unlockRequirement;
            float bw = std::min((float)boxW - 16.0f, UIRenderer::getStringWidth(bannerTxt, 8.8f) + 20.0f);
            UIRenderer::drawRect((float)boxX + 8.0f, (float)boxY + 8.0f, bw, 20.0f,
                                 Color4(0.14f, 0.08f, 0.07f, 0.88f), true, Color4(0.96f, 0.62f, 0.30f, 0.95f));
            UIRenderer::drawString(bannerTxt, (float)boxX + 16.0f, (float)boxY + 12.5f, 8.8f, Color4(1.0f, 0.90f, 0.62f));
        } else if (!isUnlocked) {
            Renderer3D::setup2DProjection(screenW, screenH);
            float cx = (float)boxX + (float)boxW * 0.5f;
            float cy = (float)boxY + (float)drawH * 0.5f;
            UIRenderer::drawRect(cx - 138.0f, cy - 38.0f, 276.0f, 76.0f, Color4(0.14f, 0.09f, 0.06f, 0.90f), true, Color4(0.92f, 0.36f, 0.30f, 0.96f));
            drawPadlockIcon(cx, cy - 10.0f, 22.0f, Color4(0.98f, 0.48f, 0.38f));
            UIRenderer::drawString("LOCKED SPECIMEN", cx - 56.0f, cy + 7.0f, 12.0f, Color4(1.0f, 0.52f, 0.42f));
            UIRenderer::drawString(entry.unlockRequirement, cx - 124.0f, cy + 23.0f, 9.8f, Color4(1.0f, 0.88f, 0.42f));
        }
    }

private:
    static void gluLookAtCustom(float eyex, float eyey, float eyez,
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
