#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "Renderer3D.hpp"
#include "SkinManager.hpp"
#include "Models.hpp"
#include "UpgradeManager.hpp"
#include "Audio.hpp"
#include "AvatarLoader.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>

namespace MedievalTD {

class SkinShopView {
    friend class UpgradeMenuView;
public:
    enum class MenuAction {
        None,
        BackToMainMenu
    };

    SkinCategory selectedCategory = SkinCategory::Weapon;
    WeaponGroup selectedWeaponGroup = WeaponGroup::Sword;
    int cosmeticSubFilter = -1; // -1 = ALL 200 SKINS MERGED, 0..5 = WeaponGroup, 6 = Armor, 7 = CastleWall
    int skinOwnedFilter = 0;    // 0 = ALL, 1 = OWNED, 2 = UNOWNED
    bool skinRaritySort = false;
    bool showMilestoneTab = false;
    bool showShopTroopsTab = false;
    bool showGachaTab = false;
    bool showEquipTab = false;
    int selectedSkinIndex = 0;
    int scrollOffset = 0;
    float previewRotation = -86.0f;
    bool isDraggingPreview = false;
    int dragLastX = 0;
    float animClock = 0.0f;

    // Hourly Skin Gacha Modal State (x1 / x10)
    bool skinGachaModalOpen = false;
    float skinGachaAnimTimer = 0.0f;
    std::vector<UpgradeManager::SkinGachaDrop> skinGachaDrops;
    std::vector<uint8_t> skinGachaRevealed;
    std::vector<float> skinGachaFlipAnim;
    int skinGachaInspectIdx = -1;

    // Gacha Opening Modal State (x1 / x10 / x50 across 5 Chest Levels)
    bool gachaModalOpen = false;
    int gachaChestTier = 0;
    int gachaChestStartIdx = 0; // For small screens (<1150px): 0..2
    float gachaAnimTimer = 0.0f;
    std::vector<GearItem> gachaRolledCards;
    std::vector<uint8_t> gachaCardRevealed;
    std::vector<float> gachaCardFlipAnim;
    std::vector<uint8_t> gachaCardPityFlags;
    std::vector<uint8_t> gachaCardAutoDiscarded;
    std::string gachaAutoFilterSummary;
    bool gachaFilterModalOpen = false;
    int gachaInspectIdx = -1;

    struct GachaLayout {
        int visibleCount;
        int startChestIdx;
        float cardW;
        float cardH;
        float gap;
        float startX;
        float panelTopY;
    };

    GachaLayout getGachaLayout(int screenW, int screenH, float leftMargin = 28.0f, int totalChests = CHEST_TIER_COUNT) const {
        GachaLayout L{};
        L.panelTopY = 180.0f;
        L.cardH = std::max(330.0f, (float)screenH - L.panelTopY - 16.0f);
        float rightMargin = 28.0f;
        float usableW = std::max(420.0f, (float)screenW - leftMargin - rightMargin);
        int maxVis = (usableW >= 920.0f) ? 5 : 3;
        int nTot = std::clamp(totalChests, 1, CHEST_TIER_COUNT);
        L.visibleCount = std::min(nTot, maxVis);
        int maxStart = std::max(0, nTot - L.visibleCount);
        L.startChestIdx = std::clamp(gachaChestStartIdx, 0, maxStart);
        if (usableW >= 920.0f) {
            L.gap = (usableW >= 1220.0f) ? 14.0f : 8.0f;
            float arrowPad = (nTot > L.visibleCount) ? 68.0f : 0.0f;
            int denom = std::max(3, L.visibleCount);
            L.cardW = std::min(340.0f, (usableW - arrowPad - (float)(denom - 1) * L.gap) / (float)denom);
            float totW = (float)L.visibleCount * L.cardW + (float)(L.visibleCount - 1) * L.gap;
            L.startX = leftMargin + std::max(0.0f, (usableW - totW) * 0.5f);
        } else {
            L.gap = 10.0f;
            L.cardW = std::min(330.0f, (usableW - 64.0f - (float)(std::max(1, L.visibleCount) - 1) * L.gap) / (float)std::max(1, L.visibleCount));
            float totW = (float)L.visibleCount * L.cardW + (float)(L.visibleCount - 1) * L.gap;
            L.startX = leftMargin + (usableW - totW) * 0.5f;
        }
        return L;
    }

    // Soldier / General / Backpack / Recruit Separated Screen State
    bool standaloneGearMode = false;
    int armoryFocusMode = 0; // 0 = Soldiers Only, 1 = Generals Only, 2 = Backpack Only, 3 = Recruit Banner
    int gearViewSubTab = 0;  // 0 = Gear Ring & Equip, 1 = Skills, 2 = Hero Build (Lv 1-300), 3 = Backpack & Forge (+), 5 = Duplicate Talents (T1-T6)
    float sanctumStageZoom = 1.0f; // Mouse-wheel zoom on Attributes 3D General showcase (0.60x..2.40x)
    int selectedTalentNodeIdx = 0;
    int recruitBannerTab = 0; // 0 = Character Banner (Dual 5*), 1 = Weapon Banner, 2 = General Tickets
    std::vector<UpgradeManager::RecruitRollResult> lastRecruitResults;
    bool recruitResultModalOpen = false;
    float recruitAnimTimer = 0.0f;
    int recruitAnimMaxRarity = 3;
    std::vector<float> recruitCardRevealAnim;
    int recruitPreviewOffIdx = -1; // -1 = Dual Featured Showcase, 0..16 = Inspect Off-Banner 5* on Stage
    int heroStripOffset = 0;       // Left roster sidebar row scroll offset across owned Generals in Sanctum
    int heroRosterFilter = 0;      // 0 = ALL (owned), 1 = BRK!
    std::string recruitToast;
    float recruitToastAt = -99.0f;
    bool showFullStatsModal = false;
    int equipUnitScroll = 0;
    int equipBagScroll = 0;
    int equipSelectedUnitIdx = 0;
    int heroBuildSelectedIdx = 0;
    uint64_t heroStagedBooks[5] = {}; // Staged EXP Books for direct feeding (0:White..4:Gold)
    int equipSlotFilter = -1; // -1 = ALL, 0..5 = Helm..Boots
    uint32_t equipInspectedGearUid = 0;
    int vaultRightMode = 0;   // 0 = Gear Vault (50,000), 1 = Gacha Items & Resources (108)
    int vaultLeftForgeTab = 0;// 0 = Enhance (+0..+20), 1 = Tier Forge (Ascend Rarity)
    int vaultRarityFilter = 0;// 0 = ALL, 1 = COM-REF, 2 = RAR-EPC, 3 = LGD-MYT, 4 = ANC-CLS
    int vaultSortMode = 0;    // 0 = RARITY, 1 = POWER, 2 = ENHANCE
    int craftMatPage = 0;     // 0..4 (24 items per page -> 108 total resources)
    int selectedCraftMatId = 0;
    int hoverX = 0;
    int hoverY = 0;
    std::string skillStatusToast;
    float skillStatusAt = -99.0f;
    bool skillStatusOk = true;
    std::string trainingLogMsg;
    uint32_t coreInspectedUid = 0;
    int coreBagScroll = 0;
    mutable std::unordered_map<int, GLuint> soldierAvatarCache;
    mutable int soldierAvatarsBakedThisFrame = 0;
    mutable uint64_t cachedEquipSoldiersSig[2] = { 0, 0 };
    mutable std::vector<std::pair<UnitType, std::string>> cachedEquipSoldiersVec[2];

    static void beginScissor(float x, float y, float w, float h, int screenH) {
        if (w <= 1.0f || h <= 1.0f) return;
        int sy = std::max(0, (int)std::floor((float)screenH - (y + h)));
        glEnable(GL_SCISSOR_TEST);
        glScissor(std::max(0, (int)std::floor(x)), sy, std::max(1, (int)std::ceil(w)), std::max(1, (int)std::ceil(h)));
    }

    static void endScissor() {
        glDisable(GL_SCISSOR_TEST);
    }

    struct TrainingCampLayout {
        float topY, pad, colH;
        float col1X, col1W, unitTopBtnX, unitTopBtnY, unitTopBtnW, unitTopBtnH;
        float col2X, col2W;
        float hdrX, hdrY, hdrW, hdrH;
        float portX, portY, portW, portH;
        float statX, statY, statW, statH;
        float mentorX, mentorY, mentorW, mentorH;
        float mentorSlotX[9], mentorSlotY, mentorSlotW, mentorSlotH, mentorGap;
        float genPickX[UpgradeManager::MENTOR_GENERAL_COUNT], genPickY, genPickW, genPickH, genPickGap;
        float clrMentX, clrMentY, clrMentW, clrMentH;
        float actX, actY, actW, actH;
        float drillX[5], drillY, drillW, drillH, drillGap;
        float startBtnX, startBtnY, startBtnW, startBtnH;
        float quickEqX, quickEqY, quickEqW, quickEqH;
        float ctrlX[3], ctrlY, ctrlW, ctrlH, ctrlGap;
        float logY;
    };

    static TrainingCampLayout computeTrainingCampLayout(int screenW, int screenH) {
        TrainingCampLayout T{};
        T.topY = 114.0f;
        T.pad  = 24.0f;
        T.colH = std::max(380.0f, (float)screenH - T.topY - 14.0f);
        float availW = (float)screenW - 2.0f * T.pad - 12.0f;
        T.col1X = T.pad;
        T.col1W = std::clamp(availW * 0.22f, 205.0f, 270.0f);
        T.unitTopBtnW = 36.0f; T.unitTopBtnH = 20.0f;
        T.unitTopBtnX = T.col1X + T.col1W - T.unitTopBtnW - 8.0f;
        T.unitTopBtnY = T.topY + 8.0f;

        T.col2X = T.col1X + T.col1W + 10.0f;
        T.col2W = (float)screenW - T.pad - T.col2X;
        T.hdrX = T.col2X + 10.0f;
        T.hdrY = T.topY + 8.0f;
        T.hdrW = T.col2W - 20.0f;
        T.hdrH = 50.0f;

        float midY = T.hdrY + T.hdrH + 6.0f;
        float midH = std::clamp(T.colH * 0.29f, 136.0f, 178.0f);
        T.portW = std::clamp(T.hdrW * 0.26f, 165.0f, 235.0f);
        T.portX = T.hdrX;
        T.portY = midY;
        T.portH = midH;

        T.statX = T.portX + T.portW + 10.0f;
        T.statY = midY;
        T.statW = std::max(240.0f, T.hdrW - T.portW - 10.0f);
        T.statH = midH;

        T.mentorX = T.hdrX;
        T.mentorY = midY + midH + 6.0f;
        T.mentorW = T.hdrW;
        T.mentorH = std::clamp(T.colH * 0.175f, 88.0f, 108.0f);
        T.clrMentW = 68.0f; T.clrMentH = 18.0f;
        T.clrMentX = T.mentorX + T.mentorW - T.clrMentW - 8.0f;
        T.clrMentY = T.mentorY + 4.0f;

        T.mentorGap = 5.0f;
        T.mentorSlotY = T.mentorY + 24.0f;
        T.mentorSlotH = std::clamp(T.mentorH * 0.34f, 28.0f, 36.0f);
        T.mentorSlotW = (T.mentorW - 16.0f - 8.0f * T.mentorGap) / 9.0f;
        for (int i = 0; i < 9; i++) {
            T.mentorSlotX[i] = T.mentorX + 8.0f + (float)i * (T.mentorSlotW + T.mentorGap);
        }

        T.genPickGap = 5.0f;
        T.genPickY = T.mentorSlotY + T.mentorSlotH + 5.0f;
        T.genPickH = std::max(24.0f, T.mentorY + T.mentorH - T.genPickY - 5.0f);
        T.genPickW = (T.mentorW - 16.0f - (float)(UpgradeManager::MENTOR_GENERAL_COUNT - 1) * T.genPickGap) / (float)UpgradeManager::MENTOR_GENERAL_COUNT;
        for (int i = 0; i < UpgradeManager::MENTOR_GENERAL_COUNT; i++) {
            T.genPickX[i] = T.mentorX + 8.0f + (float)i * (T.genPickW + T.genPickGap);
        }

        T.actX = T.hdrX;
        T.actY = T.mentorY + T.mentorH + 6.0f;
        T.actW = T.hdrW;
        T.logY = T.topY + T.colH - 26.0f;
        T.actH = std::max(114.0f, T.logY - T.actY - 6.0f);

        T.drillGap = 8.0f;
        T.drillY = T.actY;
        T.drillH = std::clamp(T.actH * 0.56f, 66.0f, 106.0f);
        T.drillW = (T.actW - 4.0f * T.drillGap) / 5.0f;
        for (int i = 0; i < 5; i++) {
            T.drillX[i] = T.actX + (float)i * (T.drillW + T.drillGap);
        }

        T.startBtnW = std::min(340.0f, T.actW * 0.46f);
        T.startBtnH = 42.0f;
        T.startBtnX = T.actX + T.actW - T.startBtnW - 12.0f;
        T.startBtnY = T.actY + T.actH - T.startBtnH - 8.0f;

        T.quickEqW = 190.0f;
        T.quickEqH = 32.0f;
        T.quickEqX = T.actX + 12.0f;
        T.quickEqY = T.actY + T.actH - T.quickEqH - 12.0f;

        T.ctrlGap = 10.0f;
        T.ctrlY = T.drillY + T.drillH + 8.0f;
        T.ctrlH = std::clamp(T.logY - T.ctrlY - 6.0f, 34.0f, 52.0f);
        T.ctrlW = (T.actW - 2.0f * T.ctrlGap) / 3.0f;
        for (int i = 0; i < 3; i++) {
            T.ctrlX[i] = T.actX + (float)i * (T.ctrlW + T.ctrlGap);
        }
        return T;
    }

    struct CoreEquipLayout {
        float topY, pad, colH;
        float col1X, col1W, unitTopBtnX, unitTopBtnY, unitTopBtnW, unitTopBtnH;
        float col2X, col2W;
        float unallX, unallW, autoX, autoY, autoW, autoH;
        float portX, portY, portW, portH;
        float statX, statY, statW, statH;
        float col3X, col3W;
        float inspX, inspY, inspW, inspH, eqBtnX, eqBtnY, eqBtnW, eqBtnH, sellBtnX, sellBtnY, sellBtnW, sellBtnH;
        float bagHdrY, page1BtnX, page1BtnY, page1BtnW, page1BtnH, bagTopY, bCardH, bGap;
    };

    static CoreEquipLayout computeCoreEquipLayout(int screenW, int screenH) {
        CoreEquipLayout C{};
        C.topY = 114.0f;
        C.pad  = 24.0f;
        C.colH = std::max(380.0f, (float)screenH - C.topY - 14.0f);
        float availW = (float)screenW - 2.0f * C.pad - 20.0f;
        C.col1X = C.pad;
        C.col1W = std::clamp(availW * 0.21f, 205.0f, 270.0f);
        C.unitTopBtnW = 36.0f; C.unitTopBtnH = 20.0f;
        C.unitTopBtnX = C.col1X + C.col1W - C.unitTopBtnW - 8.0f;
        C.unitTopBtnY = C.topY + 8.0f;

        C.col2X = C.col1X + C.col1W + 10.0f;
        C.col2W = availW * 0.37f;
        C.autoW = 104.0f; C.autoH = 24.0f;
        C.autoX = C.col2X + C.col2W - C.autoW - 8.0f;
        C.autoY = C.topY + 8.0f;
        C.unallW = 92.0f;
        C.unallX = C.autoX - C.unallW - 6.0f;

        C.portX = C.col2X + 12.0f;
        C.portY = C.topY + 42.0f;
        C.portW = C.col2W - 24.0f;
        C.portH = std::clamp(C.colH * 0.44f, 165.0f, 235.0f);

        C.statX = C.col2X + 12.0f;
        C.statY = C.portY + C.portH + 10.0f;
        C.statW = C.col2W - 24.0f;
        C.statH = std::max(140.0f, C.topY + C.colH - C.statY - 10.0f);

        C.col3X = C.col2X + C.col2W + 10.0f;
        C.col3W = (float)screenW - C.pad - C.col3X;
        C.inspX = C.col3X + 8.0f;
        C.inspY = C.topY + 8.0f;
        C.inspW = C.col3W - 16.0f;
        C.inspH = std::clamp(C.colH * 0.30f, 140.0f, 175.0f);
        C.eqBtnW = 112.0f; C.eqBtnH = 24.0f;
        C.eqBtnX = C.inspX + C.inspW - C.eqBtnW - 8.0f;
        C.eqBtnY = C.inspY + C.inspH - C.eqBtnH - 8.0f;
        C.sellBtnW = 86.0f; C.sellBtnH = 24.0f;
        C.sellBtnX = C.eqBtnX - C.sellBtnW - 6.0f;
        C.sellBtnY = C.eqBtnY;

        C.bagHdrY = C.inspY + C.inspH + 8.0f;
        C.page1BtnW = 78.0f; C.page1BtnH = 20.0f;
        C.page1BtnX = C.col3X + C.col3W - C.page1BtnW - 10.0f;
        C.page1BtnY = C.bagHdrY;
        C.bagTopY = C.bagHdrY + 28.0f;
        C.bCardH = 68.0f;
        C.bGap   = 6.0f;
        return C;
    }

    struct EquipLayout {
        float topY, pad, colH;
        float col1X, col1W, unitTopBtnX, unitTopBtnY, unitTopBtnW, unitTopBtnH;
        float col2X, col2W;
        float unallX, unallW, autoX, autoY, autoW, autoH;
        float portX, portY, portW, portH;
        float slotX[6], slotY[6], slotW, slotH, uneqW, uneqH;
        float roleX, roleY, roleW, roleH;
        float statX, statY, statW, statH;
        float moreStatsX, moreStatsY, moreStatsW, moreStatsH;
        float skBoxX, skBoxY, skBoxW, skBoxH;
        float skCardX, skCardW, skCardH, skCardY[3];
        float skillBtnX[3], skillBtnY[3], skillBtnW[3], skillBtnH[3];
        float col3X, col3W;
        float inspX, inspY, inspW, inspH, inspActBtnX, inspActBtnY, inspActBtnW, inspActBtnH;
        float inspSalvX, inspSalvY, inspSalvW, inspSalvH;
        float bagHdrY, page1BtnX, page1BtnY, page1BtnW, page1BtnH;
        float chipY, chipW, bagTopY, bCardH, bGap;
    };

    static EquipLayout computeEquipLayout(int screenW, int screenH) {
        EquipLayout L{};
        L.topY = 114.0f;
        L.pad  = 24.0f;
        L.colH = std::max(380.0f, (float)screenH - L.topY - 14.0f);
        float availW = (float)screenW - 2.0f * L.pad - 20.0f;
        L.col1X = L.pad;
        L.col1W = std::clamp(availW * 0.21f, 205.0f, 270.0f);
        L.unitTopBtnW = 36.0f; L.unitTopBtnH = 20.0f;
        L.unitTopBtnX = L.col1X + L.col1W - L.unitTopBtnW - 8.0f;
        L.unitTopBtnY = L.topY + 8.0f;

        L.col2X = L.col1X + L.col1W + 10.0f;
        L.col2W = availW * 0.43f;
        L.autoW = 104.0f; L.autoH = 24.0f;
        L.autoX = L.col2X + L.col2W - L.autoW - 8.0f;
        L.autoY = L.topY + 8.0f;
        L.unallW = 100.0f;
        L.unallX = L.autoX - L.unallW - 6.0f;

        // Tactical Character Ring Geometry + Tactical Role Box (Bottom Left) + Basic Stats (Bottom Right)
        float hubTopY = L.topY + 42.0f;
        float bottomH = std::clamp(L.colH * 0.26f, 118.0f, 146.0f);
        float bottomY = L.topY + L.colH - bottomH - 8.0f;
        float innerW = L.col2W - 20.0f;
        L.roleW = std::clamp(innerW * 0.34f, 150.0f, 210.0f);
        L.roleH = bottomH;
        L.roleX = L.col2X + 10.0f;
        L.roleY = bottomY;

        L.statX = L.roleX + L.roleW + 8.0f;
        L.statY = bottomY;
        L.statW = std::max(160.0f, innerW - L.roleW - 8.0f);
        L.statH = bottomH;
        L.moreStatsW = 132.0f; L.moreStatsH = 22.0f;
        L.moreStatsX = L.statX + L.statW - L.moreStatsW - 8.0f;
        L.moreStatsY = L.statY + 6.0f;

        L.skBoxX = L.col2X + 12.0f;
        L.skBoxY = L.topY + 46.0f;
        L.skBoxW = L.col2W - 24.0f;
        L.skBoxH = std::max(210.0f, L.roleY - L.skBoxY - 10.0f);
        float cTop = L.skBoxY + 38.0f;
        float cBot = L.skBoxY + L.skBoxH - 36.0f; // Leave bottom 36px for Trace Milestones + Toast
        float cGap = 6.0f;
        L.skCardX = L.skBoxX + 10.0f;
        L.skCardW = L.skBoxW - 20.0f;
        L.skCardH = std::max(46.0f, (cBot - cTop - 2.0f * cGap) / 3.0f);
        for (int k = 0; k < 3; k++) {
            L.skCardY[k] = cTop + (float)k * (L.skCardH + cGap);
            L.skillBtnW[k] = std::min(168.0f, L.skCardW * 0.34f);
            L.skillBtnH[k] = std::min(32.0f, L.skCardH - 14.0f);
            L.skillBtnX[k] = L.skCardX + L.skCardW - L.skillBtnW[k] - 10.0f;
            L.skillBtnY[k] = L.skCardY[k] + (L.skCardH - L.skillBtnH[k]) * 0.5f;
        }

        float ringAreaH = std::max(210.0f, L.statY - hubTopY - 8.0f);
        float maxSqW = std::floor(L.col2W * 0.235f);
        float maxSqH = std::floor((ringAreaH - 18.0f) / 3.0f);
        float sqSlot = std::clamp(std::min(maxSqW, maxSqH), 66.0f, 94.0f);
        L.slotW = sqSlot;
        L.slotH = sqSlot; // Square equipped armor slots around central 3D model!
        float sidePad = 10.0f;
        float ringSpanH = 3.0f * L.slotH + 16.0f;
        float ringStartY = hubTopY + (ringAreaH - ringSpanH) * 0.5f;
        for (int i = 0; i < 3; i++) {
            L.slotX[i]     = L.col2X + sidePad;
            L.slotY[i]     = ringStartY + (float)i * (L.slotH + 8.0f);
            L.slotX[3 + i] = L.col2X + L.col2W - sidePad - L.slotW;
            L.slotY[3 + i] = L.slotY[i];
        }
        L.uneqW = 18.0f; L.uneqH = 18.0f;

        // Central 3D Soldier Model Showcase inside Ring
        float portLeft  = L.slotX[0] + L.slotW + 14.0f;
        float portRight = L.slotX[3] - 14.0f;
        L.portW = std::max(100.0f, portRight - portLeft);
        L.portH = std::clamp(ringAreaH - 12.0f, 170.0f, 275.0f);
        L.portX = portLeft;
        L.portY = hubTopY + (ringAreaH - L.portH) * 0.5f;

        // Right Column: Selected 3D Gear Piece Inspector + Free Gear Bag
        L.col3X = L.col2X + L.col2W + 10.0f;
        L.col3W = (float)screenW - L.pad - L.col3X;

        L.inspX = L.col3X + 8.0f;
        L.inspY = L.topY + 8.0f;
        L.inspW = L.col3W - 16.0f;
        L.inspH = std::clamp(L.colH * 0.31f, 146.0f, 178.0f);
        L.inspActBtnW = 92.0f; L.inspActBtnH = 24.0f;
        L.inspActBtnX = L.inspX + L.inspW - L.inspActBtnW - 8.0f;
        L.inspActBtnY = L.inspY + L.inspH - L.inspActBtnH - 8.0f;
        L.inspSalvW = 78.0f; L.inspSalvH = 24.0f;
        L.inspSalvX = L.inspActBtnX - L.inspSalvW - 6.0f;
        L.inspSalvY = L.inspActBtnY;

        L.bagHdrY = L.inspY + L.inspH + 8.0f;
        L.page1BtnW = 78.0f; L.page1BtnH = 20.0f;
        L.page1BtnX = L.col3X + L.col3W - L.page1BtnW - 10.0f;
        L.page1BtnY = L.bagHdrY;

        L.chipY = L.bagHdrY + 24.0f;
        L.chipW = (L.col3W - 20.0f - 6.0f * 4.0f) / 7.0f;
        L.bagTopY = L.chipY + 26.0f;
        L.bCardH = 72.0f;
        L.bGap   = 6.0f;
        return L;
    }

    struct AvatarGridMetrics {
        int cols = 2, visRows = 4, totalRows = 1;
        float sq = 80.0f, gap = 6.0f, startX = 0.0f, startY = 0.0f;
    };

    static AvatarGridMetrics computeAvatarGrid(float colX, float colW, float topY, float colH, int cols, int totalItems) {
        AvatarGridMetrics g{};
        g.cols = std::max(1, cols);
        g.gap = (g.cols >= 3) ? 6.0f : 8.0f;
        float pad = 8.0f;
        float usableW = colW - pad * 2.0f - (float)(g.cols - 1) * g.gap;
        float maxSqFromH = std::max(54.0f, std::floor((colH - 42.0f - g.gap * 3.0f) / 4.0f));
        g.sq = std::max(46.0f, std::floor(usableW / (float)g.cols));
        if (totalItems <= 8 && g.cols == 2) g.sq = std::min(g.sq, maxSqFromH);
        g.startX = colX + (colW - (g.sq * (float)g.cols + g.gap * (float)(g.cols - 1))) * 0.5f;
        g.startY = topY + 34.0f;
        g.totalRows = std::max(1, (totalItems + g.cols - 1) / g.cols);
        float availH = std::max(g.sq, colH - 40.0f);
        g.visRows = std::max(1, (int)((availH + g.gap) / (g.sq + g.gap)));
        return g;
    }

    static std::string shortRosterName(const std::string& fullName, int maxChars) {
        if ((int)fullName.size() <= maxChars) return fullName;
        return fullName.substr(0, std::max(3, maxChars - 1)) + ".";
    }

    struct SquareGridMetrics {
        int cols = 3, visRows = 3, totalRows = 1;
        float sq = 110.0f, gap = 8.0f, startX = 0.0f, startY = 0.0f;
    };

    static SquareGridMetrics computeSquareGearGrid(float areaX, float areaY, float areaW, float areaH,
                                                   int targetCols, float minSq, float maxSq, int totalItems) {
        SquareGridMetrics g{};
        g.gap = 8.0f;
        g.cols = std::max(1, targetCols);
        float usableW = std::max(minSq, areaW - 16.0f - (float)(g.cols - 1) * g.gap);
        g.sq = std::clamp(std::floor(usableW / (float)g.cols), minSq, maxSq);
        if (g.cols * g.sq + (g.cols - 1) * g.gap > areaW - 12.0f && g.cols > 1) {
            g.cols = std::max(1, (int)((areaW - 12.0f + g.gap) / (minSq + g.gap)));
            usableW = std::max(minSq, areaW - 16.0f - (float)(g.cols - 1) * g.gap);
            g.sq = std::clamp(std::floor(usableW / (float)g.cols), minSq, maxSq);
        }
        g.startX = areaX + (areaW - (g.cols * g.sq + (g.cols - 1) * g.gap)) * 0.5f;
        g.startY = areaY;
        g.visRows = std::max(1, (int)((areaH + g.gap) / (g.sq + g.gap)));
        g.totalRows = std::max(1, (totalItems + g.cols - 1) / g.cols);
        return g;
    }

    struct HeroBuildLayout {
        float topY, pad, colH;
        float col1X, col1W, col2X, col2W, col3X, col3W;
        float portX, portY, portW, portH;
        float resBarY, resBarH;
        float msY, msH;
        float bookBoxX, bookBoxY, bookBoxW, bookBoxH;
        float bookAutoX, bookAutoY, bookAutoW, bookAutoH;
        float bookClrX, bookClrY, bookClrW, bookClrH;
        float bookCardY, bookCardW, bookCardH;
        float bookCardX[5];
        float bookStepY, bookStepW, bookStepH;
        float bookMinusX[5], bookPlusX[5];
        float lvBtn1X, lvBtn1Y, lvBtn1W, lvBtnH;
        float lvBtn10X, lvBtn10W;
        float brkBtnX, brkBtnW;
        float feedTopY, fCardH, fGap;
    };

    static HeroBuildLayout computeHeroBuildLayout(int screenW, int screenH) {
        HeroBuildLayout H{};
        H.topY = 114.0f;
        H.pad  = 24.0f;
        H.colH = std::max(440.0f, (float)screenH - H.topY - 14.0f);
        float availW = (float)screenW - 2.0f * H.pad - 20.0f;
        H.col1X = H.pad;
        H.col1W = std::clamp(availW * 0.21f, 210.0f, 265.0f);
        H.col2X = H.col1X + H.col1W + 10.0f;
        H.col2W = std::max(360.0f, availW * 0.45f);
        H.col3X = H.col2X + H.col2W + 10.0f;
        H.col3W = std::max(240.0f, (float)screenW - H.pad - H.col3X);

        H.resBarY = H.topY + 40.0f;
        H.resBarH = 26.0f;
        H.portX = H.col2X + 12.0f;
        H.portY = H.resBarY + H.resBarH + 8.0f;
        H.portW = std::clamp(H.col2W * 0.34f, 126.0f, 185.0f);
        H.portH = std::clamp(H.colH * 0.34f, 176.0f, 206.0f);

        H.lvBtnH  = 34.0f;
        float actY = H.topY + H.colH - H.lvBtnH - 12.0f;
        float actInner = H.col2W - 24.0f;
        H.lvBtn1X  = H.col2X + 12.0f;
        H.lvBtn1W  = (actInner - 16.0f) * 0.36f;
        H.lvBtn1Y  = actY;
        H.lvBtn10X = H.lvBtn1X + H.lvBtn1W + 8.0f;
        H.lvBtn10W = (actInner - 16.0f) * 0.28f;
        H.brkBtnX  = H.lvBtn10X + H.lvBtn10W + 8.0f;
        H.brkBtnW  = (actInner - 16.0f) * 0.36f;

        H.msY = H.portY + H.portH + 8.0f;
        H.msH = 48.0f;

        H.bookBoxX = H.col2X + 12.0f;
        H.bookBoxW = H.col2W - 24.0f;
        H.bookBoxY = H.msY + H.msH + 8.0f;
        H.bookBoxH = std::max(146.0f, (H.lvBtn1Y - 18.0f) - H.bookBoxY);

        H.bookClrW = 62.0f; H.bookClrH = 21.0f;
        H.bookClrX = H.bookBoxX + H.bookBoxW - H.bookClrW - 8.0f;
        H.bookClrY = H.bookBoxY + 6.0f;

        H.bookAutoW = 86.0f; H.bookAutoH = 21.0f;
        H.bookAutoX = H.bookClrX - H.bookAutoW - 6.0f;
        H.bookAutoY = H.bookClrY;

        float bInnerW = H.bookBoxW - 16.0f;
        float bGap = 7.0f;
        H.bookCardW = (bInnerW - 4.0f * bGap) / 5.0f;
        H.bookCardY = H.bookBoxY + 52.0f;
        H.bookCardH = std::clamp(H.bookBoxH - 80.0f, 68.0f, 124.0f);
        H.bookStepH = 19.0f;
        H.bookStepY = H.bookCardY + H.bookCardH - H.bookStepH - 3.0f;
        H.bookStepW = std::clamp(H.bookCardW * 0.27f, 17.0f, 24.0f);
        for (int k = 0; k < 5; k++) {
            H.bookCardX[k]  = H.bookBoxX + 8.0f + (float)k * (H.bookCardW + bGap);
            H.bookMinusX[k] = H.bookCardX[k] + 3.0f;
            H.bookPlusX[k]  = H.bookCardX[k] + H.bookCardW - H.bookStepW - 3.0f;
        }

        H.feedTopY = H.topY + 56.0f;
        H.fCardH = 66.0f;
        H.fGap   = 6.0f;
        return H;
    }

    struct GeneralsSanctumLayout {
        float backX, backY, backW, backH;
        float coinX, coinY, coinW, coinH;
        float topTabX[4], topTabY, topTabW, topTabH;
        float detBtnX, detBtnY, detBtnW, detBtnH;
        // Left Vertical General Navigation Sidebar
        float rosterX, rosterY, rosterW, rosterH;
        float rosterHdrY;
        float fltX[3], fltY, fltW, fltH;
        float listX, listY, listW, listH;
        float sbX, cardH, cardGap, cardSq, gridStartX;
        int gridCols, visRows, visCards;
        float rosterNavY, rosterNavH, rosterPrevX, rosterNextX, rosterNavBtnW;
        // Center 3D Stage & Orbital Gear Slots
        float stageX, stageY, stageW, stageH;
        float rotLX, rotRX, rotY, rotW, rotH;
        float slotX[6], slotY[6], slotW, slotH, uneqW, uneqH;
        float panelX, panelY, panelW, panelH, innerX, innerW, hdrH, bodyY, bodyH;
        // Attributes (Ascension & EXP Books) mode inside right glass drawer
        float attrY, attrH, expY, expH;
        float bookBoxX, bookBoxY, bookBoxW, bookBoxH;
        float bookAutoX, bookAutoY, bookAutoW, bookAutoH;
        float bookClrX, bookClrY, bookClrW, bookClrH;
        float bookCardX[5], bookCardY, bookCardW, bookCardH;
        float bookMinusX[5], bookPlusX[5], bookStepY, bookStepW, bookStepH;
        float actY, actH, lvBtn1X, lvBtn1W, lvBtn10X, lvBtn10W, brkBtnX, brkBtnW;
        // Equipment mode inside right glass drawer
        float eqTopY, unallX, unallW, autoX, autoW, eqBtnH;
        float inspX, inspY, inspW, inspH, inspActBtnX, inspActBtnY, inspActBtnW, inspActBtnH;
        float inspSalvX, inspSalvY, inspSalvW, inspSalvH;
        float bagHdrY, page1BtnX, page1BtnY, page1BtnW, page1BtnH, chipY, chipW, bagTopY;
        // Skills Trace Tree mode inside right glass drawer
        float skCardX, skCardW, skCardH, skCardY[3];
        float skillBtnX[3], skillBtnY[3], skillBtnW[3], skillBtnH[3];
        float traceY, traceH;
        // Duplicate Talents Constellation (T1-T6) mode inside right glass drawer
        float talMapX, talMapY, talMapW, talMapH;
        float talNodeX[6], talNodeY[6], talNodeW, talNodeH;
        float talDetailY, talDetailH;
        float talActBtnX, talActBtnY, talActBtnW, talActBtnH;
        float talRecruitBtnX, talRecruitBtnY, talRecruitBtnW, talRecruitBtnH;
    };

    static GeneralsSanctumLayout computeGeneralsSanctumLayout(int screenW, int screenH) {
        GeneralsSanctumLayout G{};
        float sw = std::max(1024.0f, (float)screenW);
        float sh = std::max(640.0f, (float)screenH);

        // Top Translucent Header Bar: < BACK | 4 Horizontal Mode Tabs + DETAILS | Coins & Stones
        G.backX = 14.0f; G.backY = 12.0f; G.backW = 104.0f; G.backH = 36.0f;
        G.coinW = 240.0f; G.coinH = 42.0f; G.coinX = sw - G.coinW - 14.0f; G.coinY = 9.0f;
        G.topTabY = 11.0f; G.topTabH = 38.0f;
        G.detBtnW = 78.0f; G.detBtnH = 38.0f; G.detBtnY = 11.0f;
        float topLeft = G.backX + G.backW + 12.0f;
        float topRight = G.coinX - 12.0f;
        float availTopW = std::max(340.0f, topRight - topLeft - G.detBtnW - 10.0f);
        float tabGap = 6.0f;
        G.topTabW = std::clamp((availTopW - 3.0f * tabGap) / 4.0f, 82.0f, 130.0f);
        float topGroupW = 4.0f * G.topTabW + 3.0f * tabGap + 10.0f + G.detBtnW;
        float topStartX = topLeft + std::max(0.0f, (topRight - topLeft - topGroupW) * 0.5f);
        for (int i = 0; i < 4; i++) {
            G.topTabX[i] = topStartX + (float)i * (G.topTabW + tabGap);
        }
        G.detBtnX = G.topTabX[3] + G.topTabW + 10.0f;

        // Left Vertical General Navigation Sidebar (Strict Square Avatars, Owned Only)
        G.rosterX = 14.0f;
        G.rosterY = 70.0f;
        G.rosterW = std::clamp(sw * 0.185f, 198.0f, 236.0f);
        G.rosterH = std::max(460.0f, sh - G.rosterY - 14.0f);
        G.rosterHdrY = G.rosterY + 6.0f;
        G.fltY = G.rosterY + 30.0f;
        G.fltH = 22.0f;
        G.fltW = (G.rosterW - 16.0f - 4.0f) / 2.0f;
        G.fltX[0] = G.rosterX + 8.0f;
        G.fltX[1] = G.fltX[0] + G.fltW + 4.0f;
        G.fltX[2] = G.fltX[1];
        G.rosterNavH = 26.0f;
        G.rosterNavY = G.rosterY + G.rosterH - G.rosterNavH - 8.0f;
        G.rosterNavBtnW = 64.0f;
        G.rosterPrevX = G.rosterX + 8.0f;
        G.rosterNextX = G.rosterX + G.rosterW - G.rosterNavBtnW - 8.0f;

        G.listX = G.rosterX + 8.0f;
        G.listY = G.fltY + G.fltH + 8.0f;
        G.listW = G.rosterW - 24.0f;
        G.sbX   = G.rosterX + G.rosterW - 12.0f;
        G.listH = std::max(180.0f, G.rosterNavY - G.listY - 8.0f);
        G.gridCols = 2;
        G.cardGap = 6.0f;
        G.cardSq = std::max(54.0f, std::floor((G.listW - G.cardGap * (float)(G.gridCols - 1)) / (float)G.gridCols));
        G.gridStartX = G.listX + (G.listW - (G.cardSq * (float)G.gridCols + G.cardGap * (float)(G.gridCols - 1))) * 0.5f;
        G.visRows = std::max(2, (int)((G.listH + G.cardGap) / (G.cardSq + G.cardGap)));
        G.visCards = G.visRows * G.gridCols;
        G.cardH = G.cardSq;

        // Right Floating Frosted-Glass Details Drawer
        G.panelW = std::clamp(sw * 0.385f, 418.0f, 524.0f);
        G.panelX = sw - G.panelW - 14.0f;
        G.panelY = 70.0f;
        G.panelH = std::max(460.0f, sh - G.panelY - 14.0f);
        G.innerX = G.panelX + 12.0f;
        G.innerW = G.panelW - 24.0f;
        G.hdrH   = 66.0f;
        G.bodyY  = G.panelY + G.hdrH + 10.0f;
        G.bodyH  = std::max(360.0f, G.panelY + G.panelH - G.bodyY - 10.0f);

        // Center Full-Height 3D Character Stage
        G.stageX = G.rosterX + G.rosterW + 12.0f;
        G.stageY = 68.0f;
        G.stageW = std::max(260.0f, G.panelX - G.stageX - 12.0f);
        G.stageH = std::max(460.0f, sh - G.stageY - 14.0f);
        G.rotW = 34.0f; G.rotH = 26.0f;
        G.rotY = G.stageY + G.stageH - G.rotH - 10.0f;
        float stageCX = G.stageX + G.stageW * 0.5f;
        G.rotLX = stageCX - 92.0f;
        G.rotRX = stageCX + 58.0f;

        // 6 Floating Orbital Gear Nodes arranged in two vertical arcs around 3D General
        float orbSpanH = std::max(240.0f, G.rotY - (G.stageY + 26.0f) - 10.0f);
        G.slotW = std::clamp(std::min(G.stageW * 0.17f, (orbSpanH - 20.0f) / 3.0f), 64.0f, 88.0f);
        G.slotH = G.slotW;
        G.uneqW = 18.0f; G.uneqH = 18.0f;
        float arcGapY = 12.0f;
        float arcTotH = 3.0f * G.slotH + 2.0f * arcGapY;
        float arcStartY = G.stageY + 22.0f + (orbSpanH - arcTotH) * 0.5f;
        for (int i = 0; i < 3; i++) {
            float pullIn = (i == 1) ? 0.0f : 12.0f;
            G.slotX[i]     = G.stageX + 12.0f + pullIn;
            G.slotY[i]     = arcStartY + (float)i * (G.slotH + arcGapY);
            G.slotX[3 + i] = G.stageX + G.stageW - G.slotW - 12.0f - pullIn;
            G.slotY[3 + i] = G.slotY[i];
        }

        // Sub-layout 1: Attributes, Ascension & 5 EXP Books (inside Right Glass Drawer)
        G.attrY = G.bodyY;
        G.attrH = 120.0f;
        G.expY  = G.attrY + G.attrH + 6.0f;
        G.expH  = 86.0f;

        G.actH = 34.0f;
        G.actY = G.panelY + G.panelH - G.actH - 12.0f;
        G.lvBtn1X  = G.innerX;
        G.lvBtn1W  = (G.innerW - 14.0f) * 0.36f;
        G.lvBtn10X = G.lvBtn1X + G.lvBtn1W + 7.0f;
        G.lvBtn10W = (G.innerW - 14.0f) * 0.28f;
        G.brkBtnX  = G.lvBtn10X + G.lvBtn10W + 7.0f;
        G.brkBtnW  = (G.innerW - 14.0f) * 0.36f;

        G.bookBoxX = G.innerX;
        G.bookBoxW = G.innerW;
        G.bookBoxY = G.expY + G.expH + 6.0f;
        G.bookBoxH = std::max(140.0f, G.actY - 14.0f - G.bookBoxY);
        G.bookClrW = 58.0f; G.bookClrH = 20.0f;
        G.bookClrX = G.bookBoxX + G.bookBoxW - G.bookClrW - 8.0f;
        G.bookClrY = G.bookBoxY + 6.0f;
        G.bookAutoW = 82.0f; G.bookAutoH = 20.0f;
        G.bookAutoX = G.bookClrX - G.bookAutoW - 6.0f;
        G.bookAutoY = G.bookClrY;

        float bInner = G.bookBoxW - 16.0f;
        float bGap = 6.0f;
        G.bookCardW = (bInner - 4.0f * bGap) / 5.0f;
        G.bookCardY = G.bookBoxY + 46.0f;
        G.bookCardH = std::clamp(G.bookBoxH - 70.0f, 64.0f, 118.0f);
        G.bookStepH = 18.0f;
        G.bookStepY = G.bookCardY + G.bookCardH - G.bookStepH - 3.0f;
        G.bookStepW = std::clamp(G.bookCardW * 0.27f, 16.0f, 22.0f);
        for (int k = 0; k < 5; k++) {
            G.bookCardX[k]  = G.bookBoxX + 8.0f + (float)k * (G.bookCardW + bGap);
            G.bookMinusX[k] = G.bookCardX[k] + 3.0f;
            G.bookPlusX[k]  = G.bookCardX[k] + G.bookCardW - G.bookStepW - 3.0f;
        }

        // Sub-layout 2: Equipment Inspector & Bag Grid (inside Right Glass Drawer)
        G.eqTopY = G.bodyY;
        G.eqBtnH = 24.0f;
        G.autoW  = 104.0f;
        G.autoX  = G.innerX + G.innerW - G.autoW;
        G.unallW = 98.0f;
        G.unallX = G.autoX - G.unallW - 6.0f;

        G.inspX = G.innerX;
        G.inspY = G.eqTopY + 30.0f;
        G.inspW = G.innerW;
        G.inspH = 148.0f;
        G.inspActBtnW = 92.0f; G.inspActBtnH = 24.0f;
        G.inspActBtnX = G.inspX + G.inspW - G.inspActBtnW - 8.0f;
        G.inspActBtnY = G.inspY + G.inspH - G.inspActBtnH - 8.0f;
        G.inspSalvW   = 78.0f; G.inspSalvH = 24.0f;
        G.inspSalvX   = G.inspActBtnX - G.inspSalvW - 6.0f;
        G.inspSalvY   = G.inspActBtnY;

        G.bagHdrY   = G.inspY + G.inspH + 8.0f;
        G.page1BtnW = 72.0f; G.page1BtnH = 20.0f;
        G.page1BtnX = G.innerX + G.innerW - G.page1BtnW;
        G.page1BtnY = G.bagHdrY;
        G.chipY     = G.bagHdrY + 24.0f;
        G.chipW     = (G.innerW - 6.0f * 4.0f) / 7.0f;
        G.bagTopY   = G.chipY + 26.0f;

        // Sub-layout 3: Connected 3-Skill Trace Tree & 4 Milestone Nodes
        G.traceH  = 60.0f;
        G.traceY  = G.panelY + G.panelH - G.traceH - 12.0f;
        float skTop = G.bodyY;
        float skBot = G.traceY - 10.0f;
        float skGap = 10.0f;
        G.skCardX = G.innerX;
        G.skCardW = G.innerW;
        G.skCardH = std::max(72.0f, (skBot - skTop - 2.0f * skGap) / 3.0f);
        for (int k = 0; k < 3; k++) {
            G.skCardY[k]   = skTop + (float)k * (G.skCardH + skGap);
            G.skillBtnW[k] = std::min(144.0f, G.skCardW * 0.32f);
            G.skillBtnH[k] = std::min(38.0f, G.skCardH - 18.0f);
            G.skillBtnX[k] = G.skCardX + G.skCardW - G.skillBtnW[k] - 10.0f;
            G.skillBtnY[k] = G.skCardY[k] + (G.skCardH - G.skillBtnH[k]) * 0.5f;
        }

        // Sub-layout 4: Duplicate Talents Constellation Web T1..T6
        G.talActBtnH = 34.0f;
        G.talActBtnY = G.panelY + G.panelH - G.talActBtnH - 12.0f;
        G.talMapX = G.innerX;
        G.talMapY = G.bodyY + 24.0f;
        G.talMapW = G.innerW;
        G.talMapH = std::clamp((G.talActBtnY - G.talMapY) * 0.56f, 168.0f, 232.0f);
        G.talNodeW = std::clamp(G.talMapW * 0.25f, 94.0f, 122.0f);
        G.talNodeH = 48.0f;
        // Serpentine ascending Star Constellation arc (T1 -> T2 -> T3 -> T4 -> T5 -> T6)
        static const float kConstellNX[6] = { 0.16f, 0.50f, 0.84f, 0.80f, 0.44f, 0.18f };
        static const float kConstellNY[6] = { 0.79f, 0.83f, 0.68f, 0.26f, 0.20f, 0.34f };
        for (int ti = 0; ti < 6; ti++) {
            float cx = G.talMapX + 8.0f + kConstellNX[ti] * (G.talMapW - 16.0f);
            float cy = G.talMapY + 6.0f + kConstellNY[ti] * (G.talMapH - 12.0f);
            G.talNodeX[ti] = std::clamp(cx - G.talNodeW * 0.5f, G.talMapX + 6.0f, G.talMapX + G.talMapW - G.talNodeW - 6.0f);
            G.talNodeY[ti] = std::clamp(cy - G.talNodeH * 0.5f, G.talMapY + 6.0f, G.talMapY + G.talMapH - G.talNodeH - 6.0f);
        }
        G.talDetailY = G.talMapY + G.talMapH + 8.0f;
        G.talDetailH = std::max(122.0f, G.talActBtnY - G.talDetailY - 10.0f);
        G.talActBtnW = (G.innerW - 10.0f) * 0.58f;
        G.talActBtnX = G.innerX;
        G.talRecruitBtnW = (G.innerW - 10.0f) * 0.42f;
        G.talRecruitBtnH = G.talActBtnH;
        G.talRecruitBtnX = G.talActBtnX + G.talActBtnW + 10.0f;
        G.talRecruitBtnY = G.talActBtnY;
        return G;
    }

    struct RecruitLayout {
        float backX, backY, backW, backH;
        float tabX[3], tabY, tabW, tabH;
        float coinX, coinY, coinW, coinH;
        float stageX, stageY, stageW, stageH;
        float focX[8], focY, focSz, focGap;
        float dualBanX[4], dualBanY, dualBanW, dualBanH;
        float offChipX[17], offChipY[17], offChipW, offChipH;
        float panelX, panelY, panelW, panelH;
        float infoX, infoY, infoW, infoH;
        float progX, progY, progW, progH;
        float rollY, rollH, roll1X, roll1W, roll10X, roll10W;
    };

    static RecruitLayout computeRecruitLayout(int screenW, int screenH) {
        RecruitLayout R{};
        float sw = std::max(1024.0f, (float)screenW);
        float sh = std::max(640.0f, (float)screenH);

        R.backX = 18.0f; R.backY = 16.0f; R.backW = 116.0f; R.backH = 36.0f;
        R.coinW = 300.0f; R.coinH = 44.0f; R.coinX = sw - R.coinW - 18.0f; R.coinY = 12.0f;
        float midL = R.backX + R.backW + 14.0f;
        float midR = R.coinX - 14.0f;
        float tabGap = 8.0f;
        R.tabW = std::clamp((midR - midL - 2.0f * tabGap) / 3.0f, 128.0f, 198.0f);
        R.tabH = 36.0f; R.tabY = 16.0f;
        float tabsTot = 3.0f * R.tabW + 2.0f * tabGap;
        float tabsX0 = midL + std::max(0.0f, (midR - midL - tabsTot) * 0.5f);
        R.tabX[0] = tabsX0;
        R.tabX[1] = tabsX0 + R.tabW + tabGap;
        R.tabX[2] = tabsX0 + 2.0f * (R.tabW + tabGap);

        R.stageX = 24.0f; R.stageY = 80.0f;
        R.stageW = std::clamp(sw * 0.46f, 440.0f, 640.0f);
        R.focSz = 46.0f; R.focGap = 6.0f;
        R.stageH = std::max(330.0f, sh - R.stageY - R.focSz - 36.0f);
        R.focY = R.stageY + R.stageH + 10.0f;
        float fTotW = 8.0f * R.focSz + 7.0f * R.focGap;
        float fX0 = R.stageX + std::max(0.0f, (R.stageW - fTotW) * 0.5f);
        for (int i = 0; i < 8; i++) R.focX[i] = fX0 + (float)i * (R.focSz + R.focGap);

        float dGap = 6.0f;
        R.dualBanW = (R.stageW - 3.0f * dGap) / 4.0f;
        R.dualBanH = 48.0f;
        R.dualBanY = R.focY;
        for (int b = 0; b < 4; b++) R.dualBanX[b] = R.stageX + (float)b * (R.dualBanW + dGap);

        R.panelX = R.stageX + R.stageW + 18.0f;
        R.panelY = 80.0f;
        R.panelW = sw - R.panelX - 24.0f;
        R.panelH = sh - R.panelY - 20.0f;

        R.infoX = R.panelX + 14.0f; R.infoW = R.panelW - 28.0f;
        R.infoY = R.panelY + 62.0f;
        R.rollH = 48.0f;
        R.rollY = R.panelY + R.panelH - R.rollH - 16.0f;
        R.progX = R.infoX; R.progW = R.infoW; R.progH = 98.0f;
        R.progY = R.rollY - R.progH - 14.0f;
        R.infoH = std::max(140.0f, R.progY - R.infoY - 12.0f);

        // 17 Off-Banner 5* Pool Chips (6 columns x 3 rows inside lower part of info box)
        float ocGapX = 4.0f, ocGapY = 4.0f;
        R.offChipW = (R.infoW - 20.0f - 5.0f * ocGapX) / 6.0f;
        R.offChipH = std::clamp((R.infoH - 122.0f) / 3.0f, 22.0f, 34.0f);
        float ocStartX = R.infoX + 10.0f;
        float ocStartY = R.infoY + 94.0f;
        for (int k = 0; k < 17; k++) {
            int col = k % 6, row = k / 6;
            R.offChipX[k] = ocStartX + (float)col * (R.offChipW + ocGapX);
            R.offChipY[k] = ocStartY + (float)row * (R.offChipH + ocGapY);
        }

        float rGap = 12.0f;
        R.roll1W  = (R.infoW - rGap) * 0.46f;
        R.roll10W = (R.infoW - rGap) * 0.54f;
        R.roll1X  = R.infoX;
        R.roll10X = R.roll1X + R.roll1W + rGap;
        return R;
    }

    struct VaultForgeLayout {
        float topY, pad, colH;
        float resBarH;
        float leftX, leftY, leftW, leftH;
        float leftTabY, leftTabH;
        float forgeBtnX, forgeBtnY, forgeBtnW, forgeBtnH;
        float breakBtnX, breakBtnW;
        float sellBtnX, sellBtnW;
        float tierBtnX, tierBtnY, tierBtnW, tierBtnH;
        float bulkBrkX, bulkBrkY, bulkBrkW, bulkH;
        float bulkSellX, bulkSellW;
        float rightX, rightY, rightW, rightH;
        float chipY, chipW, rarBarY, rarBarH, listTopY, cardH, cardGap;
    };

    static VaultForgeLayout computeVaultForgeLayout(int screenW, int screenH) {
        VaultForgeLayout V{};
        V.topY = 114.0f;
        V.pad  = 24.0f;
        V.resBarH = 34.0f;
        float bodyY = V.topY + V.resBarH + 8.0f;
        V.colH = std::max(360.0f, (float)screenH - bodyY - 14.0f);
        float availW = (float)screenW - 2.0f * V.pad - 12.0f;

        V.leftX = V.pad;
        V.leftY = bodyY;
        V.leftW = std::clamp(availW * 0.42f, 340.0f, 520.0f);
        V.leftH = V.colH;
        V.leftTabY = V.leftY + 8.0f;
        V.leftTabH = 26.0f;

        float btnGap = 8.0f;
        V.forgeBtnH = 36.0f;
        V.forgeBtnY = V.leftY + V.leftH - V.forgeBtnH - 52.0f;
        float bInner = V.leftW - 24.0f;
        V.forgeBtnW = (bInner - 2.0f * btnGap) / 3.0f;
        V.forgeBtnX = V.leftX + 12.0f;
        V.breakBtnW = V.forgeBtnW;
        V.breakBtnX = V.forgeBtnX + V.forgeBtnW + btnGap;
        V.sellBtnW  = V.forgeBtnW;
        V.sellBtnX  = V.breakBtnX + V.breakBtnW + btnGap;

        V.tierBtnW = bInner;
        V.tierBtnH = 38.0f;
        V.tierBtnX = V.leftX + 12.0f;
        V.tierBtnY = V.forgeBtnY - 2.0f;

        V.bulkH     = 28.0f;
        V.bulkBrkY  = V.leftY + V.leftH - V.bulkH - 12.0f;
        V.bulkBrkW  = (bInner - 8.0f) * 0.5f;
        V.bulkBrkX  = V.leftX + 12.0f;
        V.bulkSellW = V.bulkBrkW;
        V.bulkSellX = V.bulkBrkX + V.bulkBrkW + 8.0f;

        V.rightX = V.leftX + V.leftW + 12.0f;
        V.rightY = bodyY;
        V.rightW = (float)screenW - V.pad - V.rightX;
        V.rightH = V.colH;
        V.chipY  = V.rightY + 34.0f;
        V.chipW  = (V.rightW - 20.0f - 6.0f * 4.0f) / 7.0f;
        V.rarBarY = V.chipY + 26.0f;
        V.rarBarH = 22.0f;
        V.listTopY = V.rarBarY + V.rarBarH + 6.0f;
        V.cardH  = 70.0f;
        V.cardGap = 6.0f;
        return V;
    }

    static void getSoldierBaseStats(UnitType t, float& outHp, float& outDmg, float& outArm) {
        if (const ExtraTroopSpec* sp = GetExtraTroopSpec(t)) {
            outHp = sp->maxHp; outDmg = sp->damage; outArm = sp->armor;
            return;
        }
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            outHp = usp->maxHp; outDmg = usp->damage; outArm = usp->armor;
            return;
        }
        switch (t) {
            case UnitType::Knight:          outHp = 500;    outDmg = 45;   outArm = 100; break;
            case UnitType::HeavyKnight:     outHp = 10000;  outDmg = 90;   outArm = 500; break;
            case UnitType::ColossusCyclops: outHp = 85000;  outDmg = 65000.0f;       outArm = 700; break;
            case UnitType::Miner:           outHp = 420;    outDmg = 0;    outArm = 75;  break;
            case UnitType::GoldCaravan:     outHp = 900;    outDmg = 0;    outArm = 200; break;
            case UnitType::ArcaneAirship:   outHp = 750;    outDmg = 0;    outArm = 140; break;
            case UnitType::TreasuryMint:    outHp = 1100;   outDmg = 55;   outArm = 200; break;
            case UnitType::IceMage:         outHp = 320;    outDmg = 40;   outArm = 40;  break;
            case UnitType::Assassin:        outHp = 450;    outDmg = 650;  outArm = 80;  break;
            case UnitType::MountedKnight:   outHp = 850;    outDmg = 55;   outArm = 150; break;
            case UnitType::Paladin:         outHp = 650;    outDmg = 55;   outArm = 180; break;
            case UnitType::Pyromancer:      outHp = 350;    outDmg = 50;   outArm = 45;  break;
            case UnitType::StandardBearer:  outHp = 550;    outDmg = 30;   outArm = 120; break;
            case UnitType::SkyRider:        outHp = 780;    outDmg = 72;   outArm = 140; break;
            case UnitType::Priest:          outHp = 420;    outDmg = 18;   outArm = 60;  break;
            case UnitType::BattleMedic:     outHp = 480;    outDmg = 22;   outArm = 80;  break;
            case UnitType::ShieldSmith:     outHp = 600;    outDmg = 35;   outArm = 160; break;
            case UnitType::WarDrummer:      outHp = 520;    outDmg = 25;   outArm = 100; break;
            case UnitType::AegisKnight:     outHp = 950;    outDmg = 48;   outArm = 280; break;
            case UnitType::Alchemist:       outHp = 460;    outDmg = 42;   outArm = 70;  break;
            case UnitType::Bannerman:       outHp = 560;    outDmg = 32;   outArm = 110; break;
            case UnitType::Chaplain:        outHp = 580;    outDmg = 46;   outArm = 120; break;
            case UnitType::SupplyQuartermaster: outHp = 640; outDmg = 15;  outArm = 110; break;
            case UnitType::SupportThrower:  outHp = 500;    outDmg = 44;   outArm = 80;  break;
            case UnitType::HeroEmpressXuanYu:  outHp = 12500; outDmg = 115; outArm = 0; break;
            case UnitType::HeroSirGalahad:     outHp = 15000; outDmg = 88;  outArm = 0; break;
            case UnitType::HeroLadyZephyr:     outHp = 9200;  outDmg = 126; outArm = 0; break;
            case UnitType::HeroCaptainLyra:    outHp = 9800;  outDmg = 104; outArm = 0; break;
            case UnitType::HeroGrimIronbeard:  outHp = 14500; outDmg = 132; outArm = 0; break;
            case UnitType::HeroLordDave:       outHp = 13800; outDmg = 138; outArm = 0; break;
            case UnitType::HeroChronoTraveler: outHp = 11200; outDmg = 145; outArm = 0; break;
            case UnitType::HeroYume:           outHp = 11800; outDmg = 12;  outArm = 0; break;
            default:
                if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(t)) {
                    outHp = osp->maxHp; outDmg = osp->damage; outArm = osp->armor;
                } else {
                    outHp = 700; outDmg = 60; outArm = 120;
                }
                break;
        }
    }

    static std::vector<const ExtraTroopSpec*> getShopTroopSpecs() {
        std::vector<const ExtraTroopSpec*> out;
        for (const auto& sp : GetExtraTroopSpecs()) {
            if (sp.shopCoinPrice > 0) out.push_back(&sp);
        }
        return out;
    }

    const std::vector<std::pair<UnitType, std::string>>& getEquipableSoldiersRef(const UpgradeManager& upgrades) const {
        int modeIdx = (armoryFocusMode == 1) ? 1 : 0;
        uint64_t sig = upgrades.getUnlockStateSignature();
        if (cachedEquipSoldiersSig[modeIdx] == sig) {
            return cachedEquipSoldiersVec[modeIdx];
        }
        std::vector<std::pair<UnitType, std::string>> out;
        if (modeIdx == 1) {
            for (const auto& gp : getBuildGenerals()) {
                if (!upgrades.isSupportUnlocked(gp.first)) continue;
                out.push_back({ gp.first, std::string(gp.second) });
            }
            cachedEquipSoldiersSig[modeIdx] = sig;
            cachedEquipSoldiersVec[modeIdx] = std::move(out);
            return cachedEquipSoldiersVec[modeIdx];
        }
        out.reserve(240);
        bool seen[UpgradeManager::UNIT_SLOT_CAP] = {};
        auto tryAdd = [&](UnitType t, const char* nm) {
            if (IsWuVillageUnit(t)) return; // Wu Village strictly forbidden external gear/buffs
            if (IsGeneralUnitType(t)) return; // Soldiers Armory strictly separates troops from Generals!
            if (!upgrades.isSupportUnlocked(t)) return;
            if (t == UnitType::ExplosiveBarrel || t == UnitType::Cannonball) return;
            int idx = static_cast<int>(t);
            if (idx < 0 || idx >= UpgradeManager::UNIT_SLOT_CAP || seen[idx]) return;
            seen[idx] = true;
            out.emplace_back(t, nm ? std::string(nm) : std::string());
        };
        tryAdd(UnitType::Knight, "Kingdom Knight");
        tryAdd(UnitType::HeavyKnight, "Heavy Tower Knight");
        tryAdd(UnitType::Crossbowman, "Royal Arbalestier");
        tryAdd(UnitType::IceMage, "Frost Archmage");
        tryAdd(UnitType::Paladin, "Crusader Paladin");
        tryAdd(UnitType::Pyromancer, "Pyromancer Mage");
        tryAdd(UnitType::Assassin, "Shadow Assassin");
        tryAdd(UnitType::MountedKnight, "Royal Cavalry");
        tryAdd(UnitType::StandardBearer, "Royal Bannerman");
        tryAdd(UnitType::SkyRider, "Sky Griffin Rider");
        tryAdd(UnitType::Halberdier, "Imperial Halberdier");
        tryAdd(UnitType::TempestMage, "Tempest Archmage");
        tryAdd(UnitType::Shieldbreaker, "Shieldbreaker");
        tryAdd(UnitType::SunCleric, "Sunfire Cleric");
        tryAdd(UnitType::Ballista, "Repeater Ballista");
        tryAdd(UnitType::SentinelWarden, "Sentinel Warden");
        tryAdd(UnitType::Valkyrie, "Winged Valkyrie");
        tryAdd(UnitType::Priest, "Holy Light Priest");
        tryAdd(UnitType::BattleMedic, "Field Combat Medic");
        tryAdd(UnitType::ShieldSmith, "Runesmith Enchanter");
        tryAdd(UnitType::WarDrummer, "Royal War Drummer");
        tryAdd(UnitType::AegisKnight, "Aegis Guardian");
        tryAdd(UnitType::Alchemist, "Grand Alchemist");
        tryAdd(UnitType::Bannerman, "March Herald");
        tryAdd(UnitType::Chaplain, "Exorcist Chaplain");
        tryAdd(UnitType::SupplyQuartermaster, "Quartermaster Mule");
        tryAdd(UnitType::SupportThrower, "Holy Grenadier");
        tryAdd(UnitType::Miner, "Gold Ore Miner");
        tryAdd(UnitType::GoldCaravan, "Gold Caravan");
        tryAdd(UnitType::TreasuryMint, "Royal Mint Steward");
        tryAdd(UnitType::ArcaneAirship, "Arcane Airship");
        for (const auto& sp : GetExtraTroopSpecs()) {
            tryAdd(sp.type, sp.unitName);
        }
        for (const auto& usp : GetUltimateTroopSpecs()) {
            tryAdd(usp.type, usp.fullTitle);
        }
        cachedEquipSoldiersSig[modeIdx] = sig;
        cachedEquipSoldiersVec[modeIdx] = std::move(out);
        return cachedEquipSoldiersVec[modeIdx];
    }

    std::vector<std::pair<UnitType, std::string>> getEquipableSoldiers(const UpgradeManager& upgrades) const {
        return getEquipableSoldiersRef(upgrades);
    }

    static const std::vector<std::pair<UnitType, const char*>>& getBuildGenerals() {
        static const std::vector<std::pair<UnitType, const char*>> s_gens = []() {
            std::vector<std::pair<UnitType, const char*>> v = {
                { UnitType::HeroEmpressXuanYu,  "Empress Xuan Yu" },
                { UnitType::HeroSirGalahad,     "Sir Galahad" },
                { UnitType::HeroLadyZephyr,     "Lady Zephyr" },
                { UnitType::HeroCaptainLyra,    "Captain Lyra" },
                { UnitType::HeroGrimIronbeard,  "Grim Ironbeard" },
                { UnitType::HeroLordDave,       "Lord Aldric" },
                { UnitType::HeroChronoTraveler, "Nene (Chrono Sovereign)" },
                { UnitType::HeroYume,           "Yume (Nene's Bestie)" }
            };
            for (const auto& osp : GetOffBannerGeneralSpecs()) {
                v.push_back({ osp.type, osp.fullName });
            }
            return v;
        }();
        return s_gens;
    }

    std::vector<int> getFilteredGeneralIndices(const std::vector<std::pair<UnitType, const char*>>& gens, const UpgradeManager& upgrades) const {
        std::vector<int> out;
        out.reserve(gens.size());
        for (int i = 0; i < (int)gens.size(); i++) {
            UnitType gt = gens[i].first;
            if (!upgrades.isSupportUnlocked(gt)) continue;
            if (heroRosterFilter == 1 && !upgrades.needsHeroBreakthrough(gt)) continue;
            out.push_back(i);
        }
        return out;
    }

    static bool matchesVaultRarityBucket(uint8_t rar, int bucket) {
        if (bucket == 1) return rar <= 2;              // T .. N+
        if (bucket == 2) return rar >= 3 && rar <= 7;  // U .. R+
        if (bucket == 3) return rar >= 8 && rar <= 12; // SR .. SSR+
        if (bucket == 4) return rar >= 13;             // UR .. LR+50
        return true;
    }

    static const std::vector<size_t>& getFilteredVaultIndices(const UpgradeManager& upgrades, int slotFilter, int rarityBucket, int sortMode) {
        uint64_t sig = (uint64_t)upgrades.gearInventory.size() * 1315423911ULL
                     ^ (uint64_t)(slotFilter + 17) * 2654435761ULL
                     ^ (uint64_t)(rarityBucket + 31) * 19349663ULL
                     ^ (uint64_t)(sortMode + 53) * 83492791ULL;
        if (!upgrades.gearInventory.empty()) {
            const auto& f = upgrades.gearInventory.front();
            const auto& b = upgrades.gearInventory.back();
            sig ^= ((uint64_t)f.uid << 1) ^ ((uint64_t)f.rarity << 25) ^ ((uint64_t)f.enhanceLevel << 33)
                 ^ ((uint64_t)b.uid << 17) ^ ((uint64_t)b.rarity << 29) ^ ((uint64_t)b.enhanceLevel << 41);
            if (upgrades.gearInventory.size() > 2) {
                const auto& m = upgrades.gearInventory[upgrades.gearInventory.size() / 2];
                sig ^= ((uint64_t)m.uid << 7) ^ ((uint64_t)m.rarity << 21) ^ ((uint64_t)m.enhanceLevel << 37);
            }
        }
        static uint64_t s_cachedVaultSig = 0;
        static int s_cachedVaultSlot = -999;
        static int s_cachedVaultRar = -999;
        static int s_cachedVaultSort = -999;
        static std::vector<size_t> s_cachedVaultOut;
        if (s_cachedVaultSlot == slotFilter && s_cachedVaultRar == rarityBucket && s_cachedVaultSort == sortMode &&
            s_cachedVaultSig == sig && sig != 0) {
            bool valid = true;
            for (size_t idx : s_cachedVaultOut) {
                if (idx >= upgrades.gearInventory.size()) { valid = false; break; }
            }
            if (valid) return s_cachedVaultOut;
        }

        std::vector<size_t> out;
        out.reserve(upgrades.gearInventory.size());
        for (size_t i = 0; i < upgrades.gearInventory.size(); i++) {
            const auto& g = upgrades.gearInventory[i];
            if ((slotFilter < 0 || (int)g.slot == slotFilter) && matchesVaultRarityBucket(g.rarity, rarityBucket)) {
                out.push_back(i);
            }
        }
        std::stable_sort(out.begin(), out.end(), [&](size_t a, size_t b) {
            const auto& ga = upgrades.gearInventory[a];
            const auto& gb = upgrades.gearInventory[b];
            if (sortMode == 1) {
                int pa = GetGearPowerScore(ga), pb = GetGearPowerScore(gb);
                if (pa != pb) return pa > pb;
            } else if (sortMode == 2) {
                if (ga.enhanceLevel != gb.enhanceLevel) return ga.enhanceLevel > gb.enhanceLevel;
            }
            if (ga.rarity != gb.rarity) return ga.rarity > gb.rarity;
            uint8_t la = GetGearLrPlusRank(ga), lb = GetGearLrPlusRank(gb);
            if (la != lb) return la > lb;
            if (ga.enhanceLevel != gb.enhanceLevel) return ga.enhanceLevel > gb.enhanceLevel;
            return GetGearPowerScore(ga) > GetGearPowerScore(gb);
        });
        s_cachedVaultSig = sig;
        s_cachedVaultSlot = slotFilter;
        s_cachedVaultRar = rarityBucket;
        s_cachedVaultSort = sortMode;
        s_cachedVaultOut = std::move(out);
        return s_cachedVaultOut;
    }

    static const std::vector<size_t>& getAllVaultIndices(const UpgradeManager& upgrades, int slotFilter) {
        return getFilteredVaultIndices(upgrades, slotFilter, 0, 0);
    }

    static const std::vector<size_t>& getSortedBagIndices(const UpgradeManager& upgrades, int slotFilter) {
        // Build equipped UID lookup set ONCE (O(UNIT_SLOT_CAP * 6)) + hash-cache result across identical steady frames
        std::vector<uint32_t> eqUids;
        eqUids.reserve(64);
        uint64_t sig = (uint64_t)upgrades.gearInventory.size() * 1315423911ULL ^ (uint64_t)(slotFilter + 17) * 2654435761ULL;
        for (int u = 0; u < UpgradeManager::UNIT_SLOT_CAP; u++) {
            for (int s = 0; s < 6; s++) {
                uint32_t id = upgrades.equippedGearIds[u][s];
                if (id != 0) {
                    eqUids.push_back(id);
                    sig = sig * 1099511628211ULL ^ ((uint64_t)id + ((uint64_t)u << 24) + ((uint64_t)s << 16));
                }
            }
        }
        if (!upgrades.gearInventory.empty()) {
            const auto& f = upgrades.gearInventory.front();
            const auto& b = upgrades.gearInventory.back();
            sig ^= ((uint64_t)f.uid << 1) ^ ((uint64_t)f.enhanceLevel << 33) ^ ((uint64_t)b.uid << 17) ^ ((uint64_t)b.enhanceLevel << 41);
            if (upgrades.gearInventory.size() > 2) {
                const auto& m = upgrades.gearInventory[upgrades.gearInventory.size() / 2];
                sig ^= ((uint64_t)m.uid << 7) ^ ((uint64_t)m.enhanceLevel << 37);
            }
        }
        static uint64_t s_cachedSig = 0;
        static int s_cachedFilter = -999;
        static std::vector<size_t> s_cachedOut;
        if (s_cachedFilter == slotFilter && s_cachedSig == sig && sig != 0) {
            bool valid = true;
            for (size_t idx : s_cachedOut) {
                if (idx >= upgrades.gearInventory.size()) { valid = false; break; }
            }
            if (valid) return s_cachedOut;
        }

        std::sort(eqUids.begin(), eqUids.end());
        std::vector<size_t> out;
        out.reserve(upgrades.gearInventory.size());
        for (size_t i = 0; i < upgrades.gearInventory.size(); i++) {
            const auto& g = upgrades.gearInventory[i];
            if (g.uid != 0 && std::binary_search(eqUids.begin(), eqUids.end(), g.uid)) continue;
            if (slotFilter < 0 || (int)g.slot == slotFilter) {
                out.push_back(i);
            }
        }
        std::stable_sort(out.begin(), out.end(), [&](size_t a, size_t b) {
            const auto& ga = upgrades.gearInventory[a];
            const auto& gb = upgrades.gearInventory[b];
            if (ga.rarity != gb.rarity) return ga.rarity > gb.rarity;
            uint8_t la = GetGearLrPlusRank(ga), lb = GetGearLrPlusRank(gb);
            if (la != lb) return la > lb;
            if (ga.enhanceLevel != gb.enhanceLevel) return ga.enhanceLevel > gb.enhanceLevel;
            return GetGearPowerScore(ga) > GetGearPowerScore(gb);
        });
        s_cachedSig = sig;
        s_cachedFilter = slotFilter;
        s_cachedOut = std::move(out);
        return s_cachedOut;
    }

    void update(float dt) {
        animClock += dt;
        // 3D Preview NEVER auto-spins; rotates strictly when player drags or clicks < / >.
        if (gachaModalOpen) {
            gachaAnimTimer += dt;
            for (size_t i = 0; i < gachaCardFlipAnim.size(); i++) {
                if (i < gachaCardRevealed.size() && gachaCardRevealed[i] && gachaCardFlipAnim[i] < 1.0f) {
                    gachaCardFlipAnim[i] = std::min(1.0f, gachaCardFlipAnim[i] + dt * 4.8f);
                }
            }
        }
        if (skinGachaModalOpen) {
            skinGachaAnimTimer += dt;
            for (size_t i = 0; i < skinGachaFlipAnim.size(); i++) {
                if (i < skinGachaRevealed.size() && skinGachaRevealed[i] && skinGachaFlipAnim[i] < 1.0f) {
                    skinGachaFlipAnim[i] = std::min(1.0f, skinGachaFlipAnim[i] + dt * 4.8f);
                }
            }
        }
        if (recruitResultModalOpen && !lastRecruitResults.empty()) {
            recruitAnimTimer += dt;
            if (recruitCardRevealAnim.size() != lastRecruitResults.size()) {
                recruitCardRevealAnim.assign(lastRecruitResults.size(), 0.0f);
            }
            if (recruitAnimTimer >= 1.95f) {
                for (size_t i = 0; i < lastRecruitResults.size(); i++) {
                    float el = recruitAnimTimer - 1.95f - (float)i * 0.085f;
                    if (el > 0.0f && recruitCardRevealAnim[i] < 1.0f) {
                        recruitCardRevealAnim[i] = std::min(1.0f, el * 5.2f);
                    }
                }
            }
        }
    }

    void handleMouseMove(int mx, int my) {
        if (isDraggingPreview) {
            int dx = mx - dragLastX;
            previewRotation += (float)dx * 0.85f;
            dragLastX = mx;
        }
        hoverX = mx;
        hoverY = my;
    }

    void handleMouseUp() {
        isDraggingPreview = false;
    }

    void handleMouseWheel(short delta, int mx = 640, int screenW = 1280, int screenH = 720) {
        if (gachaModalOpen || skinGachaModalOpen) return;
        if (showEquipTab) {
            if (standaloneGearMode && armoryFocusMode == 1) {
                GeneralsSanctumLayout G = computeGeneralsSanctumLayout(screenW, screenH);
                if (mx <= (int)(G.rosterX + G.rosterW + 4.0f)) {
                    heroStripOffset = std::max(0, heroStripOffset + (delta > 0 ? -1 : 1));
                } else if (mx >= (int)G.panelX) {
                    if (delta > 0) equipBagScroll = std::max(0, equipBagScroll - 1);
                    else if (delta < 0) equipBagScroll++;
                } else if (gearViewSubTab == 2) {
                    sanctumStageZoom = std::clamp(sanctumStageZoom + (delta > 0 ? 0.14f : -0.14f), 0.60f, 2.40f);
                } else {
                    previewRotation += (delta > 0 ? 18.0f : -18.0f);
                }
                return;
            }
            if (standaloneGearMode && gearViewSubTab == 3) {
                if (vaultRightMode == 1) {
                    int maxPg = (CRAFT_MAT_COUNT - 1) / 24;
                    if (delta > 0) craftMatPage = std::max(0, craftMatPage - 1);
                    else if (delta < 0) craftMatPage = std::min(maxPg, craftMatPage + 1);
                    return;
                }
                if (delta > 0) equipBagScroll = std::max(0, equipBagScroll - 1);
                else if (delta < 0) equipBagScroll++;
                return;
            }
            if (standaloneGearMode && armoryFocusMode == 0) {
                CoreEquipLayout C = computeCoreEquipLayout(screenW, 720);
                if (gearViewSubTab == 1 && mx >= (int)C.col3X) {
                    if (delta > 0) coreBagScroll = std::max(0, coreBagScroll - 1);
                    else if (delta < 0) coreBagScroll++;
                } else {
                    if (delta > 0) equipUnitScroll = std::max(0, equipUnitScroll - 1);
                    else if (delta < 0) equipUnitScroll++;
                }
                return;
            }
            EquipLayout L = computeEquipLayout(screenW, 720);
            if (mx < (int)L.col2X) {
                if (delta > 0) equipUnitScroll = std::max(0, equipUnitScroll - 1);
                else if (delta < 0) equipUnitScroll++;
            } else {
                if (delta > 0) equipBagScroll = std::max(0, equipBagScroll - 1);
                else if (delta < 0) equipBagScroll++;
            }
            return;
        }
        if (delta > 0) {
            scrollOffset = std::max(0, scrollOffset - 1);
        } else if (delta < 0) {
            scrollOffset++;
        }
    }

    std::vector<size_t> getFilteredIndices() const {
        if (showMilestoneTab) {
            return g_skins.getMilestoneOrderedIndices();
        }
        std::vector<size_t> filtered;
        for (size_t i = 0; i < g_skins.skins.size(); i++) {
            const auto& s = g_skins.skins[i];
            if (!SkinManager::isCosmeticCategory(s.category)) continue;
            if (skinOwnedFilter == 1 && !s.isOwned) continue;
            if (skinOwnedFilter == 2 && s.isOwned) continue;
            if (cosmeticSubFilter == -1) {
                filtered.push_back(i);
            } else if (cosmeticSubFilter >= 0 && cosmeticSubFilter <= 5) {
                if (s.category == SkinCategory::Weapon && (int)s.weaponGroup == cosmeticSubFilter) filtered.push_back(i);
            } else if (cosmeticSubFilter == 6) {
                if (s.category == SkinCategory::Armor) filtered.push_back(i);
            } else if (cosmeticSubFilter == 7) {
                if (s.category == SkinCategory::CastleWall) filtered.push_back(i);
            }
        }
        if (skinRaritySort) {
            std::stable_sort(filtered.begin(), filtered.end(), [](size_t a, size_t b) {
                const auto& sa = g_skins.skins[a];
                const auto& sb = g_skins.skins[b];
                if (sa.rarity != sb.rarity) return (int)sa.rarity > (int)sb.rarity;
                return sa.isOwned > sb.isOwned;
            });
        }
        return filtered;
    }

    static int equipBestOwnedCosmetics() {
        int changed = 0;
        // Best owned per WeaponGroup (0..5), Armor, CastleWall
        for (int wg = 0; wg < 6; wg++) {
            int bestIdx = -1;
            int bestRar = -1;
            for (size_t i = 0; i < g_skins.skins.size(); i++) {
                const auto& s = g_skins.skins[i];
                if (s.isOwned && s.category == SkinCategory::Weapon && (int)s.weaponGroup == wg) {
                    if ((int)s.rarity > bestRar) { bestRar = (int)s.rarity; bestIdx = (int)i; }
                }
            }
            if (bestIdx >= 0 && !g_skins.skins[bestIdx].isEquipped) {
                g_skins.equipSkin(g_skins.skins[bestIdx].id);
                changed++;
            }
        }
        for (SkinCategory cat : { SkinCategory::Armor, SkinCategory::CastleWall }) {
            int bestIdx = -1;
            int bestRar = -1;
            for (size_t i = 0; i < g_skins.skins.size(); i++) {
                const auto& s = g_skins.skins[i];
                if (s.isOwned && s.category == cat && (int)s.rarity > bestRar) {
                    bestRar = (int)s.rarity; bestIdx = (int)i;
                }
            }
            if (bestIdx >= 0 && !g_skins.skins[bestIdx].isEquipped) {
                g_skins.equipSkin(g_skins.skins[bestIdx].id);
                changed++;
            }
        }
        return changed;
    }

    void handleGachaModalClick(int mx, int my, int screenW, int screenH, SoundSynthesizer* audio) {
        float mw = std::min((float)screenW - 40.0f, 1140.0f);
        float mh = std::min((float)screenH - 40.0f, 660.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        if (gachaAnimTimer < 1.15f) {
            float skW = 190.0f, skH = 38.0f;
            float skX = mx0 + (mw - skW) * 0.5f;
            float skY = my0 + mh - 54.0f;
            if (mx >= skX && mx <= skX + skW && my >= skY && my <= skY + skH) {
                gachaAnimTimer = 1.25f;
                if (audio) audio->playCard();
            }
            return;
        }

        int cnt = (int)gachaRolledCards.size();
        int cols = (cnt == 1) ? 1 : ((cnt <= 10) ? 5 : 10);
        int rows = std::max(1, (cnt + cols - 1) / cols);
        float gridPadX = 24.0f, gridTopY = my0 + 54.0f;
        float gridW = mw - gridPadX * 2.0f;
        float gridH = mh - 188.0f;
        float gap = (cnt > 10) ? 6.0f : 12.0f;
        float cardW = (cnt == 1) ? 230.0f : std::min(190.0f, (gridW - (float)(cols - 1) * gap) / (float)cols);
        float cardH = (cnt == 1) ? 310.0f : std::min(182.0f, (gridH - (float)(rows - 1) * gap) / (float)rows);
        float totalGridW = (float)cols * cardW + (float)(cols - 1) * gap;
        float startX = mx0 + (mw - totalGridW) * 0.5f;

        for (int i = 0; i < cnt; i++) {
            int r = i / cols, c = i % cols;
            float cx = startX + (float)c * (cardW + gap);
            float cy = gridTopY + (float)r * (cardH + gap);
            if (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + cardH) {
                if (i < (int)gachaCardRevealed.size() && !gachaCardRevealed[i]) {
                    gachaCardRevealed[i] = 1;
                    gachaCardFlipAnim[i] = 0.05f;
                    if (audio) audio->playCard();
                }
                gachaInspectIdx = i;
                return;
            }
        }

        float btnY = my0 + mh - 50.0f;
        float btnH = 36.0f, btnW = 200.0f;
        float flipAllX = mx0 + mw * 0.5f - btnW - 14.0f;
        float claimX   = mx0 + mw * 0.5f + 14.0f;
        if (mx >= flipAllX && mx <= flipAllX + btnW && my >= btnY && my <= btnY + btnH) {
            for (int i = 0; i < cnt; i++) {
                if (!gachaCardRevealed[i]) {
                    gachaCardRevealed[i] = 1;
                    gachaCardFlipAnim[i] = 1.0f;
                }
            }
            if (gachaInspectIdx < 0 && cnt > 0) gachaInspectIdx = 0;
            if (audio) audio->playGold();
            return;
        }
        if (mx >= claimX && mx <= claimX + btnW && my >= btnY && my <= btnY + btnH) {
            gachaModalOpen = false;
            if (audio) audio->playChip();
            return;
        }
    }

    void handleGachaFilterModalClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio) {
        float mw = std::min(760.0f, (float)screenW - 32.0f);
        float mh = std::min(460.0f, (float)screenH - 32.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        float closeX = mx0 + mw - 40.0f, closeY = my0 + 10.0f, closeS = 28.0f;
        if (mx >= closeX && mx <= closeX + closeS && my >= closeY && my <= closeY + closeS) {
            gachaFilterModalOpen = false;
            upgrades.saveGame();
            if (audio) audio->playChip();
            return;
        }

        // 15 Rarity Toggle Cards (5 columns x 3 rows)
        float gridX = mx0 + 20.0f, gridY = my0 + 78.0f;
        float gap = 8.0f;
        float cw = (mw - 40.0f - 4.0f * gap) / 5.0f, ch = 54.0f;
        for (int r = 0; r < GEAR_RARITY_COUNT; r++) {
            int col = r % 5, row = r / 5;
            float cx = gridX + (float)col * (cw + gap);
            float cy = gridY + (float)row * (ch + gap);
            if (mx >= cx && mx <= cx + cw && my >= cy && my <= cy + ch) {
                upgrades.chestAutoDiscardMask ^= static_cast<uint16_t>(1u << r);
                upgrades.saveGame();
                if (audio) audio->playChip();
                return;
            }
        }

        // Quick Preset Row
        float preY = gridY + 3.0f * (ch + gap) + 8.0f, preH = 30.0f;
        float preGap = 6.0f;
        float preW = (mw - 40.0f - 4.0f * preGap) / 5.0f;
        static const uint16_t kPresetMasks[5] = { 0x0000u, 0x0007u, 0x001Fu, 0x00FFu, 0x03FFu };
        for (int p = 0; p < 5; p++) {
            float px = gridX + (float)p * (preW + preGap);
            if (mx >= px && mx <= px + preW && my >= preY && my <= preY + preH) {
                upgrades.chestAutoDiscardMask = kPresetMasks[p];
                upgrades.saveGame();
                if (audio) audio->playChip();
                return;
            }
        }

        // Bottom Controls: Discard Mode Toggle + DONE
        float botY = my0 + mh - 52.0f, botH = 36.0f;
        float modeW = 300.0f;
        if (mx >= gridX && mx <= gridX + modeW && my >= botY && my <= botY + botH) {
            upgrades.chestAutoDiscardMode = (upgrades.chestAutoDiscardMode == 0) ? 1 : 0;
            upgrades.saveGame();
            if (audio) audio->playChip();
            return;
        }
        float doneW = 160.0f, doneX = mx0 + mw - 20.0f - doneW;
        if (mx >= doneX && mx <= doneX + doneW && my >= botY && my <= botY + botH) {
            gachaFilterModalOpen = false;
            upgrades.saveGame();
            if (audio) audio->playGold();
            return;
        }
        if (mx < mx0 || mx > mx0 + mw || my < my0 || my > my0 + mh) {
            gachaFilterModalOpen = false;
            upgrades.saveGame();
        }
    }

    void handleGearChestsClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio, float leftMargin = 28.0f) {
        if (!upgrades.isGearGachaUnlocked()) return;
        if (gachaFilterModalOpen) {
            handleGachaFilterModalClick(mx, my, screenW, screenH, upgrades, audio);
            return;
        }
        float banX = leftMargin + 4.0f, banY = 124.0f, banW = std::max(360.0f, (float)screenW - leftMargin - 36.0f), banH = 24.0f;
        float filterBtnW = 204.0f, filterBtnX = banX + banW - filterBtnW;
        if (mx >= filterBtnX && mx <= filterBtnX + filterBtnW && my >= banY && my <= banY + banH) {
            gachaFilterModalOpen = true;
            if (audio) audio->playChip();
            return;
        }
        float legY = 152.0f, legH = 22.0f, pillGap = 3.0f;
        float pillW = (banW - (float)(GEAR_RARITY_COUNT - 1) * pillGap) / (float)GEAR_RARITY_COUNT;
        for (int r = 0; r < GEAR_RARITY_COUNT; r++) {
            float px = banX + (float)r * (pillW + pillGap);
            if (mx >= px && mx <= px + pillW && my >= legY && my <= legY + legH) {
                upgrades.chestAutoDiscardMask ^= static_cast<uint16_t>(1u << r);
                upgrades.saveGame();
                if (audio) audio->playChip();
                return;
            }
        }
        int unlockedChests = upgrades.getUnlockedChestTierCount();
        GachaLayout L = getGachaLayout(screenW, screenH, leftMargin, std::max(1, unlockedChests));
        static const int kRollCounts[3] = { 1, 10, 50 };

        // 1. If paginated, check navigation arrows
        if (unlockedChests > L.visibleCount) {
            float arrowY = L.panelTopY + L.cardH * 0.45f;
            float arrowW = 28.0f, arrowH = 44.0f;
            float prevX = L.startX - 34.0f;
            float nextX = L.startX + (float)L.visibleCount * L.cardW + (float)(L.visibleCount - 1) * L.gap + 6.0f;
            int maxStart = std::max(0, unlockedChests - L.visibleCount);
            if (mx >= prevX && mx <= prevX + arrowW && my >= arrowY && my <= arrowY + arrowH) {
                if (gachaChestStartIdx > 0) {
                    gachaChestStartIdx--;
                    if (audio) audio->playChip();
                }
                return;
            }
            if (mx >= nextX && mx <= nextX + arrowW && my >= arrowY && my <= arrowY + arrowH) {
                if (gachaChestStartIdx < maxStart) {
                    gachaChestStartIdx++;
                    if (audio) audio->playChip();
                }
                return;
            }
        }

        // 2. Check chest cards and pull buttons
        for (int v = 0; v < L.visibleCount; v++) {
            int c = L.startChestIdx + v;
            if (c < 0 || c >= unlockedChests || !upgrades.isChestTierUnlocked(c)) continue;
            float cx = L.startX + (float)v * (L.cardW + L.gap);
            float btnAreaY = L.panelTopY + L.cardH - 114.0f;
            for (int r = 0; r < 3; r++) {
                float bx = cx + 14.0f;
                float bw = L.cardW - 28.0f;
                float by = btnAreaY + (float)r * 35.0f;
                float bh = 31.0f;
                if (mx >= bx && mx <= bx + bw && my >= by && my <= by + bh) {
                    int qty = kRollCounts[r];
                    std::vector<GearItem> dropped = upgrades.openGachaChests(c, qty);
                    if (!dropped.empty()) {
                        gachaChestTier = c;
                        gachaRolledCards = std::move(dropped);
                        gachaCardRevealed.assign(gachaRolledCards.size(), 0);
                        gachaCardFlipAnim.assign(gachaRolledCards.size(), 0.0f);
                        gachaCardPityFlags = upgrades.lastGachaPityFlags;
                        if (gachaCardPityFlags.size() != gachaRolledCards.size()) {
                            gachaCardPityFlags.assign(gachaRolledCards.size(), 0);
                        }
                        gachaCardAutoDiscarded = upgrades.lastGachaAutoDiscardedFlags;
                        if (gachaCardAutoDiscarded.size() != gachaRolledCards.size()) {
                            gachaCardAutoDiscarded.assign(gachaRolledCards.size(), 0);
                        }
                        if (upgrades.lastChestAutoDiscardedCount > 0) {
                            if (upgrades.chestAutoDiscardMode == 1) {
                                gachaAutoFilterSummary = "AUTO-FILTER: SOLD " + std::to_string(upgrades.lastChestAutoDiscardedCount)
                                    + " GEAR -> +" + formatCurrency(upgrades.lastChestAutoCoins) + " COINS!";
                            } else {
                                gachaAutoFilterSummary = "AUTO-FILTER: BROKE " + std::to_string(upgrades.lastChestAutoDiscardedCount)
                                    + " GEAR -> +" + std::to_string(upgrades.lastChestAutoDust) + " DUST"
                                    + (upgrades.lastChestAutoCrystals > 0 ? (" & +" + std::to_string(upgrades.lastChestAutoCrystals) + " STONES") : "!");
                            }
                        } else {
                            gachaAutoFilterSummary.clear();
                        }
                        gachaInspectIdx = 0;
                        gachaAnimTimer = 0.0f;
                        gachaModalOpen = true;
                        if (audio) audio->playGold();
                    } else if (audio) {
                        audio->playChip();
                    }
                    return;
                }
            }
        }
    }

    void handleSkinsEmbeddedWheel(short delta) {
        if (gachaModalOpen || skinGachaModalOpen) return;
        std::vector<size_t> filtered = getFilteredIndices();
        int maxOff = std::max(0, (int)filtered.size() - 1);
        if (delta > 0) scrollOffset = std::max(0, scrollOffset - 1);
        else if (delta < 0) scrollOffset = std::min(maxOff, scrollOffset + 1);
    }

    void handleSkinsEmbeddedClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio, float contentX) {
        int64_t& treasury = upgrades.treasury;
        int maxUnlockedStage = upgrades.maxUnlockedStage;

        if (skinGachaModalOpen) {
            float mw = std::min((float)screenW - 40.0f, 1020.0f);
            float mh = std::min((float)screenH - 40.0f, 560.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            if (skinGachaAnimTimer < 0.75f) {
                float skW = 190.0f, skH = 38.0f;
                float skX = mx0 + (mw - skW) * 0.5f;
                float skY = my0 + mh - 54.0f;
                if (mx >= skX && mx <= skX + skW && my >= skY && my <= skY + skH) {
                    skinGachaAnimTimer = 0.85f;
                    if (audio) audio->playCard();
                }
                return;
            }

            int cnt = (int)skinGachaDrops.size();
            int cols = (cnt == 1) ? 1 : 5;
            int rows = std::max(1, (cnt + cols - 1) / cols);
            float gap = 14.0f;
            float cardW = (cnt == 1) ? 230.0f : std::min(176.0f, (mw - 60.0f - (float)(cols - 1) * gap) / (float)cols);
            float cardH = (cnt == 1) ? 285.0f : std::min(160.0f, (mh - 190.0f - (float)(rows - 1) * gap) / (float)rows);
            float startX = mx0 + (mw - ((float)cols * cardW + (float)(cols - 1) * gap)) * 0.5f;
            float gridTopY = my0 + 62.0f;

            for (int i = 0; i < cnt; i++) {
                int r = i / cols, c = i % cols;
                float cx = startX + (float)c * (cardW + gap);
                float cy = gridTopY + (float)r * (cardH + gap);
                if (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + cardH) {
                    if (i < (int)skinGachaRevealed.size() && !skinGachaRevealed[i]) {
                        skinGachaRevealed[i] = 1;
                        skinGachaFlipAnim[i] = 0.05f;
                        if (audio) audio->playCard();
                    }
                    skinGachaInspectIdx = i;
                    return;
                }
            }

            float btnY = my0 + mh - 50.0f, btnH = 36.0f, btnW = 200.0f;
            float flipAllX = mx0 + mw * 0.5f - btnW - 14.0f;
            float claimX   = mx0 + mw * 0.5f + 14.0f;
            if (mx >= flipAllX && mx <= flipAllX + btnW && my >= btnY && my <= btnY + btnH) {
                for (int i = 0; i < cnt; i++) {
                    if (!skinGachaRevealed[i]) {
                        skinGachaRevealed[i] = 1;
                        skinGachaFlipAnim[i] = 1.0f;
                    }
                }
                if (skinGachaInspectIdx < 0 && cnt > 0) skinGachaInspectIdx = 0;
                if (audio) audio->playGold();
                return;
            }
            if (mx >= claimX && mx <= claimX + btnW && my >= btnY && my <= btnY + btnH) {
                skinGachaModalOpen = false;
                if (audio) audio->playChip();
                return;
            }
            return;
        }

        float availW = std::max(600.0f, (float)screenW - contentX - 24.0f);

        // 1. 9 Category Filter Buttons
        float subY = 82.0f, subH = 24.0f;
        float subW = (availW - 8.0f * 5.0f) / 9.0f;
        for (int f = 0; f < 9; f++) {
            float sx = contentX + (float)f * (subW + 5.0f);
            if (mx >= sx && mx <= sx + subW && my >= subY && my <= subY + subH) {
                cosmeticSubFilter = f - 1;
                selectedSkinIndex = 0;
                scrollOffset = 0;
                if (audio) audio->playChip();
                return;
            }
        }

        // 2. Hourly Skin Gacha Banner
        float bX = contentX, bY = 112.0f, bW = availW;
        auto featured = g_skins.getHourlyFeaturedSkinIndices(SkinManager::getCurrentHourBucket());
        float gBtnW = 118.0f, gBtnH = 32.0f, gBtnY = bY + 38.0f;
        float spAreaW = std::max(240.0f, bW - (gBtnW * 3.0f + 38.0f));
        float spW = std::min(126.0f, (spAreaW - 4.0f * 6.0f) / 5.0f);
        for (size_t k = 0; k < featured.size() && k < 5; k++) {
            float sx = bX + 12.0f + (float)k * (spW + 6.0f);
            float sy = bY + 26.0f;
            if (mx >= sx && mx <= sx + spW && my >= sy && my <= sy + 28.0f) {
                cosmeticSubFilter = -1;
                auto allIdx = getFilteredIndices();
                for (size_t ai = 0; ai < allIdx.size(); ai++) {
                    if ((int)allIdx[ai] == featured[k]) {
                        selectedSkinIndex = (int)ai;
                        scrollOffset = std::max(0, selectedSkinIndex - 2);
                        break;
                    }
                }
                if (audio) audio->playChip();
                return;
            }
        }

        float gxFree = bX + bW - (gBtnW * 3.0f + 22.0f);
        float gx1    = gxFree + gBtnW + 8.0f;
        float gx10   = gx1 + gBtnW + 8.0f;
        auto triggerSkinGacha = [&](int qty, bool freeRoll) {
            auto drops = upgrades.rollHourlySkinGacha(qty, freeRoll);
            if (!drops.empty()) {
                skinGachaDrops = std::move(drops);
                skinGachaRevealed.assign(skinGachaDrops.size(), 0);
                skinGachaFlipAnim.assign(skinGachaDrops.size(), 0.0f);
                skinGachaInspectIdx = 0;
                skinGachaAnimTimer = 0.0f;
                skinGachaModalOpen = true;
                if (audio) audio->playGold();
            } else if (audio) {
                audio->playChip();
            }
        };
        if (mx >= gxFree && mx <= gxFree + gBtnW && my >= gBtnY && my <= gBtnY + gBtnH) {
            triggerSkinGacha(1, true);
            return;
        }
        if (mx >= gx1 && mx <= gx1 + gBtnW && my >= gBtnY && my <= gBtnY + gBtnH) {
            triggerSkinGacha(1, false);
            return;
        }
        if (mx >= gx10 && mx <= gx10 + gBtnW && my >= gBtnY && my <= gBtnY + gBtnH) {
            triggerSkinGacha(10, false);
            return;
        }

        // 3. Boutique Toolbar
        float tbY = 200.0f, tbH = 22.0f, fW = 90.0f;
        for (int of = 0; of < 3; of++) {
            float ox = contentX + (float)of * (fW + 6.0f);
            if (mx >= ox && mx <= ox + fW && my >= tbY && my <= tbY + tbH) {
                skinOwnedFilter = of;
                selectedSkinIndex = 0;
                scrollOffset = 0;
                if (audio) audio->playChip();
                return;
            }
        }
        float sortX = contentX + 3.0f * (fW + 6.0f) + 10.0f;
        if (mx >= sortX && mx <= sortX + 140.0f && my >= tbY && my <= tbY + tbH) {
            skinRaritySort = !skinRaritySort;
            selectedSkinIndex = 0;
            scrollOffset = 0;
            if (audio) audio->playChip();
            return;
        }
        float eqBestX = contentX + availW - 166.0f;
        if (mx >= eqBestX && mx <= eqBestX + 166.0f && my >= tbY && my <= tbY + tbH) {
            equipBestOwnedCosmetics();
            upgrades.saveGame();
            if (audio) audio->playGold();
            return;
        }

        // 4. Split Panel: Left 3D Preview & Right Skin Cards
        float panelTopY = 228.0f;
        float leftX = contentX;
        float leftW = std::max(270.0f, availW * 0.35f);
        float leftH = (float)screenH - panelTopY - 22.0f;
        float rightX = leftX + leftW + 12.0f;
        float rightW = std::max(340.0f, availW - leftW - 12.0f);
        float cardH = 74.0f;
        float cardGap = 8.0f;

        std::vector<size_t> filtered = getFilteredIndices();
        int maxVisibleCards = std::max(1, (int)((screenH - panelTopY - 26.0f) / (cardH + cardGap)));
        if (scrollOffset > (int)filtered.size() - maxVisibleCards) {
            scrollOffset = std::max(0, (int)filtered.size() - maxVisibleCards);
        }

        for (int row = 0; row < maxVisibleCards && (row + scrollOffset) < (int)filtered.size(); row++) {
            int actualIdx = row + scrollOffset;
            size_t idx = filtered[actualIdx];
            float cy = panelTopY + (float)row * (cardH + cardGap);
            auto& item = g_skins.skins[idx];

            if (mx >= rightX && mx <= rightX + rightW && my >= cy && my <= cy + cardH) {
                selectedSkinIndex = actualIdx;

                float btnW = 132.0f, btnH = 32.0f;
                float btnX = rightX + rightW - btnW - 14.0f;
                float btnY = cy + 21.0f;

                if (!item.isOwned) {
                    if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                        if (g_skins.isMilestoneStocked(item, maxUnlockedStage)) {
                            if (g_skins.buySkin(item.id, treasury, maxUnlockedStage)) {
                                upgrades.saveGame();
                                if (audio) audio->playGold();
                            }
                        } else {
                            if (audio) audio->playChip();
                        }
                        return;
                    }
                } else if (item.cost == 0) {
                    if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                        g_skins.equipSkin(item.id);
                        upgrades.saveGame();
                        if (audio) audio->playSwordSlash();
                        return;
                    }
                } else {
                    float b1W = 75.0f, b1H = 32.0f;
                    float b1X = rightX + rightW - 190.0f;
                    float b1Y = cy + 21.0f;

                    float b2W = 100.0f, b2H = 32.0f;
                    float b2X = b1X + b1W + 8.0f;
                    float b2Y = cy + 21.0f;

                    if (mx >= b1X && mx <= b1X + b1W && my >= b1Y && my <= b1Y + b1H) {
                        g_skins.equipSkin(item.id);
                        upgrades.saveGame();
                        if (audio) audio->playSwordSlash();
                        return;
                    }
                    if (mx >= b2X && mx <= b2X + b2W && my >= b2Y && my <= b2Y + b2H) {
                        if (g_skins.sellSkin(item.id, treasury)) {
                            upgrades.saveGame();
                            if (audio) audio->playGold();
                        }
                        return;
                    }
                }
                return;
            }
        }

        if (mx >= leftX && mx <= leftX + leftW && my >= panelTopY && my <= panelTopY + leftH) {
            isDraggingPreview = true;
            dragLastX = mx;
        }
    }

    void renderSkinsEmbedded(int screenW, int screenH, int64_t treasury, const UpgradeManager& upgrades, float contentX) {
        float availW = std::max(600.0f, (float)screenW - contentX - 24.0f);

        static const char* kFilterLbls[9] = {
            "ALL (200)", "SWORD (28)", "HAMMER (28)", "LANCE (28)", "BOW (28)", "STAFF (28)", "SHIELD (28)", "ARMOR (16)", "CITADEL (16)"
        };
        float subY = 82.0f, subH = 24.0f;
        float subW = (availW - 8.0f * 5.0f) / 9.0f;
        for (int f = 0; f < 9; f++) {
            float sx = contentX + (float)f * (subW + 5.0f);
            bool isSel = (cosmeticSubFilter == f - 1);
            Color4 bg = isSel ? Color4(0.26f, 0.44f, 0.72f, 0.90f) : Color4(0.10f, 0.14f, 0.20f, 0.92f);
            Color4 bdr = isSel ? Color4(0.82f, 0.55f, 1.00f) : Color4(0.28f, 0.34f, 0.44f);
            UIRenderer::drawRect(sx, subY, subW, subH, bg, true, bdr);
            UIRenderer::drawStringCentered(kFilterLbls[f], sx + subW * 0.5f, subY + 5.5f, 7.2f,
                                           isSel ? Color4(1.0f, 0.96f, 0.65f) : Color4(0.78f, 0.86f, 0.94f));
        }

        // Hourly Rotating Skin Gacha Banner
        float bX = contentX, bY = 112.0f, bW = availW, bH = 82.0f;
        UIRenderer::drawRect(bX, bY, bW, bH, Color4(0.09f, 0.08f, 0.16f, 0.96f), true, Color4(0.88f, 0.56f, 1.00f, 0.85f));
        int secLeft = SkinManager::getSecondsUntilNextHour();
        int mm = secLeft / 60, ss = secLeft % 60;
        char timerBuf[96];
        std::snprintf(timerBuf, sizeof(timerBuf), "HOURLY SKIN GACHA BANNER  |  ROTATES IN %02d:%02d  (CLICK SPOTLIGHT TO PREVIEW IN 3D)", mm, ss);
        UIRenderer::drawString(timerBuf, bX + 12.0f, bY + 7.0f, 8.8f, Color4(1.0f, 0.88f, 0.35f));

        auto featured = g_skins.getHourlyFeaturedSkinIndices(SkinManager::getCurrentHourBucket());
        float gBtnW = 118.0f, gBtnH = 32.0f, gBtnY = bY + 38.0f;
        float spAreaW = std::max(240.0f, bW - (gBtnW * 3.0f + 38.0f));
        float spW = std::min(126.0f, (spAreaW - 4.0f * 6.0f) / 5.0f);
        for (size_t k = 0; k < featured.size() && k < 5; k++) {
            const auto& fs = g_skins.skins[featured[k]];
            float sx = bX + 12.0f + (float)k * (spW + 6.0f);
            float sy = bY + 26.0f;
            Color4 rc = fs.getRarityColor();
            UIRenderer::drawRect(sx, sy, spW, 28.0f, Color4(rc.r * 0.16f, rc.g * 0.16f, rc.b * 0.16f, 0.95f), true, rc);
            std::string shortNm = fs.name.size() > 13 ? (fs.name.substr(0, 11) + "..") : fs.name;
            UIRenderer::drawStringCentered("[" + fs.getRarityString().substr(0, 3) + "] " + shortNm,
                                           sx + spW * 0.5f, sy + 8.0f, 6.8f, rc);
        }
        UIRenderer::drawString("RATES: COMMON 62.0%  |  RARE 25.0%  |  EPIC 10.0%  |  LEGENDARY 2.5%  |  MYTHIC 0.5%",
                               bX + 12.0f, bY + 60.0f, 7.6f, Color4(0.78f, 0.90f, 1.0f));

        float gxFree = bX + bW - (gBtnW * 3.0f + 22.0f);
        float gx1    = gxFree + gBtnW + 8.0f;
        float gx10   = gx1 + gBtnW + 8.0f;
        bool freeReady = upgrades.isFreeHourlySkinGachaReady();
        UIRenderer::drawRect(gxFree, gBtnY, gBtnW, gBtnH,
                             freeReady ? Color4(0.14f, 0.44f, 0.24f, 0.96f) : Color4(0.16f, 0.18f, 0.24f, 0.90f),
                             true, freeReady ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.42f, 0.48f, 0.58f));
        char freeBuf[40];
        if (freeReady) std::snprintf(freeBuf, sizeof(freeBuf), "FREE 1x HOUR");
        else           std::snprintf(freeBuf, sizeof(freeBuf), "WAIT %02d:%02d", mm, ss);
        UIRenderer::drawStringCentered(freeBuf, gxFree + gBtnW * 0.5f, gBtnY + 9.0f, 8.2f,
                                       freeReady ? Color4(0.85f, 1.0f, 0.88f) : Color4(0.65f, 0.72f, 0.82f));

        bool can1 = treasury >= UpgradeManager::GetSkinGachaCostCoins(1);
        UIRenderer::drawRect(gx1, gBtnY, gBtnW, gBtnH,
                             can1 ? Color4(0.20f, 0.34f, 0.56f, 0.96f) : Color4(0.22f, 0.14f, 0.16f, 0.90f),
                             true, can1 ? Color4(0.48f, 0.88f, 1.0f) : Color4(0.75f, 0.35f, 0.35f));
        UIRenderer::drawStringCentered("ROLL x1 (300C)", gx1 + gBtnW * 0.5f, gBtnY + 9.0f, 8.2f, Color4(1, 1, 1));

        bool can10 = treasury >= UpgradeManager::GetSkinGachaCostCoins(10);
        UIRenderer::drawRect(gx10, gBtnY, gBtnW, gBtnH,
                             can10 ? Color4(0.44f, 0.18f, 0.52f, 0.96f) : Color4(0.22f, 0.14f, 0.16f, 0.90f),
                             true, can10 ? Color4(0.95f, 0.58f, 1.0f) : Color4(0.75f, 0.35f, 0.35f));
        UIRenderer::drawStringCentered("ROLL x10 (2,800C)", gx10 + gBtnW * 0.5f, gBtnY + 9.0f, 7.8f, Color4(1.0f, 0.92f, 0.45f));

        // Boutique Toolbar
        float tbY = 200.0f, tbH = 22.0f, fW = 90.0f;
        static const char* kOwnLbl[3] = { "ALL SKINS", "OWNED", "UNOWNED" };
        for (int of = 0; of < 3; of++) {
            float ox = contentX + (float)of * (fW + 6.0f);
            bool aOf = (skinOwnedFilter == of);
            UIRenderer::drawRect(ox, tbY, fW, tbH,
                                 aOf ? Color4(0.22f, 0.44f, 0.62f, 0.96f) : Color4(0.11f, 0.14f, 0.20f, 0.92f),
                                 true, aOf ? Color4(0.45f, 0.95f, 1.0f) : Color4(0.30f, 0.36f, 0.46f));
            UIRenderer::drawStringCentered(kOwnLbl[of], ox + fW * 0.5f, tbY + 5.0f, 7.4f, aOf ? Color4(1, 1, 0.68f) : Color4(0.80f, 0.86f, 0.94f));
        }
        float sortX = contentX + 3.0f * (fW + 6.0f) + 10.0f;
        UIRenderer::drawRect(sortX, tbY, 140.0f, tbH,
                             skinRaritySort ? Color4(0.36f, 0.24f, 0.52f, 0.96f) : Color4(0.11f, 0.14f, 0.20f, 0.92f),
                             true, skinRaritySort ? Color4(0.88f, 0.56f, 1.0f) : Color4(0.32f, 0.38f, 0.48f));
        UIRenderer::drawStringCentered(skinRaritySort ? "SORT: RARITY" : "SORT: CATALOG",
                                       sortX + 70.0f, tbY + 5.0f, 7.4f, skinRaritySort ? Color4(1, 0.92f, 0.55f) : Color4(0.82f, 0.88f, 0.94f));

        float eqBestX = contentX + availW - 166.0f;
        UIRenderer::drawRect(eqBestX, tbY, 166.0f, tbH, Color4(0.15f, 0.42f, 0.24f, 0.96f), true, Color4(0.45f, 1.0f, 0.58f));
        UIRenderer::drawStringCentered("EQUIP BEST SKINS", eqBestX + 83.0f, tbY + 5.0f, 7.6f, Color4(0.88f, 1.0f, 0.90f));

        std::vector<size_t> filtered = getFilteredIndices();
        if (selectedSkinIndex >= (int)filtered.size()) selectedSkinIndex = 0;

        float panelTopY = 228.0f;
        float leftX = contentX;
        float leftY = panelTopY;
        float leftW = std::max(270.0f, availW * 0.35f);
        float leftH = (float)screenH - leftY - 22.0f;

        UIRenderer::drawRect(leftX, leftY, leftW, leftH, Color4(0.09f, 0.12f, 0.17f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
        UIRenderer::drawString("3D HERALDIC & VFX PREVIEW", leftX + 16, leftY + 12, 12.0f, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawRect(leftX + 16, leftY + 32, leftW - 32, 1.5f, Color4(0.96f, 0.77f, 0.24f, 0.4f));

        if (!filtered.empty()) {
            const auto& selSkin = g_skins.skins[filtered[selectedSkinIndex]];
            float vpH = leftH * 0.46f;
            render3DPreview(leftX + 16, leftY + 42, leftW - 32, vpH, selSkin, screenW, screenH);
            Renderer3D::setup2DProjection(screenW, screenH);

            float infoY = leftY + 42 + vpH + 12.0f;
            UIRenderer::drawString(selSkin.name, leftX + 16, infoY, 13.5f, Color4(1, 1, 1));
            Color4 rCol = selSkin.getRarityColor();
            UIRenderer::drawRect(leftX + 16, infoY + 22, 88, 20, Color4(rCol.r * 0.2f, rCol.g * 0.2f, rCol.b * 0.2f, 0.9f), true, rCol);
            UIRenderer::drawString(selSkin.getRarityString(), leftX + 22, infoY + 26, 9.2f, rCol);

            std::string statusStr = selSkin.isEquipped ? "[EQUIPPED]" : (selSkin.isOwned ? "[OWNED]" : ("[" + formatCurrency(selSkin.cost) + " C]"));
            Color4 statusCol = selSkin.isEquipped ? Color4(0.3f, 1.0f, 0.45f) : (selSkin.isOwned ? Color4(0.4f, 0.8f, 1.0f) : Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawString(statusStr, leftX + 112, infoY + 26, 10.0f, statusCol);

            Color4 vfxCol = (selSkin.vfxStyle == SkinVfxStyle::Clean) ? Color4(0.75f, 0.80f, 0.88f) : Color4(0.55f, 0.96f, 1.0f);
            UIRenderer::drawString("AURA VFX: " + std::string(GetVfxStyleName(selSkin.vfxStyle)), leftX + 16, infoY + 48, 9.5f, vfxCol);
            UIRenderer::drawString(selSkin.description, leftX + 16, infoY + 66, 9.2f, Color4(0.8f, 0.85f, 0.92f));

            float swY = infoY + 92.0f;
            if (swY + 18.0f < leftY + leftH) {
                UIRenderer::drawString("PALETTE:", leftX + 16, swY, 9.4f, Color4(0.6f, 0.7f, 0.8f));
                UIRenderer::drawRect(leftX + 86,  swY - 2, 20, 15, selSkin.primaryColor,   true, Color4(1, 1, 1, 0.5f));
                UIRenderer::drawRect(leftX + 112, swY - 2, 20, 15, selSkin.secondaryColor, true, Color4(1, 1, 1, 0.5f));
                UIRenderer::drawRect(leftX + 138, swY - 2, 20, 15, selSkin.accentColor,    true, Color4(1, 1, 1, 0.5f));
            }
        }

        // Right Panel: Skin Catalog
        float rightX = leftX + leftW + 12.0f;
        float rightY = panelTopY;
        float rightW = std::max(340.0f, availW - leftW - 12.0f);
        float cardH = 74.0f;
        float cardGap = 8.0f;

        int maxVisibleCards = std::max(1, (int)((screenH - rightY - 26.0f) / (cardH + cardGap)));
        if (scrollOffset > (int)filtered.size() - maxVisibleCards) {
            scrollOffset = std::max(0, (int)filtered.size() - maxVisibleCards);
        }

        for (int row = 0; row < maxVisibleCards && (row + scrollOffset) < (int)filtered.size(); row++) {
            int actualIdx = row + scrollOffset;
            size_t idx = filtered[actualIdx];
            float cy = rightY + (float)row * (cardH + cardGap);
            const auto& item = g_skins.skins[idx];
            bool isSelected = (actualIdx == selectedSkinIndex);
            bool canAfford = (treasury >= item.cost);
            int resaleVal = g_skins.getResaleValue(item.cost);

            Color4 borderCol = isSelected ? Color4(0.3f, 1.0f, 0.5f, 0.95f)
                                          : (item.isEquipped ? Color4(0.96f, 0.77f, 0.24f, 0.9f) : Color4(0.25f, 0.30f, 0.40f, 0.7f));
            UIRenderer::drawRect(rightX, cy, rightW, cardH, Color4(0.10f, 0.13f, 0.18f, 0.95f), true, borderCol);

            UIRenderer::drawRect(rightX + 10, cy + 12, 10, 50, item.primaryColor, true, item.accentColor);
            UIRenderer::drawRect(rightX + 22, cy + 12, 5,  50, item.secondaryColor, false, item.secondaryColor);

            std::string catPrefix = (item.category == SkinCategory::Armor) ? "[ARMOR] "
                                  : ((item.category == SkinCategory::CastleWall) ? "[CITADEL] "
                                  : ((item.category == SkinCategory::Weapon) ? ("[" + std::string(GetWeaponGroupName(item.weaponGroup)).substr(0, 5) + "] ") : ""));
            UIRenderer::drawString(catPrefix + item.name, rightX + 34, cy + 10, 11.4f, item.isEquipped ? Color4(0.96f, 0.77f, 0.24f) : Color4(1, 1, 1));

            Color4 rCol = item.getRarityColor();
            UIRenderer::drawString("[" + item.getRarityString() + "]", rightX + 260, cy + 11, 9.8f, rCol);

            bool isStocked = g_skins.isMilestoneStocked(item, upgrades.maxUnlockedStage);
            std::string priceStr = (item.cost == 0) ? "[BASE ISSUE]" : ("PRICE: " + formatCurrency(item.cost) + " C");
            if (item.milestoneStage > 0) {
                std::string msCode = FormatStageCode(item.milestoneStage);
                priceStr += isStocked ? (" | [MS " + msCode + "]") : (" | [CLEAR " + msCode + "]");
            } else if (item.isOwned && item.cost > 0) {
                priceStr += " | Sell: +" + formatCurrency(resaleVal) + "C";
            }
            Color4 stLineCol = !isStocked ? Color4(1.0f, 0.48f, 0.42f) : (item.isEquipped ? Color4(0.3f, 1.0f, 0.45f) : Color4(1.0f, 0.85f, 0.3f));
            UIRenderer::drawString(priceStr, rightX + 34, cy + 30, 9.6f, stLineCol);
            UIRenderer::drawString(item.description, rightX + 34, cy + 48, 9.0f, Color4(0.75f, 0.8f, 0.88f));

            if (!item.isOwned) {
                float btnW = 132.0f, btnH = 32.0f;
                float btnX = rightX + rightW - btnW - 14.0f;
                float btnY = cy + 21.0f;
                if (!isStocked) {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.24f, 0.14f, 0.16f, 0.90f), true, Color4(0.95f, 0.42f, 0.38f));
                    UIRenderer::drawString("STAGE " + FormatStageCode(item.milestoneStage) + " LOCK", btnX + 10, btnY + 9, 9.2f, Color4(1.0f, 0.65f, 0.55f));
                } else {
                    Color4 btnBg = canAfford ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.22f, 0.24f, 0.28f, 0.85f);
                    Color4 textCol = canAfford ? Color4(0.08f, 0.08f, 0.08f) : Color4(0.55f, 0.55f, 0.6f);
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, btnBg, true, canAfford ? Color4(1, 1, 1) : Color4(0.4f, 0.4f, 0.45f));
                    UIRenderer::drawString(canAfford ? ("BUY: " + formatCurrency(item.cost)) : ("NEED: " + formatCurrency(item.cost)), btnX + 10, btnY + 9, 9.8f, textCol);
                }
            } else if (item.cost == 0) {
                float btnW = 120.0f, btnH = 32.0f;
                float btnX = rightX + rightW - btnW - 14.0f;
                float btnY = cy + 21.0f;
                if (item.isEquipped) {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.15f, 0.35f, 0.20f, 0.95f), true, Color4(0.3f, 1.0f, 0.45f));
                    UIRenderer::drawString("EQUIPPED", btnX + 26, btnY + 9, 10.5f, Color4(0.3f, 1.0f, 0.45f));
                } else {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.18f, 0.28f, 0.45f, 0.95f), true, Color4(0.4f, 0.8f, 1.0f));
                    UIRenderer::drawString("EQUIP", btnX + 38, btnY + 9, 10.5f, Color4(0.5f, 0.9f, 1.0f));
                }
            } else {
                float b1W = 75.0f, b1H = 32.0f;
                float b1X = rightX + rightW - 190.0f;
                float b1Y = cy + 21.0f;
                float b2W = 100.0f, b2H = 32.0f;
                float b2X = b1X + b1W + 8.0f;
                float b2Y = cy + 21.0f;

                if (item.isEquipped) {
                    UIRenderer::drawRect(b1X, b1Y, b1W, b1H, Color4(0.15f, 0.35f, 0.20f, 0.95f), true, Color4(0.3f, 1.0f, 0.45f));
                    UIRenderer::drawString("EQUIPPED", b1X + 8, b1Y + 9, 10.0f, Color4(0.3f, 1.0f, 0.45f));
                } else {
                    UIRenderer::drawRect(b1X, b1Y, b1W, b1H, Color4(0.18f, 0.28f, 0.45f, 0.95f), true, Color4(0.4f, 0.8f, 1.0f));
                    UIRenderer::drawString("EQUIP", b1X + 18, b1Y + 9, 10.5f, Color4(0.5f, 0.9f, 1.0f));
                }
                UIRenderer::drawRect(b2X, b2Y, b2W, b2H, Color4(0.36f, 0.16f, 0.08f, 0.95f), true, Color4(1.0f, 0.65f, 0.2f));
                UIRenderer::drawString("SELL: +" + formatCurrency(resaleVal), b2X + 8, b2Y + 9, 10.0f, Color4(1.0f, 0.88f, 0.25f));
            }
        }

        if ((int)filtered.size() > maxVisibleCards) {
            std::string scrollNote = "Showing " + std::to_string(scrollOffset + 1) + "-"
                + std::to_string(std::min((int)filtered.size(), scrollOffset + maxVisibleCards))
                + " of " + std::to_string(filtered.size()) + "  [MOUSE WHEEL TO SCROLL SKINS]";
            UIRenderer::drawString(scrollNote, rightX + 8, (float)screenH - 20.0f, 9.4f, Color4(0.75f, 0.88f, 1.0f));
        }

        if (skinGachaModalOpen) {
            renderSkinGachaModal(screenW, screenH);
        }
    }

    MenuAction handleClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio = nullptr) {
        int64_t& treasury = upgrades.treasury;
        int maxUnlockedStage = upgrades.maxUnlockedStage;

        // 0. If Gacha Chest Reveal Modal is open, handle animation skip / card flip / claim exclusively!
        if (gachaModalOpen) {
            handleGachaModalClick(mx, my, screenW, screenH, audio);
            return MenuAction::None;
        }
        if (gachaFilterModalOpen) {
            handleGachaFilterModalClick(mx, my, screenW, screenH, upgrades, audio);
            return MenuAction::None;
        }

        // 0b. Hourly Skin Gacha Reveal Modal
        if (skinGachaModalOpen) {
            float mw = std::min((float)screenW - 40.0f, 1020.0f);
            float mh = std::min((float)screenH - 40.0f, 560.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            if (skinGachaAnimTimer < 0.75f) {
                float skW = 190.0f, skH = 38.0f;
                float skX = mx0 + (mw - skW) * 0.5f;
                float skY = my0 + mh - 54.0f;
                if (mx >= skX && mx <= skX + skW && my >= skY && my <= skY + skH) {
                    skinGachaAnimTimer = 0.85f;
                    if (audio) audio->playCard();
                }
                return MenuAction::None;
            }

            int cnt = (int)skinGachaDrops.size();
            int cols = (cnt == 1) ? 1 : 5;
            int rows = std::max(1, (cnt + cols - 1) / cols);
            float gap = 14.0f;
            float cardW = (cnt == 1) ? 230.0f : std::min(176.0f, (mw - 60.0f - (float)(cols - 1) * gap) / (float)cols);
            float cardH = (cnt == 1) ? 285.0f : std::min(160.0f, (mh - 190.0f - (float)(rows - 1) * gap) / (float)rows);
            float startX = mx0 + (mw - ((float)cols * cardW + (float)(cols - 1) * gap)) * 0.5f;
            float gridTopY = my0 + 62.0f;

            for (int i = 0; i < cnt; i++) {
                int r = i / cols, c = i % cols;
                float cx = startX + (float)c * (cardW + gap);
                float cy = gridTopY + (float)r * (cardH + gap);
                if (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + cardH) {
                    if (i < (int)skinGachaRevealed.size() && !skinGachaRevealed[i]) {
                        skinGachaRevealed[i] = 1;
                        skinGachaFlipAnim[i] = 0.05f;
                        if (audio) audio->playCard();
                    }
                    skinGachaInspectIdx = i;
                    return MenuAction::None;
                }
            }

            float btnY = my0 + mh - 50.0f, btnH = 36.0f, btnW = 200.0f;
            float flipAllX = mx0 + mw * 0.5f - btnW - 14.0f;
            float claimX   = mx0 + mw * 0.5f + 14.0f;
            if (mx >= flipAllX && mx <= flipAllX + btnW && my >= btnY && my <= btnY + btnH) {
                for (int i = 0; i < cnt; i++) {
                    if (!skinGachaRevealed[i]) {
                        skinGachaRevealed[i] = 1;
                        skinGachaFlipAnim[i] = 1.0f;
                    }
                }
                if (skinGachaInspectIdx < 0 && cnt > 0) skinGachaInspectIdx = 0;
                if (audio) audio->playGold();
                return MenuAction::None;
            }
            if (mx >= claimX && mx <= claimX + btnW && my >= btnY && my <= btnY + btnH) {
                skinGachaModalOpen = false;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            return MenuAction::None;
        }

        // Dedicated Full-Screen 3D Generals Sanctum UI (armoryFocusMode == 1)
        if (standaloneGearMode && armoryFocusMode == 1 && showEquipTab) {
            return handleGeneralsSanctumClick(mx, my, screenW, screenH, upgrades, audio);
        }
        // Dedicated Full-Screen Recruit Banner Screen (armoryFocusMode == 3)
        if (standaloneGearMode && armoryFocusMode == 3 && showEquipTab) {
            return handleRecruitClick(mx, my, screenW, screenH, upgrades, audio);
        }

        // Back Button in Top-Left
        if (mx >= 24 && mx <= 178 && my >= 16 && my <= 54) {
            if (audio) audio->playChip();
            return MenuAction::BackToMainMenu;
        }

        // Standalone Separated Mode: Soldiers (2 tabs) | Generals (Redesigned 3D Sanctum) | Backpack
        if (standaloneGearMode) {
            if (armoryFocusMode == 1 && showEquipTab) {
                return handleGeneralsSanctumClick(mx, my, screenW, screenH, upgrades, audio);
            }
            if (armoryFocusMode == 0) {
                float tabY = 76.0f, gap = 14.0f;
                float tabW = std::min(300.0f, ((float)screenW - 140.0f) * 0.5f);
                float tabH = 30.0f;
                float startX = ((float)screenW - (2.0f * tabW + gap)) * 0.5f;
                for (int t = 0; t < 2; t++) {
                    float tx = startX + (float)t * (tabW + gap);
                    if (mx >= tx && mx <= tx + tabW && my >= tabY && my <= tabY + tabH) {
                        gearViewSubTab = t;
                        showFullStatsModal = false;
                        equipBagScroll = 0;
                        if (audio) audio->playChip();
                        return MenuAction::None;
                    }
                }
            } else if (armoryFocusMode == 1) {
                static const int kGenTabTargets[3] = { 2, 0, 1 };
                float tabY = 76.0f, gap = 10.0f;
                float tabW = std::min(260.0f, ((float)screenW - 100.0f - 2.0f * gap) / 3.0f);
                float tabH = 30.0f;
                float startX = ((float)screenW - (3.0f * tabW + 2.0f * gap)) * 0.5f;
                for (int t = 0; t < 3; t++) {
                    float tx = startX + (float)t * (tabW + gap);
                    if (mx >= tx && mx <= tx + tabW && my >= tabY && my <= tabY + tabH) {
                        gearViewSubTab = kGenTabTargets[t];
                        showFullStatsModal = false;
                        equipBagScroll = 0;
                        if (audio) audio->playChip();
                        return MenuAction::None;
                    }
                }
            } else {
                gearViewSubTab = 3;
            }
        } else {
            // Pure Cosmetic Boutique Tabs: ONLY All Skins (200) + Hourly Gacha & Milestone Relics (no Elite Troops, Gear Chests, or Soldier Gear!)
            float tabY = 76.0f;
            float tabW = std::min(320.0f, ((float)screenW - 140.0f) * 0.5f);
            float tabH = 30.0f;
            float startX = ((float)screenW - (2.0f * tabW + 14.0f)) * 0.5f;
            for (int t = 0; t < 2; t++) {
                float tx = startX + (float)t * (tabW + 14.0f);
                if (mx >= tx && mx <= tx + tabW && my >= tabY && my <= tabY + tabH) {
                    showMilestoneTab = (t == 1);
                    showShopTroopsTab = false;
                    showGachaTab = false;
                    showEquipTab = false;
                    selectedSkinIndex = 0;
                    scrollOffset = 0;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        }

        // Tab 3: GACHA CHESTS Clicks (shared helper)
        if (showGachaTab) {
            handleGearChestsClick(mx, my, screenW, screenH, upgrades, audio);
            return MenuAction::None;
        }

        // Tab 4+: SOLDIER 60T TRAINING / HERO BUILD / GEAR VAULT & FORGE (+) Clicks
        if (showEquipTab) {
            if (standaloneGearMode && armoryFocusMode == 0) {
                if (gearViewSubTab == 1) {
                    return handleCoreEquipClick(mx, my, screenW, screenH, upgrades, audio);
                }
                return handleTrainingCampClick(mx, my, screenW, screenH, upgrades, audio);
            }
            if (standaloneGearMode && (armoryFocusMode == 2 || gearViewSubTab == 3)) {
                return handleVaultForgeClick(mx, my, screenW, screenH, upgrades, audio);
            }
            return MenuAction::None;
        }

        if (showShopTroopsTab) {
            auto shopTroops = getShopTroopSpecs();
            float rightX = screenW * 0.40f;
            float rightY = 122.0f;
            float rightW = screenW * 0.57f;
            float cardH = 74.0f;
            float cardGap = 9.0f;
            int maxVisibleCards = std::max(1, (int)((screenH - rightY - 36.0f) / (cardH + cardGap)));
            scrollOffset = std::clamp(scrollOffset, 0, std::max(0, (int)shopTroops.size() - maxVisibleCards));
            for (int row = 0; row < maxVisibleCards && (row + scrollOffset) < (int)shopTroops.size(); row++) {
                int actualIdx = row + scrollOffset;
                float cy = rightY + row * (cardH + cardGap);
                const ExtraTroopSpec* sp = shopTroops[actualIdx];
                if (mx >= rightX && mx <= rightX + rightW && my >= cy && my <= cy + cardH) {
                    selectedSkinIndex = actualIdx;
                    float btnW = 148.0f, btnH = 32.0f;
                    float btnX = rightX + rightW - btnW - 14.0f;
                    float btnY = cy + 21.0f;
                    if (!upgrades.isSupportUnlocked(sp->type) &&
                        mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                        if (upgrades.buySupport(sp->type)) {
                            if (audio) audio->playGold();
                        } else {
                            if (audio) audio->playChip();
                        }
                    } else if (audio) {
                        audio->playChip();
                    }
                    return MenuAction::None;
                }
            }
            return MenuAction::None;
        }

        // Unified Skins (200) Sub-Filters & Hourly Rotating Skin Gacha Banner
        if (!showMilestoneTab && !showShopTroopsTab && !showGachaTab && !showEquipTab) {
            float subY = 112.0f, subH = 24.0f;
            float subW = ((float)screenW - 120.0f - 8.0f * 6.0f) / 9.0f;
            for (int f = 0; f < 9; f++) {
                float sx = 60.0f + (float)f * (subW + 6.0f);
                if (mx >= sx && mx <= sx + subW && my >= subY && my <= subY + subH) {
                    cosmeticSubFilter = f - 1; // -1=ALL, 0..5=Weapons, 6=Armor, 7=Citadel
                    selectedSkinIndex = 0;
                    scrollOffset = 0;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }

            // Hourly Skin Gacha Banner (x=60, y=140, w=screenW-120, h=84)
            float bX = 60.0f, bY = 140.0f, bW = (float)screenW - 120.0f;
            auto featured = g_skins.getHourlyFeaturedSkinIndices(SkinManager::getCurrentHourBucket());
            float spAreaW = std::max(320.0f, bW - 430.0f);
            float spW = std::min(138.0f, (spAreaW - 4.0f * 6.0f) / 5.0f);
            for (size_t k = 0; k < featured.size() && k < 5; k++) {
                float sx = bX + 12.0f + (float)k * (spW + 6.0f);
                float sy = bY + 26.0f;
                if (mx >= sx && mx <= sx + spW && my >= sy && my <= sy + 28.0f) {
                    cosmeticSubFilter = -1;
                    auto allIdx = getFilteredIndices();
                    for (size_t ai = 0; ai < allIdx.size(); ai++) {
                        if ((int)allIdx[ai] == featured[k]) {
                            selectedSkinIndex = (int)ai;
                            scrollOffset = std::max(0, selectedSkinIndex - 2);
                            break;
                        }
                    }
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }

            // 3 Hourly Skin Gacha Roll Buttons on Right of Banner: FREE 1x / SPIN x1 / SPIN x10
            float gBtnW = 128.0f, gBtnH = 34.0f, gBtnY = bY + 38.0f;
            float gxFree = bX + bW - (gBtnW * 3.0f + 22.0f);
            float gx1    = gxFree + gBtnW + 8.0f;
            float gx10   = gx1 + gBtnW + 8.0f;
            auto triggerSkinGacha = [&](int qty, bool freeRoll) {
                auto drops = upgrades.rollHourlySkinGacha(qty, freeRoll);
                if (!drops.empty()) {
                    skinGachaDrops = std::move(drops);
                    skinGachaRevealed.assign(skinGachaDrops.size(), 0);
                    skinGachaFlipAnim.assign(skinGachaDrops.size(), 0.0f);
                    skinGachaInspectIdx = 0;
                    skinGachaAnimTimer = 0.0f;
                    skinGachaModalOpen = true;
                    if (audio) audio->playGold();
                } else if (audio) {
                    audio->playChip();
                }
            };
            if (mx >= gxFree && mx <= gxFree + gBtnW && my >= gBtnY && my <= gBtnY + gBtnH) {
                triggerSkinGacha(1, true);
                return MenuAction::None;
            }
            if (mx >= gx1 && mx <= gx1 + gBtnW && my >= gBtnY && my <= gBtnY + gBtnH) {
                triggerSkinGacha(1, false);
                return MenuAction::None;
            }
            if (mx >= gx10 && mx <= gx10 + gBtnW && my >= gBtnY && my <= gBtnY + gBtnH) {
                triggerSkinGacha(10, false);
                return MenuAction::None;
            }

            // Boutique Toolbar (y=228..250): Ownership Filter (ALL/OWNED/UNOWNED) | Rarity Sort | [EQUIP BEST]
            float tbY = 228.0f, tbH = 22.0f;
            float fW = 96.0f;
            for (int of = 0; of < 3; of++) {
                float ox = 60.0f + (float)of * (fW + 6.0f);
                if (mx >= ox && mx <= ox + fW && my >= tbY && my <= tbY + tbH) {
                    skinOwnedFilter = of;
                    selectedSkinIndex = 0;
                    scrollOffset = 0;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            float sortX = 60.0f + 3.0f * (fW + 6.0f) + 12.0f;
            if (mx >= sortX && mx <= sortX + 148.0f && my >= tbY && my <= tbY + tbH) {
                skinRaritySort = !skinRaritySort;
                selectedSkinIndex = 0;
                scrollOffset = 0;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            float eqBestX = (float)screenW - 60.0f - 178.0f;
            if (mx >= eqBestX && mx <= eqBestX + 178.0f && my >= tbY && my <= tbY + tbH) {
                equipBestOwnedCosmetics();
                upgrades.saveGame();
                if (audio) audio->playGold();
                return MenuAction::None;
            }
        }

        std::vector<size_t> filtered = getFilteredIndices();

        // Check clicks on skin cards in Right Panel
        float panelTopY = (!showMilestoneTab) ? 256.0f : 122.0f;
        float rightX = screenW * 0.40f;
        float rightY = panelTopY;
        float rightW = screenW * 0.57f;
        float cardH = 74.0f;
        float cardGap = 9.0f;

        int maxVisibleCards = std::max(1, (int)((screenH - rightY - 36.0f) / (cardH + cardGap)));
        if (scrollOffset > (int)filtered.size() - maxVisibleCards) {
            scrollOffset = std::max(0, (int)filtered.size() - maxVisibleCards);
        }

        for (int row = 0; row < maxVisibleCards && (row + scrollOffset) < (int)filtered.size(); row++) {
            int actualIdx = row + scrollOffset;
            size_t idx = filtered[actualIdx];
            float cy = rightY + row * (cardH + cardGap);
            auto& item = g_skins.skins[idx];

            if (mx >= rightX && mx <= rightX + rightW && my >= cy && my <= cy + cardH) {
                selectedSkinIndex = actualIdx;

                float btnW = 132.0f, btnH = 32.0f;
                float btnX = rightX + rightW - btnW - 14.0f;
                float btnY = cy + 21.0f;

                if (!item.isOwned) {
                    if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                        if (g_skins.isMilestoneStocked(item, maxUnlockedStage)) {
                            if (g_skins.buySkin(item.id, treasury, maxUnlockedStage)) {
                                if (audio) audio->playGold();
                            }
                        } else {
                            if (audio) audio->playChip();
                        }
                        return MenuAction::None;
                    }
                } else if (item.cost == 0) {
                    if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                        g_skins.equipSkin(item.id);
                        if (audio) audio->playSwordSlash();
                        return MenuAction::None;
                    }
                } else {
                    float b1W = 75.0f, b1H = 32.0f;
                    float b1X = rightX + rightW - 190.0f;
                    float b1Y = cy + 21.0f;

                    float b2W = 100.0f, b2H = 32.0f;
                    float b2X = b1X + b1W + 8.0f;
                    float b2Y = cy + 21.0f;

                    if (mx >= b1X && mx <= b1X + b1W && my >= b1Y && my <= b1Y + b1H) {
                        g_skins.equipSkin(item.id);
                        if (audio) audio->playSwordSlash();
                        return MenuAction::None;
                    }
                    if (mx >= b2X && mx <= b2X + b2W && my >= b2Y && my <= b2Y + b2H) {
                        if (g_skins.sellSkin(item.id, treasury)) {
                            if (audio) audio->playGold();
                        }
                        return MenuAction::None;
                    }
                }
            }
        }

        if (showShopTroopsTab || (!showEquipTab && !showGachaTab)) {
            float prevW = (float)screenW * 0.34f;
            if (mx >= 60.0f && mx <= 60.0f + prevW && my >= 122.0f && my <= (float)screenH - 26.0f) {
                isDraggingPreview = true;
                dragLastX = mx;
                return MenuAction::None;
            }
        }

        return MenuAction::None;
    }

    void render(int screenW, int screenH, int64_t treasury, const UpgradeManager& upgrades) {
        if (standaloneGearMode && armoryFocusMode == 1 && showEquipTab) {
            renderGeneralsSanctum(screenW, screenH, treasury, upgrades);
            return;
        }
        if (standaloneGearMode && armoryFocusMode == 3 && showEquipTab) {
            renderRecruitScreen(screenW, screenH, treasury, upgrades);
            return;
        }
        Renderer3D::setup2DProjection(screenW, screenH);

        // Dark royal / cosmic Sanctum background
        UIRenderer::drawRect(0, 0, screenW, screenH, Color4(0.04f, 0.06f, 0.10f, 1.0f));
        if (standaloneGearMode && armoryFocusMode == 1) {
            const auto& gensBg = getBuildGenerals();
            int gIdxBg = std::clamp(heroBuildSelectedIdx, 0, std::max(0, (int)gensBg.size() - 1));
            if (gearViewSubTab != 2) {
                const auto& eqSoldiers = getEquipableSoldiersRef(upgrades);
                if (!eqSoldiers.empty()) {
                    int sIdxBg = std::clamp(equipSelectedUnitIdx, 0, (int)eqSoldiers.size() - 1);
                    drawSanctumAtmosphericBg(screenW, screenH, GetUnitKuroRoleInfo(eqSoldiers[sIdxBg].first).color);
                }
            } else if (!gensBg.empty()) {
                drawSanctumAtmosphericBg(screenW, screenH, GetUnitKuroRoleInfo(gensBg[gIdxBg].first).color);
            }
        }

        // Top Navigation Bar
        UIRenderer::drawRect(0, 0, screenW, 68, Color4(0.08f, 0.11f, 0.17f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.65f));

        // Back to Menu Button
        UIRenderer::drawRect(24, 16, 154, 36, Color4(0.20f, 0.25f, 0.35f, 0.9f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
        UIRenderer::drawStringCentered("< MAIN MENU", 101.0f, 26.0f, 12.0f, Color4(0.96f, 0.77f, 0.24f));

        // Coins & Net Worth Badge on Right
        float trW = 290.0f;
        float trX = (float)screenW - trW - 24.0f;
        UIRenderer::drawRect(trX, 8, trW, 52, Color4(0.14f, 0.12f, 0.05f, 0.95f), true, Color4(1.0f, 0.85f, 0.2f, 0.95f));
        UIRenderer::drawRect(trX + 8, 16, 34, 36, Color4(0.96f, 0.77f, 0.24f, 0.35f), true, Color4(1.0f, 0.88f, 0.25f, 1.0f));
        UIRenderer::drawStringCentered("CN", trX + 25.0f, 26.0f, 13.0f, Color4(1.0f, 0.92f, 0.4f));
        beginScissor(trX + 46.0f, 8.0f, trW - 50.0f, 52.0f, screenH);
        UIRenderer::drawString("COINS: " + formatCurrency(treasury), trX + 48, 13, 11.4f, Color4(1.0f, 0.88f, 0.25f));
        UIRenderer::drawString("NET: " + formatCurrency(upgrades.calculateNetWorth() + g_skins.calculateSkinPortfolioValue()) + " C", trX + 48, 29, 10.6f, Color4(0.35f, 1.0f, 0.55f));
        UIRenderer::drawString("70% Liquidity Buyback", trX + 48, 45, 8.6f, Color4(0.85f, 0.75f, 0.45f));
        endScissor();

        // Title strictly centered inside remaining header space (zero overlap even at 1024px!)
        int ownedCosmetic = g_skins.countOwnedCosmeticSkins();
        int totalCosmetic = g_skins.countTotalCosmeticSkins();
        float titleAreaX = 186.0f;
        float titleAreaW = std::max(120.0f, trX - titleAreaX - 10.0f);
        float titleCX = titleAreaX + titleAreaW * 0.5f;
        beginScissor(titleAreaX, 4.0f, titleAreaW, 60.0f, screenH);
        if (standaloneGearMode) {
            if (armoryFocusMode == 1) {
                UIRenderer::drawStringCentered("GENERALS SANCTUM - ASCENSION, ARMORY & SKILLS", titleCX, 12.0f, 15.6f, Color4(1.0f, 0.88f, 0.34f));
                UIRenderer::drawStringCentered("ASCEND GENERALS (LV 1-300) | FORGE & EQUIP GEAR | MASTER 3 COMBAT SKILLS",
                                               titleCX, 40.0f, 9.2f, Color4(0.68f, 0.96f, 1.0f));
            } else if (armoryFocusMode == 2) {
                UIRenderer::drawStringCentered("BACKPACK & FORGE (+) - GACHA ARMOR VAULT", titleCX, 12.0f, 16.0f, Color4(1.0f, 0.84f, 0.30f));
                UIRenderer::drawStringCentered("STORE GACHA GEAR | SELL FOR COINS | BREAK FOR FORGE MATS | ENHANCE +0 TO +20",
                                               titleCX, 40.0f, 9.2f, Color4(0.98f, 0.90f, 0.68f));
            } else {
                UIRenderer::drawStringCentered("SOLDIER TRAINING ACADEMY - MONTHLY CORES", titleCX, 12.0f, 15.6f, Color4(0.42f, 0.94f, 1.0f));
                UIRenderer::drawStringCentered("1 MONTH CAMP (AM/PM) | ATTACH 9 MENTOR GENERALS & FAVORITE BOND FOR HIGHER CORE STATS",
                                               titleCX, 40.0f, 8.8f, Color4(0.75f, 0.90f, 1.0f));
            }
        } else {
            UIRenderer::drawStringCentered("ROYAL SKIN BOUTIQUE & HOURLY SKIN GACHA", titleCX, 12.0f, 16.5f, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawStringCentered(std::to_string(totalCosmetic) + " SKINS (" + std::to_string(ownedCosmetic)
                                           + "/" + std::to_string(totalCosmetic) + " OWNED) | HOURLY SKIN GACHA | 20 MILESTONE RELICS",
                                           titleCX, 40.0f, 9.6f, Color4(0.68f, 0.88f, 1.0f));
        }
        endScissor();

        // Separated Top Sub-Tabs per Focus Mode
        if (standaloneGearMode) {
            if (armoryFocusMode == 0) {
                std::string sTabs[2] = {
                    "1. TRAINING CAMP (" + (upgrades.trainingSession.active
                        ? ("T" + std::to_string((int)upgrades.trainingSession.turn) + "/60") : "READY") + ")",
                    "2. EQUIP TRAINING CORES (" + std::to_string(upgrades.trainingCores.size()) + ")"
                };
                float tabY = 76.0f, gap = 14.0f;
                float tabW = std::min(300.0f, ((float)screenW - 140.0f) * 0.5f);
                float tabH = 30.0f;
                float startX = ((float)screenW - (2.0f * tabW + gap)) * 0.5f;
                for (int t = 0; t < 2; t++) {
                    float tx = startX + (float)t * (tabW + gap);
                    bool isSel = (gearViewSubTab == t);
                    Color4 bg = isSel ? (t == 0 ? Color4(0.14f, 0.42f, 0.54f, 0.90f) : Color4(0.42f, 0.24f, 0.56f, 0.90f))
                                      : Color4(0.14f, 0.18f, 0.24f, 0.85f);
                    Color4 bdr = isSel ? (t == 0 ? Color4(0.42f, 0.94f, 1.0f) : Color4(0.88f, 0.62f, 1.0f))
                                       : Color4(0.35f, 0.40f, 0.50f);
                    UIRenderer::drawRect(tx, tabY, tabW, tabH, bg, true, bdr);
                    UIRenderer::drawStringCentered(sTabs[t], tx + tabW * 0.5f, tabY + 8.0f, 9.0f,
                                                   isSel ? Color4(1.0f, 0.96f, 0.62f) : Color4(0.85f, 0.90f, 0.96f));
                }
            } else if (armoryFocusMode == 1) {
                int freeBagCount = (int)getSortedBagIndices(upgrades, -1).size();
                static const int kGenTabTargets[3] = { 2, 0, 1 };
                std::string hTabs[3] = {
                    "1. HERO ASCENSION (LV 1-300)",
                    "2. GENERAL GEAR (" + std::to_string(freeBagCount) + ")",
                    "3. SKILLS MASTERY"
                };
                float tabY = 76.0f, gap = 10.0f;
                float tabW = std::min(260.0f, ((float)screenW - 100.0f - 2.0f * gap) / 3.0f);
                float tabH = 30.0f;
                float startX = ((float)screenW - (3.0f * tabW + 2.0f * gap)) * 0.5f;
                for (int t = 0; t < 3; t++) {
                    float tx = startX + (float)t * (tabW + gap);
                    bool isSel = (gearViewSubTab == kGenTabTargets[t]);
                    Color4 bg = isSel
                        ? (t == 0 ? Color4(0.16f, 0.46f, 0.28f, 0.94f)
                          : (t == 1 ? Color4(0.14f, 0.42f, 0.54f, 0.94f)
                                    : Color4(0.42f, 0.24f, 0.56f, 0.94f)))
                        : Color4(0.12f, 0.16f, 0.22f, 0.88f);
                    Color4 bdr = isSel
                        ? (t == 0 ? Color4(0.45f, 1.0f, 0.62f)
                          : (t == 1 ? Color4(0.42f, 0.94f, 1.0f)
                                    : Color4(0.96f, 0.78f, 0.30f)))
                        : Color4(0.32f, 0.38f, 0.48f);
                    UIRenderer::drawRect(tx, tabY, tabW, tabH, bg, true, bdr);
                    drawDiamondPip(tx + 14.0f, tabY + tabH * 0.5f, 4.8f,
                                   isSel ? Color4(1.0f, 0.90f, 0.32f) : Color4(0.24f, 0.30f, 0.40f), bdr);
                    if (isSel) {
                        UIRenderer::drawRect(tx + 8.0f, tabY + tabH - 3.0f, tabW - 16.0f, 3.0f, Color4(1.0f, 0.88f, 0.30f), false);
                    }
                    UIRenderer::drawStringCentered(hTabs[t], tx + tabW * 0.5f + 4.0f, tabY + 8.0f, 8.6f,
                                                   isSel ? Color4(1.0f, 0.96f, 0.62f) : Color4(0.85f, 0.90f, 0.96f));
                }
            } else {
                // Backpack standalone header bar (no Soldier/General tabs)
                float barW = std::min(760.0f, (float)screenW - 48.0f);
                float barX = ((float)screenW - barW) * 0.5f;
                UIRenderer::drawRect(barX, 76.0f, barW, 30.0f, Color4(0.24f, 0.14f, 0.05f, 0.92f), true, Color4(1.0f, 0.78f, 0.26f));
                UIRenderer::drawStringCentered("BACKPACK STORAGE (" + std::to_string((int)upgrades.gearInventory.size()) + "/" + std::to_string(UpgradeManager::MAX_GEAR_INVENTORY) + ")  //  SELL -> COINS  |  BREAK -> DUST & STONES  |  FORGE +0..+20",
                                               (float)screenW * 0.5f, 84.0f, 9.0f, Color4(1.0f, 0.92f, 0.55f));
            }
        } else {
            // Pure Cosmetic Boutique Tabs: ONLY All Skins (200) + Hourly Gacha & Milestone Relics
            int msUnlockedCount = g_skins.countUnlockedMilestones(upgrades.maxUnlockedStage);
            std::string tabNames[2] = {
                "1. ALL SKINS (" + std::to_string(totalCosmetic) + ") + HOURLY GACHA",
                "2. MILESTONE RELICS (" + std::to_string(msUnlockedCount) + "/20)"
            };
            float tabY = 76.0f;
            float tabW = std::min(320.0f, ((float)screenW - 140.0f) * 0.5f);
            float tabH = 30.0f;
            float startX = ((float)screenW - (2.0f * tabW + 14.0f)) * 0.5f;
            for (int t = 0; t < 2; t++) {
                float tx = startX + (float)t * (tabW + 14.0f);
                bool isSel = (t == 1) ? showMilestoneTab : !showMilestoneTab;
                Color4 bg = isSel
                    ? (t == 1 ? Color4(0.55f, 0.22f, 0.68f, 0.62f) : Color4(0.96f, 0.77f, 0.24f, 0.36f))
                    : Color4(0.14f, 0.18f, 0.24f, 0.85f);
                Color4 bdr = isSel
                    ? (t == 1 ? Color4(0.88f, 0.55f, 1.0f) : Color4(0.96f, 0.77f, 0.24f))
                    : Color4(0.35f, 0.40f, 0.50f);
                UIRenderer::drawRect(tx, tabY, tabW, tabH, bg, true, bdr);
                UIRenderer::drawStringCentered(tabNames[t], tx + tabW * 0.5f, tabY + 8.0f, 9.4f,
                                               isSel ? Color4(1, 1, 0.65f) : Color4(0.85f, 0.90f, 0.96f));
            }
        }

        if (showGachaTab) {
            renderGachaTab(screenW, screenH, treasury, upgrades);
            if (gachaFilterModalOpen) {
                renderGachaFilterModal(screenW, screenH, upgrades);
            }
            if (gachaModalOpen) {
                renderGachaModal(screenW, screenH);
            }
            return;
        }
        if (showEquipTab) {
            if (standaloneGearMode && armoryFocusMode == 0) {
                if (gearViewSubTab == 1) {
                    renderCoreEquipTab(screenW, screenH, upgrades);
                    return;
                }
                renderTrainingCampTab(screenW, screenH, upgrades);
                return;
            }
            if (standaloneGearMode && armoryFocusMode == 1) {
                renderGeneralsSanctum(screenW, screenH, treasury, upgrades);
                return;
            }
            if (standaloneGearMode && (armoryFocusMode == 2 || gearViewSubTab == 3)) {
                renderVaultForgeTab(screenW, screenH, upgrades);
                return;
            }
            return;
        }

        if (showShopTroopsTab) {
            auto shopTroops = getShopTroopSpecs();
            if (selectedSkinIndex >= (int)shopTroops.size()) selectedSkinIndex = 0;
            float panelTopY = 122.0f;
            float leftX = 60.0f, leftY = panelTopY, leftW = screenW * 0.32f, leftH = screenH - leftY - 26.0f;
            UIRenderer::drawRect(leftX, leftY, leftW, leftH, Color4(0.09f, 0.12f, 0.17f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
            UIRenderer::drawString("3D ELITE SHOP TROOP SHOWCASE", leftX + 20, leftY + 14, 13.5f, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawRect(leftX + 20, leftY + 35, leftW - 40, 1.5f, Color4(0.96f, 0.77f, 0.24f, 0.4f));

            if (!shopTroops.empty()) {
                const ExtraTroopSpec* selSp = shopTroops[selectedSkinIndex];
                bool owned = upgrades.isSupportUnlocked(selSp->type);
                SkinItem previewDummy{};
                previewDummy.category = SkinCategory::SupportTroops;
                previewDummy.variantIndex = 1000 + static_cast<int>(selSp->type);
                previewDummy.rarity = (selSp->shopCoinPrice >= 200000) ? ItemRarity::Mythic
                                    : ((selSp->shopCoinPrice >= 60000) ? ItemRarity::Legendary : ItemRarity::Epic);
                previewDummy.primaryColor = selSp->armorCol;
                previewDummy.secondaryColor = selSp->cloakCol;
                previewDummy.accentColor = selSp->trimCol;
                render3DPreview(leftX + 20, leftY + 44, leftW - 40, leftH * 0.48f, previewDummy, screenW, screenH);

                float infoY = leftY + 44 + leftH * 0.48f + 14.0f;
                UIRenderer::drawString(selSp->unitName, leftX + 20, infoY, 15, Color4(1, 1, 1));
                UIRenderer::drawString(owned ? "[OWNED & READY IN BATTLE DECK]" : ("SHOP PRICE: " + formatCurrency(selSp->shopCoinPrice) + " COINS"),
                                       leftX + 20, infoY + 24, 11.0f, owned ? Color4(0.35f, 1.0f, 0.52f) : Color4(1.0f, 0.86f, 0.26f));
                char stLine[128];
                std::snprintf(stLine, sizeof(stLine), "HP: %d | ARM: %d | DMG: %d | RNG: %.0f%s",
                              (int)selSp->maxHp, (int)selSp->armor, (int)selSp->damage, selSp->range,
                              selSp->isFlying ? " [FLY]" : "");
                UIRenderer::drawString(stLine, leftX + 20, infoY + 46, 10.0f, Color4(0.55f, 0.92f, 1.0f));
                UIRenderer::drawString(selSp->roleDesc, leftX + 20, infoY + 66, 9.5f, Color4(0.82f, 0.88f, 0.95f));
                UIRenderer::drawString("IN-BATTLE DEPLOY COST: " + std::to_string(selSp->cost) + " GOLD", leftX + 20, infoY + 88, 10.0f, Color4(0.96f, 0.77f, 0.24f));
            }

            float rightX = screenW * 0.40f, rightY = panelTopY, rightW = screenW * 0.57f, cardH = 74.0f, cardGap = 9.0f;
            int maxVis = std::max(1, (int)((screenH - rightY - 36.0f) / (cardH + cardGap)));
            scrollOffset = std::clamp(scrollOffset, 0, std::max(0, (int)shopTroops.size() - maxVis));
            for (int row = 0; row < maxVis && (row + scrollOffset) < (int)shopTroops.size(); row++) {
                int actualIdx = row + scrollOffset;
                float cy = rightY + row * (cardH + cardGap);
                const ExtraTroopSpec* sp = shopTroops[actualIdx];
                bool isSel = (actualIdx == selectedSkinIndex);
                bool owned = upgrades.isSupportUnlocked(sp->type);
                bool canAfford = (!owned && treasury >= sp->shopCoinPrice);

                Color4 borderCol = isSel ? Color4(0.3f, 1.0f, 0.5f, 0.95f)
                                         : (owned ? Color4(0.96f, 0.77f, 0.24f, 0.9f) : Color4(0.25f, 0.30f, 0.40f, 0.7f));
                UIRenderer::drawRect(rightX, cy, rightW, cardH, Color4(0.10f, 0.13f, 0.18f, 0.95f), true, borderCol);
                UIRenderer::drawRect(rightX + 12, cy + 12, 12, 50, sp->armorCol, true, sp->trimCol);
                UIRenderer::drawRect(rightX + 26, cy + 12, 5,  50, sp->cloakCol, false, sp->cloakCol);

                UIRenderer::drawString(std::to_string(actualIdx + 1) + ". " + sp->unitName, rightX + 40, cy + 10, 13.0f,
                                       owned ? Color4(0.35f, 1.0f, 0.52f) : Color4(1.0f, 0.92f, 0.42f));
                char pLine[160];
                std::snprintf(pLine, sizeof(pLine), "PRICE: %s COINS | %d HP | %d DMG | %.0fu RNG%s%s | Deploy %dG",
                              formatCurrency(sp->shopCoinPrice).c_str(), (int)sp->maxHp, (int)sp->damage, sp->range,
                              sp->isFlying ? " | [AERIAL]" : "", sp->healsAllies ? " | [BUFF+HEAL]" : "", sp->cost);
                UIRenderer::drawString(pLine, rightX + 40, cy + 30, 9.8f, Color4(0.55f, 0.92f, 1.0f));
                UIRenderer::drawString(sp->roleDesc, rightX + 40, cy + 49, 9.4f, Color4(0.78f, 0.84f, 0.92f));

                float btnW = 148.0f, btnH = 32.0f;
                float btnX = rightX + rightW - btnW - 14.0f;
                float btnY = cy + 21.0f;
                if (owned) {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.15f, 0.40f, 0.20f, 0.95f), true, Color4(0.3f, 1.0f, 0.45f));
                    UIRenderer::drawString("OWNED", btnX + 44, btnY + 9, 11.0f, Color4(0.35f, 1.0f, 0.5f));
                } else {
                    Color4 btnBg = canAfford ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.22f, 0.24f, 0.28f, 0.85f);
                    Color4 textCol = canAfford ? Color4(0.08f, 0.08f, 0.08f) : Color4(0.55f, 0.55f, 0.6f);
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, btnBg, true, canAfford ? Color4(1, 1, 1) : Color4(0.4f, 0.4f, 0.45f));
                    UIRenderer::drawString("BUY: " + formatCurrency(sp->shopCoinPrice), btnX + 10, btnY + 9, 10.0f, textCol);
                }
            }
            return;
        }

        // Unified 200-Skin Filter Bar & Hourly Rotating Skin Gacha Banner
        if (!showMilestoneTab) {
            static const char* kFilterLbls[9] = {
                "ALL (200)", "SWORD (28)", "HAMMER (28)", "LANCE (28)", "BOW (28)", "STAFF (28)", "SHIELD (28)", "ARMOR (16)", "CITADEL (16)"
            };
            float subY = 112.0f, subH = 24.0f;
            float subW = ((float)screenW - 120.0f - 8.0f * 6.0f) / 9.0f;
            for (int f = 0; f < 9; f++) {
                float sx = 60.0f + (float)f * (subW + 6.0f);
                bool isSel = (cosmeticSubFilter == f - 1);
                Color4 bg = isSel ? Color4(0.22f, 0.50f, 0.74f, 0.85f) : Color4(0.10f, 0.14f, 0.20f, 0.92f);
                Color4 bdr = isSel ? Color4(0.45f, 0.95f, 1.0f) : Color4(0.28f, 0.34f, 0.44f);
                UIRenderer::drawRect(sx, subY, subW, subH, bg, true, bdr);
                UIRenderer::drawStringCentered(kFilterLbls[f], sx + subW * 0.5f, subY + 5.5f, 7.6f,
                                               isSel ? Color4(1.0f, 0.96f, 0.65f) : Color4(0.78f, 0.86f, 0.94f));
            }

            // Hourly Rotating Skin Gacha Banner
            float bX = 60.0f, bY = 140.0f, bW = (float)screenW - 120.0f, bH = 84.0f;
            UIRenderer::drawRect(bX, bY, bW, bH, Color4(0.09f, 0.08f, 0.16f, 0.96f), true, Color4(0.88f, 0.56f, 1.00f, 0.85f));
            int secLeft = SkinManager::getSecondsUntilNextHour();
            int mm = secLeft / 60, ss = secLeft % 60;
            char timerBuf[96];
            std::snprintf(timerBuf, sizeof(timerBuf), "HOURLY SKIN GACHA BANNER  |  ROTATES IN %02d:%02d  (CLICK SPOTLIGHT TO PREVIEW IN 3D)", mm, ss);
            UIRenderer::drawString(timerBuf, bX + 12.0f, bY + 7.0f, 9.2f, Color4(1.0f, 0.88f, 0.35f));

            auto featured = g_skins.getHourlyFeaturedSkinIndices(SkinManager::getCurrentHourBucket());
            float spAreaW = std::max(320.0f, bW - 430.0f);
            float spW = std::min(138.0f, (spAreaW - 4.0f * 6.0f) / 5.0f);
            for (size_t k = 0; k < featured.size() && k < 5; k++) {
                const auto& fs = g_skins.skins[featured[k]];
                float sx = bX + 12.0f + (float)k * (spW + 6.0f);
                float sy = bY + 26.0f;
                Color4 rc = fs.getRarityColor();
                UIRenderer::drawRect(sx, sy, spW, 28.0f, Color4(rc.r * 0.16f, rc.g * 0.16f, rc.b * 0.16f, 0.95f), true, rc);
                std::string shortNm = fs.name.size() > 14 ? (fs.name.substr(0, 12) + "..") : fs.name;
                UIRenderer::drawStringCentered("[" + fs.getRarityString().substr(0, 3) + "] " + shortNm,
                                               sx + spW * 0.5f, sy + 8.0f, 7.2f, rc);
            }
            UIRenderer::drawString("RATES (HARDER BY RARITY):  COMMON 62.0%  |  RARE 25.0%  |  EPIC 10.0%  |  LEGENDARY 2.5%  |  MYTHIC 0.5%",
                                   bX + 12.0f, bY + 62.0f, 8.0f, Color4(0.78f, 0.90f, 1.0f));

            float gBtnW = 128.0f, gBtnH = 34.0f, gBtnY = bY + 38.0f;
            float gxFree = bX + bW - (gBtnW * 3.0f + 22.0f);
            float gx1    = gxFree + gBtnW + 8.0f;
            float gx10   = gx1 + gBtnW + 8.0f;
            bool freeReady = upgrades.isFreeHourlySkinGachaReady();
            UIRenderer::drawRect(gxFree, gBtnY, gBtnW, gBtnH,
                                 freeReady ? Color4(0.14f, 0.44f, 0.24f, 0.96f) : Color4(0.16f, 0.18f, 0.24f, 0.90f),
                                 true, freeReady ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.42f, 0.48f, 0.58f));
            char freeBuf[40];
            if (freeReady) std::snprintf(freeBuf, sizeof(freeBuf), "FREE 1x HOUR");
            else           std::snprintf(freeBuf, sizeof(freeBuf), "WAIT %02d:%02d", mm, ss);
            UIRenderer::drawStringCentered(freeBuf, gxFree + gBtnW * 0.5f, gBtnY + 10.0f, 8.6f,
                                           freeReady ? Color4(0.85f, 1.0f, 0.88f) : Color4(0.65f, 0.72f, 0.82f));

            bool can1 = treasury >= UpgradeManager::GetSkinGachaCostCoins(1);
            UIRenderer::drawRect(gx1, gBtnY, gBtnW, gBtnH,
                                 can1 ? Color4(0.20f, 0.34f, 0.56f, 0.96f) : Color4(0.22f, 0.14f, 0.16f, 0.90f),
                                 true, can1 ? Color4(0.48f, 0.88f, 1.0f) : Color4(0.75f, 0.35f, 0.35f));
            UIRenderer::drawStringCentered("ROLL x1 (300C)", gx1 + gBtnW * 0.5f, gBtnY + 10.0f, 8.6f, Color4(1, 1, 1));

            bool can10 = treasury >= UpgradeManager::GetSkinGachaCostCoins(10);
            UIRenderer::drawRect(gx10, gBtnY, gBtnW, gBtnH,
                                 can10 ? Color4(0.44f, 0.18f, 0.52f, 0.96f) : Color4(0.22f, 0.14f, 0.16f, 0.90f),
                                 true, can10 ? Color4(0.95f, 0.58f, 1.0f) : Color4(0.75f, 0.35f, 0.35f));
            UIRenderer::drawStringCentered("ROLL x10 (2,800C)", gx10 + gBtnW * 0.5f, gBtnY + 10.0f, 8.2f, Color4(1.0f, 0.92f, 0.45f));

            // Boutique Toolbar (y=228..250): ALL/OWNED/UNOWNED + Rarity Sort + [EQUIP BEST SKINS]
            float tbY = 228.0f, tbH = 22.0f, fW = 96.0f;
            static const char* kOwnLbl[3] = { "ALL SKINS", "OWNED", "UNOWNED" };
            for (int of = 0; of < 3; of++) {
                float ox = 60.0f + (float)of * (fW + 6.0f);
                bool aOf = (skinOwnedFilter == of);
                UIRenderer::drawRect(ox, tbY, fW, tbH,
                                     aOf ? Color4(0.22f, 0.44f, 0.62f, 0.96f) : Color4(0.11f, 0.14f, 0.20f, 0.92f),
                                     true, aOf ? Color4(0.45f, 0.95f, 1.0f) : Color4(0.30f, 0.36f, 0.46f));
                UIRenderer::drawStringCentered(kOwnLbl[of], ox + fW * 0.5f, tbY + 5.0f, 7.6f, aOf ? Color4(1, 1, 0.68f) : Color4(0.80f, 0.86f, 0.94f));
            }
            float sortX = 60.0f + 3.0f * (fW + 6.0f) + 12.0f;
            UIRenderer::drawRect(sortX, tbY, 148.0f, tbH,
                                 skinRaritySort ? Color4(0.36f, 0.24f, 0.52f, 0.96f) : Color4(0.11f, 0.14f, 0.20f, 0.92f),
                                 true, skinRaritySort ? Color4(0.88f, 0.56f, 1.0f) : Color4(0.32f, 0.38f, 0.48f));
            UIRenderer::drawStringCentered(skinRaritySort ? "SORT: RARITY" : "SORT: CATALOG",
                                           sortX + 74.0f, tbY + 5.0f, 7.6f, skinRaritySort ? Color4(1, 0.92f, 0.55f) : Color4(0.82f, 0.88f, 0.94f));

            float eqBestX = (float)screenW - 60.0f - 178.0f;
            UIRenderer::drawRect(eqBestX, tbY, 178.0f, tbH, Color4(0.15f, 0.42f, 0.24f, 0.96f), true, Color4(0.45f, 1.0f, 0.58f));
            UIRenderer::drawStringCentered("EQUIP BEST SKINS", eqBestX + 89.0f, tbY + 5.0f, 7.8f, Color4(0.88f, 1.0f, 0.90f));
        }

        std::vector<size_t> filtered = getFilteredIndices();
        if (selectedSkinIndex >= (int)filtered.size()) selectedSkinIndex = 0;

        float panelTopY = (!showMilestoneTab) ? 256.0f : 122.0f;

        // --- LEFT PANEL: 3D ROTATING PREVIEW & DETAILS ---
        float leftX = 60.0f;
        float leftY = panelTopY;
        float leftW = screenW * 0.32f;
        float leftH = screenH - leftY - 26.0f;

        UIRenderer::drawRect(leftX, leftY, leftW, leftH, Color4(0.09f, 0.12f, 0.17f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
        UIRenderer::drawString("3D HERALDIC & VFX INSPECTION", leftX + 20, leftY + 14, 13.5f, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawRect(leftX + 20, leftY + 35, leftW - 40, 1.5f, Color4(0.96f, 0.77f, 0.24f, 0.4f));

        if (!filtered.empty()) {
            const auto& selSkin = g_skins.skins[filtered[selectedSkinIndex]];

            // Draw High-Detail 3D Model + Live VFX in Viewport
            render3DPreview(leftX + 20, leftY + 44, leftW - 40, leftH * 0.48f, selSkin, screenW, screenH);

            // Skin Details underneath 3D viewport
            float infoY = leftY + 44 + leftH * 0.48f + 14.0f;
            UIRenderer::drawString(selSkin.name, leftX + 20, infoY, 15, Color4(1, 1, 1));

            // Rarity Badge + Status
            Color4 rCol = selSkin.getRarityColor();
            UIRenderer::drawRect(leftX + 20, infoY + 22, 92, 20, Color4(rCol.r * 0.2f, rCol.g * 0.2f, rCol.b * 0.2f, 0.9f), true, rCol);
            UIRenderer::drawString(selSkin.getRarityString(), leftX + 28, infoY + 26, 9.8f, rCol);

            std::string statusStr = selSkin.isEquipped ? "[EQUIPPED]" : (selSkin.isOwned ? "[OWNED]" : ("[" + formatCurrency(selSkin.cost) + " COINS]"));
            Color4 statusCol = selSkin.isEquipped ? Color4(0.3f, 1.0f, 0.45f) : (selSkin.isOwned ? Color4(0.4f, 0.8f, 1.0f) : Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawString(statusStr, leftX + 120, infoY + 26, 10.5f, statusCol);

            // VFX Badge
            Color4 vfxCol = (selSkin.vfxStyle == SkinVfxStyle::Clean) ? Color4(0.75f, 0.80f, 0.88f) : Color4(0.55f, 0.96f, 1.0f);
            UIRenderer::drawString("AURA VFX: " + std::string(GetVfxStyleName(selSkin.vfxStyle)), leftX + 20, infoY + 48, 10.0f, vfxCol);

            UIRenderer::drawString(selSkin.description, leftX + 20, infoY + 66, 10.0f, Color4(0.8f, 0.85f, 0.92f));

            // Color Palette Swatches
            float swY = infoY + 94.0f;
            UIRenderer::drawString("PALETTE:", leftX + 20, swY, 10.0f, Color4(0.6f, 0.7f, 0.8f));
            UIRenderer::drawRect(leftX + 95,  swY - 2, 22, 16, selSkin.primaryColor,   true, Color4(1, 1, 1, 0.5f));
            UIRenderer::drawRect(leftX + 125, swY - 2, 22, 16, selSkin.secondaryColor, true, Color4(1, 1, 1, 0.5f));
            UIRenderer::drawRect(leftX + 155, swY - 2, 22, 16, selSkin.accentColor,    true, Color4(1, 1, 1, 0.5f));
            if (selSkin.category == SkinCategory::Weapon) {
                UIRenderer::drawString(std::string(GetWeaponGroupName(selSkin.weaponGroup)) + " #" + std::to_string(selSkin.variantIndex + 1) + "/28",
                                       leftX + 190, swY, 9.2f, Color4(0.96f, 0.77f, 0.24f));
            } else if (selSkin.category == SkinCategory::Armor) {
                UIRenderer::drawString("ARMOR SET #" + std::to_string(selSkin.variantIndex + 1) + "/16", leftX + 190, swY, 9.2f, Color4(0.55f, 0.92f, 1.0f));
            } else if (selSkin.category == SkinCategory::CastleWall) {
                UIRenderer::drawString("CITADEL #" + std::to_string(selSkin.variantIndex + 1) + "/16", leftX + 190, swY, 9.2f, Color4(0.96f, 0.77f, 0.24f));
            }
        }

        // --- RIGHT PANEL: SKIN CATALOG ---
        float rightX = screenW * 0.40f;
        float rightY = panelTopY;
        float rightW = screenW * 0.57f;
        float cardH = 74.0f;
        float cardGap = 9.0f;

        int maxVisibleCards = std::max(1, (int)((screenH - rightY - 36.0f) / (cardH + cardGap)));
        if (scrollOffset > (int)filtered.size() - maxVisibleCards) {
            scrollOffset = std::max(0, (int)filtered.size() - maxVisibleCards);
        }

        for (int row = 0; row < maxVisibleCards && (row + scrollOffset) < (int)filtered.size(); row++) {
            int actualIdx = row + scrollOffset;
            size_t idx = filtered[actualIdx];
            float cy = rightY + row * (cardH + cardGap);
            const auto& item = g_skins.skins[idx];
            bool isSelected = (actualIdx == selectedSkinIndex);
            bool canAfford = (treasury >= item.cost);
            int resaleVal = g_skins.getResaleValue(item.cost);

            Color4 borderCol = isSelected ? Color4(0.3f, 1.0f, 0.5f, 0.95f)
                                          : (item.isEquipped ? Color4(0.96f, 0.77f, 0.24f, 0.9f) : Color4(0.25f, 0.30f, 0.40f, 0.7f));
            UIRenderer::drawRect(rightX, cy, rightW, cardH, Color4(0.10f, 0.13f, 0.18f, 0.95f), true, borderCol);

            // Triple Palette Pip
            UIRenderer::drawRect(rightX + 12, cy + 12, 12, 50, item.primaryColor, true, item.accentColor);
            UIRenderer::drawRect(rightX + 26, cy + 12, 5,  50, item.secondaryColor, false, item.secondaryColor);

            // Name & Unified Category Prefix
            std::string catPrefix = (item.category == SkinCategory::Armor) ? "[ARMOR] "
                                  : ((item.category == SkinCategory::CastleWall) ? "[CITADEL] "
                                  : ((item.category == SkinCategory::Weapon) ? ("[" + std::string(GetWeaponGroupName(item.weaponGroup)).substr(0, 5) + "] ") : ""));
            std::string cardTitle = catPrefix + item.name;
            UIRenderer::drawString(cardTitle, rightX + 40, cy + 11, 12.2f, item.isEquipped ? Color4(0.96f, 0.77f, 0.24f) : Color4(1, 1, 1));

            // Rarity + VFX Tag
            Color4 rCol = item.getRarityColor();
            UIRenderer::drawString("[" + item.getRarityString() + "]", rightX + 300, cy + 12, 10.5f, rCol);
            if (item.vfxStyle != SkinVfxStyle::Clean) {
                UIRenderer::drawString(GetVfxStyleName(item.vfxStyle), rightX + 392, cy + 12, 9.5f, Color4(0.55f, 0.95f, 1.0f));
            }

            // Status / Price + Milestone Stock Badge
            bool isStocked = g_skins.isMilestoneStocked(item, upgrades.maxUnlockedStage);
            std::string priceStr = (item.cost == 0) ? "[BASE ISSUE]" : ("PRICE: " + formatCurrency(item.cost) + " COINS");
            if (item.milestoneStage > 0) {
                std::string msCode = FormatStageCode(item.milestoneStage);
                priceStr += isStocked ? (" | [MILESTONE " + msCode + " STOCKED]") : (" | [CLEARING " + msCode + " ADDS TO SHOP]");
            } else if (item.isOwned && item.cost > 0) {
                priceStr += " | Buyback: +" + formatCurrency(resaleVal) + " COINS";
            }
            Color4 stLineCol = !isStocked ? Color4(1.0f, 0.48f, 0.42f) : (item.isEquipped ? Color4(0.3f, 1.0f, 0.45f) : Color4(1.0f, 0.85f, 0.3f));
            UIRenderer::drawString(priceStr, rightX + 40, cy + 31, 10.2f, stLineCol);

            // Short Description
            UIRenderer::drawString(item.description, rightX + 40, cy + 49, 9.8f, Color4(0.75f, 0.8f, 0.88f));

            // Action Buttons
            if (!item.isOwned) {
                float btnW = 132.0f, btnH = 32.0f;
                float btnX = rightX + rightW - btnW - 14.0f;
                float btnY = cy + 21.0f;
                if (!isStocked) {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.24f, 0.14f, 0.16f, 0.90f), true, Color4(0.95f, 0.42f, 0.38f));
                    UIRenderer::drawString("STAGE " + FormatStageCode(item.milestoneStage) + " LOCK", btnX + 12, btnY + 9, 9.8f, Color4(1.0f, 0.65f, 0.55f));
                } else {
                    Color4 btnBg = canAfford ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.22f, 0.24f, 0.28f, 0.85f);
                    Color4 textCol = canAfford ? Color4(0.08f, 0.08f, 0.08f) : Color4(0.55f, 0.55f, 0.6f);
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, btnBg, true, canAfford ? Color4(1, 1, 1) : Color4(0.4f, 0.4f, 0.45f));
                    UIRenderer::drawString(canAfford ? ("BUY: " + formatCurrency(item.cost)) : ("NEED: " + formatCurrency(item.cost)), btnX + 12, btnY + 9, 10.5f, textCol);
                }
            } else if (item.cost == 0) {
                float btnW = 120.0f, btnH = 32.0f;
                float btnX = rightX + rightW - btnW - 14.0f;
                float btnY = cy + 21.0f;
                if (item.isEquipped) {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.15f, 0.35f, 0.20f, 0.95f), true, Color4(0.3f, 1.0f, 0.45f));
                    UIRenderer::drawString("EQUIPPED", btnX + 28, btnY + 9, 11, Color4(0.3f, 1.0f, 0.45f));
                } else {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.18f, 0.28f, 0.45f, 0.95f), true, Color4(0.4f, 0.8f, 1.0f));
                    UIRenderer::drawString("EQUIP", btnX + 40, btnY + 9, 11, Color4(0.5f, 0.9f, 1.0f));
                }
            } else {
                float b1W = 75.0f, b1H = 32.0f;
                float b1X = rightX + rightW - 190.0f;
                float b1Y = cy + 21.0f;

                float b2W = 100.0f, b2H = 32.0f;
                float b2X = b1X + b1W + 8.0f;
                float b2Y = cy + 21.0f;

                if (item.isEquipped) {
                    UIRenderer::drawRect(b1X, b1Y, b1W, b1H, Color4(0.15f, 0.35f, 0.20f, 0.95f), true, Color4(0.3f, 1.0f, 0.45f));
                    UIRenderer::drawString("EQUIPPED", b1X + 8, b1Y + 9, 10.5f, Color4(0.3f, 1.0f, 0.45f));
                } else {
                    UIRenderer::drawRect(b1X, b1Y, b1W, b1H, Color4(0.18f, 0.28f, 0.45f, 0.95f), true, Color4(0.4f, 0.8f, 1.0f));
                    UIRenderer::drawString("EQUIP", b1X + 18, b1Y + 9, 11, Color4(0.5f, 0.9f, 1.0f));
                }

                UIRenderer::drawRect(b2X, b2Y, b2W, b2H, Color4(0.36f, 0.16f, 0.08f, 0.95f), true, Color4(1.0f, 0.65f, 0.2f));
                UIRenderer::drawString("SELL: +" + formatCurrency(resaleVal), b2X + 8, b2Y + 9, 10.5f, Color4(1.0f, 0.88f, 0.25f));
            }
        }

        // Scroll Indicator Footer
        if ((int)filtered.size() > maxVisibleCards) {
            std::string scrollNote = "Showing " + std::to_string(scrollOffset + 1) + "-"
                + std::to_string(std::min((int)filtered.size(), scrollOffset + maxVisibleCards))
                + " of " + std::to_string(filtered.size()) + "  [MOUSE WHEEL TO SCROLL ALL SKINS]";
            UIRenderer::drawString(scrollNote, rightX + 10, screenH - 22.0f, 10.0f, Color4(0.75f, 0.88f, 1.0f));
        }

        if (skinGachaModalOpen) {
            renderSkinGachaModal(screenW, screenH);
        }
    }

private:
    void renderSkinGachaModal(int screenW, int screenH) {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.01f, 0.015f, 0.03f, 0.84f));
        float mw = std::min((float)screenW - 40.0f, 1020.0f);
        float mh = std::min((float)screenH - 40.0f, 560.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        Color4 rimCol = Color4(0.88f, 0.56f, 1.00f);
        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.06f, 0.07f, 0.13f, 0.98f), true, rimCol);
        UIRenderer::drawStringCentered("HOURLY SKIN GACHA REVEAL  -  x" + std::to_string(skinGachaDrops.size()) + " PULLS",
                                       mx0 + mw * 0.5f, my0 + 16.0f, 14.0f, Color4(1.0f, 0.90f, 0.34f));

        if (skinGachaAnimTimer < 0.75f) {
            float prog = skinGachaAnimTimer / 0.75f;
            float cx = mx0 + mw * 0.5f, cy = my0 + mh * 0.44f;
            drawChestArt(cx + std::sin(skinGachaAnimTimer * 44.0f) * 6.0f * (1.0f - prog), cy, 180.0f, 130.0f, 2, prog, animClock);
            UIRenderer::drawStringCentered("FORGING RANDOM COSMETIC SKINS...", cx, my0 + mh - 96.0f, 11.5f, Color4(0.88f, 0.72f, 1.0f));
            float skW = 190.0f, skH = 38.0f, skX = mx0 + (mw - skW) * 0.5f, skY = my0 + mh - 54.0f;
            UIRenderer::drawRect(skX, skY, skW, skH, Color4(0.18f, 0.28f, 0.44f, 0.96f), true, Color4(0.55f, 0.88f, 1.0f));
            UIRenderer::drawStringCentered("SKIP ANIMATION", skX + skW * 0.5f, skY + 11.0f, 10.5f, Color4(1, 1, 1));
            return;
        }

        int cnt = (int)skinGachaDrops.size();
        int cols = (cnt == 1) ? 1 : 5;
        int rows = std::max(1, (cnt + cols - 1) / cols);
        float gap = 14.0f;
        float cardW = (cnt == 1) ? 230.0f : std::min(176.0f, (mw - 60.0f - (float)(cols - 1) * gap) / (float)cols);
        float cardH = (cnt == 1) ? 285.0f : std::min(160.0f, (mh - 190.0f - (float)(rows - 1) * gap) / (float)rows);
        float startX = mx0 + (mw - ((float)cols * cardW + (float)(cols - 1) * gap)) * 0.5f;
        float gridTopY = my0 + 62.0f;

        for (int i = 0; i < cnt; i++) {
            int r = i / cols, c = i % cols;
            float cx = startX + (float)c * (cardW + gap);
            float cy = gridTopY + (float)r * (cardH + gap);
            const auto& dr = skinGachaDrops[i];
            if (dr.skinIndex < 0 || dr.skinIndex >= (int)g_skins.skins.size()) continue;
            const auto& sk = g_skins.skins[dr.skinIndex];
            bool rev = (i < (int)skinGachaRevealed.size()) && (skinGachaRevealed[i] != 0);
            float animP = (rev && i < (int)skinGachaFlipAnim.size()) ? skinGachaFlipAnim[i] : 0.0f;
            float scaleX = rev ? std::max(0.08f, std::fabs(std::cos(animP * 3.14159265f))) : 1.0f;
            float wNow = cardW * scaleX;
            float xNow = cx + (cardW - wNow) * 0.5f;
            Color4 rc = sk.getRarityColor();

            if (!rev || animP < 0.5f) {
                UIRenderer::drawRect(xNow, cy, wNow, cardH, Color4(0.08f, 0.09f, 0.16f, 0.98f), true, rc);
                if (wNow > 36.0f) {
                    UIRenderer::drawStringCentered("?", cx + cardW * 0.5f, cy + cardH * 0.34f, 18.0f, rc);
                    UIRenderer::drawStringCentered("CLICK FLIP", cx + cardW * 0.5f, cy + cardH * 0.60f, 8.2f, rc);
                }
            } else {
                UIRenderer::drawRect(xNow, cy, wNow, cardH, Color4(0.06f + rc.r * 0.15f, 0.07f + rc.g * 0.15f, 0.10f + rc.b * 0.15f, 0.98f), true, rc);
                if (sk.rarity >= ItemRarity::Legendary) {
                    UIRenderer::drawRect(xNow + 2.0f, cy + 2.0f, wNow - 4.0f, cardH - 4.0f, Color4(0, 0, 0, 0), true,
                                         sk.rarity == ItemRarity::Mythic ? GetGearRarityColor(static_cast<uint8_t>(GearRarity::LR), animClock, i * 0.4f) : rc);
                }
                if (wNow > 44.0f) {
                    UIRenderer::drawStringCentered(sk.getRarityString(), cx + cardW * 0.5f, cy + 10.0f, 8.4f, rc);
                    // Triple palette swatch bar
                    UIRenderer::drawRect(cx + cardW * 0.5f - 28.0f, cy + 32.0f, 56.0f, 18.0f, sk.primaryColor, true, sk.accentColor);
                    UIRenderer::drawRect(cx + cardW * 0.5f - 10.0f, cy + 32.0f, 20.0f, 18.0f, sk.secondaryColor, false, sk.secondaryColor);
                    std::string catNm = (sk.category == SkinCategory::Armor) ? "ARMOR"
                                      : ((sk.category == SkinCategory::CastleWall) ? "CITADEL" : GetWeaponGroupName(sk.weaponGroup));
                    UIRenderer::drawStringCentered(catNm, cx + cardW * 0.5f, cy + 58.0f, 7.6f, Color4(0.75f, 0.88f, 1.0f));
                    std::string disp = sk.name.size() > 21 ? (sk.name.substr(0, 19) + "..") : sk.name;
                    UIRenderer::drawStringCentered(disp, cx + cardW * 0.5f, cy + 80.0f, 8.0f, Color4(1, 1, 1));
                    UIRenderer::drawStringCentered(dr.isDuplicate ? ("DUPE +" + std::to_string(dr.coinRebate) + "C") : "NEW UNLOCK!",
                                                   cx + cardW * 0.5f, cy + cardH - 28.0f, 8.2f,
                                                   dr.isDuplicate ? Color4(1.0f, 0.85f, 0.30f) : Color4(0.42f, 1.0f, 0.58f));
                }
            }
        }

        if (skinGachaInspectIdx >= 0 && skinGachaInspectIdx < cnt && skinGachaRevealed[skinGachaInspectIdx]) {
            const auto& sk = g_skins.skins[skinGachaDrops[skinGachaInspectIdx].skinIndex];
            UIRenderer::drawStringCentered(sk.name + "  [" + sk.getRarityString() + "]  -  " + sk.description,
                                           mx0 + mw * 0.5f, my0 + mh - 92.0f, 9.0f, sk.getRarityColor());
        }

        float btnY = my0 + mh - 50.0f, btnH = 36.0f, btnW = 200.0f;
        float flipAllX = mx0 + mw * 0.5f - btnW - 14.0f;
        float claimX   = mx0 + mw * 0.5f + 14.0f;
        UIRenderer::drawRect(flipAllX, btnY, btnW, btnH, Color4(0.18f, 0.28f, 0.48f, 0.96f), true, Color4(0.45f, 0.85f, 1.0f));
        UIRenderer::drawStringCentered("FLIP ALL / SKIP", flipAllX + btnW * 0.5f, btnY + 10.0f, 10.5f, Color4(1, 1, 1));
        UIRenderer::drawRect(claimX, btnY, btnW, btnH, Color4(0.14f, 0.42f, 0.24f, 0.96f), true, Color4(0.42f, 1.0f, 0.58f));
        UIRenderer::drawStringCentered("CLAIM SKINS", claimX + btnW * 0.5f, btnY + 10.0f, 10.5f, Color4(0.78f, 1.0f, 0.82f));
    }
    static std::string findUnitShortLabel(const std::vector<std::pair<UnitType, std::string>>& soldiers, int unitIdx) {
        if (unitIdx < 0) return "";
        for (const auto& p : soldiers) {
            if ((int)p.first == unitIdx) return p.second;
        }
        return "Unit #" + std::to_string(unitIdx);
    }

    void drawRarityBorderRect(float x, float y, float w, float h, uint8_t rarity, float phase, bool extraThick = false) const {
        Color4 rCol = GetGearRarityColor(rarity, animClock, phase);
        Color4 bg   = GetGearRarityFillBg(rarity, animClock);
        UIRenderer::drawRect(x, y, w, h, bg, true, rCol);
        if (extraThick || rarity >= static_cast<uint8_t>(GearRarity::SSRMinus)) {
            Color4 outer = GetGearRarityColor(rarity, animClock, phase + 0.9f);
            UIRenderer::drawRect(x + 1.5f, y + 1.5f, w - 3.0f, h - 3.0f, Color4(0, 0, 0, 0), true, outer);
        }
        if (rarity == static_cast<uint8_t>(GearRarity::LR)) {
            Color4 inner = GetGearRarityColor(rarity, animClock, phase + 2.2f);
            UIRenderer::drawRect(x + 3.0f, y + 3.0f, w - 6.0f, h - 6.0f, Color4(0, 0, 0, 0), true, inner);
        }
    }

    static const char* getGearSetShortTag(uint8_t setId) {
        switch (setId) {
            case 1: return "VRD";
            case 2: return "SAP";
            case 3: return "ARC";
            case 4: return "VLK";
            case 5: return "SOL";
            case 6: return "PRS";
            default: return "STD";
        }
    }

    static Color4 getGearSetAccentColor(uint8_t setId, float animT = 0.0f) {
        switch (setId) {
            case 1: return Color4(0.28f, 0.94f, 0.48f, 1.0f); // Verdant Vanguard (Leaf Emerald)
            case 2: return Color4(0.28f, 0.72f, 1.00f, 1.0f); // Sapphire Bastion (Cobalt Ice)
            case 3: return Color4(0.76f, 0.40f, 1.00f, 1.0f); // Amethyst Arcanum (Void Violet)
            case 4: return Color4(0.98f, 0.24f, 0.34f, 1.0f); // Crimson Valkyrie (Dragon Blood)
            case 5: return Color4(1.00f, 0.84f, 0.22f, 1.0f); // Solar Imperial (Sun Gold)
            case 6: {
                float r = 0.58f + 0.42f * std::sin(animT * 4.5f);
                float g = 0.58f + 0.42f * std::sin(animT * 4.5f + 2.094f);
                float b = 0.58f + 0.42f * std::sin(animT * 4.5f + 4.188f);
                return Color4(r, g, b, 1.0f);
            }
            default: return Color4(0.68f, 0.74f, 0.84f, 1.0f); // Standard Steel
        }
    }

    static void drawGearSetModelEmblem(float cx, float cy, float sz, uint8_t slot, uint8_t weaponKind, uint8_t setId, const Color4& rarCol) {
        glDisable(GL_TEXTURE_2D);
        Color4 kitCol = (setId == 0) ? rarCol : getGearSetAccentColor(setId);
        Color4 trimCol(std::min(1.0f, kitCol.r * 0.65f + 0.35f),
                       std::min(1.0f, kitCol.g * 0.65f + 0.35f),
                       std::min(1.0f, kitCol.b * 0.65f + 0.35f), 0.98f);
        float s = sz * 0.44f;

        // Distinct Kit Aura / Silhouette Backing so every Set Kit reads at a glance!
        if (setId == 5 || setId == 6) { // Solar Halo / Prismatic Chrono Ring
            glColor4f(kitCol.r, kitCol.g, kitCol.b, 0.45f);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            for (int k = 0; k < 16; k++) {
                float a = k * 6.28318f / 16.0f;
                glVertex2f(cx + std::cos(a) * s * 1.02f, cy + std::sin(a) * s * 1.02f);
            }
            glEnd();
            glLineWidth(1.0f);
        } else if (setId == 4) { // Crimson Valkyrie Twin Wings
            glColor4f(kitCol.r, kitCol.g, kitCol.b, 0.75f);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - s * 0.35f, cy); glVertex2f(cx - s * 1.15f, cy - s * 0.85f); glVertex2f(cx - s * 0.85f, cy + s * 0.40f);
            glVertex2f(cx + s * 0.35f, cy); glVertex2f(cx + s * 1.15f, cy - s * 0.85f); glVertex2f(cx + s * 0.85f, cy + s * 0.40f);
            glEnd();
        } else if (setId == 2) { // Sapphire Bastion Heavy Shield Frame
            UIRenderer::drawRect(cx - s * 0.96f, cy - s * 0.92f, s * 1.92f, s * 1.84f, Color4(kitCol.r * 0.16f, kitCol.g * 0.24f, kitCol.b * 0.34f, 0.72f), true, kitCol);
        } else if (setId == 3) { // Amethyst Arcanum Floating Diamond Rune
            glColor4f(kitCol.r, kitCol.g, kitCol.b, 0.65f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(cx, cy - s * 1.08f); glVertex2f(cx + s * 1.02f, cy);
            glVertex2f(cx, cy + s * 1.08f); glVertex2f(cx - s * 1.02f, cy);
            glEnd();
        }

        Color4 bodyCol(kitCol.r * 0.72f + rarCol.r * 0.28f,
                       kitCol.g * 0.72f + rarCol.g * 0.28f,
                       kitCol.b * 0.72f + rarCol.b * 0.28f, 1.0f);
        glColor4f(bodyCol.r, bodyCol.g, bodyCol.b, 1.0f);

        switch (static_cast<GearSlot>(slot)) {
            case GearSlot::Helmet: {
                glBegin(GL_POLYGON);
                glVertex2f(cx - s * 0.82f, cy + s * 0.72f);
                glVertex2f(cx - s * 0.88f, cy - s * 0.22f);
                glVertex2f(cx - s * 0.34f, cy - s * 0.80f);
                glVertex2f(cx + s * 0.34f, cy - s * 0.80f);
                glVertex2f(cx + s * 0.88f, cy - s * 0.22f);
                glVertex2f(cx + s * 0.82f, cy + s * 0.72f);
                glVertex2f(cx + s * 0.28f, cy + s * 0.34f);
                glVertex2f(cx - s * 0.28f, cy + s * 0.34f);
                glEnd();
                if (setId == 4) { // Dragon Horns
                    glColor4f(trimCol.r, trimCol.g, trimCol.b, 1.0f);
                    glBegin(GL_TRIANGLES);
                    glVertex2f(cx - s * 0.65f, cy - s * 0.45f); glVertex2f(cx - s * 1.10f, cy - s * 1.15f); glVertex2f(cx - s * 0.30f, cy - s * 0.75f);
                    glVertex2f(cx + s * 0.65f, cy - s * 0.45f); glVertex2f(cx + s * 1.10f, cy - s * 1.15f); glVertex2f(cx + s * 0.30f, cy - s * 0.75f);
                    glEnd();
                } else if (setId == 5 || setId == 6) { // Crown Spikes
                    UIRenderer::drawRect(cx - s * 0.55f, cy - s * 1.02f, s * 0.22f, s * 0.36f, trimCol);
                    UIRenderer::drawRect(cx - s * 0.12f, cy - s * 1.15f, s * 0.24f, s * 0.48f, trimCol);
                    UIRenderer::drawRect(cx + s * 0.33f, cy - s * 1.02f, s * 0.22f, s * 0.36f, trimCol);
                } else if (setId == 3) { // Arcanum Floating Crystal
                    UIRenderer::drawRect(cx - s * 0.16f, cy - s * 1.18f, s * 0.32f, s * 0.32f, trimCol);
                } else {
                    UIRenderer::drawRect(cx - s * 0.14f, cy - s * 1.04f, s * 0.28f, s * 0.52f, trimCol);
                }
                UIRenderer::drawRect(cx - s * 0.45f, cy - s * 0.08f, s * 0.90f, s * 0.18f, Color4(0.06f, 0.08f, 0.12f, 0.92f));
                break;
            }
            case GearSlot::Chestplate: {
                glBegin(GL_POLYGON);
                glVertex2f(cx - s * 0.96f, cy - s * 0.70f);
                glVertex2f(cx - s * 0.35f, cy - s * 0.88f);
                glVertex2f(cx,             cy - s * 0.46f);
                glVertex2f(cx + s * 0.35f, cy - s * 0.88f);
                glVertex2f(cx + s * 0.96f, cy - s * 0.70f);
                glVertex2f(cx + s * 0.70f, cy + s * 0.84f);
                glVertex2f(cx,             cy + s * 0.95f);
                glVertex2f(cx - s * 0.70f, cy + s * 0.84f);
                glEnd();
                if (setId == 2) { // Heavy Tower Pauldrons
                    UIRenderer::drawRect(cx - s * 1.10f, cy - s * 0.82f, s * 0.44f, s * 0.54f, trimCol);
                    UIRenderer::drawRect(cx + s * 0.66f, cy - s * 0.82f, s * 0.44f, s * 0.54f, trimCol);
                } else if (setId == 3 || setId == 5 || setId == 6) { // Chest Core Gem
                    UIRenderer::drawRect(cx - s * 0.22f, cy - s * 0.22f, s * 0.44f, s * 0.44f, trimCol);
                } else {
                    UIRenderer::drawRect(cx - s * 0.45f, cy - s * 0.10f, s * 0.90f, s * 0.18f, Color4(0.08f, 0.10f, 0.14f, 0.88f));
                }
                break;
            }
            case GearSlot::Gauntlets: {
                UIRenderer::drawRect(cx - s * 0.64f, cy - s * 0.18f, s * 1.12f, s * 0.92f, bodyCol);
                UIRenderer::drawRect(cx - s * 0.64f, cy - s * 0.74f, s * 0.24f, s * 0.54f, trimCol);
                UIRenderer::drawRect(cx - s * 0.26f, cy - s * 0.88f, s * 0.24f, s * 0.68f, trimCol);
                UIRenderer::drawRect(cx + s * 0.12f, cy - s * 0.82f, s * 0.24f, s * 0.62f, trimCol);
                UIRenderer::drawRect(cx + s * 0.50f, cy + s * 0.05f, s * 0.36f, s * 0.36f, bodyCol);
                if (setId == 4) UIRenderer::drawRect(cx - s * 0.64f, cy + s * 0.45f, s * 1.12f, s * 0.22f, Color4(1.0f, 0.85f, 0.3f));
                break;
            }
            case GearSlot::Weapon: {
                if (weaponKind == static_cast<uint8_t>(GearWeaponKind::Staff)) {
                    UIRenderer::drawRect(cx - s * 0.10f, cy - s * 0.35f, s * 0.20f, s * 1.25f, bodyCol);
                    UIRenderer::drawRect(cx - s * 0.38f, cy - s * 0.95f, s * 0.76f, s * 0.55f, trimCol);
                } else if (weaponKind == static_cast<uint8_t>(GearWeaponKind::Bow)) {
                    glLineWidth(3.0f);
                    glBegin(GL_LINE_STRIP);
                    glVertex2f(cx - s * 0.30f, cy - s * 0.88f);
                    glVertex2f(cx + s * 0.62f, cy);
                    glVertex2f(cx - s * 0.30f, cy + s * 0.88f);
                    glEnd();
                    glLineWidth(1.4f);
                    glColor4f(trimCol.r, trimCol.g, trimCol.b, 1.0f);
                    glBegin(GL_LINES);
                    glVertex2f(cx - s * 0.30f, cy - s * 0.88f);
                    glVertex2f(cx - s * 0.30f, cy + s * 0.88f);
                    glEnd();
                    glLineWidth(1.0f);
                } else if (weaponKind == static_cast<uint8_t>(GearWeaponKind::Pickaxe)) {
                    UIRenderer::drawRect(cx - s * 0.10f, cy - s * 0.40f, s * 0.20f, s * 1.28f, trimCol);
                    UIRenderer::drawRect(cx - s * 0.78f, cy - s * 0.80f, s * 1.56f, s * 0.44f, bodyCol);
                } else if (weaponKind == static_cast<uint8_t>(GearWeaponKind::Polearm)) {
                    UIRenderer::drawRect(cx - s * 0.08f, cy - s * 0.25f, s * 0.16f, s * 1.15f, trimCol);
                    glBegin(GL_TRIANGLES);
                    glVertex2f(cx, cy - s * 1.02f); glVertex2f(cx - s * 0.36f, cy - s * 0.20f); glVertex2f(cx + s * 0.36f, cy - s * 0.20f);
                    glEnd();
                } else {
                    glBegin(GL_TRIANGLES);
                    glVertex2f(cx + s * 0.88f, cy - s * 0.88f);
                    glVertex2f(cx - s * 0.45f, cy + s * 0.25f);
                    glVertex2f(cx - s * 0.15f, cy + s * 0.55f);
                    glEnd();
                    glLineWidth(2.6f);
                    glColor4f(trimCol.r, trimCol.g, trimCol.b, 1.0f);
                    glBegin(GL_LINES);
                    glVertex2f(cx - s * 0.65f, cy - s * 0.05f);
                    glVertex2f(cx + s * 0.05f, cy + s * 0.65f);
                    glVertex2f(cx - s * 0.38f, cy + s * 0.44f);
                    glVertex2f(cx - s * 0.75f, cy + s * 0.82f);
                    glEnd();
                    glLineWidth(1.0f);
                }
                break;
            }
            case GearSlot::Greaves: {
                UIRenderer::drawRect(cx - s * 0.76f, cy - s * 0.80f, s * 1.52f, s * 0.40f, trimCol);
                float legW = (setId == 2) ? s * 0.68f : s * 0.56f;
                UIRenderer::drawRect(cx - s * 0.74f, cy - s * 0.38f, legW, s * 1.20f, bodyCol);
                UIRenderer::drawRect(cx + s * 0.16f, cy - s * 0.38f, legW, s * 1.20f, bodyCol);
                if (setId == 4 || setId == 5) {
                    UIRenderer::drawRect(cx - s * 0.60f, cy + s * 0.05f, s * 0.30f, s * 0.22f, trimCol);
                    UIRenderer::drawRect(cx + s * 0.30f, cy + s * 0.05f, s * 0.30f, s * 0.22f, trimCol);
                }
                break;
            }
            case GearSlot::Boots:
            default: {
                UIRenderer::drawRect(cx - s * 0.55f, cy - s * 0.82f, s * 0.72f, s * 1.25f, bodyCol);
                UIRenderer::drawRect(cx - s * 0.55f, cy + s * 0.32f, s * 1.38f, s * 0.52f, trimCol);
                if (setId == 1 || setId == 5 || setId == 6) { // Winged Boots Fin
                    glColor4f(trimCol.r, trimCol.g, trimCol.b, 1.0f);
                    glBegin(GL_TRIANGLES);
                    glVertex2f(cx - s * 0.55f, cy - s * 0.35f);
                    glVertex2f(cx - s * 1.02f, cy - s * 0.85f);
                    glVertex2f(cx - s * 0.30f, cy - s * 0.65f);
                    glEnd();
                }
                break;
            }
        }
    }

    static void drawGearSlotEmblem(float cx, float cy, float sz, uint8_t slot, const Color4& col) {
        drawGearSetModelEmblem(cx, cy, sz, slot, 0, 0, col);
    }

    static void drawChestArt(float cx, float cy, float w, float h, int tier, float openFrac, float animT) {
        Color4 woodCol = (tier == 0) ? Color4(0.38f, 0.24f, 0.14f, 1.0f) // Lv 1: Rustic Oak
                       : (tier == 1) ? Color4(0.48f, 0.30f, 0.16f, 1.0f) // Lv 2: Polished Bronze / Birch
                       : (tier == 2) ? Color4(0.14f, 0.34f, 0.26f, 1.0f) // Lv 3: Emerald Oak
                       : (tier == 3) ? Color4(0.16f, 0.28f, 0.52f, 1.0f) // Lv 4: Cobalt Steel
                       : (tier == 4) ? Color4(0.30f, 0.14f, 0.44f, 1.0f) // Lv 5: Royal Amethyst
                       : (tier == 5) ? Color4(0.46f, 0.11f, 0.18f, 1.0f) // Lv 6: Crimson Obsidian
                                     : Color4(0.28f, 0.12f, 0.48f, 1.0f); // Lv 7: Sovereign Prismatic

        Color4 trimCol = (tier == 0) ? Color4(0.68f, 0.72f, 0.78f, 1.0f) // Lv 1: Iron Trim
                       : (tier == 1) ? Color4(0.85f, 0.55f, 0.28f, 1.0f) // Lv 2: Copper Trim
                       : (tier == 2) ? Color4(0.42f, 0.92f, 0.58f, 1.0f) // Lv 3: Jade Trim
                       : (tier == 3) ? Color4(0.42f, 0.85f, 1.00f, 1.0f) // Lv 4: Sapphire Trim
                       : (tier == 4) ? Color4(0.86f, 0.54f, 1.00f, 1.0f) // Lv 5: Amethyst Trim
                       : (tier == 5) ? Color4(1.00f, 0.82f, 0.22f, 1.0f) // Lv 6: Pure Gold Trim
                                     : Color4(1.00f, 0.94f, 0.55f, 1.0f); // Lv 7: Prismatic Gilded Trim

        Color4 glowCol = (tier == 0) ? Color4(0.75f, 0.88f, 1.00f, 0.70f)
                       : (tier == 1) ? Color4(0.46f, 0.98f, 0.56f, 0.78f)
                       : (tier == 2) ? Color4(0.48f, 0.86f, 1.00f, 0.82f)
                       : (tier == 3) ? Color4(0.82f, 0.58f, 1.00f, 0.85f)
                       : (tier == 4) ? Color4(1.00f, 0.68f, 0.22f, 0.88f)
                       : (tier == 5) ? Color4(1.00f, 0.30f, 0.30f, 0.92f)
                                     : GetGearRarityColor(static_cast<uint8_t>(GearRarity::LR), animT);

        float pulse = 0.72f + 0.28f * std::sin(animT * 3.6f + tier);
        // Inner light glow when opening
        if (openFrac > 0.02f) {
            for (int r = 0; r < 5; r++) {
                float ang = -0.6f + r * 0.3f;
                float rayH = h * (0.85f + 0.9f * openFrac);
                glDisable(GL_TEXTURE_2D);
                glColor4f(glowCol.r, glowCol.g, glowCol.b, 0.35f * openFrac);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx, cy - h * 0.08f);
                glVertex2f(cx + std::sin(ang - 0.12f) * rayH, cy - rayH);
                glVertex2f(cx + std::sin(ang + 0.12f) * rayH, cy - rayH);
                glEnd();
            }
        }

        float bx = cx - w * 0.5f;
        float by = cy - h * 0.12f;
        float bh = h * 0.58f;
        // Chest base
        UIRenderer::drawRect(bx, by, w, bh, woodCol, true, trimCol);
        // Vertical metal straps
        UIRenderer::drawRect(bx + w * 0.14f, by, w * 0.09f, bh, trimCol);
        UIRenderer::drawRect(bx + w * 0.77f, by, w * 0.09f, bh, trimCol);

        // Chest lid (lifts up by openFrac)
        float lidH = h * 0.38f;
        float lidLift = openFrac * h * 0.36f;
        float ly = cy - h * 0.50f - lidLift;
        Color4 lidCol(woodCol.r * 1.15f, woodCol.g * 1.15f, woodCol.b * 1.15f, 1.0f);
        UIRenderer::drawRect(bx - 3.0f, ly, w + 6.0f, lidH, lidCol, true, trimCol);
        UIRenderer::drawRect(bx + w * 0.14f, ly, w * 0.09f, lidH, trimCol);
        UIRenderer::drawRect(bx + w * 0.77f, ly, w * 0.09f, lidH, trimCol);

        // Center Clasp & Gem
        float claspW = w * 0.20f, claspH = h * 0.24f;
        UIRenderer::drawRect(cx - claspW * 0.5f, by - claspH * 0.35f, claspW, claspH,
                             trimCol, true, Color4(1, 1, 1, 0.75f));
        UIRenderer::drawRect(cx - claspW * 0.24f, by - claspH * 0.12f, claspW * 0.48f, claspH * 0.45f,
                             Color4(glowCol.r * pulse, glowCol.g * pulse, glowCol.b * pulse, 1.0f));
    }

    void renderGachaTab(int screenW, int screenH, int64_t treasury, const UpgradeManager& upgrades, float leftMargin = 28.0f) {
        bool unlocked = upgrades.isGearGachaUnlocked();
        int unlockedChests = upgrades.getUnlockedChestTierCount();

        // 1. Unlock Status & Auto-Filter Button Bar (respecting leftMargin for UpgradeMenu sidebar)
        float banX = leftMargin + 4.0f, banY = 124.0f, banW = std::max(360.0f, (float)screenW - leftMargin - 36.0f), banH = 24.0f;
        float filterBtnW = 204.0f, filterBtnX = banX + banW - filterBtnW;
        float infoW = banW - filterBtnW - 6.0f;
        float centerX = banX + infoW * 0.5f;
        beginScissor(banX, banY, infoW, banH, screenH);
        if (unlocked) {
            UIRenderer::drawRect(banX, banY, infoW, banH, Color4(0.10f, 0.24f, 0.16f, 0.92f), true, Color4(0.35f, 0.95f, 0.55f));
            std::string nextNote = (unlockedChests < CHEST_TIER_COUNT)
                ? ("NEXT TIER AT " + GetChestUnlockStageCode(unlockedChests) + " (+25 STG)")
                : std::string("ALL 7 CHEST TIERS UNLOCKED");
            std::string stMsg = "CHESTS: " + std::to_string(unlockedChests) + "/7  |  " + nextNote + "  |  BAG: " + std::to_string(upgrades.gearInventory.size());
            UIRenderer::drawStringCentered(stMsg, centerX, banY + 5.5f, 8.4f, Color4(0.75f, 1.0f, 0.82f));
        } else {
            UIRenderer::drawRect(banX, banY, infoW, banH, Color4(0.32f, 0.10f, 0.10f, 0.95f), true, Color4(1.0f, 0.40f, 0.32f));
            UIRenderer::drawStringCentered("LOCKED: REACH STAGE 5-1 (CLEAR 4-20) TO UNLOCK GEAR CHESTS!",
                                           centerX, banY + 5.5f, 8.6f, Color4(1.0f, 0.82f, 0.45f));
        }
        endScissor();

        int filterCnt = 0;
        for (int r = 0; r < GEAR_RARITY_COUNT; r++) if ((upgrades.chestAutoDiscardMask & (1u << r)) != 0u) filterCnt++;
        bool hovF = (hoverX >= filterBtnX && hoverX <= filterBtnX + filterBtnW && hoverY >= banY && hoverY <= banY + banH);
        UIRenderer::drawRect(filterBtnX, banY, filterBtnW, banH,
                             filterCnt > 0 ? (hovF ? Color4(0.50f, 0.20f, 0.22f, 0.98f) : Color4(0.38f, 0.14f, 0.16f, 0.96f))
                                           : (hovF ? Color4(0.18f, 0.28f, 0.44f, 0.98f) : Color4(0.11f, 0.16f, 0.26f, 0.95f)),
                             true, filterCnt > 0 ? Color4(1.0f, 0.52f, 0.42f) : Color4(0.45f, 0.88f, 1.0f));
        std::string fBtnTxt = (filterCnt > 0)
            ? ("AUTO FILTER: " + std::to_string(filterCnt) + (upgrades.chestAutoDiscardMode == 1 ? " [SELL]" : " [BRK]"))
            : "AUTO FILTER: KEEP ALL";
        UIRenderer::drawStringCentered(fBtnTxt, filterBtnX + filterBtnW * 0.5f, banY + 5.5f, 8.0f,
                                       filterCnt > 0 ? Color4(1.0f, 0.86f, 0.58f) : Color4(0.86f, 0.96f, 1.0f));

        // 2. 15-Rarity Spectrum Legend Bar (Click any pill to toggle Auto-Discard!)
        float legY = 152.0f, legH = 22.0f;
        float pillGap = 3.0f;
        float pillW = (banW - (float)(GEAR_RARITY_COUNT - 1) * pillGap) / (float)GEAR_RARITY_COUNT;
        for (int r = 0; r < GEAR_RARITY_COUNT; r++) {
            float px = banX + (float)r * (pillW + pillGap);
            bool filtered = (upgrades.chestAutoDiscardMask & (1u << r)) != 0u;
            Color4 rc = filtered ? Color4(1.0f, 0.40f, 0.36f) : GetGearRarityColor((uint8_t)r, animClock, r * 0.25f);
            Color4 bg = filtered ? Color4(0.28f, 0.08f, 0.10f, 0.96f) : GetGearRarityFillBg((uint8_t)r, animClock);
            UIRenderer::drawRect(px, legY, pillW, legH, bg, true, rc);
            std::string lbl = filtered ? (std::string("X ") + GetGearRarityName((uint8_t)r)) : std::string(GetGearRarityName((uint8_t)r));
            UIRenderer::drawStringCentered(lbl, px + pillW * 0.5f, legY + 5.0f, filtered ? 7.0f : 7.8f, rc);
        }

        // 3. Unlocked Chest Levels (Lv.1 at 5-1, +1 higher tier every 25 campaign stages up to Lv.7)
        if (!unlocked || unlockedChests <= 0) {
            float lockX = banX, lockY = 188.0f, lockW = banW, lockH = std::max(260.0f, (float)screenH - lockY - 24.0f);
            UIRenderer::drawRect(lockX, lockY, lockW, lockH, Color4(0.06f, 0.08f, 0.13f, 0.95f), true, Color4(0.95f, 0.42f, 0.36f));
            drawChestArt(lockX + lockW * 0.5f, lockY + lockH * 0.36f, 150.0f, 112.0f, 0, 0.0f, animClock);
            UIRenderer::drawStringCentered("GEAR CHESTS UNLOCK AT STAGE 5-1", lockX + lockW * 0.5f, lockY + lockH * 0.62f, 14.0f, Color4(1.0f, 0.86f, 0.34f));
            UIRenderer::drawStringCentered("Clear Stage 4-20 to unlock Lv.1 Chest (T -> R). Every +25 Campaign stages unlocks a higher chest tier up to Lv.7 (SR -> LR)!",
                                           lockX + lockW * 0.5f, lockY + lockH * 0.72f, 9.2f, Color4(0.76f, 0.88f, 1.0f));
            return;
        }

        GachaLayout L = getGachaLayout(screenW, screenH, leftMargin, unlockedChests);
        float panelTopY = L.panelTopY;
        float cardH = L.cardH;
        float cardW = L.cardW;
        float gap = L.gap;
        float startX = L.startX;

        static const int kRollCounts[3] = { 1, 10, 50 };

        // Left / Right navigation arrows when unlocked chest count exceeds visible cards
        if (unlockedChests > L.visibleCount) {
            float arrowY = panelTopY + cardH * 0.45f;
            float arrowW = 28.0f, arrowH = 44.0f;
            float prevX = startX - 34.0f;
            float nextX = startX + (float)L.visibleCount * cardW + (float)(L.visibleCount - 1) * gap + 6.0f;
            int maxStart = std::max(0, unlockedChests - L.visibleCount);
            bool canPrev = (L.startChestIdx > 0);
            bool canNext = (L.startChestIdx < maxStart);
            UIRenderer::drawRect(prevX, arrowY, arrowW, arrowH, canPrev ? Color4(0.18f, 0.24f, 0.35f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, canPrev ? Color4(0.4f, 0.8f, 1.0f) : Color4(0.25f, 0.3f, 0.4f));
            UIRenderer::drawStringCentered("<", prevX + arrowW * 0.5f, arrowY + 14.0f, 14.0f, canPrev ? Color4(1, 1, 1) : Color4(0.4f, 0.4f, 0.4f));

            UIRenderer::drawRect(nextX, arrowY, arrowW, arrowH, canNext ? Color4(0.18f, 0.24f, 0.35f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, canNext ? Color4(0.4f, 0.8f, 1.0f) : Color4(0.25f, 0.3f, 0.4f));
            UIRenderer::drawStringCentered(">", nextX + arrowW * 0.5f, arrowY + 14.0f, 14.0f, canNext ? Color4(1, 1, 1) : Color4(0.4f, 0.4f, 0.4f));
        }

        for (int v = 0; v < L.visibleCount; v++) {
            int c = L.startChestIdx + v;
            if (c < 0 || c >= unlockedChests) continue;
            float cx = startX + (float)v * (cardW + gap);
            int unitPrice = GetChestPriceCoins(c);
            int stR = GetChestStartRarity(c);
            int topR = std::min(GEAR_RARITY_COUNT - 1, stR + 6);
            Color4 cardBdr = GetGearRarityColor((uint8_t)topR, animClock, (float)c * 0.7f);
            Color4 cardBg  = (c == 0) ? Color4(0.08f, 0.11f, 0.15f, 0.96f)
                           : (c == 1) ? Color4(0.06f, 0.13f, 0.12f, 0.96f)
                           : (c == 2) ? Color4(0.07f, 0.13f, 0.20f, 0.96f)
                           : (c == 3) ? Color4(0.09f, 0.10f, 0.22f, 0.96f)
                           : (c == 4) ? Color4(0.14f, 0.09f, 0.18f, 0.96f)
                           : (c == 5) ? Color4(0.18f, 0.08f, 0.10f, 0.96f)
                                      : Color4(0.14f, 0.08f, 0.16f, 0.96f);

            UIRenderer::drawRect(cx, panelTopY, cardW, cardH, cardBg, true, cardBdr);
            beginScissor(cx + 2.0f, panelTopY + 2.0f, cardW - 4.0f, cardH - 4.0f, screenH);

            std::string cardTitle = std::string(GetChestDisplayName(c)) + " (" + GetGearRarityName((uint8_t)stR) + "-" + GetGearRarityName((uint8_t)topR) + ")";
            UIRenderer::drawStringCentered(cardTitle, cx + cardW * 0.5f, panelTopY + 10.0f, (cardW < 240.0f ? 8.2f : 9.6f), cardBdr);
            UIRenderer::drawStringCentered(formatCurrency(unitPrice) + " COINS / PULL", cx + cardW * 0.5f, panelTopY + 28.0f, 9.2f, Color4(1.0f, 0.88f, 0.25f));

            float chestH  = std::clamp(cardH * 0.18f, 50.0f, 82.0f);
            float chestW  = std::min(116.0f, chestH * 1.35f);
            float chestCY = panelTopY + 48.0f + chestH * 0.5f;
            drawChestArt(cx + cardW * 0.5f, chestCY, chestW, chestH, c, 0.06f * std::sin(animClock * 2.5f + c) + 0.06f, animClock);

            // Exact Drop Rate Grid (Row 0: Base 3 Pos | Row 1: High 4 Pos | Row 2: 75-Pull Pity Rule)
            float rateBoxY = chestCY + chestH * 0.5f + 6.0f;
            float rateBoxH = std::max(76.0f, std::min(110.0f, (panelTopY + cardH - 120.0f) - rateBoxY - 4.0f));
            UIRenderer::drawRect(cx + 10.0f, rateBoxY, cardW - 20.0f, rateBoxH, Color4(0.04f, 0.06f, 0.10f, 0.92f), true, Color4(0.28f, 0.36f, 0.48f));

            const int* bps = GetChestRarityBps(c);
            std::vector<int> activeR;
            for (int r = 0; r < GEAR_RARITY_COUNT; r++) {
                if (bps[r] > 0) activeR.push_back(r);
            }
            float row0W = (cardW - 28.0f) / 3.0f;
            float row1W = (cardW - 28.0f) / 4.0f;
            float row0Y = rateBoxY + 5.0f;
            float row1Y = rateBoxY + 23.0f;
            for (size_t k = 0; k < activeR.size(); k++) {
                int r = activeR[k];
                const char* rTag = GetGearRarityName((uint8_t)r);
                char pctBuf[28];
                if ((bps[r] % 100) == 0) std::snprintf(pctBuf, sizeof(pctBuf), "%s %d%%", rTag, bps[r] / 100);
                else                     std::snprintf(pctBuf, sizeof(pctBuf), "%s %.2f%%", rTag, (float)bps[r] / 100.0f);
                if (k < 3) {
                    float cellX = cx + 14.0f + (float)k * row0W;
                    UIRenderer::drawString(pctBuf, cellX, row0Y, (cardW < 240.0f ? 7.2f : 8.0f), GetGearRarityColor((uint8_t)r, animClock, r * 0.3f));
                } else {
                    float cellX = cx + 14.0f + (float)(k - 3) * row1W;
                    UIRenderer::drawString(pctBuf, cellX, row1Y, (cardW < 240.0f ? 6.8f : 7.6f), GetGearRarityColor((uint8_t)r, animClock, r * 0.3f));
                }
            }
            std::string pityNote = "75 PITY: "
                + std::string(GetGearRarityName((uint8_t)std::min(14, stR + 3))) + " 40% | "
                + std::string(GetGearRarityName((uint8_t)std::min(14, stR + 4))) + " 35% | "
                + std::string(GetGearRarityName((uint8_t)std::min(14, stR + 5))) + " 15% | "
                + std::string(GetGearRarityName((uint8_t)std::min(14, stR + 6))) + " 10%";
            UIRenderer::drawStringCentered(pityNote, cx + cardW * 0.5f, rateBoxY + rateBoxH - 16.0f, (cardW < 240.0f ? 6.6f : 7.4f), Color4(1.0f, 0.76f, 0.28f));

            // 3 Pull Buttons: x1 / x10 / x50
            float btnAreaY = panelTopY + cardH - 114.0f;

            // Live 75-Pull Pity Counter
            int curPity = upgrades.getGachaPityCount(c);
            char pityBuf[64];
            std::snprintf(pityBuf, sizeof(pityBuf), "PITY PROGRESS: %d / 75 (POS 4-7 AT 75)", curPity);
            Color4 pityCol = (curPity >= 70) ? Color4(1.0f, 0.35f, 0.35f)
                           : (curPity >= 50) ? Color4(1.0f, 0.85f, 0.25f)
                                             : Color4(0.45f, 0.85f, 1.0f);
            UIRenderer::drawStringCentered(pityBuf, cx + cardW * 0.5f, btnAreaY - 13.0f, (cardW < 240.0f ? 7.8f : 8.8f), pityCol);

            for (int r = 0; r < 3; r++) {
                int qty = kRollCounts[r];
                int totalCost = unitPrice * qty;
                bool canPay = unlocked && (treasury >= totalCost);
                float bx = cx + 14.0f;
                float bw = cardW - 28.0f;
                float by = btnAreaY + (float)r * 35.0f;
                float bh = 31.0f;
                bool hov = (hoverX >= bx && hoverX <= bx + bw && hoverY >= by && hoverY <= by + bh);

                Color4 bBg = !unlocked ? Color4(0.16f, 0.14f, 0.16f, 0.90f)
                           : canPay    ? (hov ? Color4(0.24f, 0.48f, 0.28f, 0.98f) : Color4(0.14f, 0.34f, 0.20f, 0.95f))
                                       : Color4(0.25f, 0.11f, 0.12f, 0.90f);
                Color4 bBdr = !unlocked ? Color4(0.55f, 0.30f, 0.30f)
                            : canPay    ? Color4(0.45f, 1.00f, 0.58f)
                                        : Color4(0.85f, 0.32f, 0.32f);
                UIRenderer::drawRect(bx, by, bw, bh, bBg, true, bBdr);
                std::string bTxt = "OPEN x" + std::to_string(qty) + " (" + formatCurrency(totalCost) + "C)";
                UIRenderer::drawStringCentered(bTxt, bx + bw * 0.5f, by + 8.5f, (cardW < 240.0f ? 8.4f : 9.2f),
                                               canPay ? Color4(1.0f, 0.96f, 0.72f) : Color4(0.85f, 0.55f, 0.55f));
            }
            endScissor();
        }
    }

    void renderGachaFilterModal(int screenW, int screenH, const UpgradeManager& upgrades) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.01f, 0.015f, 0.03f, 0.82f));
        float mw = std::min(760.0f, (float)screenW - 32.0f);
        float mh = std::min(460.0f, (float)screenH - 32.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.06f, 0.08f, 0.14f, 0.99f), true, Color4(1.0f, 0.62f, 0.32f));
        UIRenderer::drawRect(mx0, my0, mw, 46.0f, Color4(0.11f, 0.14f, 0.24f, 0.98f), true, Color4(1.0f, 0.62f, 0.32f, 0.6f));
        UIRenderer::drawString("CHEST OPENING AUTO-FILTER  -  TOGGLE RARITIES TO AUTO-REMOVE",
                               mx0 + 20.0f, my0 + 15.0f, 11.0f, Color4(1.0f, 0.88f, 0.42f));
        float closeX = mx0 + mw - 40.0f, closeY = my0 + 10.0f, closeS = 28.0f;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.0f, 12.0f, Color4(1, 1, 1));

        UIRenderer::drawString("Select gear tiers (T -> LR) to automatically discard on chest open:",
                               mx0 + 20.0f, my0 + 54.0f, 8.6f, Color4(0.76f, 0.88f, 1.0f));

        float gridX = mx0 + 20.0f, gridY = my0 + 78.0f;
        float gap = 8.0f;
        float cw = (mw - 40.0f - 4.0f * gap) / 5.0f, ch = 54.0f;
        for (int r = 0; r < GEAR_RARITY_COUNT; r++) {
            int col = r % 5, row = r / 5;
            float cx = gridX + (float)col * (cw + gap);
            float cy = gridY + (float)row * (ch + gap);
            bool filtered = (upgrades.chestAutoDiscardMask & (1u << r)) != 0u;
            Color4 rc = GetGearRarityColor((uint8_t)r, animClock, (float)r * 0.35f);
            UIRenderer::drawRect(cx, cy, cw, ch,
                                 filtered ? Color4(0.32f, 0.10f, 0.12f, 0.96f) : Color4(0.08f, 0.14f, 0.18f, 0.94f),
                                 true, filtered ? Color4(1.0f, 0.42f, 0.38f) : rc);
            UIRenderer::drawString(GetGearRarityName((uint8_t)r), cx + 10.0f, cy + 9.0f, 9.2f, rc);
            UIRenderer::drawString(filtered ? "[AUTO REMOVE]" : "[KEEP IN BAG]", cx + 10.0f, cy + 30.0f, 7.2f,
                                   filtered ? Color4(1.0f, 0.56f, 0.50f) : Color4(0.46f, 1.0f, 0.66f));
        }

        float preY = gridY + 3.0f * (ch + gap) + 8.0f, preH = 30.0f;
        float preGap = 6.0f;
        float preW = (mw - 40.0f - 4.0f * preGap) / 5.0f;
        static const char* kPreNames[5] = { "KEEP ALL", "<= N+", "<= U+", "<= R+", "<= SR+" };
        static const uint16_t kPresetMasks[5] = { 0x0000u, 0x0007u, 0x001Fu, 0x00FFu, 0x03FFu };
        for (int p = 0; p < 5; p++) {
            float px = gridX + (float)p * (preW + preGap);
            bool act = (upgrades.chestAutoDiscardMask == kPresetMasks[p]);
            UIRenderer::drawRect(px, preY, preW, preH, act ? Color4(0.24f, 0.36f, 0.56f) : Color4(0.11f, 0.14f, 0.22f),
                                 true, act ? Color4(0.52f, 0.94f, 1.0f) : Color4(0.36f, 0.44f, 0.58f));
            UIRenderer::drawStringCentered(kPreNames[p], px + preW * 0.5f, preY + 8.5f, 8.0f, Color4(1, 1, 1));
        }

        float botY = my0 + mh - 52.0f, botH = 36.0f;
        float modeW = 300.0f;
        bool sellMode = (upgrades.chestAutoDiscardMode == 1);
        UIRenderer::drawRect(gridX, botY, modeW, botH,
                             sellMode ? Color4(0.36f, 0.20f, 0.08f, 0.96f) : Color4(0.14f, 0.32f, 0.48f, 0.96f),
                             true, sellMode ? Color4(1.0f, 0.78f, 0.28f) : Color4(0.45f, 0.92f, 1.0f));
        UIRenderer::drawStringCentered(sellMode ? "MODE: AUTO-SELL -> COINS" : "MODE: AUTO-BREAK -> FORGE DUST",
                                       gridX + modeW * 0.5f, botY + 11.0f, 8.4f, Color4(1, 1, 1));

        float doneW = 160.0f, doneX = mx0 + mw - 20.0f - doneW;
        UIRenderer::drawRect(doneX, botY, doneW, botH, Color4(0.14f, 0.46f, 0.24f, 0.98f), true, Color4(0.48f, 1.0f, 0.64f));
        UIRenderer::drawStringCentered("SAVE & CLOSE", doneX + doneW * 0.5f, botY + 11.0f, 9.2f, Color4(1, 1, 1));
    }

    void renderGachaModal(int screenW, int screenH) {
        // Dark Scrim
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.01f, 0.015f, 0.03f, 0.84f));

        float mw = std::min((float)screenW - 40.0f, 1140.0f);
        float mh = std::min((float)screenH - 40.0f, 660.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        int topR = std::min(GEAR_RARITY_COUNT - 1, GetChestStartRarity(gachaChestTier) + 6);
        Color4 mBdr = GetGearRarityColor((uint8_t)topR, animClock);
        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.05f, 0.07f, 0.11f, 0.98f), true, mBdr);

        std::string title = std::string(GetChestDisplayName(gachaChestTier)) + "  -  x" + std::to_string(gachaRolledCards.size()) + " REWARD DROP";
        UIRenderer::drawStringCentered(title, mx0 + mw * 0.5f, my0 + 16.0f, 14.0f, Color4(1.0f, 0.90f, 0.32f));

        // Phase 1: Chest Opening Animation (< 1.15s)
        if (gachaAnimTimer < 1.15f) {
            float t = gachaAnimTimer;
            float cx = mx0 + mw * 0.5f;
            float cy = my0 + mh * 0.45f;
            float shakeX = (t < 0.55f) ? std::sin(t * 52.0f) * 11.0f * (1.0f - t / 0.55f) : 0.0f;
            float shakeY = (t < 0.55f) ? std::cos(t * 64.0f) * 5.0f * (1.0f - t / 0.55f) : 0.0f;
            float openFrac = (t < 0.55f) ? 0.0f : std::min(1.0f, (t - 0.55f) / 0.38f);

            drawChestArt(cx + shakeX, cy + shakeY, 210.0f, 155.0f, gachaChestTier, openFrac, animClock);

            if (t >= 0.55f) {
                float flyProg = std::min(1.0f, (t - 0.55f) / 0.55f);
                int previewN = std::min(12, (int)gachaRolledCards.size());
                for (int i = 0; i < previewN; i++) {
                    float a = -1.25f + (previewN > 1 ? (2.50f * i / (float)(previewN - 1)) : 0.0f);
                    float dist = flyProg * 165.0f;
                    float px = cx + std::sin(a) * dist - 20.0f;
                    float py = cy - 40.0f - std::cos(a) * dist * 0.85f;
                    Color4 rc = GetGearRarityColor(gachaRolledCards[i].rarity, animClock, i * 0.4f);
                    UIRenderer::drawRect(px, py, 40.0f, 54.0f, GetGearRarityFillBg(gachaRolledCards[i].rarity, animClock), true, rc);
                    UIRenderer::drawStringCentered("?", px + 20.0f, py + 18.0f, 13.0f, rc);
                }
            }

            UIRenderer::drawStringCentered(t < 0.55f ? "UNLOCKING CHEST SEALS..." : "TREASURE CARDS EMERGING!",
                                           cx, my0 + mh - 96.0f, 11.5f, Color4(0.95f, 0.90f, 0.65f));

            float skW = 190.0f, skH = 38.0f;
            float skX = mx0 + (mw - skW) * 0.5f;
            float skY = my0 + mh - 54.0f;
            UIRenderer::drawRect(skX, skY, skW, skH, Color4(0.18f, 0.28f, 0.44f, 0.96f), true, Color4(0.55f, 0.88f, 1.0f));
            UIRenderer::drawStringCentered("SKIP ANIMATION", skX + skW * 0.5f, skY + 11.0f, 10.5f, Color4(1, 1, 1));
            return;
        }

        // Phase 2: Card Flip Grid + Bottom Detail Inspector
        int cnt = (int)gachaRolledCards.size();
        int cols = (cnt == 1) ? 1 : ((cnt <= 10) ? 5 : 10);
        int rows = std::max(1, (cnt + cols - 1) / cols);
        float gridPadX = 24.0f, gridTopY = my0 + 54.0f;
        float gridW = mw - gridPadX * 2.0f;
        float gridH = mh - 188.0f;
        float gap = (cnt > 10) ? 6.0f : 12.0f;
        float cardW = (cnt == 1) ? 230.0f : std::min(190.0f, (gridW - (float)(cols - 1) * gap) / (float)cols);
        float cardH = (cnt == 1) ? 310.0f : std::min(182.0f, (gridH - (float)(rows - 1) * gap) / (float)rows);
        float totalGridW = (float)cols * cardW + (float)(cols - 1) * gap;
        float startX = mx0 + (mw - totalGridW) * 0.5f;

        for (int i = 0; i < cnt; i++) {
            int r = i / cols, c = i % cols;
            float cx = startX + (float)c * (cardW + gap);
            float cy = gridTopY + (float)r * (cardH + gap);
            const GearItem& g = gachaRolledCards[i];
            bool rev = (i < (int)gachaCardRevealed.size()) && (gachaCardRevealed[i] != 0);
            float animP = (rev && i < (int)gachaCardFlipAnim.size()) ? gachaCardFlipAnim[i] : 0.0f;
            float scaleX = rev ? std::max(0.08f, std::fabs(std::cos(animP * 3.14159265f))) : 1.0f;
            float wNow = cardW * scaleX;
            float xNow = cx + (cardW - wNow) * 0.5f;
            Color4 rCol = GetGearRarityColor(g.rarity, animClock, i * 0.45f);

            if (!rev || animP < 0.5f) {
                // Card Back (Face-Down, still glowing with its exact rarity border color!)
                UIRenderer::drawRect(xNow, cy, wNow, cardH, Color4(0.07f, 0.09f, 0.14f, 0.98f), true, rCol);
                if (g.rarity >= static_cast<uint8_t>(GearRarity::SSRMinus)) {
                    UIRenderer::drawRect(xNow + 2.0f, cy + 2.0f, wNow - 4.0f, cardH - 4.0f, Color4(0, 0, 0, 0), true,
                                         GetGearRarityColor(g.rarity, animClock, i * 0.45f + 1.4f));
                }
                if (wNow > 36.0f) {
                    UIRenderer::drawStringCentered("?", cx + cardW * 0.5f, cy + cardH * 0.34f, (cnt > 10 ? 14.0f : 20.0f), rCol);
                    UIRenderer::drawStringCentered(cnt > 10 ? "FLIP" : "CLICK TO FLIP", cx + cardW * 0.5f, cy + cardH * 0.62f,
                                                   (cnt > 10 ? 7.2f : 8.8f), rCol);
                }
            } else {
                // Card Front (Revealed)
                drawRarityBorderRect(xNow, cy, wNow, cardH, g.rarity, i * 0.45f, i == gachaInspectIdx);
                if (wNow > 42.0f) {
                    float fBase = (cnt == 1) ? 10.0f : (cnt <= 10 ? 8.4f : 7.0f);
                    UIRenderer::drawStringCentered(GetGearRarityDisplayTag(g), cx + cardW * 0.5f, cy + 6.0f, fBase, rCol);
                    drawGearSetModelEmblem(cx + cardW * 0.5f, cy + (cnt > 10 ? 34.0f : 48.0f),
                                           (cnt == 1 ? 42.0f : (cnt <= 10 ? 28.0f : 20.0f)), g.slot, g.weaponKind, g.setId, rCol);
                    std::string tag = std::string(GetGearSlotShortTag(g.slot)) + (g.setId > 0 ? (" [" + std::string(getGearSetShortTag(g.setId)) + "]") : "");
                    UIRenderer::drawStringCentered(tag, cx + cardW * 0.5f, cy + (cnt > 10 ? 50.0f : 70.0f), fBase, getGearSetAccentColor(g.setId, animClock));
                    UIRenderer::drawStringCentered(FormatGearStatLine(g.mainType, g.mainVal), cx + cardW * 0.5f,
                                                   cy + (cnt > 10 ? 64.0f : 88.0f), fBase + 0.5f, Color4(1.0f, 0.90f, 0.35f));
                    bool wasPity = (i < (int)gachaCardPityFlags.size() && gachaCardPityFlags[i] != 0);
                    bool wasAutoDisc = (i < (int)gachaCardAutoDiscarded.size() && gachaCardAutoDiscarded[i] != 0);
                    if (wasAutoDisc) {
                        UIRenderer::drawStringCentered("FILTERED!", cx + cardW * 0.5f,
                                                       cy + cardH - (cnt > 10 ? 25.0f : 31.0f), std::max(6.2f, fBase - 0.8f), Color4(1.0f, 0.42f, 0.38f));
                    }
                    if (wasPity) {
                        UIRenderer::drawStringCentered(cnt > 10 ? "75-PITY!" : "* 75-PULL PITY *", cx + cardW * 0.5f,
                                                       cy + cardH - (cnt > 10 ? 14.0f : 18.0f), std::max(6.4f, fBase - 0.6f), Color4(1.0f, 0.85f, 0.20f));
                    }
                    if (g.setId > 0) {
                        std::string sTag = (cnt > 10) ? "SET" : GetGearSetName(g.setId);
                        UIRenderer::drawStringCentered(sTag, cx + cardW * 0.5f, cy + (cnt > 10 ? 78.0f : 106.0f),
                                                       std::max(6.5f, fBase - 1.2f), Color4(0.55f, 1.0f, 0.68f));
                    }
                    if (cnt <= 10) {
                        float sy = cy + (g.setId > 0 ? 124.0f : 112.0f);
                        for (int k = 0; k < 5 && sy + k * 12.0f < cy + cardH - 12.0f; k++) {
                            UIRenderer::drawStringCentered(FormatGearStatLine(g.subTypes[k], g.subVals[k]),
                                                           cx + cardW * 0.5f, sy + k * (cnt == 1 ? 18.0f : 11.5f),
                                                           (cnt == 1 ? 8.8f : 7.0f), Color4(0.80f, 0.90f, 1.0f));
                        }
                    }
                }
            }
        }

        // Inspected Revealed Card Full Detail Strip (shows 1 Primary + all 5 Substats!)
        float detY = my0 + mh - 124.0f, detH = 64.0f;
        UIRenderer::drawRect(mx0 + 24.0f, detY, mw - 48.0f, detH, Color4(0.08f, 0.11f, 0.16f, 0.96f), true, Color4(0.32f, 0.44f, 0.62f));
        if (gachaInspectIdx >= 0 && gachaInspectIdx < cnt && gachaInspectIdx < (int)gachaCardRevealed.size() && gachaCardRevealed[gachaInspectIdx]) {
            const GearItem& ig = gachaRolledCards[gachaInspectIdx];
            bool igPity = (gachaInspectIdx < (int)gachaCardPityFlags.size() && gachaCardPityFlags[gachaInspectIdx] != 0);
            bool igAuto = (gachaInspectIdx < (int)gachaCardAutoDiscarded.size() && gachaCardAutoDiscarded[gachaInspectIdx] != 0);
            Color4 irc = GetGearRarityColor(ig.rarity, animClock, gachaInspectIdx * 0.45f);
            std::string head = (igAuto ? std::string("[AUTO-FILTERED] ") : std::string(""))
                + (igPity ? std::string("[75-PULL PITY!] ") : std::string(""))
                + GetGearItemDisplayName(ig) + "   |   MAIN: " + FormatGearStatLine(ig.mainType, ig.mainVal);
            if (ig.setId > 0) head += std::string("   |   SET: ") + GetGearSetName(ig.setId) + " (2/4/6pc)";
            UIRenderer::drawString(head, mx0 + 36.0f, detY + 10.0f, 10.0f, irc);
            std::string subs = "5 SUBSTATS:  ";
            for (int k = 0; k < 5; k++) {
                subs += "[" + std::to_string(k + 1) + "] " + FormatGearStatLine(ig.subTypes[k], ig.subVals[k]);
                if (k < 4) subs += "    ";
            }
            UIRenderer::drawString(subs, mx0 + 36.0f, detY + 34.0f, 9.2f, Color4(0.84f, 0.94f, 1.0f));
        } else {
            UIRenderer::drawStringCentered("CLICK ANY CARD TO FLIP & INSPECT ALL 5 SUBSTATS  (CLICK FLIP ALL TO SKIP REVEALS)",
                                           mx0 + mw * 0.5f, detY + 24.0f, 10.0f, Color4(0.75f, 0.85f, 0.98f));
        }
        if (!gachaAutoFilterSummary.empty()) {
            UIRenderer::drawStringCentered(gachaAutoFilterSummary, mx0 + mw * 0.5f, my0 + 34.0f, 9.2f, Color4(1.0f, 0.72f, 0.42f));
        }

        // Bottom Buttons: FLIP ALL / SKIP  &  CLAIM TO BAG
        float btnY = my0 + mh - 50.0f, btnH = 36.0f, btnW = 200.0f;
        float flipAllX = mx0 + mw * 0.5f - btnW - 14.0f;
        float claimX   = mx0 + mw * 0.5f + 14.0f;
        UIRenderer::drawRect(flipAllX, btnY, btnW, btnH, Color4(0.18f, 0.28f, 0.48f, 0.96f), true, Color4(0.45f, 0.85f, 1.0f));
        UIRenderer::drawStringCentered("FLIP ALL / SKIP", flipAllX + btnW * 0.5f, btnY + 10.0f, 10.5f, Color4(1, 1, 1));
        UIRenderer::drawRect(claimX, btnY, btnW, btnH, Color4(0.14f, 0.42f, 0.24f, 0.96f), true, Color4(0.42f, 1.0f, 0.58f));
        UIRenderer::drawStringCentered("CLAIM TO BAG", claimX + btnW * 0.5f, btnY + 10.0f, 10.5f, Color4(0.78f, 1.0f, 0.82f));
    }

    void drawGearPieceMesh3D(uint8_t slot, uint8_t setId, const Color4& rCol, bool isGhost, uint8_t weaponKind = 0) const {
        Color4 setTint = (setId == 1) ? Color4(0.24f, 0.86f, 0.44f)
                       : (setId == 2) ? Color4(0.24f, 0.62f, 0.98f)
                       : (setId == 3) ? Color4(0.72f, 0.34f, 0.98f)
                       : (setId == 4) ? Color4(0.95f, 0.22f, 0.28f)
                       : (setId == 5) ? Color4(1.00f, 0.80f, 0.22f)
                       : (setId == 6) ? Color4(0.94f, 0.96f, 1.00f)
                                      : Color4(0.65f, 0.70f, 0.78f);
        Color4 bodyCol = isGhost ? Color4(0.24f, 0.28f, 0.36f, 0.90f)
                                 : (setId > 0 ? Color4(0.16f + setTint.r * 0.56f + rCol.r * 0.22f,
                                                       0.18f + setTint.g * 0.56f + rCol.g * 0.22f,
                                                       0.22f + setTint.b * 0.56f + rCol.b * 0.22f, 1.0f)
                                              : Color4(0.22f + rCol.r * 0.62f, 0.24f + rCol.g * 0.62f, 0.28f + rCol.b * 0.62f, 1.0f));
        Color4 trimCol = isGhost ? Color4(0.38f, 0.42f, 0.50f, 0.90f)
                                 : (setId == 2 ? Color4(0.78f, 0.92f, 1.00f) : Color4(0.96f, 0.82f, 0.32f));
        Color4 glowCol = isGhost ? Color4(0.32f, 0.36f, 0.44f, 0.60f) : rCol;

        Renderer3D::setMetalMaterial(92.0f);
        if (!isGhost) Renderer3D::setEmissive(glowCol, 0.28f);

        switch (static_cast<GearSlot>(slot)) {
            case GearSlot::Helmet: {
                glPushMatrix();
                if (setId == 1) { // Verdant Vanguard: Pointed Ranger Hood + Swept Antler Horns
                    glTranslatef(0.0f, -0.4f, 0.0f);
                    Renderer3D::drawCone(4.4f, 7.6f, 10, bodyCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 2.8f, 3.6f, 0.4f);
                        glRotatef(side * -34.0f, 0, 0, 1);
                        Renderer3D::drawCone(0.65f, 4.6f, 6, trimCol);
                        glPopMatrix();
                    }
                    glTranslatef(0.0f, 1.8f, 3.2f);
                    Renderer3D::setCrystalMaterial(100.0f);
                    Renderer3D::drawOctahedron(1.2f, glowCol);
                } else if (setId == 2) { // Sapphire Bastion: Heavy Fortress Sallet + Twin Frost Pillars
                    glTranslatef(0.0f, -1.6f, 0.0f);
                    Renderer3D::drawBox(7.8f, 5.4f, 7.4f, bodyCol);
                    glTranslatef(0.0f, 3.2f, 0.0f);
                    Renderer3D::drawBox(6.8f, 2.2f, 6.4f, trimCol);
                    for (int sp = -1; sp <= 1; sp++) {
                        glPushMatrix();
                        glTranslatef((float)sp * 2.2f, 2.4f, 0.0f);
                        Renderer3D::drawCone(0.85f, sp == 0 ? 4.2f : 3.0f, 4, glowCol);
                        glPopMatrix();
                    }
                } else if (setId == 3) { // Amethyst Arcanum: Mage Circlet + Levitating Void Crown Crystal
                    glTranslatef(0.0f, -1.4f, 0.0f);
                    Renderer3D::drawCylinder(3.8f, 3.3f, 2.4f, 12, bodyCol);
                    glRotatef(90.0f, 1, 0, 0);
                    Renderer3D::drawTorus(4.4f, 0.45f, 8, 20, trimCol);
                    glRotatef(-90.0f, 1, 0, 0);
                    glTranslatef(0.0f, 4.4f + std::sin(animClock * 3.0f) * 0.45f, 0.0f);
                    Renderer3D::setCrystalMaterial(105.0f);
                    if (!isGhost) Renderer3D::setEmissive(glowCol, 0.90f);
                    Renderer3D::drawOctahedron(2.5f, glowCol);
                } else if (setId == 4) { // Crimson Valkyrie: Twin Swept Dragon Wing Greathelm
                    glTranslatef(0.0f, -1.2f, 0.0f);
                    Renderer3D::drawCylinder(3.7f, 3.3f, 5.2f, 14, bodyCol);
                    glTranslatef(0.0f, 2.6f, 0.0f);
                    Renderer3D::drawDome(3.5f, 8, 12, bodyCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 4.0f, 1.6f, -0.4f);
                        glRotatef(side * -42.0f, 0, 0, 1);
                        Renderer3D::drawDiamondBlade(1.4f, 5.6f, 0.65f, trimCol, glowCol);
                        glPopMatrix();
                    }
                } else if (setId == 5) { // Solar Imperial: Golden Sunburst 6-Ray Crown Helm
                    glTranslatef(0.0f, -1.2f, 0.0f);
                    Renderer3D::drawCylinder(3.9f, 3.9f, 4.6f, 16, trimCol);
                    glTranslatef(0.0f, 2.2f, 0.0f);
                    Renderer3D::drawDome(3.8f, 8, 12, bodyCol);
                    for (int ray = 0; ray < 5; ray++) {
                        glPushMatrix();
                        glTranslatef(0.0f, 2.4f, -0.5f);
                        glRotatef(-50.0f + ray * 25.0f, 0, 0, 1);
                        Renderer3D::drawCone(0.60f, 4.4f, 4, trimCol);
                        glPopMatrix();
                    }
                } else if (setId == 6) { // Prismatic Eternal: Astral Seraph Mask + Dual Rotating Torus Halos
                    glTranslatef(0.0f, -1.0f, 0.0f);
                    Renderer3D::drawDome(3.8f, 10, 14, bodyCol);
                    glPushMatrix();
                    glTranslatef(0.0f, 1.6f, -1.2f);
                    glRotatef(animClock * 55.0f, 0, 0, 1);
                    Renderer3D::drawTorus(5.2f, 0.35f, 8, 22, glowCol);
                    glRotatef(65.0f, 1, 0, 0);
                    Renderer3D::drawTorus(4.2f, 0.28f, 6, 18, trimCol);
                    glPopMatrix();
                } else { // Set 0: Classic Citadel Flat Greathelm
                    glTranslatef(0.0f, -1.2f, 0.0f);
                    Renderer3D::drawCylinder(3.8f, 3.6f, 4.4f, 16, bodyCol);
                    glTranslatef(0.0f, 2.2f, 0.0f);
                    Renderer3D::drawDome(3.75f, 8, 12, bodyCol);
                    Renderer3D::setGoldMaterial(96.0f);
                    Renderer3D::drawBox(7.8f, 0.85f, 7.8f, trimCol);
                    glTranslatef(0.0f, 3.4f, -0.5f);
                    Renderer3D::drawBox(1.1f, 3.0f, 4.8f, glowCol);
                }
                glPopMatrix();
                break;
            }
            case GearSlot::Chestplate: {
                glPushMatrix();
                if (setId == 1) { // Verdant Vanguard: Tapered Leaf-Brigandine + Swept Oak Shoulder Wings
                    Renderer3D::drawLoftedTorso(2.8f, 2.2f, 4.4f, 3.4f, 3.6f, 3.0f, 7.6f, 10, bodyCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 4.6f, 2.6f, 0.0f);
                        glRotatef(side * -32.0f, 0, 0, 1);
                        Renderer3D::drawDiamondBlade(1.6f, 4.6f, 0.7f, trimCol, glowCol);
                        glPopMatrix();
                    }
                } else if (setId == 2) { // Sapphire Bastion: Massive Hulking Dreadnought Tower-Plate
                    Renderer3D::drawBox(8.2f, 7.8f, 5.2f, bodyCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 5.2f, 2.8f, 0.0f);
                        Renderer3D::drawBox(3.4f, 4.2f, 4.6f, trimCol);
                        glPopMatrix();
                    }
                    glTranslatef(0.0f, 0.8f, 2.8f);
                    Renderer3D::drawCylinder(1.8f, 1.8f, 0.8f, 8, glowCol);
                } else if (setId == 3) { // Amethyst Arcanum: High-Collar Robe Cuirass + Orbiting Arcane Ring
                    Renderer3D::drawLoftedTorso(3.6f, 2.6f, 2.4f, 3.2f, 3.2f, 2.8f, 8.2f, 12, bodyCol);
                    glPushMatrix();
                    glTranslatef(0.0f, 3.6f, -1.6f);
                    Renderer3D::drawBox(6.8f, 3.0f, 1.2f, trimCol); // High mystic collar
                    glPopMatrix();
                    glRotatef(72.0f, 1, 0, 0);
                    glRotatef(animClock * 40.0f, 0, 0, 1);
                    Renderer3D::drawTorus(5.6f, 0.34f, 8, 22, glowCol);
                } else if (setId == 4) { // Crimson Valkyrie: Winged Dragon-Horned Berserker Cuirass
                    Renderer3D::drawBox(6.4f, 7.2f, 4.0f, bodyCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 4.4f, 3.4f, -1.4f);
                        glRotatef(side * -48.0f, 0, 0, 1);
                        Renderer3D::drawCone(1.1f, 5.6f, 4, glowCol); // Wyrm wing spikes
                        glPopMatrix();
                    }
                    glTranslatef(0.0f, 0.6f, 2.2f);
                    Renderer3D::drawOctahedron(1.7f, glowCol);
                } else if (setId == 5) { // Solar Imperial: Lion Sunburst Imperial Plate + Twin Upright Pillars
                    Renderer3D::drawBox(7.2f, 7.6f, 4.4f, trimCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 4.5f, 2.8f, 0.0f);
                        Renderer3D::drawDome(2.6f, 8, 12, bodyCol);
                        glTranslatef(0.0f, 2.2f, 0.0f);
                        Renderer3D::drawCylinder(0.6f, 0.6f, 3.0f, 8, trimCol);
                        glPopMatrix();
                    }
                    glTranslatef(0.0f, 1.0f, 2.4f);
                    Renderer3D::drawTorus(1.8f, 0.32f, 8, 16, glowCol);
                } else if (setId == 6) { // Prismatic Eternal: Floating Diamond Core + Dual Shoulder Halos
                    Renderer3D::drawLoftedTorso(3.0f, 2.4f, 4.2f, 3.4f, 3.6f, 3.2f, 7.2f, 12, bodyCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 5.0f, 2.4f, 0.0f);
                        glRotatef(side * 45.0f, 0, 0, 1);
                        Renderer3D::drawTorus(2.2f, 0.28f, 6, 16, glowCol);
                        glPopMatrix();
                    }
                    glTranslatef(0.0f, 0.6f, 2.6f);
                    Renderer3D::drawOctahedron(2.0f, glowCol);
                } else {
                    glTranslatef(0.0f, -0.8f, 0.0f);
                    Renderer3D::drawBox(6.8f, 7.2f, 4.2f, bodyCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 4.4f, 2.2f, 0.0f);
                        Renderer3D::drawDome(2.4f, 7, 10, bodyCol);
                        glPopMatrix();
                    }
                    Renderer3D::drawBox(7.1f, 1.1f, 4.5f, trimCol);
                }
                glPopMatrix();
                break;
            }
            case GearSlot::Gauntlets: {
                glPushMatrix();
                if (setId == 4) { // Crimson Valkyrie: Long 3-Claw Dragon Talons
                    glTranslatef(0.0f, -2.0f, 0.0f);
                    Renderer3D::drawCylinder(2.4f, 3.0f, 5.0f, 10, bodyCol);
                    glTranslatef(0.0f, 3.2f, 0.0f);
                    Renderer3D::drawBox(4.4f, 2.4f, 3.0f, trimCol);
                    for (int f = -1; f <= 1; f++) {
                        glPushMatrix();
                        glTranslatef((float)f * 1.4f, 2.8f, 0.2f);
                        Renderer3D::drawCone(0.62f, 4.4f, 5, glowCol);
                        glPopMatrix();
                    }
                } else if (setId == 5) { // Solar Imperial: Wrist-Mounted Mini Sun-Buckler Gauntlet
                    glTranslatef(0.0f, -1.8f, 0.0f);
                    Renderer3D::drawCylinder(2.5f, 3.1f, 5.2f, 12, bodyCol);
                    glTranslatef(0.0f, 2.2f, 2.0f);
                    Renderer3D::drawCylinder(3.4f, 3.4f, 0.8f, 14, trimCol);
                    glTranslatef(0.0f, 0.0f, 0.6f);
                    Renderer3D::drawOctahedron(1.2f, glowCol);
                } else if (setId == 3 || setId == 6) { // Arcanum / Eternal: Spell-Fist with Rotating Gyro-Ring
                    glTranslatef(0.0f, -2.0f, 0.0f);
                    Renderer3D::drawCylinder(2.2f, 2.8f, 5.0f, 12, bodyCol);
                    glTranslatef(0.0f, 3.6f, 0.0f);
                    glRotatef(animClock * 65.0f, 1, 1, 0);
                    Renderer3D::drawTorus(3.2f, 0.30f, 6, 18, glowCol);
                    Renderer3D::drawOctahedron(1.3f, trimCol);
                } else if (setId == 2) { // Sapphire Bastion: Titanic Twin-Bar Crusher Fist
                    glTranslatef(0.0f, -1.4f, 0.0f);
                    Renderer3D::drawBox(4.8f, 6.4f, 4.4f, bodyCol);
                    glTranslatef(0.0f, 3.6f, 0.0f);
                    Renderer3D::drawBox(5.4f, 2.0f, 4.6f, trimCol);
                } else {
                    glTranslatef(0.0f, -2.0f, 0.0f);
                    Renderer3D::drawCylinder(2.5f, 3.1f, 5.2f, 12, bodyCol);
                    glTranslatef(0.0f, 3.0f, 0.0f);
                    Renderer3D::drawBox(4.4f, 2.6f, 3.2f, bodyCol);
                    Renderer3D::drawBox(4.6f, 0.9f, 3.5f, trimCol);
                    for (int f = 0; f < 4; f++) {
                        glPushMatrix();
                        glTranslatef(-1.35f + f * 0.9f, 2.4f, 0.2f);
                        Renderer3D::drawBox(0.70f, 2.4f, 1.1f, bodyCol);
                        glPopMatrix();
                    }
                }
                glPopMatrix();
                break;
            }
            case GearSlot::Weapon: {
                glPushMatrix();
                if (weaponKind == 1) { // Polearm / Spear / Halberd (Cavalry, Spearmen, Bannermen)
                    glTranslatef(0.0f, -5.6f, 0.0f);
                    Renderer3D::drawCylinder(0.42f, 0.48f, 12.6f, 10, Color4(0.38f, 0.24f, 0.14f));
                    glTranslatef(0.0f, 10.6f, 0.0f);
                    Renderer3D::drawBox(2.2f, 0.7f, 0.8f, trimCol);
                    glTranslatef(0.0f, 1.4f, 0.0f);
                    Renderer3D::drawDiamondBlade(1.45f, 4.8f, 0.6f, bodyCol, glowCol);
                } else if (weaponKind == 2) { // Recurve Longbow + Bowstring + Arrow
                    glRotatef(18.0f, 0, 0, 1);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(0.0f, side * 2.8f, 0.0f);
                        glRotatef(side * -22.0f, 0, 0, 1);
                        Renderer3D::drawBox(0.85f, 5.2f, 0.75f, bodyCol);
                        glPopMatrix();
                    }
                    Renderer3D::drawCylinder(0.48f, 0.48f, 2.2f, 8, trimCol);
                    glPushMatrix();
                    glTranslatef(-1.15f, 0.0f, 0.0f);
                    Renderer3D::drawCylinder(0.12f, 0.12f, 9.6f, 6, glowCol);
                    glPopMatrix();
                    glPushMatrix();
                    glRotatef(-90.0f, 0, 0, 1);
                    Renderer3D::drawCylinder(0.18f, 0.18f, 7.6f, 6, trimCol);
                    glTranslatef(0.0f, 4.0f, 0.0f);
                    Renderer3D::drawCone(0.55f, 1.8f, 4, glowCol);
                    glPopMatrix();
                } else if (weaponKind == 3) { // Arcane Staff / Scepter (Mages, Priests, Alchemists)
                    glTranslatef(0.0f, -5.4f, 0.0f);
                    Renderer3D::drawCylinder(0.45f, 0.52f, 10.8f, 10, trimCol);
                    glTranslatef(0.0f, 6.2f, 0.0f);
                    Renderer3D::drawTorus(2.6f, 0.30f, 8, 18, glowCol);
                    Renderer3D::setCrystalMaterial(102.0f);
                    Renderer3D::drawOctahedron(1.65f, glowCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 2.2f, 0.3f, 0.0f);
                        Renderer3D::drawCone(0.50f, 3.4f, 5, bodyCol);
                        glPopMatrix();
                    }
                } else if (weaponKind == 4) { // Mining Pickaxe (Miners, Caravans, Mint, Airship)
                    glTranslatef(0.0f, -5.2f, 0.0f);
                    Renderer3D::drawCylinder(0.48f, 0.52f, 10.2f, 10, Color4(0.42f, 0.28f, 0.15f));
                    glTranslatef(0.0f, 5.2f, 0.0f);
                    Renderer3D::drawBox(1.8f, 1.6f, 1.4f, trimCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 3.0f, -0.4f, 0.0f);
                        glRotatef(side * -106.0f, 0, 0, 1);
                        Renderer3D::drawCone(0.85f, 4.2f, 4, bodyCol);
                        glPopMatrix();
                    }
                } else if (setId == 2) { // Sapphire Bastion: Heavy Twin-Bitted Frozen Greataxe!
                    glTranslatef(0.0f, -5.0f, 0.0f);
                    Renderer3D::drawCylinder(0.65f, 0.65f, 12.0f, 10, trimCol);
                    glTranslatef(0.0f, 9.0f, 0.0f);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 2.6f, 0.0f, 0.0f);
                        glRotatef(side * -90.0f, 0, 0, 1);
                        Renderer3D::drawDiamondBlade(3.2f, 4.2f, 0.85f, bodyCol, glowCol);
                        glPopMatrix();
                    }
                } else if (setId == 3) { // Amethyst Arcanum: Tri-Pronged Rift Catalyst / Void Staff!
                    glTranslatef(0.0f, -5.2f, 0.0f);
                    Renderer3D::drawCylinder(0.45f, 0.52f, 10.5f, 10, trimCol);
                    glTranslatef(0.0f, 6.2f, 0.0f);
                    Renderer3D::drawTorus(2.8f, 0.30f, 8, 18, glowCol);
                    Renderer3D::drawOctahedron(1.7f, glowCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 2.4f, 0.4f, 0.0f);
                        Renderer3D::drawCone(0.55f, 3.6f, 5, bodyCol);
                        glPopMatrix();
                    }
                } else if (setId == 4) { // Crimson Valkyrie: Curved Dragon Hook-Scythe!
                    glTranslatef(0.0f, -5.0f, 0.0f);
                    Renderer3D::drawCylinder(0.50f, 0.55f, 11.5f, 10, Color4(0.24f, 0.14f, 0.14f));
                    glTranslatef(0.0f, 6.0f, 0.0f);
                    glRotatef(-58.0f, 0, 0, 1);
                    Renderer3D::drawDiamondBlade(2.1f, 6.8f, 0.65f, bodyCol, glowCol);
                } else if (setId == 5) { // Solar Imperial: Winged Halo Excalibur!
                    glTranslatef(0.0f, -4.6f, 0.0f);
                    Renderer3D::drawCylinder(0.55f, 0.55f, 3.0f, 8, trimCol);
                    glTranslatef(0.0f, 2.2f, 0.0f);
                    Renderer3D::drawTorus(2.4f, 0.32f, 8, 16, trimCol);
                    Renderer3D::drawDiamondBlade(2.2f, 9.6f, 0.8f, trimCol, glowCol);
                } else if (setId == 6) { // Prismatic Eternal: Segmented Chrono-Floating Prism Blade!
                    glTranslatef(0.0f, -4.4f, 0.0f);
                    Renderer3D::drawCylinder(0.5f, 0.5f, 2.8f, 8, trimCol);
                    glTranslatef(0.0f, 2.6f, 0.0f);
                    glRotatef(90.0f, 1, 0, 0);
                    Renderer3D::drawTorus(2.6f, 0.25f, 6, 18, glowCol);
                    glRotatef(-90.0f, 1, 0, 0);
                    for (int seg = 0; seg < 3; seg++) {
                        glPushMatrix();
                        glTranslatef(0.0f, 1.4f + seg * 2.8f, 0.0f);
                        Renderer3D::drawOctahedron(1.5f - seg * 0.28f, seg % 2 == 0 ? glowCol : trimCol);
                        glPopMatrix();
                    }
                } else { // Set 0 / Set 1: Classic / Leaf Broadsword
                    glTranslatef(0.0f, -4.5f, 0.0f);
                    Renderer3D::drawCylinder(0.55f, 0.55f, 3.0f, 8, Color4(0.32f, 0.20f, 0.12f));
                    glTranslatef(0.0f, 2.2f, 0.0f);
                    Renderer3D::drawBox(setId == 1 ? 5.6f : 4.6f, 0.95f, 1.2f, trimCol);
                    Renderer3D::drawOctahedron(0.95f, glowCol);
                    glTranslatef(0.0f, 0.6f, 0.0f);
                    Renderer3D::drawDiamondBlade(1.85f, 9.2f, 0.75f, bodyCol, glowCol);
                }
                glPopMatrix();
                break;
            }
            case GearSlot::Greaves: {
                glPushMatrix();
                if (setId == 2) { // Sapphire Bastion: Heavy Armor Tower Leg Pillars
                    glTranslatef(0.0f, 3.0f, 0.0f);
                    Renderer3D::drawBox(7.4f, 2.0f, 4.2f, trimCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 2.2f, -4.2f, 0.0f);
                        Renderer3D::drawBox(2.8f, 6.8f, 3.4f, bodyCol);
                        glPopMatrix();
                    }
                } else if (setId == 3 || setId == 6) { // Arcanum / Eternal: Flowing Battle-Tassets + Orbiting Runes
                    glTranslatef(0.0f, 2.6f, 0.0f);
                    Renderer3D::drawCylinder(3.8f, 4.6f, 5.4f, 10, bodyCol);
                    glTranslatef(0.0f, -2.6f, 0.0f);
                    glRotatef(90.0f, 1, 0, 0);
                    Renderer3D::drawTorus(4.6f, 0.28f, 6, 18, glowCol);
                } else {
                    glTranslatef(0.0f, 2.8f, 0.0f);
                    Renderer3D::drawBox(6.8f, 1.6f, 3.6f, trimCol);
                    for (float side : { -1.0f, 1.0f }) {
                        glPushMatrix();
                        glTranslatef(side * 2.0f, -3.6f, 0.0f);
                        Renderer3D::drawCylinder(1.65f, 1.35f, 6.2f, 10, bodyCol);
                        glTranslatef(0.0f, -0.4f, 1.45f);
                        if (setId == 4) Renderer3D::drawCone(0.85f, 2.2f, 5, glowCol);
                        else            Renderer3D::drawOctahedron(1.15f, glowCol);
                        glPopMatrix();
                    }
                }
                glPopMatrix();
                break;
            }
            case GearSlot::Boots:
            default: {
                for (float side : { -1.0f, 1.0f }) {
                    glPushMatrix();
                    glTranslatef(side * 2.0f, -2.0f, -0.4f);
                    if (setId == 1 || setId == 5 || setId == 6) { // Winged / Astral Striders
                        Renderer3D::drawCylinder(1.5f, 1.25f, 6.0f, 10, bodyCol);
                        glPushMatrix();
                        glTranslatef(side * 1.4f, 1.8f, -0.8f);
                        glRotatef(side * -30.0f, 0, 0, 1);
                        Renderer3D::drawDiamondBlade(1.0f, 3.2f, 0.4f, trimCol, glowCol);
                        glPopMatrix();
                    } else if (setId == 2) { // Heavy Anchor Boots
                        Renderer3D::drawBox(2.6f, 6.0f, 2.6f, bodyCol);
                    } else {
                        Renderer3D::drawCylinder(1.6f, 1.35f, 5.8f, 10, bodyCol);
                    }
                    glTranslatef(0.0f, 2.8f, 0.0f);
                    Renderer3D::drawCylinder(1.75f, 1.75f, 1.0f, 10, trimCol);
                    glTranslatef(0.0f, -5.0f, 1.2f);
                    Renderer3D::drawBox(2.5f, 1.6f, 4.4f, bodyCol);
                    if (setId == 4) { // Dragon Toe Spike
                        glTranslatef(0.0f, 0.0f, 2.4f);
                        glRotatef(90.0f, 1, 0, 0);
                        Renderer3D::drawCone(0.65f, 2.0f, 5, glowCol);
                    }
                    glPopMatrix();
                }
                break;
            }
        }
        Renderer3D::resetMaterial();
    }

    void renderGear3DViewport(float vx, float vy, float vw, float vh, uint8_t slot, uint8_t setId,
                              const Color4& rCol, int screenW, int screenH, bool isGhost, float camDist = 18.0f, uint8_t weaponKind = 0) const {
        if (vw < 8.0f || vh < 8.0f) return;
        int vpY = std::max(0, (int)std::floor((float)screenH - (vy + vh)));
        glEnable(GL_SCISSOR_TEST);
        glScissor(std::max(0, (int)vx), vpY, std::max(1, (int)vw), std::max(1, (int)vh));
        glViewport((GLint)vx, (GLint)vpY, (GLsizei)vw, (GLsizei)vh);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(38.0f, vw / (vh > 0 ? vh : 1.0f), 1.0f, 120.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        gluLookAt(0.0f, 2.2f, camDist, 0.0f, 0.2f, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float kPos[]  = { 12.0f, 18.0f, 18.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.96f, 0.90f, 1.0f };
        float kAmb[]  = { 0.36f, 0.38f, 0.44f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);

        if (!isGhost) {
            glPushMatrix();
            glTranslatef(0.0f, -5.6f, 0.0f);
            Renderer3D::setCrystalMaterial(96.0f);
            Renderer3D::setEmissive(rCol, 0.65f);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::drawTorus(4.6f, 0.22f, 6, 18, rCol);
            Renderer3D::resetMaterial();
            glPopMatrix();
        }
        glRotatef(previewRotation + (float)slot * 25.0f, 0.0f, 1.0f, 0.0f);
        drawGearPieceMesh3D(slot, setId, rCol, isGhost, weaponKind);

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);
    }

    void renderSoldier3DViewport(float vx, float vy, float vw, float vh, UnitType t, int screenW, int screenH) const {
        if (vw < 12.0f || vh < 12.0f) return;
        int vpY = std::max(0, (int)std::floor((float)screenH - (vy + vh)));
        glEnable(GL_SCISSOR_TEST);
        glScissor(std::max(0, (int)vx), vpY, std::max(1, (int)vw), std::max(1, (int)vh));
        glViewport((GLint)vx, (GLint)vpY, (GLsizei)vw, (GLsizei)vh);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(36.0f, vw / (vh > 0 ? vh : 1.0f), 1.0f, 220.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        bool tall = (t == UnitType::HeavyKnight || t == UnitType::ColossusCyclops || IsGeneralUnitType(t));
        bool mounted = (t == UnitType::MountedKnight || t == UnitType::SkyRider || t == UnitType::ThunderCavalry || t == UnitType::RoyalDragoon);
        float camZ = mounted ? 48.0f : (tall ? 44.0f : 38.0f);
        float camY = mounted ? 14.5f : 12.5f;
        float tgtY = mounted ? 11.2f : 9.6f;
        gluLookAt(0.0f, camY, camZ, 0.0f, tgtY, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float kPos[]  = { 16.0f, 26.0f, 22.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.96f, 0.90f, 1.0f };
        float kAmb[]  = { 0.36f, 0.38f, 0.45f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);

        // Glowing Arcane Character Pedestal
        Color4 tCol = GetTierRankColor(GetUnitTierRank(t));
        glPushMatrix();
        Renderer3D::setMetalMaterial(78.0f);
        Renderer3D::drawCylinder(10.5f, 9.8f, 1.4f, 20, Color4(0.12f, 0.15f, 0.22f));
        glTranslatef(0.0f, 0.9f, 0.0f);
        Renderer3D::setCrystalMaterial(98.0f);
        Renderer3D::setEmissive(tCol, 0.65f);
        glRotatef(90.0f, 1, 0, 0);
        Renderer3D::drawTorus(8.8f, 0.24f, 6, 22, tCol);
        Renderer3D::resetMaterial();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 1.2f, 0.0f);
        glRotatef(previewRotation, 0.0f, 1.0f, 0.0f);
        drawSoldierMesh3D(t);
        glPopMatrix();

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);
    }

    // Cinematic Full-Height 3D Character Stage for Generals Sanctum (multi-ring holographic pedestal + dynamic zoom + T1-T6 constellation stars)
    void renderGeneralFullStage3D(float vx, float vy, float vw, float vh, UnitType t, const Color4& roleCol,
                                  int screenW, int screenH, int viewMode, float zoomScale = 1.0f, int talentRank = 0) const {
        if (vw < 24.0f || vh < 24.0f) return;
        int vpY = std::max(0, (int)std::floor((float)screenH - (vy + vh)));
        glEnable(GL_SCISSOR_TEST);
        glScissor(std::max(0, (int)vx), vpY, std::max(1, (int)vw), std::max(1, (int)vh));
        glViewport((GLint)vx, (GLint)vpY, (GLsizei)vw, (GLsizei)vh);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(31.0f, vw / (vh > 0 ? vh : 1.0f), 1.0f, 240.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        float zf = std::clamp(zoomScale, 0.60f, 2.40f);
        float baseCamZ = (viewMode == 1) ? 43.0f : ((viewMode == 0) ? 51.0f : 53.0f);
        float baseCamY = (viewMode == 1) ? 14.5f : ((viewMode == 2) ? 14.5f : 13.5f);
        float baseTgtY = (viewMode == 1) ? 11.4f : ((viewMode == 2) ? 11.4f : 10.6f);
        float zoomFocus = std::clamp((zf - 1.0f) / 1.40f, 0.0f, 1.0f);
        float camZ = baseCamZ / zf;
        float camY = baseCamY + zoomFocus * 3.6f;
        float tgtY = baseTgtY + zoomFocus * 4.2f;
        gluLookAt(0.0f, camY, camZ, 0.0f, tgtY, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float kPos[]  = { 14.0f, 28.0f, 24.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.96f, 0.90f, 1.0f };
        float kAmb[]  = { 0.40f, 0.42f, 0.50f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);

        Color4 goldCol(1.0f, 0.84f, 0.28f);
        // Multi-ring Ascension Dais Pedestal
        glPushMatrix();
        Renderer3D::setMetalMaterial(84.0f);
        Renderer3D::drawCylinder(13.5f, 12.6f, 1.5f, 28, Color4(0.09f, 0.12f, 0.19f));
        glTranslatef(0.0f, 0.85f, 0.0f);
        Renderer3D::drawCylinder(10.6f, 10.2f, 0.9f, 24, Color4(0.14f, 0.18f, 0.27f));
        glPushMatrix();
        glRotatef(animClock * 18.0f, 0.0f, 1.0f, 0.0f);
        Renderer3D::setCrystalMaterial(98.0f);
        Renderer3D::setEmissive(goldCol, 0.55f);
        glRotatef(90.0f, 1, 0, 0);
        Renderer3D::drawTorus(11.8f, 0.22f, 6, 28, goldCol);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.45f, 0.0f);
        glRotatef(-animClock * 28.0f, 0.0f, 1.0f, 0.0f);
        Renderer3D::setCrystalMaterial(98.0f);
        Renderer3D::setEmissive(roleCol, 0.72f);
        glRotatef(90.0f, 1, 0, 0);
        Renderer3D::drawTorus(9.2f, 0.20f, 6, 24, roleCol);
        glPopMatrix();

        // 4 Orbiting Diamond Resonance Shards (or 6 Star Constellation Shards in Talents Tab) around Dais
        int orbCount = (viewMode == 5) ? 6 : 4;
        for (int p = 0; p < orbCount; p++) {
            float ang = animClock * 0.9f + (float)p * (6.2831853f / (float)orbCount);
            float radOrb = (viewMode == 5) ? 12.6f : 11.4f;
            float yOrb   = (viewMode == 5) ? (3.2f + (float)p * 1.45f + std::sin(animClock * 2.4f + (float)p) * 0.55f)
                                           : (2.2f + std::sin(animClock * 2.4f + (float)p) * 0.7f);
            bool litStar = (viewMode != 5) || (p < talentRank);
            Color4 sCol = litStar ? roleCol : Color4(0.24f, 0.28f, 0.38f);
            Color4 gCol = litStar ? goldCol : Color4(0.36f, 0.42f, 0.56f);
            glPushMatrix();
            glTranslatef(std::cos(ang) * radOrb, yOrb, std::sin(ang) * radOrb);
            glRotatef(animClock * 45.0f + (float)p * 60.0f, 0.0f, 1.0f, 0.0f);
            Renderer3D::setEmissive(sCol, litStar ? 0.88f : 0.22f);
            Renderer3D::drawDiamondBlade(litStar ? 0.72f : 0.45f, litStar ? 1.55f : 0.95f, 0.45f, sCol, gCol);
            glPopMatrix();
        }
        Renderer3D::resetMaterial();
        glPopMatrix();

        // Active 3D General Model on Dais
        glPushMatrix();
        glTranslatef(0.0f, 1.6f + std::sin(animClock * 1.8f) * 0.14f, 0.0f);
        glRotatef(previewRotation, 0.0f, 1.0f, 0.0f);
        drawSoldierMesh3D(t);
        glPopMatrix();

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);
    }

    // Side-by-side Dual-5* Character Showcase for Character Banner (clearly renders distinct General heights!)
    void renderDualGeneralStage3D(float vx, float vy, float vw, float vh, UnitType heroA, UnitType heroB,
                                  const Color4& colA, const Color4& colB, int screenW, int screenH) const {
        if (vw < 24.0f || vh < 24.0f) return;
        int vpY = std::max(0, (int)std::floor((float)screenH - (vy + vh)));
        glEnable(GL_SCISSOR_TEST);
        glScissor(std::max(0, (int)vx), vpY, std::max(1, (int)vw), std::max(1, (int)vh));
        glViewport((GLint)vx, (GLint)vpY, (GLsizei)vw, (GLsizei)vh);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(33.0f, vw / (vh > 0 ? vh : 1.0f), 1.0f, 260.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        gluLookAt(0.0f, 15.0f, 54.0f, 0.0f, 11.0f, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float kPos[]  = { 14.0f, 30.0f, 26.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.96f, 0.90f, 1.0f };
        float kAmb[]  = { 0.42f, 0.44f, 0.52f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);

        for (int s = 0; s < 2; s++) {
            float sx = (s == 0) ? -8.2f : 8.2f;
            UnitType gt = (s == 0) ? heroA : heroB;
            Color4 ec = (s == 0) ? colA : colB;

            glPushMatrix();
            glTranslatef(sx, 0.0f, 0.0f);
            Renderer3D::setMetalMaterial(84.0f);
            Renderer3D::drawCylinder(8.2f, 7.6f, 1.2f, 24, Color4(0.09f, 0.12f, 0.19f));
            glPushMatrix();
            glTranslatef(0.0f, 0.72f, 0.0f);
            glRotatef(animClock * (s == 0 ? 22.0f : -22.0f), 0.0f, 1.0f, 0.0f);
            Renderer3D::setCrystalMaterial(98.0f);
            Renderer3D::setEmissive(ec, 0.72f);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::drawTorus(6.8f, 0.18f, 6, 24, ec);
            glPopMatrix();
            Renderer3D::resetMaterial();

            glTranslatef(0.0f, 1.4f + std::sin(animClock * 1.8f + (float)s * 1.4f) * 0.14f, 0.0f);
            glRotatef(previewRotation + (s == 0 ? 14.0f : -14.0f), 0.0f, 1.0f, 0.0f);
            drawSoldierMesh3D(gt);
            glPopMatrix();
        }

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);
    }

    void drawSoldierMesh3D(UnitType t) const {
        switch (t) {
            case UnitType::Knight:              ModelDrawer::drawKnight(animClock, 0.0f, false, 1.0f); break;
            case UnitType::AscendedKnight:      ModelDrawer::drawAscendedKnight(animClock, 0.0f, false, 1.0f); break;
            case UnitType::HeavyKnight:         ModelDrawer::drawHeavyKnight(animClock, 0.0f, false, 1.0f); break;
            case UnitType::ColossusCyclops:     glScalef(0.22f, 0.22f, 0.22f); ModelDrawer::drawCyclops(animClock, 0.0f, false); break;
            case UnitType::Miner:               ModelDrawer::drawMiner(animClock, 0.0f, 35, 80, false); break;
            case UnitType::GoldCaravan:         ModelDrawer::drawGoldCaravan(animClock, 0.0f, 130, 180, true); break;
            case UnitType::ArcaneAirship:       glTranslatef(0, 6.0f, 0); ModelDrawer::drawArcaneBalloon(animClock, 0.0f, 140, 220, false, true); break;
            case UnitType::TreasuryMint:        ModelDrawer::drawTreasuryMint(animClock, 0.0f, false); break;
            case UnitType::IceMage:             ModelDrawer::drawFrostMage(animClock, 0.0f, false); break;
            case UnitType::Assassin:            ModelDrawer::drawAssassin(0.0f, animClock, false, 1.0f); break;
            case UnitType::MountedKnight:       ModelDrawer::drawMountedKnight(animClock, 0.0f, false, 1.0f); break;
            case UnitType::Paladin:             ModelDrawer::drawPaladin(animClock, 0.0f, false, 1.0f); break;
            case UnitType::Pyromancer:          ModelDrawer::drawPyromancer(animClock, 0.0f, false); break;
            case UnitType::StandardBearer:      ModelDrawer::drawStandardBearer(animClock, 0.0f, false); break;
            case UnitType::SkyRider:            ModelDrawer::drawSkyRider(animClock, 0.0f, true); break;
            case UnitType::Priest:              ModelDrawer::drawPriest(animClock, 0.0f, false); break;
            case UnitType::BattleMedic:         ModelDrawer::drawBattleMedic(animClock, 0.0f, false); break;
            case UnitType::ShieldSmith:         ModelDrawer::drawShieldSmith(animClock, 0.0f, false); break;
            case UnitType::WarDrummer:          ModelDrawer::drawWarDrummer(animClock, 0.0f, false); break;
            case UnitType::AegisKnight:         ModelDrawer::drawAegisKnight(animClock, 0.0f, false, 1.0f); break;
            case UnitType::Alchemist:           ModelDrawer::drawAlchemist(animClock, 0.0f, false); break;
            case UnitType::Bannerman:           ModelDrawer::drawBannerman(animClock, 0.0f, false); break;
            case UnitType::Chaplain:            ModelDrawer::drawChaplain(animClock, 0.0f, false); break;
            case UnitType::SupplyQuartermaster: ModelDrawer::drawSupplyQuartermaster(animClock, 0.0f, false); break;
            case UnitType::SupportThrower:      ModelDrawer::drawSupportThrower(animClock, 0.0f, false); break;
            case UnitType::HeroEmpressXuanYu:
            case UnitType::HeroSirGalahad:
            case UnitType::HeroLadyZephyr:
            case UnitType::HeroCaptainLyra:
            case UnitType::HeroGrimIronbeard:
            case UnitType::HeroLordDave:
            case UnitType::HeroChronoTraveler:
            case UnitType::HeroYume: ModelDrawer::drawHeroGeneral(t, animClock, 0.0f, false, (animClock > 0.05f)); break;
            default:
                if (IsOffBannerGeneral(t)) {
                    ModelDrawer::drawHeroGeneral(t, animClock, 0.0f, false, (animClock > 0.05f));
                } else if (GetUltimateTroopSpec(t)) {
                    ModelDrawer::drawUltimateChampion(t, animClock, 0.0f, false, 1.0f);
                } else {
                    ModelDrawer::drawSpecialistDefender(t, animClock, 0.0f, true);
                }
                break;
        }
    }

    GLuint getOrBakeSoldierAvatarTex(UnitType t, int screenW, int screenH, bool allowBake = true) const {
        if (IsGeneralUnitType(t)) {
            return AvatarLoader::getOrBakeGeneralPortraitTexture(t, screenW, screenH, allowBake);
        }
        int key = static_cast<int>(t);
        auto it = soldierAvatarCache.find(key);
        if (it != soldierAvatarCache.end()) return it->second;
        if (GLuint customTex = AvatarLoader::getOrLoadCustomAvatarTexture(t)) {
            soldierAvatarCache[key] = customTex;
            return customTex;
        }
        if (!allowBake || soldierAvatarsBakedThisFrame >= 1 || screenW < 64 || screenH < 64) return 0;
        soldierAvatarsBakedThisFrame++;

        const int sz = 48;
        Color4 rCol = GetUnitKuroRoleInfo(t).color;
        glEnable(GL_SCISSOR_TEST);
        glScissor(0, screenH - sz, sz, sz);
        glViewport(0, screenH - sz, sz, sz);
        glClearColor(rCol.r * 0.14f + 0.04f, rCol.g * 0.14f + 0.05f, rCol.b * 0.18f + 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(34.0f, 1.0f, 1.0f, 180.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        bool mounted = (t == UnitType::MountedKnight || t == UnitType::SkyRider || t == UnitType::ThunderCavalry || t == UnitType::RoyalDragoon);
        bool tall = (t == UnitType::HeavyKnight || t == UnitType::ColossusCyclops || IsGeneralUnitType(t));
        float camZ = mounted ? 34.0f : (tall ? 28.0f : 23.0f);
        float camY = mounted ? 15.0f : 13.0f;
        float tgtY = mounted ? 12.2f : 10.6f;
        gluLookAt(0.0f, camY, camZ, 0.0f, tgtY, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float kPos[]  = { 12.0f, 22.0f, 18.0f, 1.0f };
        float kDiff[] = { 1.0f, 0.96f, 0.92f, 1.0f };
        float kAmb[]  = { 0.40f, 0.42f, 0.48f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, kPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, kDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, kAmb);

        glRotatef(-24.0f, 0.0f, 1.0f, 0.0f);
        drawSoldierMesh3D(t);

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        uint8_t px[sz * sz * 4];
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, screenH - sz, sz, sz, GL_RGBA, GL_UNSIGNED_BYTE, px);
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
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, sz, sz, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
        glBindTexture(GL_TEXTURE_2D, 0);
        soldierAvatarCache[key] = texId;
        return texId;
    }

    static void drawSelectionBrackets(float x, float y, float w, float h, const Color4& col, float len = 9.0f) {
        glDisable(GL_TEXTURE_2D);
        glColor4f(col.r, col.g, col.b, col.a);
        glLineWidth(2.2f);
        glBegin(GL_LINES);
        glVertex2f(x - 2.0f, y - 2.0f);         glVertex2f(x - 2.0f + len, y - 2.0f);
        glVertex2f(x - 2.0f, y - 2.0f);         glVertex2f(x - 2.0f, y - 2.0f + len);
        glVertex2f(x + w + 2.0f, y - 2.0f);     glVertex2f(x + w + 2.0f - len, y - 2.0f);
        glVertex2f(x + w + 2.0f, y - 2.0f);     glVertex2f(x + w + 2.0f, y - 2.0f + len);
        glVertex2f(x - 2.0f, y + h + 2.0f);     glVertex2f(x - 2.0f + len, y + h + 2.0f);
        glVertex2f(x - 2.0f, y + h + 2.0f);     glVertex2f(x - 2.0f, y + h + 2.0f - len);
        glVertex2f(x + w + 2.0f, y + h + 2.0f); glVertex2f(x + w + 2.0f - len, y + h + 2.0f);
        glVertex2f(x + w + 2.0f, y + h + 2.0f); glVertex2f(x + w + 2.0f, y + h + 2.0f - len);
        glEnd();
        glLineWidth(1.0f);
    }

    static void drawDiamondPip(float cx, float cy, float r, const Color4& fill, const Color4& border) {
        glDisable(GL_TEXTURE_2D);
        glColor4f(fill.r, fill.g, fill.b, fill.a);
        glBegin(GL_QUADS);
        glVertex2f(cx, cy - r); glVertex2f(cx + r, cy); glVertex2f(cx, cy + r); glVertex2f(cx - r, cy);
        glEnd();
        glColor4f(border.r, border.g, border.b, border.a);
        glLineWidth(1.4f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(cx, cy - r); glVertex2f(cx + r, cy); glVertex2f(cx, cy + r); glVertex2f(cx - r, cy);
        glEnd();
        glLineWidth(1.0f);
    }

    static void drawOrbitRing2D(float cx, float cy, float radius, int segs, const Color4& col, float lineW = 1.4f, float rotDeg = 0.0f) {
        if (radius <= 2.0f || segs < 8) return;
        glDisable(GL_TEXTURE_2D);
        glColor4f(col.r, col.g, col.b, col.a);
        glLineWidth(lineW);
        glBegin(GL_LINE_LOOP);
        float baseRad = rotDeg * 0.01745329f;
        for (int i = 0; i < segs; i++) {
            float a = baseRad + (float)i * (6.2831853f / (float)segs);
            glVertex2f(cx + std::cos(a) * radius, cy + std::sin(a) * radius);
        }
        glEnd();
        glLineWidth(1.0f);
    }

    void drawSanctumAtmosphericBg(int screenW, int screenH, const Color4& roleCol) const {
        glDisable(GL_TEXTURE_2D);
        glBegin(GL_QUADS);
        glColor4f(0.03f, 0.05f, 0.09f, 1.0f); glVertex2f(0.0f, 0.0f);
        glColor4f(roleCol.r * 0.10f + 0.04f, roleCol.g * 0.10f + 0.06f, roleCol.b * 0.12f + 0.10f, 1.0f); glVertex2f((float)screenW, 0.0f);
        glColor4f(0.06f, 0.08f, 0.14f, 1.0f); glVertex2f((float)screenW, (float)screenH);
        glColor4f(0.03f, 0.04f, 0.08f, 1.0f); glVertex2f(0.0f, (float)screenH);
        glEnd();
        glColor4f(roleCol.r, roleCol.g, roleCol.b, 0.10f);
        glBegin(GL_TRIANGLES);
        glVertex2f((float)screenW * 0.36f, 70.0f);
        glVertex2f((float)screenW * 0.64f, 70.0f);
        glVertex2f((float)screenW * 0.50f, (float)screenH);
        glEnd();
        drawOrbitRing2D((float)screenW * 0.45f, (float)screenH * 0.44f, 220.0f, 48, Color4(roleCol.r, roleCol.g, roleCol.b, 0.09f), 1.2f, animClock * 8.0f);
        drawOrbitRing2D((float)screenW * 0.45f, (float)screenH * 0.44f, 275.0f, 48, Color4(0.96f, 0.78f, 0.28f, 0.06f), 1.0f, -animClock * 5.0f);
    }

    static std::string formatStatNum(double v) {
        if (v >= 1000000000.0) {
            char b[32]; std::snprintf(b, sizeof(b), "%.1fB", v / 1000000000.0); return b;
        }
        if (v >= 1000000.0) {
            char b[32]; std::snprintf(b, sizeof(b), "%.1fM", v / 1000000.0); return b;
        }
        return std::to_string((long long)std::llround(v));
    }

    static void drawKuroRoleEmblem(UnitRoleCat cat, float cx, float cy, float r, const Color4& col) {
        glDisable(GL_TEXTURE_2D);
        // Rotated Tactical Diamond Crest
        glColor4f(col.r * 0.20f, col.g * 0.20f, col.b * 0.24f, 0.95f);
        glBegin(GL_QUADS);
        glVertex2f(cx, cy - r); glVertex2f(cx + r, cy); glVertex2f(cx, cy + r); glVertex2f(cx - r, cy);
        glEnd();
        glColor4f(col.r, col.g, col.b, 0.98f);
        glLineWidth(2.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(cx, cy - r); glVertex2f(cx + r, cy); glVertex2f(cx, cy + r); glVertex2f(cx - r, cy);
        glEnd();
        glLineWidth(1.0f);

        float ir = r * 0.48f;
        if (cat == UnitRoleCat::Tank) { // Fortress Shield
            glBegin(GL_POLYGON);
            glVertex2f(cx - ir, cy - ir); glVertex2f(cx + ir, cy - ir);
            glVertex2f(cx + ir, cy + ir * 0.2f); glVertex2f(cx, cy + ir * 1.15f); glVertex2f(cx - ir, cy + ir * 0.2f);
            glEnd();
        } else if (cat == UnitRoleCat::MainDps) { // Twin Crossed Blades
            glLineWidth(2.4f);
            glBegin(GL_LINES);
            glVertex2f(cx - ir, cy + ir); glVertex2f(cx + ir, cy - ir);
            glVertex2f(cx - ir, cy - ir); glVertex2f(cx + ir, cy + ir);
            glEnd();
            glLineWidth(1.0f);
        } else if (cat == UnitRoleCat::Support) { // Healing Cross
            UIRenderer::drawRect(cx - ir * 0.30f, cy - ir, ir * 0.60f, ir * 2.0f, col);
            UIRenderer::drawRect(cx - ir, cy - ir * 0.30f, ir * 2.0f, ir * 0.60f, col);
        } else if (cat == UnitRoleCat::Control) { // Frost Prism
            glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy - ir); glVertex2f(cx + ir * 0.85f, cy + ir * 0.65f); glVertex2f(cx - ir * 0.85f, cy + ir * 0.65f);
            glVertex2f(cx, cy + ir); glVertex2f(cx + ir * 0.85f, cy - ir * 0.65f); glVertex2f(cx - ir * 0.85f, cy - ir * 0.65f);
            glEnd();
        } else if (cat == UnitRoleCat::Economy) { // Gold Ingot Crown
            UIRenderer::drawRect(cx - ir, cy - ir * 0.35f, ir * 2.0f, ir * 0.9f, col);
            glBegin(GL_TRIANGLES);
            glVertex2f(cx - ir, cy - ir * 0.35f); glVertex2f(cx - ir * 0.5f, cy - ir); glVertex2f(cx, cy - ir * 0.35f);
            glVertex2f(cx, cy - ir * 0.35f); glVertex2f(cx + ir * 0.5f, cy - ir); glVertex2f(cx + ir, cy - ir * 0.35f);
            glEnd();
        } else { // AoE / Sub-DPS Starburst
            glBegin(GL_TRIANGLES);
            glVertex2f(cx, cy - ir * 1.15f); glVertex2f(cx + ir * 0.45f, cy); glVertex2f(cx - ir * 0.45f, cy);
            glVertex2f(cx, cy + ir * 1.15f); glVertex2f(cx + ir * 0.45f, cy); glVertex2f(cx - ir * 0.45f, cy);
            glVertex2f(cx - ir * 1.15f, cy); glVertex2f(cx, cy - ir * 0.45f); glVertex2f(cx, cy + ir * 0.45f);
            glVertex2f(cx + ir * 1.15f, cy); glVertex2f(cx, cy - ir * 0.45f); glVertex2f(cx, cy + ir * 0.45f);
            glEnd();
        }
    }

    static void drawUnitMiniAvatar(UnitType t, float x, float y, float sz, const Color4& roleCol) {
        UIRenderer::drawRect(x, y, sz, sz, Color4(0.06f, 0.09f, 0.14f, 0.96f), true, roleCol);
        UIRenderer::drawRect(x + 2.0f, y + 2.0f, sz - 4.0f, sz - 4.0f,
                             Color4(roleCol.r * 0.24f, roleCol.g * 0.24f, roleCol.b * 0.28f, 0.85f), false);
        float cx = x + sz * 0.5f;
        float cy = y + sz * 0.5f;
        // Distinct miniature head + shoulder + weapon/role emblem
        UIRenderer::drawRect(cx - 3.5f, cy - 5.5f, 7.0f, 6.0f, Color4(0.95f, 0.86f, 0.72f), false);
        UIRenderer::drawRect(cx - 6.0f, cy + 1.0f, 12.0f, 6.0f, roleCol, false);
        GearWeaponKind wk = GetUnitRequiredWeaponKind(t);
        if (wk == GearWeaponKind::Bow) {
            UIRenderer::drawRect(cx + 4.5f, cy - 6.0f, 2.0f, 12.0f, Color4(0.96f, 0.80f, 0.32f), false);
        } else if (wk == GearWeaponKind::Staff) {
            UIRenderer::drawRect(cx + 4.5f, cy - 6.0f, 2.0f, 13.0f, Color4(0.76f, 0.52f, 1.0f), false);
            UIRenderer::drawRect(cx + 3.5f, cy - 8.0f, 4.0f, 4.0f, Color4(0.42f, 0.96f, 1.0f), false);
        } else if (wk == GearWeaponKind::Pickaxe) {
            UIRenderer::drawRect(cx - 6.0f, cy - 7.0f, 12.0f, 2.5f, Color4(1.0f, 0.84f, 0.24f), false);
        } else if (wk == GearWeaponKind::Polearm) {
            UIRenderer::drawRect(cx + 5.0f, cy - 8.0f, 2.0f, 15.0f, Color4(0.86f, 0.92f, 1.0f), false);
        } else {
            UIRenderer::drawRect(cx + 4.5f, cy - 6.5f, 2.5f, 10.0f, Color4(0.88f, 0.94f, 1.0f), false);
        }
    }


    MenuAction handleVaultForgeClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio) {
        VaultForgeLayout V = computeVaultForgeLayout(screenW, screenH);
        const auto& vault = getFilteredVaultIndices(upgrades, equipSlotFilter, vaultRarityFilter, vaultSortMode);
        if ((equipInspectedGearUid == 0 || !upgrades.findGearByUid(equipInspectedGearUid)) && !vault.empty()) {
            equipInspectedGearUid = upgrades.gearInventory[vault[0]].uid;
        }

        // Left Forge Sub-Mode Tabs: [1. ENHANCE (+0..+20)] & [2. TIER FORGE]
        float ltGap = 8.0f, ltW = (V.leftW - 24.0f - ltGap) * 0.5f;
        float ltX0 = V.leftX + 12.0f, ltX1 = ltX0 + ltW + ltGap;
        if (my >= V.leftTabY && my <= V.leftTabY + V.leftTabH) {
            if (mx >= ltX0 && mx <= ltX0 + ltW) {
                vaultLeftForgeTab = 0;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            if (mx >= ltX1 && mx <= ltX1 + ltW) {
                vaultLeftForgeTab = 1;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
        }

        // Right Header Sub-Mode Tabs: [GEAR VAULT] & [ITEMS & RELICS (24)]
        float rtW = 148.0f, rtH = 22.0f, rtY = V.rightY + 5.0f;
        float rtX1 = V.rightX + V.rightW - rtW * 2.0f - 16.0f;
        float rtX2 = V.rightX + V.rightW - rtW - 10.0f;
        if (mx >= rtX1 && mx <= rtX1 + rtW && my >= rtY && my <= rtY + rtH) {
            vaultRightMode = 0;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        if (mx >= rtX2 && mx <= rtX2 + rtW && my >= rtY && my <= rtY + rtH) {
            vaultRightMode = 1;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        if (vaultRightMode == 1) {
            int maxPg = (CRAFT_MAT_COUNT - 1) / 24;
            craftMatPage = std::clamp(craftMatPage, 0, maxPg);
            float pgY = V.rightY + 32.0f, pgH = 22.0f, pgGap = 5.0f;
            int numPages = maxPg + 1;
            float pgW = (V.rightW - 20.0f - (float)(numPages - 1) * pgGap) / (float)numPages;
            for (int p = 0; p < numPages; p++) {
                float px = V.rightX + 10.0f + (float)p * (pgW + pgGap);
                if (mx >= px && mx <= px + pgW && my >= pgY && my <= pgY + pgH) {
                    craftMatPage = p;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            float matTopY = pgY + pgH + 6.0f;
            float pad = 10.0f, gap = 6.0f;
            int cols = 6;
            float availW = V.rightW - pad * 2.0f - (float)(cols - 1) * gap;
            float sq = std::min(66.0f, std::floor(availW / (float)cols));
            float startX = V.rightX + (V.rightW - (sq * (float)cols + gap * (float)(cols - 1))) * 0.5f;
            int startIdx = craftMatPage * 24;
            int endIdx = std::min(CRAFT_MAT_COUNT, startIdx + 24);
            for (int m = startIdx; m < endIdx; m++) {
                int local = m - startIdx;
                int c = local % cols, r = local / cols;
                float bx = startX + (float)c * (sq + gap);
                float by = matTopY + (float)r * (sq + gap);
                if (mx >= bx && mx <= bx + sq && my >= by && my <= by + sq) {
                    selectedCraftMatId = m;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            float detY = matTopY + 4.0f * (sq + gap) + 6.0f;
            float uBtnW = 92.0f, uBtnH = 28.0f, uBtnY = detY + 26.0f;
            float u1X = V.rightX + V.rightW - uBtnW * 2.0f - 20.0f;
            float u5X = V.rightX + V.rightW - uBtnW - 12.0f;
            if (IsCraftMatUsable(selectedCraftMatId)) {
                if (mx >= u1X && mx <= u1X + uBtnW && my >= uBtnY && my <= uBtnY + uBtnH) {
                    std::string msg;
                    if (upgrades.useCraftMatItem(selectedCraftMatId, msg)) {
                        skillStatusToast = msg; skillStatusOk = true;
                        if (audio) audio->playGold();
                    } else {
                        skillStatusToast = "OUT OF STOCK FOR THIS ITEM!"; skillStatusOk = false;
                        if (audio) audio->playChip();
                    }
                    skillStatusAt = animClock;
                    return MenuAction::None;
                }
                if (mx >= u5X && mx <= u5X + uBtnW && my >= uBtnY && my <= uBtnY + uBtnH) {
                    int used = 0; std::string msg;
                    for (int k = 0; k < 5; k++) {
                        if (upgrades.useCraftMatItem(selectedCraftMatId, msg)) used++;
                        else break;
                    }
                    skillStatusToast = (used > 0) ? ("USED " + std::to_string(used) + "x: " + msg) : "OUT OF STOCK FOR THIS ITEM!";
                    skillStatusOk = (used > 0);
                    if (audio) (used > 0 ? audio->playGold() : audio->playChip());
                    skillStatusAt = animClock;
                    return MenuAction::None;
                }
            }
        }

        // Slot Filters (Row 1)
        for (int f = 0; f < 7; f++) {
            float fx = V.rightX + 10.0f + (float)f * (V.chipW + 4.0f);
            if (mx >= fx && mx <= fx + V.chipW && my >= V.chipY && my <= V.chipY + 22.0f) {
                equipSlotFilter = f - 1;
                equipBagScroll = 0;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
        }

        // Rarity Bucket Filters + Sort Toggle (Row 2)
        {
            float sortW = 104.0f, sortX = V.rightX + V.rightW - 10.0f - sortW;
            float rfGap = 4.0f;
            float rfAvail = sortX - (V.rightX + 10.0f) - 6.0f;
            float rfW = (rfAvail - 4.0f * rfGap) / 5.0f;
            if (my >= V.rarBarY && my <= V.rarBarY + V.rarBarH) {
                for (int b = 0; b < 5; b++) {
                    float bx = V.rightX + 10.0f + (float)b * (rfW + rfGap);
                    if (mx >= bx && mx <= bx + rfW) {
                        vaultRarityFilter = b;
                        equipBagScroll = 0;
                        if (audio) audio->playChip();
                        return MenuAction::None;
                    }
                }
                if (mx >= sortX && mx <= sortX + sortW) {
                    vaultSortMode = (vaultSortMode + 1) % 3;
                    equipBagScroll = 0;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        }

        // Left Inspector Actions: Tab 0 (FORGE +1 | BREAK | SELL) or Tab 1 (TIER FORGE)
        if (equipInspectedGearUid != 0 && upgrades.findGearByUid(equipInspectedGearUid)) {
            if (vaultLeftForgeTab == 1) {
                if (mx >= V.tierBtnX && mx <= V.tierBtnX + V.tierBtnW && my >= V.tierBtnY && my <= V.tierBtnY + V.tierBtnH) {
                    std::string msg;
                    bool ok = upgrades.upgradeGearRarity(equipInspectedGearUid, &msg);
                    skillStatusToast = msg;
                    skillStatusOk = ok;
                    skillStatusAt = animClock;
                    if (audio) (ok ? audio->playWarHorn() : audio->playChip());
                    return MenuAction::None;
                }
            } else {
            if (mx >= V.forgeBtnX && mx <= V.forgeBtnX + V.forgeBtnW && my >= V.forgeBtnY && my <= V.forgeBtnY + V.forgeBtnH) {
                if (upgrades.enhanceGearItem(equipInspectedGearUid)) {
                    const GearItem* gi = upgrades.findGearByUid(equipInspectedGearUid);
                    skillStatusToast = "FORGED! NOW +" + std::to_string(gi ? (int)gi->enhanceLevel : 0) + "/20";
                    skillStatusOk = true;
                    if (audio) audio->playWarHorn();
                } else {
                    skillStatusToast = "MAX +20 OR NEED MORE FORGE DUST / COINS!";
                    skillStatusOk = false;
                    if (audio) audio->playChip();
                }
                skillStatusAt = animClock;
                return MenuAction::None;
            }
            if (mx >= V.breakBtnX && mx <= V.breakBtnX + V.breakBtnW && my >= V.forgeBtnY && my <= V.forgeBtnY + V.forgeBtnH) {
                uint64_t d = 0, c = 0;
                uint32_t delUid = equipInspectedGearUid;
                if (upgrades.dismantleGearItem(delUid, &d, &c)) {
                    equipInspectedGearUid = 0;
                    skillStatusToast = "BROKE GEAR -> +" + std::to_string(d) + " FORGE DUST, +" + std::to_string(c) + " STONES!";
                    skillStatusOk = true;
                    if (audio) audio->playPickaxe();
                }
                skillStatusAt = animClock;
                return MenuAction::None;
            }
            if (mx >= V.sellBtnX && mx <= V.sellBtnX + V.sellBtnW && my >= V.forgeBtnY && my <= V.forgeBtnY + V.forgeBtnH) {
                const GearItem* gi = upgrades.findGearByUid(equipInspectedGearUid);
                int cGain = gi ? GetGearSalvageCoins(*gi) : 0;
                uint32_t delUid = equipInspectedGearUid;
                if (upgrades.salvageGearItem(delUid)) {
                    equipInspectedGearUid = 0;
                    skillStatusToast = "SOLD GEAR -> +" + formatCurrency(cGain) + " COINS!";
                    skillStatusOk = true;
                    if (audio) audio->playGold();
                }
                skillStatusAt = animClock;
                return MenuAction::None;
            }
            }
        }

        // Bulk Cleanup Buttons
        if (mx >= V.bulkBrkX && mx <= V.bulkBrkX + V.bulkBrkW && my >= V.bulkBrkY && my <= V.bulkBrkY + V.bulkH) {
            int coins = 0, cnt = 0;
            uint64_t d = 0, c = 0;
            cnt = upgrades.bulkDisposeUnequippedGear(static_cast<uint8_t>(GearRarity::NPlus), true, coins, d, c);
            if (cnt > 0) {
                equipInspectedGearUid = 0;
                skillStatusToast = "BROKE " + std::to_string(cnt) + " ITEMS -> +" + std::to_string(d) + " DUST!";
                skillStatusOk = true;
                if (audio) audio->playPickaxe();
            } else {
                skillStatusToast = "NO FREE T..N+ GEAR TO BREAK!";
                skillStatusOk = false;
                if (audio) audio->playChip();
            }
            skillStatusAt = animClock;
            return MenuAction::None;
        }
        if (mx >= V.bulkSellX && mx <= V.bulkSellX + V.bulkSellW && my >= V.bulkBrkY && my <= V.bulkBrkY + V.bulkH) {
            int coins = 0, cnt = 0;
            uint64_t d = 0, c = 0;
            cnt = upgrades.bulkDisposeUnequippedGear(static_cast<uint8_t>(GearRarity::NPlus), false, coins, d, c);
            if (cnt > 0) {
                equipInspectedGearUid = 0;
                skillStatusToast = "SOLD " + std::to_string(cnt) + " ITEMS -> +" + formatCurrency(coins) + " COINS!";
                skillStatusOk = true;
                if (audio) audio->playGold();
            } else {
                skillStatusToast = "NO FREE T..N+ GEAR TO SELL!";
                skillStatusOk = false;
                if (audio) audio->playChip();
            }
            skillStatusAt = animClock;
            return MenuAction::None;
        }

        // Scrollable Square Gear Vault Grid
        float availH = std::max(100.0f, V.rightY + V.rightH - V.listTopY - 8.0f);
        int tCols = std::clamp((int)((V.rightW - 12.0f) / 126.0f), 3, 6);
        SquareGridMetrics sqM = computeSquareGearGrid(V.rightX, V.listTopY, V.rightW, availH, tCols, 96.0f, 134.0f, (int)vault.size());
        equipBagScroll = std::clamp(equipBagScroll, 0, std::max(0, sqM.totalRows - sqM.visRows));
        for (int r = 0; r < sqM.visRows; r++) {
            int rowIdx = r + equipBagScroll;
            if (rowIdx >= sqM.totalRows) break;
            for (int c = 0; c < sqM.cols; c++) {
                int vIdx = rowIdx * sqM.cols + c;
                if (vIdx >= (int)vault.size()) break;
                const GearItem& g = upgrades.gearInventory[vault[vIdx]];
                float bx = sqM.startX + (float)c * (sqM.sq + sqM.gap);
                float by = sqM.startY + (float)r * (sqM.sq + sqM.gap);
                float btnH = 19.0f;
                float btnY = by + sqM.sq - btnH - 4.0f;
                float bW = (sqM.sq - 14.0f) / 3.0f;
                float fgX = bx + 4.0f;
                float bkX = fgX + bW + 3.0f;
                float slX = bkX + bW + 3.0f;
                if (mx >= fgX && mx <= fgX + bW && my >= btnY && my <= btnY + btnH) {
                    equipInspectedGearUid = g.uid;
                    if (upgrades.enhanceGearItem(g.uid)) {
                        skillStatusToast = "FORGED +1!";
                        skillStatusOk = true;
                        if (audio) audio->playWarHorn();
                    } else {
                        skillStatusToast = "NEED FORGE DUST / COINS OR MAX +20!";
                        skillStatusOk = false;
                        if (audio) audio->playChip();
                    }
                    skillStatusAt = animClock;
                    return MenuAction::None;
                }
                if (mx >= bkX && mx <= bkX + bW && my >= btnY && my <= btnY + btnH) {
                    uint64_t d = 0, cCost = 0;
                    uint32_t uid = g.uid;
                    if (upgrades.dismantleGearItem(uid, &d, &cCost)) {
                        if (equipInspectedGearUid == uid) equipInspectedGearUid = 0;
                        skillStatusToast = "BROKE -> +" + std::to_string(d) + " DUST!";
                        skillStatusOk = true;
                        if (audio) audio->playPickaxe();
                    }
                    skillStatusAt = animClock;
                    return MenuAction::None;
                }
                if (mx >= slX && mx <= slX + bW && my >= btnY && my <= btnY + btnH) {
                    int cg = GetGearSalvageCoins(g);
                    uint32_t uid = g.uid;
                    if (upgrades.salvageGearItem(uid)) {
                        if (equipInspectedGearUid == uid) equipInspectedGearUid = 0;
                        skillStatusToast = "SOLD -> +" + formatCurrency(cg) + " COINS!";
                        skillStatusOk = true;
                        if (audio) audio->playGold();
                    }
                    skillStatusAt = animClock;
                    return MenuAction::None;
                }
                if (mx >= bx && mx <= bx + sqM.sq && my >= by && my <= by + sqM.sq) {
                    equipInspectedGearUid = g.uid;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        }
        return MenuAction::None;
    }


    void renderVaultForgeTab(int screenW, int screenH, const UpgradeManager& upgrades) {
        VaultForgeLayout V = computeVaultForgeLayout(screenW, screenH);
        const auto& vault = getFilteredVaultIndices(upgrades, equipSlotFilter, vaultRarityFilter, vaultSortMode);
        if ((equipInspectedGearUid == 0 || !upgrades.findGearByUid(equipInspectedGearUid)) && !vault.empty()) {
            equipInspectedGearUid = upgrades.gearInventory[vault[0]].uid;
        }

        // Top Resource Header Strip + Material Pouch Summary
        UIRenderer::drawRect(V.pad, V.topY, (float)screenW - 2.0f * V.pad, V.resBarH, Color4(0.08f, 0.11f, 0.17f, 0.96f), true, Color4(1.0f, 0.76f, 0.24f));
        UIRenderer::drawString("VAULT: " + std::to_string((int)upgrades.gearInventory.size()) + "/" + std::to_string(UpgradeManager::MAX_GEAR_INVENTORY) + "  |  DUST: " +
                               std::to_string(upgrades.forgeDust) + "  |  STONES: " + std::to_string(upgrades.heroEnhCrystals) +
                               "  |  EXP BOOKS: W:" + std::to_string(upgrades.heroExpBooks[0]) +
                               " G:" + std::to_string(upgrades.heroExpBooks[1]) +
                               " B:" + std::to_string(upgrades.heroExpBooks[2]) +
                               " P:" + std::to_string(upgrades.heroExpBooks[3]) +
                               " Au:" + std::to_string(upgrades.heroExpBooks[4]),
                               V.pad + 14.0f, V.topY + 3.5f, 8.0f, Color4(1.0f, 0.90f, 0.42f));
        std::string matStrip = "DROPS: SCRL:" + std::to_string(upgrades.materialBag[Mat_WarScroll]) +
                               " TOME:" + std::to_string(upgrades.materialBag[Mat_ArcaneTome]) +
                               " CODEX:" + std::to_string(upgrades.materialBag[Mat_SovereignCodex]) +
                               " GRIM:" + std::to_string(upgrades.materialBag[Mat_DivineGrimoire]) +
                               " | CREST:" + std::to_string(upgrades.materialBag[Mat_BrkIronCrest]) +
                               " SIGIL:" + std::to_string(upgrades.materialBag[Mat_BrkSilverSigil]) +
                               " ORB:" + std::to_string(upgrades.materialBag[Mat_BrkCobaltOrb]) +
                               " RELIC:" + std::to_string(upgrades.materialBag[Mat_BrkCrimsonRelic]) +
                               " HEART:" + std::to_string(upgrades.materialBag[Mat_BrkSolarHeart]) +
                               " CROWN:" + std::to_string(upgrades.materialBag[Mat_BrkAstralCrown]) +
                               " | CHRONO(ACT4+):" + std::to_string(upgrades.materialBag[Mat_ChronoCore]);
        UIRenderer::drawString(matStrip, V.pad + 14.0f, V.topY + 17.5f, 6.8f, Color4(0.68f, 0.92f, 1.0f));

        // Left: Upgraded Forge Workbench (Enhance +0..+20  |  Tier Forge Rarity Ascension)
        UIRenderer::drawRect(V.leftX, V.leftY, V.leftW, V.leftH, Color4(0.07f, 0.09f, 0.14f, 0.97f), true,
                             vaultLeftForgeTab == 1 ? Color4(1.0f, 0.62f, 0.24f) : Color4(1.0f, 0.78f, 0.28f));

        float ltGap = 8.0f, ltW = (V.leftW - 24.0f - ltGap) * 0.5f;
        float ltX0 = V.leftX + 12.0f, ltX1 = ltX0 + ltW + ltGap;
        UIRenderer::drawRect(ltX0, V.leftTabY, ltW, V.leftTabH,
                             vaultLeftForgeTab == 0 ? Color4(0.24f, 0.36f, 0.54f, 0.98f) : Color4(0.10f, 0.13f, 0.20f, 0.92f),
                             true, vaultLeftForgeTab == 0 ? Color4(0.45f, 0.92f, 1.0f) : Color4(0.32f, 0.40f, 0.52f));
        UIRenderer::drawStringCentered("1. ENHANCE (+0..+20)", ltX0 + ltW * 0.5f, V.leftTabY + 6.5f, 8.0f, Color4(1, 1, 1));
        UIRenderer::drawRect(ltX1, V.leftTabY, ltW, V.leftTabH,
                             vaultLeftForgeTab == 1 ? Color4(0.46f, 0.22f, 0.12f, 0.98f) : Color4(0.10f, 0.13f, 0.20f, 0.92f),
                             true, vaultLeftForgeTab == 1 ? Color4(1.0f, 0.72f, 0.28f) : Color4(0.32f, 0.40f, 0.52f));
        UIRenderer::drawStringCentered("2. TIER FORGE (UPGRADE)", ltX1 + ltW * 0.5f, V.leftTabY + 6.5f, 8.0f, Color4(1.0f, 0.92f, 0.64f));

        const GearItem* insp = (equipInspectedGearUid != 0) ? upgrades.findGearByUid(equipInspectedGearUid) : nullptr;
        if (insp) {
            Color4 rc = GetGearRarityColor(insp->rarity, animClock, 0.2f);
            float hdrY = V.leftTabY + V.leftTabH + 8.0f;
            UIRenderer::drawString(GetGearItemDisplayName(*insp), V.leftX + 14.0f, hdrY, 9.6f, rc);
            int owner = upgrades.getGearEquipOwnerUnitIdx(insp->uid);
            UIRenderer::drawString((owner >= 0 ? "STATUS: EQUIPPED (LIVE STATS)" : "STATUS: IN BACKPACK (FREE)")
                                   + std::string("  |  PWR ") + std::to_string(GetGearPowerScore(*insp)),
                                   V.leftX + 14.0f, hdrY + 17.0f, 7.6f, owner >= 0 ? Color4(0.45f, 0.96f, 1.0f) : Color4(0.55f, 1.0f, 0.65f));

            float modSz = std::clamp(V.leftW * 0.28f, 88.0f, 128.0f);
            float modY0 = hdrY + 33.0f;
            UIRenderer::drawRect(V.leftX + 14.0f, modY0, modSz, modSz, Color4(0.03f, 0.04f, 0.08f, 0.98f), true, rc);
            renderGear3DViewport(V.leftX + 15.0f, modY0 + 1.0f, modSz - 2.0f, modSz - 2.0f,
                                 insp->slot, insp->setId, rc, screenW, screenH, false, 16.0f, insp->weaponKind);

            float sx = V.leftX + modSz + 24.0f;
            float sw = V.leftW - modSz - 34.0f;
            beginScissor(sx, modY0 - 2.0f, sw, modSz + 10.0f, screenH);
            UIRenderer::drawString("TIER: " + GetGearRarityDisplayTag(*insp) + "  |  +" + std::to_string((int)insp->enhanceLevel) + "/20",
                                   sx, modY0 + 2.0f, 8.6f, rc);
            float curMain = GetGearEnhanceMainVal(*insp);
            GearItem nextPreview = *insp;
            nextPreview.enhanceLevel = static_cast<uint8_t>(std::min<int>(20, (int)insp->enhanceLevel + 1));
            float nxtMain = GetGearEnhanceMainVal(nextPreview);
            UIRenderer::drawString("MAIN: " + FormatGearStatLine(insp->mainType, curMain) +
                                   ((vaultLeftForgeTab == 0 && insp->enhanceLevel < 20) ? (" -> " + FormatGearStatLine(insp->mainType, nxtMain)) : ""),
                                   sx, modY0 + 20.0f, 7.8f, Color4(1.0f, 0.92f, 0.45f));
            for (int k = 0; k < 5; k++) {
                UIRenderer::drawString("+ " + FormatGearStatLine(insp->subTypes[k], GetGearEnhanceSubVal(*insp, k)),
                                       sx, modY0 + 38.0f + (float)k * 14.5f, 7.2f, Color4(0.84f, 0.92f, 1.0f));
            }
            endScissor();

            if (vaultLeftForgeTab == 1) {
                // TIER FORGE WORKBENCH: Upgrade gear rarity (T -> N -> ... -> UR -> LR -> LR+1..LR+50)
                float boxY = modY0 + modSz + 10.0f;
                float boxH = std::max(84.0f, V.tierBtnY - 22.0f - boxY);
                UIRenderer::drawRect(V.leftX + 12.0f, boxY, V.leftW - 24.0f, boxH, Color4(0.05f, 0.07f, 0.12f, 0.96f), true, Color4(0.96f, 0.68f, 0.28f));

                int tCoins = 0; uint64_t tDust = 0, tCry = 0;
                bool canTierUp = GetGearTierUpgradeCost(*insp, tCoins, tDust, tCry);
                if (canTierUp) {
                    GearItem ascPrev = *insp;
                    UpgradeGearItemRarityInPlace(ascPrev);
                    Color4 curC = GetGearRarityColor(insp->rarity, animClock, 0.1f);
                    Color4 nxtC = GetGearRarityColor(ascPrev.rarity, animClock, 0.5f);
                    float midX = V.leftX + V.leftW * 0.5f;
                    UIRenderer::drawRect(V.leftX + 24.0f, boxY + 10.0f, (V.leftW - 96.0f) * 0.5f, 26.0f, GetGearRarityFillBg(insp->rarity, animClock), true, curC);
                    UIRenderer::drawStringCentered(GetGearRarityDisplayTag(*insp), V.leftX + 24.0f + (V.leftW - 96.0f) * 0.25f, boxY + 17.0f, 8.2f, curC);
                    UIRenderer::drawStringCentered("==>", midX, boxY + 16.0f, 9.6f, Color4(1.0f, 0.88f, 0.34f));
                    UIRenderer::drawRect(midX + 24.0f, boxY + 10.0f, (V.leftW - 96.0f) * 0.5f, 26.0f, GetGearRarityFillBg(ascPrev.rarity, animClock), true, nxtC);
                    UIRenderer::drawStringCentered(GetGearRarityDisplayTag(ascPrev), midX + 24.0f + (V.leftW - 96.0f) * 0.25f, boxY + 17.0f, 8.2f, nxtC);

                    float pScale = GetGearEffectiveTierScale(ascPrev.rarity, GetGearLrPlusRank(ascPrev))
                                 / std::max(0.01f, GetGearEffectiveTierScale(insp->rarity, GetGearLrPlusRank(*insp)));
                    char statPrevBuf[128];
                    std::snprintf(statPrevBuf, sizeof(statPrevBuf), "Stats x%.2f  |  MAIN: %s -> %s",
                                  pScale,
                                  FormatGearStatLine(insp->mainType, GetGearEnhanceMainVal(*insp)).c_str(),
                                  FormatGearStatLine(ascPrev.mainType, GetGearEnhanceMainVal(ascPrev)).c_str());
                    UIRenderer::drawString(statPrevBuf, V.leftX + 22.0f, boxY + 44.0f, 7.6f, Color4(0.55f, 1.0f, 0.72f));
                    std::string setNote = (insp->setId == 0 && ascPrev.setId > 0)
                        ? ("AWAKENS SET BONUS: " + std::string(GetGearSetName(ascPrev.setId)) + "!")
                        : "All 5 substats & combat power scale automatically!";
                    UIRenderer::drawString(setNote, V.leftX + 22.0f, boxY + 61.0f, 7.4f, Color4(0.76f, 0.90f, 1.0f));

                    bool dustOk = upgrades.forgeDust >= tDust;
                    bool coinOk = upgrades.treasury >= tCoins;
                    bool cryOk  = upgrades.heroEnhCrystals >= tCry;
                    bool canPayTier = dustOk && coinOk && cryOk;
                    std::string costTxt = "COST: " + std::to_string(tDust) + " Dust  +  " + formatCurrency(tCoins) + "C"
                        + (tCry > 0 ? ("  +  " + std::to_string(tCry) + " Stones") : "");
                    UIRenderer::drawString(costTxt, V.leftX + 22.0f, boxY + 79.0f, 7.8f,
                                           canPayTier ? Color4(0.48f, 1.0f, 0.66f) : Color4(1.0f, 0.56f, 0.44f));

                    if (!skillStatusToast.empty() && (animClock - skillStatusAt) < 4.0f) {
                        UIRenderer::drawString(skillStatusToast, V.leftX + 14.0f, V.tierBtnY - 18.0f, 8.0f,
                                               skillStatusOk ? Color4(0.45f, 1.0f, 0.62f) : Color4(1.0f, 0.45f, 0.38f));
                    }
                    UIRenderer::drawRect(V.tierBtnX, V.tierBtnY, V.tierBtnW, V.tierBtnH,
                                         canPayTier ? Color4(0.46f, 0.22f, 0.08f, 0.98f) : Color4(0.20f, 0.16f, 0.16f, 0.90f),
                                         true, canPayTier ? Color4(1.0f, 0.84f, 0.28f) : Color4(0.55f, 0.40f, 0.36f));
                    UIRenderer::drawStringCentered("ASCEND TIER -> " + GetGearRarityDisplayTag(ascPrev),
                                                   V.tierBtnX + V.tierBtnW * 0.5f, V.tierBtnY + 12.0f, 9.2f, Color4(1, 1, 1));
                } else {
                    UIRenderer::drawStringCentered("LR+50 MAX TIER REACHED!", V.leftX + V.leftW * 0.5f, boxY + 34.0f, 9.6f, GetGearRarityColor(static_cast<uint8_t>(GearRarity::LR), animClock));
                    UIRenderer::drawStringCentered("Select a lower-tier gear item to ascend its rarity.", V.leftX + V.leftW * 0.5f, boxY + 58.0f, 7.8f, Color4(0.76f, 0.86f, 0.96f));
                    UIRenderer::drawRect(V.tierBtnX, V.tierBtnY, V.tierBtnW, V.tierBtnH, Color4(0.22f, 0.20f, 0.12f, 0.90f), true, Color4(1.0f, 0.86f, 0.32f));
                    UIRenderer::drawStringCentered("MAX LR+50 TIER", V.tierBtnX + V.tierBtnW * 0.5f, V.tierBtnY + 12.0f, 9.0f, Color4(1.0f, 0.90f, 0.40f));
                }
            } else {
                int fCoins = 0; uint64_t fDust = 0;
                bool canEnh = GetGearEnhanceCost(*insp, fCoins, fDust);
                uint64_t dDust = 0, dCry = 0;
                GetGearDismantleRewards(*insp, dDust, dCry);
                int sCoins = GetGearSalvageCoins(*insp);

                float costY = modY0 + modSz + 14.0f;
                if (canEnh) {
                    UIRenderer::drawString("Forge +1 Cost: " + std::to_string(fDust) + " Dust + " + std::to_string(fCoins) + " Coins  (+8% Main / Lv)",
                                           V.leftX + 14.0f, costY, 7.8f, Color4(1.0f, 0.86f, 0.40f));
                } else {
                    UIRenderer::drawString("FORGE LEVEL MAXED AT +20!", V.leftX + 14.0f, costY, 8.4f, Color4(0.45f, 1.0f, 0.65f));
                }
                UIRenderer::drawString("Break Yield: +" + std::to_string(dDust) + " Dust, +" + std::to_string(dCry) + " Stones  |  Sell: +" + std::to_string(sCoins) + "C",
                                       V.leftX + 14.0f, costY + 18.0f, 7.6f, Color4(0.75f, 0.90f, 1.0f));

                if (!skillStatusToast.empty() && (animClock - skillStatusAt) < 4.0f) {
                    UIRenderer::drawString(skillStatusToast, V.leftX + 14.0f, V.forgeBtnY - 18.0f, 8.0f,
                                           skillStatusOk ? Color4(0.45f, 1.0f, 0.62f) : Color4(1.0f, 0.45f, 0.38f));
                }

                // 3 Primary Actions: FORGE +1 | BREAK -> MATS | SELL -> COINS
                bool hasResForForge = canEnh && upgrades.forgeDust >= fDust && upgrades.treasury >= fCoins;
                UIRenderer::drawRect(V.forgeBtnX, V.forgeBtnY, V.forgeBtnW, V.forgeBtnH,
                                     hasResForForge ? Color4(0.50f, 0.28f, 0.08f, 0.98f) : Color4(0.20f, 0.16f, 0.14f, 0.90f),
                                     true, hasResForForge ? Color4(1.0f, 0.84f, 0.24f) : Color4(0.52f, 0.44f, 0.36f));
                UIRenderer::drawStringCentered(canEnh ? "FORGE +1" : "MAX +20", V.forgeBtnX + V.forgeBtnW * 0.5f, V.forgeBtnY + 11.0f, 8.6f, Color4(1, 1, 1));

                UIRenderer::drawRect(V.breakBtnX, V.forgeBtnY, V.breakBtnW, V.forgeBtnH,
                                     Color4(0.16f, 0.34f, 0.52f, 0.96f), true, Color4(0.42f, 0.90f, 1.0f));
                UIRenderer::drawStringCentered("BREAK -> MATS", V.breakBtnX + V.breakBtnW * 0.5f, V.forgeBtnY + 11.0f, 8.0f, Color4(1, 1, 1));

                UIRenderer::drawRect(V.sellBtnX, V.forgeBtnY, V.sellBtnW, V.forgeBtnH,
                                     Color4(0.36f, 0.16f, 0.10f, 0.96f), true, Color4(1.0f, 0.62f, 0.24f));
                UIRenderer::drawStringCentered("SELL -> COINS", V.sellBtnX + V.sellBtnW * 0.5f, V.forgeBtnY + 11.0f, 8.0f, Color4(1, 0.90f, 0.42f));
            }
        } else {
            UIRenderer::drawStringCentered("SELECT A GEAR ITEM FROM BAG TO ENHANCE OR TIER-FORGE",
                                           V.leftX + V.leftW * 0.5f, V.leftY + V.leftH * 0.44f, 8.8f, Color4(0.75f, 0.84f, 0.96f));
        }

        // Bulk Buttons
        UIRenderer::drawRect(V.bulkBrkX, V.bulkBrkY, V.bulkBrkW, V.bulkH, Color4(0.12f, 0.26f, 0.40f, 0.95f), true, Color4(0.42f, 0.86f, 1.0f));
        UIRenderer::drawStringCentered("BREAK FREE T-N+", V.bulkBrkX + V.bulkBrkW * 0.5f, V.bulkBrkY + 8.0f, 7.6f, Color4(0.88f, 0.96f, 1.0f));

        UIRenderer::drawRect(V.bulkSellX, V.bulkBrkY, V.bulkSellW, V.bulkH, Color4(0.30f, 0.15f, 0.10f, 0.95f), true, Color4(1.0f, 0.62f, 0.24f));
        UIRenderer::drawStringCentered("SELL FREE T-N+", V.bulkSellX + V.bulkSellW * 0.5f, V.bulkBrkY + 8.0f, 7.6f, Color4(1.0f, 0.88f, 0.36f));

        // Right: Vault Switch Tabs ([GEAR VAULT] vs [RESOURCES (108)])
        UIRenderer::drawRect(V.rightX, V.rightY, V.rightW, V.rightH, Color4(0.07f, 0.10f, 0.15f, 0.96f), true, Color4(0.34f, 0.56f, 0.82f));
        UIRenderer::drawString(vaultRightMode == 1
                                   ? "GACHA RESOURCES & RELICS (108 TYPES)"
                                   : ("BACKPACK (" + std::to_string(vault.size()) + " SHOWN / " + std::to_string(upgrades.gearInventory.size()) + " TOTAL)"),
                               V.rightX + 10.0f, V.rightY + 10.0f, 8.8f, Color4(0.96f, 0.80f, 0.30f));

        float rtW = 148.0f, rtH = 22.0f, rtY = V.rightY + 5.0f;
        float rtX1 = V.rightX + V.rightW - rtW * 2.0f - 16.0f;
        float rtX2 = V.rightX + V.rightW - rtW - 10.0f;
        UIRenderer::drawRect(rtX1, rtY, rtW, rtH,
                             vaultRightMode == 0 ? Color4(0.22f, 0.42f, 0.62f, 0.98f) : Color4(0.11f, 0.15f, 0.22f, 0.92f),
                             true, vaultRightMode == 0 ? Color4(0.45f, 0.92f, 1.0f) : Color4(0.32f, 0.40f, 0.52f));
        UIRenderer::drawStringCentered("GEAR VAULT (" + std::to_string(upgrades.gearInventory.size()) + ")", rtX1 + rtW * 0.5f, rtY + 5.0f, 7.6f, Color4(1, 1, 1));
        UIRenderer::drawRect(rtX2, rtY, rtW, rtH,
                             vaultRightMode == 1 ? Color4(0.42f, 0.24f, 0.48f, 0.98f) : Color4(0.11f, 0.15f, 0.22f, 0.92f),
                             true, vaultRightMode == 1 ? Color4(1.0f, 0.68f, 0.92f) : Color4(0.32f, 0.40f, 0.52f));
        UIRenderer::drawStringCentered("RESOURCES (108)", rtX2 + rtW * 0.5f, rtY + 5.0f, 7.4f, Color4(1, 1, 1));

        if (vaultRightMode == 1) {
            int maxPg = (CRAFT_MAT_COUNT - 1) / 24;
            craftMatPage = std::clamp(craftMatPage, 0, maxPg);
            static const char* kPgLbl[5] = { "P1: CORE", "P2: ORES", "P3: ELEM/EXP", "P4: GOLD/ALCH", "P5: BOSS" };
            float pgY = V.rightY + 32.0f, pgH = 22.0f, pgGap = 5.0f;
            int numPages = maxPg + 1;
            float pgW = (V.rightW - 20.0f - (float)(numPages - 1) * pgGap) / (float)numPages;
            for (int p = 0; p < numPages; p++) {
                float px = V.rightX + 10.0f + (float)p * (pgW + pgGap);
                bool actP = (p == craftMatPage);
                UIRenderer::drawRect(px, pgY, pgW, pgH,
                                     actP ? Color4(0.24f, 0.36f, 0.54f, 0.98f) : Color4(0.10f, 0.13f, 0.20f, 0.92f),
                                     true, actP ? Color4(0.55f, 0.95f, 1.0f) : Color4(0.30f, 0.38f, 0.48f));
                UIRenderer::drawStringCentered(kPgLbl[p % 5], px + pgW * 0.5f, pgY + 5.0f, 6.8f,
                                               actP ? Color4(1.0f, 0.95f, 0.52f) : Color4(0.82f, 0.88f, 0.96f));
            }
            float matTopY = pgY + pgH + 6.0f;
            float pad = 10.0f, gap = 6.0f;
            int cols = 6;
            float availW = V.rightW - pad * 2.0f - (float)(cols - 1) * gap;
            float sq = std::min(66.0f, std::floor(availW / (float)cols));
            float startX = V.rightX + (V.rightW - (sq * (float)cols + gap * (float)(cols - 1))) * 0.5f;
            int startIdx = craftMatPage * 24;
            int endIdx = std::min(CRAFT_MAT_COUNT, startIdx + 24);
            for (int m = startIdx; m < endIdx; m++) {
                int local = m - startIdx;
                int c = local % cols, r = local / cols;
                float bx = startX + (float)c * (sq + gap);
                float by = matTopY + (float)r * (sq + gap);
                uint64_t qty = upgrades.materialBag[m];
                Color4 rc = GetCraftMatColor(m);
                bool sel = (m == selectedCraftMatId);
                DrawGachaDropSquareCard(m, bx, by, sq, "x" + std::to_string(qty), GetCraftMatShort(m), rc, sel);
            }
            float detY = matTopY + 4.0f * (sq + gap) + 6.0f;
            float detH = std::max(54.0f, V.rightY + V.rightH - detY - 8.0f);
            Color4 selCol = GetCraftMatColor(selectedCraftMatId);
            UIRenderer::drawRect(V.rightX + 10.0f, detY, V.rightW - 20.0f, detH, Color4(0.05f, 0.08f, 0.13f, 0.98f), true, selCol);
            UIRenderer::drawString(std::string(GetCraftMatName(selectedCraftMatId)) + "  [" + GetCraftMatRarityName(selectedCraftMatId) + "]  |  OWNED: " +
                                   std::to_string(upgrades.materialBag[selectedCraftMatId]),
                                   V.rightX + 20.0f, detY + 8.0f, 8.8f, selCol);
            UIRenderer::drawString(GetCraftMatDesc(selectedCraftMatId), V.rightX + 20.0f, detY + 28.0f, 7.8f, Color4(0.88f, 0.94f, 1.0f));
            if (IsCraftMatUsable(selectedCraftMatId)) {
                float uBtnW = 92.0f, uBtnH = 28.0f, uBtnY = detY + 26.0f;
                float u1X = V.rightX + V.rightW - uBtnW * 2.0f - 20.0f;
                float u5X = V.rightX + V.rightW - uBtnW - 12.0f;
                bool hasOne = upgrades.materialBag[selectedCraftMatId] > 0;
                UIRenderer::drawRect(u1X, uBtnY, uBtnW, uBtnH, hasOne ? Color4(0.14f, 0.44f, 0.24f, 0.98f) : Color4(0.18f, 0.20f, 0.26f, 0.90f),
                                     true, hasOne ? Color4(0.45f, 1.0f, 0.60f) : Color4(0.38f, 0.44f, 0.52f));
                UIRenderer::drawStringCentered("USE x1", u1X + uBtnW * 0.5f, uBtnY + 8.0f, 8.0f, Color4(1, 1, 1));
                UIRenderer::drawRect(u5X, uBtnY, uBtnW, uBtnH, hasOne ? Color4(0.16f, 0.34f, 0.52f, 0.98f) : Color4(0.18f, 0.20f, 0.26f, 0.90f),
                                     true, hasOne ? Color4(0.45f, 0.90f, 1.0f) : Color4(0.38f, 0.44f, 0.52f));
                UIRenderer::drawStringCentered("USE x5", u5X + uBtnW * 0.5f, uBtnY + 8.0f, 8.0f, Color4(1, 1, 1));
            }
            return;
        }

        // Row 1: Slot Filter Chips
        static const char* kChipLbl[7] = { "ALL", "HELM", "CHEST", "GLOVE", "WEAP", "PANTS", "BOOTS" };
        for (int f = 0; f < 7; f++) {
            float fx = V.rightX + 10.0f + (float)f * (V.chipW + 4.0f);
            bool active = (equipSlotFilter == f - 1);
            UIRenderer::drawRect(fx, V.chipY, V.chipW, 22.0f,
                                 active ? Color4(0.22f, 0.44f, 0.64f, 0.96f) : Color4(0.12f, 0.15f, 0.21f, 0.92f),
                                 true, active ? Color4(0.45f, 0.92f, 1.0f) : Color4(0.32f, 0.38f, 0.48f));
            UIRenderer::drawStringCentered(kChipLbl[f], fx + V.chipW * 0.5f, V.chipY + 5.0f, 7.6f,
                                           active ? Color4(1.0f, 0.96f, 0.68f) : Color4(0.82f, 0.88f, 0.94f));
        }
        // Row 2: Rarity Bucket Filters + Sort Toggle (Upgraded Backpack UI)
        {
            float sortW = 112.0f;
            float sortX = V.rightX + V.rightW - 10.0f - sortW;
            float rarAreaW = sortX - (V.rightX + 10.0f) - 6.0f;
            float rGap = 4.0f;
            float rW = (rarAreaW - 4.0f * rGap) / 5.0f;
            static const char* kRarGrp[5] = { "ALL TIERS", "T-N+", "U-R+", "SR-SSR+", "UR-LR" };
            static const Color4 kRarCol[5] = {
                Color4(0.82f, 0.90f, 1.0f), Color4(0.75f, 0.80f, 0.88f), Color4(0.42f, 0.88f, 1.0f),
                Color4(1.0f, 0.62f, 0.32f), Color4(1.0f, 0.86f, 0.28f)
            };
            for (int rb = 0; rb < 5; rb++) {
                float rx = V.rightX + 10.0f + (float)rb * (rW + rGap);
                bool active = (vaultRarityFilter == rb);
                UIRenderer::drawRect(rx, V.rarBarY, rW, V.rarBarH,
                                     active ? Color4(0.24f, 0.20f, 0.36f, 0.98f) : Color4(0.09f, 0.11f, 0.17f, 0.92f),
                                     true, active ? kRarCol[rb] : Color4(0.28f, 0.34f, 0.44f));
                UIRenderer::drawStringCentered(kRarGrp[rb], rx + rW * 0.5f, V.rarBarY + 5.0f, 7.0f, active ? kRarCol[rb] : Color4(0.74f, 0.80f, 0.90f));
            }
            static const char* kSortLbl[3] = { "SORT: RARITY", "SORT: POWER", "SORT: +LV" };
            UIRenderer::drawRect(sortX, V.rarBarY, sortW, V.rarBarH, Color4(0.14f, 0.24f, 0.38f, 0.96f), true, Color4(0.45f, 0.88f, 1.0f));
            UIRenderer::drawStringCentered(kSortLbl[vaultSortMode % 3], sortX + sortW * 0.5f, V.rarBarY + 5.0f, 7.0f, Color4(0.92f, 0.98f, 1.0f));
        }

        float availH = std::max(100.0f, V.rightY + V.rightH - V.listTopY - 8.0f);
        int tCols = std::clamp((int)((V.rightW - 12.0f) / 126.0f), 3, 6);
        SquareGridMetrics sqM = computeSquareGearGrid(V.rightX, V.listTopY, V.rightW, availH, tCols, 96.0f, 134.0f, (int)vault.size());
        equipBagScroll = std::clamp(equipBagScroll, 0, std::max(0, sqM.totalRows - sqM.visRows));
        if (vault.empty()) {
            UIRenderer::drawStringCentered("No matching gear in Backpack! Adjust filters or open Chests!",
                                           V.rightX + V.rightW * 0.5f, V.listTopY + 50.0f, 8.8f, Color4(0.72f, 0.80f, 0.90f));
        }
        for (int r = 0; r < sqM.visRows; r++) {
            int rowIdx = r + equipBagScroll;
            if (rowIdx >= sqM.totalRows) break;
            for (int c = 0; c < sqM.cols; c++) {
                int vIdx = rowIdx * sqM.cols + c;
                if (vIdx >= (int)vault.size()) break;
                const GearItem& g = upgrades.gearInventory[vault[vIdx]];
                float bx = sqM.startX + (float)c * (sqM.sq + sqM.gap);
                float by = sqM.startY + (float)r * (sqM.sq + sqM.gap);
                Color4 rc = GetGearRarityColor(g.rarity, animClock, (float)vIdx * 0.28f);
                Color4 scCol = getGearSetAccentColor(g.setId, animClock);
                bool sel = (g.uid == equipInspectedGearUid);
                bool eqp = (upgrades.getGearEquipOwnerUnitIdx(g.uid) >= 0);

                drawRarityBorderRect(bx, by, sqM.sq, sqM.sq, g.rarity, (float)vIdx * 0.28f, sel);
                UIRenderer::drawRect(bx + 1.0f, by + 1.0f, sqM.sq - 2.0f, 16.0f, Color4(0.05f, 0.07f, 0.12f, 0.92f));
                std::string rTag = GetGearRarityDisplayTag(g);
                UIRenderer::drawString(rTag, bx + 4.0f, by + 3.5f, rTag.size() >= 4 ? 5.6f : 6.2f, rc);
                std::string hdrR = (eqp ? std::string("EQ ") : std::string("")) + std::string(GetGearSlotShortTag(g.slot))
                                 + (g.enhanceLevel > 0 ? ("+" + std::to_string((int)g.enhanceLevel)) : "");
                UIRenderer::drawString(hdrR, bx + (rTag.size() >= 4 ? 36.0f : 30.0f), by + 3.5f, 6.0f, eqp ? Color4(0.45f, 1.0f, 0.62f) : scCol);

                float modSz = std::max(26.0f, sqM.sq - 58.0f);
                float modX = bx + (sqM.sq - modSz) * 0.5f;
                float modY = by + 19.0f;
                UIRenderer::drawRect(modX - 1.0f, modY - 1.0f, modSz + 2.0f, modSz + 2.0f, Color4(0.03f, 0.05f, 0.09f, 0.95f), true, scCol);
                renderGear3DViewport(modX, modY, modSz, modSz, g.slot, g.setId, rc, screenW, screenH, false, 16.5f, g.weaponKind);

                UIRenderer::drawStringCentered(FormatGearStatLine(g.mainType, GetGearEnhanceMainVal(g)),
                                               bx + sqM.sq * 0.5f, modY + modSz + 2.0f, 6.6f, Color4(1.0f, 0.90f, 0.34f));

                float btnH = 19.0f;
                float btnY = by + sqM.sq - btnH - 4.0f;
                float bW = (sqM.sq - 14.0f) / 3.0f;
                float fgX = bx + 4.0f;
                float bkX = fgX + bW + 3.0f;
                float slX = bkX + bW + 3.0f;
                UIRenderer::drawRect(fgX, btnY, bW, btnH, Color4(0.42f, 0.24f, 0.08f, 0.95f), true, Color4(1.0f, 0.80f, 0.24f));
                UIRenderer::drawStringCentered(g.enhanceLevel < 20 ? "+" : "M", fgX + bW * 0.5f, btnY + 4.0f, 7.2f, Color4(1, 1, 1));

                UIRenderer::drawRect(bkX, btnY, bW, btnH, Color4(0.14f, 0.30f, 0.46f, 0.95f), true, Color4(0.42f, 0.88f, 1.0f));
                UIRenderer::drawStringCentered("BRK", bkX + bW * 0.5f, btnY + 4.0f, 6.4f, Color4(1, 1, 1));

                UIRenderer::drawRect(slX, btnY, bW, btnH, Color4(0.34f, 0.16f, 0.10f, 0.95f), true, Color4(1.0f, 0.62f, 0.24f));
                UIRenderer::drawStringCentered("$" + std::to_string(GetGearSalvageCoins(g)), slX + bW * 0.5f, btnY + 4.0f, 6.2f, Color4(1.0f, 0.88f, 0.36f));
            }
        }
    }

    void render3DPreview(float vx, float vy, float vw, float vh, const SkinItem& skin, int screenW, int screenH) {
        Color4 rCol = skin.getRarityColor();
        UIRenderer::drawRect(vx, vy, vw, vh, Color4(0.03f, 0.05f, 0.08f, 0.98f), true, rCol);

        glViewport((GLint)vx, (GLint)(screenH - (vy + vh)), (GLsizei)vw, (GLsizei)vh);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(40.0f, vw / (vh > 0 ? vh : 1), 1.0f, 250.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        gluLookAt(0, 12.5f, 36.0f, 0, 9.5f, 0, 0, 1, 0);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);

        // Crisp Atelier Showroom Lighting
        glEnable(GL_LIGHT0);
        float keyPos[]  = { 18.0f, 28.0f, 24.0f, 1.0f };
        float keyDiff[] = { 1.0f, 0.96f, 0.90f, 1.0f };
        float keyAmb[]  = { 0.34f, 0.36f, 0.42f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, keyPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, keyDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, keyAmb);

        // 1. Royal Stepped Marble & Gold Pedestal with Pulsing Rarity Rune Ring
        glPushMatrix();
        Renderer3D::setMetalMaterial(75.0f);
        Renderer3D::drawCylinder(14.5f, 13.6f, 1.8f, 20, Color4(0.14f, 0.16f, 0.22f));
        glTranslatef(0, 1.1f, 0);
        Renderer3D::setGoldMaterial(92.0f);
        Renderer3D::drawCylinder(13.2f, 13.0f, 0.55f, 20, rCol);
        glTranslatef(0, 0.45f, 0);
        Renderer3D::setCrystalMaterial(100.0f);
        Renderer3D::setEmissive(rCol, 0.65f);
        glPushMatrix();
        glRotatef(90.0f, 1, 0, 0);
        glRotatef(animClock * 40.0f, 0, 0, 1);
        Renderer3D::drawTorus(11.6f, 0.22f, 8, 24, rCol);
        glPopMatrix();
        Renderer3D::resetMaterial();
        glPopMatrix();

        // Ambient Rarity Vertical Aura Cone & Orbiting Motes on Pedestal
        if (skin.rarity >= ItemRarity::Rare) {
            glPushMatrix();
            glDisable(GL_LIGHTING);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glDepthMask(GL_FALSE);
            float beamA = 0.08f + 0.04f * std::sin(animClock * 4.5f);
            Renderer3D::drawCylinder(10.5f, 5.2f, 24.0f, 16, Color4(rCol.r, rCol.g, rCol.b, beamA));
            glDepthMask(GL_TRUE);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glEnable(GL_LIGHTING);
            glPopMatrix();
        }

        // 2. Rotating High-Detail 3D Showcase Model
        glRotatef(previewRotation, 0, 1, 0);

        if (skin.category == SkinCategory::Weapon) {
            ModelDrawer::drawWeaponSkinPreview(skin, animClock);
        } else if (skin.category == SkinCategory::Armor) {
            // Articulated Full-Body Knight Showcase wearing Hovered Armor + Equipped Weapons + Pauldron VFX!
            glPushMatrix();
            glTranslatef(0.0f, 1.8f, 0.0f);
            glScalef(0.95f, 0.95f, 0.95f);

            // Armored Legs
            for (float side : { -1.0f, 1.0f }) {
                ModelDrawer::drawJointedLeg(0.0f, 6.8f, side * 1.65f, 0.0f, 0.0f, 0.0f,
                    3.6f, 3.4f, 1.35f, 1.1f, 0.9f, skin.primaryColor, skin.primaryColor, skin.accentColor, true, true);
            }
            glPushMatrix();
            glTranslatef(0.0f, 6.8f, 0.0f);
            Renderer3D::setMetalMaterial(88.0f);
            Renderer3D::drawLoftedTorso(2.6f, 3.0f, 2.7f, 3.5f, 3.8f, 4.4f, 7.6f, 12, skin.primaryColor);
            // Surcoat Tabard & Gilded Emblem
            Renderer3D::setClothMaterial();
            glPushMatrix();
            glTranslatef(0.35f, 3.4f, 0.0f);
            Renderer3D::drawBox(3.8f, 6.2f, 3.8f, skin.secondaryColor);
            glTranslatef(1.9f, 0.4f, 0.0f);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawOctahedron(1.25f, skin.accentColor);
            glPopMatrix();
            // Flowing Cape
            glPushMatrix();
            glTranslatef(-2.3f, 3.2f, 0.0f);
            glRotatef(12.0f + std::sin(animClock * 3.5f) * 5.0f, 0, 0, 1);
            Renderer3D::drawBox(0.35f, 9.5f, 4.4f, skin.secondaryColor);
            glPopMatrix();
            // Helmet & Royal Crest
            glPushMatrix();
            glTranslatef(0.15f, 9.8f, 0.0f);
            Renderer3D::drawHumanFace(1.12f, ModelDrawer::colSkin(), Color4(0.25f, 0.65f, 1.0f), false);
            glPushMatrix();
            glTranslatef(-0.15f, 1.7f, 0.0f);
            Renderer3D::setMetalMaterial(90.0f);
            Renderer3D::drawDome(3.0f, 6, 12, skin.primaryColor);
            glTranslatef(0.0f, -0.4f, 0.0f);
            Renderer3D::drawCylinder(3.35f, 3.0f, 0.55f, 12, skin.accentColor);
            glTranslatef(-1.6f, 2.2f, 0.0f);
            Renderer3D::drawCapsule(0.85f, 3.0f, 8, skin.secondaryColor);
            glPopMatrix();
            glPopMatrix();
            // Tiered Armored Pauldrons + Armor Aura VFX!
            ModelDrawer::drawArmorSkinFlourishes(7.2f, 3.9f, animClock, &skin);
            // Knight Arms Holding Player's Equipped Sword & Shield!
            ModelDrawer::withArticulatedArm(
                0.0f, 6.9f, 3.7f, 22.0f, 8.0f, 0.0f, 3.3f, 36.0f, 3.1f, 1.3f, 1.05f, 0.85f,
                skin.primaryColor, skin.accentColor, Color4(0.22f, 0.23f, 0.26f), true, skin.primaryColor, skin.accentColor,
                [&]() {
                    glRotatef(-75.0f, 0, 0, 1);
                    ModelDrawer::drawStyledSword(14.5f, 1.55f, animClock);
                }
            );
            ModelDrawer::withArticulatedArm(
                0.0f, 6.9f, -3.7f, 20.0f, -8.0f, -18.0f, 3.3f, 32.0f, 3.0f, 1.3f, 1.05f, 0.85f,
                skin.primaryColor, skin.accentColor, Color4(0.22f, 0.23f, 0.26f), true, skin.primaryColor, skin.accentColor,
                [&]() {
                    glTranslatef(0.8f, 0.8f, -1.2f);
                    glRotatef(108.0f, 0, 1, 0);
                    ModelDrawer::drawStyledShield(7.8f, 11.8f, 1.9f, animClock, skin.secondaryColor);
                }
            );
            glPopMatrix();
            glPopMatrix();
        } else if (skin.category == SkinCategory::CastleWall) {
            // Detailed Gothic Gatehouse Bastion Diorama with Torches, Banners & Spire VFX
            glPushMatrix();
            glTranslatef(0, 1.6f, 0);
            // Stepped Ashlar Base Plinth
            Renderer3D::drawBox(16.5f, 3.5f, 16.5f, skin.secondaryColor);
            glTranslatef(0, 8.5f, 0);
            Renderer3D::drawBox(14.2f, 13.5f, 14.2f, skin.primaryColor);
            // Vaulted Gate Portal Archway
            glPushMatrix();
            glTranslatef(7.2f, -3.5f, 0.0f);
            Renderer3D::drawBox(0.8f, 7.2f, 5.4f, Color4(0.08f, 0.08f, 0.10f));
            glPopMatrix();
            // Corner Buttresses + Flickering Torch Braziers
            for (float sz : { -6.6f, 6.6f }) {
                glPushMatrix();
                glTranslatef(6.2f, 1.5f, sz);
                Renderer3D::drawBox(2.2f, 11.0f, 2.2f, skin.secondaryColor);
                glTranslatef(0.5f, 6.2f, 0.0f);
                Renderer3D::setCrystalMaterial(90.0f);
                Renderer3D::setEmissive(skin.accentColor, 0.85f);
                float fp = 1.0f + 0.25f * std::sin(animClock * 14.0f + sz);
                Renderer3D::drawDome(1.1f * fp, 5, 8, skin.accentColor);
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
            // Corbel Rampart & Crenellations
            glTranslatef(0, 7.6f, 0);
            Renderer3D::drawBox(16.8f, 2.4f, 16.8f, skin.secondaryColor);
            for (float bx : { -6.5f, 0.0f, 6.5f }) {
                for (float bz : { -6.5f, 6.5f }) {
                    glPushMatrix();
                    glTranslatef(bx, 2.2f, bz);
                    Renderer3D::drawBox(2.6f, 2.6f, 2.6f, skin.primaryColor);
                    glPopMatrix();
                }
            }
            // Gothic Conical Spire & Heraldic Finial
            glTranslatef(0, 6.5f, 0);
            Renderer3D::drawCone(10.5f, 11.5f, 14, skin.accentColor);
            glTranslatef(0, 6.2f, 0);
            Renderer3D::setGoldMaterial();
            Renderer3D::drawSphere(1.4f, 8, 8, Color4(0.98f, 0.84f, 0.24f));
            Renderer3D::resetMaterial();
            if (skin.vfxStyle != SkinVfxStyle::Clean) {
                glTranslatef(0, -14.0f, 0);
                Renderer3D::drawSkinVfxAura(animClock, static_cast<int>(skin.vfxStyle), skin.glowIntensity * 0.8f, skin.primaryColor, skin.accentColor, 10.5f, 18.0f);
            }
            glPopMatrix();
        } else if (skin.category == SkinCategory::FlyingSquadron) {
            glPushMatrix();
            if (skin.name.find("Valkyrie") != std::string::npos) {
                glTranslatef(0, -1.2f, 0);
                glScalef(1.18f, 1.18f, 1.18f);
                ModelDrawer::drawSpecialistDefender(UnitType::Valkyrie, animClock, 0.0f, true);
            } else if (skin.name.find("Dragonhawk") != std::string::npos) {
                glTranslatef(0, -1.5f, 0);
                glScalef(1.14f, 1.14f, 1.14f);
                ModelDrawer::drawSkyRider(animClock, 0.0f, true);
                glTranslatef(0, 6.0f, 0);
                Renderer3D::drawSkinVfxAura(animClock, static_cast<int>(SkinVfxStyle::SolarFire), 1.0f, skin.primaryColor, skin.accentColor, 9.5f, 16.0f);
            } else {
                glTranslatef(0, -1.5f, 0);
                glScalef(1.12f, 1.12f, 1.12f);
                ModelDrawer::drawSkyRider(animClock, 0.0f, true);
            }
            glPopMatrix();
        } else if (skin.category == SkinCategory::SupportTroops) {
            glPushMatrix();
            glTranslatef(0, -1.2f, 0);
            glScalef(1.18f, 1.18f, 1.18f);
            if (skin.variantIndex >= 1000) {
                ModelDrawer::drawSpecialistDefender(static_cast<UnitType>(skin.variantIndex - 1000), animClock, 0.0f, true);
            } else if (skin.name.find("Priest") != std::string::npos) {
                ModelDrawer::drawPriest(animClock, 0.0f);
            } else if (skin.name.find("Medic") != std::string::npos) {
                ModelDrawer::drawBattleMedic(animClock, 0.0f);
            } else if (skin.name.find("Runesmith") != std::string::npos || skin.name.find("Shield") != std::string::npos) {
                ModelDrawer::drawShieldSmith(animClock, 0.0f);
            } else if (skin.name.find("Drummer") != std::string::npos) {
                ModelDrawer::drawWarDrummer(animClock, 0.0f);
            } else if (skin.name.find("Aegis") != std::string::npos) {
                ModelDrawer::drawAegisKnight(animClock, 0.0f);
            } else if (skin.name.find("Alchemist") != std::string::npos) {
                ModelDrawer::drawAlchemist(animClock, 0.0f);
            } else if (skin.name.find("Herald") != std::string::npos || skin.name.find("Bannerman") != std::string::npos) {
                ModelDrawer::drawBannerman(animClock, 0.0f);
            } else if (skin.name.find("Chaplain") != std::string::npos) {
                ModelDrawer::drawChaplain(animClock, 0.0f);
            } else if (skin.name.find("Quartermaster") != std::string::npos) {
                ModelDrawer::drawSupplyQuartermaster(animClock, 0.0f);
            } else {
                ModelDrawer::drawSupportThrower(animClock, 0.0f);
            }
            glPopMatrix();
        }

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        glDisable(GL_DEPTH_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);
    }

    static std::vector<size_t> getSortedTrainingCoreIndices(const UpgradeManager& upgrades) {
        std::vector<size_t> idx(upgrades.trainingCores.size());
        for (size_t i = 0; i < idx.size(); i++) idx[i] = i;
        std::sort(idx.begin(), idx.end(), [&](size_t a, size_t b) {
            const auto& ca = upgrades.trainingCores[a];
            const auto& cb = upgrades.trainingCores[b];
            if (ca.totalScore != cb.totalScore) return ca.totalScore > cb.totalScore;
            return ca.uid > cb.uid;
        });
        return idx;
    }

    MenuAction handleTrainingCampClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio) {
        const auto& soldiers = getEquipableSoldiersRef(upgrades);
        if (!soldiers.empty()) equipSelectedUnitIdx = std::clamp(equipSelectedUnitIdx, 0, (int)soldiers.size() - 1);
        UnitType selUnit = soldiers.empty() ? UnitType::Knight : soldiers[equipSelectedUnitIdx].first;
        TrainingCampLayout T = computeTrainingCampLayout(screenW, screenH);

        // Soldier roster [P1] + selection
        if (mx >= T.unitTopBtnX && mx <= T.unitTopBtnX + T.unitTopBtnW && my >= T.unitTopBtnY && my <= T.unitTopBtnY + T.unitTopBtnH) {
            equipUnitScroll = 0;
            equipSelectedUnitIdx = 0;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        AvatarGridMetrics gm = computeAvatarGrid(T.col1X, T.col1W, T.topY, T.colH, 3, (int)soldiers.size());
        equipUnitScroll = std::clamp(equipUnitScroll, 0, std::max(0, gm.totalRows - gm.visRows));
        for (int r = 0; r < gm.visRows; r++) {
            int rowIdx = r + equipUnitScroll;
            if (rowIdx >= gm.totalRows) break;
            for (int c = 0; c < gm.cols; c++) {
                int idx = rowIdx * gm.cols + c;
                if (idx >= (int)soldiers.size()) break;
                float tx = gm.startX + (float)c * (gm.sq + gm.gap);
                float ty = gm.startY + (float)r * (gm.sq + gm.gap);
                if (mx >= tx && mx <= tx + gm.sq && my >= ty && my <= ty + gm.sq) {
                    equipSelectedUnitIdx = idx;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        }

        if (!upgrades.trainingSession.active) {
            if (!upgrades.isSupportUnlocked(selUnit)) {
                if ((mx >= T.clrMentX && mx <= T.clrMentX + T.clrMentW && my >= T.clrMentY && my <= T.clrMentY + T.clrMentH) ||
                    (mx >= T.startBtnX && mx <= T.startBtnX + T.startBtnW && my >= T.startBtnY && my <= T.startBtnY + T.startBtnH) ||
                    (my >= T.mentorY && my <= T.mentorY + T.mentorH)) {
                    int reqSt = UpgradeManager::getTroopUnlockStage(selUnit);
                    trainingLogMsg = "LOCKED SOLDIER (VIEW ONLY) — UNLOCK AT STAGE " + FormatStageCode(reqSt) + "!";
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
                if (mx >= T.portX && mx <= T.portX + T.portW && my >= T.portY && my <= T.portY + T.portH) {
                    isDraggingPreview = true;
                    dragLastX = mx;
                }
                return MenuAction::None;
            }
            if (mx >= T.clrMentX && mx <= T.clrMentX + T.clrMentW && my >= T.clrMentY && my <= T.clrMentY + T.clrMentH) {
                upgrades.clearAllTrainingMentors();
                trainingLogMsg = "CLEARED ALL 9 MENTOR SLOTS.";
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            for (int i = 0; i < 9; i++) {
                if (mx >= T.mentorSlotX[i] && mx <= T.mentorSlotX[i] + T.mentorSlotW &&
                    my >= T.mentorSlotY && my <= T.mentorSlotY + T.mentorSlotH) {
                    if (upgrades.isTrainingMentorSlotOccupied(i, false)) {
                        upgrades.clearTrainingMentorSlot(i);
                        trainingLogMsg = "REMOVED MENTOR FROM SLOT #" + std::to_string(i + 1) + ".";
                        if (audio) audio->playChip();
                    }
                    return MenuAction::None;
                }
            }
            for (int g = 0; g < UpgradeManager::MENTOR_GENERAL_COUNT; g++) {
                if (mx >= T.genPickX[g] && mx <= T.genPickX[g] + T.genPickW &&
                    my >= T.genPickY && my <= T.genPickY + T.genPickH) {
                    UnitType gen = UpgradeManager::GetMentorGeneralByIndex(g);
                    if (upgrades.assignMentorToNextFreeSlot(gen)) {
                        bool isFav = (gen == UpgradeManager::GetFavoriteGeneralForSoldier(selUnit));
                        trainingLogMsg = std::string("ASSIGNED ") + UpgradeManager::GetMentorGeneralShortName(gen) +
                                         (isFav ? " (FAVORITE 2x BOOST!)" : " TO MENTOR DECK.");
                        if (audio) audio->playChip();
                    } else {
                        trainingLogMsg = "ALL 9 MENTOR SLOTS ARE FULL! CLICK A SLOT ABOVE TO REMOVE ONE.";
                    }
                    return MenuAction::None;
                }
            }
            if (mx >= T.startBtnX && mx <= T.startBtnX + T.startBtnW && my >= T.startBtnY && my <= T.startBtnY + T.startBtnH) {
                if (upgrades.startTrainingCareer(selUnit)) {
                    trainingLogMsg = "STARTED 1-MONTH TRAINING FOR " + (soldiers.empty() ? std::string("SOLDIER") : soldiers[equipSelectedUnitIdx].second) +
                                     " WITH TURN-1 MENTOR BOOSTS!";
                    if (audio) audio->playWarHorn();
                }
                return MenuAction::None;
            }
            if (upgrades.trainingSession.lastMintedCoreUid != 0 &&
                mx >= T.quickEqX && mx <= T.quickEqX + T.quickEqW && my >= T.quickEqY && my <= T.quickEqY + T.quickEqH) {
                if (upgrades.equipTrainingCoreToUnit(selUnit, upgrades.trainingSession.lastMintedCoreUid)) {
                    trainingLogMsg = "EQUIPPED NEW TRAINING CORE TO SELECTED SOLDIER!";
                    if (audio) audio->playGold();
                }
                return MenuAction::None;
            }
            return MenuAction::None;
        }

        // Active 60-Turn Session: 5 Stat Drills (0..4)
        for (int i = 0; i < 5; i++) {
            if (mx >= T.drillX[i] && mx <= T.drillX[i] + T.drillW && my >= T.drillY && my <= T.drillY + T.drillH) {
                upgrades.executeTrainingTurn(i, trainingLogMsg, true);
                if (audio) {
                    if (!upgrades.trainingSession.active) audio->playGold();
                    else audio->playSwordSlash();
                }
                return MenuAction::None;
            }
        }
        // Bottom 3 Manual Controls: [REST] [MORALE] [ABANDON] (No Auto Training)
        for (int i = 0; i < 3; i++) {
            if (mx >= T.ctrlX[i] && mx <= T.ctrlX[i] + T.ctrlW && my >= T.ctrlY && my <= T.ctrlY + T.ctrlH) {
                if (i == 0) upgrades.executeTrainingTurn(5, trainingLogMsg, true);
                else if (i == 1) upgrades.executeTrainingTurn(6, trainingLogMsg, true);
                else {
                    upgrades.abandonTrainingCareer();
                    trainingLogMsg = "TRAINING SESSION CANCELLED.";
                }
                if (audio) audio->playChip();
                return MenuAction::None;
            }
        }
        // Portrait 3D viewport drag-to-rotate (manual only)
        if (mx >= T.portX && mx <= T.portX + T.portW && my >= T.portY && my <= T.portY + T.portH) {
            isDraggingPreview = true;
            dragLastX = mx;
            return MenuAction::None;
        }
        return MenuAction::None;
    }

    MenuAction handleCoreEquipClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio) {
        const auto& soldiers = getEquipableSoldiersRef(upgrades);
        if (!soldiers.empty()) equipSelectedUnitIdx = std::clamp(equipSelectedUnitIdx, 0, (int)soldiers.size() - 1);
        UnitType selUnit = soldiers.empty() ? UnitType::Knight : soldiers[equipSelectedUnitIdx].first;
        CoreEquipLayout C = computeCoreEquipLayout(screenW, screenH);

        // 1. Soldier Roster
        if (mx >= C.unitTopBtnX && mx <= C.unitTopBtnX + C.unitTopBtnW && my >= C.unitTopBtnY && my <= C.unitTopBtnY + C.unitTopBtnH) {
            equipUnitScroll = 0;
            equipSelectedUnitIdx = 0;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        AvatarGridMetrics gm = computeAvatarGrid(C.col1X, C.col1W, C.topY, C.colH, 3, (int)soldiers.size());
        equipUnitScroll = std::clamp(equipUnitScroll, 0, std::max(0, gm.totalRows - gm.visRows));
        for (int r = 0; r < gm.visRows; r++) {
            int rowIdx = r + equipUnitScroll;
            if (rowIdx >= gm.totalRows) break;
            for (int c = 0; c < gm.cols; c++) {
                int idx = rowIdx * gm.cols + c;
                if (idx >= (int)soldiers.size()) break;
                float tx = gm.startX + (float)c * (gm.sq + gm.gap);
                float ty = gm.startY + (float)r * (gm.sq + gm.gap);
                if (mx >= tx && mx <= tx + gm.sq && my >= ty && my <= ty + gm.sq) {
                    equipSelectedUnitIdx = idx;
                    if (const auto* eq = upgrades.getEquippedTrainingCore(soldiers[idx].first)) coreInspectedUid = eq->uid;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        }

        // 2. Center Actions: [UNEQUIP] / [AUTO BEST] (blocked for locked soldiers — view only!)
        bool selUnlocked = upgrades.isSupportUnlocked(selUnit);
        if (mx >= C.unallX && mx <= C.unallX + C.unallW && my >= C.autoY && my <= C.autoY + C.autoH) {
            if (selUnlocked) upgrades.unequipTrainingCoreFromUnit(selUnit);
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        if (mx >= C.autoX && mx <= C.autoX + C.autoW && my >= C.autoY && my <= C.autoY + C.autoH) {
            if (selUnlocked && upgrades.autoEquipBestTrainingCore(selUnit)) {
                if (const auto* eq = upgrades.getEquippedTrainingCore(selUnit)) coreInspectedUid = eq->uid;
                if (audio) audio->playGold();
            } else if (audio) audio->playChip();
            return MenuAction::None;
        }

        // 3. Right Inspector Actions: [EQUIP CORE] & [SELL CORE]
        auto sortedIdx = getSortedTrainingCoreIndices(upgrades);
        if ((coreInspectedUid == 0 || !upgrades.findTrainingCoreByUid(coreInspectedUid)) && !sortedIdx.empty()) {
            coreInspectedUid = upgrades.trainingCores[sortedIdx[0]].uid;
        }
        if (coreInspectedUid != 0 && upgrades.findTrainingCoreByUid(coreInspectedUid)) {
            if (mx >= C.eqBtnX && mx <= C.eqBtnX + C.eqBtnW && my >= C.eqBtnY && my <= C.eqBtnY + C.eqBtnH) {
                if (selUnlocked && upgrades.equipTrainingCoreToUnit(selUnit, coreInspectedUid) && audio) audio->playGold();
                else if (audio) audio->playChip();
                return MenuAction::None;
            }
            if (mx >= C.sellBtnX && mx <= C.sellBtnX + C.sellBtnW && my >= C.sellBtnY && my <= C.sellBtnY + C.sellBtnH) {
                uint32_t del = coreInspectedUid;
                if (upgrades.salvageTrainingCore(del)) {
                    coreInspectedUid = 0;
                    if (audio) audio->playGold();
                }
                return MenuAction::None;
            }
        }

        // 4. [P1] Top & Scrollable Core Cards
        if (mx >= C.page1BtnX && mx <= C.page1BtnX + C.page1BtnW && my >= C.page1BtnY && my <= C.page1BtnY + C.page1BtnH) {
            coreBagScroll = 0;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        float bagAreaH = std::max(80.0f, C.topY + C.colH - C.bagTopY - 8.0f);
        int visRows = std::max(1, (int)((bagAreaH + C.bGap) / (C.bCardH + C.bGap)));
        int totalRows = std::max(1, ((int)sortedIdx.size() + 1) / 2);
        coreBagScroll = std::clamp(coreBagScroll, 0, std::max(0, totalRows - visRows));
        float cardW = (C.col3W - 22.0f) * 0.5f;
        for (int r = 0; r < visRows; r++) {
            int rowIdx = r + coreBagScroll;
            if (rowIdx >= totalRows) break;
            for (int col = 0; col < 2; col++) {
                int sIdx = rowIdx * 2 + col;
                if (sIdx >= (int)sortedIdx.size()) break;
                float cx = C.col3X + 8.0f + (float)col * (cardW + 6.0f);
                float cy = C.bagTopY + (float)r * (C.bCardH + C.bGap);
                if (mx >= cx && mx <= cx + cardW && my >= cy && my <= cy + C.bCardH) {
                    const auto& core = upgrades.trainingCores[sortedIdx[sIdx]];
                    coreInspectedUid = core.uid;
                    if (selUnlocked) {
                        upgrades.equipTrainingCoreToUnit(selUnit, core.uid);
                        if (audio) audio->playGold();
                    } else if (audio) {
                        audio->playChip();
                    }
                    return MenuAction::None;
                }
            }
        }
        if (mx >= C.portX && mx <= C.portX + C.portW && my >= C.portY && my <= C.portY + C.portH) {
            isDraggingPreview = true;
            dragLastX = mx;
            return MenuAction::None;
        }
        return MenuAction::None;
    }

    void renderTrainingCampTab(int screenW, int screenH, const UpgradeManager& upgrades) {
        soldierAvatarsBakedThisFrame = 0;
        const auto& soldiers = getEquipableSoldiersRef(upgrades);
        if (!soldiers.empty()) equipSelectedUnitIdx = std::clamp(equipSelectedUnitIdx, 0, (int)soldiers.size() - 1);
        UnitType selUnit = soldiers.empty() ? UnitType::Knight : soldiers[equipSelectedUnitIdx].first;
        std::string selName = soldiers.empty() ? "Kingdom Knight" : soldiers[equipSelectedUnitIdx].second;
        TrainingCampLayout T = computeTrainingCampLayout(screenW, screenH);

        // Left Roster
        UIRenderer::drawRect(T.col1X, T.topY, T.col1W, T.colH, Color4(0.08f, 0.11f, 0.16f, 0.95f), true, Color4(0.32f, 0.50f, 0.72f));
        UIRenderer::drawString("SOLDIERS ROSTER", T.col1X + 10.0f, T.topY + 11.0f, 9.2f, Color4(0.55f, 0.90f, 1.0f));
        UIRenderer::drawRect(T.unitTopBtnX, T.unitTopBtnY, T.unitTopBtnW, T.unitTopBtnH, Color4(0.16f, 0.24f, 0.36f, 0.95f), true, Color4(0.45f, 0.85f, 1.0f));
        UIRenderer::drawStringCentered("P1", T.unitTopBtnX + T.unitTopBtnW * 0.5f, T.unitTopBtnY + 4.0f, 8.0f, Color4(1, 1, 1));
        AvatarGridMetrics gm = computeAvatarGrid(T.col1X, T.col1W, T.topY, T.colH, 3, (int)soldiers.size());
        equipUnitScroll = std::clamp(equipUnitScroll, 0, std::max(0, gm.totalRows - gm.visRows));
        beginScissor(T.col1X + 2.0f, T.topY + 32.0f, T.col1W - 4.0f, T.colH - 36.0f, screenH);
        for (int r = 0; r < gm.visRows; r++) {
            int rowIdx = r + equipUnitScroll;
            if (rowIdx >= gm.totalRows) break;
            for (int c = 0; c < gm.cols; c++) {
                int idx = rowIdx * gm.cols + c;
                if (idx >= (int)soldiers.size()) break;
                float tx = gm.startX + (float)c * (gm.sq + gm.gap);
                float ty = gm.startY + (float)r * (gm.sq + gm.gap);
                bool sel = (idx == equipSelectedUnitIdx);
                UnitType ut = soldiers[idx].first;
                bool unlocked = upgrades.isSupportUnlocked(ut);
                UnitRoleInfo uRole = GetUnitKuroRoleInfo(ut);
                const auto* eqCore = upgrades.getEquippedTrainingCore(ut);
                UIRenderer::drawRect(tx, ty, gm.sq, gm.sq,
                                     sel ? Color4(0.16f, 0.28f, 0.42f, 0.98f) : (unlocked ? Color4(0.06f, 0.09f, 0.14f, 0.95f) : Color4(0.05f, 0.05f, 0.08f, 0.92f)),
                                     true, sel ? Color4(1.0f, 0.90f, 0.32f) : (unlocked ? Color4(uRole.color.r, uRole.color.g, uRole.color.b, 0.75f) : Color4(0.45f, 0.22f, 0.24f, 0.80f)));
                GLuint avTex = getOrBakeSoldierAvatarTex(ut, screenW, screenH);
                if (avTex != 0) {
                    glEnable(GL_TEXTURE_2D);
                    glBindTexture(GL_TEXTURE_2D, avTex);
                    glColor4f(unlocked ? 1.0f : 0.42f, unlocked ? 1.0f : 0.42f, unlocked ? 1.0f : 0.48f, 1.0f);
                    glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2f(tx + 2.0f, ty + 2.0f);
                    glTexCoord2f(1.0f, 1.0f); glVertex2f(tx + gm.sq - 2.0f, ty + 2.0f);
                    glTexCoord2f(1.0f, 0.0f); glVertex2f(tx + gm.sq - 2.0f, ty + gm.sq - 2.0f);
                    glTexCoord2f(0.0f, 0.0f); glVertex2f(tx + 2.0f, ty + gm.sq - 2.0f);
                    glEnd();
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glDisable(GL_TEXTURE_2D);
                } else {
                    drawUnitMiniAvatar(ut, tx + 2.0f, ty + 2.0f, gm.sq - 4.0f, uRole.color);
                }
                beginScissor(T.col1X + 2.0f, T.topY + 32.0f, T.col1W - 4.0f, T.colH - 36.0f, screenH);
                if (!unlocked) {
                    UIRenderer::drawRect(tx + 3.0f, ty + 3.0f, 34.0f, 12.0f, Color4(0.38f, 0.10f, 0.12f, 0.92f), true, Color4(1.0f, 0.42f, 0.40f));
                    UIRenderer::drawStringCentered("LOCK", tx + 20.0f, ty + 4.5f, 6.0f, Color4(1.0f, 0.85f, 0.80f));
                } else if (eqCore) {
                    Color4 gc = UpgradeManager::GetTrainingGradeColor(eqCore->grade);
                    UIRenderer::drawRect(tx + gm.sq - 26.0f, ty + 3.0f, 23.0f, 12.0f, Color4(0.04f, 0.08f, 0.14f, 0.92f), true, gc);
                    UIRenderer::drawStringCentered(UpgradeManager::GetTrainingGradeName(eqCore->grade), tx + gm.sq - 14.5f, ty + 4.5f, 6.2f, gc);
                }
                UIRenderer::drawRect(tx + 1.0f, ty + gm.sq - 17.0f, gm.sq - 2.0f, 16.0f, Color4(0.03f, 0.05f, 0.09f, 0.86f), false);
                UIRenderer::drawStringCentered(shortRosterName(soldiers[idx].second, 10), tx + gm.sq * 0.5f, ty + gm.sq - 14.0f, 6.4f,
                                               sel ? Color4(1.0f, 0.95f, 0.48f) : (unlocked ? Color4(0.92f, 0.96f, 1.0f) : Color4(0.65f, 0.62f, 0.68f)));
            }
        }
        endScissor();

        // Right Workspace
        UIRenderer::drawRect(T.col2X, T.topY, T.col2W, T.colH, Color4(0.07f, 0.10f, 0.15f, 0.96f), true, Color4(0.42f, 0.88f, 1.0f));
        const auto& sess = upgrades.trainingSession;
        UnitType showUnit = sess.active ? static_cast<UnitType>(sess.traineeUnit) : selUnit;
        int32_t curScore = sess.active ? upgrades.getCurrentTrainingScore() : 500;
        uint8_t curGrade = UpgradeManager::GetTrainingGradeFromScore(curScore);
        Color4 gCol = UpgradeManager::GetTrainingGradeColor(curGrade);

        // Header Bar: Day 1..30 (Morning/Afternoon) | Energy | Mood / Anger | Injury Status
        UIRenderer::drawRect(T.hdrX, T.hdrY, T.hdrW, T.hdrH, Color4(0.04f, 0.07f, 0.12f, 0.96f), true,
                             sess.isAngry ? Color4(1.0f, 0.34f, 0.28f) : gCol);
        int curDay = sess.active ? std::min(30, ((int)sess.turn / 2) + 1) : 1;
        const char* curSessLbl = (sess.active && (sess.turn % 2 == 1)) ? "AFTERNOON (CHIEU)" : "MORNING (SANG)";
        std::string hdrLine = sess.active
            ? ("MONTH CAMP  |  DAY " + std::to_string(curDay) + "/30 - " + curSessLbl + "  |  SESSION " + std::to_string((int)sess.turn) + "/60")
            : ("1-MONTH SOLDIER TRAINING  |  TARGET: " + selName);
        UIRenderer::drawString(hdrLine, T.hdrX + 12.0f, T.hdrY + 6.0f, 9.8f, Color4(1.0f, 0.94f, 0.48f));
        std::string statusLine = "GRADE: " + std::string(UpgradeManager::GetTrainingGradeName(curGrade)) +
                                 " (" + std::to_string(curScore) + ")  |  MOOD: " +
                                 std::string(UpgradeManager::GetTrainingMoodName(sess.mood, sess.isAngry)) +
                                 "  |  ENG: " + std::to_string((int)sess.energy) + "/100";
        if (sess.badStatus != 0) {
            statusLine += "  |  [INJURY: " + std::string(UpgradeManager::GetTrainingBadStatusName(sess.badStatus)) + "]";
        }
        Color4 stCol = sess.badStatus != 0 ? Color4(1.0f, 0.32f, 0.36f)
                     : (sess.isAngry != 0 ? Color4(1.0f, 0.56f, 0.24f) : gCol);
        UIRenderer::drawString(statusLine, T.hdrX + 12.0f, T.hdrY + 27.0f, 8.2f, stCol);
        // Energy & Turn progress bars on right of header
        float barW = std::min(175.0f, T.hdrW * 0.22f);
        float barX = T.hdrX + T.hdrW - barW - 12.0f;
        UIRenderer::drawRect(barX, T.hdrY + 8.0f, barW, 12.0f, Color4(0.10f, 0.13f, 0.20f), true, Color4(0.35f, 0.55f, 0.80f));
        UIRenderer::drawRect(barX + 1.0f, T.hdrY + 9.0f, (barW - 2.0f) * ((float)sess.turn / 60.0f), 10.0f, Color4(0.36f, 0.88f, 1.0f));
        UIRenderer::drawRect(barX, T.hdrY + 26.0f, barW, 12.0f, Color4(0.10f, 0.13f, 0.20f), true, Color4(0.35f, 0.70f, 0.45f));
        UIRenderer::drawRect(barX + 1.0f, T.hdrY + 27.0f, (barW - 2.0f) * ((float)sess.energy / 100.0f), 10.0f,
                             sess.energy < 45 ? Color4(1.0f, 0.45f, 0.28f) : Color4(0.35f, 1.0f, 0.55f));

        // 3D Soldier Showcase + 5 Training Stat Gauges
        UIRenderer::drawRect(T.portX, T.portY, T.portW, T.portH, Color4(0.03f, 0.05f, 0.09f, 0.98f), true, Color4(0.38f, 0.78f, 0.96f));
        renderSoldier3DViewport(T.portX + 2.0f, T.portY + 2.0f, T.portW - 4.0f, T.portH - 22.0f, showUnit, screenW, screenH);
        UnitType favGen = UpgradeManager::GetFavoriteGeneralForSoldier(showUnit);
        UIRenderer::drawStringCentered("FAV: " + std::string(UpgradeManager::GetMentorGeneralShortName(favGen)),
                                       T.portX + T.portW * 0.5f, T.portY + T.portH - 17.0f, 7.8f, Color4(1.0f, 0.88f, 0.32f));

        int32_t mPreviewStats[5] = {};
        int32_t mPreviewBonus = 0;
        int mSlotCnt = 0, mFavCnt = 0;
        upgrades.computeMentorStartBonuses(showUnit, mPreviewStats, mPreviewBonus, mSlotCnt, mFavCnt, sess.active != 0);

        UIRenderer::drawRect(T.statX, T.statY, T.statW, T.statH, Color4(0.05f, 0.08f, 0.13f, 0.96f), true, Color4(0.32f, 0.56f, 0.78f));
        UIRenderer::drawString("MONTHLY EVALUATION ATTRIBUTES (SCORE DRIVES GRADE D -> EX)", T.statX + 12.0f, T.statY + 7.0f, 8.2f, Color4(0.45f, 0.96f, 1.0f));
        static const char* kStNames[5] = { "ENDURANCE (HP%)", "ASSAULT (ATK%)", "GUARD (ARMOR)", "AGILITY (SPD%)", "PRECISION (CRIT%)" };
        static const Color4 kStCols[5] = {
            Color4(0.35f, 1.00f, 0.58f), Color4(1.00f, 0.42f, 0.36f), Color4(0.42f, 0.80f, 1.00f),
            Color4(0.96f, 0.84f, 0.30f), Color4(0.86f, 0.48f, 1.00f)
        };
        int32_t stVals[5] = {
            sess.active ? sess.statHp : (100 + mPreviewStats[0]),
            sess.active ? sess.statAtk : (100 + mPreviewStats[1]),
            sess.active ? sess.statArm : (100 + mPreviewStats[2]),
            sess.active ? sess.statSpd : (100 + mPreviewStats[3]),
            sess.active ? sess.statCrit : (100 + mPreviewStats[4])
        };
        float rowStep = (T.statH - 30.0f) / 5.0f;
        for (int i = 0; i < 5; i++) {
            float ry = T.statY + 26.0f + (float)i * rowStep;
            UIRenderer::drawString(kStNames[i], T.statX + 12.0f, ry + 3.0f, 7.8f, kStCols[i]);
            UIRenderer::drawString("LV." + std::to_string((int)std::max<uint8_t>(1, sess.drillLv[i])), T.statX + 172.0f, ry + 3.0f, 7.6f, Color4(1.0f, 0.92f, 0.48f));
            float gx = T.statX + 220.0f, gw = std::max(80.0f, T.statW - 290.0f);
            UIRenderer::drawRect(gx, ry + 2.0f, gw, 12.0f, Color4(0.09f, 0.12f, 0.18f), true, Color4(0.28f, 0.36f, 0.48f));
            float fill = std::clamp((float)stVals[i] / 750.0f, 0.04f, 1.0f);
            UIRenderer::drawRect(gx + 1.0f, ry + 3.0f, (gw - 2.0f) * fill, 10.0f, kStCols[i]);
            UIRenderer::drawString(std::to_string(stVals[i]), gx + gw + 8.0f, ry + 3.0f, 8.0f, Color4(1, 1, 1));
        }

        // 9-Slot Mentor Generals Panel
        UIRenderer::drawRect(T.mentorX, T.mentorY, T.mentorW, T.mentorH, Color4(0.05f, 0.08f, 0.14f, 0.96f), true, Color4(0.88f, 0.68f, 0.24f));
        UIRenderer::drawString("MENTOR GENERALS (" + std::to_string(mSlotCnt) + "/9)  |  FAV GEN (" +
                               std::string(UpgradeManager::GetMentorGeneralShortName(favGen)) + ") = 2x START BOOST & +" +
                               std::to_string(mFavCnt * 6) + "% GAIN",
                               T.mentorX + 10.0f, T.mentorY + 6.0f, 7.8f, Color4(1.0f, 0.88f, 0.38f));
        if (!sess.active) {
            UIRenderer::drawRect(T.clrMentX, T.clrMentY, T.clrMentW, T.clrMentH, Color4(0.38f, 0.16f, 0.18f, 0.95f), true, Color4(1.0f, 0.45f, 0.45f));
            UIRenderer::drawStringCentered("CLEAR", T.clrMentX + T.clrMentW * 0.5f, T.clrMentY + 4.0f, 7.0f, Color4(1, 1, 1));
        }
        bool readActive = (sess.active != 0);
        for (int s = 0; s < 9; s++) {
            bool occ = upgrades.isTrainingMentorSlotOccupied(s, readActive);
            UnitType mg = upgrades.getTrainingMentorSlot(s, readActive);
            bool isFav = occ && (mg == favGen);
            Color4 sBg = !occ ? Color4(0.08f, 0.10f, 0.15f, 0.90f)
                              : (isFav ? Color4(0.28f, 0.22f, 0.06f, 0.96f) : Color4(0.10f, 0.20f, 0.32f, 0.95f));
            Color4 sBd = !occ ? Color4(0.26f, 0.34f, 0.46f)
                              : (isFav ? Color4(1.0f, 0.86f, 0.24f) : Color4(0.42f, 0.82f, 1.0f));
            UIRenderer::drawRect(T.mentorSlotX[s], T.mentorSlotY, T.mentorSlotW, T.mentorSlotH, sBg, true, sBd);
            if (occ) {
                UIRenderer::drawStringCentered(UpgradeManager::GetMentorGeneralShortName(mg),
                                               T.mentorSlotX[s] + T.mentorSlotW * 0.5f, T.mentorSlotY + 5.0f, 6.4f,
                                               isFav ? Color4(1.0f, 0.94f, 0.44f) : Color4(0.92f, 0.96f, 1.0f));
                UIRenderer::drawStringCentered(isFav ? "FAV 2x" : UpgradeManager::GetMentorGeneralSpecialtyLabel(mg),
                                               T.mentorSlotX[s] + T.mentorSlotW * 0.5f, T.mentorSlotY + 17.0f, 5.8f,
                                               isFav ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.65f, 0.84f, 1.0f));
            } else {
                UIRenderer::drawStringCentered("SLOT " + std::to_string(s + 1),
                                               T.mentorSlotX[s] + T.mentorSlotW * 0.5f, T.mentorSlotY + 10.0f, 6.2f, Color4(0.48f, 0.56f, 0.68f));
            }
        }
        for (int g = 0; g < UpgradeManager::MENTOR_GENERAL_COUNT; g++) {
            UnitType pg = UpgradeManager::GetMentorGeneralByIndex(g);
            bool isFav = (pg == favGen);
            Color4 pBg = sess.active ? Color4(0.09f, 0.11f, 0.16f, 0.70f)
                                     : (isFav ? Color4(0.24f, 0.20f, 0.08f, 0.95f) : Color4(0.11f, 0.16f, 0.26f, 0.95f));
            Color4 pBd = isFav ? Color4(1.0f, 0.84f, 0.26f) : Color4(0.38f, 0.62f, 0.88f);
            UIRenderer::drawRect(T.genPickX[g], T.genPickY, T.genPickW, T.genPickH, pBg, true, pBd);
            std::string pTop = (isFav ? "* " : "+ ") + std::string(UpgradeManager::GetMentorGeneralShortName(pg));
            UIRenderer::drawStringCentered(pTop, T.genPickX[g] + T.genPickW * 0.5f, T.genPickY + 4.0f, 6.6f,
                                           isFav ? Color4(1.0f, 0.92f, 0.36f) : Color4(0.92f, 0.96f, 1.0f));
            UIRenderer::drawStringCentered(UpgradeManager::GetMentorGeneralSpecialtyLabel(pg),
                                           T.genPickX[g] + T.genPickW * 0.5f, T.genPickY + 15.0f, 5.8f, Color4(0.68f, 0.86f, 1.0f));
        }

        // Action Area
        if (!sess.active) {
            bool selUnlocked = upgrades.isSupportUnlocked(selUnit);
            UIRenderer::drawRect(T.actX, T.actY, T.actW, T.actH, Color4(0.05f, 0.08f, 0.13f, 0.95f), true, selUnlocked ? Color4(0.38f, 0.72f, 0.92f) : Color4(0.75f, 0.30f, 0.30f));
            const auto* lastMinted = upgrades.findTrainingCoreByUid(sess.lastMintedCoreUid);
            if (!selUnlocked) {
                UIRenderer::drawString("SOLDIER LOCKED [VIEW ONLY] — UNLOCK TO TRAIN OR ASSIGN MENTORS",
                                       T.actX + 14.0f, T.actY + 12.0f, 9.4f, Color4(1.0f, 0.48f, 0.44f));
                UIRenderer::drawString("Selected soldier is locked at Stage " + FormatStageCode(UpgradeManager::getTroopUnlockStage(selUnit)) + ". You can preview stats & 3D model only.",
                                       T.actX + 14.0f, T.actY + 36.0f, 8.0f, Color4(0.84f, 0.76f, 0.78f));
            } else if (lastMinted) {
                Color4 lc = UpgradeManager::GetTrainingGradeColor(lastMinted->grade);
                UIRenderer::drawString("LAST MONTH RESULT: GRADE [" + std::string(UpgradeManager::GetTrainingGradeName(lastMinted->grade)) +
                                       "] TRAINING CORE (SCORE " + std::to_string(lastMinted->totalScore) + ")",
                                       T.actX + 14.0f, T.actY + 10.0f, 10.0f, lc);
                char bLine[200];
                std::snprintf(bLine, sizeof(bLine), "CORE STATS: +%.1f%% HP  |  +%.1f%% ATK  |  +%.0f ARMOR  |  +%.1f%% ATK SPD  |  +%.1f%% CRIT",
                              lastMinted->hpPct * 100.0f, lastMinted->atkPct * 100.0f, lastMinted->armorFlat,
                              lastMinted->atkSpdPct * 100.0f, lastMinted->critPct * 100.0f);
                UIRenderer::drawString(bLine, T.actX + 14.0f, T.actY + 34.0f, 8.4f, Color4(0.75f, 1.0f, 0.84f));
                UIRenderer::drawRect(T.quickEqX, T.quickEqY, T.quickEqW, T.quickEqH, Color4(0.14f, 0.36f, 0.56f, 0.96f), true, Color4(0.42f, 0.90f, 1.0f));
                UIRenderer::drawStringCentered("EQUIP TO SELECTED", T.quickEqX + T.quickEqW * 0.5f, T.quickEqY + 9.0f, 8.6f, Color4(1, 1, 1));
            } else {
                UIRenderer::drawString("READY FOR 1-MONTH TRAINING CAMP (30 DAYS AM/PM)", T.actX + 14.0f, T.actY + 12.0f, 9.8f, Color4(0.96f, 0.88f, 0.42f));
                UIRenderer::drawString("Turn 1 Mentor Boost (" + std::to_string(mSlotCnt) + "/9): +" +
                                       std::to_string(mPreviewStats[0]) + " HP, +" + std::to_string(mPreviewStats[1]) + " ATK, +" +
                                       std::to_string(mPreviewStats[2]) + " ARM, +" + std::to_string(mPreviewStats[3]) + " SPD, +" +
                                       std::to_string(mPreviewStats[4]) + " CRIT | Watch Mood! Low mood causes ANGER, DISLOCATION & Stat Loss.",
                                       T.actX + 14.0f, T.actY + 36.0f, 8.0f, Color4(0.84f, 0.92f, 1.0f));
            }
            UIRenderer::drawRect(T.startBtnX, T.startBtnY, T.startBtnW, T.startBtnH,
                                 selUnlocked ? Color4(0.14f, 0.48f, 0.24f, 0.98f) : Color4(0.24f, 0.14f, 0.15f, 0.92f),
                                 true, selUnlocked ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.85f, 0.35f, 0.35f));
            UIRenderer::drawStringCentered(selUnlocked ? "START 1-MONTH TRAINING" : "LOCKED (VIEW ONLY)",
                                           T.startBtnX + T.startBtnW * 0.5f, T.startBtnY + 13.0f, 10.0f,
                                           selUnlocked ? Color4(1, 1, 1) : Color4(1.0f, 0.65f, 0.60f));
        } else {
            static const char* kDrShort[5] = { "TRAIN HP", "TRAIN ATK", "TRAIN ARMOR", "TRAIN SPD", "TRAIN CRIT" };
            static const int kECosts[5]    = { 16, 17, 15, 16, 18 };
            int failPct = UpgradeManager::GetTrainingDrillFailPct((int)sess.energy, sess.isAngry, sess.badStatus);
            for (int i = 0; i < 5; i++) {
                UIRenderer::drawRect(T.drillX[i], T.drillY, T.drillW, T.drillH,
                                     sess.isAngry ? Color4(0.20f, 0.09f, 0.12f, 0.96f) : Color4(0.09f, 0.15f, 0.24f, 0.96f),
                                     true, sess.isAngry ? Color4(1.0f, 0.36f, 0.32f) : kStCols[i]);
                UIRenderer::drawStringCentered(kDrShort[i], T.drillX[i] + T.drillW * 0.5f, T.drillY + 8.0f, 9.0f, kStCols[i]);
                UIRenderer::drawStringCentered("-" + std::to_string(kECosts[i]) + " ENERGY", T.drillX[i] + T.drillW * 0.5f, T.drillY + 28.0f, 7.6f, Color4(0.88f, 0.94f, 1.0f));
                std::string riskLbl = sess.isAngry ? ("BACKFIRE! (" + std::to_string(failPct) + "%)") : ("FAIL: " + std::to_string(failPct) + "%");
                UIRenderer::drawStringCentered(riskLbl, T.drillX[i] + T.drillW * 0.5f, T.drillY + 46.0f, 7.4f,
                                               (failPct > 0 || sess.isAngry) ? Color4(1.0f, 0.42f, 0.32f) : Color4(0.45f, 1.0f, 0.60f));
            }
            static const char* kCtrlLbl[3] = { "REST (CURE)", "MORALE (CALM)", "ABANDON" };
            static const Color4 kCtrlBg[3] = {
                Color4(0.12f, 0.38f, 0.24f, 0.96f), Color4(0.32f, 0.20f, 0.46f, 0.96f),
                Color4(0.36f, 0.14f, 0.14f, 0.95f)
            };
            for (int i = 0; i < 3; i++) {
                UIRenderer::drawRect(T.ctrlX[i], T.ctrlY, T.ctrlW, T.ctrlH, kCtrlBg[i], true, Color4(0.75f, 0.88f, 1.0f));
                UIRenderer::drawStringCentered(kCtrlLbl[i], T.ctrlX[i] + T.ctrlW * 0.5f, T.ctrlY + (T.ctrlH - 10.0f) * 0.5f, 8.6f, Color4(1, 1, 1));
            }
        }
        if (!trainingLogMsg.empty()) {
            UIRenderer::drawString(trainingLogMsg, T.actX + 4.0f, T.logY + 4.0f, 8.2f, Color4(0.55f, 1.0f, 0.68f));
        }
    }

    void renderCoreEquipTab(int screenW, int screenH, const UpgradeManager& upgrades) {
        soldierAvatarsBakedThisFrame = 0;
        const auto& soldiers = getEquipableSoldiersRef(upgrades);
        if (!soldiers.empty()) equipSelectedUnitIdx = std::clamp(equipSelectedUnitIdx, 0, (int)soldiers.size() - 1);
        UnitType selUnit = soldiers.empty() ? UnitType::Knight : soldiers[equipSelectedUnitIdx].first;
        std::string selName = soldiers.empty() ? "Kingdom Knight" : soldiers[equipSelectedUnitIdx].second;
        CoreEquipLayout C = computeCoreEquipLayout(screenW, screenH);

        // 1. Left Column: Soldier Roster
        UIRenderer::drawRect(C.col1X, C.topY, C.col1W, C.colH, Color4(0.08f, 0.11f, 0.16f, 0.95f), true, Color4(0.32f, 0.50f, 0.72f));
        UIRenderer::drawString("SOLDIERS AVATARS", C.col1X + 10.0f, C.topY + 11.0f, 9.2f, Color4(0.55f, 0.90f, 1.0f));
        UIRenderer::drawRect(C.unitTopBtnX, C.unitTopBtnY, C.unitTopBtnW, C.unitTopBtnH, Color4(0.16f, 0.24f, 0.36f, 0.95f), true, Color4(0.45f, 0.85f, 1.0f));
        UIRenderer::drawStringCentered("P1", C.unitTopBtnX + C.unitTopBtnW * 0.5f, C.unitTopBtnY + 4.0f, 8.0f, Color4(1, 1, 1));
        AvatarGridMetrics gm = computeAvatarGrid(C.col1X, C.col1W, C.topY, C.colH, 3, (int)soldiers.size());
        equipUnitScroll = std::clamp(equipUnitScroll, 0, std::max(0, gm.totalRows - gm.visRows));
        beginScissor(C.col1X + 2.0f, C.topY + 32.0f, C.col1W - 4.0f, C.colH - 36.0f, screenH);
        for (int r = 0; r < gm.visRows; r++) {
            int rowIdx = r + equipUnitScroll;
            if (rowIdx >= gm.totalRows) break;
            for (int c = 0; c < gm.cols; c++) {
                int idx = rowIdx * gm.cols + c;
                if (idx >= (int)soldiers.size()) break;
                float tx = gm.startX + (float)c * (gm.sq + gm.gap);
                float ty = gm.startY + (float)r * (gm.sq + gm.gap);
                bool sel = (idx == equipSelectedUnitIdx);
                UnitType ut = soldiers[idx].first;
                bool unlocked = upgrades.isSupportUnlocked(ut);
                UnitRoleInfo uRole = GetUnitKuroRoleInfo(ut);
                const auto* eqCore = upgrades.getEquippedTrainingCore(ut);
                UIRenderer::drawRect(tx, ty, gm.sq, gm.sq,
                                     sel ? Color4(0.16f, 0.28f, 0.42f, 0.98f) : (unlocked ? Color4(0.06f, 0.09f, 0.14f, 0.95f) : Color4(0.05f, 0.05f, 0.08f, 0.92f)),
                                     true, sel ? Color4(1.0f, 0.90f, 0.32f) : (unlocked ? Color4(uRole.color.r, uRole.color.g, uRole.color.b, 0.75f) : Color4(0.45f, 0.22f, 0.24f, 0.80f)));
                GLuint avTex = getOrBakeSoldierAvatarTex(ut, screenW, screenH);
                if (avTex != 0) {
                    glEnable(GL_TEXTURE_2D);
                    glBindTexture(GL_TEXTURE_2D, avTex);
                    glColor4f(unlocked ? 1.0f : 0.42f, unlocked ? 1.0f : 0.42f, unlocked ? 1.0f : 0.48f, 1.0f);
                    glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2f(tx + 2.0f, ty + 2.0f);
                    glTexCoord2f(1.0f, 1.0f); glVertex2f(tx + gm.sq - 2.0f, ty + 2.0f);
                    glTexCoord2f(1.0f, 0.0f); glVertex2f(tx + gm.sq - 2.0f, ty + gm.sq - 2.0f);
                    glTexCoord2f(0.0f, 0.0f); glVertex2f(tx + 2.0f, ty + gm.sq - 2.0f);
                    glEnd();
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glDisable(GL_TEXTURE_2D);
                } else {
                    drawUnitMiniAvatar(ut, tx + 2.0f, ty + 2.0f, gm.sq - 4.0f, uRole.color);
                }
                beginScissor(C.col1X + 2.0f, C.topY + 32.0f, C.col1W - 4.0f, C.colH - 36.0f, screenH);
                if (!unlocked) {
                    UIRenderer::drawRect(tx + 3.0f, ty + 3.0f, 34.0f, 12.0f, Color4(0.38f, 0.10f, 0.12f, 0.92f), true, Color4(1.0f, 0.42f, 0.40f));
                    UIRenderer::drawStringCentered("LOCK", tx + 20.0f, ty + 4.5f, 6.0f, Color4(1.0f, 0.85f, 0.80f));
                } else if (eqCore) {
                    Color4 gc = UpgradeManager::GetTrainingGradeColor(eqCore->grade);
                    UIRenderer::drawRect(tx + gm.sq - 26.0f, ty + 3.0f, 23.0f, 12.0f, Color4(0.04f, 0.08f, 0.14f, 0.92f), true, gc);
                    UIRenderer::drawStringCentered(UpgradeManager::GetTrainingGradeName(eqCore->grade), tx + gm.sq - 14.5f, ty + 4.5f, 6.2f, gc);
                }
                UIRenderer::drawRect(tx + 1.0f, ty + gm.sq - 17.0f, gm.sq - 2.0f, 16.0f, Color4(0.03f, 0.05f, 0.09f, 0.86f), false);
                UIRenderer::drawStringCentered(shortRosterName(soldiers[idx].second, 10), tx + gm.sq * 0.5f, ty + gm.sq - 14.0f, 6.4f,
                                               sel ? Color4(1.0f, 0.95f, 0.48f) : (unlocked ? Color4(0.92f, 0.96f, 1.0f) : Color4(0.65f, 0.62f, 0.68f)));
            }
        }
        endScissor();

        // 2. Center Column: Soldier + Equipped Training Core
        bool selUnlocked = upgrades.isSupportUnlocked(selUnit);
        UIRenderer::drawRect(C.col2X, C.topY, C.col2W, C.colH, Color4(0.07f, 0.10f, 0.15f, 0.96f), true, selUnlocked ? Color4(0.42f, 0.88f, 1.0f) : Color4(0.85f, 0.35f, 0.35f));
        UIRenderer::drawString(selName + (selUnlocked ? "" : " [LOCKED - VIEW ONLY]"), C.col2X + 12.0f, C.topY + 12.0f, 10.6f, selUnlocked ? Color4(1.0f, 0.92f, 0.38f) : Color4(1.0f, 0.52f, 0.48f));
        UIRenderer::drawRect(C.unallX, C.autoY, C.unallW, C.autoH, selUnlocked ? Color4(0.32f, 0.14f, 0.14f, 0.95f) : Color4(0.18f, 0.18f, 0.22f, 0.86f), true, selUnlocked ? Color4(0.95f, 0.45f, 0.40f) : Color4(0.38f, 0.38f, 0.46f));
        UIRenderer::drawStringCentered(selUnlocked ? "UNEQUIP" : "LOCKED", C.unallX + C.unallW * 0.5f, C.autoY + 6.0f, 7.6f, selUnlocked ? Color4(1, 1, 1) : Color4(0.62f, 0.62f, 0.68f));
        UIRenderer::drawRect(C.autoX, C.autoY, C.autoW, C.autoH, selUnlocked ? Color4(0.14f, 0.44f, 0.24f, 0.96f) : Color4(0.18f, 0.18f, 0.22f, 0.86f), true, selUnlocked ? Color4(0.42f, 1.0f, 0.58f) : Color4(0.38f, 0.38f, 0.46f));
        UIRenderer::drawStringCentered(selUnlocked ? "AUTO BEST" : "VIEW ONLY", C.autoX + C.autoW * 0.5f, C.autoY + 6.0f, 7.6f, selUnlocked ? Color4(1, 1, 1) : Color4(0.62f, 0.62f, 0.68f));

        const auto* curCore = upgrades.getEquippedTrainingCore(selUnit);
        Color4 portCol = curCore ? UpgradeManager::GetTrainingGradeColor(curCore->grade) : Color4(0.42f, 0.88f, 1.0f);
        UIRenderer::drawRect(C.portX, C.portY, C.portW, C.portH, Color4(0.03f, 0.05f, 0.09f, 0.98f), true, portCol);
        renderSoldier3DViewport(C.portX + 2.0f, C.portY + 2.0f, C.portW - 4.0f, C.portH - 22.0f, selUnit, screenW, screenH);
        UIRenderer::drawStringCentered(curCore
                                           ? ("EQUIPPED CORE: GRADE [" + std::string(UpgradeManager::GetTrainingGradeName(curCore->grade)) +
                                              "] (SCORE " + std::to_string(curCore->totalScore) + ")")
                                           : "NO TRAINING CORE EQUIPPED",
                                       C.portX + C.portW * 0.5f, C.portY + C.portH - 17.0f, 8.0f, portCol);

        float baseHp = 500.0f, baseDmg = 45.0f, baseArm = 100.0f;
        getSoldierBaseStats(selUnit, baseHp, baseDmg, baseArm);
        float liveHp = baseHp * (curCore ? (1.0f + curCore->hpPct) : 1.0f);
        float liveDmg = baseDmg * (curCore ? (1.0f + curCore->atkPct) : 1.0f);
        float liveArm = baseArm + (curCore ? curCore->armorFlat : 0.0f);
        int critPctDisp = (int)std::lround((0.08f + (curCore ? curCore->critPct : 0.0f)) * 100.0f);
        int moveSpdPctDisp = (int)std::lround((curCore ? curCore->moveSpdPct : 0.0f) * 100.0f);
        int atkSpdPctDisp  = (int)std::lround((curCore ? curCore->atkSpdPct : 0.0f) * 100.0f);
        UIRenderer::drawRect(C.statX, C.statY, C.statW, C.statH, Color4(0.05f, 0.08f, 0.13f, 0.96f), true, portCol);
        UIRenderer::drawString("SOLDIER COMBAT STATS (WITH CORE BONUS)", C.statX + 10.0f, C.statY + 9.0f, 8.6f, portCol);
        UIRenderer::drawString("HP: " + formatCurrency((int)liveHp) + " (Base " + formatCurrency((int)baseHp) + ")", C.statX + 12.0f, C.statY + 32.0f, 8.4f, Color4(0.45f, 1.0f, 0.62f));
        UIRenderer::drawString("ATK: " + formatCurrency((int)liveDmg) + " (Base " + formatCurrency((int)baseDmg) + ")", C.statX + 12.0f, C.statY + 52.0f, 8.4f, Color4(1.0f, 0.58f, 0.42f));
        UIRenderer::drawString("ARMOR: " + std::to_string((int)liveArm) + "  |  +ASPD: " + std::to_string(atkSpdPctDisp) + "%  |  +MSPD: " + std::to_string(moveSpdPctDisp) + "%  |  CRIT: " + std::to_string(critPctDisp) + "%",
                               C.statX + 12.0f, C.statY + 72.0f, 7.6f, Color4(0.75f, 0.92f, 1.0f));
        if (curCore) {
            char cBuf[160];
            std::snprintf(cBuf, sizeof(cBuf), "CORE BONUS: +%.1f%% HP | +%.1f%% ATK | +%.0f ARM | +%.1f%% ASPD | +%.1f%% CRIT",
                          curCore->hpPct * 100.0f, curCore->atkPct * 100.0f, curCore->armorFlat,
                          curCore->atkSpdPct * 100.0f, curCore->critPct * 100.0f);
            UIRenderer::drawString(cBuf, C.statX + 12.0f, C.statY + 96.0f, 7.4f, Color4(1.0f, 0.90f, 0.45f));
        }

        // 3. Right Column: Selected Core Inspector & Training Core Inventory
        UIRenderer::drawRect(C.col3X, C.topY, C.col3W, C.colH, Color4(0.08f, 0.11f, 0.16f, 0.95f), true, Color4(0.32f, 0.50f, 0.72f));
        auto sortedIdx = getSortedTrainingCoreIndices(upgrades);
        const UpgradeManager::TrainingCore* insp = (coreInspectedUid != 0) ? upgrades.findTrainingCoreByUid(coreInspectedUid) : nullptr;
        if (!insp && !sortedIdx.empty()) insp = &upgrades.trainingCores[sortedIdx[0]];
        UIRenderer::drawRect(C.inspX, C.inspY, C.inspW, C.inspH, Color4(0.05f, 0.08f, 0.13f, 0.96f), true,
                             insp ? UpgradeManager::GetTrainingGradeColor(insp->grade) : Color4(0.36f, 0.44f, 0.58f));
        if (insp) {
            Color4 ic = UpgradeManager::GetTrainingGradeColor(insp->grade);
            UIRenderer::drawString("GRADE [" + std::string(UpgradeManager::GetTrainingGradeName(insp->grade)) + "] TRAINING CORE #" + std::to_string(insp->uid) +
                                   "  (SCORE " + std::to_string(insp->totalScore) + ")", C.inspX + 12.0f, C.inspY + 10.0f, 9.2f, ic);
            char iLine1[128], iLine2[128];
            std::snprintf(iLine1, sizeof(iLine1), "+%.1f%% HP   |   +%.1f%% ATK   |   +%.0f ARMOR", insp->hpPct * 100.0f, insp->atkPct * 100.0f, insp->armorFlat);
            std::snprintf(iLine2, sizeof(iLine2), "+%.1f%% ATK SPD   |   +%.1f%% CRIT   |   +%.1f%% MOVE SPD", insp->atkSpdPct * 100.0f, insp->critPct * 100.0f, insp->moveSpdPct * 100.0f);
            UIRenderer::drawString(iLine1, C.inspX + 12.0f, C.inspY + 36.0f, 8.4f, Color4(0.86f, 0.96f, 1.0f));
            UIRenderer::drawString(iLine2, C.inspX + 12.0f, C.inspY + 58.0f, 8.4f, Color4(0.75f, 1.0f, 0.85f));
            int owner = upgrades.getTrainingCoreOwnerUnitIdx(insp->uid);
            UIRenderer::drawString(owner >= 0 ? "STATUS: CURRENTLY EQUIPPED ON A SOLDIER" : "STATUS: STORED IN TRAINING CORE VAULT",
                                   C.inspX + 12.0f, C.inspY + 84.0f, 7.6f, Color4(0.95f, 0.86f, 0.42f));
            UIRenderer::drawRect(C.sellBtnX, C.sellBtnY, C.sellBtnW, C.sellBtnH, Color4(0.36f, 0.16f, 0.10f, 0.96f), true, Color4(1.0f, 0.62f, 0.24f));
            UIRenderer::drawStringCentered("SELL +" + formatCurrency(UpgradeManager::GetTrainingCoreSellCoins(insp->grade)),
                                           C.sellBtnX + C.sellBtnW * 0.5f, C.sellBtnY + 6.0f, 7.2f, Color4(1.0f, 0.90f, 0.42f));
            UIRenderer::drawRect(C.eqBtnX, C.eqBtnY, C.eqBtnW, C.eqBtnH, selUnlocked ? Color4(0.14f, 0.44f, 0.26f, 0.98f) : Color4(0.22f, 0.16f, 0.18f, 0.90f), true, selUnlocked ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.65f, 0.38f, 0.38f));
            UIRenderer::drawStringCentered(selUnlocked ? "EQUIP CORE" : "LOCKED", C.eqBtnX + C.eqBtnW * 0.5f, C.eqBtnY + 6.0f, 7.6f, selUnlocked ? Color4(1, 1, 1) : Color4(0.75f, 0.58f, 0.58f));
        } else {
            UIRenderer::drawStringCentered("NO TRAINING CORES MINTED YET — COMPLETE 60 TURNS IN CAMP!", C.inspX + C.inspW * 0.5f, C.inspY + C.inspH * 0.45f, 8.4f, Color4(0.80f, 0.88f, 0.96f));
        }

        UIRenderer::drawString("TRAINING CORES VAULT (" + std::to_string(sortedIdx.size()) + " CORES - CLICK TO EQUIP)",
                               C.col3X + 10.0f, C.bagHdrY + 3.0f, 8.2f, Color4(0.45f, 0.96f, 1.0f));
        UIRenderer::drawRect(C.page1BtnX, C.page1BtnY, C.page1BtnW, C.page1BtnH, Color4(0.16f, 0.24f, 0.36f, 0.95f), true, Color4(0.45f, 0.85f, 1.0f));
        UIRenderer::drawStringCentered("TOP [P1]", C.page1BtnX + C.page1BtnW * 0.5f, C.page1BtnY + 4.0f, 7.4f, Color4(1, 1, 1));

        float bagAreaH = std::max(80.0f, C.topY + C.colH - C.bagTopY - 8.0f);
        int visRows = std::max(1, (int)((bagAreaH + C.bGap) / (C.bCardH + C.bGap)));
        int totalRows = std::max(1, ((int)sortedIdx.size() + 1) / 2);
        coreBagScroll = std::clamp(coreBagScroll, 0, std::max(0, totalRows - visRows));
        float cardW = (C.col3W - 22.0f) * 0.5f;
        beginScissor(C.col3X + 2.0f, C.bagTopY - 2.0f, C.col3W - 4.0f, bagAreaH + 4.0f, screenH);
        for (int r = 0; r < visRows; r++) {
            int rowIdx = r + coreBagScroll;
            if (rowIdx >= totalRows) break;
            for (int col = 0; col < 2; col++) {
                int sIdx = rowIdx * 2 + col;
                if (sIdx >= (int)sortedIdx.size()) break;
                const auto& core = upgrades.trainingCores[sortedIdx[sIdx]];
                float cx = C.col3X + 8.0f + (float)col * (cardW + 6.0f);
                float cy = C.bagTopY + (float)r * (C.bCardH + C.bGap);
                Color4 cc = UpgradeManager::GetTrainingGradeColor(core.grade);
                int owner = upgrades.getTrainingCoreOwnerUnitIdx(core.uid);
                UIRenderer::drawRect(cx, cy, cardW, C.bCardH,
                                     (core.uid == coreInspectedUid) ? Color4(0.14f, 0.24f, 0.38f, 0.96f) : Color4(0.06f, 0.09f, 0.14f, 0.95f),
                                     true, cc);
                UIRenderer::drawString("[" + std::string(UpgradeManager::GetTrainingGradeName(core.grade)) + "] CORE #" + std::to_string(core.uid),
                                       cx + 8.0f, cy + 7.0f, 8.2f, cc);
                UIRenderer::drawString("SCR " + std::to_string(core.totalScore) + (owner >= 0 ? " [EQ]" : ""),
                                       cx + cardW - 76.0f, cy + 7.0f, 7.2f, owner >= 0 ? Color4(0.45f, 1.0f, 0.62f) : Color4(0.80f, 0.88f, 0.96f));
                char mLine[96];
                std::snprintf(mLine, sizeof(mLine), "+%.0f%%HP +%.0f%%ATK +%.0fARM +%.0f%%CRT",
                              core.hpPct * 100.0f, core.atkPct * 100.0f, core.armorFlat, core.critPct * 100.0f);
                UIRenderer::drawString(mLine, cx + 8.0f, cy + 32.0f, 6.8f, Color4(0.88f, 0.96f, 1.0f));
            }
        }
        endScissor();
    }

    // =========================================================================
    // REDESIGNED 3D ACTION-RPG GENERALS SANCTUM (FULL-HEIGHT STAGE + RAIL + DRAWER)
    // =========================================================================
    MenuAction handleGeneralsSanctumClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio) {
        if (showFullStatsModal) {
            showFullStatsModal = false;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        GeneralsSanctumLayout G = computeGeneralsSanctumLayout(screenW, screenH);
        const auto& gens = getBuildGenerals();
        heroRosterFilter = std::clamp(heroRosterFilter, 0, 1);
        heroBuildSelectedIdx = std::clamp(heroBuildSelectedIdx, 0, (int)gens.size() - 1);
        if (!upgrades.isSupportUnlocked(gens[heroBuildSelectedIdx].first)) {
            for (int i = 0; i < (int)gens.size(); i++) {
                if (upgrades.isSupportUnlocked(gens[i].first)) {
                    heroBuildSelectedIdx = i;
                    break;
                }
            }
        }
        equipSelectedUnitIdx = heroBuildSelectedIdx;
        UnitType selGen = gens[heroBuildSelectedIdx].first;
        int uIdx = static_cast<int>(selGen);

        // Normalize gearViewSubTab into {2=Attributes, 0=Equipment, 1=Skills, 5=Talents}
        if (gearViewSubTab != 2 && gearViewSubTab != 0 && gearViewSubTab != 1 && gearViewSubTab != 5) {
            gearViewSubTab = 2;
        }

        // 1. Top < BACK Button
        if (mx >= G.backX && mx <= G.backX + G.backW && my >= G.backY && my <= G.backY + G.backH) {
            if (audio) audio->playChip();
            return MenuAction::BackToMainMenu;
        }

        // 2. Top Horizontal 4-Mode Tabs + [DETAILS] Button
        static const int kRailTabs[4] = { 2, 0, 1, 5 };
        for (int r = 0; r < 4; r++) {
            if (mx >= G.topTabX[r] && mx <= G.topTabX[r] + G.topTabW &&
                my >= G.topTabY && my <= G.topTabY + G.topTabH) {
                gearViewSubTab = kRailTabs[r];
                equipBagScroll = 0;
                skillStatusToast.clear();
                if (audio) audio->playChip();
                return MenuAction::None;
            }
        }
        if (mx >= G.detBtnX && mx <= G.detBtnX + G.detBtnW && my >= G.detBtnY && my <= G.detBtnY + G.detBtnH) {
            showFullStatsModal = true;
            if (audio) audio->playChip();
            return MenuAction::None;
        }

        // 3. Left Vertical General Navigation Sidebar (Filters, Square Avatar Grid, Scrollbar, Prev/Next)
        for (int f = 0; f < 2; f++) {
            if (mx >= G.fltX[f] && mx <= G.fltX[f] + G.fltW && my >= G.fltY && my <= G.fltY + G.fltH) {
                heroRosterFilter = f;
                heroStripOffset = 0;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
        }
        auto filteredGens = getFilteredGeneralIndices(gens, upgrades);
        int totalRows = std::max(1, ((int)filteredGens.size() + G.gridCols - 1) / G.gridCols);
        int maxRowScroll = std::max(0, totalRows - G.visRows);
        heroStripOffset = std::clamp(heroStripOffset, 0, maxRowScroll);

        int pageStep = std::max(1, G.visRows - 1);
        if (mx >= G.rosterPrevX && mx <= G.rosterPrevX + G.rosterNavBtnW &&
            my >= G.rosterNavY && my <= G.rosterNavY + G.rosterNavH) {
            heroStripOffset = std::max(0, heroStripOffset - pageStep);
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        if (mx >= G.rosterNextX && mx <= G.rosterNextX + G.rosterNavBtnW &&
            my >= G.rosterNavY && my <= G.rosterNavY + G.rosterNavH) {
            heroStripOffset = std::min(maxRowScroll, heroStripOffset + pageStep);
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        if (maxRowScroll > 0 &&
            mx >= G.sbX - 3.0f && mx <= G.rosterX + G.rosterW &&
            my >= G.listY && my <= G.listY + G.listH) {
            float frac = std::clamp(((float)my - G.listY) / std::max(1.0f, G.listH), 0.0f, 1.0f);
            heroStripOffset = std::clamp((int)std::lround(frac * (float)maxRowScroll), 0, maxRowScroll);
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        for (int r = 0; r < G.visRows; r++) {
            int rowIdx = heroStripOffset + r;
            if (rowIdx >= totalRows) break;
            float cy = G.listY + (float)r * (G.cardSq + G.cardGap);
            for (int c = 0; c < G.gridCols; c++) {
                int fPos = rowIdx * G.gridCols + c;
                if (fPos >= (int)filteredGens.size()) break;
                float cx = G.gridStartX + (float)c * (G.cardSq + G.cardGap);
                if (mx >= cx && mx <= cx + G.cardSq && my >= cy && my <= cy + G.cardSq) {
                    int gIdx = filteredGens[fPos];
                    heroBuildSelectedIdx = gIdx;
                    equipSelectedUnitIdx = gIdx;
                    equipInspectedGearUid = 0;
                    equipBagScroll = 0;
                    int tl = upgrades.getHeroTalentLevel(gens[gIdx].first);
                    selectedTalentNodeIdx = std::clamp(tl >= 6 ? 5 : tl, 0, 5);
                    for (int b = 0; b < 5; b++) heroStagedBooks[b] = 0;
                    skillStatusToast.clear();
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        }

        // 4. Stage 3D Turntable Controls (< / >) & Drag-to-Rotate
        if (mx >= G.rotLX && mx <= G.rotLX + G.rotW && my >= G.rotY && my <= G.rotY + G.rotH) {
            previewRotation -= 32.0f;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        if (mx >= G.rotRX && mx <= G.rotRX + G.rotW && my >= G.rotY && my <= G.rotY + G.rotH) {
            previewRotation += 32.0f;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        if (gearViewSubTab != 0 &&
            mx >= G.stageX && mx <= G.stageX + G.stageW &&
            my >= G.stageY && my <= G.stageY + G.stageH) {
            isDraggingPreview = true;
            dragLastX = mx;
            return MenuAction::None;
        }

        // 5. Mode-Specific Interactions (Locked General = STRICT VIEW-ONLY!)
        const bool genUnlocked = upgrades.isSupportUnlocked(selGen);
        if (!genUnlocked) {
            for (int b = 0; b < 5; b++) heroStagedBooks[b] = 0;
        }
        auto rejectLockedGen = [&]() -> MenuAction {
            skillStatusToast = "LOCKED GENERAL - VIEW ONLY! UNLOCK TO UPGRADE";
            skillStatusOk = false;
            skillStatusAt = animClock;
            if (audio) audio->playChip();
            return MenuAction::None;
        };
        if (gearViewSubTab == 2) {
            // ATTRIBUTES & ASCENSION: Stage EXP Books, Level Up, Breakthrough
            uint64_t stagedSum = 0;
            for (int b = 0; b < 5; b++) {
                heroStagedBooks[b] = std::min(heroStagedBooks[b], upgrades.heroExpBooks[b]);
                stagedSum += heroStagedBooks[b];
            }
            if (mx >= G.bookAutoX && mx <= G.bookAutoX + G.bookAutoW && my >= G.bookAutoY && my <= G.bookAutoY + G.bookAutoH) {
                if (!genUnlocked) return rejectLockedGen();
                if (upgrades.needsHeroBreakthrough(selGen)) {
                    skillStatusToast = "BREAKTHROUGH REQUIRED AT LV." + std::to_string(upgrades.getHeroLevel(selGen)) + " FIRST!";
                    skillStatusOk = false;
                } else if (upgrades.getHeroLevel(selGen) >= UpgradeManager::MAX_HERO_LEVEL) {
                    skillStatusToast = "MAX LEVEL " + std::to_string(UpgradeManager::MAX_HERO_LEVEL) + " REACHED!";
                    skillStatusOk = true;
                } else {
                    upgrades.computeAutoStageBooksForHero(selGen, 0, heroStagedBooks);
                    uint64_t picked = 0;
                    for (int b = 0; b < 5; b++) picked += heroStagedBooks[b];
                    if (picked > 0) {
                        skillStatusToast = "AUTO-STAGED OPTIMAL EXP BOOKS TO GATE!";
                        skillStatusOk = true;
                        if (audio) audio->playGold();
                    } else {
                        skillStatusToast = "NO EXP BOOKS IN INVENTORY YET!";
                        skillStatusOk = false;
                        if (audio) audio->playChip();
                    }
                }
                skillStatusAt = animClock;
                return MenuAction::None;
            }
            if (mx >= G.bookClrX && mx <= G.bookClrX + G.bookClrW && my >= G.bookClrY && my <= G.bookClrY + G.bookClrH) {
                if (!genUnlocked) return rejectLockedGen();
                for (int b = 0; b < 5; b++) heroStagedBooks[b] = 0;
                skillStatusToast.clear();
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            for (int b = 0; b < 5; b++) {
                float cx = G.bookCardX[b];
                if (mx >= cx && mx <= cx + G.bookCardW && my >= G.bookCardY && my <= G.bookCardY + G.bookCardH) {
                    if (!genUnlocked) return rejectLockedGen();
                    if (mx >= G.bookMinusX[b] && mx <= G.bookMinusX[b] + G.bookStepW &&
                        my >= G.bookStepY && my <= G.bookStepY + G.bookStepH) {
                        if (heroStagedBooks[b] > 0) {
                            heroStagedBooks[b]--;
                            if (audio) audio->playChip();
                        }
                        return MenuAction::None;
                    }
                    if (upgrades.needsHeroBreakthrough(selGen)) {
                        skillStatusToast = "BREAKTHROUGH AT LV." + std::to_string(upgrades.getHeroLevel(selGen)) + " REQUIRED FIRST!";
                        skillStatusOk = false;
                        skillStatusAt = animClock;
                        if (audio) audio->playChip();
                    } else if (upgrades.getHeroLevel(selGen) >= UpgradeManager::MAX_HERO_LEVEL) {
                        skillStatusToast = "MAX LEVEL " + std::to_string(UpgradeManager::MAX_HERO_LEVEL) + " REACHED!";
                        skillStatusOk = true;
                        skillStatusAt = animClock;
                    } else if (heroStagedBooks[b] < upgrades.heroExpBooks[b]) {
                        heroStagedBooks[b]++;
                        if (audio) audio->playChip();
                    } else {
                        static const char* kBkNames[5] = { "WHITE (1K)", "GREEN (12.5K)", "BLUE (50K)", "PURPLE (200K)", "GOLD (1M)" };
                        skillStatusToast = std::string("NO MORE ") + kBkNames[b] + " EXP BOOKS!";
                        skillStatusOk = false;
                        skillStatusAt = animClock;
                        if (audio) audio->playChip();
                    }
                    return MenuAction::None;
                }
            }
            if (mx >= G.lvBtn1X && mx <= G.lvBtn1X + G.lvBtn1W && my >= G.actY && my <= G.actY + G.actH) {
                if (!genUnlocked) return rejectLockedGen();
                if (stagedSum > 0) {
                    int predLv = upgrades.getHeroLevel(selGen);
                    uint64_t pCur = 0, pReq = 0, pFed = 0, pApp = 0, pExc = 0; uint64_t pRef[5] = {}; bool pHit = false;
                    upgrades.previewFeedExpToHero(selGen, heroStagedBooks, predLv, pCur, pReq, pFed, pApp, pExc, pRef, pHit);
                    int64_t needCoins = UpgradeManager::getHeroLevelRangeCoinCost(upgrades.getHeroLevel(selGen), predLv);
                    int lvGained = 0; uint64_t refund[5] = {};
                    if (upgrades.treasury < needCoins) {
                        skillStatusToast = "NEED " + formatCurrency(needCoins) + " COINS FOR LV." + std::to_string(predLv) + "!";
                        skillStatusOk = false;
                        if (audio) audio->playChip();
                    } else if (upgrades.applyExpBooksToHero(selGen, heroStagedBooks, lvGained, refund)) {
                        uint64_t refTotal = 0;
                        for (int b = 0; b < 5; b++) { heroStagedBooks[b] = 0; refTotal += refund[b]; }
                        skillStatusToast = "FED BOOKS -> +" + std::to_string(lvGained) + " LV (NOW LV." + std::to_string(upgrades.getHeroLevel(selGen)) + ")";
                        if (refTotal > 0) skillStatusToast += " | EXCESS REFUNDED!";
                        skillStatusOk = true;
                        if (audio) audio->playGold();
                    } else {
                        skillStatusToast = "UNABLE TO APPLY STAGED BOOKS!";
                        skillStatusOk = false;
                        if (audio) audio->playChip();
                    }
                } else if (upgrades.needsHeroBreakthrough(selGen)) {
                    skillStatusToast = "BREAKTHROUGH REQUIRED AT LV." + std::to_string(upgrades.getHeroLevel(selGen)) + " FIRST!";
                    skillStatusOk = false;
                } else if (upgrades.getHeroLevel(selGen) >= UpgradeManager::MAX_HERO_LEVEL) {
                    skillStatusToast = "MAX LEVEL " + std::to_string(UpgradeManager::MAX_HERO_LEVEL) + " REACHED!";
                    skillStatusOk = true;
                } else {
                    int64_t stepCoins = UpgradeManager::getHeroLevelUpCoinPerLevel(upgrades.getHeroLevel(selGen));
                    if (upgrades.treasury < stepCoins) {
                        skillStatusToast = "NEED " + formatCurrency(stepCoins) + " COINS FOR NEXT LEVEL!";
                        skillStatusOk = false;
                        if (audio) audio->playChip();
                    } else if (upgrades.levelUpHero(selGen, 1) > 0) {
                        skillStatusToast = "LEVEL UP! NOW LV." + std::to_string(upgrades.getHeroLevel(selGen)) + "/" + std::to_string(UpgradeManager::MAX_HERO_LEVEL);
                        skillStatusOk = true;
                        if (audio) audio->playGold();
                    } else {
                        skillStatusToast = "NEED MORE EXP BOOKS!";
                        skillStatusOk = false;
                        if (audio) audio->playChip();
                    }
                }
                skillStatusAt = animClock;
                return MenuAction::None;
            }
            if (mx >= G.lvBtn10X && mx <= G.lvBtn10X + G.lvBtn10W && my >= G.actY && my <= G.actY + G.actH) {
                if (stagedSum > 0) {
                    for (int b = 0; b < 5; b++) heroStagedBooks[b] = 0;
                    skillStatusToast = "CLEARED STAGED EXP BOOKS.";
                    skillStatusOk = true;
                    if (audio) audio->playChip();
                } else {
                    if (!genUnlocked) return rejectLockedGen();
                    int64_t stepCoins = UpgradeManager::getHeroLevelUpCoinPerLevel(upgrades.getHeroLevel(selGen));
                    int gained = upgrades.levelUpHero(selGen, 10);
                    if (gained > 0) {
                        skillStatusToast = "+" + std::to_string(gained) + " LEVELS -> LV." + std::to_string(upgrades.getHeroLevel(selGen)) + "/" + std::to_string(UpgradeManager::MAX_HERO_LEVEL) + "!";
                        skillStatusOk = true;
                        if (audio) audio->playGold();
                    } else {
                        skillStatusToast = upgrades.needsHeroBreakthrough(selGen)
                            ? "BREAKTHROUGH REQUIRED!"
                            : ((upgrades.treasury < stepCoins) ? ("NEED " + formatCurrency(stepCoins) + " COINS!") : "NOT ENOUGH EXP BOOKS!");
                        skillStatusOk = false;
                        if (audio) audio->playChip();
                    }
                }
                skillStatusAt = animClock;
                return MenuAction::None;
            }
            if (mx >= G.brkBtnX && mx <= G.brkBtnX + G.brkBtnW && my >= G.actY && my <= G.actY + G.actH) {
                if (!genUnlocked) return rejectLockedGen();
                if (!upgrades.needsHeroBreakthrough(selGen)) {
                    int gateLv = UpgradeManager::getHeroBreakthroughGateLevel(upgrades.getHeroBreakthroughTier(selGen));
                    skillStatusToast = (upgrades.getHeroBreakthroughTier(selGen) >= UpgradeManager::MAX_HERO_BREAKTHROUGH)
                        ? ("ALL " + std::to_string(UpgradeManager::MAX_HERO_BREAKTHROUGH) + " ASCENSION TIERS COMPLETED!")
                        : ("NEXT ASCENSION UNLOCKS AT LV." + std::to_string(gateLv) + "!");
                    skillStatusOk = false;
                    if (audio) audio->playChip();
                } else if (upgrades.breakthroughHero(selGen)) {
                    int lv = upgrades.getHeroLevel(selGen);
                    skillStatusToast = "ASCENSION SUCCESS! LV." + std::to_string(lv) + " TIER " + std::to_string(upgrades.getHeroBreakthroughTier(selGen)) + "/" + std::to_string(UpgradeManager::MAX_HERO_BREAKTHROUGH);
                    skillStatusOk = true;
                    if (audio) audio->playWarHorn();
                } else {
                    int bkCoins = 0, bkMatId = 0, bkMatQty = 0, neneCoreQty = 0, catId = -1, catQty = 0; uint64_t bkCry = 0;
                    upgrades.getHeroBreakthroughFullReq(selGen, bkCoins, bkCry, bkMatId, bkMatQty, neneCoreQty);
                    upgrades.getHeroBreakthroughCatalystReq(selGen, catId, catQty);
                    uint64_t ownMat = (bkMatId >= 0 && bkMatId < CRAFT_MAT_COUNT) ? upgrades.materialBag[bkMatId] : 0ULL;
                    uint64_t ownCat = (catId >= 0 && catId < CRAFT_MAT_COUNT) ? upgrades.materialBag[catId] : 0ULL;
                    uint64_t ownCore = upgrades.materialBag[Mat_ChronoCore];
                    if (neneCoreQty > 0 && ownCore < (uint64_t)neneCoreQty) {
                        skillStatusToast = "NEED " + std::to_string(neneCoreQty) + "x CHRONO CORE (ACT 4+ ONLY!)";
                    } else if (ownMat < (uint64_t)bkMatQty) {
                        skillStatusToast = "NEED " + std::to_string(bkMatQty) + "x " + std::string(GetCraftMatName(bkMatId)) + "!";
                    } else if (catQty > 0 && ownCat < (uint64_t)catQty) {
                        skillStatusToast = "NEED " + std::to_string(catQty) + "x " + std::string(GetCraftMatName(catId)) + "!";
                    } else {
                        skillStatusToast = "NEED " + formatCurrency(bkCoins) + "C + " + std::to_string(bkCry) + " STONES!";
                    }
                    skillStatusOk = false;
                    if (audio) audio->playChip();
                }
                skillStatusAt = animClock;
                return MenuAction::None;
            }
            return MenuAction::None;
        }

        if (gearViewSubTab == 0) {
            // EQUIPMENT & ORBITAL GEAR NODES
            for (int s = 0; s < 6; s++) {
                float sx = G.slotX[s], sy = G.slotY[s];
                uint32_t gid = (uIdx >= 0 && uIdx < UpgradeManager::UNIT_SLOT_CAP) ? upgrades.equippedGearIds[uIdx][s] : 0;
                if (gid != 0) {
                    float xBx = sx + G.slotW - G.uneqW - 3.0f, xBy = sy + 3.0f;
                    if (mx >= xBx && mx <= xBx + G.uneqW && my >= xBy && my <= xBy + G.uneqH) {
                        if (!genUnlocked) return rejectLockedGen();
                        upgrades.unequipSlotFromUnit(selGen, s);
                        if (equipInspectedGearUid == gid) equipInspectedGearUid = 0;
                        if (audio) audio->playChip();
                        return MenuAction::None;
                    }
                }
                if (mx >= sx && mx <= sx + G.slotW && my >= sy && my <= sy + G.slotH) {
                    if (gid != 0) equipInspectedGearUid = gid;
                    else { equipSlotFilter = s; equipBagScroll = 0; }
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            if (mx >= G.unallX && mx <= G.unallX + G.unallW && my >= G.eqTopY && my <= G.eqTopY + G.eqBtnH) {
                if (!genUnlocked) return rejectLockedGen();
                upgrades.unequipAllFromUnit(selGen);
                equipInspectedGearUid = 0;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            if (mx >= G.autoX && mx <= G.autoX + G.autoW && my >= G.eqTopY && my <= G.eqTopY + G.eqBtnH) {
                if (!genUnlocked) return rejectLockedGen();
                upgrades.autoEquipBestForUnit(selGen);
                if (audio) audio->playGold();
                return MenuAction::None;
            }
            if (equipInspectedGearUid != 0 && upgrades.findGearByUid(equipInspectedGearUid)) {
                int owner = upgrades.getGearEquipOwnerUnitIdx(equipInspectedGearUid);
                if (mx >= G.inspActBtnX && mx <= G.inspActBtnX + G.inspActBtnW &&
                    my >= G.inspActBtnY && my <= G.inspActBtnY + G.inspActBtnH) {
                    if (!genUnlocked) return rejectLockedGen();
                    const GearItem* gi = upgrades.findGearByUid(equipInspectedGearUid);
                    if (owner == uIdx && gi) {
                        upgrades.unequipSlotFromUnit(selGen, gi->slot);
                        if (audio) audio->playChip();
                    } else if (upgrades.equipGearToUnit(selGen, equipInspectedGearUid)) {
                        if (audio) audio->playSwordSlash();
                    }
                    return MenuAction::None;
                }
                if (mx >= G.inspSalvX && mx <= G.inspSalvX + G.inspSalvW &&
                    my >= G.inspSalvY && my <= G.inspSalvY + G.inspSalvH) {
                    if (!genUnlocked) return rejectLockedGen();
                    uint32_t delUid = equipInspectedGearUid;
                    if (upgrades.salvageGearItem(delUid)) {
                        equipInspectedGearUid = 0;
                        if (audio) audio->playGold();
                    }
                    return MenuAction::None;
                }
            }
            if (mx >= G.page1BtnX && mx <= G.page1BtnX + G.page1BtnW && my >= G.page1BtnY && my <= G.page1BtnY + G.page1BtnH) {
                equipBagScroll = 0;
                equipSlotFilter = -1;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            for (int f = 0; f < 7; f++) {
                float fx = G.innerX + (float)f * (G.chipW + 4.0f);
                if (mx >= fx && mx <= fx + G.chipW && my >= G.chipY && my <= G.chipY + 22.0f) {
                    equipSlotFilter = f - 1;
                    equipBagScroll = 0;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            const auto& bag = getSortedBagIndices(upgrades, equipSlotFilter);
            float bagAvailH = std::max(96.0f, G.panelY + G.panelH - G.bagTopY - 10.0f);
            SquareGridMetrics sqM = computeSquareGearGrid(G.innerX - 8.0f, G.bagTopY, G.innerW + 16.0f, bagAvailH, 3, 88.0f, 134.0f, (int)bag.size());
            equipBagScroll = std::clamp(equipBagScroll, 0, std::max(0, sqM.totalRows - sqM.visRows));
            for (int r = 0; r < sqM.visRows; r++) {
                int rowIdx = r + equipBagScroll;
                if (rowIdx >= sqM.totalRows) break;
                for (int c = 0; c < sqM.cols; c++) {
                    int bIdx = rowIdx * sqM.cols + c;
                    if (bIdx >= (int)bag.size()) break;
                    const GearItem& g = upgrades.gearInventory[bag[bIdx]];
                    float bx = sqM.startX + (float)c * (sqM.sq + sqM.gap);
                    float by = sqM.startY + (float)r * (sqM.sq + sqM.gap);
                    float btnH = 19.0f;
                    float btnY = by + sqM.sq - btnH - 4.0f;
                    float halfW = (sqM.sq - 12.0f) * 0.5f;
                    float eqX = bx + 4.0f;
                    float svX = bx + sqM.sq - halfW - 4.0f;
                    if (mx >= eqX && mx <= eqX + halfW && my >= btnY && my <= btnY + btnH) {
                        equipInspectedGearUid = g.uid;
                        if (!genUnlocked) return rejectLockedGen();
                        if (upgrades.equipGearToUnit(selGen, g.uid) && audio) audio->playSwordSlash();
                        return MenuAction::None;
                    }
                    if (mx >= svX && mx <= svX + halfW && my >= btnY && my <= btnY + btnH) {
                        if (!genUnlocked) return rejectLockedGen();
                        if (upgrades.salvageGearItem(g.uid)) {
                            if (equipInspectedGearUid == g.uid) equipInspectedGearUid = 0;
                            if (audio) audio->playGold();
                        }
                        return MenuAction::None;
                    }
                    if (mx >= bx && mx <= bx + sqM.sq && my >= by && my <= by + sqM.sq) {
                        equipInspectedGearUid = g.uid;
                        if (audio) audio->playChip();
                        return MenuAction::None;
                    }
                }
            }
            if (mx >= G.stageX && mx <= G.stageX + G.stageW && my >= G.stageY && my <= G.stageY + G.stageH) {
                isDraggingPreview = true;
                dragLastX = mx;
                return MenuAction::None;
            }
            return MenuAction::None;
        }

        if (gearViewSubTab == 1) {
            // CONNECTED 3-SKILL TRACE TREE
            for (int k = 0; k < 3; k++) {
                if (mx >= G.skillBtnX[k] && mx <= G.skillBtnX[k] + G.skillBtnW[k] &&
                    my >= G.skillBtnY[k] && my <= G.skillBtnY[k] + G.skillBtnH[k]) {
                    if (!genUnlocked) return rejectLockedGen();
                    int oldLv = upgrades.getUnitSkillLevel(selGen, k);
                    int needCoins = 0, reqMatId = 0, reqMatQty = 0;
                    upgrades.getUnitSkillUpgradeReq(selGen, k, needCoins, reqMatId, reqMatQty);
                    uint64_t ownMat = (reqMatId >= 0 && reqMatId < CRAFT_MAT_COUNT) ? upgrades.materialBag[reqMatId] : 0ULL;
                    if (oldLv >= 10) {
                        skillStatusToast = "SKILL " + std::to_string(k + 1) + " MAX CROWNED (LV.10/10)!";
                        skillStatusOk = true;
                        skillStatusAt = animClock;
                        if (audio) audio->playChip();
                    } else if (upgrades.treasury < needCoins) {
                        skillStatusToast = "SKILL " + std::to_string(k + 1) + ": NEED " + formatCurrency(needCoins - upgrades.treasury) + " MORE COINS!";
                        skillStatusOk = false;
                        skillStatusAt = animClock;
                        if (audio) audio->playChip();
                    } else if (ownMat < (uint64_t)reqMatQty) {
                        skillStatusToast = "SKILL " + std::to_string(k + 1) + ": NEED " + std::to_string((uint64_t)reqMatQty - ownMat) + " MORE " + std::string(GetCraftMatName(reqMatId)) + "!";
                        skillStatusOk = false;
                        skillStatusAt = animClock;
                        if (audio) audio->playChip();
                    } else if (upgrades.upgradeUnitSkill(selGen, k)) {
                        int newLv = upgrades.getUnitSkillLevel(selGen, k);
                        skillStatusToast = "SKILL " + std::to_string(k + 1) + " UPGRADED! LV." + std::to_string(oldLv) + " -> LV." + std::to_string(newLv) + "/10";
                        skillStatusOk = true;
                        skillStatusAt = animClock;
                        if (audio) audio->playGold();
                    }
                    return MenuAction::None;
                }
            }
            return MenuAction::None;
        }

        if (gearViewSubTab == 5) {
            // DUPLICATE TALENTS (T1..T6)
            for (int ti = 0; ti < 6; ti++) {
                if (mx >= G.talNodeX[ti] && mx <= G.talNodeX[ti] + G.talNodeW &&
                    my >= G.talNodeY[ti] && my <= G.talNodeY[ti] + G.talNodeH) {
                    selectedTalentNodeIdx = ti;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            if (mx >= G.talActBtnX && mx <= G.talActBtnX + G.talActBtnW &&
                my >= G.talActBtnY && my <= G.talActBtnY + G.talActBtnH) {
                if (!genUnlocked) return rejectLockedGen();
                bool ok = upgrades.activateHeroTalent(selGen, skillStatusToast);
                skillStatusOk = ok;
                skillStatusAt = animClock;
                if (ok) {
                    int newTLv = upgrades.getHeroTalentLevel(selGen);
                    selectedTalentNodeIdx = std::min(5, newTLv);
                    if (audio) audio->playGold();
                } else if (audio) {
                    audio->playChip();
                }
                return MenuAction::None;
            }
            if (mx >= G.talRecruitBtnX && mx <= G.talRecruitBtnX + G.talRecruitBtnW &&
                my >= G.talRecruitBtnY && my <= G.talRecruitBtnY + G.talRecruitBtnH) {
                standaloneGearMode = true;
                armoryFocusMode = 3;
                showEquipTab = true;
                recruitBannerTab = 0;
                upgrades.recruitFocusGeneralIdx = (uint8_t)std::clamp(heroBuildSelectedIdx, 0, UpgradeManager::MENTOR_GENERAL_COUNT - 1);
                recruitResultModalOpen = false;
                if (audio) audio->playChip();
                return MenuAction::None;
            }
            return MenuAction::None;
        }
        return MenuAction::None;
    }

    void renderGeneralsSanctum(int screenW, int screenH, int64_t treasury, const UpgradeManager& upgrades) {
        Renderer3D::setup2DProjection(screenW, screenH);
        soldierAvatarsBakedThisFrame = 0;
        const auto& gens = getBuildGenerals();
        heroRosterFilter = std::clamp(heroRosterFilter, 0, 1);
        heroBuildSelectedIdx = std::clamp(heroBuildSelectedIdx, 0, (int)gens.size() - 1);
        if (!upgrades.isSupportUnlocked(gens[heroBuildSelectedIdx].first)) {
            for (int i = 0; i < (int)gens.size(); i++) {
                if (upgrades.isSupportUnlocked(gens[i].first)) {
                    heroBuildSelectedIdx = i;
                    break;
                }
            }
        }
        equipSelectedUnitIdx = heroBuildSelectedIdx;
        UnitType selGen = gens[heroBuildSelectedIdx].first;
        std::string selName = gens[heroBuildSelectedIdx].second;
        int uIdx = static_cast<int>(selGen);
        const bool genUnlocked = upgrades.isSupportUnlocked(selGen);
        if (!genUnlocked) {
            for (int b = 0; b < 5; b++) heroStagedBooks[b] = 0;
        }
        if (gearViewSubTab != 2 && gearViewSubTab != 0 && gearViewSubTab != 1 && gearViewSubTab != 5) {
            gearViewSubTab = 2;
        }
        GeneralsSanctumLayout G = computeGeneralsSanctumLayout(screenW, screenH);
        auto filteredGens = getFilteredGeneralIndices(gens, upgrades);
        int totalRows = std::max(1, ((int)filteredGens.size() + G.gridCols - 1) / G.gridCols);
        int maxRowScroll = std::max(0, totalRows - G.visRows);
        heroStripOffset = std::clamp(heroStripOffset, 0, maxRowScroll);
        int dispRowOffset = heroStripOffset;
        int dispStartIdx = dispRowOffset * G.gridCols;

        // Pre-bake visible General 128x128 front-facing portraits BEFORE drawing backdrop
        int bakedPortraits = 0;
        if (AvatarLoader::getOrBakeGeneralPortraitTexture(selGen, screenW, screenH, false) == 0) {
            if (AvatarLoader::getOrBakeGeneralPortraitTexture(selGen, screenW, screenH, true) != 0) bakedPortraits++;
        }
        for (int i = 0; i < G.visCards && bakedPortraits < 3; i++) {
            int fPos = dispStartIdx + i;
            if (fPos >= (int)filteredGens.size()) break;
            UnitType gt = gens[filteredGens[fPos]].first;
            if (AvatarLoader::getOrBakeGeneralPortraitTexture(gt, screenW, screenH, false) == 0) {
                if (AvatarLoader::getOrBakeGeneralPortraitTexture(gt, screenW, screenH, true) != 0) bakedPortraits++;
            }
        }
        Renderer3D::setup2DProjection(screenW, screenH);

        UnitRoleInfo roleInfo = GetUnitKuroRoleInfo(selGen);
        GeneralElementInfo elemInfo = GetGeneralElementInfo(selGen);
        TierRank tRank = GetUnitTierRank(selGen);
        Color4 tCol = GetTierRankColor(tRank);
        GearWeaponKind reqWeap = GetUnitRequiredWeaponKind(selGen);
        const char* weapDispName = GetGeneralWeaponDisplayName(selGen);
        int lv = upgrades.getHeroLevel(selGen);
        int brk = upgrades.getHeroBreakthroughTier(selGen);
        bool needBrk = upgrades.needsHeroBreakthrough(selGen);
        uint64_t curExp = upgrades.getHeroExp(selGen);
        uint64_t reqExp = upgrades.getHeroExpRequired(selGen);
        int talLvBonus = upgrades.getHeroTalentLevel(selGen);
        int skLv0 = upgrades.getUnitSkillLevel(selGen, 0);
        int skLv1 = upgrades.getUnitSkillLevel(selGen, 1);
        int skLv2 = upgrades.getUnitSkillLevel(selGen, 2);
        int effSk0 = skLv0 + (talLvBonus >= 3 ? 2 : 0);
        int effSk1 = skLv1 + (talLvBonus >= 3 ? 2 : 0);
        int effSk2 = skLv2 + (talLvBonus >= 5 ? 2 : 0);
        UnitSkillScaleProfile skProf = GetKuroHoyoSkillProfile(selGen, effSk0, effSk1, effSk2);
        EquippedGearTotals tot = upgrades.computeEquippedGearBonus(selGen);

        float baseHp = 1000.0f, baseDmg = 100.0f, baseArm = 0.0f;
        getSoldierBaseStats(selGen, baseHp, baseDmg, baseArm);
        float heroHpMul = 1.0f, heroDmgMul = 1.0f, critDmgBonus = 0.0f;
        upgrades.getHeroStatScale(selGen, heroHpMul, heroDmgMul, critDmgBonus);
        UpgradeManager::HeroEvenBreakthroughBonus evBrk = upgrades.getHeroEvenBreakthroughBonus(selGen);
        skProf.skillDmgBonus  += evBrk.skillDmgBonus;
        skProf.burstDmgBonus  += evBrk.burstDmgBonus;
        skProf.healPowerBonus += evBrk.healBonus;
        double finalHp  = ((double)baseHp * (double)heroHpMul + (double)tot.hpFlat) * (1.0 + (double)tot.hpPct);
        double finalDmg = ((double)baseDmg * (double)heroDmgMul + (double)tot.dmgFlat) * (1.0 + (double)tot.dmgPct) * (double)skProf.basicMult;
        double finalArm = (double)baseArm + (double)tot.armorFlat + (double)evBrk.armorFlat;
        float critRatePct = std::clamp(0.12f + tot.critPct + skProf.traceCritRate + evBrk.critRate + (talLvBonus >= 6 ? 0.15f : 0.0f), 0.05f, 0.95f) * 100.0f;
        float critDmgPct  = 150.0f + (tot.critDmgPct + skProf.traceCritDmg + critDmgBonus + (selGen == UnitType::HeroChronoTraveler ? 0.0f : evBrk.critDmg)) * 100.0f + tot.critPct * 35.0f;
        float dmgRedPct   = std::min(60.0f, (tot.dmgReducePct + evBrk.dmgReduce) * 100.0f + (float)(finalArm / (finalArm + 400.0)) * 28.0f);
        float totalRegen3s = std::max(8.0f, std::round((float)finalHp * 0.025f)) + tot.hpRegenFlat;
        int cpVal = ComputeGachaCombatPower(finalHp, finalDmg, finalArm, critRatePct * 0.01f, (critDmgPct - 100.0f) * 0.01f,
                                            tot.dmgReducePct + evBrk.dmgReduce, skProf.skillDmgBonus, skProf.burstDmgBonus, skProf.totalLevel);

        // 1. Full-Screen Elemental Atmospheric Sanctum Backdrop + Orbit Rings
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.03f, 0.05f, 0.09f, 1.0f), false);
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH * 0.48f, Color4(elemInfo.color.r * 0.14f, elemInfo.color.g * 0.14f, elemInfo.color.b * 0.18f, 0.48f), false);
        UIRenderer::drawRect(0.0f, (float)screenH * 0.56f, (float)screenW, (float)screenH * 0.44f, Color4(0.02f, 0.03f, 0.07f, 0.76f), false);
        float stageMidX = G.stageX + G.stageW * 0.5f;
        float stageMidY = G.stageY + G.stageH * 0.46f;
        glDisable(GL_TEXTURE_2D);
        glColor4f(elemInfo.color.r, elemInfo.color.g, elemInfo.color.b, 0.08f);
        glBegin(GL_TRIANGLES);
        glVertex2f(stageMidX - G.stageW * 0.36f, 60.0f);
        glVertex2f(stageMidX + G.stageW * 0.36f, 60.0f);
        glVertex2f(stageMidX, (float)screenH);
        glEnd();
        drawOrbitRing2D(stageMidX, stageMidY, std::min(G.stageW, G.stageH) * 0.36f, 48, Color4(elemInfo.color.r, elemInfo.color.g, elemInfo.color.b, 0.14f), 1.3f, animClock * 8.0f);
        drawOrbitRing2D(stageMidX, stageMidY, std::min(G.stageW, G.stageH) * 0.46f, 48, Color4(0.96f, 0.78f, 0.28f, 0.08f), 1.0f, -animClock * 5.0f);
        UIRenderer::drawRect(0.0f, 60.0f, (float)screenW, 1.5f, elemInfo.color, false);

        // 2. Full-Height Center 3D Character Stage (with Mouse-Wheel Zoom in Attributes tab & Constellation Shards in Talents)
        int viewMode = (gearViewSubTab == 0) ? 0 : ((gearViewSubTab == 1) ? 1 : ((gearViewSubTab == 5) ? 5 : 2));
        float stageZoom = (gearViewSubTab == 2) ? sanctumStageZoom : 1.0f;
        renderGeneralFullStage3D(G.stageX, G.stageY, G.stageW, G.stageH, selGen, elemInfo.color, screenW, screenH, viewMode, stageZoom, talLvBonus);

        // Soft Stage Title & Floating Identity/Resonance HUD Card on 3D Stage
        std::string stageSubtitle = (gearViewSubTab == 0) ? (std::string(elemInfo.name) + " ARMORY  |  CLICK NODE OR FILTER")
                                  : ((gearViewSubTab == 1) ? (std::string(elemInfo.name) + " COMBAT TRACES")
                                  : ((gearViewSubTab == 5) ? (std::string(elemInfo.name) + " CONSTELLATION  |  T" + std::to_string(talLvBonus) + "/6")
                                                           : (std::string(elemInfo.name) + " SANCTUM  |  WHEEL TO ZOOM")));
        UIRenderer::drawStringCentered(stageSubtitle, G.stageX + G.stageW * 0.5f, G.stageY + 4.0f, 8.0f, elemInfo.color);

        if (gearViewSubTab != 0) {
            float hudW = std::min(238.0f, G.stageW - 16.0f);
            float hudH = 82.0f;
            float hudX = G.stageX + 8.0f;
            float hudY = G.stageY + 22.0f;
            UIRenderer::drawRect(hudX, hudY, hudW, hudH, Color4(0.04f, 0.07f, 0.13f, 0.78f), true, Color4(elemInfo.color.r, elemInfo.color.g, elemInfo.color.b, 0.75f));
            beginScissor(hudX + 4.0f, hudY + 2.0f, hudW - 8.0f, hudH - 4.0f, screenH);
            drawKuroRoleEmblem(roleInfo.category, hudX + 16.0f, hudY + 17.0f, 8.5f, roleInfo.color);
            UIRenderer::drawString(roleInfo.roleTitle, hudX + 30.0f, hudY + 10.0f, 7.6f, roleInfo.color);
            UIRenderer::drawString("H: " + std::to_string(GetGeneralHeightCm(selGen)) + " CM  |  " + GetUnitRaceLabel(selGen),
                                   hudX + 8.0f, hudY + 29.0f, 6.4f, Color4(0.86f, 0.94f, 1.0f));
            UIRenderer::drawString("+ " + std::string(elemInfo.resonanceTag), hudX + 8.0f, hudY + 45.0f, 6.2f, elemInfo.color);
            UIRenderer::drawString("CP: " + formatCurrency(cpVal), hudX + 8.0f, hudY + 61.0f, 7.6f, Color4(0.45f, 1.0f, 0.65f));
            endScissor();
        } else {
            float pillW = std::min(G.stageW - 16.0f, 300.0f);
            float pillX = G.stageX + (G.stageW - pillW) * 0.5f;
            float pillY = G.stageY + 18.0f;
            UIRenderer::drawRect(pillX, pillY, pillW, 20.0f, Color4(0.04f, 0.07f, 0.13f, 0.76f), true, Color4(elemInfo.color.r, elemInfo.color.g, elemInfo.color.b, 0.65f));
            beginScissor(pillX + 4.0f, pillY + 2.0f, pillW - 8.0f, 16.0f, screenH);
            UIRenderer::drawStringCentered(std::string(roleInfo.roleTitle) + "  |  CP: " + formatCurrency(cpVal), pillX + pillW * 0.5f, pillY + 4.0f, 6.8f, Color4(0.48f, 1.0f, 0.70f));
            endScissor();
        }

        UIRenderer::drawRect(G.rotLX - 4.0f, G.rotY - 2.0f, (G.rotRX + G.rotW) - G.rotLX + 8.0f, G.rotH + 4.0f,
                             Color4(0.04f, 0.07f, 0.13f, 0.72f), true, Color4(0.28f, 0.44f, 0.66f, 0.65f));
        UIRenderer::drawRect(G.rotLX, G.rotY, G.rotW, G.rotH, Color4(0.08f, 0.12f, 0.19f, 0.90f), true, Color4(0.45f, 0.80f, 1.0f, 0.75f));
        UIRenderer::drawStringCentered("<", G.rotLX + G.rotW * 0.5f, G.rotY + 6.0f, 9.6f, Color4(0.86f, 0.96f, 1.0f));
        char zBuf[64];
        if (gearViewSubTab == 2) std::snprintf(zBuf, sizeof(zBuf), "DRAG ROTATE | WHEEL ZOOM %.2fx", stageZoom);
        else std::snprintf(zBuf, sizeof(zBuf), "DRAG TO ROTATE");
        UIRenderer::drawStringCentered(zBuf, G.stageX + G.stageW * 0.5f, G.rotY + 8.0f, 7.2f, Color4(0.85f, 0.94f, 1.0f));
        UIRenderer::drawRect(G.rotRX, G.rotY, G.rotW, G.rotH, Color4(0.08f, 0.12f, 0.19f, 0.90f), true, Color4(0.45f, 0.80f, 1.0f, 0.75f));
        UIRenderer::drawStringCentered(">", G.rotRX + G.rotW * 0.5f, G.rotY + 6.0f, 9.6f, Color4(0.86f, 0.96f, 1.0f));

        // Floating Orbital 6-Gear Ring Around 3D General in Equipment Mode
        if (gearViewSubTab == 0) {
            float hubCX = G.stageX + G.stageW * 0.5f;
            float hubCY = G.stageY + G.stageH * 0.45f;
            glDisable(GL_TEXTURE_2D);
            glLineWidth(2.0f);
            for (int s = 0; s < 6; s++) {
                uint32_t gid = (uIdx >= 0 && uIdx < UpgradeManager::UNIT_SLOT_CAP) ? upgrades.equippedGearIds[uIdx][s] : 0;
                const GearItem* eq = (gid != 0) ? upgrades.findGearByUid(gid) : nullptr;
                Color4 lc = eq ? GetGearRarityColor(eq->rarity, animClock, (float)s * 0.5f) : Color4(0.28f, 0.36f, 0.48f, 0.55f);
                float nodeX = (s < 3) ? (G.slotX[s] + G.slotW) : G.slotX[s];
                float nodeY = G.slotY[s] + G.slotH * 0.5f;
                glColor4f(lc.r, lc.g, lc.b, eq ? 0.85f : 0.40f);
                glBegin(GL_LINES);
                glVertex2f(hubCX, hubCY);
                glVertex2f(nodeX, nodeY);
                glEnd();
                drawDiamondPip(nodeX, nodeY, 4.0f, eq ? lc : Color4(0.14f, 0.18f, 0.26f), lc);
            }
            glLineWidth(1.0f);

            for (int s = 0; s < 6; s++) {
                float sx = G.slotX[s], sy = G.slotY[s];
                uint32_t gid = (uIdx >= 0 && uIdx < UpgradeManager::UNIT_SLOT_CAP) ? upgrades.equippedGearIds[uIdx][s] : 0;
                const GearItem* eq = (gid != 0) ? upgrades.findGearByUid(gid) : nullptr;
                bool isInsp = (gid != 0 && gid == equipInspectedGearUid);
                Color4 rc = eq ? GetGearRarityColor(eq->rarity, animClock, (float)s * 0.5f) : Color4(0.30f, 0.38f, 0.50f);
                if (eq) drawRarityBorderRect(sx, sy, G.slotW, G.slotH, eq->rarity, (float)s * 0.5f, isInsp);
                else    UIRenderer::drawRect(sx, sy, G.slotW, G.slotH, Color4(0.06f, 0.09f, 0.15f, 0.88f), true, rc);

                float mvSz = std::max(26.0f, G.slotH - 34.0f);
                float mvX = sx + (G.slotW - mvSz) * 0.5f;
                float mvY = sy + 15.0f;
                uint8_t wKind = eq ? eq->weaponKind : (uint8_t)reqWeap;
                UIRenderer::drawRect(mvX, mvY, mvSz, mvSz, Color4(0.03f, 0.04f, 0.08f, 0.94f), true,
                                     eq ? getGearSetAccentColor(eq->setId, animClock) : Color4(0.22f, 0.28f, 0.36f));
                renderGear3DViewport(mvX + 1.0f, mvY + 1.0f, mvSz - 2.0f, mvSz - 2.0f,
                                     (uint8_t)s, eq ? eq->setId : 0, rc, screenW, screenH, (eq == nullptr), 16.5f, wKind);

                beginScissor(sx + 2.0f, sy + 2.0f, G.slotW - 4.0f, G.slotH - 4.0f, screenH);
                std::string topLbl = eq ? (std::string(getGearSetShortTag(eq->setId)) + (eq->enhanceLevel > 0 ? ("+" + std::to_string((int)eq->enhanceLevel)) : "")) : std::string(GetGearSlotShortTag((uint8_t)s));
                UIRenderer::drawString(topLbl, sx + 4.0f, sy + 3.0f, 6.8f, eq ? getGearSetAccentColor(eq->setId, animClock) : Color4(0.58f, 0.68f, 0.80f));
                if (eq) {
                    UIRenderer::drawStringCentered(FormatGearStatLine(eq->mainType, GetGearEnhanceMainVal(*eq)), sx + G.slotW * 0.5f, sy + G.slotH - 15.0f, 6.8f, Color4(1.0f, 0.90f, 0.34f));
                } else {
                    UIRenderer::drawStringCentered("EMPTY", sx + G.slotW * 0.5f, sy + G.slotH - 15.0f, 6.6f, Color4(0.48f, 0.56f, 0.68f));
                }
                endScissor();
                if (eq) {
                    float xBx = sx + G.slotW - G.uneqW - 3.0f, xBy = sy + 3.0f;
                    UIRenderer::drawRect(xBx, xBy, G.uneqW, G.uneqH, Color4(0.48f, 0.14f, 0.14f, 0.96f), true, Color4(1.0f, 0.45f, 0.45f));
                    UIRenderer::drawStringCentered("X", xBx + G.uneqW * 0.5f, xBy + 3.0f, 7.6f, Color4(1, 1, 1));
                }
            }
        }

        // 3. Top Translucent Header Bar (< BACK | 4 Horizontal Mode Tabs + DETAILS | Coins & Stones)
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, 60.0f, Color4(0.04f, 0.07f, 0.13f, 0.92f), false);
        bool backHov = (hoverX >= G.backX && hoverX <= G.backX + G.backW && hoverY >= G.backY && hoverY <= G.backY + G.backH);
        UIRenderer::drawRect(G.backX, G.backY, G.backW, G.backH,
                             backHov ? Color4(0.20f, 0.26f, 0.38f, 0.96f) : Color4(0.12f, 0.17f, 0.27f, 0.92f),
                             true, Color4(0.96f, 0.77f, 0.24f, backHov ? 1.0f : 0.85f));
        UIRenderer::drawStringCentered("< BACK", G.backX + G.backW * 0.5f, G.backY + 11.0f, 9.8f, Color4(0.96f, 0.82f, 0.32f));

        static const int kRailTabs[4] = { 2, 0, 1, 5 };
        static const char* kNavNames[4] = { "ATTRIBUTES", "EQUIPMENT", "SKILLS", "TALENTS" };
        static const char* kNavTags[4]  = { "LV.300", "6-ORBIT", "TRACES", "CONSTEL" };
        for (int r = 0; r < 4; r++) {
            float tx = G.topTabX[r], ty = G.topTabY, tw = G.topTabW, th = G.topTabH;
            bool isSel = (gearViewSubTab == kRailTabs[r]);
            bool isHov = (hoverX >= tx && hoverX <= tx + tw && hoverY >= ty && hoverY <= ty + th);
            Color4 nBg = isSel
                ? Color4(elemInfo.color.r * 0.22f + 0.08f, elemInfo.color.g * 0.22f + 0.10f, elemInfo.color.b * 0.22f + 0.16f, 0.96f)
                : (isHov ? Color4(0.11f, 0.16f, 0.26f, 0.92f) : Color4(0.06f, 0.09f, 0.15f, 0.86f));
            Color4 nBd = isSel ? Color4(1.0f, 0.86f, 0.28f) : (isHov ? Color4(0.50f, 0.74f, 0.96f) : Color4(0.26f, 0.36f, 0.52f, 0.78f));
            UIRenderer::drawRect(tx, ty, tw, th, nBg, true, nBd);
            if (isSel) {
                UIRenderer::drawRect(tx + 3.0f, ty + th - 3.5f, tw - 6.0f, 3.0f, elemInfo.color, false);
            }
            drawDiamondPip(tx + 13.0f, ty + th * 0.5f, isSel ? 5.2f : 4.0f,
                           isSel ? Color4(1.0f, 0.88f, 0.30f) : Color4(0.22f, 0.30f, 0.44f),
                           isSel ? Color4(1, 1, 1) : Color4(0.45f, 0.68f, 0.92f));
            beginScissor(tx + 22.0f, ty + 2.0f, tw - 25.0f, th - 6.0f, screenH);
            UIRenderer::drawString(kNavNames[r], tx + 23.0f, ty + 6.0f, 7.8f,
                                   isSel ? Color4(1.0f, 0.95f, 0.52f) : Color4(0.88f, 0.93f, 1.0f));
            UIRenderer::drawString(kNavTags[r], tx + 23.0f, ty + 21.0f, 6.0f,
                                   isSel ? Color4(0.55f, 0.96f, 1.0f) : Color4(0.54f, 0.64f, 0.78f));
            endScissor();
        }

        bool detHov = (hoverX >= G.detBtnX && hoverX <= G.detBtnX + G.detBtnW && hoverY >= G.detBtnY && hoverY <= G.detBtnY + G.detBtnH);
        UIRenderer::drawRect(G.detBtnX, G.detBtnY, G.detBtnW, G.detBtnH,
                             detHov ? Color4(0.18f, 0.38f, 0.62f, 0.96f) : Color4(0.12f, 0.25f, 0.42f, 0.94f),
                             true, Color4(0.45f, 0.90f, 1.0f));
        UIRenderer::drawStringCentered("DETAILS", G.detBtnX + G.detBtnW * 0.5f, G.detBtnY + 12.0f, 7.8f, Color4(1, 1, 1));

        UIRenderer::drawRect(G.coinX, G.coinY, G.coinW, G.coinH, Color4(0.07f, 0.10f, 0.17f, 0.94f), true, Color4(0.96f, 0.80f, 0.26f, 0.88f));
        UIRenderer::drawString("COINS: " + formatCurrency(treasury), G.coinX + 10.0f, G.coinY + 6.0f, 8.8f, Color4(1.0f, 0.88f, 0.30f));
        UIRenderer::drawString("STONES: " + std::to_string(upgrades.heroEnhCrystals) + "  |  BOOKS: " + std::to_string(upgrades.getTotalBookExp() / 1000ULL) + "K",
                               G.coinX + 10.0f, G.coinY + 23.0f, 6.9f, Color4(0.48f, 0.96f, 0.82f));

        // 4. Left Vertical General Navigation Sidebar (Strict 1:1 Square Avatars, Owned Only)
        UIRenderer::drawRect(G.rosterX, G.rosterY, G.rosterW, G.rosterH, Color4(0.04f, 0.06f, 0.11f, 0.94f), true, elemInfo.color);
        UIRenderer::drawRect(G.rosterX + 1.0f, G.rosterY + 1.0f, G.rosterW - 2.0f, 3.0f, elemInfo.color, false);

        int ownedCount = 0;
        for (const auto& gp : gens) {
            if (upgrades.isSupportUnlocked(gp.first)) ownedCount++;
        }
        UIRenderer::drawString("GENERALS", G.rosterX + 10.0f, G.rosterHdrY + 2.0f, 8.8f, Color4(1.0f, 0.92f, 0.40f));
        std::string ownTxt = "OWNED " + std::to_string(ownedCount) + "/" + std::to_string(gens.size());
        UIRenderer::drawRect(G.rosterX + G.rosterW - 86.0f, G.rosterHdrY, 78.0f, 18.0f, Color4(0.08f, 0.14f, 0.24f, 0.94f), true, Color4(0.42f, 0.84f, 1.0f, 0.78f));
        UIRenderer::drawStringCentered(ownTxt, G.rosterX + G.rosterW - 47.0f, G.rosterHdrY + 3.5f, 6.4f, Color4(0.65f, 0.96f, 1.0f));

        static const char* kRosterFltLbl[2] = { "ALL", "BRK!" };
        for (int f = 0; f < 2; f++) {
            bool act = (heroRosterFilter == f);
            bool hov = (hoverX >= G.fltX[f] && hoverX <= G.fltX[f] + G.fltW && hoverY >= G.fltY && hoverY <= G.fltY + G.fltH);
            Color4 fBg = act ? Color4(0.18f, 0.34f, 0.54f, 0.96f) : (hov ? Color4(0.11f, 0.16f, 0.24f, 0.92f) : Color4(0.07f, 0.10f, 0.16f, 0.90f));
            Color4 fBd = act ? Color4(1.0f, 0.86f, 0.28f) : Color4(0.28f, 0.38f, 0.54f);
            UIRenderer::drawRect(G.fltX[f], G.fltY, G.fltW, G.fltH, fBg, true, fBd);
            UIRenderer::drawStringCentered(kRosterFltLbl[f], G.fltX[f] + G.fltW * 0.5f, G.fltY + 5.0f, 6.8f,
                                           act ? Color4(1.0f, 0.95f, 0.52f) : Color4(0.80f, 0.88f, 0.98f));
        }

        if (filteredGens.empty()) {
            const char* emptyMsg = (heroRosterFilter == 1) ? "NO GENERALS NEED BRK!" : "NO OWNED GENERALS";
            UIRenderer::drawStringCentered(emptyMsg, G.listX + G.listW * 0.5f, G.listY + G.listH * 0.45f, 7.2f, Color4(0.66f, 0.74f, 0.86f));
        } else {
            beginScissor(G.listX - 2.0f, G.listY - 2.0f, G.listW + 4.0f, G.listH + 4.0f, screenH);
            float sq = G.cardSq;
            for (int r = 0; r < G.visRows; r++) {
                int rowIdx = dispRowOffset + r;
                if (rowIdx >= totalRows) break;
                float cy = G.listY + (float)r * (sq + G.cardGap);
                for (int c = 0; c < G.gridCols; c++) {
                    int fPos = rowIdx * G.gridCols + c;
                    if (fPos >= (int)filteredGens.size()) break;
                    int gIdx = filteredGens[fPos];
                    UnitType gt = gens[gIdx].first;
                    const char* gName = gens[gIdx].second;
                    bool sel = (gIdx == heroBuildSelectedIdx);
                    int gLv = upgrades.getHeroLevel(gt);
                    bool gBrk = upgrades.needsHeroBreakthrough(gt);
                    int gTal = upgrades.getHeroTalentLevel(gt);
                    UnitRoleInfo gRole = GetUnitKuroRoleInfo(gt);
                    GeneralElementInfo gEl = GetGeneralElementInfo(gt);

                    float cx = G.gridStartX + (float)c * (sq + G.cardGap);
                    bool hov = (hoverX >= cx && hoverX <= cx + sq && hoverY >= cy && hoverY <= cy + sq);

                    Color4 cBg = sel
                        ? Color4(gEl.color.r * 0.16f + 0.09f, gEl.color.g * 0.16f + 0.12f, gEl.color.b * 0.16f + 0.18f, 0.98f)
                        : (hov ? Color4(0.11f, 0.16f, 0.25f, 0.95f) : Color4(0.05f, 0.08f, 0.13f, 0.96f));
                    Color4 cBd = sel ? Color4(1.0f, 0.88f, 0.28f)
                                     : (hov ? Color4(0.55f, 0.82f, 1.0f)
                                            : (gBrk ? Color4(1.0f, 0.56f, 0.24f) : gEl.color));
                    UIRenderer::drawRect(cx, cy, sq, sq, cBg, true, cBd);

                    GLuint avTex = getOrBakeSoldierAvatarTex(gt, screenW, screenH, false);
                    if (avTex != 0) {
                        glEnable(GL_TEXTURE_2D);
                        glBindTexture(GL_TEXTURE_2D, avTex);
                        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                        glBegin(GL_QUADS);
                        glTexCoord2f(0.0f, 1.0f); glVertex2f(cx + 1.5f, cy + 1.5f);
                        glTexCoord2f(1.0f, 1.0f); glVertex2f(cx + sq - 1.5f, cy + 1.5f);
                        glTexCoord2f(1.0f, 0.0f); glVertex2f(cx + sq - 1.5f, cy + sq - 1.5f);
                        glTexCoord2f(0.0f, 0.0f); glVertex2f(cx + 1.5f, cy + sq - 1.5f);
                        glEnd();
                        glBindTexture(GL_TEXTURE_2D, 0);
                        glDisable(GL_TEXTURE_2D);
                    } else {
                        drawUnitMiniAvatar(gt, cx + 2.0f, cy + 2.0f, sq - 4.0f, gRole.color);
                    }

                    // Top element bar & compact inside-square overlays (no rectangular extra area)
                    UIRenderer::drawRect(cx + 1.5f, cy + 1.5f, sq - 3.0f, 2.5f, gEl.color, false);

                    std::string lvPill = "LV." + std::to_string(gLv);
                    float lvW = std::min(38.0f, sq * 0.44f);
                    UIRenderer::drawRect(cx + 3.0f, cy + 5.0f, lvW, 11.0f, Color4(0.05f, 0.10f, 0.18f, 0.88f), true, Color4(0.45f, 0.82f, 1.0f, 0.85f));
                    UIRenderer::drawStringCentered(lvPill, cx + 3.0f + lvW * 0.5f, cy + 6.0f, 5.4f, Color4(0.90f, 0.97f, 1.0f));

                    if (gBrk) {
                        UIRenderer::drawRect(cx + sq - 31.0f, cy + 5.0f, 28.0f, 11.0f, Color4(0.44f, 0.22f, 0.08f, 0.92f), true, Color4(1.0f, 0.72f, 0.25f));
                        UIRenderer::drawStringCentered("BRK!", cx + sq - 17.0f, cy + 6.0f, 5.4f, Color4(1.0f, 0.90f, 0.42f));
                    } else if (gTal > 0) {
                        UIRenderer::drawRect(cx + sq - 23.0f, cy + 5.0f, 20.0f, 11.0f, Color4(0.28f, 0.14f, 0.38f, 0.90f), true, Color4(0.86f, 0.55f, 1.0f));
                        UIRenderer::drawStringCentered("T" + std::to_string(gTal), cx + sq - 13.0f, cy + 6.0f, 5.4f, Color4(1.0f, 0.92f, 0.58f));
                    }

                    UIRenderer::drawRect(cx + 1.5f, cy + sq - 16.0f, sq - 3.0f, 14.5f, Color4(0.03f, 0.05f, 0.09f, 0.84f), false);
                    UIRenderer::drawStringCentered(shortRosterName(gName, 11), cx + sq * 0.5f, cy + sq - 13.5f, 5.9f,
                                                   sel ? Color4(1.0f, 0.95f, 0.45f) : Color4(0.92f, 0.96f, 1.0f));

                    if (sel) {
                        drawSelectionBrackets(cx - 1.5f, cy - 1.5f, sq + 3.0f, sq + 3.0f, Color4(1.0f, 0.90f, 0.30f), 6.0f);
                    }
                }
            }
            endScissor();
        }

        // Left Sidebar Scrollbar
        UIRenderer::drawRect(G.sbX, G.listY, 6.0f, G.listH, Color4(0.09f, 0.12f, 0.18f, 0.92f), true, Color4(0.24f, 0.32f, 0.46f));
        if (maxRowScroll > 0 && !filteredGens.empty()) {
            float visFrac = std::clamp((float)G.visRows / (float)totalRows, 0.14f, 1.0f);
            float thH = std::max(18.0f, G.listH * visFrac);
            float thY = G.listY + ((float)dispRowOffset / (float)maxRowScroll) * (G.listH - thH);
            UIRenderer::drawRect(G.sbX + 0.5f, thY, 5.0f, thH, elemInfo.color, true, Color4(1.0f, 0.90f, 0.45f));
        }

        // Left Sidebar Bottom Prev/Next Bar
        UIRenderer::drawRect(G.rosterPrevX, G.rosterNavY, G.rosterNavBtnW, G.rosterNavH,
                             dispRowOffset > 0 ? Color4(0.14f, 0.24f, 0.40f, 0.94f) : Color4(0.06f, 0.08f, 0.13f, 0.72f),
                             true, dispRowOffset > 0 ? Color4(0.55f, 0.88f, 1.0f) : Color4(0.24f, 0.30f, 0.40f));
        UIRenderer::drawStringCentered("< PREV", G.rosterPrevX + G.rosterNavBtnW * 0.5f, G.rosterNavY + 7.0f, 6.5f,
                                       dispRowOffset > 0 ? Color4(1, 1, 1) : Color4(0.45f, 0.52f, 0.64f));
        int showA = filteredGens.empty() ? 0 : (dispStartIdx + 1);
        int showB = std::min((int)filteredGens.size(), dispStartIdx + G.visCards);
        std::string rngLbl = std::to_string(showA) + "-" + std::to_string(showB) + " / " + std::to_string(filteredGens.size());
        UIRenderer::drawStringCentered(rngLbl, G.rosterX + G.rosterW * 0.5f, G.rosterNavY + 7.0f, 6.5f, Color4(0.86f, 0.94f, 1.0f));
        UIRenderer::drawRect(G.rosterNextX, G.rosterNavY, G.rosterNavBtnW, G.rosterNavH,
                             dispRowOffset < maxRowScroll ? Color4(0.14f, 0.24f, 0.40f, 0.94f) : Color4(0.06f, 0.08f, 0.13f, 0.72f),
                             true, dispRowOffset < maxRowScroll ? Color4(0.55f, 0.88f, 1.0f) : Color4(0.24f, 0.30f, 0.40f));
        UIRenderer::drawStringCentered("NEXT >", G.rosterNextX + G.rosterNavBtnW * 0.5f, G.rosterNavY + 7.0f, 6.5f,
                                       dispRowOffset < maxRowScroll ? Color4(1, 1, 1) : Color4(0.45f, 0.52f, 0.64f));

        // 5. Right Floating Frosted-Glass Details Drawer + Shared General Identity Header
        UIRenderer::drawRect(G.panelX, G.panelY, G.panelW, G.panelH, Color4(0.05f, 0.08f, 0.14f, 0.90f), true, Color4(0.40f, 0.72f, 0.96f, 0.85f));
        drawSelectionBrackets(G.panelX, G.panelY, G.panelW, G.panelH, elemInfo.color, 11.0f);

        UIRenderer::drawRect(G.innerX, G.panelY + 8.0f, 32.0f, 22.0f, GetTierRankBgColor(tRank), true, tCol);
        UIRenderer::drawStringCentered(GetTierRankLabel(tRank), G.innerX + 16.0f, G.panelY + 13.0f, 8.0f, tCol);
        UIRenderer::drawRect(G.innerX + 36.0f, G.panelY + 8.0f, 60.0f, 22.0f, elemInfo.bgColor, true, elemInfo.color);
        UIRenderer::drawStringCentered(elemInfo.name, G.innerX + 66.0f, G.panelY + 13.0f, 7.0f, elemInfo.color);
        UIRenderer::drawString(selName + (genUnlocked ? "" : " [LOCKED - VIEW ONLY]"), G.innerX + 102.0f, G.panelY + 10.0f, 9.6f,
                               genUnlocked ? Color4(1.0f, 0.94f, 0.42f) : Color4(1.0f, 0.46f, 0.42f));
        UIRenderer::drawString("LV. " + std::to_string(lv) + "/" + std::to_string(UpgradeManager::MAX_HERO_LEVEL), G.panelX + G.panelW - 102.0f, G.panelY + 12.0f, 9.0f, Color4(0.48f, 1.0f, 0.72f));
        UIRenderer::drawString(std::string(roleInfo.roleTitle) + "  |  ASC " + std::to_string(brk) + "/" + std::to_string(UpgradeManager::MAX_HERO_BREAKTHROUGH) + (needBrk ? " [GATE!]" : ""),
                               G.innerX + 36.0f, G.panelY + 32.0f, 7.2f, needBrk ? Color4(1.0f, 0.46f, 0.52f) : roleInfo.color);
        // 16-Diamond Ascension Track (Lv 20..300)
        for (int tp = 0; tp < UpgradeManager::MAX_HERO_BREAKTHROUGH; tp++) {
            float px = G.innerX + 40.0f + (float)tp * 12.0f;
            bool on = (tp < brk);
            drawDiamondPip(px, G.panelY + 50.0f, 3.6f,
                           on ? (tp >= 6 ? Color4(1.0f, 0.48f, 0.92f) : Color4(1.0f, 0.84f, 0.28f)) : Color4(0.14f, 0.18f, 0.26f),
                           on ? Color4(1.0f, 0.96f, 0.72f) : Color4(0.32f, 0.40f, 0.52f));
        }
        UIRenderer::drawString("CP " + formatCurrency(cpVal) + " | " + weapDispName, G.panelX + G.panelW - 196.0f, G.panelY + 44.0f, 6.8f, Color4(0.75f, 0.90f, 1.0f));
        UIRenderer::drawRect(G.innerX, G.panelY + G.hdrH, G.innerW, 1.5f, Color4(elemInfo.color.r, elemInfo.color.g, elemInfo.color.b, 0.55f), false);

        auto fmtExpU64 = [](uint64_t v) -> std::string {
            std::string raw = std::to_string(v);
            std::string out;
            int cnt = 0;
            for (int idx = (int)raw.size() - 1; idx >= 0; idx--) {
                out.push_back(raw[idx]);
                cnt++;
                if (cnt == 3 && idx > 0) { out.push_back(','); cnt = 0; }
            }
            std::reverse(out.begin(), out.end());
            return out;
        };

        auto drawExpBookVectorIcon = [](float cx, float cy, float sz, int tier, const Color4& col) {
            float hw = sz * 0.44f, hh = sz * 0.50f;
            UIRenderer::drawRect(cx - hw + 3.0f, cy - hh + 3.0f, hw * 2.0f - 1.0f, hh * 2.0f - 2.0f, Color4(0.94f, 0.90f, 0.78f, 0.96f), true, Color4(0.55f, 0.48f, 0.34f));
            UIRenderer::drawRect(cx - hw, cy - hh, hw * 2.0f - 3.0f, hh * 2.0f - 4.0f,
                                 Color4(col.r * 0.55f + 0.08f, col.g * 0.55f + 0.08f, col.b * 0.55f + 0.08f, 0.98f),
                                 true, Color4(std::min(1.0f, col.r * 1.15f), std::min(1.0f, col.g * 1.15f), std::min(1.0f, col.b * 1.15f)));
            UIRenderer::drawRect(cx - 5.0f, cy - 5.0f, 9.0f, 9.0f, Color4(0.98f, 0.84f, 0.30f, 0.96f), true, Color4(1.0f, 0.96f, 0.75f));
            for (int p = 0; p <= tier; p++) {
                UIRenderer::drawRect(cx - hw + 6.0f + (float)p * 4.5f, cy - hh + 4.0f, 3.0f, 3.0f, Color4(1.0f, 0.95f, 0.68f), false);
            }
        };

        if (gearViewSubTab == 2) {
            // ---- SUB-VIEW 2: ATTRIBUTES, ASCENSION & 5-TIER EXP BOOKS ----
            UIRenderer::drawRect(G.innerX, G.attrY, G.innerW, G.attrH, Color4(0.04f, 0.06f, 0.11f, 0.92f), true, Color4(0.28f, 0.44f, 0.66f));
            const char* kLbls[6] = { "MAX HP", "ATTACK", "DEFENSE", "CRIT RATE", "CRIT DMG", "DMG REDUCE" };
            std::string kVals[6] = {
                formatStatNum(finalHp), formatStatNum(finalDmg), formatStatNum(finalArm),
                std::to_string((int)std::lround(critRatePct)) + "%",
                std::to_string((int)std::lround(critDmgPct)) + "%",
                std::to_string((int)std::lround(dmgRedPct)) + "%"
            };
            Color4 kCols[6] = {
                Color4(0.42f, 1.0f, 0.62f), Color4(1.0f, 0.84f, 0.34f), Color4(0.45f, 0.88f, 1.0f),
                Color4(0.98f, 0.72f, 0.32f), Color4(1.0f, 0.48f, 0.84f), Color4(0.75f, 0.90f, 1.0f)
            };
            float rowW = (G.innerW - 24.0f) * 0.5f;
            for (int i = 0; i < 6; i++) {
                float rx = G.innerX + 10.0f + (float)(i % 2) * (rowW + 8.0f);
                float ry = G.attrY + 10.0f + (float)(i / 2) * 34.0f;
                UIRenderer::drawRect(rx, ry, rowW, 28.0f, (i % 2 == 0) ? Color4(0.07f, 0.11f, 0.18f, 0.90f) : Color4(0.06f, 0.09f, 0.15f, 0.90f), true, Color4(0.22f, 0.32f, 0.48f, 0.65f));
                UIRenderer::drawString(kLbls[i], rx + 8.0f, ry + 8.0f, 7.2f, Color4(0.72f, 0.82f, 0.94f));
                UIRenderer::drawString(kVals[i], rx + rowW - (float)kVals[i].size() * 6.0f - 8.0f, ry + 7.5f, 8.2f, kCols[i]);
            }

            // EXP & Breakthrough Gate Card
            uint64_t localStaged[5] = {}; uint64_t stagedCountTotal = 0;
            for (int b = 0; b < 5; b++) { localStaged[b] = std::min(heroStagedBooks[b], upgrades.heroExpBooks[b]); stagedCountTotal += localStaged[b]; }
            int prevLv = lv; uint64_t prevCurExp = curExp, prevReqExp = reqExp, prevFedExp = 0, prevAppliedExp = 0, prevExcessExp = 0;
            uint64_t prevRefund[5] = {}; bool prevHitsGate = false;
            if (stagedCountTotal > 0) {
                upgrades.previewFeedExpToHero(selGen, localStaged, prevLv, prevCurExp, prevReqExp, prevFedExp, prevAppliedExp, prevExcessExp, prevRefund, prevHitsGate);
            }

            UIRenderer::drawRect(G.innerX, G.expY, G.innerW, G.expH, Color4(0.04f, 0.07f, 0.12f, 0.94f), true, needBrk ? Color4(1.0f, 0.62f, 0.24f) : Color4(0.32f, 0.52f, 0.72f));
            float expPct = (reqExp > 0) ? std::clamp((float)curExp / (float)reqExp, 0.0f, 1.0f) : 1.0f;
            int64_t lvCoinFee = (stagedCountTotal > 0)
                ? UpgradeManager::getHeroLevelRangeCoinCost(lv, prevLv)
                : UpgradeManager::getHeroLevelUpCoinPerLevel(lv);
            std::string expHdr = (lv >= UpgradeManager::MAX_HERO_LEVEL)
                ? "MAX LEVEL 300"
                : ("EXP: " + fmtExpU64(curExp) + " / " + fmtExpU64(reqExp));
            if (stagedCountTotal > 0 && lv < UpgradeManager::MAX_HERO_LEVEL) {
                expHdr += " (+" + fmtExpU64(prevAppliedExp) + "->L" + std::to_string(prevLv) + ")";
            }
            if (lvCoinFee > 0 && lv < UpgradeManager::MAX_HERO_LEVEL) {
                expHdr += " | -" + formatCurrency(lvCoinFee) + "C";
            }
            UIRenderer::drawString(expHdr, G.innerX + 10.0f, G.expY + 8.0f, 7.2f, stagedCountTotal > 0 ? Color4(0.45f, 1.0f, 0.85f) : Color4(1.0f, 0.92f, 0.42f));
            UIRenderer::drawMeter(G.innerX + 10.0f, G.expY + 24.0f, G.innerW - 20.0f, 13.0f, expPct, Color4(0.28f, 0.92f, 0.56f));

            int bkCoins = 0, bkMatId = 0, bkMatQty = 0, neneCoreQty = 0, catId = -1, catQty = 0; uint64_t bkCry = 0;
            upgrades.getHeroBreakthroughFullReq(selGen, bkCoins, bkCry, bkMatId, bkMatQty, neneCoreQty);
            upgrades.getHeroBreakthroughCatalystReq(selGen, catId, catQty);
            uint64_t ownMat = (bkMatId >= 0 && bkMatId < CRAFT_MAT_COUNT) ? upgrades.materialBag[bkMatId] : 0ULL;
            uint64_t ownCat = (catId >= 0 && catId < CRAFT_MAT_COUNT) ? upgrades.materialBag[catId] : 0ULL;
            int gateLvNext = UpgradeManager::getHeroBreakthroughGateLevel(brk);
            bool ascOk = (upgrades.treasury >= bkCoins && upgrades.heroEnhCrystals >= bkCry &&
                          ownMat >= (uint64_t)bkMatQty && (catQty <= 0 || ownCat >= (uint64_t)catQty) &&
                          (neneCoreQty <= 0 || upgrades.materialBag[Mat_ChronoCore] >= (uint64_t)neneCoreQty));
            std::string ascLine = (brk >= UpgradeManager::MAX_HERO_BREAKTHROUGH)
                ? "ALL 16 ASCENSION TIERS MASTERED (MAX LV.300 UNLOCKED)"
                : ("Ascend (Lv." + std::to_string(gateLvNext) + "): " + formatCurrency(bkCoins) + "C+" + std::to_string(bkCry) + "Stn | " +
                   std::to_string(ownMat) + "/" + std::to_string(bkMatQty) + " " + std::string(GetCraftMatShort(bkMatId)));
            if (brk < UpgradeManager::MAX_HERO_BREAKTHROUGH && catQty > 0 && catId >= 0) {
                ascLine += " + " + std::to_string(ownCat) + "/" + std::to_string(catQty) + " " + std::string(GetCraftMatShort(catId));
            }
            UIRenderer::drawString(ascLine,
                                   G.innerX + 10.0f, G.expY + 46.0f, 6.5f,
                                   ascOk ? Color4(0.45f, 1.0f, 0.68f) : Color4(1.0f, 0.68f, 0.52f));
            std::string evLine = "EVEN ASC (2,4..16) " + std::string(evBrk.statName) + ": " + std::string(evBrk.totalLabel)
                               + " (" + std::string(evBrk.perStepLabel) + ")";
            if (selGen == UnitType::HeroChronoTraveler) {
                evLine += " | Core:" + std::to_string(upgrades.materialBag[Mat_ChronoCore]) + "/" + std::to_string(neneCoreQty);
            }
            UIRenderer::drawString(evLine, G.innerX + 10.0f, G.expY + 63.0f, 6.5f,
                                   selGen == UnitType::HeroChronoTraveler ? Color4(1.0f, 0.58f, 0.88f) : Color4(0.55f, 0.96f, 0.88f));

            // 5-Tier EXP Books Deck
            UIRenderer::drawRect(G.bookBoxX, G.bookBoxY, G.bookBoxW, G.bookBoxH, Color4(0.04f, 0.07f, 0.12f, 0.94f), true,
                                 stagedCountTotal > 0 ? Color4(0.40f, 0.94f, 1.0f) : Color4(0.32f, 0.48f, 0.68f));
            UIRenderer::drawString("EXP BOOKS (TAP TO STAGE  |  AUTO REFUND)", G.bookBoxX + 10.0f, G.bookBoxY + 9.0f, 7.4f, Color4(1.0f, 0.88f, 0.36f));
            UIRenderer::drawRect(G.bookAutoX, G.bookAutoY, G.bookAutoW, G.bookAutoH, Color4(0.14f, 0.38f, 0.48f, 0.96f), true, Color4(0.45f, 0.92f, 1.0f));
            UIRenderer::drawStringCentered("AUTO FILL", G.bookAutoX + G.bookAutoW * 0.5f, G.bookAutoY + 5.0f, 6.8f, Color4(1, 1, 1));
            UIRenderer::drawRect(G.bookClrX, G.bookClrY, G.bookClrW, G.bookClrH,
                                 stagedCountTotal > 0 ? Color4(0.46f, 0.18f, 0.22f, 0.96f) : Color4(0.16f, 0.19f, 0.25f, 0.90f),
                                 true, stagedCountTotal > 0 ? Color4(1.0f, 0.52f, 0.52f) : Color4(0.38f, 0.44f, 0.54f));
            UIRenderer::drawStringCentered("CLEAR", G.bookClrX + G.bookClrW * 0.5f, G.bookClrY + 5.0f, 6.8f, Color4(1, 1, 1));

            static const char* kBookNames[5] = { "WHITE", "GREEN", "BLUE", "PURPLE", "GOLD" };
            static const Color4 kBookCols[5] = {
                Color4(0.88f, 0.91f, 0.96f), Color4(0.32f, 0.92f, 0.52f), Color4(0.34f, 0.76f, 1.00f),
                Color4(0.80f, 0.44f, 1.00f), Color4(1.00f, 0.82f, 0.26f)
            };
            for (int b = 0; b < 5; b++) {
                float cx = G.bookCardX[b], cy = G.bookCardY, cw = G.bookCardW, ch = G.bookCardH;
                uint64_t owned = upgrades.heroExpBooks[b], staged = localStaged[b];
                Color4 col = kBookCols[b];
                bool active = (staged > 0), empty = (owned == 0);
                UIRenderer::drawRect(cx, cy, cw, ch, active ? Color4(col.r * 0.16f + 0.05f, col.g * 0.16f + 0.05f, col.b * 0.16f + 0.07f, 0.98f) : Color4(0.08f, 0.11f, 0.16f, 0.94f),
                                     true, active ? col : (empty ? Color4(0.24f, 0.28f, 0.35f) : Color4(col.r * 0.65f, col.g * 0.65f, col.b * 0.65f)));
                UIRenderer::drawString(kBookNames[b], cx + 4.0f, cy + 4.0f, 6.2f, empty ? Color4(0.50f, 0.55f, 0.62f) : col);
                UIRenderer::drawString("x" + std::to_string(owned), cx + cw - 24.0f, cy + 4.0f, 6.2f, empty ? Color4(0.45f, 0.48f, 0.54f) : Color4(0.92f, 0.96f, 1.0f));
                float iconY = cy + (ch - G.bookStepH - 12.0f) * 0.5f + 8.0f;
                drawExpBookVectorIcon(cx + cw * 0.5f, iconY, std::min(26.0f, ch * 0.30f), b, empty ? Color4(col.r * 0.4f, col.g * 0.4f, col.b * 0.4f) : col);
                UIRenderer::drawRect(G.bookMinusX[b], G.bookStepY, G.bookStepW, G.bookStepH, Color4(0.32f, 0.14f, 0.18f, 0.92f), true, Color4(0.95f, 0.45f, 0.45f));
                UIRenderer::drawStringCentered("-", G.bookMinusX[b] + G.bookStepW * 0.5f, G.bookStepY + 3.0f, 7.2f, Color4(1, 1, 1));
                UIRenderer::drawStringCentered(staged > 0 ? ("+" + std::to_string(staged)) : "0", cx + cw * 0.5f, G.bookStepY + 4.0f, 7.0f, staged > 0 ? Color4(0.45f, 1.0f, 0.85f) : Color4(0.58f, 0.64f, 0.72f));
                UIRenderer::drawRect(G.bookPlusX[b], G.bookStepY, G.bookStepW, G.bookStepH, Color4(0.14f, 0.36f, 0.22f, 0.92f), true, Color4(0.45f, 1.0f, 0.62f));
                UIRenderer::drawStringCentered("+", G.bookPlusX[b] + G.bookStepW * 0.5f, G.bookStepY + 3.0f, 7.2f, Color4(1, 1, 1));
            }
            if (!skillStatusToast.empty() && (animClock - skillStatusAt) < 4.0f) {
                UIRenderer::drawString(skillStatusToast, G.innerX + 4.0f, G.actY - 14.0f, 7.4f,
                                       skillStatusOk ? Color4(0.42f, 1.0f, 0.60f) : Color4(1.0f, 0.45f, 0.38f));
            }
            if (stagedCountTotal > 0 && genUnlocked) {
                int dLv = std::max(0, prevLv - lv);
                UIRenderer::drawRect(G.lvBtn1X, G.actY, G.lvBtn1W, G.actH, Color4(0.14f, 0.50f, 0.28f, 0.98f), true, Color4(0.46f, 1.0f, 0.64f));
                UIRenderer::drawStringCentered(dLv > 0 ? ("FEED (+" + std::to_string(dLv) + " LV)") : "FEED BOOKS", G.lvBtn1X + G.lvBtn1W * 0.5f, G.actY + 10.0f, 8.2f, Color4(1, 1, 1));
                UIRenderer::drawRect(G.lvBtn10X, G.actY, G.lvBtn10W, G.actH, Color4(0.44f, 0.16f, 0.22f, 0.96f), true, Color4(1.0f, 0.54f, 0.54f));
                UIRenderer::drawStringCentered("CLEAR", G.lvBtn10X + G.lvBtn10W * 0.5f, G.actY + 10.0f, 8.2f, Color4(1, 1, 1));
            } else {
                UIRenderer::drawRect(G.lvBtn1X, G.actY, G.lvBtn1W, G.actH,
                                     genUnlocked ? Color4(0.14f, 0.44f, 0.24f, 0.96f) : Color4(0.18f, 0.14f, 0.16f, 0.85f),
                                     true, genUnlocked ? Color4(0.42f, 1.0f, 0.58f) : Color4(0.48f, 0.28f, 0.28f));
                UIRenderer::drawStringCentered(genUnlocked ? "LEVEL UP (+1)" : "LOCKED", G.lvBtn1X + G.lvBtn1W * 0.5f, G.actY + 10.0f, 8.4f,
                                               genUnlocked ? Color4(1, 1, 1) : Color4(0.75f, 0.52f, 0.50f));
                UIRenderer::drawRect(G.lvBtn10X, G.actY, G.lvBtn10W, G.actH,
                                     genUnlocked ? Color4(0.14f, 0.32f, 0.52f, 0.96f) : Color4(0.18f, 0.14f, 0.16f, 0.85f),
                                     true, genUnlocked ? Color4(0.42f, 0.88f, 1.0f) : Color4(0.48f, 0.28f, 0.28f));
                UIRenderer::drawStringCentered(genUnlocked ? "LEVEL +10" : "VIEW ONLY", G.lvBtn10X + G.lvBtn10W * 0.5f, G.actY + 10.0f, 8.4f,
                                               genUnlocked ? Color4(1, 1, 1) : Color4(0.75f, 0.52f, 0.50f));
            }
            UIRenderer::drawRect(G.brkBtnX, G.actY, G.brkBtnW, G.actH,
                                 (!genUnlocked) ? Color4(0.18f, 0.14f, 0.16f, 0.85f) : (needBrk ? Color4(0.56f, 0.16f, 0.44f, 0.98f) : Color4(0.18f, 0.20f, 0.26f, 0.90f)),
                                 true, (!genUnlocked) ? Color4(0.48f, 0.28f, 0.28f) : (needBrk ? Color4(1.0f, 0.85f, 0.28f) : Color4(0.38f, 0.44f, 0.54f)));
            int nxtGate = UpgradeManager::getHeroBreakthroughGateLevel(brk);
            std::string brkBtnLbl = (!genUnlocked) ? "LOCKED" : (needBrk ? "ASCEND NOW!" : ((brk >= UpgradeManager::MAX_HERO_BREAKTHROUGH) ? "ASC MAX 16/16" : ("ASC @ LV." + std::to_string(nxtGate))));
            UIRenderer::drawStringCentered(brkBtnLbl, G.brkBtnX + G.brkBtnW * 0.5f, G.actY + 10.0f, 8.2f,
                                           genUnlocked ? Color4(1, 1, 1) : Color4(0.75f, 0.52f, 0.50f));
        } else if (gearViewSubTab == 0) {
            // ---- SUB-VIEW 0: EQUIPMENT INSPECTOR & FREE GEAR BAG ----
            UIRenderer::drawString("SET: " + (tot.activeSetCount > 0 ? (std::string(GetGearSetName((uint8_t)tot.bestSetId)) + " (" + std::to_string(tot.bestSetPieces) + "pc)") : "NO ACTIVE SET BONUS"),
                                   G.innerX, G.eqTopY + 5.0f, 7.6f, tot.activeSetCount > 0 ? Color4(0.45f, 1.0f, 0.65f) : Color4(0.68f, 0.78f, 0.90f));
            UIRenderer::drawRect(G.unallX, G.eqTopY, G.unallW, G.eqBtnH,
                                 genUnlocked ? Color4(0.32f, 0.16f, 0.14f, 0.95f) : Color4(0.16f, 0.14f, 0.16f, 0.85f),
                                 true, genUnlocked ? Color4(0.96f, 0.48f, 0.38f) : Color4(0.48f, 0.28f, 0.28f));
            UIRenderer::drawStringCentered(genUnlocked ? "UNEQUIP ALL" : "LOCKED", G.unallX + G.unallW * 0.5f, G.eqTopY + 6.0f, 7.4f,
                                           genUnlocked ? Color4(1.0f, 0.84f, 0.78f) : Color4(0.75f, 0.52f, 0.50f));
            UIRenderer::drawRect(G.autoX, G.eqTopY, G.autoW, G.eqBtnH,
                                 genUnlocked ? Color4(0.16f, 0.42f, 0.26f, 0.95f) : Color4(0.16f, 0.14f, 0.16f, 0.85f),
                                 true, genUnlocked ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.48f, 0.28f, 0.28f));
            UIRenderer::drawStringCentered(genUnlocked ? "AUTO BEST" : "VIEW ONLY", G.autoX + G.autoW * 0.5f, G.eqTopY + 6.0f, 7.8f,
                                           genUnlocked ? Color4(0.86f, 1.0f, 0.88f) : Color4(0.75f, 0.52f, 0.50f));

            const GearItem* insp = (equipInspectedGearUid != 0) ? upgrades.findGearByUid(equipInspectedGearUid) : nullptr;
            if (!insp) {
                for (int s = 0; s < 6 && !insp; s++) {
                    if (uIdx >= 0 && uIdx < UpgradeManager::UNIT_SLOT_CAP && upgrades.equippedGearIds[uIdx][s] != 0) {
                        insp = upgrades.findGearByUid(upgrades.equippedGearIds[uIdx][s]);
                    }
                }
            }
            if (insp) {
                Color4 irc = GetGearRarityColor(insp->rarity, animClock, 0.25f);
                drawRarityBorderRect(G.inspX, G.inspY, G.inspW, G.inspH, insp->rarity, 0.25f, true);
                float modW = std::clamp(G.inspH - 20.0f, 84.0f, 114.0f), modH = G.inspH - 16.0f;
                UIRenderer::drawRect(G.inspX + 8.0f, G.inspY + 8.0f, modW, modH, Color4(0.03f, 0.04f, 0.08f, 0.98f), true, irc);
                renderGear3DViewport(G.inspX + 9.0f, G.inspY + 9.0f, modW - 2.0f, modH - 2.0f, insp->slot, insp->setId, irc, screenW, screenH, false, 18.0f, insp->weaponKind);
                float dx = G.inspX + modW + 16.0f, dw = G.inspW - modW - 22.0f;
                beginScissor(dx, G.inspY + 4.0f, dw, G.inspH - 36.0f, screenH);
                UIRenderer::drawString(GetGearItemDisplayName(*insp), dx, G.inspY + 8.0f, 8.6f, irc);
                UIRenderer::drawString("MAIN: " + FormatGearStatLine(insp->mainType, GetGearEnhanceMainVal(*insp)), dx, G.inspY + 25.0f, 8.4f, Color4(1.0f, 0.90f, 0.34f));
                float subColW = dw * 0.5f;
                for (int k = 0; k < 5; k++) {
                    UIRenderer::drawString("+ " + FormatGearStatLine(insp->subTypes[k], GetGearEnhanceSubVal(*insp, k)),
                                           dx + (float)(k % 2) * subColW, G.inspY + 45.0f + (float)(k / 2) * 17.0f, 7.6f, Color4(0.84f, 0.93f, 1.0f));
                }
                endScissor();
                int owner = upgrades.getGearEquipOwnerUnitIdx(insp->uid);
                bool compat = upgrades.canUnitEquipGear(selGen, *insp);
                UIRenderer::drawRect(G.inspActBtnX, G.inspActBtnY, G.inspActBtnW, G.inspActBtnH,
                                     !genUnlocked ? Color4(0.18f, 0.14f, 0.16f, 0.88f)
                                                  : ((owner == uIdx) ? Color4(0.38f, 0.20f, 0.16f, 0.96f) : (compat ? Color4(0.16f, 0.42f, 0.24f, 0.96f) : Color4(0.32f, 0.16f, 0.14f, 0.92f))),
                                     true, !genUnlocked ? Color4(0.50f, 0.30f, 0.32f) : ((owner == uIdx) ? Color4(1.0f, 0.55f, 0.45f) : (compat ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.95f, 0.42f, 0.35f))));
                UIRenderer::drawStringCentered(!genUnlocked ? "LOCKED" : ((owner == uIdx) ? "UNEQUIP" : (compat ? "EQUIP GEAR" : "WRONG WEAP")),
                                               G.inspActBtnX + G.inspActBtnW * 0.5f, G.inspActBtnY + 6.0f, 7.4f, genUnlocked ? Color4(1, 1, 1) : Color4(0.75f, 0.52f, 0.54f));
                UIRenderer::drawRect(G.inspSalvX, G.inspSalvY, G.inspSalvW, G.inspSalvH, genUnlocked ? Color4(0.36f, 0.16f, 0.10f, 0.96f) : Color4(0.18f, 0.14f, 0.16f, 0.88f), true, genUnlocked ? Color4(1.0f, 0.62f, 0.24f) : Color4(0.50f, 0.30f, 0.32f));
                UIRenderer::drawStringCentered(genUnlocked ? ("SALV +" + std::to_string(GetGearSalvageCoins(*insp))) : "VIEW ONLY", G.inspSalvX + G.inspSalvW * 0.5f, G.inspSalvY + 6.0f, 7.4f, genUnlocked ? Color4(1.0f, 0.88f, 0.34f) : Color4(0.75f, 0.52f, 0.54f));
            } else {
                UIRenderer::drawRect(G.inspX, G.inspY, G.inspW, G.inspH, Color4(0.06f, 0.08f, 0.13f, 0.94f), true, Color4(0.28f, 0.36f, 0.48f));
                UIRenderer::drawStringCentered("CLICK AN ORBITAL SLOT OR BAG PIECE TO INSPECT", G.inspX + G.inspW * 0.5f, G.inspY + G.inspH * 0.46f, 8.4f, Color4(0.72f, 0.82f, 0.94f));
            }

            const auto& bag = getSortedBagIndices(upgrades, equipSlotFilter);
            UIRenderer::drawString("SPARE GEAR BAG (" + std::to_string(bag.size()) + ")", G.innerX, G.bagHdrY + 2.0f, 8.2f, Color4(0.96f, 0.78f, 0.28f));
            UIRenderer::drawRect(G.page1BtnX, G.page1BtnY, G.page1BtnW, G.page1BtnH, Color4(0.16f, 0.26f, 0.40f, 0.95f), true, Color4(0.45f, 0.85f, 1.0f));
            UIRenderer::drawStringCentered("PAGE 1", G.page1BtnX + G.page1BtnW * 0.5f, G.page1BtnY + 4.0f, 7.2f, Color4(1, 1, 1));
            static const char* kChipLbl[7] = { "ALL", "HELM", "CHEST", "GLOVE", "WEAP", "PANTS", "BOOTS" };
            for (int f = 0; f < 7; f++) {
                float fx = G.innerX + (float)f * (G.chipW + 4.0f);
                bool active = (equipSlotFilter == f - 1);
                UIRenderer::drawRect(fx, G.chipY, G.chipW, 22.0f, active ? Color4(0.22f, 0.44f, 0.64f, 0.96f) : Color4(0.12f, 0.15f, 0.21f, 0.92f),
                                     true, active ? Color4(0.45f, 0.92f, 1.0f) : Color4(0.32f, 0.38f, 0.48f));
                UIRenderer::drawStringCentered(kChipLbl[f], fx + G.chipW * 0.5f, G.chipY + 5.0f, 7.2f, active ? Color4(1.0f, 0.96f, 0.68f) : Color4(0.82f, 0.88f, 0.94f));
            }
            float bagAvailH = std::max(96.0f, G.panelY + G.panelH - G.bagTopY - 10.0f);
            SquareGridMetrics sqM = computeSquareGearGrid(G.innerX - 8.0f, G.bagTopY, G.innerW + 16.0f, bagAvailH, 3, 88.0f, 134.0f, (int)bag.size());
            equipBagScroll = std::clamp(equipBagScroll, 0, std::max(0, sqM.totalRows - sqM.visRows));
            for (int r = 0; r < sqM.visRows; r++) {
                int rowIdx = r + equipBagScroll;
                if (rowIdx >= sqM.totalRows) break;
                for (int c = 0; c < sqM.cols; c++) {
                    int bIdx = rowIdx * sqM.cols + c;
                    if (bIdx >= (int)bag.size()) break;
                    const GearItem& g = upgrades.gearInventory[bag[bIdx]];
                    float bx = sqM.startX + (float)c * (sqM.sq + sqM.gap), by = sqM.startY + (float)r * (sqM.sq + sqM.gap);
                    Color4 rc = GetGearRarityColor(g.rarity, animClock, (float)bIdx * 0.35f);
                    Color4 scCol = getGearSetAccentColor(g.setId, animClock);
                    drawRarityBorderRect(bx, by, sqM.sq, sqM.sq, g.rarity, (float)bIdx * 0.35f, g.uid == equipInspectedGearUid);
                    UIRenderer::drawString(getGearSetShortTag(g.setId), bx + 5.0f, by + 4.0f, 6.4f, scCol);
                    UIRenderer::drawString(std::string(GetGearSlotShortTag(g.slot)) + (g.enhanceLevel > 0 ? ("+" + std::to_string((int)g.enhanceLevel)) : ""), bx + 42.0f, by + 4.0f, 6.4f, rc);
                    float modSz = std::max(24.0f, sqM.sq - 56.0f), modX = bx + (sqM.sq - modSz) * 0.5f, modY = by + 17.0f;
                    renderGear3DViewport(modX, modY, modSz, modSz, g.slot, g.setId, rc, screenW, screenH, false, 16.5f, g.weaponKind);
                    UIRenderer::drawStringCentered(FormatGearStatLine(g.mainType, GetGearEnhanceMainVal(g)), bx + sqM.sq * 0.5f, modY + modSz + 2.0f, 6.6f, Color4(1.0f, 0.90f, 0.34f));
                    bool compat = upgrades.canUnitEquipGear(selGen, g);
                    float btnH = 19.0f, btnY = by + sqM.sq - btnH - 4.0f, halfW = (sqM.sq - 12.0f) * 0.5f;
                    UIRenderer::drawRect(bx + 4.0f, btnY, halfW, btnH, compat ? Color4(0.18f, 0.34f, 0.54f, 0.96f) : Color4(0.28f, 0.14f, 0.14f, 0.88f), true, compat ? Color4(0.42f, 0.88f, 1.0f) : Color4(0.85f, 0.35f, 0.30f));
                    UIRenderer::drawStringCentered(compat ? "EQ" : "LCK", bx + 4.0f + halfW * 0.5f, btnY + 4.0f, 6.6f, Color4(1, 1, 1));
                    UIRenderer::drawRect(bx + sqM.sq - halfW - 4.0f, btnY, halfW, btnH, Color4(0.36f, 0.16f, 0.10f, 0.96f), true, Color4(1.0f, 0.62f, 0.24f));
                    UIRenderer::drawStringCentered("+" + std::to_string(GetGearSalvageCoins(g)), bx + sqM.sq - 4.0f - halfW * 0.5f, btnY + 4.0f, 6.2f, Color4(1.0f, 0.88f, 0.32f));
                }
            }
        } else if (gearViewSubTab == 1) {
            // ---- SUB-VIEW 1: CONNECTED 3-SKILL TRACE TREE & RESONANCE NODES (LV 1..10 + TALENT BOOST) ----
            int slotLvs[3] = { skLv0, skLv1, skLv2 };
            int effLvs[3]  = { effSk0, effSk1, effSk2 };
            int talPlus[3] = { (talLvBonus >= 3 ? 2 : 0), (talLvBonus >= 3 ? 2 : 0), (talLvBonus >= 5 ? 2 : 0) };
            UnitSkillScaleProfile next0 = GetKuroHoyoSkillProfile(selGen, std::min(12, effSk0 + 1), effSk1, effSk2);
            UnitSkillScaleProfile next1 = GetKuroHoyoSkillProfile(selGen, effSk0, std::min(12, effSk1 + 1), effSk2);
            UnitSkillScaleProfile next2 = GetKuroHoyoSkillProfile(selGen, effSk0, effSk1, std::min(12, effSk2 + 1));
            float curMults[3] = { skProf.basicMult, skProf.resonanceMult, skProf.liberationMult };
            float nxtMults[3] = { next0.basicMult, next1.resonanceMult, next2.liberationMult };
            GachaFandomKitDesc skKit = GetUnitGachaFandomKit(selGen, skProf);
            float baseKitPcts[3] = { skKit.basicAtkPct / std::max(0.1f, skProf.basicMult),
                                     skKit.skillAtkPct / std::max(0.1f, skProf.resonanceMult * (1.0f + skProf.skillDmgBonus)),
                                     skKit.burstAtkPct / std::max(0.1f, skProf.liberationMult * (1.0f + skProf.burstDmgBonus)) };
            Color4 cardCols[3] = { Color4(0.45f, 0.88f, 1.0f), elemInfo.color, Color4(1.0f, 0.62f, 0.28f) };

            // Vertical Trace Tree Conduit Spine linking Skill 1 -> Skill 2 -> Skill 3
            UIRenderer::drawRect(G.skCardX + 19.0f, G.skCardY[0] + G.skCardH * 0.5f, 3.0f,
                                 (G.skCardY[2] - G.skCardY[0]), Color4(0.96f, 0.78f, 0.28f, 0.62f), false);

            for (int k = 0; k < 3; k++) {
                float cy = G.skCardY[k];
                int kLv = slotLvs[k];
                bool kMax = (kLv >= 10);
                int kCost = 0, reqMatId = 0, reqMatQty = 0;
                upgrades.getUnitSkillUpgradeReq(selGen, k, kCost, reqMatId, reqMatQty);
                uint64_t ownMat = (reqMatId >= 0 && reqMatId < CRAFT_MAT_COUNT) ? upgrades.materialBag[reqMatId] : 0ULL;
                bool coinOk = (upgrades.treasury >= kCost), matOk = (ownMat >= (uint64_t)reqMatQty), kCan = (!kMax && coinOk && matOk);

                UIRenderer::drawRect(G.skCardX, cy, G.skCardW, G.skCardH, Color4(0.04f, 0.07f, 0.12f, 0.94f), true,
                                     kMax ? Color4(1.0f, 0.85f, 0.25f) : cardCols[k]);
                drawDiamondPip(G.skCardX + 20.5f, cy + G.skCardH * 0.5f, 11.0f, Color4(0.08f, 0.12f, 0.20f), cardCols[k]);
                UIRenderer::drawStringCentered(std::to_string(k + 1), G.skCardX + 20.5f, cy + G.skCardH * 0.5f - 6.0f, 8.0f, Color4(1.0f, 0.94f, 0.45f));

                beginScissor(G.skCardX + 36.0f, cy + 4.0f, G.skillBtnX[k] - G.skCardX - 42.0f, G.skCardH - 8.0f, screenH);
                std::string lvTag = "LV." + std::to_string(effLvs[k]) + "/10" + (talPlus[k] > 0 ? " (+2)" : "");
                const char* kitTitle = (k == 0) ? skKit.basicTag : ((k == 1) ? skKit.skillTag : skKit.burstTag);
                UIRenderer::drawString(std::string(kitTitle) + " [" + lvTag + "]", G.skCardX + 40.0f, cy + 8.0f, 7.3f, cardCols[k]);
                char mLine[128];
                int curEffPct = (int)std::lround(baseKitPcts[k] * curMults[k]);
                int nxtEffPct = (int)std::lround(baseKitPcts[k] * nxtMults[k]);
                std::snprintf(mLine, 128, "Scale: x%.2f->x%.2f (Potency %d%%->%d%%)%s",
                              curMults[k], nxtMults[k], curEffPct, nxtEffPct, kMax ? " [MAX]" : "");
                UIRenderer::drawString(mLine, G.skCardX + 40.0f, cy + 26.0f, 7.0f, Color4(0.92f, 0.96f, 1.0f));
                if (!kMax) {
                    UIRenderer::drawString("Cost: " + formatCurrency(kCost) + "C  +  " + std::to_string(ownMat) + "/" + std::to_string(reqMatQty) + " " + std::string(GetCraftMatName(reqMatId)),
                                           G.skCardX + 40.0f, cy + 42.0f, 6.8f, kCan ? Color4(0.45f, 1.0f, 0.68f) : Color4(1.0f, 0.72f, 0.42f));
                }
                float pipAreaW = std::min(210.0f, G.skillBtnX[k] - G.skCardX - 50.0f);
                float pW = std::max(6.0f, (pipAreaW - 27.0f) / 10.0f);
                for (int p = 0; p < 10; p++) {
                    bool on = (p < kLv);
                    UIRenderer::drawRect(G.skCardX + 40.0f + (float)p * (pW + 3.0f), cy + G.skCardH - 12.0f, pW, 6.0f,
                                         on ? (p == 9 ? Color4(1.0f, 0.85f, 0.25f) : cardCols[k]) : Color4(0.14f, 0.17f, 0.24f), true, Color4(0.4f, 0.5f, 0.6f, 0.5f));
                }
                endScissor();

                UIRenderer::drawRect(G.skillBtnX[k], G.skillBtnY[k], G.skillBtnW[k], G.skillBtnH[k],
                                     (!genUnlocked) ? Color4(0.18f, 0.14f, 0.16f, 0.85f)
                                                    : (kMax ? Color4(0.26f, 0.22f, 0.08f, 0.96f) : (kCan ? Color4(0.14f, 0.48f, 0.24f, 0.98f) : Color4(0.36f, 0.16f, 0.14f, 0.96f))),
                                     true, (!genUnlocked) ? Color4(0.48f, 0.28f, 0.28f)
                                                          : (kMax ? Color4(1.0f, 0.85f, 0.25f) : (kCan ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.95f, 0.45f, 0.38f))));
                if (!genUnlocked) {
                    UIRenderer::drawStringCentered("LOCKED", G.skillBtnX[k] + G.skillBtnW[k] * 0.5f, G.skillBtnY[k] + 12.0f, 8.0f, Color4(0.80f, 0.52f, 0.50f));
                } else if (kMax) {
                    UIRenderer::drawStringCentered("MAXED", G.skillBtnX[k] + G.skillBtnW[k] * 0.5f, G.skillBtnY[k] + 12.0f, 8.0f, Color4(1, 1, 1));
                } else {
                    UIRenderer::drawStringCentered(formatCurrency(kCost) + "C", G.skillBtnX[k] + G.skillBtnW[k] * 0.5f, G.skillBtnY[k] + 5.0f, 7.6f, coinOk ? Color4(1.0f, 0.92f, 0.45f) : Color4(1.0f, 0.48f, 0.44f));
                    UIRenderer::drawStringCentered(std::to_string(reqMatQty) + "x " + std::string(GetCraftMatShort(reqMatId)), G.skillBtnX[k] + G.skillBtnW[k] * 0.5f, G.skillBtnY[k] + 20.0f, 6.8f, matOk ? Color4(1, 1, 1) : Color4(1.0f, 0.58f, 0.50f));
                }
            }

            UIRenderer::drawRect(G.innerX, G.traceY, G.innerW, G.traceH, Color4(0.04f, 0.07f, 0.12f, 0.94f), true, Color4(0.45f, 0.72f, 0.96f));
            bool hasToast = (!skillStatusToast.empty() && (animClock - skillStatusAt) < 3.5f);
            if (hasToast) {
                UIRenderer::drawString(skillStatusToast, G.innerX + 12.0f, G.traceY + 22.0f, 8.2f, skillStatusOk ? Color4(0.42f, 1.0f, 0.60f) : Color4(1.0f, 0.42f, 0.38f));
            } else {
                const char* trLbl[4] = { "T1(6)", "T2(14)", "T3(22)", "CROWN(30)" };
                bool trOn[4] = { skProf.hasTrace1, skProf.hasTrace2, skProf.hasTrace3, skProf.isCrowned };
                UIRenderer::drawRect(G.innerX + 40.0f, G.traceY + 19.0f, 220.0f, 2.0f, Color4(0.96f, 0.78f, 0.28f, 0.55f), false);
                for (int tp = 0; tp < 4; tp++) {
                    float px = G.innerX + 10.0f + (float)tp * 70.0f;
                    UIRenderer::drawRect(px, G.traceY + 10.0f, 62.0f, 20.0f, trOn[tp] ? Color4(0.14f, 0.38f, 0.24f, 0.96f) : Color4(0.10f, 0.13f, 0.20f, 0.94f),
                                         true, trOn[tp] ? Color4(0.48f, 1.0f, 0.64f) : Color4(0.32f, 0.38f, 0.48f));
                    UIRenderer::drawStringCentered(trLbl[tp], px + 31.0f, G.traceY + 14.0f, 6.4f, trOn[tp] ? Color4(1.0f, 0.95f, 0.52f) : Color4(0.62f, 0.68f, 0.78f));
                }
                char trFoot[128];
                std::snprintf(trFoot, 128, "TRACES: +%.0f%% Crit  |  +%.0f%% CDMG  |  +%.0f%% Pierce  |  -%.0f%% CD",
                              skProf.traceCritRate * 100.0f, skProf.traceCritDmg * 100.0f, skProf.tracePierce * 100.0f, skProf.cooldownHaste * 100.0f);
                UIRenderer::drawString(trFoot, G.innerX + 10.0f, G.traceY + 38.0f, 7.2f, Color4(0.55f, 0.94f, 0.72f));
            }
        } else {
            // ---- SUB-VIEW 5: UPGRADED TALENTS CONSTELLATION WEB (T1..T6) ----
            int tLv = upgrades.getHeroTalentLevel(selGen);
            int seals = upgrades.getHeroTalentSeals(selGen);
            bool canAct = upgrades.canActivateHeroTalent(selGen);
            int selIdx = std::clamp(selectedTalentNodeIdx, 0, 5);
            UpgradeManager::HeroTalentDesc selDesc = UpgradeManager::GetHeroTalentDesc(selGen, selIdx + 1);

            // Top Header Strip with Talent Rank Pill & Glowing Seals Counter
            UIRenderer::drawString("RESONANCE CONSTELLATION  [T" + std::to_string(tLv) + "/6]",
                                   G.innerX, G.bodyY + 4.0f, 8.6f, Color4(1.0f, 0.90f, 0.36f));
            UIRenderer::drawRect(G.innerX + G.innerW - 144.0f, G.bodyY + 1.0f, 144.0f, 20.0f,
                                 seals > 0 ? Color4(0.10f, 0.28f, 0.22f, 0.94f) : Color4(0.08f, 0.11f, 0.18f, 0.92f),
                                 true, seals > 0 ? Color4(0.45f, 1.0f, 0.68f) : Color4(0.32f, 0.42f, 0.58f));
            UIRenderer::drawStringCentered("SEALS OWNED: " + std::to_string(seals),
                                           G.innerX + G.innerW - 72.0f, G.bodyY + 5.0f, 7.4f,
                                           seals > 0 ? Color4(0.55f, 1.0f, 0.72f) : Color4(0.75f, 0.84f, 0.94f));

            // Constellation Starfield Canvas Backdrop
            UIRenderer::drawRect(G.talMapX, G.talMapY, G.talMapW, G.talMapH, Color4(0.02f, 0.04f, 0.09f, 0.96f), true,
                                 Color4(elemInfo.color.r, elemInfo.color.g, elemInfo.color.b, 0.75f));
            beginScissor(G.talMapX + 2.0f, G.talMapY + 2.0f, G.talMapW - 4.0f, G.talMapH - 4.0f, screenH);
            float mapCX = G.talMapX + G.talMapW * 0.5f;
            float mapCY = G.talMapY + G.talMapH * 0.5f;
            drawOrbitRing2D(mapCX, mapCY, std::min(G.talMapW, G.talMapH) * 0.36f, 40,
                            Color4(elemInfo.color.r, elemInfo.color.g, elemInfo.color.b, 0.16f), 1.2f, animClock * 10.0f);
            drawOrbitRing2D(mapCX, mapCY, std::min(G.talMapW, G.talMapH) * 0.48f, 44,
                            Color4(1.0f, 0.86f, 0.36f, 0.10f), 1.0f, -animClock * 6.0f);
            // Deterministic twinkling constellation background stars
            for (int st = 0; st < 28; st++) {
                float sx = G.talMapX + 10.0f + (float)(((st * 97 + 31) % 100)) * 0.01f * (G.talMapW - 20.0f);
                float sy = G.talMapY + 10.0f + (float)(((st * 53 + 19) % 100)) * 0.01f * (G.talMapH - 20.0f);
                float pulse = 0.25f + 0.35f * (0.5f + 0.5f * std::sin(animClock * 2.5f + (float)st * 0.9f));
                float sz = (st % 4 == 0) ? 2.4f : 1.5f;
                UIRenderer::drawRect(sx, sy, sz, sz, Color4(0.85f, 0.94f, 1.0f, pulse), false);
            }

            // Segmented Star Constellation Beam Conduits (T1 -> T2 -> T3 -> T4 -> T5 -> T6)
            glDisable(GL_TEXTURE_2D);
            for (int ti = 0; ti < 5; ti++) {
                float x1 = G.talNodeX[ti] + G.talNodeW * 0.5f, y1 = G.talNodeY[ti] + G.talNodeH * 0.5f;
                float x2 = G.talNodeX[ti + 1] + G.talNodeW * 0.5f, y2 = G.talNodeY[ti + 1] + G.talNodeH * 0.5f;
                bool linkActive = (ti + 1 < tLv);
                bool linkReady  = (ti < tLv && ti + 1 == tLv && canAct);
                Color4 lc = linkActive ? elemInfo.color
                                       : (linkReady ? Color4(0.45f, 0.96f, 1.0f, 0.72f) : Color4(0.24f, 0.32f, 0.44f, 0.48f));
                glLineWidth(linkActive ? 3.2f : 1.8f);
                glColor4f(lc.r, lc.g, lc.b, linkActive ? 0.88f : 0.48f);
                glBegin(GL_LINES);
                glVertex2f(x1, y1);
                glVertex2f(x2, y2);
                glEnd();
                if (linkActive) {
                    float flow = std::fmod(animClock * 0.75f + (float)ti * 0.18f, 1.0f);
                    float fx = x1 + (x2 - x1) * flow;
                    float fy = y1 + (y2 - y1) * flow;
                    drawDiamondPip(fx, fy, 3.2f, Color4(1.0f, 0.96f, 0.65f), elemInfo.color);
                }
            }
            glLineWidth(1.0f);

            // Compact non-truncated role tags for T1..T6 constellation nodes
            const char* kTagYume[6] = { "+HP & HEAL", "-10% CD/SPD", "S1 & S2 +2", "DMG BUFF+", "ULTIMATE +2", "ETERNAL BOND" };
            const char* kTagStd[6]  = { "+HP & ATK",  "-10% CD/SPD", "S1 & S2 +2", "HEAL & SKL+", "ULTIMATE +2", "APEX T6 CROWN" };
            const char* const* nodeTags = (selGen == UnitType::HeroYume) ? kTagYume : kTagStd;

            for (int ti = 0; ti < 6; ti++) {
                float nx = G.talNodeX[ti], ny = G.talNodeY[ti];
                bool active = (ti < tLv);
                bool nextReady = (ti == tLv && canAct);
                bool isSelNode = (ti == selIdx);
                Color4 nBg = active ? Color4(elemInfo.color.r * 0.22f + 0.05f, elemInfo.color.g * 0.22f + 0.06f, elemInfo.color.b * 0.22f + 0.09f, 0.96f)
                                    : (nextReady ? Color4(0.14f, 0.28f, 0.44f, 0.96f) : Color4(0.05f, 0.08f, 0.14f, 0.94f));
                Color4 nBd = isSelNode ? Color4(1.0f, 0.92f, 0.34f)
                                       : (active ? elemInfo.color
                                                 : (nextReady ? Color4(0.45f, 0.96f, 1.0f) : Color4(0.28f, 0.36f, 0.48f)));
                UIRenderer::drawRect(nx, ny, G.talNodeW, G.talNodeH, nBg, true, nBd);
                if (isSelNode) drawSelectionBrackets(nx - 1.5f, ny - 1.5f, G.talNodeW + 3.0f, G.talNodeH + 3.0f, Color4(1.0f, 0.92f, 0.34f), 6.0f);

                // Glowing Star Medallion on Left of Node Card
                float starX = nx + 15.0f, starY = ny + G.talNodeH * 0.5f;
                drawDiamondPip(starX, starY, active ? 9.5f : 7.5f,
                               active ? elemInfo.color : (nextReady ? Color4(0.32f, 0.78f, 1.0f) : Color4(0.14f, 0.18f, 0.26f)),
                               active ? Color4(1.0f, 0.96f, 0.72f) : nBd);
                UIRenderer::drawStringCentered("T" + std::to_string(ti + 1), starX, starY - 5.0f, 6.8f,
                                               active ? Color4(0.04f, 0.06f, 0.10f) : Color4(0.92f, 0.96f, 1.0f));

                const char* stLbl = active ? "ON" : (nextReady ? "READY" : "LOCK");
                Color4 stCol = active ? Color4(0.45f, 1.0f, 0.65f) : (nextReady ? Color4(0.45f, 0.96f, 1.0f) : Color4(0.56f, 0.64f, 0.74f));
                UIRenderer::drawString(stLbl, nx + 30.0f, ny + 7.0f, 6.8f, stCol);
                UIRenderer::drawString(nodeTags[ti], nx + 30.0f, ny + 25.0f, 6.2f,
                                       active ? Color4(1.0f, 0.95f, 0.62f) : Color4(0.84f, 0.90f, 0.98f));
            }
            endScissor();

            // Rich Selected Star Detail & Wrapped Mechanics Card
            UIRenderer::drawRect(G.innerX, G.talDetailY, G.innerW, G.talDetailH,
                                 Color4(0.04f, 0.06f, 0.11f, 0.95f), true, Color4(0.42f, 0.76f, 0.98f));
            beginScissor(G.innerX + 8.0f, G.talDetailY + 6.0f, G.innerW - 16.0f, G.talDetailH - 12.0f, screenH);
            bool selActive = (selIdx < tLv);
            bool selNext = (selIdx == tLv);
            UIRenderer::drawString(selDesc.name ? selDesc.name : "", G.innerX + 10.0f, G.talDetailY + 8.0f, 8.8f,
                                   selActive ? elemInfo.color : Color4(1.0f, 0.92f, 0.36f));
            std::string badgeTxt = selActive ? "[ACTIVE]" : (selNext && canAct ? "[READY]" : (selNext ? "[NEXT]" : "[LOCKED]"));
            Color4 badgeCol = selActive ? Color4(0.45f, 1.0f, 0.65f) : ((selNext && canAct) ? Color4(0.42f, 0.94f, 1.0f) : Color4(0.85f, 0.68f, 0.45f));
            UIRenderer::drawString(badgeTxt, G.innerX + G.innerW - 74.0f, G.talDetailY + 9.0f, 7.2f, badgeCol);

            auto wrapped = UIRenderer::wrapTextLines(selDesc.summary ? selDesc.summary : "", G.innerW - 24.0f, 7.6f);
            float lineY = G.talDetailY + 30.0f;
            for (size_t wi = 0; wi < wrapped.size() && wi < 3; wi++) {
                UIRenderer::drawString(wrapped[wi], G.innerX + 10.0f, lineY, 7.6f, Color4(0.90f, 0.96f, 1.0f));
                lineY += 16.0f;
            }
            // Active Cumulative Summary Bar
            std::string cumLine = "ACTIVE STACK T" + std::to_string(tLv) + "/6: ";
            if (tLv == 0) {
                cumLine += "Pull duplicate Generals in RECRUIT for +1 Seal each.";
            } else {
                int hpB = (tLv >= 1 ? (selGen == UnitType::HeroYume ? 18 : 12) : 0) + (tLv >= 6 ? 25 : 0);
                int cdB = (tLv >= 2 ? 10 : 0);
                int skB = (tLv >= 3 ? 2 : 0);
                int ulB = (tLv >= 5 ? 2 : 0);
                cumLine += "+" + std::to_string(hpB) + "% HP | -" + std::to_string(cdB) + "% CD | S1/S2+" + std::to_string(skB) + " | S3+" + std::to_string(ulB);
                if (tLv >= 6) cumLine += " | +15% CRIT";
            }
            UIRenderer::drawString(cumLine, G.innerX + 10.0f, G.talDetailY + G.talDetailH - 36.0f, 6.8f,
                                   tLv > 0 ? Color4(0.55f, 0.96f, 0.72f) : Color4(0.70f, 0.80f, 0.92f));
            if (!skillStatusToast.empty() && (animClock - skillStatusAt) < 4.0f) {
                UIRenderer::drawString(skillStatusToast, G.innerX + 10.0f, G.talDetailY + G.talDetailH - 18.0f, 7.4f,
                                       skillStatusOk ? Color4(0.45f, 1.0f, 0.65f) : Color4(1.0f, 0.45f, 0.40f));
            }
            endScissor();

            // Activate Talent & Open Recruit Banner Buttons
            bool maxTal = (tLv >= 6);
            UIRenderer::drawRect(G.talActBtnX, G.talActBtnY, G.talActBtnW, G.talActBtnH,
                                 (!genUnlocked) ? Color4(0.18f, 0.14f, 0.16f, 0.85f)
                                                : (maxTal ? Color4(0.24f, 0.20f, 0.08f, 0.96f)
                                                          : (canAct ? Color4(0.14f, 0.48f, 0.24f, 0.98f) : Color4(0.26f, 0.16f, 0.16f, 0.94f))),
                                 true, (!genUnlocked) ? Color4(0.48f, 0.28f, 0.28f)
                                                      : (maxTal ? Color4(1.0f, 0.85f, 0.25f) : (canAct ? Color4(0.46f, 1.0f, 0.62f) : Color4(0.68f, 0.42f, 0.40f))));
            std::string actLbl = (!genUnlocked) ? "LOCKED (VIEW ONLY)"
                                                : (maxTal ? "T6 MAX AWAKENED"
                                                          : ("AWAKEN T" + std::to_string(tLv + 1) + " (1 SEAL)"));
            UIRenderer::drawStringCentered(actLbl, G.talActBtnX + G.talActBtnW * 0.5f, G.talActBtnY + 10.0f, 8.2f,
                                           genUnlocked ? Color4(1, 1, 1) : Color4(0.80f, 0.52f, 0.50f));

            UIRenderer::drawRect(G.talRecruitBtnX, G.talRecruitBtnY, G.talRecruitBtnW, G.talRecruitBtnH,
                                 Color4(0.16f, 0.28f, 0.48f, 0.96f), true, Color4(0.45f, 0.88f, 1.0f));
            UIRenderer::drawStringCentered("RECRUIT BANNER ->", G.talRecruitBtnX + G.talRecruitBtnW * 0.5f, G.talRecruitBtnY + 10.0f, 7.8f, Color4(0.92f, 0.98f, 1.0f));
        }

        // 6. Full Combat Dossier Modal (when [DETAILS] is clicked)
        if (showFullStatsModal) {
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.01f, 0.02f, 0.04f, 0.84f), false);
            float mw = std::min(780.0f, (float)screenW - 48.0f), mh = std::min(500.0f, (float)screenH - 48.0f);
            float mx0 = ((float)screenW - mw) * 0.5f, my0 = ((float)screenH - mh) * 0.5f;
            UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.06f, 0.09f, 0.15f, 0.98f), true, Color4(0.42f, 0.92f, 1.0f));
            GachaFandomKitDesc fKit = GetUnitGachaFandomKit(selGen, skProf);
            UIRenderer::drawStringCentered(selName + " - COMBAT DOSSIER  [CP: " + formatCurrency(cpVal) + "]", mx0 + mw * 0.5f, my0 + 16.0f, 11.4f, Color4(1.0f, 0.92f, 0.36f));
            UIRenderer::drawStringCentered(std::string(fKit.pathArchetype) + "  |  RANK: " + skProf.coreRank + " (" + std::to_string(skProf.totalLevel) + "/30)", mx0 + mw * 0.5f, my0 + 38.0f, 8.8f, roleInfo.color);
            char dRows[8][128];
            std::snprintf(dRows[0], 128, "MAX HP: %s (+%.0f/3s)   |   ATTACK: %s   |   DEFENSE: %s", formatStatNum(finalHp).c_str(), totalRegen3s, formatStatNum(finalDmg).c_str(), formatStatNum(finalArm).c_str());
            std::snprintf(dRows[1], 128, "CRIT RATE: %.1f%%   |   CRIT DMG: %.0f%%   |   DMG REDUCE: %.1f%%", critRatePct, critDmgPct, dmgRedPct);
            std::snprintf(dRows[2], 128, "SKILL DMG+: +%.1f%%   |   BURST DMG+: +%.1f%%   |   COOLDOWN HASTE: -%.0f%%", skProf.skillDmgBonus * 100.0f, skProf.burstDmgBonus * 100.0f, skProf.cooldownHaste * 100.0f);
            std::snprintf(dRows[3], 128, "OUTGOING HEAL+: +%.1f%%   |   ATK SPD+: +%.0f%%   |   MOVE SPD+: +%.0f%%", skProf.healPowerBonus * 100.0f, (tot.atkSpdPct + skProf.traceAtkSpd) * 100.0f, tot.moveSpdPct * 100.0f);
            std::snprintf(dRows[4], 128, "[1] %s (%.0f%% ATK)", fKit.basicTag, fKit.basicAtkPct);
            std::snprintf(dRows[5], 128, "[2] %s (%.0f%% ATK)", fKit.skillTag, fKit.skillAtkPct);
            std::snprintf(dRows[6], 128, "[3] %s (%.0f%% ATK)", fKit.burstTag, fKit.burstAtkPct);
            std::snprintf(dRows[7], 128, "[PASSIVE] %s", fKit.talentTag);
            for (int r = 0; r < 8; r++) {
                UIRenderer::drawString(dRows[r], mx0 + 28.0f, my0 + 76.0f + (float)r * 42.0f, 8.6f, r < 4 ? Color4(0.86f, 0.96f, 1.0f) : Color4(1.0f, 0.90f, 0.45f));
            }
            UIRenderer::drawRect(mx0 + mw * 0.5f - 90.0f, my0 + mh - 42.0f, 180.0f, 28.0f, Color4(0.28f, 0.16f, 0.16f, 0.96f), true, Color4(1.0f, 0.52f, 0.45f));
            UIRenderer::drawStringCentered("CLOSE [CLICK]", mx0 + mw * 0.5f, my0 + mh - 35.0f, 8.8f, Color4(1, 1, 1));
        }
    }

    MenuAction handleRecruitClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SoundSynthesizer* audio) {
        if (recruitResultModalOpen) {
            if (recruitAnimTimer < 1.95f) {
                recruitAnimTimer = 2.0f;
                for (float& f : recruitCardRevealAnim) f = 1.0f;
                if (audio) audio->playGold();
                return MenuAction::None;
            }
            recruitResultModalOpen = false;
            if (audio) audio->playChip();
            return MenuAction::None;
        }
        const auto& gens = getBuildGenerals();
        RecruitLayout R = computeRecruitLayout(screenW, screenH);

        // 1. Top < BACK Button
        if (mx >= R.backX && mx <= R.backX + R.backW && my >= R.backY && my <= R.backY + R.backH) {
            if (audio) audio->playChip();
            return MenuAction::BackToMainMenu;
        }

        // 2. 3 Banner Tabs: Character Banner vs Weapon Banner vs General Tickets
        for (int t = 0; t < 3; t++) {
            if (mx >= R.tabX[t] && mx <= R.tabX[t] + R.tabW && my >= R.tabY && my <= R.tabY + R.tabH) {
                recruitBannerTab = t;
                recruitPreviewOffIdx = -1;
                recruitToast.clear();
                if (audio) audio->playChip();
                return MenuAction::None;
            }
        }

        // 3. Bottom Selector Strip: 4 Dual-5* Banners (Tab 0) OR 8 Signature General Picker (Tab 1/2)
        if (recruitBannerTab == 0) {
            for (int b = 0; b < UpgradeManager::DUAL_BANNER_COUNT; b++) {
                if (mx >= R.dualBanX[b] && mx <= R.dualBanX[b] + R.dualBanW &&
                    my >= R.dualBanY && my <= R.dualBanY + R.dualBanH) {
                    upgrades.activeDualBannerIdx = (uint8_t)b;
                    recruitPreviewOffIdx = -1;
                    upgrades.saveGame();
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            // Click any of the 17 Off-Banner 5* Pool Chips (5 Female + 12 Male) to preview 3D model & height
            for (int k = 0; k < 17; k++) {
                if (mx >= R.offChipX[k] && mx <= R.offChipX[k] + R.offChipW &&
                    my >= R.offChipY[k] && my <= R.offChipY[k] + R.offChipH) {
                    recruitPreviewOffIdx = (recruitPreviewOffIdx == k) ? -1 : k;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        } else {
            for (int i = 0; i < (int)gens.size() && i < 8; i++) {
                if (mx >= R.focX[i] && mx <= R.focX[i] + R.focSz && my >= R.focY && my <= R.focY + R.focSz) {
                    upgrades.recruitFocusGeneralIdx = (uint8_t)i;
                    recruitPreviewOffIdx = -1;
                    upgrades.saveGame();
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        }

        // 4. Center 3D Focus General Stage Drag-to-Rotate
        if (mx >= R.stageX && mx <= R.stageX + R.stageW && my >= R.stageY && my <= R.stageY + R.stageH) {
            isDraggingPreview = true;
            dragLastX = mx;
            return MenuAction::None;
        }

        // 5. Roll x1 / x10 Buttons -> Starts Multi-Phase Summon Meteor + Card Reveal Animation!
        auto triggerRoll = [&](int qty) {
            bool ok = false;
            int ticketsEarned = 0;
            if (recruitBannerTab == 0) {
                ok = upgrades.performCharacterRecruit(qty, lastRecruitResults, ticketsEarned, recruitToast);
            } else if (recruitBannerTab == 1) {
                ok = upgrades.performWeaponRecruit(qty, lastRecruitResults, ticketsEarned, recruitToast);
            } else {
                ok = upgrades.performGeneralTicketRecruit(qty, lastRecruitResults, recruitToast);
            }
            recruitToastAt = animClock;
            if (ok && !lastRecruitResults.empty()) {
                recruitAnimTimer = 0.0f;
                recruitAnimMaxRarity = 3;
                for (const auto& rr : lastRecruitResults) {
                    if (rr.rarityTier > recruitAnimMaxRarity) recruitAnimMaxRarity = rr.rarityTier;
                }
                recruitCardRevealAnim.assign(lastRecruitResults.size(), 0.0f);
                recruitResultModalOpen = true;
                if (audio) {
                    if (recruitAnimMaxRarity >= 5) audio->playGold();
                    else audio->playMagic();
                }
            } else if (audio) {
                audio->playChip();
            }
        };

        if (mx >= R.roll1X && mx <= R.roll1X + R.roll1W && my >= R.rollY && my <= R.rollY + R.rollH) {
            triggerRoll(1);
            return MenuAction::None;
        }
        if (mx >= R.roll10X && mx <= R.roll10X + R.roll10W && my >= R.rollY && my <= R.rollY + R.rollH) {
            triggerRoll(10);
            return MenuAction::None;
        }
        return MenuAction::None;
    }

    void renderRecruitScreen(int screenW, int screenH, int64_t treasury, const UpgradeManager& upgrades) {
        Renderer3D::setup2DProjection(screenW, screenH);
        soldierAvatarsBakedThisFrame = 0;
        const auto& gens = getBuildGenerals();
        int fIdx = std::clamp<int>(upgrades.recruitFocusGeneralIdx, 0, UpgradeManager::LEGACY_HERO_SLOT_COUNT - 1);
        const auto& dualBan = UpgradeManager::GetDualBannerDef(upgrades.activeDualBannerIdx);
        const auto& offSpecs = GetOffBannerGeneralSpecs();
        auto getGenFullName = [&](UnitType gt) -> std::string {
            if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(gt)) return osp->fullName;
            for (const auto& gp : gens) {
                if (gp.first == gt) return gp.second;
            }
            return UpgradeManager::GetMentorGeneralShortName(gt);
        };
        UnitType selGen = (recruitBannerTab == 0 && recruitPreviewOffIdx >= 0 && recruitPreviewOffIdx < 17)
            ? offSpecs[recruitPreviewOffIdx].type
            : ((recruitBannerTab == 0) ? dualBan.featuredA : gens[fIdx].first);
        std::string selName = getGenFullName(selGen);
        UnitRoleInfo roleInfo = GetUnitKuroRoleInfo(selGen);
        GeneralElementInfo elemInfo = GetGeneralElementInfo(selGen);
        RecruitLayout R = computeRecruitLayout(screenW, screenH);

        // 1. Cosmic Royal Sanctum Backdrop + Ambient Constellation Grid
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.03f, 0.04f, 0.09f, 1.0f), false);
        Color4 bgGlow = (recruitBannerTab == 0 && recruitPreviewOffIdx < 0) ? dualBan.themeCol : roleInfo.color;
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH * 0.42f,
                             Color4(bgGlow.r * 0.14f, bgGlow.g * 0.14f, bgGlow.b * 0.18f, 0.52f), false);
        UIRenderer::drawRect(0.0f, (float)screenH * 0.62f, (float)screenW, (float)screenH * 0.38f,
                             Color4(0.02f, 0.03f, 0.06f, 0.65f), false);
        for (int s = 0; s < 22; s++) {
            float sx = std::fmod((float)(s * 211 + 47), (float)screenW);
            float sy = 76.0f + std::fmod((float)(s * 139 + 29), (float)screenH - 90.0f);
            float tw = 0.25f + 0.55f * std::abs(std::sin(animClock * 1.9f + (float)s * 0.8f));
            UIRenderer::drawRect(sx, sy, 2.2f, 2.2f, Color4(0.82f, 0.92f, 1.0f, tw), false);
        }
        UIRenderer::drawRect(0.0f, 68.0f, (float)screenW, 2.0f, Color4(bgGlow.r, bgGlow.g, bgGlow.b, 0.65f), false);

        // 2. Top Header Bar (< BACK | 3 Banner Tabs | Astral Stones, Passes, Tickets)
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, 68.0f, Color4(0.04f, 0.07f, 0.13f, 0.94f), false);
        UIRenderer::drawRect(R.backX, R.backY, R.backW, R.backH, Color4(0.14f, 0.18f, 0.28f, 0.94f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));
        UIRenderer::drawStringCentered("< BACK", R.backX + R.backW * 0.5f, R.backY + 11.0f, 10.2f, Color4(0.96f, 0.82f, 0.32f));

        (void)treasury;
        const char* tabNames[3] = { "1. CHARACTER BANNER", "2. WEAPON BANNER", "3. GEN TICKETS" };
        for (int t = 0; t < 3; t++) {
            bool isSel = (recruitBannerTab == t);
            Color4 bg = isSel ? (t == 2 ? Color4(0.42f, 0.26f, 0.10f, 0.95f) : (t == 1 ? Color4(0.36f, 0.16f, 0.42f, 0.95f) : Color4(0.14f, 0.28f, 0.44f, 0.95f)))
                              : Color4(0.08f, 0.11f, 0.18f, 0.88f);
            Color4 bd = isSel ? (t == 2 ? Color4(1.0f, 0.86f, 0.28f) : (t == 1 ? Color4(0.92f, 0.56f, 1.0f) : Color4(0.42f, 0.92f, 1.0f)))
                              : Color4(0.30f, 0.38f, 0.52f);
            UIRenderer::drawRect(R.tabX[t], R.tabY, R.tabW, R.tabH, bg, true, bd);
            if (isSel) UIRenderer::drawRect(R.tabX[t] + 4.0f, R.tabY + 2.0f, R.tabW - 8.0f, 3.0f, bd, false);
            UIRenderer::drawStringCentered(tabNames[t], R.tabX[t] + R.tabW * 0.5f, R.tabY + 11.0f, 8.2f,
                                           isSel ? Color4(1.0f, 0.96f, 0.62f) : Color4(0.84f, 0.90f, 0.98f));
        }

        UIRenderer::drawRect(R.coinX, R.coinY, R.coinW, R.coinH, Color4(0.06f, 0.10f, 0.17f, 0.96f), true, Color4(0.42f, 0.90f, 1.0f, 0.92f));
        UIRenderer::drawRect(R.coinX + 2.0f, R.coinY + 2.0f, 4.0f, R.coinH - 4.0f, Color4(0.42f, 0.92f, 1.0f), false);
        UIRenderer::drawString("ASTRAL STONES: " + formatCurrency((int64_t)upgrades.astralStones) + "   |   PASS: " + std::to_string(upgrades.recruitPasses),
                               R.coinX + 12.0f, R.coinY + 7.0f, 8.0f, Color4(0.48f, 0.96f, 1.0f));
        UIRenderer::drawString("GEN TICKETS: " + std::to_string(upgrades.generalRecruitTickets) +
                               "   |   ENH STONES: " + std::to_string(upgrades.heroEnhCrystals),
                               R.coinX + 12.0f, R.coinY + 24.0f, 7.4f, Color4(1.0f, 0.88f, 0.36f));

        // 3. Left Center 3D Stage (Dual-5* Showcase OR Inspected Off-Banner General OR Weapon Target)
        UIRenderer::drawRect(R.stageX, R.stageY, R.stageW, R.stageH, Color4(0.03f, 0.05f, 0.10f, 0.88f), true, bgGlow);
        drawSelectionBrackets(R.stageX, R.stageY, R.stageW, R.stageH, bgGlow, 12.0f);
        if ((recruitBannerTab == 0 || recruitBannerTab == 2) && recruitPreviewOffIdx < 0) {
            Color4 cA = GetGeneralElementInfo(dualBan.featuredA).color;
            Color4 cB = GetGeneralElementInfo(dualBan.featuredB).color;
            renderDualGeneralStage3D(R.stageX, R.stageY, R.stageW, R.stageH, dualBan.featuredA, dualBan.featuredB, cA, cB, screenW, screenH);
            UIRenderer::drawRect(R.stageX + 8.0f, R.stageY + 6.0f, R.stageW - 16.0f, 24.0f, Color4(0.03f, 0.05f, 0.10f, 0.78f), true, Color4(bgGlow.r, bgGlow.g, bgGlow.b, 0.55f));
            UIRenderer::drawStringCentered(std::string("5* DUAL RATE-UP: ") + dualBan.title + "  (DRAG TO ROTATE)",
                                           R.stageX + R.stageW * 0.5f, R.stageY + 12.0f, 8.2f, Color4(1.0f, 0.92f, 0.42f));
            float pillW = (R.stageW - 26.0f) * 0.5f;
            float pillY = R.stageY + R.stageH - 40.0f;
            UnitType fPair[2] = { dualBan.featuredA, dualBan.featuredB };
            Color4 fCol[2]    = { cA, cB };
            for (int p = 0; p < 2; p++) {
                float px = R.stageX + 8.0f + (float)p * (pillW + 10.0f);
                const auto& rInf = GetUnitKuroRoleInfo(fPair[p]);
                const auto& eInf = GetGeneralElementInfo(fPair[p]);
                UIRenderer::drawRect(px, pillY, pillW, 34.0f, Color4(0.04f, 0.07f, 0.13f, 0.86f), true, fCol[p]);
                UIRenderer::drawStringCentered(getGenFullName(fPair[p]) + " (" + std::to_string(GetGeneralHeightCm(fPair[p])) + "cm)",
                                               px + pillW * 0.5f, pillY + 4.0f, 7.2f, fCol[p]);
                UIRenderer::drawStringCentered(std::string(eInf.name) + " · " + GetUnitRaceLabel(fPair[p]) + "  |  " + rInf.roleTitle,
                                               px + pillW * 0.5f, pillY + 19.0f, 5.6f, Color4(0.86f, 0.94f, 1.0f));
            }
        } else {
            renderGeneralFullStage3D(R.stageX, R.stageY, R.stageW, R.stageH, selGen, roleInfo.color, screenW, screenH, 2);
            std::string hStr = std::to_string(GetGeneralHeightCm(selGen)) + " CM | " + GetUnitRaceLabel(selGen);
            std::string topCap = (recruitBannerTab == 0 && recruitPreviewOffIdx >= 0)
                ? ("OFF-BANNER 5* [" + std::string(GetUnitRaceLabel(selGen)) + "]: " + selName + " (" + std::to_string(GetGeneralHeightCm(selGen)) + " CM)")
                : ("SIGNATURE TARGET [" + std::string(GetUnitRaceLabel(selGen)) + "]: " + selName + " (" + hStr + ")");
            UIRenderer::drawRect(R.stageX + 8.0f, R.stageY + 6.0f, R.stageW - 16.0f, 24.0f, Color4(0.03f, 0.05f, 0.10f, 0.78f), true, elemInfo.color);
            UIRenderer::drawStringCentered(topCap, R.stageX + R.stageW * 0.5f, R.stageY + 12.0f, 7.8f, elemInfo.color);
            UIRenderer::drawRect(R.stageX + 8.0f, R.stageY + R.stageH - 38.0f, R.stageW - 16.0f, 32.0f, Color4(0.04f, 0.07f, 0.13f, 0.86f), true, roleInfo.color);
            UIRenderer::drawStringCentered(std::string(elemInfo.name) + " · " + GetUnitRaceLabel(selGen) + "  |  " + roleInfo.roleTitle + "  |  SIG: " + UpgradeManager::GetGeneralSignatureWeaponName(selGen),
                                           R.stageX + R.stageW * 0.5f, R.stageY + R.stageH - 27.0f, 6.4f, Color4(0.92f, 0.96f, 1.0f));
        }

        // Bottom Strip: 4 Dual-5* Banners with Hero Portraits (Tab 0) OR 8 Signature General Picker (Tab 1/2)
        if (recruitBannerTab == 0) {
            for (int b = 0; b < UpgradeManager::DUAL_BANNER_COUNT; b++) {
                const auto& db = UpgradeManager::GetDualBannerDef(b);
                bool activeB = ((int)upgrades.activeDualBannerIdx == b);
                float bx = R.dualBanX[b], by = R.dualBanY, bw = R.dualBanW, bh = R.dualBanH;
                UIRenderer::drawRect(bx, by, bw, bh,
                                     activeB ? Color4(0.14f, 0.24f, 0.40f, 0.96f) : Color4(0.05f, 0.08f, 0.14f, 0.92f),
                                     true, activeB ? db.themeCol : Color4(0.28f, 0.36f, 0.50f));
                if (activeB) drawSelectionBrackets(bx - 1.5f, by - 1.5f, bw + 3.0f, bh + 3.0f, db.themeCol, 5.0f);
                // Dual miniature avatars on bottom banner tab
                UnitType pairT[2] = { db.featuredA, db.featuredB };
                for (int ai = 0; ai < 2; ai++) {
                    float avS = 20.0f;
                    float ax = bx + 4.0f + (float)ai * (bw - avS - 8.0f);
                    float ay = by + bh - avS - 3.0f;
                    GLuint avT = getOrBakeSoldierAvatarTex(pairT[ai], screenW, screenH);
                    if (avT != 0) {
                        glEnable(GL_TEXTURE_2D);
                        glBindTexture(GL_TEXTURE_2D, avT);
                        glColor4f(1, 1, 1, 1);
                        glBegin(GL_QUADS);
                        glTexCoord2f(0.0f, 1.0f); glVertex2f(ax, ay);
                        glTexCoord2f(1.0f, 1.0f); glVertex2f(ax + avS, ay);
                        glTexCoord2f(1.0f, 0.0f); glVertex2f(ax + avS, ay + avS);
                        glTexCoord2f(0.0f, 0.0f); glVertex2f(ax, ay + avS);
                        glEnd();
                        glBindTexture(GL_TEXTURE_2D, 0);
                        glDisable(GL_TEXTURE_2D);
                    }
                }
                UIRenderer::drawStringCentered(db.title, bx + bw * 0.5f, by + 5.0f, 6.2f, activeB ? db.themeCol : Color4(0.84f, 0.90f, 0.98f));
                UIRenderer::drawStringCentered(std::string(UpgradeManager::GetMentorGeneralShortName(db.featuredA)) + " + " +
                                               UpgradeManager::GetMentorGeneralShortName(db.featuredB),
                                               bx + bw * 0.5f, by + 25.0f, 5.8f, Color4(0.78f, 0.94f, 1.0f));
            }
        } else {
            for (int i = 0; i < (int)gens.size() && i < 8; i++) {
                float fx = R.focX[i], fy = R.focY, fs = R.focSz;
                UnitType gt = gens[i].first;
                bool isFocus = (i == fIdx);
                bool owned = upgrades.isGeneralUnlocked(gt);
                int gtLv = upgrades.getHeroTalentLevel(gt);
                Color4 bd = isFocus ? Color4(1.0f, 0.88f, 0.28f)
                                    : (owned ? Color4(0.38f, 0.62f, 0.86f) : Color4(0.45f, 0.22f, 0.24f));
                UIRenderer::drawRect(fx, fy, fs, fs, isFocus ? Color4(0.16f, 0.26f, 0.40f, 0.96f) : Color4(0.06f, 0.09f, 0.15f, 0.92f), true, bd);
                GLuint avTex = getOrBakeSoldierAvatarTex(gt, screenW, screenH);
                if (avTex != 0) {
                    glEnable(GL_TEXTURE_2D);
                    glBindTexture(GL_TEXTURE_2D, avTex);
                    glColor4f(owned ? 1.0f : 0.48f, owned ? 1.0f : 0.48f, owned ? 1.0f : 0.56f, 1.0f);
                    glBegin(GL_QUADS);
                    glTexCoord2f(0.0f, 1.0f); glVertex2f(fx + 2.0f, fy + 2.0f);
                    glTexCoord2f(1.0f, 1.0f); glVertex2f(fx + fs - 2.0f, fy + 2.0f);
                    glTexCoord2f(1.0f, 0.0f); glVertex2f(fx + fs - 2.0f, fy + fs - 2.0f);
                    glTexCoord2f(0.0f, 0.0f); glVertex2f(fx + 2.0f, fy + fs - 2.0f);
                    glEnd();
                    glBindTexture(GL_TEXTURE_2D, 0);
                    glDisable(GL_TEXTURE_2D);
                } else {
                    drawUnitMiniAvatar(gt, fx + 2.0f, fy + 2.0f, fs - 4.0f, GetUnitKuroRoleInfo(gt).color);
                }
                if (isFocus) drawSelectionBrackets(fx - 2.0f, fy - 2.0f, fs + 4.0f, fs + 4.0f, Color4(1.0f, 0.90f, 0.30f), 6.0f);
                UIRenderer::drawRect(fx + 2.0f, fy + fs - 13.0f, fs - 4.0f, 11.0f, Color4(0.03f, 0.05f, 0.09f, 0.88f), false);
                UIRenderer::drawStringCentered(owned ? ("T" + std::to_string(gtLv)) : "LOCK",
                                               fx + fs * 0.5f, fy + fs - 12.0f, 6.0f,
                                               owned ? Color4(0.48f, 1.0f, 0.68f) : Color4(1.0f, 0.56f, 0.50f));
            }
        }

        // 4. Right Banner Details & Summon Controls
        UIRenderer::drawRect(R.panelX, R.panelY, R.panelW, R.panelH, Color4(0.05f, 0.08f, 0.14f, 0.92f), true,
                             recruitBannerTab == 2 ? Color4(0.96f, 0.78f, 0.28f) : (recruitBannerTab == 1 ? Color4(0.86f, 0.52f, 1.0f) : dualBan.themeCol));
        drawSelectionBrackets(R.panelX, R.panelY, R.panelW, R.panelH, Color4(0.96f, 0.78f, 0.28f), 11.0f);

        const char* sigWeaponName = UpgradeManager::GetGeneralSignatureWeaponName(selGen);
        const char* sigWeaponKind = GetGearWeaponKindName(GetUnitRequiredWeaponKind(selGen));
        if (recruitBannerTab == 0) {
            UIRenderer::drawString(std::string("CHARACTER BANNER: ") + dualBan.title, R.infoX, R.panelY + 14.0f, 11.2f, dualBan.themeCol);
            UIRenderer::drawString(std::string("DUAL 5* RATE-UP: ") + dualBan.subtitle, R.infoX, R.panelY + 38.0f, 7.8f, Color4(0.86f, 0.96f, 1.0f));
            Color4 gBg = upgrades.charBannerGuaranteedUp ? Color4(0.42f, 0.28f, 0.06f, 0.96f) : Color4(0.10f, 0.22f, 0.36f, 0.95f);
            Color4 gBd = upgrades.charBannerGuaranteedUp ? Color4(1.0f, 0.86f, 0.26f) : Color4(0.45f, 0.88f, 1.0f);
            float gbW = 148.0f;
            UIRenderer::drawRect(R.infoX + R.infoW - gbW, R.panelY + 12.0f, gbW, 24.0f, gBg, true, gBd);
            UIRenderer::drawStringCentered(upgrades.charBannerGuaranteedUp ? "50/50: GUARANTEED UP" : "50/50 RATE-UP ACTIVE",
                                           R.infoX + R.infoW - gbW * 0.5f, R.panelY + 18.0f, 6.8f, gBd);
        } else {
            UIRenderer::drawString(recruitBannerTab == 1 ? "HERO SIGNATURE WEAPON BANNER" : "GUARANTEED GENERAL BANNER",
                                   R.infoX, R.panelY + 14.0f, 11.4f,
                                   recruitBannerTab == 2 ? Color4(1.0f, 0.88f, 0.30f) : Color4(0.92f, 0.58f, 1.0f));
            UIRenderer::drawString(recruitBannerTab == 1
                                       ? (std::string("SIGNATURE TARGET: ") + sigWeaponName + "  [" + sigWeaponKind + " FOR " + selName + "]")
                                       : (std::string("GUARANTEED DUO: ") + dualBan.subtitle),
                                   R.infoX, R.panelY + 38.0f, 8.0f, elemInfo.color);
        }

        // Info Box
        UIRenderer::drawRect(R.infoX, R.infoY, R.infoW, R.infoH, Color4(0.04f, 0.06f, 0.10f, 0.92f), true, Color4(0.28f, 0.42f, 0.64f));
        beginScissor(R.infoX + 4.0f, R.infoY + 4.0f, R.infoW - 8.0f, R.infoH - 8.0f, screenH);
        if (recruitBannerTab == 0) {
            UIRenderer::drawString("RATES: 5* GOLD 0.5% (50/50 DUO OR 17 OFF-BANNER) | PITY 90", R.infoX + 10.0f, R.infoY + 10.0f, 7.6f, Color4(1.0f, 0.90f, 0.38f));
            UIRenderer::drawString("4* PURPLE (9.5%) & 3* BLUE (90.0%): 100% WEAPONS ONLY (CHESTS = ARMOR ONLY)", R.infoX + 10.0f, R.infoY + 30.0f, 7.1f, Color4(0.84f, 0.72f, 1.0f));
            UIRenderer::drawString("LOSE 50/50 -> NEXT 5* GUARANTEED RATE-UP DUO  |  COST: 160 ASTRAL STONES", R.infoX + 10.0f, R.infoY + 49.0f, 7.1f, Color4(0.45f, 1.0f, 0.68f));
            UIRenderer::drawString("MULTI-RACE OFF-BANNER 5* (5 FEM + 12 MALE - CLICK CHIP TO INSPECT):", R.infoX + 10.0f, R.infoY + 72.0f, 7.0f, Color4(1.0f, 0.74f, 0.88f));

            for (int k = 0; k < 17; k++) {
                const auto& osp = offSpecs[k];
                bool isF = osp.isFemale;
                bool isSelOff = (recruitPreviewOffIdx == k);
                bool ownedOff = upgrades.isGeneralUnlocked(osp.type);
                float ox = R.offChipX[k], oy = R.offChipY[k], ow = R.offChipW, oh = R.offChipH;
                Color4 cBg = isSelOff ? Color4(0.28f, 0.18f, 0.42f, 0.98f)
                                      : (isF ? Color4(0.20f, 0.08f, 0.16f, 0.94f) : Color4(0.07f, 0.13f, 0.22f, 0.94f));
                Color4 cBd = isSelOff ? Color4(1.0f, 0.90f, 0.30f)
                                      : (ownedOff ? Color4(0.40f, 0.94f, 0.62f)
                                                  : (isF ? Color4(1.0f, 0.56f, 0.80f) : Color4(0.42f, 0.82f, 1.0f)));
                UIRenderer::drawRect(ox, oy, ow, oh, cBg, true, cBd);
                // Elemental left-edge stripe
                UIRenderer::drawRect(ox + 1.5f, oy + 2.0f, 3.0f, oh - 4.0f, osp.auraCol, false);
                if (isSelOff) drawSelectionBrackets(ox - 1.0f, oy - 1.0f, ow + 2.0f, oh + 2.0f, Color4(1.0f, 0.90f, 0.30f), 4.0f);
                std::string cLbl = std::string(osp.shortName) + (isF && osp.heightCm <= 150 ? "*" : "");
                UIRenderer::drawStringCentered(cLbl, ox + ow * 0.5f + 1.5f, oy + 3.0f, 5.6f, ownedOff ? Color4(0.52f, 1.0f, 0.72f) : cBd);
                std::string subH = std::to_string(osp.heightCm) + "cm" + (ownedOff ? " OK" : "");
                UIRenderer::drawStringCentered(subH, ox + ow * 0.5f + 1.5f, oy + oh * 0.54f, 5.2f, Color4(0.86f, 0.94f, 1.0f));
            }
        } else if (recruitBannerTab == 1) {
            UIRenderer::drawString("WEAPON BANNER RATES (ASTRAL STONES ONLY - NO COINS):", R.infoX + 10.0f, R.infoY + 12.0f, 8.2f, Color4(1.0f, 0.90f, 0.38f));
            UIRenderer::drawString(std::string("* 5-STAR GOLD SIGNATURE WEAPON (0.5%): ") + sigWeaponName + " | Pity 80", R.infoX + 10.0f, R.infoY + 36.0f, 7.5f, Color4(1.0f, 0.86f, 0.30f));
            UIRenderer::drawString(std::string("* GUARANTEED CLASS MATCH: Forged as [") + sigWeaponKind + "] for " + selName + "!", R.infoX + 10.0f, R.infoY + 56.0f, 7.5f, Color4(0.45f, 1.0f, 0.68f));
            UIRenderer::drawString("* 4-STAR PURPLE WEAPON (9.5%)  |  3-STAR BLUE WEAPON (90.0%) -> Sent to Backpack", R.infoX + 10.0f, R.infoY + 76.0f, 7.5f, Color4(0.84f, 0.66f, 1.0f));
            UIRenderer::drawString("* COST: 160 ASTRAL STONES / PULL (Earn from Top-Right Daily Quests & Achievements)", R.infoX + 10.0f, R.infoY + 98.0f, 7.5f, Color4(0.50f, 0.96f, 1.0f));
            UIRenderer::drawString("* 100-ROLL MILESTONE: Every 100 Banner Pulls also grants +1 General Ticket!", R.infoX + 10.0f, R.infoY + 118.0f, 7.5f, Color4(1.0f, 0.92f, 0.45f));
        } else {
            UIRenderer::drawString("GENERAL TICKET BANNER (100% 5-STAR FEATURED DUO):", R.infoX + 10.0f, R.infoY + 12.0f, 8.6f, Color4(1.0f, 0.90f, 0.38f));
            UIRenderer::drawString(std::string("* GUARANTEED DUAL RATE-UP: ") + dualBan.subtitle, R.infoX + 10.0f, R.infoY + 38.0f, 7.8f, Color4(1.0f, 0.88f, 0.34f));
            UIRenderer::drawString("* UNOWNED GENERAL: Immediately recruits them into your army!", R.infoX + 10.0f, R.infoY + 60.0f, 7.8f, Color4(0.45f, 1.0f, 0.68f));
            UIRenderer::drawString("* DUPLICATE GENERAL: +1 TALENT SEAL (T1-T6); Past T6 refunds +160 Astral Stones", R.infoX + 10.0f, R.infoY + 82.0f, 7.8f, Color4(0.68f, 0.92f, 1.0f));
            UIRenderer::drawString("* EARN TICKETS: Roll 100 times on Character/Weapon Banner per General Ticket!", R.infoX + 10.0f, R.infoY + 104.0f, 7.6f, Color4(0.96f, 0.80f, 0.40f));
        }
        if (!recruitToast.empty() && (animClock - recruitToastAt) < 4.5f) {
            UIRenderer::drawString(recruitToast, R.infoX + 10.0f, R.infoY + R.infoH - 18.0f, 7.6f, Color4(1.0f, 0.72f, 0.32f));
        }
        endScissor();

        // 100-Roll Milestone & Banner Pity Progress Box
        UIRenderer::drawRect(R.progX, R.progY, R.progW, R.progH, Color4(0.06f, 0.09f, 0.16f, 0.94f), true, Color4(0.96f, 0.78f, 0.28f, 0.85f));
        UIRenderer::drawString("100-ROLL TICKET MILESTONE  |  0.5% GOLD PITY", R.progX + 12.0f, R.progY + 10.0f, 8.4f, Color4(1.0f, 0.92f, 0.42f));
        UIRenderer::drawString(std::to_string(upgrades.recruitRollCount) + " / 100", R.progX + R.progW - 76.0f, R.progY + 10.0f, 9.2f, Color4(0.45f, 1.0f, 0.68f));
        float barX = R.progX + 12.0f, barY = R.progY + 34.0f, barW = R.progW - 24.0f, barH = 18.0f;
        float ratio = std::clamp((float)upgrades.recruitRollCount / (float)UpgradeManager::RECRUIT_TICKET_THRESHOLD, 0.0f, 1.0f);
        UIRenderer::drawRect(barX, barY, barW, barH, Color4(0.09f, 0.12f, 0.19f, 0.98f), true, Color4(0.32f, 0.44f, 0.62f));
        if (ratio > 0.0f) {
            UIRenderer::drawRect(barX + 2.0f, barY + 2.0f, (barW - 4.0f) * ratio, barH - 4.0f, Color4(0.96f, 0.78f, 0.22f, 0.95f), false);
        }
        std::string pityTxt = (recruitBannerTab == 1)
            ? ("WEAPON PITY: " + std::to_string(upgrades.weaponBannerPity) + "/80")
            : ("CHAR PITY: " + std::to_string(upgrades.charBannerPity) + "/90");
        UIRenderer::drawString(pityTxt + "   |   TOTAL ROLLS: " + std::to_string(upgrades.recruitTotalRolls) +
                               "   |   TICKETS: " + std::to_string(upgrades.generalRecruitTickets),
                               R.progX + 12.0f, R.progY + 66.0f, 7.8f, Color4(0.84f, 0.94f, 1.0f));

        // Roll x1 & Roll x10 Buttons (Astral Stones on Tab 0/1, General Tickets on Tab 2)
        auto calcStoneCost = [&](int qty) -> uint64_t {
            int pUse = std::min<int>(qty, (int)upgrades.recruitPasses);
            return (uint64_t)(qty - pUse) * UpgradeManager::RECRUIT_SINGLE_STONE_COST;
        };
        bool isTicketTab = (recruitBannerTab == 2);
        bool canR1  = !isTicketTab ? (upgrades.astralStones >= calcStoneCost(1))  : (upgrades.generalRecruitTickets >= 1);
        bool canR10 = !isTicketTab ? (upgrades.astralStones >= calcStoneCost(10)) : (upgrades.generalRecruitTickets >= 10);

        UIRenderer::drawRect(R.roll1X, R.rollY, R.roll1W, R.rollH,
                             canR1 ? Color4(0.14f, 0.34f, 0.54f, 0.96f) : Color4(0.20f, 0.14f, 0.16f, 0.92f),
                             true, canR1 ? Color4(0.45f, 0.92f, 1.0f) : Color4(0.55f, 0.35f, 0.35f));
        std::string r1Top = isTicketTab ? "TICKET x1" : "SUMMON x1";
        std::string r1Sub = isTicketTab
            ? "1 GENERAL TICKET"
            : (upgrades.recruitPasses >= 1 ? "1 PASS" : (formatCurrency((int64_t)calcStoneCost(1)) + " ASTRAL STONES"));
        UIRenderer::drawStringCentered(r1Top, R.roll1X + R.roll1W * 0.5f, R.rollY + 8.0f, 9.6f, Color4(1, 1, 1));
        UIRenderer::drawStringCentered(r1Sub, R.roll1X + R.roll1W * 0.5f, R.rollY + 27.0f, 7.4f,
                                       canR1 ? Color4(0.55f, 0.96f, 1.0f) : Color4(1.0f, 0.52f, 0.48f));

        UIRenderer::drawRect(R.roll10X, R.rollY, R.roll10W, R.rollH,
                             canR10 ? Color4(0.38f, 0.24f, 0.06f, 0.98f) : Color4(0.20f, 0.14f, 0.16f, 0.92f),
                             true, canR10 ? Color4(1.0f, 0.86f, 0.28f) : Color4(0.55f, 0.35f, 0.35f));
        if (canR10) {
            UIRenderer::drawRect(R.roll10X + 3.0f, R.rollY + 2.0f, R.roll10W - 6.0f, 4.0f, Color4(1.0f, 0.92f, 0.45f, 0.72f), false);
            drawSelectionBrackets(R.roll10X - 1.5f, R.rollY - 1.5f, R.roll10W + 3.0f, R.rollH + 3.0f, Color4(1.0f, 0.88f, 0.32f), 7.0f);
        }
        std::string r10Top = isTicketTab ? "TICKET x10" : "SUMMON x10";
        std::string r10Sub = isTicketTab
            ? "10 GENERAL TICKETS"
            : (formatCurrency((int64_t)calcStoneCost(10)) + " ASTRAL STONES");
        UIRenderer::drawStringCentered(r10Top, R.roll10X + R.roll10W * 0.5f, R.rollY + 8.0f, 9.6f, Color4(1.0f, 0.94f, 0.54f));
        UIRenderer::drawStringCentered(r10Sub, R.roll10X + R.roll10W * 0.5f, R.rollY + 27.0f, 7.4f,
                                       canR10 ? Color4(1.0f, 0.88f, 0.34f) : Color4(1.0f, 0.52f, 0.48f));

        // 5. Multi-Phase Gacha Summon Animation & Results Modal
        if (recruitResultModalOpen && !lastRecruitResults.empty()) {
            // Phase 1 (< 1.95s): Cosmic Meteor Streak + Astrolabe Rings + Blue -> Purple -> Gold Transformation
            if (recruitAnimTimer < 1.95f) {
                float u = std::clamp(recruitAnimTimer / 1.95f, 0.0f, 1.0f);
                UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.01f, 0.02f, 0.05f, 0.96f), false);

                // Twinkling Cosmic Starfield
                for (int st = 0; st < 28; st++) {
                    float sx = std::fmod((float)(st * 197 + 73), (float)screenW);
                    float sy = std::fmod((float)(st * 131 + 41), (float)screenH);
                    float pulse = 0.4f + 0.6f * std::abs(std::sin(animClock * 4.0f + (float)st));
                    UIRenderer::drawRect(sx, sy, 3.0f, 3.0f, Color4(0.85f, 0.94f, 1.0f, pulse), false);
                }

                // Dynamic Meteor Flare Color: Astral Blue -> Purple (4*+) -> Solar Gold (5*)
                Color4 meteorCol(0.38f, 0.84f, 1.00f, 1.0f);
                if (recruitAnimMaxRarity >= 5 && u >= 0.58f) {
                    meteorCol = Color4(1.00f, 0.86f, 0.24f, 1.0f);
                } else if (recruitAnimMaxRarity >= 4 && u >= 0.34f) {
                    meteorCol = Color4(0.84f, 0.46f, 1.00f, 1.0f);
                }

                float cx = (float)screenW * 0.5f, cy = (float)screenH * 0.5f;
                // Rotating Summon Circle & Radial Starburst Rays
                glLineWidth(2.4f);
                glColor4f(meteorCol.r, meteorCol.g, meteorCol.b, 0.58f);
                for (int ring = 0; ring < 2; ring++) {
                    float rad = (ring == 0 ? 110.0f : 165.0f) * (0.75f + 0.35f * u);
                    glBegin(GL_LINE_LOOP);
                    for (int k = 0; k < 36; k++) {
                        float a = (float)k * (6.283185f / 36.0f) + recruitAnimTimer * (ring == 0 ? 1.8f : -1.2f);
                        glVertex2f(cx + std::cos(a) * rad, cy + std::sin(a) * rad);
                    }
                    glEnd();
                }
                glBegin(GL_LINES);
                for (int r = 0; r < 12; r++) {
                    float ra = (float)r * (6.283185f / 12.0f) + recruitAnimTimer * 0.95f;
                    glColor4f(meteorCol.r, meteorCol.g, meteorCol.b, 0.40f);
                    glVertex2f(cx + std::cos(ra) * 52.0f, cy + std::sin(ra) * 52.0f);
                    glColor4f(meteorCol.r, meteorCol.g, meteorCol.b, 0.02f);
                    glVertex2f(cx + std::cos(ra) * (210.0f + 160.0f * u), cy + std::sin(ra) * (210.0f + 160.0f * u));
                }
                glEnd();
                glLineWidth(1.0f);

                // Diagonal Comet Trail from Upper-Right into Center Burst
                float startX = (float)screenW * 0.90f, startY = (float)screenH * 0.08f;
                float cu = std::min(1.0f, u / 0.86f);
                float ease = cu * cu * (3.0f - 2.0f * cu);
                float mxPos = startX + (cx - startX) * ease;
                float myPos = startY + (cy - startY) * ease;

                glLineWidth(6.5f);
                glBegin(GL_LINES);
                glColor4f(meteorCol.r, meteorCol.g, meteorCol.b, 0.10f);
                glVertex2f(mxPos + 160.0f * (1.0f - cu * 0.4f), myPos - 120.0f * (1.0f - cu * 0.4f));
                glColor4f(1.0f, 0.98f, 0.88f, 1.0f);
                glVertex2f(mxPos, myPos);
                glEnd();
                glLineWidth(1.0f);

                // Trailing Starlight Sparks
                for (int spk = 1; spk <= 5; spk++) {
                    float tf = (float)spk * 0.16f;
                    float sx = mxPos + tf * 140.0f * (1.0f - cu * 0.4f) + std::sin(animClock * 14.0f + (float)spk * 1.9f) * 10.0f;
                    float sy = myPos - tf * 105.0f * (1.0f - cu * 0.4f) + std::cos(animClock * 12.0f + (float)spk * 2.3f) * 10.0f;
                    float ss = std::max(2.0f, 7.0f - (float)spk);
                    UIRenderer::drawRect(sx - ss * 0.5f, sy - ss * 0.5f, ss, ss, Color4(1.0f, 0.98f, 0.82f, 0.85f - tf * 0.8f), false);
                }

                float coreSz = (u < 0.86f) ? (18.0f + 16.0f * cu) : (34.0f + (u - 0.86f) * 900.0f);
                UIRenderer::drawRect(mxPos - coreSz * 0.5f, myPos - coreSz * 0.5f, coreSz, coreSz, Color4(1.0f, 1.0f, 1.0f, 0.95f), true, meteorCol);

                if (u >= 0.78f) {
                    float shU = std::clamp((u - 0.78f) / 0.22f, 0.0f, 1.0f);
                    float shRad = 30.0f + shU * 420.0f;
                    glLineWidth(3.0f);
                    glColor4f(meteorCol.r, meteorCol.g, meteorCol.b, (1.0f - shU) * 0.90f);
                    glBegin(GL_LINE_LOOP);
                    for (int k = 0; k < 48; k++) {
                        float a = (float)k * (6.283185f / 48.0f);
                        glVertex2f(cx + std::cos(a) * shRad, cy + std::sin(a) * shRad);
                    }
                    glEnd();
                    glLineWidth(1.0f);
                }

                if (u >= 0.86f) {
                    float fl = std::clamp((u - 0.86f) / 0.14f, 0.0f, 1.0f);
                    UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(meteorCol.r, meteorCol.g, meteorCol.b, fl * 0.65f), false);
                }

                UIRenderer::drawStringCentered(recruitAnimMaxRarity >= 5 ? "ASTRAL METEOR DESCENDING - 5* GOLD!"
                                                                         : (recruitAnimMaxRarity >= 4 ? "ARCANE METEOR DESCENDING - 4*!" : "SUMMONING ARMAMENT..."),
                                               cx, (float)screenH - 72.0f, 11.0f, meteorCol);
                UIRenderer::drawRect((float)screenW - 144.0f, 20.0f, 124.0f, 34.0f, Color4(0.14f, 0.22f, 0.36f, 0.92f), true, Color4(0.85f, 0.92f, 1.0f));
                UIRenderer::drawStringCentered("SKIP >>", (float)screenW - 82.0f, 30.0f, 9.0f, Color4(1, 1, 1));
                return;
            }

            // Phase 2 (>= 1.95s): Staggered Animated Card Flip Reveal + Result Summary
            UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.01f, 0.02f, 0.04f, 0.88f), false);
            int cnt = (int)lastRecruitResults.size();
            float mw = std::min(900.0f, (float)screenW - 36.0f);
            float mh = std::min(476.0f, (float)screenH - 36.0f);
            float mx0 = ((float)screenW - mw) * 0.5f, my0 = ((float)screenH - mh) * 0.5f;
            UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.05f, 0.08f, 0.14f, 0.98f), true, Color4(1.0f, 0.86f, 0.28f));
            UIRenderer::drawStringCentered(cnt == 1 ? "RECRUIT RESULT" : "RECRUIT x10 RESULTS",
                                           mx0 + mw * 0.5f, my0 + 14.0f, 12.0f, Color4(1.0f, 0.92f, 0.36f));

            int cols = (cnt == 1) ? 1 : 5;
            int rows = (cnt == 1) ? 1 : 2;
            float gap = 10.0f;
            float gridW = mw - 36.0f;
            float gridH = mh - 104.0f;
            float cw = (cnt == 1) ? std::min(220.0f, gridW) : (gridW - (float)(cols - 1) * gap) / (float)cols;
            float ch = (cnt == 1) ? std::min(280.0f, gridH) : (gridH - (float)(rows - 1) * gap) / (float)rows;
            float startX = mx0 + (mw - (cw * (float)cols + gap * (float)(cols - 1))) * 0.5f;
            float startY = my0 + 44.0f + (gridH - (ch * (float)rows + gap * (float)(rows - 1))) * 0.5f;

            for (int i = 0; i < cnt && i < 10; i++) {
                const auto& rr = lastRecruitResults[i];
                float flip = (i < (int)recruitCardRevealAnim.size()) ? recruitCardRevealAnim[i] : 1.0f;
                int c = i % cols, r = i / cols;
                float cxFull = startX + (float)c * (cw + gap);
                float cy = startY + (float)r * (ch + gap);
                Color4 bd = (rr.rarityTier >= 5) ? Color4(1.0f, 0.86f, 0.26f)
                                                 : (rr.rarityTier == 4 ? Color4(0.78f, 0.48f, 1.0f) : Color4(0.40f, 0.78f, 0.96f));
                Color4 bg = (rr.rarityTier >= 5) ? Color4(0.22f, 0.16f, 0.05f, 0.96f)
                                                 : (rr.rarityTier == 4 ? Color4(0.14f, 0.09f, 0.22f, 0.95f) : Color4(0.06f, 0.10f, 0.16f, 0.94f));

                if (flip < 0.02f) {
                    UIRenderer::drawRect(cxFull, cy, cw, ch, Color4(0.08f, 0.12f, 0.22f, 0.94f), true, bd);
                    UIRenderer::drawStringCentered("?", cxFull + cw * 0.5f, cy + ch * 0.45f, 14.0f, bd);
                    continue;
                }
                float wScale = std::max(0.10f, std::abs(std::cos((1.0f - flip) * 1.57079f)));
                float drawW = cw * wScale;
                float cx = cxFull + (cw - drawW) * 0.5f;
                UIRenderer::drawRect(cx, cy, drawW, ch, bg, true, bd);
                if (rr.rarityTier >= 5) {
                    UIRenderer::drawRect(cx + 2.0f, cy + 2.0f, std::max(4.0f, drawW - 4.0f), ch - 4.0f, Color4(1.0f, 0.90f, 0.32f, 0.14f), true, Color4(1.0f, 0.94f, 0.50f, 0.72f));
                }
                if (flip < 0.55f) continue;

                float avSz = std::min(cw * 0.56f, ch * 0.48f);
                float avX = cxFull + (cw - avSz) * 0.5f;
                float avY = cy + 10.0f;
                if (rr.isWeapon) {
                    UIRenderer::drawRect(avX, avY, avSz, avSz, Color4(0.05f, 0.07f, 0.12f, 0.95f), true, bd);
                    UIRenderer::drawStringCentered(rr.rarityTier == 5 ? "5* SIG" : (rr.rarityTier == 4 ? "4* WEAP" : "3* WEAP"),
                                                   avX + avSz * 0.5f, avY + avSz * 0.26f, 7.2f, bd);
                    UIRenderer::drawStringCentered(GetGearWeaponKindName(rr.weaponKind), avX + avSz * 0.5f, avY + avSz * 0.56f, 7.4f, Color4(1, 1, 1));
                } else {
                    GLuint avTex = getOrBakeSoldierAvatarTex(rr.unitType, screenW, screenH);
                    if (avTex != 0) {
                        glEnable(GL_TEXTURE_2D);
                        glBindTexture(GL_TEXTURE_2D, avTex);
                        glColor4f(1, 1, 1, 1);
                        glBegin(GL_QUADS);
                        glTexCoord2f(0.0f, 1.0f); glVertex2f(avX, avY);
                        glTexCoord2f(1.0f, 1.0f); glVertex2f(avX + avSz, avY);
                        glTexCoord2f(1.0f, 0.0f); glVertex2f(avX + avSz, avY + avSz);
                        glTexCoord2f(0.0f, 0.0f); glVertex2f(avX, avY + avSz);
                        glEnd();
                        glBindTexture(GL_TEXTURE_2D, 0);
                        glDisable(GL_TEXTURE_2D);
                    } else {
                        drawUnitMiniAvatar(rr.unitType, avX, avY, avSz, bd);
                    }
                }
                beginScissor(cxFull + 3.0f, cy + 4.0f, cw - 6.0f, ch - 8.0f, screenH);
                std::string tierTag = std::to_string(rr.rarityTier) + "* " +
                    (rr.isGeneral ? (rr.isOffBanner ? GetUnitRaceLabel(rr.unitType) : "RATE-UP") : "WEAPON");
                UIRenderer::drawStringCentered(tierTag, cxFull + cw * 0.5f, avY + avSz + 5.0f, 6.4f, bd);
                UIRenderer::drawStringCentered(rr.label, cxFull + cw * 0.5f, avY + avSz + 20.0f, 7.4f, Color4(1, 1, 1));
                UIRenderer::drawStringCentered(rr.subLabel, cxFull + cw * 0.5f, ch > 160.0f ? (avY + avSz + 38.0f) : (cy + ch - 18.0f), 6.0f,
                                               rr.isTalentSeal ? Color4(0.45f, 1.0f, 0.68f) : Color4(0.86f, 0.94f, 1.0f));
                endScissor();
            }

            UIRenderer::drawRect(mx0 + mw * 0.5f - 105.0f, my0 + mh - 46.0f, 210.0f, 32.0f,
                                 Color4(0.14f, 0.42f, 0.24f, 0.96f), true, Color4(0.46f, 1.0f, 0.62f));
            UIRenderer::drawStringCentered("CONFIRM & CONTINUE", mx0 + mw * 0.5f, my0 + mh - 37.0f, 8.8f, Color4(1, 1, 1));
        }
    }
};

} // namespace MedievalTD
