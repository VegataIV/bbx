#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "Models.hpp"
#include "UpgradeManager.hpp"
#include "CoopManager.hpp"

namespace MedievalTD {

class MainMenuView {
public:
    int selectedStage = 0; // 0 = 1-1, 1 = 1-2, 2 = 1-3, 3 = 1-4, 4 = 1-5
    GameDifficulty selectedDifficulty = GameDifficulty::Normal;

    enum class MenuAction {
        None,
        StartCampaign,
        OpenCampaignMap,
        StartEndlessMode,
        StartFarmDomain,
        ResumeSavedBattle,
        OpenMinigames,
        OpenUpgrades,
        OpenSkinShop,
        OpenCasino,
        OpenTome,
        OpenTierList,
        OpenEquipGear,
        OpenHeroBuild,
        OpenGearVault,
        OpenRecruit,
        OpenCoopLobby,
        CoopStartMatch,
        ToggleAudio,
        OpenSettings,
        ApplyDisplayMode,
        ApplyFpsMode,
        DifficultyChanged,
        OpenStoryArchive,
        LogoutAccount,
        ExitGame
    };

    bool showChangelog = false;
    bool showSettings = false;
    bool showEndlessDiffModal = false;
    bool showFarmModal = false;
    int farmHubMode = 0;         // 0 = RESOURCE STAGE (Gold/EXP/Forge), 1 = RAID (12 Bosses, 7/wk & 30/mo)
    int selectedRaidBossIdx = 0; // 0..11
    FarmDomainType selectedFarmDomain = FarmDomainType::Gold;
    int selectedFarmTier = 1; // 1..10 Roman I..X
    int selectedFarmMult = 1; // 1..10x Multiplier
    std::string farmModalMsg;
    bool farmModalMsgOk = false;
    bool showMailModal = false;
    bool showCheckInModal = false;
    bool showLoadoutModal = false;
    bool showDailyModal = false;
    bool showAchieveModal = false;
    bool showMainQuestModal = false;
    bool showLevelRewardModal = false;
    int achieveScroll = 0;
    int mainQuestScroll = 0;
    int levelRewardScroll = 0;
    std::string questModalMsg;
    std::string mainMenuToast;
    float mainMenuToastAt = -99.0f;
    int loadoutTab = 0; // 0 = Generals (Max 5), 1 = Soldiers (Max 25)
    int loadoutScroll = 0;
    std::string loadoutToast;
    int mailSelectedIdx = 0;
    std::string mailStatusMsg;
    std::string checkInStatusMsg;
    int changelogCategory = 0; // 0 = ALL, 1 = BOSS & STAGES, 2 = FORTRESS & COMBAT, 3 = CASINO, 4 = ENGINE
    float changelogScrollY = 0.0f;
    float maxChangelogScrollY = 0.0f;
    bool isDraggingScrollbar = false;
    float dragStartY = 0.0f;
    float dragStartScroll = 0.0f;

    // Settings Modal State (Audio Volumes + Window Display Size)
    float masterVol = 0.85f;
    float bgmVol = 0.78f;
    float sfxVol = 0.85f;
    int activeVolSlider = -1; // -1 = none, 0 = Master, 1 = BGM, 2 = SFX
    int displayModeIdx = 0;   // 0 = Fullscreen, 1 = 1920x1080, 2 = 1600x900, 3 = 1280x720, 4 = 1024x600
    int fpsCapMode = 0;       // 0 = 24 FPS, 1 = 30 FPS, 2 = 60 FPS, 3 = UNLOCKED
    bool audioSettingsDirty = false;
    bool hasResumeBattle = false;
    int hoverMouseX = -1;
    int hoverMouseY = -1;

    // Co-op Room Lobby Text Input State (Wi-Fi Auto-Discovery: zero IP/Port fields!)
    int coopFocusField = 3; // 0=PlayerName, 3=RoomCode, 4=HostCustomCode
    int selectedCoopRoomIdx = -1;
    std::string coopInputName = "Knight1";
    std::string coopInputCode = "";
    std::string coopHostCode = "";

    struct MenuRect {
        float x, y, w, h;
        bool contains(int mx, int my) const {
            return w > 0.0f && h > 0.0f && mx >= x && mx <= x + w && my >= y && my <= y + h;
        }
    };

    struct DashboardLayout {
        float topBarH;
        MenuRect patchBtn;
        MenuRect muteBtn;
        MenuRect resumeBtn;
        MenuRect dockBox;
        MenuRect btnCampaign;
        MenuRect btnFarmHub;
        MenuRect btnEndless;
        MenuRect btnMinigames;
        MenuRect btnArmory;
        MenuRect btnCasino;
        MenuRect btnCodex;
        MenuRect btnTierList;
        MenuRect btnEquipGear;
        MenuRect btnHeroBuild;
        MenuRect btnGearVault;
        MenuRect btnCoop;
        MenuRect btnPatchTile;
        MenuRect btnMail;
        MenuRect btnCheckIn;
        MenuRect btnSettings;
        MenuRect btnSquad;
        MenuRect btnStoryArchive;
        MenuRect btnExit;
        MenuRect btnLogout;
        MenuRect intelBox;
        MenuRect intelCta;
        MenuRect btnRecruit;
        MenuRect btnDailyQuests;
        MenuRect btnAchievements;
        MenuRect btnMainQuests;
        MenuRect btnLevelRewards;
        MenuRect citadelHudBox;
    };

    static DashboardLayout computeDashboardLayout(int screenW, int screenH, float scale, const UpgradeManager* upgrades = nullptr) {
        DashboardLayout L{};
        L.topBarH = 58.0f * scale;
        L.patchBtn = { 305.0f * scale, 12.0f * scale, 210.0f * scale, 34.0f * scale };
        L.muteBtn  = { L.patchBtn.x + L.patchBtn.w + 10.0f * scale, 12.0f * scale, 124.0f * scale, 34.0f * scale };
        L.btnSettings = { (float)screenW - 48.0f * scale, 11.0f * scale, 36.0f * scale, 36.0f * scale };
        float pillX = L.btnSettings.x - 310.0f * scale;
        L.btnLogout = { pillX - 90.0f * scale, 12.0f * scale, 82.0f * scale, 34.0f * scale };
        float trW = 368.0f * scale;
        float trX = (float)screenW - 18.0f * scale - trW;
        float trGap = 8.0f * scale;
        float halfTrW = (trW - trGap) * 0.5f;
        float cardH = 52.0f * scale;
        L.btnDailyQuests  = { trX, L.topBarH + 8.0f * scale, halfTrW, cardH };
        L.btnAchievements = { trX + halfTrW + trGap, L.topBarH + 8.0f * scale, halfTrW, cardH };
        L.btnMainQuests   = { trX, L.btnDailyQuests.y + cardH + trGap, halfTrW, cardH };
        L.btnLevelRewards = { trX + halfTrW + trGap, L.btnDailyQuests.y + cardH + trGap, halfTrW, cardH };
        L.resumeBtn       = { trX, L.btnMainQuests.y + cardH + trGap, trW, 38.0f * scale };

        bool farmOpen  = (!upgrades || upgrades->isFarmUnlocked());
        bool miniOpen  = (!upgrades || upgrades->isMinigameUnlocked());
        bool codexOpen = (!upgrades || upgrades->isCodexUnlocked());
        bool genOpen   = (!upgrades || upgrades->isGeneralsMenuUnlocked());
        bool tierOpen  = (!upgrades || upgrades->isTierListUnlocked());

        std::vector<MenuRect*> visibleTiles;
        visibleTiles.reserve(15);
        visibleTiles.push_back(&L.btnCampaign);
        if (farmOpen)  visibleTiles.push_back(&L.btnFarmHub);
        visibleTiles.push_back(&L.btnEndless);
        if (miniOpen)  visibleTiles.push_back(&L.btnMinigames);
        visibleTiles.push_back(&L.btnArmory);
        visibleTiles.push_back(&L.btnEquipGear);
        if (genOpen)   visibleTiles.push_back(&L.btnHeroBuild);
        visibleTiles.push_back(&L.btnGearVault);
        if (tierOpen)  visibleTiles.push_back(&L.btnTierList);
        visibleTiles.push_back(&L.btnCasino);
        if (codexOpen) visibleTiles.push_back(&L.btnCodex);
        visibleTiles.push_back(&L.btnSquad);
        visibleTiles.push_back(&L.btnStoryArchive);
        visibleTiles.push_back(&L.btnExit);

        int numRows = std::max(1, ((int)visibleTiles.size() + 2) / 3);
        float hudY = L.topBarH + 8.0f * scale;
        float hudH = 54.0f * scale;
        float dockTopY = hudY + hudH + 8.0f * scale;
        float availH = (float)screenH - dockTopY - 16.0f * scale;
        float dockX = 24.0f * scale;
        float dockMaxW = std::min(340.0f * scale, (float)screenW * 0.38f);
        float pad = 11.0f * scale;
        float gap = 8.0f * scale;
        float headerH = 32.0f * scale;
        float footerH = 22.0f * scale;
        float topGap = 10.0f * scale;
        float sqFromW = (dockMaxW - pad * 2.0f - gap * 2.0f) / 3.0f;
        float sqFromH = (availH - headerH - topGap - footerH - pad - gap * 4.0f) / 5.0f;
        float sq = std::max(54.0f * scale, std::floor(std::min(sqFromW, sqFromH)));
        float dockW = pad * 2.0f + sq * 3.0f + gap * 2.0f;
        float dockH = headerH + topGap + sq * (float)numRows + gap * (float)(numRows - 1) + footerH + pad;
        float dockY = dockTopY + std::max(0.0f, (availH - dockH) * 0.45f);
        L.citadelHudBox = { dockX, hudY, dockW, hudH };
        L.dockBox = { dockX, dockY, dockW, dockH };

        auto gridSq = [&](int col, int row) -> MenuRect {
            return {
                dockX + pad + (float)col * (sq + gap),
                dockY + headerH + topGap + (float)row * (sq + gap),
                sq,
                sq
            };
        };

        for (size_t i = 0; i < visibleTiles.size(); i++) {
            *visibleTiles[i] = gridSq((int)(i % 3), (int)(i / 3));
        }

        // Right Side: Clean Utility Cluster (MAIL, UPDATES, DAILY, CO-OP) + RECRUIT Banner (Tier List card removed!)
        float rightW = std::min(380.0f * scale, (float)screenW - (dockX + dockW + 36.0f * scale));
        float rightX = (float)screenW - rightW - 24.0f * scale;
        float recH = 54.0f * scale;
        L.btnRecruit   = { rightX, (float)screenH - recH - 22.0f * scale, rightW, recH };
        float rGap = 8.0f * scale;
        float rSq = std::max(54.0f * scale, std::floor((rightW - 3.0f * rGap) / 4.0f));
        float utilY = L.btnRecruit.y - rSq - 10.0f * scale;
        L.btnMail      = { rightX + 0.0f * (rSq + rGap), utilY, rSq, rSq };
        L.btnPatchTile = { rightX + 1.0f * (rSq + rGap), utilY, rSq, rSq };
        L.btnCheckIn   = { rightX + 2.0f * (rSq + rGap), utilY, rSq, rSq };
        L.btnCoop      = { rightX + 3.0f * (rSq + rGap), utilY, rSq, rSq };
        L.intelBox     = { 0.0f, 0.0f, 0.0f, 0.0f };
        L.intelCta     = { 0.0f, 0.0f, 0.0f, 0.0f };
        return L;
    }

    bool consumeAudioSettingsChanged() {
        if (!audioSettingsDirty) return false;
        audioSettingsDirty = false;
        return true;
    }

    static void getSettingsModalRect(int screenW, int screenH, float scale, float& mx0, float& my0, float& mw, float& mh) {
        mw = std::min(680.0f * scale, (float)screenW - 30.0f);
        mh = std::min(568.0f * scale, (float)screenH - 24.0f);
        mx0 = (screenW - mw) * 0.5f;
        my0 = (screenH - mh) * 0.5f;
    }

    void updateSliderFromMouse(int sliderIdx, int mouseX, float mx0, float mw, float scale) {
        float trackX = mx0 + 210.0f * scale;
        float trackW = mw - 300.0f * scale;
        float pct = std::clamp(((float)mouseX - trackX) / std::max(1.0f, trackW), 0.0f, 1.0f);
        if (sliderIdx == 0) masterVol = pct;
        else if (sliderIdx == 1) bgmVol = pct;
        else if (sliderIdx == 2) sfxVol = pct;
        audioSettingsDirty = true;
    }

    void handleMouseWheel(short delta, const UpgradeManager* upgrades = nullptr, int screenW = 1280, int screenH = 720) {
        if (showLoadoutModal) {
            loadoutScroll = std::max(0, loadoutScroll + (delta < 0 ? 1 : -1));
            return;
        }
        if (showAchieveModal) {
            achieveScroll = std::clamp(achieveScroll + (delta < 0 ? 1 : -1), 0, std::max(0, UpgradeManager::ACHIEVEMENT_COUNT - 6));
            return;
        }
        if (showMainQuestModal) {
            mainQuestScroll = std::clamp(mainQuestScroll + (delta < 0 ? 1 : -1), 0, std::max(0, UpgradeManager::MAIN_QUEST_COUNT - 6));
            return;
        }
        if (showLevelRewardModal) {
            levelRewardScroll = std::clamp(levelRewardScroll + (delta < 0 ? 1 : -1), 0, std::max(0, UpgradeManager::MAX_CITADEL_LEVEL - 8));
            return;
        }
        if (!showChangelog) return;
        changelogScrollY = std::clamp(changelogScrollY - (float)delta * 0.45f, 0.0f, maxChangelogScrollY);
    }

    static std::string getLoadoutUnitName(UnitType t) {
        if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(t)) return osp->fullName;
        if (const ExtraTroopSpec* esp = GetExtraTroopSpec(t)) return esp->unitName;
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) return usp->fullTitle;
        if (IsSubMaidenUnit(t)) return "Maiden #" + std::to_string(static_cast<int>(t) - static_cast<int>(UnitType::SubMaiden01) + 1);
        switch (t) {
            case UnitType::HeroEmpressXuanYu:  return "Empress Xuan Yu";
            case UnitType::HeroSirGalahad:     return "Sir Galahad";
            case UnitType::HeroLadyZephyr:     return "Lady Zephyr";
            case UnitType::HeroCaptainLyra:    return "Captain Lyra";
            case UnitType::HeroGrimIronbeard:  return "Grim Ironbeard";
            case UnitType::HeroLordDave:       return "Lord Aldric";
            case UnitType::HeroChronoTraveler: return "Chrono Nene";
            case UnitType::HeroYume:           return "Yume";
            case UnitType::Knight:             return "Kingdom Knight";
            case UnitType::HeavyKnight:        return "Heavy Tower Knight";
            case UnitType::Crossbowman:        return "Royal Arbalestier";
            case UnitType::IceMage:            return "Frost Archmage";
            case UnitType::Paladin:            return "Crusader Paladin";
            case UnitType::Pyromancer:         return "Pyromancer Mage";
            case UnitType::Assassin:           return "Shadow Assassin";
            case UnitType::MountedKnight:      return "Royal Cavalry";
            case UnitType::StandardBearer:     return "Royal Bannerman";
            case UnitType::SkyRider:           return "Sky Griffin Rider";
            case UnitType::Halberdier:         return "Imperial Halberdier";
            case UnitType::TempestMage:        return "Tempest Archmage";
            case UnitType::Shieldbreaker:      return "Shieldbreaker";
            case UnitType::SunCleric:          return "Sunfire Cleric";
            case UnitType::Ballista:           return "Repeater Ballista";
            case UnitType::SentinelWarden:     return "Sentinel Warden";
            case UnitType::Valkyrie:           return "Winged Valkyrie";
            case UnitType::Priest:             return "Holy Light Priest";
            case UnitType::BattleMedic:        return "Combat Medic";
            case UnitType::ShieldSmith:        return "Runesmith";
            case UnitType::WarDrummer:         return "War Drummer";
            case UnitType::AegisKnight:        return "Aegis Guardian";
            case UnitType::Alchemist:          return "Grand Alchemist";
            case UnitType::Bannerman:          return "March Herald";
            case UnitType::Chaplain:           return "Exorcist Chaplain";
            case UnitType::SupplyQuartermaster:return "Quartermaster";
            case UnitType::SupportThrower:     return "Holy Grenadier";
            case UnitType::Miner:              return "Gold Ore Miner";
            case UnitType::GoldCaravan:        return "Gold Caravan";
            case UnitType::TreasuryMint:       return "Royal Mint";
            case UnitType::ArcaneAirship:      return "Arcane Airship";
            case UnitType::ColossusCyclops:    return "Colossus Cyclops";
            case UnitType::ExplosiveBarrel:    return "Explosive Barrel";
            case UnitType::Cannonball:         return "Siege Cannon";
            default: return "Unit #" + std::to_string(static_cast<int>(t));
        }
    }

    static const std::vector<UnitType>& getLoadoutCandidatesRef(const UpgradeManager& upgrades, int tab) {
        static uint64_t s_cachedSig[2] = { 0, 0 };
        static std::vector<UnitType> s_cachedVec[2];
        int tIdx = (tab == 0) ? 0 : 1;
        uint64_t sig = upgrades.getLoadoutStateSignature();
        if (s_cachedSig[tIdx] == sig) {
            return s_cachedVec[tIdx];
        }
        std::vector<UnitType> out;
        out.reserve(tIdx == 0 ? 16 : 256);
        for (int i = 0; i < UpgradeManager::UNIT_SLOT_CAP; i++) {
            UnitType ut = static_cast<UnitType>(i);
            if (!upgrades.isSupportUnlocked(ut)) continue;
            if (tIdx == 0) {
                if (IsGeneralUnitType(ut)) out.push_back(ut);
            } else {
                if (UpgradeManager::isPlayableSoldierLoadoutCandidate(ut)) out.push_back(ut);
            }
        }
        std::sort(out.begin(), out.end(), [&](UnitType a, UnitType b) {
            bool inA = upgrades.isUnitInBattleLoadout(a);
            bool inB = upgrades.isUnitInBattleLoadout(b);
            if (inA != inB) return inA;
            int ta = static_cast<int>(GetUnitTierRank(a));
            int tb = static_cast<int>(GetUnitTierRank(b));
            if (ta != tb) return ta > tb;
            int sa = UpgradeManager::getTroopUnlockStage(a);
            int sb = UpgradeManager::getTroopUnlockStage(b);
            if (sa != sb) return sa > sb;
            return static_cast<int>(a) < static_cast<int>(b);
        });
        s_cachedSig[tIdx] = sig;
        s_cachedVec[tIdx] = std::move(out);
        return s_cachedVec[tIdx];
    }

    static std::vector<UnitType> getLoadoutCandidates(const UpgradeManager& upgrades, int tab) {
        return getLoadoutCandidatesRef(upgrades, tab);
    }

    void handleMouseMove(int mouseX, int mouseY, int screenW, int screenH, const UpgradeManager* upgrades = nullptr) {
        hoverMouseX = mouseX;
        hoverMouseY = mouseY;
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);
        if (showSettings && activeVolSlider >= 0) {
            float mx0, my0, mw, mh;
            getSettingsModalRect(screenW, screenH, scale, mx0, my0, mw, mh);
            updateSliderFromMouse(activeVolSlider, mouseX, mx0, mw, scale);
            return;
        }
        if (!showChangelog || !isDraggingScrollbar) {
            if (!showChangelog && !showSettings && !showEndlessDiffModal && !showFarmModal && !showMailModal && !showCheckInModal && !showLoadoutModal && !showDailyModal && !showAchieveModal && !showMainQuestModal && !showLevelRewardModal) {
                DashboardLayout L = computeDashboardLayout(screenW, screenH, scale, upgrades);
                uint32_t hk = 0;
                if (L.patchBtn.contains(mouseX, mouseY) || L.btnPatchTile.contains(mouseX, mouseY)) hk = 101;
                else if (L.muteBtn.contains(mouseX, mouseY)) hk = 102;
                else if (L.btnDailyQuests.contains(mouseX, mouseY)) hk = 124;
                else if (L.btnAchievements.contains(mouseX, mouseY)) hk = 125;
                else if (L.btnMainQuests.contains(mouseX, mouseY)) hk = 126;
                else if (L.btnLevelRewards.contains(mouseX, mouseY)) hk = 129;
                else if (L.citadelHudBox.contains(mouseX, mouseY)) hk = 128;
                else if (L.btnStoryArchive.contains(mouseX, mouseY)) hk = 127;
                else if (hasResumeBattle && L.resumeBtn.contains(mouseX, mouseY)) hk = 103;
                else if (L.btnCampaign.contains(mouseX, mouseY)) hk = 104;
                else if (L.btnFarmHub.contains(mouseX, mouseY)) hk = 122;
                else if (L.btnEndless.contains(mouseX, mouseY)) hk = 105;
                else if (L.btnMinigames.contains(mouseX, mouseY)) hk = 106;
                else if (L.btnArmory.contains(mouseX, mouseY)) hk = 107;
                else if (L.btnCasino.contains(mouseX, mouseY)) hk = 109;
                else if (L.btnCodex.contains(mouseX, mouseY)) hk = 110;
                else if (L.btnTierList.contains(mouseX, mouseY)) hk = 111;
                else if (L.btnEquipGear.contains(mouseX, mouseY)) hk = 112;
                else if (L.btnSettings.contains(mouseX, mouseY)) hk = 113;
                else if (L.btnSquad.contains(mouseX, mouseY)) hk = 123;
                else if (L.btnExit.contains(mouseX, mouseY)) hk = 114;
                else if (L.btnLogout.contains(mouseX, mouseY)) hk = 119;
                else if (L.btnCoop.contains(mouseX, mouseY)) hk = 115;
                else if (L.btnGearVault.contains(mouseX, mouseY)) hk = 120;
                else if (L.btnHeroBuild.contains(mouseX, mouseY)) hk = 121;
                else if (L.btnMail.contains(mouseX, mouseY)) hk = 116;
                else if (L.btnCheckIn.contains(mouseX, mouseY)) hk = 117;
                else if (L.btnRecruit.contains(mouseX, mouseY)) hk = 118;
                UIRenderer::notifyHover(hk);
            }
            return;
        }
        float modalH = std::min(620.0f * scale, (float)screenH - 30.0f);
        float trackH = modalH - 160.0f * scale;
        float dy = (float)mouseY - dragStartY;
        float scrollPct = (trackH > 0) ? (dy / trackH) : 0.0f;
        changelogScrollY = std::clamp(dragStartScroll + scrollPct * maxChangelogScrollY, 0.0f, maxChangelogScrollY);
    }

    void handleMouseUp(const UpgradeManager* upgrades = nullptr) {
        (void)upgrades;
        isDraggingScrollbar = false;
        activeVolSlider = -1;
    }

    MenuAction handleMouseClick(int mouseX, int mouseY, int screenW, int screenH, UpgradeManager* upgrades = nullptr) {
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);

        // Modal 1: Top-Right Daily Quests (Separated from Achievements)
        if (showDailyModal && upgrades) {
            upgrades->syncDailyQuestRollover();
            float mw = std::min(780.0f * scale, (float)screenW - 32.0f);
            float mh = std::min(530.0f * scale, (float)screenH - 28.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showDailyModal = false;
                return MenuAction::None;
            }
            float tabY = my0 + 58.0f * scale, tabH = 34.0f * scale;
            float allW = 160.0f * scale, allX = mx0 + mw - 20.0f * scale - allW;
            if (mouseY >= tabY && mouseY <= tabY + tabH && mouseX >= allX && mouseX <= allX + allW) {
                int cnt = 0;
                uint64_t got = upgrades->claimAllDailyQuests(cnt);
                questModalMsg = (cnt > 0)
                    ? ("CLAIMED +" + std::to_string(got) + " ASTRAL STONES (" + std::to_string(cnt) + " DAILY QUESTS)!")
                    : "NO DAILY QUEST REWARDS READY YET!";
                return MenuAction::None;
            }
            float listX = mx0 + 20.0f * scale, listY = my0 + 102.0f * scale;
            float listW = mw - 40.0f * scale;
            float rowH = 58.0f * scale, rowGap = 6.0f * scale;
            float claimW = 112.0f * scale, claimH = 34.0f * scale;
            for (int i = 0; i < UpgradeManager::DAILY_QUEST_COUNT; i++) {
                float ry = listY + (float)i * (rowH + rowGap);
                float cx = listX + listW - claimW - 12.0f * scale;
                float cy = ry + (rowH - claimH) * 0.5f;
                if (mouseX >= cx && mouseX <= cx + claimW && mouseY >= cy && mouseY <= cy + claimH) {
                    if (upgrades->claimDailyQuest(i)) {
                        questModalMsg = "CLAIMED +" + std::to_string(UpgradeManager::getDailyQuestDefs()[i].stoneReward) + " ASTRAL STONES!";
                    } else if (upgrades->isDailyQuestClaimed(i)) {
                        questModalMsg = "DAILY QUEST ALREADY CLAIMED TODAY!";
                    } else {
                        questModalMsg = "COMPLETE OBJECTIVE FIRST TO CLAIM ASTRAL STONES!";
                    }
                    return MenuAction::None;
                }
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showDailyModal = false;
            }
            return MenuAction::None;
        }

        // Modal 2: Top-Right Achievements (Separated, 40 Milestones)
        if (showAchieveModal && upgrades) {
            float mw = std::min(840.0f * scale, (float)screenW - 32.0f);
            float mh = std::min(590.0f * scale, (float)screenH - 28.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showAchieveModal = false;
                return MenuAction::None;
            }
            float listY = my0 + 104.0f * scale, listH = mh - 148.0f * scale;
            float rowH = 62.0f * scale, rowGap = 7.0f * scale;
            int visRows = std::max(1, (int)(listH / (rowH + rowGap)));
            int totRows = UpgradeManager::ACHIEVEMENT_COUNT;
            int maxSc = std::max(0, totRows - visRows);

            float tabY = my0 + 58.0f * scale, tabH = 34.0f * scale;
            if (mouseY >= tabY && mouseY <= tabY + tabH) {
                if (mouseX >= mx0 + 20.0f * scale && mouseX <= mx0 + 112.0f * scale) {
                    achieveScroll = std::max(0, achieveScroll - visRows);
                    return MenuAction::None;
                }
                if (mouseX >= mx0 + 120.0f * scale && mouseX <= mx0 + 212.0f * scale) {
                    achieveScroll = std::min(maxSc, achieveScroll + visRows);
                    return MenuAction::None;
                }
                float allW = 160.0f * scale, allX = mx0 + mw - 20.0f * scale - allW;
                if (mouseX >= allX && mouseX <= allX + allW) {
                    int cnt = 0;
                    uint64_t got = upgrades->claimAllAchievements(cnt);
                    questModalMsg = (cnt > 0)
                        ? ("CLAIMED +" + std::to_string(got) + " ASTRAL STONES (" + std::to_string(cnt) + " ACHIEVEMENTS)!")
                        : "NO ACHIEVEMENT REWARDS READY YET!";
                    return MenuAction::None;
                }
            }

            float listX = mx0 + 20.0f * scale, listW = mw - 40.0f * scale;
            int sc = std::clamp(achieveScroll, 0, maxSc);
            float claimW = 112.0f * scale, claimH = 34.0f * scale;
            for (int r = 0; r < visRows; r++) {
                int idx = sc + r;
                if (idx >= totRows) break;
                float ry = listY + (float)r * (rowH + rowGap);
                float cx = listX + listW - claimW - 12.0f * scale;
                float cy = ry + (rowH - claimH) * 0.5f;
                if (mouseX >= cx && mouseX <= cx + claimW && mouseY >= cy && mouseY <= cy + claimH) {
                    int claimedTier = 0;
                    uint64_t got = upgrades->claimAchievement(idx, &claimedTier);
                    if (got > 0ULL) {
                        questModalMsg = "CLAIMED " + std::string(UpgradeManager::getAchievementTierName(claimedTier))
                            + " ACHIEVEMENT: +" + std::to_string(got) + " ASTRAL STONES!";
                    } else if (upgrades->isAchievementClaimed(idx)) {
                        questModalMsg = "ALL 4 TIERS (BRONZE -> DIAMOND) CLAIMED!";
                    } else {
                        questModalMsg = "NEXT TIER TARGET NOT REACHED YET!";
                    }
                    return MenuAction::None;
                }
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showAchieveModal = false;
            }
            return MenuAction::None;
        }

        // Modal 3: Main Quests (24 Story Milestones — Separated from Level Rewards)
        if (showMainQuestModal && upgrades) {
            float mw = std::min(840.0f * scale, (float)screenW - 32.0f);
            float mh = std::min(590.0f * scale, (float)screenH - 28.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showMainQuestModal = false;
                return MenuAction::None;
            }
            float listX = mx0 + 20.0f * scale, listY = my0 + 104.0f * scale;
            float listW = mw - 40.0f * scale, listH = mh - 148.0f * scale;
            float rowH = 62.0f * scale, rowGap = 7.0f * scale;
            int visRows = std::max(1, (int)(listH / (rowH + rowGap)));
            int maxSc = std::max(0, UpgradeManager::MAIN_QUEST_COUNT - visRows);

            float tabY = my0 + 58.0f * scale, tabH = 34.0f * scale;
            if (mouseY >= tabY && mouseY <= tabY + tabH) {
                if (mouseX >= mx0 + 20.0f * scale && mouseX <= mx0 + 112.0f * scale) {
                    mainQuestScroll = std::max(0, mainQuestScroll - visRows);
                    return MenuAction::None;
                }
                if (mouseX >= mx0 + 120.0f * scale && mouseX <= mx0 + 212.0f * scale) {
                    mainQuestScroll = std::min(maxSc, mainQuestScroll + visRows);
                    return MenuAction::None;
                }
                float allW = 160.0f * scale, allX = mx0 + mw - 20.0f * scale - allW;
                if (mouseX >= allX && mouseX <= allX + allW) {
                    uint64_t gotExp = 0, gotStn = 0;
                    int cnt = upgrades->claimAllMainQuests(gotExp, gotStn);
                    questModalMsg = (cnt > 0)
                        ? ("MAIN QUESTS: +" + std::to_string(gotExp) + " CITADEL EXP & +" + std::to_string(gotStn) + " STONES!")
                        : "NO COMPLETED MAIN QUESTS READY!";
                    return MenuAction::None;
                }
            }

            int sc = std::clamp(mainQuestScroll, 0, maxSc);
            float claimW = 112.0f * scale, claimH = 34.0f * scale;
            for (int r = 0; r < visRows; r++) {
                int idx = sc + r;
                if (idx >= UpgradeManager::MAIN_QUEST_COUNT) break;
                float ry = listY + (float)r * (rowH + rowGap);
                float cx = listX + listW - claimW - 12.0f * scale;
                float cy = ry + (rowH - claimH) * 0.5f;
                if (mouseX >= cx && mouseX <= cx + claimW && mouseY >= cy && mouseY <= cy + claimH) {
                    int lvs = 0;
                    if (upgrades->claimMainQuest(idx, &lvs)) {
                        const auto& def = UpgradeManager::getMainQuestDefs()[idx];
                        questModalMsg = "MAIN QUEST CLEAR: +" + std::to_string(def.citadelExpReward) + " CITADEL EXP, +"
                            + std::to_string(def.stoneReward) + " STONES" + (lvs > 0 ? (" (+" + std::to_string(lvs) + " LV!)") : "!");
                    } else if (upgrades->isMainQuestClaimed(idx)) {
                        questModalMsg = "MAIN QUEST ALREADY CLAIMED!";
                    } else {
                        questModalMsg = "COMPLETE MAIN QUEST OBJECTIVE FIRST!";
                    }
                    return MenuAction::None;
                }
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showMainQuestModal = false;
            }
            return MenuAction::None;
        }

        // Modal 4: Citadel Level Rewards (Lv.1..2000 — Separated from Main Quests)
        if (showLevelRewardModal && upgrades) {
            float mw = std::min(860.0f * scale, (float)screenW - 32.0f);
            float mh = std::min(600.0f * scale, (float)screenH - 28.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showLevelRewardModal = false;
                return MenuAction::None;
            }

            float listX = mx0 + 20.0f * scale, listY = my0 + 110.0f * scale;
            float listW = mw - 40.0f * scale, listH = mh - 152.0f * scale;
            float btnY = listY + listH - 46.0f * scale, btnH = 38.0f * scale;
            float nxtW = 240.0f * scale, allLvW = 260.0f * scale;
            float upW = 72.0f * scale;
            float scUpX = listX + listW - upW * 2.0f - 8.0f * scale;
            float scDnX = listX + listW - upW;
            if (mouseY >= btnY && mouseY <= btnY + btnH) {
                if (mouseX >= listX && mouseX <= listX + nxtW) {
                    UpgradeManager::CitadelLevelReward rew{};
                    if (upgrades->claimNextCitadelLevelReward(rew)) {
                        questModalMsg = "CLAIMED LV." + std::to_string(upgrades->citadelRewardClaimedUpTo)
                            + ": +" + std::to_string(rew.astralStones) + " STONES & +" + formatCurrency(rew.coins) + "C!";
                    } else {
                        questModalMsg = "NO UNCLAIMED CITADEL LEVEL REWARD READY!";
                    }
                    return MenuAction::None;
                }
                if (mouseX >= listX + nxtW + 14.0f * scale && mouseX <= listX + nxtW + 14.0f * scale + allLvW) {
                    uint64_t oStn = 0; int64_t oCoins = 0; uint32_t oPass = 0, oTkt = 0;
                    int cnt = upgrades->claimAllCitadelLevelRewards(oStn, oCoins, oPass, oTkt);
                    questModalMsg = (cnt > 0)
                        ? ("CLAIMED " + std::to_string(cnt) + " LEVELS: +" + std::to_string(oStn) + " STONES, +" + formatCurrency(oCoins) + "C!")
                        : "NO UNCLAIMED CITADEL LEVEL REWARDS READY!";
                    return MenuAction::None;
                }
                if (mouseX >= scUpX && mouseX <= scUpX + upW) {
                    levelRewardScroll = std::max(0, levelRewardScroll - 5);
                    return MenuAction::None;
                }
                if (mouseX >= scDnX && mouseX <= scDnX + upW) {
                    levelRewardScroll = std::min(std::max(0, UpgradeManager::MAX_CITADEL_LEVEL - 8), levelRewardScroll + 5);
                    return MenuAction::None;
                }
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showLevelRewardModal = false;
            }
            return MenuAction::None;
        }

        // Modal: Battle Squad Loadout (5 Generals + 25 Soldiers)
        if (showLoadoutModal && upgrades) {
            float mw = std::min(880.0f * scale, (float)screenW - 32.0f);
            float mh = std::min(620.0f * scale, (float)screenH - 24.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 9.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showLoadoutModal = false;
                return MenuAction::None;
            }
            float tabY = my0 + 56.0f * scale, tabH = 34.0f * scale;
            float tabW = 190.0f * scale;
            if (mouseY >= tabY && mouseY <= tabY + tabH) {
                if (mouseX >= mx0 + 18.0f * scale && mouseX <= mx0 + 18.0f * scale + tabW) {
                    loadoutTab = 0; loadoutScroll = 0; loadoutToast.clear();
                    return MenuAction::None;
                }
                if (mouseX >= mx0 + 216.0f * scale && mouseX <= mx0 + 216.0f * scale + tabW) {
                    loadoutTab = 1; loadoutScroll = 0; loadoutToast.clear();
                    return MenuAction::None;
                }
                float autoW = 148.0f * scale, clrW = 112.0f * scale;
                float clrX = mx0 + mw - 18.0f * scale - clrW;
                float autoX = clrX - 8.0f * scale - autoW;
                if (mouseX >= autoX && mouseX <= autoX + autoW) {
                    upgrades->autoFillBestBattleLoadout(true);
                    loadoutToast = "AUTO-SELECTED BEST 5 GENERALS + 25 SOLDIERS!";
                    return MenuAction::None;
                }
                if (mouseX >= clrX && mouseX <= clrX + clrW) {
                    upgrades->clearBattleLoadout();
                    loadoutToast = "CLEARED SQUAD LOADOUT (0 SELECTED)";
                    return MenuAction::None;
                }
            }

            const auto& items = getLoadoutCandidatesRef(*upgrades, loadoutTab);
            float gridX = mx0 + 18.0f * scale, gridY = my0 + 100.0f * scale;
            float gridW = mw - 36.0f * scale, gridH = mh - 144.0f * scale;
            int cols = 4;
            float gap = 8.0f * scale;
            float cw = (gridW - 3.0f * gap) / (float)cols;
            float ch = 66.0f * scale;
            int visRows = std::max(1, (int)(gridH / (ch + gap)));
            int totalRows = std::max(1, ((int)items.size() + cols - 1) / cols);
            loadoutScroll = std::clamp(loadoutScroll, 0, std::max(0, totalRows - visRows));

            for (int r = 0; r < visRows; r++) {
                int rr = loadoutScroll + r;
                if (rr >= totalRows) break;
                for (int c = 0; c < cols; c++) {
                    int idx = rr * cols + c;
                    if (idx >= (int)items.size()) break;
                    float cx = gridX + (float)c * (cw + gap);
                    float cy = gridY + (float)r * (ch + gap);
                    if (mouseX >= cx && mouseX <= cx + cw && mouseY >= cy && mouseY <= cy + ch) {
                        UnitType ut = items[idx];
                        if (upgrades->toggleBattleLoadoutUnit(ut)) {
                            loadoutToast = upgrades->isUnitInBattleLoadout(ut) ? "ADDED TO BATTLE SQUAD!" : "REMOVED FROM BATTLE SQUAD";
                        } else {
                            loadoutToast = IsGeneralUnitType(ut) ? "MAX 5 GENERALS REACHED!" : "MAX 25 SOLDIERS REACHED!";
                        }
                        return MenuAction::None;
                    }
                }
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showLoadoutModal = false;
            }
            return MenuAction::None;
        }

        // Modal: Royal Mailbox
        if (showMailModal && upgrades) {
            float mw = std::min(780.0f * scale, (float)screenW - 40.0f);
            float mh = std::min(480.0f * scale, (float)screenH - 40.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showMailModal = false;
                return MenuAction::None;
            }

            const auto& mails = UpgradeManager::getMailboxEntries();
            float listX = mx0 + 18.0f * scale, listW = 285.0f * scale, startY = my0 + 66.0f * scale;
            float rowH = 56.0f * scale, rowGap = 7.0f * scale;
            for (int i = 0; i < (int)mails.size(); i++) {
                float ry = startY + (float)i * (rowH + rowGap);
                if (mouseX >= listX && mouseX <= listX + listW && mouseY >= ry && mouseY <= ry + rowH) {
                    mailSelectedIdx = i;
                    mailStatusMsg.clear();
                    return MenuAction::None;
                }
            }

            float rightX = listX + listW + 16.0f * scale;
            float rightW = mw - (rightX - mx0) - 18.0f * scale;
            float bH = 38.0f * scale, bY = my0 + mh - 56.0f * scale;
            float bW = (rightW - 12.0f * scale) * 0.5f;
            if (mouseX >= rightX && mouseX <= rightX + bW && mouseY >= bY && mouseY <= bY + bH) {
                if (upgrades->claimMail(mailSelectedIdx)) {
                    mailStatusMsg = "CLAIMED +" + formatCurrency(mails[mailSelectedIdx].coinReward) + " COINS!";
                } else {
                    mailStatusMsg = "ALREADY CLAIMED!";
                }
                return MenuAction::None;
            }
            if (mouseX >= rightX + bW + 12.0f * scale && mouseX <= rightX + rightW && mouseY >= bY && mouseY <= bY + bH) {
                int got = upgrades->claimAllMails();
                mailStatusMsg = (got > 0) ? ("CLAIMED ALL! +" + formatCurrency(got) + " COINS!") : "ALL MAILS ALREADY CLAIMED!";
                return MenuAction::None;
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showMailModal = false;
            }
            return MenuAction::None;
        }

        // Modal: 7-Day Daily Check-In (1,000,000 Gold / Day)
        if (showCheckInModal && upgrades) {
            upgrades->syncDailyCheckInRollover();
            float mw = std::min(840.0f * scale, (float)screenW - 40.0f);
            float mh = std::min(430.0f * scale, (float)screenH - 40.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showCheckInModal = false;
                return MenuAction::None;
            }

            float gridX = mx0 + 22.0f * scale, gridW = mw - 44.0f * scale;
            float gap = 8.0f * scale;
            float cW = (gridW - 6.0f * gap) / 7.0f;
            float cY = my0 + 96.0f * scale, cH = 215.0f * scale;
            for (int d = 0; d < 7; d++) {
                float cx = gridX + (float)d * (cW + gap);
                if (mouseX >= cx && mouseX <= cx + cW && mouseY >= cY && mouseY <= cY + cH) {
                    if (upgrades->claimCheckInDay(d)) {
                        checkInStatusMsg = "DAY " + std::to_string(d + 1) + " CLAIMED: +1M COINS!";
                    } else if (upgrades->isCheckInClaimed(d)) {
                        checkInStatusMsg = "DAY " + std::to_string(d + 1) + " ALREADY CLAIMED!";
                    } else {
                        checkInStatusMsg = "DAY " + std::to_string(d + 1) + " LOCKED YET! USE [UNLOCK NEXT DAY] TO TEST.";
                    }
                    return MenuAction::None;
                }
            }

            float bY = my0 + mh - 54.0f * scale, bH = 36.0f * scale;
            float btn1X = mx0 + 22.0f * scale, btn1W = 240.0f * scale;
            float btn2X = btn1X + btn1W + 12.0f * scale, btn2W = 260.0f * scale;
            if (mouseX >= btn1X && mouseX <= btn1X + btn1W && mouseY >= bY && mouseY <= bY + bH) {
                int claimedCnt = 0;
                for (int d = 0; d < 7; d++) {
                    if (upgrades->claimCheckInDay(d)) claimedCnt++;
                }
                checkInStatusMsg = (claimedCnt > 0)
                    ? ("CLAIMED " + std::to_string(claimedCnt) + " DAY(S): +" + formatCurrency((int64_t)claimedCnt * 1000000LL) + " COINS!")
                    : "NO UNCLAIMED UNLOCKED DAYS AVAILABLE!";
                return MenuAction::None;
            }
            if (mouseX >= btn2X && mouseX <= btn2X + btn2W && mouseY >= bY && mouseY <= bY + bH) {
                upgrades->devUnlockNextCheckInDay();
                checkInStatusMsg = "TEST UNLOCKED -> UP TO DAY " + std::to_string(upgrades->checkInUnlockedDays) + " READY TO CLAIM!";
                return MenuAction::None;
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showCheckInModal = false;
            }
            return MenuAction::None;
        }

        // If Endless Difficulty Selection Modal is currently open, handle interactions
        if (showEndlessDiffModal) {
            float mw = std::min(620.0f * scale, (float)screenW - 40.0f);
            float mh = std::min(430.0f * scale, (float)screenH - 40.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale;
            float closeY = my0 + 10.0f * scale;
            float closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showEndlessDiffModal = false;
                return MenuAction::None;
            }

            // 5 Difficulty rows inside modal
            float rowX = mx0 + 26.0f * scale;
            float rowW = mw - 52.0f * scale;
            float startY = my0 + 98.0f * scale;
            float rowH = 44.0f * scale;
            float rowGap = 7.0f * scale;
            for (int i = 0; i < 5; i++) {
                float ry = startY + (float)i * (rowH + rowGap);
                if (mouseX >= rowX && mouseX <= rowX + rowW && mouseY >= ry && mouseY <= ry + rowH) {
                    selectedDifficulty = static_cast<GameDifficulty>(i);
                    return MenuAction::DifficultyChanged;
                }
            }

            float btnY = my0 + mh - 56.0f * scale;
            float btnH = 38.0f * scale;
            float halfW = (rowW - 14.0f * scale) * 0.5f;
            if (mouseX >= rowX && mouseX <= rowX + halfW && mouseY >= btnY && mouseY <= btnY + btnH) {
                showEndlessDiffModal = false;
                return MenuAction::None;
            }
            float goX = rowX + halfW + 14.0f * scale;
            if (mouseX >= goX && mouseX <= goX + halfW && mouseY >= btnY && mouseY <= btnY + btnH) {
                showEndlessDiffModal = false;
                return MenuAction::StartEndlessMode;
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showEndlessDiffModal = false;
            }
            return MenuAction::None;
        }

        // Modal: Upgraded Resource Stage & 12-Boss Raid Hub (No Auto Farm!)
        if (showFarmModal) {
            if (upgrades) {
                upgrades->syncFarmStamina();
                upgrades->syncRaidQuotaRollover();
            }
            float mw = std::min(1040.0f * scale, (float)screenW - 24.0f);
            float mh = std::min(696.0f * scale, (float)screenH - 16.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;
            float innerX = mx0 + 22.0f * scale;
            float innerW = mw - 44.0f * scale;

            float closeX = mx0 + mw - 40.0f * scale, closeY = my0 + 7.0f * scale, closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showFarmModal = false;
                return MenuAction::None;
            }

            // 0. Mode Switcher: [RESOURCE STAGE] | [RAID]
            float modeY = my0 + 50.0f * scale, modeH = 38.0f * scale;
            float modeW = (innerW - 10.0f * scale) * 0.5f;
            if (mouseY >= modeY && mouseY <= modeY + modeH) {
                if (mouseX >= innerX && mouseX <= innerX + modeW) {
                    farmHubMode = 0;
                    if (selectedFarmDomain == FarmDomainType::Boss) selectedFarmDomain = FarmDomainType::Gold;
                    farmModalMsg.clear();
                    return MenuAction::None;
                }
                if (mouseX >= innerX + modeW + 10.0f * scale && mouseX <= innerX + modeW * 2.0f + 10.0f * scale) {
                    farmHubMode = 1;
                    selectedFarmDomain = FarmDomainType::Boss;
                    int effRem = upgrades ? std::max(1, std::min(7, upgrades->getRaidEffectiveRemaining())) : 7;
                    selectedFarmMult = std::clamp(selectedFarmMult, 1, effRem);
                    farmModalMsg.clear();
                    return MenuAction::None;
                }
            }

            // 1. Stamina Bar + Extract Reserve button
            float stBarY = modeY + modeH + 6.0f * scale, stBarH = 32.0f * scale;
            float extW = 166.0f * scale, extH = 24.0f * scale;
            float extX = innerX + innerW - extW - 6.0f * scale;
            float extY = stBarY + 4.0f * scale;
            if (upgrades && mouseX >= extX && mouseX <= extX + extW && mouseY >= extY && mouseY <= extY + extH) {
                int maxSt = upgrades->getMaxFarmStamina();
                int moved = upgrades->transferReserveStamina(maxSt);
                farmModalMsgOk = (moved > 0);
                farmModalMsg = (moved > 0)
                    ? ("EXTRACTED +" + std::to_string(moved) + " STAMINA FROM RESERVE!")
                    : ((upgrades->farmStamina >= maxSt) ? ("PRIMARY STAMINA ALREADY FULL (" + std::to_string(maxSt) + ")!") : "RESERVE STORAGE EMPTY!");
                return MenuAction::None;
            }

            float btnY = my0 + mh - 44.0f * scale, btnH = 36.0f * scale;
            float cancelW = innerW * 0.24f;
            float goX = innerX + cancelW + 12.0f * scale;
            float goW = innerW - cancelW - 12.0f * scale;

            if (farmHubMode == 0) {
                // --- RESOURCE STAGE MODE (Gold / EXP / Forge) ---
                if (selectedFarmDomain == FarmDomainType::Boss) selectedFarmDomain = FarmDomainType::Gold;
                float tabY = stBarY + stBarH + 8.0f * scale, tabH = 48.0f * scale;
                float tabW = (innerW - 16.0f * scale) / 3.0f;
                for (int d = 0; d < 3; d++) {
                    float tx = innerX + (float)d * (tabW + 8.0f * scale);
                    if (mouseX >= tx && mouseX <= tx + tabW && mouseY >= tabY && mouseY <= tabY + tabH) {
                        selectedFarmDomain = static_cast<FarmDomainType>(d);
                        farmModalMsg.clear();
                        return MenuAction::None;
                    }
                }

                float tTopY = tabY + tabH + 22.0f * scale;
                float tGap = 7.0f * scale;
                float tW = (innerW - 4.0f * tGap) / 5.0f;
                float tH = 40.0f * scale;
                for (int t = 0; t < 10; t++) {
                    int col = t % 5, row = t / 5;
                    float bx = innerX + (float)col * (tW + tGap);
                    float by = tTopY + (float)row * (tH + tGap);
                    if (mouseX >= bx && mouseX <= bx + tW && mouseY >= by && mouseY <= by + tH) {
                        selectedFarmTier = t + 1;
                        farmModalMsg.clear();
                        return MenuAction::None;
                    }
                }

                float mTopY = tTopY + 2.0f * (tH + tGap) + 22.0f * scale;
                float mGap = 5.0f * scale;
                float mW = (innerW - 9.0f * mGap) / 10.0f;
                float mH = 26.0f * scale;
                for (int m = 0; m < 10; m++) {
                    float mxBtn = innerX + (float)m * (mW + mGap);
                    if (mouseX >= mxBtn && mouseX <= mxBtn + mW && mouseY >= mTopY && mouseY <= mTopY + mH) {
                        selectedFarmMult = m + 1;
                        farmModalMsg.clear();
                        return MenuAction::None;
                    }
                }

                float dTopY = mTopY + mH + 22.0f * scale;
                float dGap = 7.0f * scale;
                float dW = (innerW - 4.0f * dGap) / 5.0f;
                float dH = 48.0f * scale;
                for (int i = 0; i < 5; i++) {
                    float dx = innerX + (float)i * (dW + dGap);
                    if (mouseX >= dx && mouseX <= dx + dW && mouseY >= dTopY && mouseY <= dTopY + dH) {
                        selectedDifficulty = static_cast<GameDifficulty>(i);
                        return MenuAction::DifficultyChanged;
                    }
                }
            } else {
                // --- RAID MODE (12 Multi-Headed 4-Armed Bosses, 7/wk & 30/mo Quota) ---
                selectedFarmDomain = FarmDomainType::Boss;
                float qY = stBarY + stBarH + 6.0f * scale, qH = 36.0f * scale;
                float bodyY = qY + qH + 8.0f * scale;
                float ctrlH = 74.0f * scale;
                float bodyH = btnY - 16.0f * scale - ctrlH - bodyY;
                float leftW = innerW * 0.58f;
                float bTopY = bodyY + 18.0f * scale;
                float bGap = 6.0f * scale;
                float bW = (leftW - 3.0f * bGap) / 4.0f;
                float bH = (bodyH - 18.0f * scale - 2.0f * bGap) / 3.0f;

                for (int b = 0; b < RAID_BOSS_COUNT; b++) {
                    int col = b % 4, row = b / 4;
                    float bx = innerX + (float)col * (bW + bGap);
                    float by = bTopY + (float)row * (bH + bGap);
                    if (mouseX >= bx && mouseX <= bx + bW && mouseY >= by && mouseY <= by + bH) {
                        selectedRaidBossIdx = b;
                        farmModalMsg.clear();
                        return MenuAction::None;
                    }
                }

                // Bottom Controls Row: Difficulty (Left) & Raid Multiplier x1..x7 (Right)
                float ctrlY = bodyY + bodyH + 6.0f * scale;
                float dY = ctrlY + 16.0f * scale, dH = 44.0f * scale;
                float diffAreaW = innerW * 0.58f;
                float dGap = 6.0f * scale;
                float dW = (diffAreaW - 4.0f * dGap) / 5.0f;
                for (int i = 0; i < 5; i++) {
                    float dx = innerX + (float)i * (dW + dGap);
                    if (mouseX >= dx && mouseX <= dx + dW && mouseY >= dY && mouseY <= dY + dH) {
                        selectedDifficulty = static_cast<GameDifficulty>(i);
                        return MenuAction::DifficultyChanged;
                    }
                }

                float multX = innerX + diffAreaW + 12.0f * scale;
                float multAreaW = innerW - diffAreaW - 12.0f * scale;
                float mGap = 5.0f * scale;
                float mW = (multAreaW - 6.0f * mGap) / 7.0f;
                int effRem = upgrades ? upgrades->getRaidEffectiveRemaining() : 7;
                for (int m = 0; m < 7; m++) {
                    float mxBtn = multX + (float)m * (mW + mGap);
                    if (mouseX >= mxBtn && mouseX <= mxBtn + mW && mouseY >= dY && mouseY <= dY + dH) {
                        int want = m + 1;
                        if (effRem <= 0) {
                            farmModalMsgOk = false;
                            std::string reason;
                            if (upgrades) upgrades->canStartRaid(1, &reason);
                            farmModalMsg = reason.empty() ? "NO RAID ATTEMPTS REMAINING!" : reason;
                        } else if (want > effRem) {
                            selectedFarmMult = effRem;
                            farmModalMsgOk = false;
                            farmModalMsg = "CAPPED AT REMAINING RAID QUOTA (" + std::to_string(effRem) + " LEFT)!";
                        } else {
                            selectedFarmMult = want;
                            farmModalMsg.clear();
                        }
                        return MenuAction::None;
                    }
                }
            }

            // Bottom Footer: [CANCEL] | [ENTER RESOURCE STAGE / CHALLENGE RAID BOSS] (NO AUTO FARM!)
            if (mouseX >= innerX && mouseX <= innerX + cancelW && mouseY >= btnY && mouseY <= btnY + btnH) {
                farmModalMsgOk = false;
                showFarmModal = false;
                return MenuAction::None;
            }
            if (mouseX >= goX && mouseX <= goX + goW && mouseY >= btnY && mouseY <= btnY + btnH) {
                FarmDomainType launchDom = (farmHubMode == 1) ? FarmDomainType::Boss : selectedFarmDomain;
                int multClamp = (farmHubMode == 1) ? std::clamp(selectedFarmMult, 1, 7) : std::clamp(selectedFarmMult, 1, 10);
                selectedFarmDomain = launchDom;
                selectedFarmMult = multClamp;
                int stamNeed = GetFarmStaminaCost(launchDom) * multClamp;

                if (farmHubMode == 1 && upgrades) {
                    std::string reason;
                    if (!upgrades->canStartRaid(multClamp, &reason)) {
                        farmModalMsgOk = false;
                        farmModalMsg = reason;
                        return MenuAction::None;
                    }
                    if (upgrades->farmStamina + upgrades->farmReserveStamina < stamNeed) {
                        farmModalMsgOk = false;
                        farmModalMsg = "NEED " + std::to_string(stamNeed) + " STAMINA! (MAIN + RESERVE INSUFFICIENT)";
                        return MenuAction::None;
                    }
                    if (!upgrades->consumeFarmStamina(stamNeed)) {
                        farmModalMsgOk = false;
                        farmModalMsg = "NEED " + std::to_string(stamNeed) + " STAMINA!";
                        return MenuAction::None;
                    }
                    if (!upgrades->consumeRaidAttempts(multClamp)) {
                        upgrades->refundFarmStamina(stamNeed);
                        farmModalMsgOk = false;
                        farmModalMsg = "RAID QUOTA EXHAUSTED!";
                        return MenuAction::None;
                    }
                } else if (upgrades && !upgrades->consumeFarmStamina(stamNeed)) {
                    farmModalMsgOk = false;
                    farmModalMsg = "NEED " + std::to_string(stamNeed) + " STAMINA! (MAIN + RESERVE INSUFFICIENT)";
                    return MenuAction::None;
                }

                farmModalMsgOk = false;
                farmModalMsg.clear();
                showFarmModal = false;
                return MenuAction::StartFarmDomain;
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showFarmModal = false;
            }
            return MenuAction::None;
        }

        // If Settings Modal is currently open, handle Settings interactions
        if (showSettings) {
            float mx0, my0, mw, mh;
            getSettingsModalRect(screenW, screenH, scale, mx0, my0, mw, mh);

            float closeX = mx0 + mw - 44.0f * scale;
            float closeY = my0 + 10.0f * scale;
            float closeS = 32.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showSettings = false;
                return MenuAction::None;
            }

            // Volume Sliders (0=Master, 1=BGM, 2=SFX)
            float trackX = mx0 + 210.0f * scale;
            float trackW = mw - 300.0f * scale;
            for (int i = 0; i < 3; i++) {
                float rowY = my0 + (98.0f + i * 44.0f) * scale;
                if (mouseX >= trackX - 10.0f * scale && mouseX <= trackX + trackW + 10.0f * scale &&
                    mouseY >= rowY - 6.0f * scale && mouseY <= rowY + 26.0f * scale) {
                    activeVolSlider = i;
                    updateSliderFromMouse(i, mouseX, mx0, mw, scale);
                    return MenuAction::None;
                }
            }

            // Mute Toggle Button inside Settings
            float muteInX = mx0 + 28.0f * scale;
            float muteInY = my0 + 234.0f * scale;
            float muteInW = mw - 56.0f * scale;
            float muteInH = 32.0f * scale;
            if (mouseX >= muteInX && mouseX <= muteInX + muteInW && mouseY >= muteInY && mouseY <= muteInY + muteInH) {
                return MenuAction::ToggleAudio;
            }

            // Display Size Presets (5 cards: Fullscreen + 4 windowed resolutions)
            float resStartX = mx0 + 24.0f * scale;
            float resW = (mw - 48.0f * scale - 4 * 8.0f * scale) / 5.0f;
            float resY = my0 + 318.0f * scale;
            float resH = 52.0f * scale;
            for (int r = 0; r < 5; r++) {
                float rx = resStartX + r * (resW + 8.0f * scale);
                if (mouseX >= rx && mouseX <= rx + resW && mouseY >= resY && mouseY <= resY + resH) {
                    displayModeIdx = r;
                    return MenuAction::ApplyDisplayMode;
                }
            }

            // Target Frame Rate Presets (4 cards: 24 FPS, 30 FPS, 60 FPS, UNLOCKED)
            float fpsW = (mw - 48.0f * scale - 3 * 8.0f * scale) / 4.0f;
            float fpsY = my0 + 408.0f * scale;
            float fpsH = 50.0f * scale;
            for (int f = 0; f < 4; f++) {
                float fx = resStartX + f * (fpsW + 8.0f * scale);
                if (mouseX >= fx && mouseX <= fx + fpsW && mouseY >= fpsY && mouseY <= fpsY + fpsH) {
                    fpsCapMode = f;
                    return MenuAction::ApplyFpsMode;
                }
            }

            // Bottom "SAVE & CLOSE" Button
            float doneW = 220.0f * scale;
            float doneH = 34.0f * scale;
            float doneX = mx0 + (mw - doneW) * 0.5f;
            float doneY = my0 + mh - 50.0f * scale;
            if (mouseX >= doneX && mouseX <= doneX + doneW && mouseY >= doneY && mouseY <= doneY + doneH) {
                showSettings = false;
                return MenuAction::None;
            }

            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showSettings = false;
            }
            return MenuAction::None;
        }

        // If Changelog Modal is currently open, handle modal interactions
        if (showChangelog) {
            float modalW = std::min(860.0f * scale, (float)screenW - 30.0f);
            float modalH = std::min(620.0f * scale, (float)screenH - 30.0f);
            float mx0 = (screenW - modalW) * 0.5f;
            float my0 = (screenH - modalH) * 0.5f;

            // Close Button [X] in top-right of modal
            float closeX = mx0 + modalW - 46.0f * scale;
            float closeY = my0 + 12.0f * scale;
            float closeS = 32.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showChangelog = false;
                return MenuAction::None;
            }

            // Category Filter Tabs (5 tabs: ALL, BOSS, FORTRESS, CASINO, ENGINE)
            float tabY = my0 + 56.0f * scale;
            float tabH = 30.0f * scale;
            float tabW = (modalW - 32.0f * scale - 4 * 8.0f * scale) / 5.0f;
            for (int c = 0; c < 5; c++) {
                float tx = mx0 + 16.0f * scale + c * (tabW + 8.0f * scale);
                if (mouseX >= tx && mouseX <= tx + tabW && mouseY >= tabY && mouseY <= tabY + tabH) {
                    changelogCategory = c;
                    changelogScrollY = 0.0f;
                    return MenuAction::None;
                }
            }

            // Scrollbar Track & Thumb Interaction
            float viewY = my0 + 94.0f * scale;
            float viewH = modalH - 156.0f * scale;
            float trackX = mx0 + modalW - 24.0f * scale;
            float trackW = 14.0f * scale;

            // Scroll Up Arrow [▲] (Top of scrollbar)
            if (mouseX >= trackX - 4.0f && mouseX <= trackX + trackW + 4.0f && mouseY >= viewY - 20.0f * scale && mouseY <= viewY) {
                changelogScrollY = std::max(0.0f, changelogScrollY - 70.0f * scale);
                return MenuAction::None;
            }

            // Scroll Down Arrow [▼] (Bottom of scrollbar)
            if (mouseX >= trackX - 4.0f && mouseX <= trackX + trackW + 4.0f && mouseY >= viewY + viewH && mouseY <= viewY + viewH + 20.0f * scale) {
                changelogScrollY = std::min(maxChangelogScrollY, changelogScrollY + 70.0f * scale);
                return MenuAction::None;
            }

            // Clicking on Scrollbar Track
            if (mouseX >= trackX - 4.0f && mouseX <= trackX + trackW + 4.0f && mouseY >= viewY && mouseY <= viewY + viewH) {
                isDraggingScrollbar = true;
                dragStartY = (float)mouseY;
                dragStartScroll = changelogScrollY;
                float clickPct = (mouseY - viewY) / viewH;
                changelogScrollY = std::clamp(clickPct * maxChangelogScrollY, 0.0f, maxChangelogScrollY);
                return MenuAction::None;
            }

            // Bottom "RETURN TO FORTRESS" button (Center)
            float bby = my0 + modalH - 46.0f * scale;
            float btnH = 34.0f * scale;
            float bottomBtnW = 230.0f * scale;
            float bbx = mx0 + (modalW - bottomBtnW) * 0.5f;
            if (mouseX >= bbx && mouseX <= bbx + bottomBtnW && mouseY >= bby && mouseY <= bby + btnH) {
                showChangelog = false;
                return MenuAction::None;
            }

            // Clicking outside modal closes it
            if (mouseX < mx0 || mouseX > mx0 + modalW || mouseY < my0 || mouseY > my0 + modalH) {
                showChangelog = false;
                return MenuAction::None;
            }

            // Block clicks behind modal
            return MenuAction::None;
        }

        // Unified AAA Dashboard Layout Hit-Testing
        DashboardLayout L = computeDashboardLayout(screenW, screenH, scale, upgrades);
        if (L.patchBtn.contains(mouseX, mouseY)) {
            showChangelog = true;
            return MenuAction::None;
        }
        if (L.muteBtn.contains(mouseX, mouseY)) {
            return MenuAction::ToggleAudio;
        }
        if (L.btnDailyQuests.contains(mouseX, mouseY)) {
            if (upgrades) upgrades->syncDailyQuestRollover();
            showDailyModal = true;
            questModalMsg.clear();
            return MenuAction::None;
        }
        if (L.btnAchievements.contains(mouseX, mouseY)) {
            showAchieveModal = true;
            achieveScroll = 0;
            questModalMsg.clear();
            return MenuAction::None;
        }
        if (L.btnMainQuests.contains(mouseX, mouseY)) {
            showMainQuestModal = true;
            mainQuestScroll = 0;
            questModalMsg.clear();
            return MenuAction::None;
        }
        if (L.btnLevelRewards.contains(mouseX, mouseY) || L.citadelHudBox.contains(mouseX, mouseY)) {
            showLevelRewardModal = true;
            levelRewardScroll = std::max(0, upgrades ? (upgrades->citadelRewardClaimedUpTo - 1) : 0);
            questModalMsg.clear();
            return MenuAction::None;
        }
        if (hasResumeBattle && L.resumeBtn.contains(mouseX, mouseY)) {
            return MenuAction::ResumeSavedBattle;
        }
        if (L.btnCampaign.contains(mouseX, mouseY))  return MenuAction::OpenCampaignMap;
        if (L.btnFarmHub.w > 1.0f && L.btnFarmHub.contains(mouseX, mouseY)) {
            if (upgrades && !upgrades->isFarmUnlocked()) {
                return MenuAction::None;
            }
            showFarmModal = true;
            farmModalMsg.clear();
            return MenuAction::None;
        }
        if (L.btnStoryArchive.contains(mouseX, mouseY)) {
            return MenuAction::OpenStoryArchive;
        }
        if (L.btnPatchTile.contains(mouseX, mouseY)) {
            showChangelog = true;
            return MenuAction::None;
        }
        if (L.btnEndless.contains(mouseX, mouseY)) {
            showEndlessDiffModal = true;
            return MenuAction::None;
        }
        if (L.btnMinigames.w > 1.0f && L.btnMinigames.contains(mouseX, mouseY)) return MenuAction::OpenMinigames;
        if (L.btnArmory.contains(mouseX, mouseY))    return MenuAction::OpenUpgrades;
        if (L.btnCasino.contains(mouseX, mouseY))    return MenuAction::OpenCasino;
        if (L.btnCodex.w > 1.0f && L.btnCodex.contains(mouseX, mouseY))         return MenuAction::OpenTome;
        if (L.btnTierList.w > 1.0f && L.btnTierList.contains(mouseX, mouseY)) {
            return MenuAction::OpenTierList;
        }
        if (L.btnRecruit.contains(mouseX, mouseY)) {
            return MenuAction::OpenRecruit;
        }
        if (L.btnCoop.contains(mouseX, mouseY)) {
            return MenuAction::OpenCoopLobby;
        }
        if (L.btnHeroBuild.w > 1.0f && L.btnHeroBuild.contains(mouseX, mouseY)) {
            return MenuAction::OpenHeroBuild;
        }
        if (L.btnGearVault.contains(mouseX, mouseY)) {
            return MenuAction::OpenGearVault;
        }
        if (L.btnMail.contains(mouseX, mouseY)) {
            showMailModal = true;
            mailStatusMsg.clear();
            return MenuAction::None;
        }
        if (L.btnCheckIn.contains(mouseX, mouseY)) {
            if (upgrades) upgrades->syncDailyCheckInRollover();
            showCheckInModal = true;
            checkInStatusMsg.clear();
            return MenuAction::None;
        }
        if (L.btnEquipGear.contains(mouseX, mouseY)) {
            return MenuAction::OpenEquipGear;
        }
        if (L.btnSettings.contains(mouseX, mouseY)) {
            showSettings = true;
            return MenuAction::OpenSettings;
        }
        if (L.btnSquad.contains(mouseX, mouseY)) {
            if (upgrades && !upgrades->battleLoadoutCustom) {
                upgrades->autoFillBestBattleLoadout(false);
            }
            showLoadoutModal = true;
            loadoutScroll = 0;
            loadoutToast.clear();
            return MenuAction::None;
        }
        if (L.btnLogout.contains(mouseX, mouseY)) {
            return MenuAction::LogoutAccount;
        }
        if (L.btnExit.contains(mouseX, mouseY))      return MenuAction::ExitGame;

        return MenuAction::None;
    }

    void render(int screenW, int screenH, bool isAudioMuted,
                const std::string& playTimeText = "00:00:00",
                const std::string& lastSaveText = "AUTO",
                const std::string& resumeBattleLabel = "",
                float animTime = 0.0f,
                int64_t coinsCount = 0,
                int frontierStage = 1,
                UpgradeManager* upgrades = nullptr,
                const std::string& activeAccountName = "") {
        Renderer3D::setup2DProjection(screenW, screenH);

        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);
        hasResumeBattle = !resumeBattleLabel.empty();
        DashboardLayout L = computeDashboardLayout(screenW, screenH, scale, upgrades);

        // =========================================================================
        // 1. ATMOSPHERIC VIGNETTE & FLOATING CITADEL EMBERS (LEAVES 3D CASTLE OPEN)
        // =========================================================================
        UIRenderer::drawRect(0, 0, L.dockBox.x + L.dockBox.w + 48.0f * scale, (float)screenH,
                             Color4(0.03f, 0.04f, 0.08f, 0.42f));
        UIRenderer::drawRect(0, 0, L.dockBox.x + L.dockBox.w * 0.65f, (float)screenH,
                             Color4(0.02f, 0.03f, 0.06f, 0.34f));
        UIRenderer::drawRect(0, (float)screenH - 36.0f * scale, (float)screenW, 36.0f * scale,
                             Color4(0.02f, 0.03f, 0.05f, 0.50f));

        // Drifting golden embers over left-to-center atmospheric haze
        for (int e = 0; e < 18; e++) {
            float seed = (float)e * 1.731f;
            float px = std::fmod(seed * 213.7f + std::sin(animTime * (0.4f + (e % 3) * 0.15f) + seed) * 28.0f, (float)screenW);
            float py = (float)screenH - std::fmod(animTime * (22.0f + (e % 4) * 9.0f) + seed * 97.0f, (float)screenH);
            float sz = (2.0f + (e % 3) * 1.1f) * scale;
            float a = 0.25f + 0.25f * std::sin(animTime * 2.5f + seed * 3.0f);
            UIRenderer::drawRect(px, py, sz, sz, Color4(1.0f, 0.80f, 0.26f, std::max(0.08f, a)));
        }

        // =========================================================================
        // 2. SLEEK TOP COMMAND BAR (CREST, VERSION, PATCH NOTES, TREASURY & STATUS)
        // =========================================================================
        UIRenderer::drawRect(0, 0, (float)screenW, L.topBarH, Color4(0.04f, 0.06f, 0.11f, 0.90f));
        UIRenderer::drawRect(0, L.topBarH - 2.0f, (float)screenW, 2.0f, Color4(0.96f, 0.77f, 0.24f, 0.68f));

        UIRenderer::drawAppLogo(18.0f * scale, 9.0f * scale, 40.0f * scale);
        UIRenderer::drawString("HUMAN VS UNDEAD", 68.0f * scale, 11.0f * scale, 15.0f * scale, Color4(0.98f, 0.94f, 0.82f));
        UIRenderer::drawRect(68.0f * scale, 33.0f * scale, 78.0f * scale, 16.0f * scale,
                             Color4(0.32f, 0.22f, 0.06f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawStringCentered("BETA 0.0.21", 107.0f * scale, 35.5f * scale, 8.2f * scale, Color4(1.0f, 0.90f, 0.36f));
        UIRenderer::drawString("3D MEDIEVAL RTS & TD", 154.0f * scale, 35.5f * scale, 8.6f * scale, Color4(0.64f, 0.76f, 0.92f));

        // Top-Left Interactive Pills: Patch Notes + Sound Toggle (with bold framed logo medallions)
        bool hovPatch = L.patchBtn.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(L.patchBtn.x, L.patchBtn.y, L.patchBtn.w, L.patchBtn.h,
                             hovPatch ? Color4(0.18f, 0.24f, 0.36f, 0.98f) : Color4(0.10f, 0.14f, 0.22f, 0.94f),
                             true, hovPatch ? Color4(1.0f, 0.88f, 0.35f) : Color4(0.96f, 0.77f, 0.24f, 0.80f));
        UIRenderer::drawRect(L.patchBtn.x + 4.0f * scale, L.patchBtn.y + 4.0f * scale, 26.0f * scale, 26.0f * scale,
                             Color4(0.24f, 0.18f, 0.06f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));
        drawButtonIcon(0, L.patchBtn.x + 17.0f * scale, L.patchBtn.y + L.patchBtn.h * 0.5f, 10.5f * scale, Color4(1.0f, 0.88f, 0.32f));
        UIRenderer::drawString("PATCH NOTES (0.0.21)", L.patchBtn.x + 36.0f * scale, L.patchBtn.y + 10.0f * scale, 10.0f * scale, Color4(0.98f, 0.84f, 0.36f));

        bool hovMute = L.muteBtn.contains(hoverMouseX, hoverMouseY);
        Color4 muteCol = isAudioMuted ? Color4(0.96f, 0.38f, 0.34f) : Color4(0.42f, 0.88f, 1.0f);
        UIRenderer::drawRect(L.muteBtn.x, L.muteBtn.y, L.muteBtn.w, L.muteBtn.h,
                             hovMute ? Color4(0.16f, 0.22f, 0.32f, 0.98f) : Color4(0.09f, 0.13f, 0.20f, 0.94f),
                             true, muteCol);
        UIRenderer::drawRect(L.muteBtn.x + 4.0f * scale, L.muteBtn.y + 4.0f * scale, 26.0f * scale, 26.0f * scale,
                             Color4(0.06f, 0.12f, 0.18f, 0.95f), true, muteCol);
        drawButtonIcon(8, L.muteBtn.x + 17.0f * scale, L.muteBtn.y + L.muteBtn.h * 0.5f, 10.5f * scale, muteCol, isAudioMuted);
        UIRenderer::drawString(isAudioMuted ? "MUTED" : "SOUND ON", L.muteBtn.x + 36.0f * scale, L.muteBtn.y + 10.5f * scale, 9.8f * scale, muteCol);

        // Top-Bar Account Identity Badge + LOG OUT Button (persistent user vault)
        float accLeft = L.muteBtn.x + L.muteBtn.w + 8.0f * scale;
        float accRight = L.btnLogout.x - 6.0f * scale;
        if (!activeAccountName.empty() && accRight - accLeft >= 70.0f * scale) {
            float accW = accRight - accLeft;
            UIRenderer::drawRect(accLeft, 12.0f * scale, accW, 34.0f * scale,
                                 Color4(0.07f, 0.11f, 0.19f, 0.94f), true, Color4(0.42f, 0.88f, 0.62f, 0.72f));
            UIRenderer::drawString("PLAYER:", accLeft + 8.0f * scale, 15.0f * scale, 7.6f * scale, Color4(0.56f, 0.92f, 0.68f));
            std::string dispUser = activeAccountName;
            if (dispUser.size() > 14) dispUser = dispUser.substr(0, 12) + "..";
            UIRenderer::drawString(dispUser, accLeft + 8.0f * scale, 26.5f * scale, 9.4f * scale, Color4(0.98f, 0.96f, 0.82f));
        }
        bool hovLogout = L.btnLogout.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(L.btnLogout.x, L.btnLogout.y, L.btnLogout.w, L.btnLogout.h,
                             hovLogout ? Color4(0.38f, 0.12f, 0.16f, 0.98f) : Color4(0.22f, 0.08f, 0.11f, 0.94f),
                             true, hovLogout ? Color4(1.0f, 0.56f, 0.52f) : Color4(0.92f, 0.36f, 0.36f, 0.85f));
        UIRenderer::drawStringCentered("LOG OUT", L.btnLogout.x + L.btnLogout.w * 0.5f, L.btnLogout.y + 10.5f * scale,
                                       9.6f * scale, Color4(1.0f, 0.88f, 0.86f));

        // Top-Right Status Cluster: Coins, Stage Frontier, Playtime + Borderless Settings Gear Icon
        float pillW = 300.0f * scale;
        float pillX = L.btnSettings.x - pillW - 10.0f * scale;
        UIRenderer::drawRect(pillX, 8.0f * scale, pillW, 42.0f * scale,
                             Color4(0.07f, 0.10f, 0.17f, 0.95f), true, Color4(0.32f, 0.82f, 0.56f, 0.78f));
        std::string coinLine = formatCoins(coinsCount) + "   |   FRONTIER " + FormatStageCode(std::max(1, frontierStage));
        UIRenderer::drawString(coinLine, pillX + 12.0f * scale, 14.0f * scale, 9.6f * scale, Color4(1.0f, 0.88f, 0.34f));
        UIRenderer::drawString("TIME " + playTimeText + " | SAVE " + lastSaveText,
                               pillX + 12.0f * scale, 31.0f * scale, 8.6f * scale,
                               Color4(0.68f, 0.94f, 0.76f));

        // Top-Right Settings Icon with ZERO surrounding box/border
        bool hovSet = L.btnSettings.contains(hoverMouseX, hoverMouseY);
        drawButtonIcon(10, L.btnSettings.x + L.btnSettings.w * 0.5f, L.btnSettings.y + L.btnSettings.h * 0.5f,
                       13.0f * scale, hovSet ? Color4(1.0f, 0.90f, 0.36f) : Color4(0.76f, 0.88f, 1.0f));

        // Top-Left Citadel Level & EXP HUD Card (Always visible in top-left corner)
        {
            bool hovHud = L.citadelHudBox.contains(hoverMouseX, hoverMouseY);
            int cLv = upgrades ? upgrades->citadelLevel : 1;
            uint64_t cExp = upgrades ? upgrades->citadelExp : 0ULL;
            uint64_t cNeed = UpgradeManager::getCitadelExpForNextLevel(cLv);
            int cRew = upgrades ? upgrades->countClaimableCitadelRewards() : 0;
            float pulse = 0.72f + 0.28f * std::sin(animTime * 3.6f);
            bool isMax = (cLv >= UpgradeManager::MAX_CITADEL_LEVEL);
            float expPct = isMax ? 1.0f : std::clamp((float)cExp / (float)std::max<uint64_t>(1ULL, cNeed), 0.0f, 1.0f);

            UIRenderer::drawRect(L.citadelHudBox.x, L.citadelHudBox.y, L.citadelHudBox.w, L.citadelHudBox.h,
                                 hovHud ? Color4(0.11f, 0.18f, 0.30f, 0.98f) : Color4(0.06f, 0.09f, 0.16f, 0.95f),
                                 true, (cRew > 0) ? Color4(0.45f, 1.0f, 0.72f, pulse) : Color4(0.96f, 0.77f, 0.24f, 0.86f));
            float embS = L.citadelHudBox.h - 10.0f * scale;
            float embX = L.citadelHudBox.x + 6.0f * scale, embY = L.citadelHudBox.y + 5.0f * scale;
            UIRenderer::drawRect(embX, embY, embS + 10.0f * scale, embS,
                                 Color4(0.10f, 0.20f, 0.32f, 0.96f), true, Color4(0.42f, 0.92f, 1.0f));
            UIRenderer::drawStringCentered("CITADEL", embX + (embS + 10.0f * scale) * 0.5f, embY + 6.0f * scale,
                                           7.0f * scale, Color4(0.56f, 0.96f, 1.0f));
            UIRenderer::drawStringCentered("LV." + std::to_string(cLv), embX + (embS + 10.0f * scale) * 0.5f, embY + 20.0f * scale,
                                           10.2f * scale, Color4(1.0f, 0.90f, 0.36f));

            float infoX = embX + embS + 18.0f * scale;
            float infoW = L.citadelHudBox.x + L.citadelHudBox.w - infoX - 8.0f * scale;
            std::string topLbl = "LV." + std::to_string(cLv) + "/2000  |  STAM " + std::to_string(upgrades ? upgrades->getMaxFarmStamina() : UpgradeManager::CITADEL_LV1_STAMINA);
            UIRenderer::drawString(topLbl, infoX, L.citadelHudBox.y + 7.5f * scale, 8.2f * scale, Color4(0.95f, 0.96f, 1.0f));

            float barY = L.citadelHudBox.y + 23.0f * scale, barH = 10.0f * scale;
            UIRenderer::drawRect(infoX, barY, infoW, barH, Color4(0.04f, 0.07f, 0.12f, 0.96f), true, Color4(0.32f, 0.60f, 0.85f));
            UIRenderer::drawRect(infoX + 1.5f * scale, barY + 1.5f * scale,
                                 std::max(0.0f, (infoW - 3.0f * scale) * expPct), barH - 3.0f * scale,
                                 Color4(0.32f, 0.92f, 1.0f, 0.92f));
            std::string expTxt = isMax
                ? "EXP: MAX RANK (LV.2000)"
                : ("EXP: " + std::to_string(cExp) + " / " + std::to_string(cNeed));
            UIRenderer::drawString(expTxt, infoX, L.citadelHudBox.y + 37.0f * scale, 7.6f * scale, Color4(0.62f, 0.96f, 1.0f));
            if (cRew > 0) {
                float bw = 22.0f * scale, bh = 16.0f * scale;
                float bx = L.citadelHudBox.x + L.citadelHudBox.w - bw - 5.0f * scale, by = L.citadelHudBox.y + 5.0f * scale;
                UIRenderer::drawRect(bx, by, bw, bh, Color4(0.92f, 0.22f, 0.28f, 0.98f), true, Color4(1.0f, 0.92f, 0.45f));
                UIRenderer::drawStringCentered(std::to_string(cRew), bx + bw * 0.5f, by + 2.0f * scale, 7.6f * scale, Color4(1, 1, 1));
            }
        }

        // Top-Right Upgraded 2x2 Progression Hub: Daily Quests, Achievements (4 Tiers), Main Quests & Level Rewards
        {
            if (upgrades) const_cast<UpgradeManager*>(upgrades)->syncDailyQuestRollover();
            uint64_t stonesNow = upgrades ? upgrades->astralStones : 0ULL;

            // 1. Daily Quests Card
            int dReady = upgrades ? upgrades->countClaimableDailyQuests() : 0;
            int dDone = 0;
            if (upgrades) {
                for (int i = 0; i < UpgradeManager::DAILY_QUEST_COUNT; i++) {
                    if (upgrades->isDailyQuestClaimed(i)) dDone++;
                }
            }
            drawTopRightHubCard(
                L.btnDailyQuests, 22,
                "DAILY QUESTS",
                std::to_string(dDone) + "/" + std::to_string(UpgradeManager::DAILY_QUEST_COUNT) + " | STN " + formatCurrency((int64_t)stonesNow),
                (float)dDone / (float)UpgradeManager::DAILY_QUEST_COUNT,
                dReady,
                Color4(0.32f, 0.88f, 1.00f),
                Color4(0.06f, 0.13f, 0.25f, 0.96f),
                animTime, scale
            );

            // 2. Achievements Card (16 Tracks x 4 Tiers = 64 Trophies)
            int aReady = upgrades ? upgrades->countClaimableAchievements() : 0;
            int aTrophies = upgrades ? upgrades->countClaimedAchievementTrophies() : 0;
            drawTopRightHubCard(
                L.btnAchievements, 23,
                "ACHIEVEMENTS",
                std::to_string(aTrophies) + "/" + std::to_string(UpgradeManager::ACHIEVEMENT_TOTAL_TROPHIES) + " TROPHIES",
                (float)aTrophies / (float)UpgradeManager::ACHIEVEMENT_TOTAL_TROPHIES,
                aReady,
                Color4(1.00f, 0.80f, 0.26f),
                Color4(0.16f, 0.11f, 0.05f, 0.96f),
                animTime, scale
            );

            // 3. Main Quests Card (Separated!)
            int mqReady = upgrades ? upgrades->countClaimableMainQuests() : 0;
            int mqDone = upgrades ? (int)upgrades->countClaimedMainQuestsHelper() : 0;
            drawTopRightHubCard(
                L.btnMainQuests, 24,
                "MAIN QUESTS",
                "CH." + std::to_string(mqDone) + "/" + std::to_string(UpgradeManager::MAIN_QUEST_COUNT) + " | STORY",
                (float)mqDone / (float)UpgradeManager::MAIN_QUEST_COUNT,
                mqReady,
                Color4(0.36f, 0.96f, 0.68f),
                Color4(0.06f, 0.17f, 0.15f, 0.96f),
                animTime, scale
            );

            // 4. Citadel Level Rewards Card (Separated!)
            int cLv = upgrades ? upgrades->citadelLevel : 1;
            uint64_t cExp = upgrades ? upgrades->citadelExp : 0ULL;
            uint64_t cNeed = UpgradeManager::getCitadelExpForNextLevel(cLv);
            int lvReady = upgrades ? upgrades->countClaimableCitadelRewards() : 0;
            float lvPct = (cLv >= UpgradeManager::MAX_CITADEL_LEVEL)
                ? 1.0f
                : std::clamp((float)cExp / (float)std::max<uint64_t>(1ULL, cNeed), 0.0f, 1.0f);
            drawTopRightHubCard(
                L.btnLevelRewards, 25,
                "LEVEL REWARDS",
                lvReady > 0
                    ? ("LV." + std::to_string(cLv) + " | +" + std::to_string(lvReady) + " READY!")
                    : ("LV." + std::to_string(cLv) + "/2000"),
                lvPct,
                lvReady,
                Color4(0.96f, 0.56f, 0.28f),
                Color4(0.18f, 0.09f, 0.12f, 0.96f),
                animTime, scale
            );
        }

        // Top-Right Quick Resume Battle Banner (with Shield Play Logo)
        if (!resumeBattleLabel.empty()) {
            bool hovRes = L.resumeBtn.contains(hoverMouseX, hoverMouseY);
            float pulse = 0.75f + 0.25f * std::sin(animTime * 4.0f);
            UIRenderer::drawRect(L.resumeBtn.x, L.resumeBtn.y, L.resumeBtn.w, L.resumeBtn.h,
                                 hovRes ? Color4(0.16f, 0.44f, 0.56f, 0.98f) : Color4(0.10f, 0.30f, 0.40f, 0.95f),
                                 true, Color4(0.45f, 0.96f, 1.0f, pulse));
            UIRenderer::drawRect(L.resumeBtn.x + 5.0f * scale, L.resumeBtn.y + 5.0f * scale, 28.0f * scale, 28.0f * scale,
                                 Color4(0.06f, 0.18f, 0.26f, 0.95f), true, Color4(0.45f, 0.96f, 1.0f));
            drawButtonIcon(12, L.resumeBtn.x + 19.0f * scale, L.resumeBtn.y + L.resumeBtn.h * 0.5f, 10.5f * scale, Color4(0.45f, 0.96f, 1.0f));
            UIRenderer::drawString(resumeBattleLabel, L.resumeBtn.x + 40.0f * scale, L.resumeBtn.y + 12.0f * scale,
                                   9.4f * scale, Color4(0.88f, 1.0f, 1.0f));
        }

        // =========================================================================
        // 3. LEFT GLASS-OBSIDIAN COMMAND DOCK (MODERN TWO-COLUMN STUDIO LAYOUT)
        // =========================================================================
        UIRenderer::drawRect(L.dockBox.x, L.dockBox.y, L.dockBox.w, L.dockBox.h,
                             Color4(0.05f, 0.07f, 0.12f, 0.92f), true, Color4(0.96f, 0.77f, 0.24f, 0.82f));
        UIRenderer::drawRect(L.dockBox.x + 3.0f, L.dockBox.y + 3.0f, L.dockBox.w - 6.0f, L.dockBox.h - 6.0f,
                             Color4(0, 0, 0, 0), true, Color4(0.48f, 0.38f, 0.18f, 0.45f));
        UIRenderer::drawRect(L.dockBox.x, L.dockBox.y, L.dockBox.w, 34.0f * scale,
                             Color4(0.09f, 0.12f, 0.20f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.35f));
        UIRenderer::drawString("CITADEL COMMAND // SELECT OPERATION", L.dockBox.x + 16.0f * scale, L.dockBox.y + 10.0f * scale,
                               10.8f * scale, Color4(0.96f, 0.80f, 0.30f));

        // Helper for Strict Square Grid Cards (1:1 w==h, Centered Emblem Logo + Distinguishing Caption Underneath)
        auto drawSquareTile = [&](const MenuRect& rc, int iconId, const Color4& accent, const Color4& bgBase,
                                  const std::string& label, const std::string& sub,
                                  int badgeCount = 0, const Color4& badgeBg = Color4(0.92f, 0.20f, 0.22f, 0.98f),
                                  bool highlighted = false) {
            bool hov = rc.contains(hoverMouseX, hoverMouseY);
            Color4 bg = hov ? Color4(std::min(1.0f, bgBase.r + 0.10f), std::min(1.0f, bgBase.g + 0.11f), std::min(1.0f, bgBase.b + 0.14f), 0.99f)
                            : bgBase;
            Color4 bd = hov ? Color4(1.0f, 0.94f, 0.52f, 1.0f) : Color4(accent.r, accent.g, accent.b, highlighted ? 0.96f : 0.78f);
            UIRenderer::drawRect(rc.x, rc.y, rc.w, rc.h, bg, true, bd);
            // Top Horizontal Color Accent Strip
            UIRenderer::drawRect(rc.x, rc.y, rc.w, hov ? 4.5f * scale : 3.2f * scale, accent);

            float sqS = rc.w;
            float eS = std::clamp(sqS * 0.46f, 28.0f * scale, 50.0f * scale);
            float ex = rc.x + (sqS - eS) * 0.5f;
            float ey = rc.y + 8.5f * scale;
            UIRenderer::drawRect(ex, ey, eS, eS,
                                 highlighted ? Color4(0.14f, 0.10f, 0.04f, 0.96f) : Color4(0.05f, 0.07f, 0.11f, 0.96f),
                                 true, hov ? Color4(1.0f, 0.94f, 0.54f) : Color4(accent.r, accent.g, accent.b, 0.88f));
            drawButtonIcon(iconId, ex + eS * 0.5f, ey + eS * 0.5f, eS * 0.34f, accent, (iconId == 8 && isAudioMuted));

            float textScale = std::clamp(sqS / 102.0f, 0.72f, 1.10f);
            Color4 labelCol = highlighted
                ? (hov ? Color4(1.0f, 1.0f, 0.96f) : Color4(0.08f, 0.05f, 0.02f))
                : (hov ? Color4(1.0f, 1.0f, 1.0f) : Color4(0.96f, 0.97f, 1.0f));
            Color4 subCol = highlighted
                ? (hov ? Color4(1.0f, 0.95f, 0.75f) : Color4(0.24f, 0.15f, 0.04f))
                : Color4(accent.r * 0.78f + 0.22f, accent.g * 0.78f + 0.22f, accent.b * 0.78f + 0.22f);

            float lblScale = (label.size() > 10) ? (7.0f * textScale) : (8.4f * textScale);
            UIRenderer::drawStringCentered(label, rc.x + sqS * 0.5f, ey + eS + 5.5f * textScale,
                                           lblScale, labelCol);
            if (!sub.empty()) {
                UIRenderer::drawStringCentered(sub, rc.x + sqS * 0.5f, ey + eS + 19.5f * textScale,
                                               6.2f * textScale, subCol);
            }
            if (badgeCount > 0) {
                float bw = 22.0f * textScale;
                float bh = 16.0f * textScale;
                UIRenderer::drawRect(rc.x + sqS - bw - 3.0f * scale, rc.y + 4.0f * scale, bw, bh,
                                     badgeBg, true, Color4(1.0f, 0.92f, 0.45f));
                UIRenderer::drawStringCentered(std::to_string(badgeCount),
                                               rc.x + sqS - bw * 0.5f - 3.0f * scale,
                                               rc.y + 6.5f * scale, 7.6f * textScale, Color4(1, 1, 1));
            }
        };

        int unreadMail = upgrades ? upgrades->countUnclaimedMails() : 0;
        int claimDays  = upgrades ? upgrades->countClaimableCheckInDays() : 0;
        int bagCnt     = upgrades ? (int)upgrades->gearInventory.size() : 0;
        if (upgrades) upgrades->syncFarmStamina();
        int stamNow    = upgrades ? upgrades->farmStamina : UpgradeManager::CITADEL_LV1_STAMINA;
        int maxStamNow = upgrades ? upgrades->getMaxFarmStamina() : UpgradeManager::CITADEL_LV1_STAMINA;
        bool farmOpen  = (!upgrades || upgrades->isFarmUnlocked());
        std::string stamSub = farmOpen
            ? ("STAM " + std::to_string(stamNow) + "/" + std::to_string(maxStamNow))
            : "LOCK ACT 2";

        // Row 1: Campaign, Unified Resource & Gear Farm Hub (Unlocks Act 2), Endless
        drawSquareTile(L.btnCampaign,  1, Color4(1.00f, 0.88f, 0.32f), Color4(0.86f, 0.65f, 0.16f, 0.96f),
                       "CAMPAIGN", "STAGE " + FormatStageCode(std::max(1, frontierStage)), 0, Color4(0,0,0,0), true);
        if (L.btnFarmHub.w > 1.0f) {
            drawSquareTile(L.btnFarmHub, 19, Color4(0.36f, 0.96f, 0.86f), Color4(0.08f, 0.22f, 0.20f, 0.96f),
                           "RESOURCE STAGE", stamSub);
        }

        // Modes & Progression (only render unlocked tiles!)
        drawSquareTile(L.btnEndless,   2, Color4(1.00f, 0.42f, 0.36f), Color4(0.22f, 0.08f, 0.11f, 0.94f),
                       "ENDLESS", "SURVIVAL");
        if (L.btnMinigames.w > 1.0f) {
            drawSquareTile(L.btnMinigames, 3, Color4(0.35f, 0.96f, 0.52f), Color4(0.08f, 0.21f, 0.13f, 0.94f),
                           "MINIGAME", "48 GUNS");
        }
        drawSquareTile(L.btnArmory,    4, Color4(0.45f, 0.96f, 0.42f), Color4(0.09f, 0.19f, 0.13f, 0.94f),
                       "SHOP", "EXCHANGE & SKINS");

        // Separated Soldiers / Generals (5-1) / Backpack / Tier List (5-20)
        drawSquareTile(L.btnEquipGear, 13, Color4(0.32f, 0.92f, 1.00f), Color4(0.08f, 0.20f, 0.28f, 0.96f),
                       "SOLDIERS", "TRAINING");
        if (L.btnHeroBuild.w > 1.0f) {
            drawSquareTile(L.btnHeroBuild, 17, Color4(0.36f, 1.00f, 0.62f), Color4(0.07f, 0.22f, 0.15f, 0.96f),
                           "GENERALS", "LV 1-100");
        }
        drawSquareTile(L.btnGearVault, 18, Color4(1.00f, 0.72f, 0.24f), Color4(0.18f, 0.12f, 0.06f, 0.96f),
                       "BACKPACK", "BAG " + std::to_string(bagCnt));
        if (L.btnTierList.w > 1.0f) {
            drawSquareTile(L.btnTierList,  11, Color4(1.00f, 0.32f, 0.52f), Color4(0.24f, 0.07f, 0.16f, 0.96f),
                           "TIER LIST", "D -> SSS");
        }

        // Casino & Codex (3-1 cleared)
        drawSquareTile(L.btnCasino,    6, Color4(1.00f, 0.78f, 0.28f), Color4(0.24f, 0.10f, 0.12f, 0.94f),
                       "CASINO", "SLOTS/PKR");
        if (L.btnCodex.w > 1.0f) {
            drawSquareTile(L.btnCodex,     7, Color4(0.98f, 0.80f, 0.26f), Color4(0.14f, 0.15f, 0.22f, 0.94f),
                           "CODEX", "BESTIARY");
        }

        // Row 4: Battle Squad Loadout, Royal Chronicle Story Archive & Exit
        drawSquareTile(L.btnSquad,        1, Color4(0.45f, 0.96f, 1.00f), Color4(0.08f, 0.16f, 0.26f, 0.95f),
                       "SQUAD", "5 GEN / 25");
        {
            int p0 = upgrades ? std::clamp(upgrades->getMaxClearedMainStage(), 0, TOTAL_CAMPAIGN_STAGES) : 0;
            int wu = upgrades ? upgrades->getSubStageClearCount() : 0;
            int p1 = 0;
            if (upgrades) {
                for (int i = 0; i < PART1_STAGE_COUNT; ++i) {
                    if (upgrades->isPart1StageCleared(i)) p1++;
                }
            }
            int archTot = p0 + wu + p1;
            std::string archSub = (archTot > 0) ? (std::to_string(archTot) + "/270 LOG") : "CHRONICLE";
            drawSquareTile(L.btnStoryArchive, 7, Color4(0.86f, 0.64f, 1.00f), Color4(0.14f, 0.09f, 0.24f, 0.95f),
                           "STORY", archSub);
        }
        drawSquareTile(L.btnExit,         9, Color4(0.95f, 0.36f, 0.36f), Color4(0.22f, 0.08f, 0.09f, 0.94f),
                       "EXIT", "SAVE/QUIT");

        UIRenderer::drawStringCentered("CLEAR HARD+ STAGES FOR PERMANENT MASTERY BUFFS!",
                                       L.dockBox.x + L.dockBox.w * 0.5f,
                                       L.dockBox.y + L.dockBox.h - 17.0f * scale,
                                       8.4f * scale, Color4(0.92f, 0.78f, 0.32f));

        // =========================================================================
        // 4. BOTTOM-RIGHT UTILITIES (MAIL, UPDATES, DAILY, CO-OP) & RECRUIT BANNER
        // =========================================================================
        if (L.btnRecruit.w >= 220.0f * scale) {
            drawSquareTile(L.btnMail,     14, Color4(1.00f, 0.80f, 0.28f), Color4(0.08f, 0.13f, 0.22f, 0.95f),
                           "MAIL", unreadMail > 0 ? (std::to_string(unreadMail) + " GIFTS") : "ALL READ",
                           unreadMail, Color4(0.92f, 0.20f, 0.22f, 0.98f));
            drawSquareTile(L.btnPatchTile, 0, Color4(0.96f, 0.78f, 0.28f), Color4(0.14f, 0.12f, 0.20f, 0.94f),
                           "UPDATES", "CHANGELOG");
            drawSquareTile(L.btnCheckIn,  15, Color4(0.45f, 1.00f, 0.62f), Color4(0.14f, 0.09f, 0.24f, 0.95f),
                           "DAILY", claimDays > 0 ? "1M READY" : "CLAIMED",
                           claimDays, Color4(0.16f, 0.72f, 0.30f, 0.98f));
            drawSquareTile(L.btnCoop,     16, Color4(0.32f, 0.92f, 1.00f), Color4(0.07f, 0.18f, 0.28f, 0.96f),
                           "CO-OP", "10P WAR");

            bool hovRec = L.btnRecruit.contains(hoverMouseX, hoverMouseY);
            UIRenderer::drawRect(L.btnRecruit.x, L.btnRecruit.y, L.btnRecruit.w, L.btnRecruit.h,
                                 hovRec ? Color4(0.24f, 0.14f, 0.38f, 0.98f) : Color4(0.14f, 0.09f, 0.24f, 0.94f),
                                 true, Color4(1.0f, 0.62f, 0.88f, 0.92f));
            drawDisk(L.btnRecruit.x + 22.0f * scale, L.btnRecruit.y + L.btnRecruit.h * 0.5f, 11.0f * scale, Color4(0.98f, 0.78f, 0.28f), 16);
            UIRenderer::drawString("RECRUIT BANNERS (0.5% GOLD)",
                                   L.btnRecruit.x + 42.0f * scale, L.btnRecruit.y + 10.0f * scale, 10.2f * scale, Color4(1.0f, 0.88f, 0.42f));
            uint64_t aStn = upgrades ? upgrades->astralStones : 0ULL;
            uint32_t rTkt = upgrades ? upgrades->generalRecruitTickets : 0u;
            UIRenderer::drawString("STONES: " + formatCurrency((int64_t)aStn) + "  |  T1-T6 & WEAPONS  |  TKT: " + std::to_string(rTkt),
                                   L.btnRecruit.x + 42.0f * scale, L.btnRecruit.y + 29.0f * scale, 7.6f * scale, Color4(0.58f, 0.94f, 1.0f));
        }

        if (!mainMenuToast.empty()) {
            if (mainMenuToastAt < 0.0f) mainMenuToastAt = animTime;
            if (animTime - mainMenuToastAt < 4.5f) {
                float tw = 470.0f * scale, th = 36.0f * scale;
                float tx = ((float)screenW - tw) * 0.5f, ty = (float)screenH - th - 26.0f * scale;
                UIRenderer::drawRect(tx, ty, tw, th, Color4(0.24f, 0.08f, 0.10f, 0.96f), true, Color4(1.0f, 0.42f, 0.42f));
                UIRenderer::drawStringCentered(mainMenuToast, tx + tw * 0.5f, ty + 10.0f * scale, 9.6f * scale, Color4(1.0f, 0.92f, 0.72f));
            } else {
                mainMenuToast.clear();
            }
        }

        if (showDailyModal && upgrades) {
            renderDailyModal(screenW, screenH, scale, *upgrades);
        }
        if (showAchieveModal && upgrades) {
            renderAchieveModal(screenW, screenH, scale, *upgrades);
        }
        if (showMainQuestModal && upgrades) {
            renderMainQuestModal(screenW, screenH, scale, *upgrades);
        }
        if (showLevelRewardModal && upgrades) {
            renderLevelRewardModal(screenW, screenH, scale, *upgrades);
        }

        if (showMailModal && upgrades) {
            renderMailModal(screenW, screenH, scale, *upgrades);
        }
        if (showLoadoutModal && upgrades) {
            renderLoadoutModal(screenW, screenH, scale, *upgrades);
        }
        if (showCheckInModal && upgrades) {
            renderCheckInModal(screenW, screenH, scale, *upgrades, animTime);
        }

        // --- CHANGELOG MODAL POPUP (CENTER OF SCREEN) ---
        if (showChangelog) {
            renderChangelogModal(screenW, screenH, scale);
        }
        // --- GAME SETTINGS MODAL (VOLUME & DISPLAY SIZE) ---
        if (showSettings) {
            renderSettingsModal(screenW, screenH, scale, isAudioMuted);
        }
        // --- ENDLESS DIFFICULTY SELECTION MODAL ---
        if (showEndlessDiffModal) {
            renderEndlessDiffModal(screenW, screenH, scale);
        }
        // --- RESOURCE STAGE & RAID HUB MODAL ---
        if (showFarmModal) {
            renderFarmModal(screenW, screenH, scale, upgrades, animTime);
        }
    }

    static std::string formatCountdownDaysHours(int64_t totalSec) {
        int64_t s = std::max<int64_t>(0LL, totalSec);
        int64_t d = s / 86400LL;
        int64_t h = (s % 86400LL) / 3600LL;
        int64_t m = (s % 3600LL) / 60LL;
        char buf[40];
        if (d > 0) std::snprintf(buf, sizeof(buf), "%lldd %02lldh", (long long)d, (long long)h);
        else       std::snprintf(buf, sizeof(buf), "%02lldh %02lldm", (long long)h, (long long)m);
        return std::string(buf);
    }

    void renderRaidBossViewport(float vx, float vy, float vw, float vh, int bossIdx, float animTime,
                                int screenW, int screenH, const Color4& borderCol) const {
        UIRenderer::drawRect(vx, vy, vw, vh, Color4(0.03f, 0.04f, 0.08f, 0.98f), true, borderCol);
        if (vw < 40.0f || vh < 40.0f) return;

        const RaidBossSpec& sp = GetRaidBossSpec(bossIdx);

        glViewport((GLint)vx, (GLint)(screenH - (vy + vh)), (GLsizei)vw, (GLsizei)vh);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(40.0f, vw / std::max(1.0f, vh), 1.0f, 300.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        gluLookAt(0.0f, 16.5f, 40.0f, 0.0f, 11.0f, 0.0f, 0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_LIGHT0);
        float keyPos[]  = { 18.0f, 32.0f, 26.0f, 1.0f };
        float keyDiff[] = { 1.0f, 0.95f, 0.92f, 1.0f };
        float keyAmb[]  = { 0.36f, 0.38f, 0.44f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, keyPos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, keyDiff);
        glLightfv(GL_LIGHT0, GL_AMBIENT, keyAmb);

        // Obsidian & Glowing Rune Pedestal
        glPushMatrix();
        Renderer3D::setMetalMaterial(70.0f);
        Renderer3D::drawCylinder(14.0f, 13.0f, 1.4f, 20, Color4(0.10f, 0.12f, 0.18f));
        glTranslatef(0.0f, 0.85f, 0.0f);
        Renderer3D::setCrystalMaterial(95.0f);
        Renderer3D::setEmissive(sp.glowCol, 0.65f);
        glPushMatrix();
        glRotatef(90.0f, 1, 0, 0);
        glRotatef(animTime * 36.0f, 0, 0, 1);
        Renderer3D::drawTorus(11.5f, 0.24f, 8, 24, sp.glowCol);
        glPopMatrix();
        Renderer3D::resetMaterial();
        glPopMatrix();

        // Live Rotating Multi-Headed 4-Armed Raid Boss
        glPushMatrix();
        glTranslatef(0.0f, 0.9f, 0.0f);
        glRotatef(-70.0f + animTime * 28.0f, 0, 1, 0);
        ModelDrawer::drawRaidBoss(bossIdx, animTime, 0.0f, true, false);
        glPopMatrix();

        Renderer3D::resetMaterial();
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);

        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glViewport(0, 0, screenW, screenH);
        Renderer3D::setup2DProjection(screenW, screenH);
    }

    void renderFarmModal(int screenW, int screenH, float scale, const UpgradeManager* upgrades = nullptr, float animTime = 0.0f) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.84f));
        float mw = std::min(1040.0f * scale, (float)screenW - 24.0f);
        float mh = std::min(696.0f * scale, (float)screenH - 16.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;
        float innerX = mx0 + 22.0f * scale;
        float innerW = mw - 44.0f * scale;

        bool isRaid = (farmHubMode == 1);
        Color4 frameAcc = isRaid ? Color4(1.00f, 0.34f, 0.50f) : Color4(0.36f, 0.96f, 0.86f);
        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.045f, 0.065f, 0.11f, 0.99f), true, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawRect(mx0 + 2.0f, my0 + 2.0f, mw - 4.0f, mh - 4.0f, Color4(0, 0, 0, 0), true, Color4(frameAcc.r, frameAcc.g, frameAcc.b, 0.35f));
        UIRenderer::drawRect(mx0, my0, mw, 44.0f * scale, Color4(0.08f, 0.12f, 0.20f, 0.98f), true, Color4(frameAcc.r, frameAcc.g, frameAcc.b, 0.62f));
        UIRenderer::drawRect(mx0, my0, mw, 3.5f * scale, frameAcc);
        drawButtonIcon(isRaid ? 11 : 19, mx0 + 24.0f * scale, my0 + 22.0f * scale, 11.0f * scale, Color4(1.0f, 0.88f, 0.32f));
        UIRenderer::drawString(isRaid ? "RAID SANCTUM  —  12 MULTI-HEADED 4-ARMED BOSSES  |  7/WEEK & 30/MONTH"
                                      : "RESOURCE STAGE  —  GOLD VAULT, EXP ARCHIVE & FORGE CALYX",
                               mx0 + 44.0f * scale, my0 + 14.5f * scale, 11.6f * scale,
                               isRaid ? Color4(1.0f, 0.62f, 0.74f) : Color4(0.55f, 0.98f, 0.92f));

        float closeX = mx0 + mw - 40.0f * scale, closeY = my0 + 7.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        // 0. Top 2-Mode Switcher: [RESOURCE STAGE] | [RAID]
        int wkUsed = upgrades ? upgrades->getRaidWeeklyUsed() : 0;
        int moUsed = upgrades ? upgrades->getRaidMonthlyUsed() : 0;
        int wkRem  = upgrades ? upgrades->getRaidWeeklyRemaining() : UpgradeManager::MAX_RAID_WEEKLY;
        int moRem  = upgrades ? upgrades->getRaidMonthlyRemaining() : UpgradeManager::MAX_RAID_MONTHLY;
        int effRem = std::min(wkRem, moRem);

        float modeY = my0 + 50.0f * scale, modeH = 38.0f * scale;
        float modeW = (innerW - 10.0f * scale) * 0.5f;
        // Mode 0: RESOURCE STAGE
        UIRenderer::drawRect(innerX, modeY, modeW, modeH,
                             !isRaid ? Color4(0.10f, 0.28f, 0.32f, 0.98f) : Color4(0.08f, 0.11f, 0.17f, 0.94f),
                             true, !isRaid ? Color4(0.36f, 0.96f, 0.86f) : Color4(0.28f, 0.36f, 0.46f));
        if (!isRaid) UIRenderer::drawRect(innerX, modeY, modeW, 3.0f * scale, Color4(0.36f, 0.96f, 0.86f));
        UIRenderer::drawStringCentered("RESOURCE STAGE  (GOLD | EXP | MATERIALS)", innerX + modeW * 0.5f, modeY + 12.0f * scale,
                                       9.4f * scale, !isRaid ? Color4(0.75f, 1.0f, 0.95f) : Color4(0.76f, 0.84f, 0.92f));

        // Mode 1: RAID
        float mode1X = innerX + modeW + 10.0f * scale;
        UIRenderer::drawRect(mode1X, modeY, modeW, modeH,
                             isRaid ? Color4(0.34f, 0.10f, 0.18f, 0.98f) : Color4(0.08f, 0.11f, 0.17f, 0.94f),
                             true, isRaid ? Color4(1.00f, 0.36f, 0.56f) : Color4(0.28f, 0.36f, 0.46f));
        if (isRaid) UIRenderer::drawRect(mode1X, modeY, modeW, 3.0f * scale, Color4(1.00f, 0.36f, 0.56f));
        char raidTabBuf[96];
        std::snprintf(raidTabBuf, sizeof(raidTabBuf), "RAID  (12 BOSSES  |  WK %d/7  |  MO %d/30)", wkRem, moRem);
        UIRenderer::drawStringCentered(raidTabBuf, mode1X + modeW * 0.5f, modeY + 12.0f * scale,
                                       9.4f * scale, isRaid ? Color4(1.0f, 0.82f, 0.88f) : Color4(0.92f, 0.72f, 0.78f));

        // 1. Stamina Bar + Extract Reserve
        float stBarY = modeY + modeH + 6.0f * scale, stBarH = 32.0f * scale;
        int curStam = upgrades ? upgrades->farmStamina : UpgradeManager::CITADEL_LV1_STAMINA;
        int maxStam = upgrades ? upgrades->getMaxFarmStamina() : UpgradeManager::CITADEL_LV1_STAMINA;
        int curRes  = upgrades ? upgrades->farmReserveStamina : 0;
        int nxtSec  = upgrades ? upgrades->getSecondsToNextStamina() : 0;
        FarmDomainType activeDom = isRaid ? FarmDomainType::Boss : ((selectedFarmDomain == FarmDomainType::Boss) ? FarmDomainType::Gold : selectedFarmDomain);
        int effMult = isRaid ? std::clamp(selectedFarmMult, 1, 7) : std::clamp(selectedFarmMult, 1, 10);
        int baseCost = GetFarmStaminaCost(activeDom);
        int totalStamCost = baseCost * effMult;

        float stamFillW = (innerW - 178.0f * scale) * std::clamp((float)curStam / (float)std::max(1, maxStam), 0.0f, 1.0f);
        UIRenderer::drawRect(innerX, stBarY, innerW, stBarH, Color4(0.05f, 0.10f, 0.17f, 0.96f), true, Color4(0.32f, 0.92f, 1.0f));
        UIRenderer::drawRect(innerX + 2.0f * scale, stBarY + 3.0f * scale, std::max(0.0f, stamFillW), stBarH - 6.0f * scale, Color4(0.10f, 0.34f, 0.46f, 0.70f));
        char stBuf[180];
        if (nxtSec > 0) {
            std::snprintf(stBuf, sizeof(stBuf), "STAMINA: %d/%d (+1 in %02d:%02d)  |  RESERVE: %d/5,000  |  COST: %d  |  DEFEAT = 100%% REFUND",
                          curStam, maxStam, nxtSec / 60, nxtSec % 60, curRes, totalStamCost);
        } else {
            std::snprintf(stBuf, sizeof(stBuf), "STAMINA: %d/%d (FULL!)  |  RESERVE: %d/5,000  |  COST: %d  |  DEFEAT = 100%% REFUND",
                          curStam, maxStam, curRes, totalStamCost);
        }
        UIRenderer::drawString(stBuf, innerX + 10.0f * scale, stBarY + 10.0f * scale, 7.4f * scale, Color4(0.75f, 0.98f, 1.0f));
        float extW = 166.0f * scale, extH = 24.0f * scale;
        float extX = innerX + innerW - extW - 6.0f * scale, extY = stBarY + 4.0f * scale;
        bool canExt = (curRes > 0 && curStam < maxStam);
        UIRenderer::drawRect(extX, extY, extW, extH, canExt ? Color4(0.14f, 0.42f, 0.36f, 0.96f) : Color4(0.14f, 0.18f, 0.24f, 0.88f),
                             true, canExt ? Color4(0.45f, 1.0f, 0.72f) : Color4(0.34f, 0.42f, 0.52f));
        UIRenderer::drawStringCentered("EXTRACT RESERVE", extX + extW * 0.5f, extY + 7.0f * scale, 7.6f * scale, Color4(1, 1, 1));

        float btnY = my0 + mh - 44.0f * scale, btnH = 36.0f * scale;
        float cancelW = innerW * 0.24f;
        float goX = innerX + cancelW + 12.0f * scale;
        float goW = innerW - cancelW - 12.0f * scale;
        const DifficultyConfig& selDc = GetDifficultyConfig(selectedDifficulty);

        if (!isRaid) {
            // =========================================================
            // MODE 0: UPGRADED RESOURCE STAGE (GOLD / EXP / FORGE)
            // =========================================================
            static const char* kDomTitle[3] = { "GOLD VAULT", "EXP ARCHIVE", "FORGE CALYX" };
            static const char* kDomSub[3]   = { "40 Stam | Silver Coins & Treasures", "40 Stam | Hero EXP Books & Tomes", "40 Stam | Gear, Dust & Crafting Ores" };
            static const Color4 kDomCols[3] = { Color4(1.0f, 0.84f, 0.24f), Color4(0.32f, 0.96f, 0.82f), Color4(1.0f, 0.58f, 0.26f) };
            static const int kDomIcons[3]   = { 19, 20, 21 };
            float tabY = stBarY + stBarH + 8.0f * scale, tabH = 48.0f * scale;
            float tabW = (innerW - 16.0f * scale) / 3.0f;
            int domIdx = std::clamp(static_cast<int>(activeDom), 0, 2);
            for (int d = 0; d < 3; d++) {
                float tx = innerX + (float)d * (tabW + 8.0f * scale);
                bool active = (domIdx == d);
                UIRenderer::drawRect(tx, tabY, tabW, tabH,
                                     active ? Color4(kDomCols[d].r * 0.24f, kDomCols[d].g * 0.24f, kDomCols[d].b * 0.24f, 0.98f)
                                            : Color4(0.08f, 0.11f, 0.17f, 0.94f),
                                     true, active ? kDomCols[d] : Color4(0.30f, 0.36f, 0.46f));
                UIRenderer::drawRect(tx, tabY, tabW, active ? 3.5f * scale : 2.0f * scale, kDomCols[d]);
                drawButtonIcon(kDomIcons[d], tx + 22.0f * scale, tabY + tabH * 0.5f + 1.0f * scale, 10.5f * scale, kDomCols[d]);
                UIRenderer::drawString(kDomTitle[d], tx + 42.0f * scale, tabY + 9.0f * scale, 9.2f * scale,
                                       active ? kDomCols[d] : Color4(0.92f, 0.95f, 1.0f));
                UIRenderer::drawString(kDomSub[d], tx + 42.0f * scale, tabY + 27.0f * scale, 6.8f * scale, Color4(0.78f, 0.86f, 0.94f));
            }

            // 10 Tiers (I..X)
            UIRenderer::drawString("SELECT RESOURCE STAGE TIER (I - X | BALANCED HP SCALING):",
                                   innerX, tabY + tabH + 6.0f * scale, 7.8f * scale, Color4(0.95f, 0.84f, 0.38f));
            float tTopY = tabY + tabH + 22.0f * scale;
            float tGap = 7.0f * scale;
            float tW = (innerW - 4.0f * tGap) / 5.0f;
            float tH = 40.0f * scale;
            static const char* kHpTags[10] = { "x1.0 HP", "x1.6 HP", "x2.6 HP", "x4.2 HP", "x6.8 HP", "x11 HP", "x17.5 HP", "x28 HP", "x45 HP", "x72 HP" };
            for (int t = 0; t < 10; t++) {
                int col = t % 5, row = t / 5;
                float bx = innerX + (float)col * (tW + tGap);
                float by = tTopY + (float)row * (tH + tGap);
                bool active = (selectedFarmTier == (t + 1));
                Color4 tierCol = (t >= 7) ? Color4(1.0f, 0.52f, 0.58f) : ((t >= 4) ? Color4(1.0f, 0.84f, 0.32f) : Color4(0.45f, 0.96f, 0.72f));
                UIRenderer::drawRect(bx, by, tW, tH,
                                     active ? Color4(0.14f, 0.30f, 0.22f, 0.98f) : Color4(0.08f, 0.11f, 0.17f, 0.94f),
                                     true, active ? Color4(1.0f, 0.90f, 0.32f) : Color4(0.32f, 0.42f, 0.56f));
                UIRenderer::drawStringCentered("TIER " + std::string(GetRomanNumeral(t + 1)), bx + tW * 0.5f, by + 5.5f * scale, 9.4f * scale,
                                               active ? Color4(1.0f, 0.95f, 0.45f) : Color4(0.92f, 0.96f, 1.0f));
                UIRenderer::drawStringCentered(kHpTags[t], bx + tW * 0.5f, by + 22.5f * scale, 7.4f * scale, tierCol);
            }

            // Run Multiplier (x1..x10)
            float mLblY = tTopY + 2.0f * (tH + tGap) + 7.0f * scale;
            UIRenderer::drawString("LOOT & STAMINA MULTIPLIER (x1 - x10):", innerX, mLblY, 7.6f * scale, Color4(0.45f, 1.0f, 0.72f));
            float mTopY = mLblY + 15.0f * scale;
            float mGap = 5.0f * scale;
            float mW = (innerW - 9.0f * mGap) / 10.0f;
            float mH = 26.0f * scale;
            for (int m = 0; m < 10; m++) {
                float mxBtn = innerX + (float)m * (mW + mGap);
                bool actM = (effMult == (m + 1));
                UIRenderer::drawRect(mxBtn, mTopY, mW, mH,
                                     actM ? Color4(0.16f, 0.44f, 0.28f, 0.98f) : Color4(0.10f, 0.13f, 0.19f, 0.94f),
                                     true, actM ? Color4(0.45f, 1.0f, 0.62f) : Color4(0.32f, 0.38f, 0.48f));
                UIRenderer::drawStringCentered("x" + std::to_string(m + 1), mxBtn + mW * 0.5f, mTopY + 7.0f * scale, 9.0f * scale,
                                               actM ? Color4(1.0f, 0.95f, 0.45f) : Color4(0.86f, 0.92f, 0.98f));
            }

            // 5 Difficulty Selector Cards
            float dLblY = mTopY + mH + 7.0f * scale;
            UIRenderer::drawString("BATTLE DIFFICULTY (50x STARTING GOLD | HIGHER MODES SCALE REWARDS):", innerX, dLblY, 7.4f * scale, Color4(0.55f, 0.95f, 1.0f));
            float dTopY = dLblY + 15.0f * scale;
            float dGap = 7.0f * scale;
            float dW = (innerW - 4.0f * dGap) / 5.0f;
            float dH = 48.0f * scale;
            static const char* kGold50x[5] = { "250,000G (100%)", "200,000G (-20%)", "162,500G (-35%)", "125,000G (-50%)", "75,000G (-70%)" };
            for (int i = 0; i < 5; i++) {
                const DifficultyConfig& dc = GetDifficultyConfig(static_cast<GameDifficulty>(i));
                bool active = (selectedDifficulty == dc.id);
                float dx = innerX + (float)i * (dW + dGap);
                UIRenderer::drawRect(dx, dTopY, dW, dH,
                                     active ? Color4(dc.color.r * 0.25f, dc.color.g * 0.25f, dc.color.b * 0.25f, 0.98f)
                                            : Color4(0.09f, 0.11f, 0.16f, 0.94f),
                                     true, active ? dc.color : Color4(0.28f, 0.34f, 0.44f));
                UIRenderer::drawStringCentered(dc.shortName, dx + dW * 0.5f, dTopY + 5.0f * scale, 8.6f * scale, dc.color);
                UIRenderer::drawStringCentered(kGold50x[i], dx + dW * 0.5f, dTopY + 19.0f * scale, 7.0f * scale, Color4(1.0f, 0.90f, 0.42f));
                char rBuf[32]; std::snprintf(rBuf, sizeof(rBuf), "LOOT x%.2f", dc.crRewardMult);
                UIRenderer::drawStringCentered(rBuf, dx + dW * 0.5f, dTopY + 32.5f * scale, 6.8f * scale, Color4(0.55f, 1.0f, 0.65f));
            }

            // Projected Yield + 8 Material Drop Cards
            float prevY = dTopY + dH + 8.0f * scale;
            float previewH = std::max(84.0f * scale, btnY - prevY - 18.0f * scale);
            UIRenderer::drawRect(innerX, prevY, innerW, previewH, Color4(0.06f, 0.10f, 0.16f, 0.96f), true, kDomCols[domIdx]);

            double expMult = std::pow(2.55, (double)(selectedFarmTier - 1));
            double bExp  = (activeDom == FarmDomainType::Exp) ? 1000.0 : 200.0;
            double bDust = (activeDom == FarmDomainType::Forge) ? 45.0 : 12.0;
            long long estCoins = (long long)CalculateFarmDomainCoins(activeDom, selectedFarmTier, selDc.crRewardMult, effMult);
            long long estExp   = (long long)std::llround(bExp * expMult * (double)selDc.crRewardMult * (double)effMult);
            long long estDust  = (long long)std::llround(bDust * std::pow(1.65, (double)(selectedFarmTier - 1)) * (double)selDc.crRewardMult * (double)effMult);
            int estStn = ((activeDom == FarmDomainType::Exp) ? 10 : ((activeDom == FarmDomainType::Forge) ? 8 : 3)) * selectedFarmTier * effMult;
            std::string estCoinsStr = formatCurrency((int64_t)estCoins);
            char estBuf[240];
            std::snprintf(estBuf, sizeof(estBuf),
                          "x%d GUARANTEED YIELD: +%s COINS  |  +%lld EXP  |  +%lld DUST  |  +%d STONES  |  RESOURCE DROP POOL",
                          effMult, estCoinsStr.c_str(), estExp, estDust, estStn);
            UIRenderer::drawStringCentered(estBuf, mx0 + mw * 0.5f, prevY + 7.0f * scale, 7.5f * scale, Color4(1.0f, 0.94f, 0.58f));

            static const int kDomShowcase[3][8] = {
                { Mat_WolfseggIngot, Mat_NebraDisc, Mat_RohoncSlab, 68, 72, 74, 77, 79 },
                { Mat_ExpChip, Mat_HeroWrit, Mat_ExpCore, 54, 58, 62, 65, Mat_VoynichVial },
                { Mat_ForgingOre, Mat_EchoTuner, Mat_Hypertune, 29, 31, 34, 36, 92 }
            };
            float cardGap = 8.0f * scale;
            float availDropH = previewH - 30.0f * scale;
            float cardSz = std::clamp(std::min(availDropH, (innerW - 24.0f * scale - 7.0f * cardGap) / 8.0f), 44.0f * scale, 70.0f * scale);
            float rowStartX = mx0 + mw * 0.5f - (8.0f * cardSz + 7.0f * cardGap) * 0.5f;
            float cardY = prevY + 25.0f * scale;
            for (int s = 0; s < 8; s++) {
                int mid = kDomShowcase[domIdx][s];
                float cx = rowStartX + (float)s * (cardSz + cardGap);
                uint64_t own = upgrades ? upgrades->materialBag[mid] : 0ULL;
                DrawGachaDropSquareCard(mid, cx, cardY, cardSz, "x" + std::to_string(own), GetCraftMatShort(mid), GetCraftMatColor(mid), false);
            }

            if (!farmModalMsg.empty()) {
                UIRenderer::drawStringCentered(farmModalMsg, mx0 + mw * 0.5f, btnY - 14.0f * scale, 7.6f * scale,
                                               farmModalMsgOk ? Color4(0.45f, 1.0f, 0.58f) : Color4(1.0f, 0.45f, 0.42f));
            }

            UIRenderer::drawRect(innerX, btnY, cancelW, btnH, Color4(0.24f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
            UIRenderer::drawStringCentered("CANCEL", innerX + cancelW * 0.5f, btnY + 10.0f * scale, 10.5f * scale, Color4(1.0f, 0.85f, 0.85f));
            bool hasStam = ((curStam + curRes) >= totalStamCost);
            UIRenderer::drawRect(goX, btnY, goW, btnH,
                                 hasStam ? Color4(0.14f, 0.42f, 0.24f, 0.98f) : Color4(0.28f, 0.14f, 0.14f, 0.94f),
                                 true, hasStam ? selDc.color : Color4(0.85f, 0.36f, 0.36f));
            UIRenderer::drawStringCentered("ENTER RESOURCE STAGE [" + std::string(GetRomanNumeral(selectedFarmTier)) + "] x" +
                                           std::to_string(effMult) + " (-" + std::to_string(totalStamCost) + " STAM)",
                                           goX + goW * 0.5f, btnY + 10.5f * scale, 9.6f * scale, Color4(1, 1, 1));
        } else {
            // =========================================================
            // MODE 1: RAID (12 MULTI-HEADED 4-ARMED BOSSES | 7/WK & 30/MO)
            // =========================================================
            float qY = stBarY + stBarH + 6.0f * scale, qH = 36.0f * scale;
            float qW = (innerW - 10.0f * scale) * 0.5f;
            std::string wkReset = formatCountdownDaysHours(UpgradeManager::getSecondsUntilNextWeekReset());
            std::string moReset = formatCountdownDaysHours(UpgradeManager::getSecondsUntilNextMonthReset());

            // Weekly Quota Box
            UIRenderer::drawRect(innerX, qY, qW, qH,
                                 wkRem > 0 ? Color4(0.06f, 0.11f, 0.18f, 0.96f) : Color4(0.26f, 0.08f, 0.10f, 0.96f),
                                 true, wkRem > 0 ? Color4(0.36f, 0.88f, 1.0f) : Color4(1.0f, 0.34f, 0.34f));
            float wkFill = (qW - 8.0f * scale) * ((float)wkRem / (float)UpgradeManager::MAX_RAID_WEEKLY);
            UIRenderer::drawRect(innerX + 4.0f * scale, qY + qH - 7.0f * scale, std::max(0.0f, wkFill), 4.0f * scale,
                                 wkRem > 0 ? Color4(0.36f, 0.94f, 1.0f) : Color4(0.92f, 0.24f, 0.24f));
            char wkBuf[128];
            std::snprintf(wkBuf, sizeof(wkBuf), "WEEKLY RAID: %d/%d USED  (LEFT: %d  |  RESET: %s)",
                          wkUsed, UpgradeManager::MAX_RAID_WEEKLY, wkRem, wkReset.c_str());
            UIRenderer::drawString(wkBuf, innerX + 10.0f * scale, qY + 8.0f * scale, 7.6f * scale,
                                   wkRem > 0 ? Color4(0.76f, 0.96f, 1.0f) : Color4(1.0f, 0.64f, 0.64f));

            // Monthly Quota Box
            float moX = innerX + qW + 10.0f * scale;
            UIRenderer::drawRect(moX, qY, qW, qH,
                                 moRem > 0 ? Color4(0.09f, 0.09f, 0.18f, 0.96f) : Color4(0.30f, 0.06f, 0.10f, 0.98f),
                                 true, moRem > 0 ? Color4(0.88f, 0.56f, 1.0f) : Color4(1.0f, 0.26f, 0.32f));
            float moFill = (qW - 8.0f * scale) * ((float)moRem / (float)UpgradeManager::MAX_RAID_MONTHLY);
            UIRenderer::drawRect(moX + 4.0f * scale, qY + qH - 7.0f * scale, std::max(0.0f, moFill), 4.0f * scale,
                                 moRem > 0 ? Color4(0.88f, 0.56f, 1.0f) : Color4(0.95f, 0.22f, 0.22f));
            char moBuf[128];
            std::snprintf(moBuf, sizeof(moBuf), "MONTHLY RAID: %d/%d USED  (LEFT: %d  |  RESET: %s)",
                          moUsed, UpgradeManager::MAX_RAID_MONTHLY, moRem, moReset.c_str());
            UIRenderer::drawString(moBuf, moX + 10.0f * scale, qY + 8.0f * scale, 7.6f * scale,
                                   moRem > 0 ? Color4(0.92f, 0.80f, 1.0f) : Color4(1.0f, 0.56f, 0.56f));

            float bodyY = qY + qH + 8.0f * scale;
            float ctrlH = 74.0f * scale;
            float bodyH = btnY - 16.0f * scale - ctrlH - bodyY;
            float leftW = innerW * 0.58f;
            float rightX = innerX + leftW + 12.0f * scale;
            float rightW = innerW - leftW - 12.0f * scale;

            // Left Column: 12 Raid Bosses (4x3 Grid)
            UIRenderer::drawString("SELECT RAID BOSS (12 DISTINCT BOSSES | >2 HEADS, 4 ARMS | ESCALATING DIFFICULTY):",
                                   innerX, bodyY + 2.0f * scale, 7.2f * scale, Color4(1.0f, 0.86f, 0.36f));
            float bTopY = bodyY + 18.0f * scale;
            float bGap = 6.0f * scale;
            float bW = (leftW - 3.0f * bGap) / 4.0f;
            float bH = (bodyH - 18.0f * scale - 2.0f * bGap) / 3.0f;
            for (int b = 0; b < RAID_BOSS_COUNT; b++) {
                const RaidBossSpec& sp = GetRaidBossSpec(b);
                int col = b % 4, row = b / 4;
                float bx = innerX + (float)col * (bW + bGap);
                float by = bTopY + (float)row * (bH + bGap);
                bool sel = (selectedRaidBossIdx == b);
                bool cleared = (upgrades && upgrades->isRaidBossCleared(b));
                Color4 cardBg = sel ? Color4(sp.glowCol.r * 0.24f, sp.glowCol.g * 0.24f, sp.glowCol.b * 0.24f, 0.98f)
                                    : Color4(0.08f, 0.10f, 0.16f, 0.95f);
                Color4 cardBd = sel ? Color4(1.0f, 0.92f, 0.38f) : Color4(sp.glowCol.r, sp.glowCol.g, sp.glowCol.b, 0.65f);
                UIRenderer::drawRect(bx, by, bW, bH, cardBg, true, cardBd);
                UIRenderer::drawRect(bx, by, bW, sel ? 3.5f * scale : 2.0f * scale, sp.glowCol);

                UIRenderer::drawString(std::string(sp.rankRoman) + ". " + sp.diffLabel, bx + 7.0f * scale, by + 6.0f * scale,
                                       6.8f * scale, sp.glowCol);
                UIRenderer::drawString(sp.shortName, bx + 7.0f * scale, by + 20.0f * scale, 7.6f * scale,
                                       sel ? Color4(1.0f, 0.98f, 0.80f) : Color4(0.94f, 0.96f, 1.0f));
                UIRenderer::drawString(std::to_string(sp.headCount) + "H / " + std::to_string(sp.armCount) + "A",
                                       bx + 7.0f * scale, by + bH - 18.0f * scale, 6.6f * scale, Color4(0.68f, 0.92f, 1.0f));
                if (cleared) {
                    UIRenderer::drawString("CLEAR", bx + bW - 36.0f * scale, by + bH - 18.0f * scale, 6.4f * scale, Color4(0.45f, 1.0f, 0.58f));
                }
            }

            // Right Column: Live 3D Boss Preview + Stats + Rewards
            const RaidBossSpec& selSp = GetRaidBossSpec(selectedRaidBossIdx);
            float vpH = std::max(130.0f * scale, bodyH * 0.56f);
            renderRaidBossViewport(rightX, bodyY, rightW, vpH, selectedRaidBossIdx, animTime, screenW, screenH, selSp.glowCol);

            float infoY = bodyY + vpH + 6.0f * scale;
            float infoH = std::max(72.0f * scale, bodyH - vpH - 6.0f * scale);
            UIRenderer::drawRect(rightX, infoY, rightW, infoH, Color4(0.06f, 0.09f, 0.15f, 0.96f), true, selSp.glowCol);
            UIRenderer::drawString(selSp.name, rightX + 10.0f * scale, infoY + 7.0f * scale, 8.8f * scale, selSp.glowCol);
            UIRenderer::drawString(std::string(selSp.title) + "  [" + selSp.rankRoman + " - " + selSp.diffLabel + "]",
                                   rightX + 10.0f * scale, infoY + 23.0f * scale, 7.0f * scale, Color4(0.92f, 0.95f, 1.0f));

            long long dispHp  = (long long)std::llround((double)selSp.baseHp * (double)selDc.hpMult);
            long long dispDmg = (long long)std::llround((double)selSp.baseDmg * (double)selDc.dmgMult);
            char statBuf[128];
            std::snprintf(statBuf, sizeof(statBuf), "HP: %s  |  DMG: %s  |  ARMOR: %d  |  %s",
                          formatCurrency((int64_t)dispHp).c_str(), formatCurrency((int64_t)dispDmg).c_str(),
                          (int)selSp.baseArmor, selSp.isRanged ? "RANGED" : "MELEE");
            UIRenderer::drawString(statBuf, rightX + 10.0f * scale, infoY + 40.0f * scale, 7.2f * scale, Color4(1.0f, 0.88f, 0.48f));

            int vTier = std::clamp(1 + (selectedRaidBossIdx * 9) / 11, 1, 10);
            long long estRaidCoins = (long long)std::llround((double)CalculateFarmDomainCoins(FarmDomainType::Boss, vTier, selDc.crRewardMult, effMult) * (0.65 + selSp.rewardMult * 0.25));
            char lootBuf[128];
            std::snprintf(lootBuf, sizeof(lootBuf), "RAID LOOT x%d: +%s COINS  |  REWARD x%.2f  |  MYTHIC RELICS",
                          effMult, formatCurrency((int64_t)estRaidCoins).c_str(), selSp.rewardMult);
            UIRenderer::drawString(lootBuf, rightX + 10.0f * scale, infoY + 57.0f * scale, 7.0f * scale, Color4(0.48f, 1.0f, 0.72f));

            // Bottom Controls Row: Difficulty (Left) & Raid Multiplier x1..x7 (Right)
            float ctrlY = bodyY + bodyH + 6.0f * scale;
            UIRenderer::drawString("RAID DIFFICULTY (50x STARTING GOLD):", innerX, ctrlY, 7.2f * scale, Color4(0.55f, 0.95f, 1.0f));
            float dY = ctrlY + 16.0f * scale, dH = 44.0f * scale;
            float diffAreaW = innerW * 0.58f;
            float dGap = 6.0f * scale;
            float dW = (diffAreaW - 4.0f * dGap) / 5.0f;
            for (int i = 0; i < 5; i++) {
                const DifficultyConfig& dc = GetDifficultyConfig(static_cast<GameDifficulty>(i));
                bool active = (selectedDifficulty == dc.id);
                float dx = innerX + (float)i * (dW + dGap);
                UIRenderer::drawRect(dx, dY, dW, dH,
                                     active ? Color4(dc.color.r * 0.25f, dc.color.g * 0.25f, dc.color.b * 0.25f, 0.98f)
                                            : Color4(0.09f, 0.11f, 0.16f, 0.94f),
                                     true, active ? dc.color : Color4(0.28f, 0.34f, 0.44f));
                UIRenderer::drawStringCentered(dc.shortName, dx + dW * 0.5f, dY + 8.0f * scale, 8.0f * scale, dc.color);
                char rBuf[24]; std::snprintf(rBuf, sizeof(rBuf), "x%.2f", dc.crRewardMult);
                UIRenderer::drawStringCentered(rBuf, dx + dW * 0.5f, dY + 25.0f * scale, 7.2f * scale, Color4(0.55f, 1.0f, 0.65f));
            }

            float multX = innerX + diffAreaW + 12.0f * scale;
            float multAreaW = innerW - diffAreaW - 12.0f * scale;
            UIRenderer::drawString("RAID RUNS (MAX 7/WEEK, 30/MONTH):", multX, ctrlY, 7.2f * scale, Color4(1.0f, 0.72f, 0.80f));
            float mGap = 5.0f * scale;
            float mW = (multAreaW - 6.0f * mGap) / 7.0f;
            for (int m = 0; m < 7; m++) {
                float mxBtn = multX + (float)m * (mW + mGap);
                int val = m + 1;
                bool allowed = (val <= effRem);
                bool actM = (effMult == val && allowed);
                UIRenderer::drawRect(mxBtn, dY, mW, dH,
                                     !allowed ? Color4(0.14f, 0.08f, 0.10f, 0.78f)
                                              : (actM ? Color4(0.36f, 0.14f, 0.24f, 0.98f) : Color4(0.10f, 0.13f, 0.19f, 0.94f)),
                                     true, !allowed ? Color4(0.36f, 0.20f, 0.24f) : (actM ? Color4(1.0f, 0.42f, 0.62f) : Color4(0.32f, 0.38f, 0.48f)));
                UIRenderer::drawStringCentered("x" + std::to_string(val), mxBtn + mW * 0.5f, dY + 15.0f * scale, 9.2f * scale,
                                               !allowed ? Color4(0.45f, 0.35f, 0.38f) : (actM ? Color4(1.0f, 0.94f, 0.48f) : Color4(0.90f, 0.94f, 1.0f)));
            }

            // Lock Banner or Error Message
            if (moRem <= 0) {
                UIRenderer::drawStringCentered("MONTHLY RAID LIMIT EXHAUSTED (30/30) — LOCKED UNTIL NEXT MONTH!",
                                               mx0 + mw * 0.5f, btnY - 14.0f * scale, 7.8f * scale, Color4(1.0f, 0.34f, 0.34f));
            } else if (wkRem <= 0) {
                UIRenderer::drawStringCentered("WEEKLY RAID LIMIT EXHAUSTED (7/7) — LOCKED UNTIL NEXT WEEK!",
                                               mx0 + mw * 0.5f, btnY - 14.0f * scale, 7.8f * scale, Color4(1.0f, 0.56f, 0.32f));
            } else if (!farmModalMsg.empty()) {
                UIRenderer::drawStringCentered(farmModalMsg, mx0 + mw * 0.5f, btnY - 14.0f * scale, 7.6f * scale,
                                               farmModalMsgOk ? Color4(0.45f, 1.0f, 0.58f) : Color4(1.0f, 0.45f, 0.42f));
            }

            UIRenderer::drawRect(innerX, btnY, cancelW, btnH, Color4(0.24f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
            UIRenderer::drawStringCentered("CANCEL", innerX + cancelW * 0.5f, btnY + 10.0f * scale, 10.5f * scale, Color4(1.0f, 0.85f, 0.85f));
            bool canQuota = (effRem >= effMult && effRem > 0);
            bool hasStam = ((curStam + curRes) >= totalStamCost);
            bool canGo = canQuota && hasStam;
            UIRenderer::drawRect(goX, btnY, goW, btnH,
                                 canGo ? Color4(0.42f, 0.12f, 0.22f, 0.98f) : Color4(0.22f, 0.12f, 0.14f, 0.90f),
                                 true, canGo ? selSp.glowCol : Color4(0.75f, 0.32f, 0.34f));
            std::string raidGoLbl = (moRem <= 0)
                ? "LOCKED: MONTHLY RAID LIMIT (30/30) REACHED"
                : ((wkRem <= 0)
                    ? "LOCKED: WEEKLY RAID LIMIT (7/7) REACHED"
                    : ("CHALLENGE RAID [" + std::string(selSp.rankRoman) + " - " + selSp.shortName + "] x" +
                       std::to_string(effMult) + " (-" + std::to_string(totalStamCost) + " STAM)"));
            UIRenderer::drawStringCentered(raidGoLbl, goX + goW * 0.5f, btnY + 10.5f * scale, 9.2f * scale,
                                           canGo ? Color4(1, 1, 1) : Color4(0.95f, 0.58f, 0.58f));
        }
    }

    void renderEndlessDiffModal(int screenW, int screenH, float scale) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.72f));
        float mw = std::min(620.0f * scale, (float)screenW - 40.0f);
        float mh = std::min(430.0f * scale, (float)screenH - 40.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.06f, 0.08f, 0.12f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawRect(mx0, my0, mw, 50.0f * scale, Color4(0.11f, 0.14f, 0.20f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
        UIRenderer::drawString("ENDLESS SURVIVAL: SELECT DIFFICULTY", mx0 + 22.0f * scale, my0 + 16.0f * scale, 15.0f * scale, Color4(0.96f, 0.77f, 0.24f));

        float closeX = mx0 + mw - 42.0f * scale;
        float closeY = my0 + 10.0f * scale;
        float closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        UIRenderer::drawStringCentered("DAILY SCALING: ALL UNDEAD GAIN x1.75 HP & x1.75 DAMAGE EVERY NEW DAY!",
                                       mx0 + mw * 0.5f, my0 + 66.0f * scale, 10.2f * scale, Color4(0.45f, 0.95f, 1.0f));

        float rowX = mx0 + 26.0f * scale;
        float rowW = mw - 52.0f * scale;
        float startY = my0 + 98.0f * scale;
        float rowH = 44.0f * scale;
        float rowGap = 7.0f * scale;
        for (int i = 0; i < 5; i++) {
            const DifficultyConfig& opt = GetDifficultyConfig(static_cast<GameDifficulty>(i));
            bool active = (selectedDifficulty == opt.id);
            float ry = startY + (float)i * (rowH + rowGap);
            Color4 bg = active ? Color4(opt.color.r * 0.28f, opt.color.g * 0.28f, opt.color.b * 0.28f, 0.98f)
                               : Color4(0.09f, 0.11f, 0.16f, 0.95f);
            Color4 bd = active ? opt.color : Color4(0.30f, 0.35f, 0.45f, 0.75f);
            UIRenderer::drawRect(rowX, ry, rowW, rowH, bg, true, bd);

            UIRenderer::drawString(opt.name, rowX + 14.0f * scale, ry + 7.0f * scale, 12.0f * scale, opt.color);
            char statBuf[128];
            snprintf(statBuf, sizeof(statBuf), "HP x%.1f  |  DMG x%.1f  |  SPD x%.2f  |  GOLD x%.2f  |  %s",
                     opt.hpMult, opt.dmgMult, opt.moveSpeedMult, opt.goldMult, opt.mechSummary);
            UIRenderer::drawString(statBuf, rowX + 14.0f * scale, ry + 24.0f * scale, 8.8f * scale, Color4(0.86f, 0.90f, 0.95f));
            if (active) {
                UIRenderer::drawString("[SELECTED]", rowX + rowW - 88.0f * scale, ry + 14.0f * scale, 10.5f * scale, opt.color);
            }
        }

        float btnY = my0 + mh - 56.0f * scale;
        float btnH = 38.0f * scale;
        float halfW = (rowW - 14.0f * scale) * 0.5f;
        UIRenderer::drawRect(rowX, btnY, halfW, btnH, Color4(0.24f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
        UIRenderer::drawStringCentered("CANCEL", rowX + halfW * 0.5f, btnY + 11.0f * scale, 12.5f * scale, Color4(1.0f, 0.85f, 0.85f));

        float goX = rowX + halfW + 14.0f * scale;
        const DifficultyConfig& selDc = GetDifficultyConfig(selectedDifficulty);
        UIRenderer::drawRect(goX, btnY, halfW, btnH, Color4(0.14f, 0.38f, 0.45f, 0.98f), true, selDc.color);
        UIRenderer::drawStringCentered("DEPLOY ENDLESS", goX + halfW * 0.5f, btnY + 11.0f * scale, 12.5f * scale, Color4(1, 1, 1));
    }

private:
    static void drawVerticalGradientRect(float x, float y, float w, float h, const Color4& topCol, const Color4& botCol) {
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

    static Color4 getAchieveTierColor(int tier) {
        switch (std::clamp(tier, 0, 3)) {
            case 0:  return Color4(0.84f, 0.52f, 0.26f); // Bronze
            case 1:  return Color4(0.78f, 0.85f, 0.94f); // Silver
            case 2:  return Color4(1.00f, 0.84f, 0.24f); // Gold
            default: return Color4(0.42f, 0.94f, 1.00f); // Diamond
        }
    }

    void drawTopRightHubCard(const MenuRect& rc, int iconId, const std::string& title,
                             const std::string& sub, float progressPct, int readyCount,
                             const Color4& accent, const Color4& bgBase,
                             float animTime, float scale) const {
        bool hov = rc.contains(hoverMouseX, hoverMouseY);
        float pulse = 0.72f + 0.28f * std::sin(animTime * 3.8f);

        // Soft drop shadow
        UIRenderer::drawRect(rc.x + 2.5f * scale, rc.y + 3.5f * scale, rc.w, rc.h,
                             Color4(0.01f, 0.015f, 0.03f, hov ? 0.65f : 0.48f));

        // Pulsing outer aura when ready or hovered
        if (readyCount > 0 || hov) {
            float auraA = hov ? 0.55f : (0.30f * pulse);
            UIRenderer::drawRect(rc.x - 2.0f * scale, rc.y - 2.0f * scale, rc.w + 4.0f * scale, rc.h + 4.0f * scale,
                                 Color4(0, 0, 0, 0), true, Color4(accent.r, accent.g, accent.b, auraA));
        }

        // Gradient obsidian glass backdrop
        Color4 topBg(
            std::min(1.0f, bgBase.r + (hov ? 0.11f : 0.04f)),
            std::min(1.0f, bgBase.g + (hov ? 0.12f : 0.05f)),
            std::min(1.0f, bgBase.b + (hov ? 0.15f : 0.06f)),
            0.97f
        );
        Color4 botBg(bgBase.r * 0.62f, bgBase.g * 0.62f, bgBase.b * 0.62f, 0.98f);
        drawVerticalGradientRect(rc.x, rc.y, rc.w, rc.h, topBg, botBg);

        // Beveled outer & subtle inner frame + top specular sheen
        Color4 borderCol = hov ? Color4(1.0f, 0.94f, 0.54f, 0.98f)
                               : (readyCount > 0 ? Color4(accent.r, accent.g, accent.b, 0.65f + 0.35f * pulse)
                                                 : Color4(accent.r, accent.g, accent.b, 0.72f));
        UIRenderer::drawRect(rc.x, rc.y, rc.w, rc.h, Color4(0, 0, 0, 0), true, borderCol);
        UIRenderer::drawRect(rc.x + 2.0f * scale, rc.y + 2.0f * scale, rc.w - 4.0f * scale, rc.h - 4.0f * scale,
                             Color4(0, 0, 0, 0), true, Color4(1.0f, 1.0f, 1.0f, hov ? 0.16f : 0.07f));
        UIRenderer::drawRect(rc.x + 4.0f * scale, rc.y + 1.5f * scale, rc.w - 8.0f * scale, 1.5f * scale,
                             Color4(accent.r * 0.5f + 0.5f, accent.g * 0.5f + 0.5f, accent.b * 0.5f + 0.5f, hov ? 0.55f : 0.28f));

        // Left glowing vertical accent bar
        UIRenderer::drawRect(rc.x + 1.5f * scale, rc.y + 3.0f * scale, 3.5f * scale, rc.h - 6.0f * scale, accent);

        // Recessed Emblem Medallion
        float embS = rc.h - 16.0f * scale;
        float embX = rc.x + 9.0f * scale;
        float embY = rc.y + 6.0f * scale;
        UIRenderer::drawRect(embX, embY, embS, embS,
                             Color4(0.03f, 0.05f, 0.09f, 0.95f), true,
                             hov ? Color4(1.0f, 0.92f, 0.45f) : Color4(accent.r, accent.g, accent.b, 0.85f));
        drawButtonIcon(iconId, embX + embS * 0.5f, embY + embS * 0.5f, embS * 0.35f, accent);

        // Title & Live Subtitle
        float txtX = embX + embS + 8.0f * scale;
        UIRenderer::drawString(title, txtX, rc.y + 7.5f * scale, 8.2f * scale,
                               hov ? Color4(1.0f, 0.98f, 0.86f) : Color4(0.96f, 0.98f, 1.0f));
        Color4 subCol = (readyCount > 0) ? Color4(0.48f, 1.0f, 0.68f)
                                         : Color4(accent.r * 0.72f + 0.28f, accent.g * 0.72f + 0.28f, accent.b * 0.72f + 0.28f);
        UIRenderer::drawString(sub, txtX, rc.y + 23.0f * scale, 7.1f * scale, subCol);

        // Integrated Bottom Slim Progress Bar
        float barX = rc.x + 8.0f * scale;
        float barY = rc.y + rc.h - 6.5f * scale;
        float barW = rc.w - 16.0f * scale;
        float barH = 3.2f * scale;
        float pct = std::clamp(progressPct, 0.0f, 1.0f);
        UIRenderer::drawRect(barX, barY, barW, barH, Color4(0.03f, 0.05f, 0.08f, 0.90f));
        if (pct > 0.005f) {
            UIRenderer::drawRect(barX, barY, barW * pct, barH, accent);
        }

        // Right-corner tactical accent ticks
        UIRenderer::drawRect(rc.x + rc.w - 8.0f * scale, rc.y + 2.0f * scale, 6.0f * scale, 1.8f * scale,
                             Color4(accent.r, accent.g, accent.b, 0.75f));
        UIRenderer::drawRect(rc.x + rc.w - 8.0f * scale, rc.y + rc.h - 3.8f * scale, 6.0f * scale, 1.8f * scale,
                             Color4(accent.r, accent.g, accent.b, 0.75f));

        // Glowing Notification Badge
        if (readyCount > 0) {
            float bw = (readyCount >= 10) ? 24.0f * scale : 20.0f * scale;
            float bh = 15.0f * scale;
            float bx = rc.x + rc.w - bw - 4.0f * scale;
            float by = rc.y + 4.0f * scale;
            UIRenderer::drawRect(bx, by, bw, bh, Color4(0.92f, 0.18f, 0.24f, 0.98f), true, Color4(1.0f, 0.92f, 0.45f));
            UIRenderer::drawStringCentered(std::to_string(readyCount), bx + bw * 0.5f, by + 2.0f * scale, 7.4f * scale, Color4(1, 1, 1));
        }
    }

    static void drawDisk(float x, float y, float rad, const Color4& col, int segs = 18) {
        glColor4f(col.r, col.g, col.b, col.a);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for (int s = 0; s <= segs; s++) {
            float a = 6.28318f * (float)s / (float)segs;
            glVertex2f(x + std::cos(a) * rad, y + std::sin(a) * rad);
        }
        glEnd();
    }

    static void drawButtonIcon(int iconId, float cx, float cy, float r, const Color4& fg, bool muted = false) {
        glColor4f(fg.r, fg.g, fg.b, fg.a);
        glLineWidth(2.2f);
        auto drawThickSeg = [](float x1, float y1, float x2, float y2, float halfW, const Color4& col) {
            float dx = x2 - x1, dy = y2 - y1;
            float len = std::max(0.001f, std::hypot(dx, dy));
            float nx = -dy / len * halfW, ny = dx / len * halfW;
            glColor4f(col.r, col.g, col.b, col.a);
            glBegin(GL_QUADS);
            glVertex2f(x1 + nx, y1 + ny);
            glVertex2f(x2 + nx, y2 + ny);
            glVertex2f(x2 - nx, y2 - ny);
            glVertex2f(x1 - nx, y1 - ny);
            glEnd();
        };

        switch (iconId) {
            case 0: // Patch Notes: Rolled Cream Parchment Scroll + Wax Seal
                UIRenderer::drawRect(cx - r * 0.62f, cy - r * 0.72f, r * 1.24f, r * 1.44f, Color4(0.95f, 0.88f, 0.68f), true, fg);
                UIRenderer::drawRect(cx - r * 0.74f, cy - r * 0.82f, r * 1.48f, r * 0.24f, fg, true, Color4(0.24f, 0.16f, 0.04f));
                UIRenderer::drawRect(cx - r * 0.74f, cy + r * 0.58f, r * 1.48f, r * 0.24f, fg, true, Color4(0.24f, 0.16f, 0.04f));
                UIRenderer::drawRect(cx - r * 0.40f, cy - r * 0.38f, r * 0.80f, r * 0.14f, Color4(0.30f, 0.18f, 0.06f));
                UIRenderer::drawRect(cx - r * 0.40f, cy - r * 0.10f, r * 0.80f, r * 0.14f, Color4(0.30f, 0.18f, 0.06f));
                UIRenderer::drawRect(cx - r * 0.40f, cy + r * 0.18f, r * 0.44f, r * 0.14f, Color4(0.30f, 0.18f, 0.06f));
                drawDisk(cx + r * 0.30f, cy + r * 0.28f, r * 0.24f, Color4(0.86f, 0.16f, 0.20f), 12);
                break;

            case 1: // Campaign Map: Solid Steel Crossed Broadswords + Royal Shield Crest
                drawThickSeg(cx - r * 0.72f, cy + r * 0.72f, cx + r * 0.76f, cy - r * 0.76f, r * 0.14f, Color4(0.88f, 0.93f, 1.0f));
                drawThickSeg(cx + r * 0.72f, cy + r * 0.72f, cx - r * 0.76f, cy - r * 0.76f, r * 0.14f, Color4(0.88f, 0.93f, 1.0f));
                drawThickSeg(cx - r * 0.76f, cy + r * 0.28f, cx - r * 0.28f, cy + r * 0.76f, r * 0.10f, fg);
                drawThickSeg(cx + r * 0.76f, cy + r * 0.28f, cx + r * 0.28f, cy + r * 0.76f, r * 0.10f, fg);
                // Center Royal Shield Crest
                glColor4f(0.16f, 0.32f, 0.62f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx - r * 0.36f, cy - r * 0.34f);
                glVertex2f(cx + r * 0.36f, cy - r * 0.34f);
                glVertex2f(cx + r * 0.36f, cy + r * 0.14f);
                glVertex2f(cx,             cy + r * 0.48f);
                glVertex2f(cx - r * 0.36f, cy + r * 0.14f);
                glEnd();
                UIRenderer::drawRect(cx - r * 0.10f, cy - r * 0.22f, r * 0.20f, r * 0.50f, fg);
                UIRenderer::drawRect(cx - r * 0.24f, cy - r * 0.06f, r * 0.48f, r * 0.16f, fg);
                break;

            case 2: // Endless Survival: Sculpted Skull & Glowing Crimson Eyes + Crossbones
                drawThickSeg(cx - r * 0.78f, cy - r * 0.66f, cx + r * 0.78f, cy + r * 0.66f, r * 0.11f, Color4(0.78f, 0.74f, 0.70f));
                drawThickSeg(cx + r * 0.78f, cy - r * 0.66f, cx - r * 0.78f, cy + r * 0.66f, r * 0.11f, Color4(0.78f, 0.74f, 0.70f));
                drawDisk(cx, cy - r * 0.14f, r * 0.54f, Color4(0.95f, 0.92f, 0.88f), 16);
                UIRenderer::drawRect(cx - r * 0.34f, cy + r * 0.18f, r * 0.68f, r * 0.38f, Color4(0.95f, 0.92f, 0.88f));
                drawDisk(cx - r * 0.22f, cy - r * 0.12f, r * 0.15f, Color4(1.0f, 0.22f, 0.22f), 10);
                drawDisk(cx + r * 0.22f, cy - r * 0.12f, r * 0.15f, Color4(1.0f, 0.22f, 0.22f), 10);
                UIRenderer::drawRect(cx - r * 0.22f, cy + r * 0.28f, r * 0.10f, r * 0.22f, Color4(0.10f, 0.04f, 0.06f));
                UIRenderer::drawRect(cx - r * 0.05f, cy + r * 0.28f, r * 0.10f, r * 0.22f, Color4(0.10f, 0.04f, 0.06f));
                UIRenderer::drawRect(cx + r * 0.12f, cy + r * 0.28f, r * 0.10f, r * 0.22f, Color4(0.10f, 0.04f, 0.06f));
                break;

            case 3: // Royal Minigames: Filled Archery Bullseye + Golden Arrow
                drawDisk(cx, cy, r * 0.84f, Color4(0.92f, 0.22f, 0.24f), 20);
                drawDisk(cx, cy, r * 0.56f, Color4(0.96f, 0.96f, 0.96f), 18);
                drawDisk(cx, cy, r * 0.28f, fg, 14);
                drawThickSeg(cx, cy, cx + r * 0.82f, cy - r * 0.82f, r * 0.09f, Color4(1.0f, 0.88f, 0.28f));
                drawDisk(cx, cy, r * 0.14f, Color4(1.0f, 0.94f, 0.45f), 10);
                break;

            case 4: // Citadel Exchange: Gold Crown Coin + Steel Forge Hammer
                drawDisk(cx + r * 0.18f, cy + r * 0.12f, r * 0.64f, Color4(1.0f, 0.80f, 0.22f), 18);
                drawDisk(cx + r * 0.18f, cy + r * 0.12f, r * 0.44f, Color4(0.76f, 0.54f, 0.10f), 16);
                UIRenderer::drawRect(cx + r * 0.11f, cy - r * 0.16f, r * 0.14f, r * 0.56f, Color4(1.0f, 0.94f, 0.55f));
                drawThickSeg(cx - r * 0.48f, cy - r * 0.42f, cx - r * 0.48f, cy + r * 0.72f, r * 0.11f, Color4(0.72f, 0.50f, 0.28f));
                UIRenderer::drawRect(cx - r * 0.82f, cy - r * 0.76f, r * 0.72f, r * 0.36f, Color4(0.86f, 0.92f, 1.0f), true, fg);
                break;

            case 5: // Skin Boutique: Ornate Jewel-Topped Royal Crown
                glColor4f(1.0f, 0.82f, 0.26f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx - r * 0.78f, cy + r * 0.44f); glVertex2f(cx - r * 0.84f, cy - r * 0.52f); glVertex2f(cx - r * 0.20f, cy + r * 0.10f);
                glVertex2f(cx - r * 0.40f, cy + r * 0.44f); glVertex2f(cx,            cy - r * 0.74f); glVertex2f(cx + r * 0.40f, cy + r * 0.44f);
                glVertex2f(cx + r * 0.20f, cy + r * 0.10f); glVertex2f(cx + r * 0.84f, cy - r * 0.52f); glVertex2f(cx + r * 0.78f, cy + r * 0.44f);
                glEnd();
                UIRenderer::drawRect(cx - r * 0.78f, cy + r * 0.34f, r * 1.56f, r * 0.36f, fg, true, Color4(1.0f, 0.92f, 0.55f));
                drawDisk(cx, cy - r * 0.74f, r * 0.15f, Color4(0.35f, 0.92f, 1.0f), 10);
                drawDisk(cx - r * 0.82f, cy - r * 0.52f, r * 0.13f, Color4(1.0f, 0.32f, 0.48f), 10);
                drawDisk(cx + r * 0.82f, cy - r * 0.52f, r * 0.13f, Color4(0.38f, 0.96f, 0.56f), 10);
                break;

            case 6: // Royal Casino: Two Layered Ace Playing Cards + Crimson Diamond
                UIRenderer::drawRect(cx - r * 0.72f, cy - r * 0.62f, r * 0.96f, r * 1.32f, Color4(0.70f, 0.74f, 0.82f), true, fg);
                UIRenderer::drawRect(cx - r * 0.32f, cy - r * 0.78f, r * 1.04f, r * 1.44f, Color4(0.98f, 0.96f, 0.92f), true, Color4(1.0f, 0.82f, 0.28f));
                glColor4f(0.90f, 0.14f, 0.20f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx + r * 0.20f, cy - r * 0.44f);
                glVertex2f(cx + r * 0.52f, cy - r * 0.06f);
                glVertex2f(cx + r * 0.20f, cy + r * 0.34f);
                glVertex2f(cx - r * 0.12f, cy - r * 0.06f);
                glEnd();
                break;

            case 7: // Tome of Lore: Hardcover Open Book + Bookmark Ribbon
                UIRenderer::drawRect(cx - r * 0.88f, cy - r * 0.56f, r * 1.76f, r * 1.16f, Color4(0.46f, 0.24f, 0.09f), true, fg);
                UIRenderer::drawRect(cx - r * 0.78f, cy - r * 0.48f, r * 0.74f, r * 0.98f, Color4(0.96f, 0.90f, 0.74f), true, Color4(0.45f, 0.30f, 0.12f));
                UIRenderer::drawRect(cx + r * 0.04f, cy - r * 0.48f, r * 0.74f, r * 0.98f, Color4(0.96f, 0.90f, 0.74f), true, Color4(0.45f, 0.30f, 0.12f));
                UIRenderer::drawRect(cx - r * 0.62f, cy - r * 0.28f, r * 0.44f, r * 0.12f, Color4(0.28f, 0.16f, 0.06f));
                UIRenderer::drawRect(cx - r * 0.62f, cy + r * 0.02f, r * 0.44f, r * 0.12f, Color4(0.28f, 0.16f, 0.06f));
                UIRenderer::drawRect(cx + r * 0.18f, cy - r * 0.28f, r * 0.44f, r * 0.12f, Color4(0.70f, 0.14f, 0.14f));
                UIRenderer::drawRect(cx - r * 0.08f, cy + r * 0.30f, r * 0.16f, r * 0.48f, Color4(0.86f, 0.18f, 0.20f));
                break;

            case 8: // Audio Speaker + Bold Waves / Mute Slash
                UIRenderer::drawRect(cx - r * 0.76f, cy - r * 0.30f, r * 0.40f, r * 0.60f, fg);
                glColor4f(fg.r, fg.g, fg.b, fg.a);
                glBegin(GL_POLYGON);
                glVertex2f(cx - r * 0.40f, cy - r * 0.30f);
                glVertex2f(cx + r * 0.20f, cy - r * 0.74f);
                glVertex2f(cx + r * 0.20f, cy + r * 0.74f);
                glVertex2f(cx - r * 0.40f, cy + r * 0.30f);
                glEnd();
                if (!muted) {
                    glLineWidth(2.4f);
                    glBegin(GL_LINE_STRIP);
                    for (int s = -4; s <= 4; s++) {
                        float a = s * 0.22f;
                        glVertex2f(cx + r * 0.32f + std::cos(a) * r * 0.32f, cy + std::sin(a) * r * 0.44f);
                    }
                    glEnd();
                    glBegin(GL_LINE_STRIP);
                    for (int s = -4; s <= 4; s++) {
                        float a = s * 0.22f;
                        glVertex2f(cx + r * 0.38f + std::cos(a) * r * 0.52f, cy + std::sin(a) * r * 0.70f);
                    }
                    glEnd();
                } else {
                    drawThickSeg(cx + r * 0.28f, cy - r * 0.46f, cx + r * 0.80f, cy + r * 0.46f, r * 0.11f, Color4(1.0f, 0.28f, 0.28f));
                    drawThickSeg(cx + r * 0.80f, cy - r * 0.46f, cx + r * 0.28f, cy + r * 0.46f, r * 0.11f, Color4(1.0f, 0.28f, 0.28f));
                }
                break;

            case 9: // Exit: Timber Portal Doorway + Bold Exit Arrow
                UIRenderer::drawRect(cx - r * 0.72f, cy - r * 0.74f, r * 0.84f, r * 1.48f, Color4(0.32f, 0.14f, 0.12f), true, fg);
                drawThickSeg(cx - r * 0.26f, cy, cx + r * 0.62f, cy, r * 0.13f, Color4(1.0f, 0.82f, 0.82f));
                glColor4f(1.0f, 0.82f, 0.82f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx + r * 0.86f, cy);
                glVertex2f(cx + r * 0.36f, cy - r * 0.42f);
                glVertex2f(cx + r * 0.36f, cy + r * 0.42f);
                glEnd();
                break;

            case 10: // Game Settings: Filled Metallic Cogwheel Gear + Cyan Core
                {
                    glColor4f(fg.r, fg.g, fg.b, 1.0f);
                    glBegin(GL_TRIANGLE_FAN);
                    glVertex2f(cx, cy);
                    for (int t = 0; t <= 16; t++) {
                        float a = 6.28318f * (float)t / 16.0f;
                        float rad = (t % 2 == 0) ? (r * 0.84f) : (r * 0.56f);
                        glVertex2f(cx + std::cos(a) * rad, cy + std::sin(a) * rad);
                    }
                    glEnd();
                    drawDisk(cx, cy, r * 0.36f, Color4(0.08f, 0.12f, 0.18f), 14);
                    drawDisk(cx, cy, r * 0.18f, Color4(0.96f, 0.82f, 0.30f), 12);
                }
                break;

            case 11: // Tier List Web Rows Bars (SSS -> S -> A)
                UIRenderer::drawRect(cx - r * 0.82f, cy - r * 0.72f, r * 0.46f, r * 0.40f, Color4(1.0f, 0.24f, 0.44f));
                UIRenderer::drawRect(cx - r * 0.30f, cy - r * 0.72f, r * 1.12f, r * 0.40f, Color4(1.0f, 0.24f, 0.44f, 0.38f), true, Color4(1.0f, 0.45f, 0.58f));
                UIRenderer::drawRect(cx - r * 0.82f, cy - r * 0.20f, r * 0.46f, r * 0.40f, Color4(1.0f, 0.74f, 0.22f));
                UIRenderer::drawRect(cx - r * 0.30f, cy - r * 0.20f, r * 0.90f, r * 0.40f, Color4(1.0f, 0.74f, 0.22f, 0.38f), true, Color4(1.0f, 0.82f, 0.34f));
                UIRenderer::drawRect(cx - r * 0.82f, cy + r * 0.32f, r * 0.46f, r * 0.40f, Color4(0.32f, 0.86f, 0.56f));
                UIRenderer::drawRect(cx - r * 0.30f, cy + r * 0.32f, r * 0.68f, r * 0.40f, Color4(0.32f, 0.86f, 0.56f, 0.38f), true, Color4(0.32f, 0.86f, 0.56f));
                break;

            case 12: // Resume Saved Battle: Radiant Shield + Play Triangle
                glColor4f(0.14f, 0.48f, 0.62f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx - r * 0.64f, cy - r * 0.74f);
                glVertex2f(cx + r * 0.64f, cy - r * 0.74f);
                glVertex2f(cx + r * 0.64f, cy + r * 0.16f);
                glVertex2f(cx,             cy + r * 0.78f);
                glVertex2f(cx - r * 0.64f, cy + r * 0.16f);
                glEnd();
                glColor4f(0.88f, 1.0f, 1.0f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx - r * 0.24f, cy - r * 0.38f);
                glVertex2f(cx - r * 0.24f, cy + r * 0.38f);
                glVertex2f(cx + r * 0.40f, cy);
                glEnd();
                break;

            case 13: // Soldier Gear & Armor: Imperial Knight Cuirass + Crimson Crest Helm
                {
                    // Shoulder Pauldrons & Steel Breastplate
                    glColor4f(0.40f, 0.88f, 1.0f, 1.0f);
                    glBegin(GL_POLYGON);
                    glVertex2f(cx - r * 0.84f, cy - r * 0.18f);
                    glVertex2f(cx - r * 0.36f, cy - r * 0.32f);
                    glVertex2f(cx,             cy - r * 0.16f);
                    glVertex2f(cx + r * 0.36f, cy - r * 0.32f);
                    glVertex2f(cx + r * 0.84f, cy - r * 0.18f);
                    glVertex2f(cx + r * 0.56f, cy + r * 0.78f);
                    glVertex2f(cx,             cy + r * 0.90f);
                    glVertex2f(cx - r * 0.56f, cy + r * 0.78f);
                    glEnd();
                    // Gold Chest Trim & Arc Core
                    UIRenderer::drawRect(cx - r * 0.40f, cy + r * 0.14f, r * 0.80f, r * 0.16f, Color4(1.0f, 0.86f, 0.28f));
                    UIRenderer::drawRect(cx - r * 0.16f, cy + r * 0.06f, r * 0.32f, r * 0.32f, Color4(0.10f, 0.16f, 0.28f));
                    // Knight Helmet & Crimson Plume above Cuirass
                    UIRenderer::drawRect(cx - r * 0.14f, cy - r * 0.96f, r * 0.28f, r * 0.36f, Color4(1.0f, 0.30f, 0.36f));
                    glColor4f(0.86f, 0.94f, 1.0f, 1.0f);
                    glBegin(GL_POLYGON);
                    glVertex2f(cx - r * 0.36f, cy - r * 0.28f);
                    glVertex2f(cx - r * 0.38f, cy - r * 0.62f);
                    glVertex2f(cx,             cy - r * 0.76f);
                    glVertex2f(cx + r * 0.38f, cy - r * 0.62f);
                    glVertex2f(cx + r * 0.36f, cy - r * 0.28f);
                    glEnd();
                    UIRenderer::drawRect(cx - r * 0.24f, cy - r * 0.50f, r * 0.48f, r * 0.11f, Color4(0.08f, 0.12f, 0.20f));
                }
                break;

            case 14: // Royal Mail: Wax-Sealed Heraldic Envelope
                UIRenderer::drawRect(cx - r * 0.84f, cy - r * 0.56f, r * 1.68f, r * 1.12f, Color4(0.95f, 0.90f, 0.72f), true, fg);
                drawThickSeg(cx - r * 0.82f, cy - r * 0.54f, cx, cy + r * 0.08f, r * 0.08f, Color4(0.45f, 0.28f, 0.08f));
                drawThickSeg(cx + r * 0.82f, cy - r * 0.54f, cx, cy + r * 0.08f, r * 0.08f, Color4(0.45f, 0.28f, 0.08f));
                drawDisk(cx, cy + r * 0.08f, r * 0.24f, Color4(0.86f, 0.16f, 0.20f), 12);
                drawDisk(cx, cy + r * 0.08f, r * 0.10f, Color4(1.0f, 0.86f, 0.30f), 10);
                break;

            case 15: // 7-Day Daily Check-In: Emerald & Gold Calendar Gift Plaque
                UIRenderer::drawRect(cx - r * 0.78f, cy - r * 0.62f, r * 1.56f, r * 1.34f, Color4(0.10f, 0.20f, 0.28f), true, fg);
                UIRenderer::drawRect(cx - r * 0.78f, cy - r * 0.62f, r * 1.56f, r * 0.36f, Color4(0.94f, 0.72f, 0.18f));
                UIRenderer::drawRect(cx - r * 0.48f, cy - r * 0.82f, r * 0.22f, r * 0.32f, Color4(0.95f, 0.95f, 1.0f));
                UIRenderer::drawRect(cx + r * 0.26f, cy - r * 0.82f, r * 0.22f, r * 0.32f, Color4(0.95f, 0.95f, 1.0f));
                drawDisk(cx, cy + r * 0.22f, r * 0.28f, Color4(1.0f, 0.86f, 0.24f), 12);
                break;

            case 16: // Co-op Twin Shields & Radiant Crown Link
                drawDisk(cx - r * 0.34f, cy + r * 0.08f, r * 0.44f, Color4(0.22f, 0.72f, 0.96f), 12);
                drawDisk(cx + r * 0.34f, cy + r * 0.08f, r * 0.44f, Color4(0.32f, 0.96f, 0.68f), 12);
                drawDisk(cx, cy - r * 0.12f, r * 0.28f, Color4(1.0f, 0.88f, 0.32f), 10);
                break;

            case 17: // Generals & Heroes: Golden Sovereign Crown + Heroic Upright Greatsword + Star Crest
                drawThickSeg(cx, cy + r * 0.76f, cx, cy - r * 0.68f, r * 0.13f, Color4(0.88f, 0.96f, 1.0f));
                drawThickSeg(cx - r * 0.42f, cy + r * 0.26f, cx + r * 0.42f, cy + r * 0.26f, r * 0.10f, Color4(1.0f, 0.84f, 0.24f));
                glColor4f(1.0f, 0.84f, 0.22f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx - r * 0.62f, cy - r * 0.12f); glVertex2f(cx - r * 0.72f, cy - r * 0.68f); glVertex2f(cx - r * 0.18f, cy - r * 0.34f);
                glVertex2f(cx - r * 0.26f, cy - r * 0.12f); glVertex2f(cx,             cy - r * 0.88f); glVertex2f(cx + r * 0.26f, cy - r * 0.12f);
                glVertex2f(cx + r * 0.18f, cy - r * 0.34f); glVertex2f(cx + r * 0.72f, cy - r * 0.68f); glVertex2f(cx + r * 0.62f, cy - r * 0.12f);
                glEnd();
                drawDisk(cx, cy + r * 0.66f, r * 0.18f, fg, 10);
                break;

            case 18: // Backpack & Gear Vault: Buckled Leather Adventurer Rucksack + Gold Clasp
                UIRenderer::drawRect(cx - r * 0.56f, cy - r * 0.64f, r * 1.12f, r * 0.26f, Color4(0.45f, 0.26f, 0.12f), true, fg);
                UIRenderer::drawRect(cx - r * 0.70f, cy - r * 0.44f, r * 1.40f, r * 1.14f, Color4(0.68f, 0.40f, 0.16f), true, fg);
                UIRenderer::drawRect(cx - r * 0.74f, cy - r * 0.48f, r * 1.48f, r * 0.48f, Color4(0.84f, 0.52f, 0.20f), true, Color4(1.0f, 0.90f, 0.42f));
                UIRenderer::drawRect(cx - r * 0.48f, cy + r * 0.12f, r * 0.96f, r * 0.46f, Color4(0.54f, 0.32f, 0.12f), true, fg);
                // Twin Gold Straps & Center Buckle
                UIRenderer::drawRect(cx - r * 0.42f, cy - r * 0.46f, r * 0.16f, r * 0.70f, Color4(1.0f, 0.84f, 0.28f));
                UIRenderer::drawRect(cx + r * 0.26f, cy - r * 0.46f, r * 0.16f, r * 0.70f, Color4(1.0f, 0.84f, 0.28f));
                UIRenderer::drawRect(cx - r * 0.14f, cy - r * 0.08f, r * 0.28f, r * 0.24f, Color4(1.0f, 0.92f, 0.45f), true, Color4(0.28f, 0.16f, 0.04f));
                break;

            case 19: // Unified Farm Hub: Stacked Coins + EXP Crystal + Forge Sparkle
                drawDisk(cx - r * 0.34f, cy + r * 0.28f, r * 0.36f, Color4(0.98f, 0.78f, 0.18f), 14);
                drawDisk(cx + r * 0.34f, cy + r * 0.28f, r * 0.36f, Color4(1.0f, 0.56f, 0.22f), 14);
                glColor4f(0.34f, 0.98f, 0.88f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx, cy - r * 0.86f);
                glVertex2f(cx + r * 0.44f, cy - r * 0.18f);
                glVertex2f(cx + r * 0.28f, cy + r * 0.52f);
                glVertex2f(cx - r * 0.28f, cy + r * 0.52f);
                glVertex2f(cx - r * 0.44f, cy - r * 0.18f);
                glEnd();
                drawDisk(cx, cy - r * 0.04f, r * 0.18f, Color4(0.95f, 1.0f, 0.98f), 10);
                break;

            case 20: // Farm EXP Archive: Glowing Emerald/Cyan Knowledge Crystal
                glColor4f(fg.r, fg.g, fg.b, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx, cy - r * 0.85f);
                glVertex2f(cx + r * 0.54f, cy - r * 0.12f);
                glVertex2f(cx + r * 0.36f, cy + r * 0.78f);
                glVertex2f(cx - r * 0.36f, cy + r * 0.78f);
                glVertex2f(cx - r * 0.54f, cy - r * 0.12f);
                glEnd();
                drawDisk(cx, cy + r * 0.08f, r * 0.24f, Color4(0.92f, 1.0f, 0.96f), 10);
                break;

            case 21: // Farm Forge Calyx: Heavy Iron Anvil + Glowing Hammer
                UIRenderer::drawRect(cx - r * 0.75f, cy + r * 0.28f, r * 1.50f, r * 0.44f, Color4(0.55f, 0.62f, 0.72f), true, fg);
                UIRenderer::drawRect(cx - r * 0.45f, cy - r * 0.08f, r * 0.90f, r * 0.38f, Color4(0.75f, 0.82f, 0.90f), true, fg);
                drawThickSeg(cx - r * 0.42f, cy - r * 0.72f, cx + r * 0.38f, cy - r * 0.16f, r * 0.12f, Color4(1.0f, 0.82f, 0.30f));
                UIRenderer::drawRect(cx - r * 0.66f, cy - r * 0.86f, r * 0.46f, r * 0.28f, fg);
                break;

            case 22: // Daily Quests: Astral Starlight Checklist Scroll
                UIRenderer::drawRect(cx - r * 0.64f, cy - r * 0.74f, r * 1.28f, r * 1.48f, Color4(0.10f, 0.22f, 0.36f), true, fg);
                UIRenderer::drawRect(cx - r * 0.42f, cy - r * 0.44f, r * 0.84f, r * 0.15f, Color4(0.65f, 0.95f, 1.0f));
                UIRenderer::drawRect(cx - r * 0.42f, cy - r * 0.12f, r * 0.84f, r * 0.15f, Color4(0.65f, 0.95f, 1.0f));
                UIRenderer::drawRect(cx - r * 0.42f, cy + r * 0.20f, r * 0.52f, r * 0.15f, Color4(0.45f, 1.0f, 0.68f));
                glColor4f(1.0f, 0.90f, 0.32f, 1.0f);
                glBegin(GL_TRIANGLES);
                glVertex2f(cx + r * 0.38f, cy - r * 0.02f); glVertex2f(cx + r * 0.24f, cy + r * 0.38f); glVertex2f(cx + r * 0.52f, cy + r * 0.38f);
                glVertex2f(cx + r * 0.38f, cy + r * 0.62f); glVertex2f(cx + r * 0.16f, cy + r * 0.22f); glVertex2f(cx + r * 0.60f, cy + r * 0.22f);
                glEnd();
                break;

            case 23: // Achievements: Golden Championship Trophy Chalice
                drawDisk(cx, cy - r * 0.24f, r * 0.54f, fg, 16);
                UIRenderer::drawRect(cx - r * 0.54f, cy - r * 0.68f, r * 1.08f, r * 0.48f, fg, true, Color4(1.0f, 0.95f, 0.55f));
                UIRenderer::drawRect(cx - r * 0.82f, cy - r * 0.54f, r * 0.28f, r * 0.34f, Color4(0, 0, 0, 0), true, fg);
                UIRenderer::drawRect(cx + r * 0.54f, cy - r * 0.54f, r * 0.28f, r * 0.34f, Color4(0, 0, 0, 0), true, fg);
                UIRenderer::drawRect(cx - r * 0.16f, cy + r * 0.24f, r * 0.32f, r * 0.36f, Color4(0.86f, 0.62f, 0.14f));
                UIRenderer::drawRect(cx - r * 0.46f, cy + r * 0.56f, r * 0.92f, r * 0.24f, fg, true, Color4(1.0f, 0.94f, 0.55f));
                drawDisk(cx, cy - r * 0.40f, r * 0.18f, Color4(0.42f, 0.94f, 1.0f), 10);
                break;

            case 24: // Main Quests: Heraldic Story Banner & Upright Blade
                glColor4f(0.14f, 0.42f, 0.34f, 1.0f);
                glBegin(GL_POLYGON);
                glVertex2f(cx - r * 0.64f, cy - r * 0.78f);
                glVertex2f(cx + r * 0.64f, cy - r * 0.78f);
                glVertex2f(cx + r * 0.64f, cy + r * 0.48f);
                glVertex2f(cx,             cy + r * 0.82f);
                glVertex2f(cx - r * 0.64f, cy + r * 0.48f);
                glEnd();
                UIRenderer::drawRect(cx - r * 0.72f, cy - r * 0.82f, r * 1.44f, r * 0.18f, fg);
                drawThickSeg(cx, cy - r * 0.52f, cx, cy + r * 0.52f, r * 0.10f, Color4(0.95f, 0.98f, 1.0f));
                drawThickSeg(cx - r * 0.34f, cy - r * 0.10f, cx + r * 0.34f, cy - r * 0.10f, r * 0.09f, Color4(1.0f, 0.88f, 0.34f));
                break;

            case 25: // Level Rewards: Crowned Royal Treasure Chest
                UIRenderer::drawRect(cx - r * 0.78f, cy - r * 0.48f, r * 1.56f, r * 0.42f, Color4(0.76f, 0.36f, 0.16f), true, fg);
                UIRenderer::drawRect(cx - r * 0.78f, cy - r * 0.06f, r * 1.56f, r * 0.76f, Color4(0.54f, 0.24f, 0.10f), true, fg);
                UIRenderer::drawRect(cx - r * 0.48f, cy - r * 0.48f, r * 0.18f, r * 1.18f, Color4(1.0f, 0.86f, 0.28f));
                UIRenderer::drawRect(cx + r * 0.30f, cy - r * 0.48f, r * 0.18f, r * 1.18f, Color4(1.0f, 0.86f, 0.28f));
                UIRenderer::drawRect(cx - r * 0.16f, cy - r * 0.14f, r * 0.32f, r * 0.28f, Color4(0.42f, 0.94f, 1.0f), true, Color4(1, 1, 1));
                break;
        }
        glLineWidth(1.0f);
    }

    void renderLoadoutModal(int screenW, int screenH, float scale, const UpgradeManager& upgrades) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.80f));
        float mw = std::min(880.0f * scale, (float)screenW - 32.0f);
        float mh = std::min(620.0f * scale, (float)screenH - 24.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.05f, 0.07f, 0.12f, 0.99f), true, Color4(0.42f, 0.92f, 1.0f));
        UIRenderer::drawRect(mx0, my0, mw, 48.0f * scale, Color4(0.09f, 0.14f, 0.22f, 0.98f), true, Color4(0.42f, 0.92f, 1.0f, 0.6f));
        UIRenderer::drawString("BATTLE SQUAD LOADOUT  —  CHOOSE 5 GENERALS & UP TO 25 SOLDIERS (USER & AI)",
                               mx0 + 18.0f * scale, my0 + 16.0f * scale, 11.4f * scale, Color4(1.0f, 0.90f, 0.36f));

        float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 9.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        int selGen = upgrades.battleLoadoutCustom ? upgrades.countLoadoutGenerals() : std::min(UpgradeManager::MAX_LOADOUT_GENERALS, (int)getLoadoutCandidatesRef(upgrades, 0).size());
        int selSol = upgrades.battleLoadoutCustom ? upgrades.countLoadoutSoldiers() : std::min(UpgradeManager::MAX_LOADOUT_SOLDIERS, (int)getLoadoutCandidatesRef(upgrades, 1).size());

        float tabY = my0 + 56.0f * scale, tabH = 34.0f * scale, tabW = 190.0f * scale;
        UIRenderer::drawRect(mx0 + 18.0f * scale, tabY, tabW, tabH,
                             loadoutTab == 0 ? Color4(0.16f, 0.34f, 0.52f, 0.98f) : Color4(0.09f, 0.12f, 0.19f, 0.94f),
                             true, loadoutTab == 0 ? Color4(1.0f, 0.88f, 0.30f) : Color4(0.32f, 0.42f, 0.58f));
        UIRenderer::drawStringCentered("1. GENERALS (" + std::to_string(selGen) + "/5)", mx0 + 18.0f * scale + tabW * 0.5f, tabY + 10.0f * scale, 9.2f * scale, Color4(1, 1, 1));

        UIRenderer::drawRect(mx0 + 216.0f * scale, tabY, tabW, tabH,
                             loadoutTab == 1 ? Color4(0.14f, 0.42f, 0.28f, 0.98f) : Color4(0.09f, 0.12f, 0.19f, 0.94f),
                             true, loadoutTab == 1 ? Color4(0.45f, 1.0f, 0.62f) : Color4(0.32f, 0.42f, 0.58f));
        UIRenderer::drawStringCentered("2. SOLDIERS (" + std::to_string(selSol) + "/25)", mx0 + 216.0f * scale + tabW * 0.5f, tabY + 10.0f * scale, 9.2f * scale, Color4(1, 1, 1));

        float autoW = 148.0f * scale, clrW = 112.0f * scale;
        float clrX = mx0 + mw - 18.0f * scale - clrW;
        float autoX = clrX - 8.0f * scale - autoW;
        UIRenderer::drawRect(autoX, tabY, autoW, tabH, Color4(0.14f, 0.36f, 0.48f, 0.96f), true, Color4(0.45f, 0.92f, 1.0f));
        UIRenderer::drawStringCentered("AUTO BEST 5+25", autoX + autoW * 0.5f, tabY + 10.0f * scale, 8.6f * scale, Color4(1, 1, 1));
        UIRenderer::drawRect(clrX, tabY, clrW, tabH, Color4(0.38f, 0.14f, 0.16f, 0.96f), true, Color4(1.0f, 0.48f, 0.46f));
        UIRenderer::drawStringCentered("CLEAR ALL", clrX + clrW * 0.5f, tabY + 10.0f * scale, 8.6f * scale, Color4(1, 1, 1));

        const auto& items = getLoadoutCandidatesRef(upgrades, loadoutTab);
        float gridX = mx0 + 18.0f * scale, gridY = my0 + 100.0f * scale;
        float gridW = mw - 36.0f * scale, gridH = mh - 144.0f * scale;
        int cols = 4;
        float gap = 8.0f * scale;
        float cw = (gridW - 3.0f * gap) / (float)cols;
        float ch = 66.0f * scale;
        int visRows = std::max(1, (int)(gridH / (ch + gap)));
        int totalRows = std::max(1, ((int)items.size() + cols - 1) / cols);
        int sc = std::clamp(loadoutScroll, 0, std::max(0, totalRows - visRows));

        for (int r = 0; r < visRows; r++) {
            int rr = sc + r;
            if (rr >= totalRows) break;
            for (int c = 0; c < cols; c++) {
                int idx = rr * cols + c;
                if (idx >= (int)items.size()) break;
                UnitType ut = items[idx];
                bool picked = upgrades.isUnitInBattleLoadout(ut);
                TierRank tr = GetUnitTierRank(ut);
                Color4 tc = GetTierRankColor(tr);
                float cx = gridX + (float)c * (cw + gap);
                float cy = gridY + (float)r * (ch + gap);
                UIRenderer::drawRect(cx, cy, cw, ch,
                                     picked ? Color4(0.11f, 0.28f, 0.18f, 0.96f) : Color4(0.07f, 0.09f, 0.14f, 0.92f),
                                     true, picked ? Color4(0.45f, 1.0f, 0.62f) : Color4(0.28f, 0.34f, 0.46f));
                UIRenderer::drawRect(cx + 6.0f * scale, cy + 6.0f * scale, 30.0f * scale, 18.0f * scale, GetTierRankBgColor(tr), true, tc);
                UIRenderer::drawStringCentered(GetTierRankLabel(tr), cx + 21.0f * scale, cy + 9.0f * scale, 7.6f * scale, tc);
                std::string nm = getLoadoutUnitName(ut);
                if (nm.size() > 16) nm = nm.substr(0, 15) + "..";
                UIRenderer::drawString(nm, cx + 42.0f * scale, cy + 9.0f * scale, 8.4f * scale, picked ? Color4(1, 1, 1) : Color4(0.70f, 0.76f, 0.84f));
                UIRenderer::drawString(picked ? "[IN SQUAD]" : "[BENCHED - CLICK ADD]", cx + 8.0f * scale, cy + 36.0f * scale, 7.6f * scale,
                                       picked ? Color4(0.45f, 1.0f, 0.65f) : Color4(0.56f, 0.64f, 0.76f));
            }
        }
        UIRenderer::drawString(loadoutToast.empty() ? "WHEEL TO SCROLL  |  AI & DECK ONLY DEPLOY SELECTED UNITS" : loadoutToast,
                               mx0 + 18.0f * scale, my0 + mh - 28.0f * scale, 8.8f * scale, Color4(0.68f, 0.92f, 1.0f));
    }

    void renderDailyModal(int screenW, int screenH, float scale, const UpgradeManager& upgrades) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.80f));
        float mw = std::min(780.0f * scale, (float)screenW - 32.0f);
        float mh = std::min(530.0f * scale, (float)screenH - 28.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.05f, 0.07f, 0.13f, 0.99f), true, Color4(0.42f, 0.92f, 1.0f));
        UIRenderer::drawRect(mx0, my0, mw, 48.0f * scale, Color4(0.09f, 0.14f, 0.24f, 0.98f), true, Color4(0.42f, 0.92f, 1.0f, 0.6f));
        UIRenderer::drawString("DAILY QUESTS  —  ASTRAL STONES: " + formatCurrency((int64_t)upgrades.astralStones),
                               mx0 + 20.0f * scale, my0 + 16.0f * scale, 11.2f * scale, Color4(0.56f, 0.96f, 1.0f));

        float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 9.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        float tabY = my0 + 58.0f * scale, tabH = 34.0f * scale;
        UIRenderer::drawString("COMPLETE DAILY TASKS FOR ASTRAL STONES (RESET DAILY)", mx0 + 20.0f * scale, tabY + 10.0f * scale,
                               8.8f * scale, Color4(0.76f, 0.90f, 1.0f));
        float allW = 160.0f * scale, allX = mx0 + mw - 20.0f * scale - allW;
        UIRenderer::drawRect(allX, tabY, allW, tabH, Color4(0.14f, 0.44f, 0.24f, 0.98f), true, Color4(0.48f, 1.0f, 0.64f));
        UIRenderer::drawStringCentered("CLAIM ALL", allX + allW * 0.5f, tabY + 10.0f * scale, 9.0f * scale, Color4(1, 1, 1));

        float listX = mx0 + 20.0f * scale, listY = my0 + 102.0f * scale;
        float listW = mw - 40.0f * scale;
        float rowH = 58.0f * scale, rowGap = 6.0f * scale;
        float claimW = 112.0f * scale, claimH = 34.0f * scale;
        const auto& defs = UpgradeManager::getDailyQuestDefs();
        for (int i = 0; i < UpgradeManager::DAILY_QUEST_COUNT; i++) {
            uint32_t prog = upgrades.getDailyQuestProgress(i);
            bool claimed = upgrades.isDailyQuestClaimed(i);
            bool ready = upgrades.canClaimDailyQuest(i);
            float ry = listY + (float)i * (rowH + rowGap);
            Color4 bg = claimed ? Color4(0.06f, 0.08f, 0.12f, 0.90f)
                                : (ready ? Color4(0.10f, 0.24f, 0.20f, 0.96f) : Color4(0.08f, 0.11f, 0.17f, 0.94f));
            Color4 bd = claimed ? Color4(0.28f, 0.34f, 0.44f)
                                : (ready ? Color4(0.45f, 1.0f, 0.65f) : Color4(0.36f, 0.56f, 0.80f));
            UIRenderer::drawRect(listX, ry, listW, rowH, bg, true, bd);
            UIRenderer::drawString(defs[i].title, listX + 14.0f * scale, ry + 9.0f * scale, 9.6f * scale,
                                   ready ? Color4(1.0f, 0.94f, 0.42f) : Color4(0.92f, 0.96f, 1.0f));
            UIRenderer::drawString(std::string(defs[i].desc) + "   (" + std::to_string(std::min(prog, defs[i].target)) + "/" + std::to_string(defs[i].target) + ")",
                                   listX + 14.0f * scale, ry + 30.0f * scale, 8.0f * scale, Color4(0.70f, 0.84f, 0.98f));
            UIRenderer::drawString("+" + std::to_string(defs[i].stoneReward) + " STONES",
                                   listX + listW - claimW - 140.0f * scale, ry + 20.0f * scale, 9.0f * scale, Color4(0.45f, 0.94f, 1.0f));
            float cx = listX + listW - claimW - 12.0f * scale;
            float cy = ry + (rowH - claimH) * 0.5f;
            Color4 cBg = claimed ? Color4(0.16f, 0.19f, 0.25f) : (ready ? Color4(0.16f, 0.54f, 0.28f) : Color4(0.18f, 0.20f, 0.28f));
            UIRenderer::drawRect(cx, cy, claimW, claimH, cBg, true, bd);
            UIRenderer::drawStringCentered(claimed ? "CLAIMED" : (ready ? "CLAIM!" : "LOCKED"),
                                           cx + claimW * 0.5f, cy + 10.0f * scale, 8.6f * scale, Color4(1, 1, 1));
        }
        UIRenderer::drawString(questModalMsg.empty() ? "SPEND ASTRAL STONES ON CHARACTER & WEAPON BANNERS (0.5% GOLD!)" : questModalMsg,
                               mx0 + 20.0f * scale, my0 + mh - 28.0f * scale, 8.2f * scale, Color4(0.60f, 0.94f, 1.0f));
    }

    void renderAchieveModal(int screenW, int screenH, float scale, const UpgradeManager& upgrades) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.80f));
        float mw = std::min(860.0f * scale, (float)screenW - 32.0f);
        float mh = std::min(600.0f * scale, (float)screenH - 28.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.05f, 0.06f, 0.10f, 0.99f), true, Color4(1.0f, 0.84f, 0.28f));
        UIRenderer::drawRect(mx0, my0, mw, 48.0f * scale, Color4(0.18f, 0.13f, 0.06f, 0.98f), true, Color4(1.0f, 0.84f, 0.28f, 0.6f));
        int doneTrophies = upgrades.countClaimedAchievementTrophies();
        UIRenderer::drawString("ACHIEVEMENTS (" + std::to_string(doneTrophies) + "/" + std::to_string(UpgradeManager::ACHIEVEMENT_TOTAL_TROPHIES)
                               + " TROPHIES)  -  ASTRAL STONES: " + formatCurrency((int64_t)upgrades.astralStones),
                               mx0 + 20.0f * scale, my0 + 16.0f * scale, 10.6f * scale, Color4(1.0f, 0.92f, 0.48f));

        float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 9.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        float listX = mx0 + 20.0f * scale, listY = my0 + 104.0f * scale;
        float listW = mw - 40.0f * scale, listH = mh - 148.0f * scale;
        float rowH = 66.0f * scale, rowGap = 7.0f * scale;
        int visRows = std::max(1, (int)(listH / (rowH + rowGap)));
        int sc = std::clamp(achieveScroll, 0, std::max(0, UpgradeManager::ACHIEVEMENT_COUNT - visRows));

        float tabY = my0 + 58.0f * scale, tabH = 34.0f * scale;
        UIRenderer::drawRect(mx0 + 20.0f * scale, tabY, 84.0f * scale, tabH, Color4(0.10f, 0.14f, 0.22f), true, Color4(0.45f, 0.72f, 0.95f));
        UIRenderer::drawStringCentered("< PREV", mx0 + 62.0f * scale, tabY + 10.0f * scale, 8.0f * scale, Color4(1, 1, 1));
        UIRenderer::drawRect(mx0 + 110.0f * scale, tabY, 84.0f * scale, tabH, Color4(0.10f, 0.14f, 0.22f), true, Color4(0.45f, 0.72f, 0.95f));
        UIRenderer::drawStringCentered("NEXT >", mx0 + 152.0f * scale, tabY + 10.0f * scale, 8.0f * scale, Color4(1, 1, 1));

        // 4-Tier Legend Strip: Bronze +10 | Silver +15 | Gold +20 | Diamond +30
        static const char* kTierShort[4] = { "BRONZE +10", "SILVER +15", "GOLD +20", "DIAMOND +30" };
        float legX = mx0 + 204.0f * scale;
        for (int t = 0; t < 4; t++) {
            Color4 tc = getAchieveTierColor(t);
            float lw = 104.0f * scale;
            UIRenderer::drawRect(legX + t * (lw + 6.0f * scale), tabY + 3.0f * scale, lw, tabH - 6.0f * scale,
                                 Color4(tc.r * 0.18f, tc.g * 0.18f, tc.b * 0.18f, 0.95f), true, tc);
            UIRenderer::drawStringCentered(kTierShort[t], legX + t * (lw + 6.0f * scale) + lw * 0.5f, tabY + 10.5f * scale, 7.2f * scale, tc);
        }

        float allW = 160.0f * scale, allX = mx0 + mw - 20.0f * scale - allW;
        UIRenderer::drawRect(allX, tabY, allW, tabH, Color4(0.14f, 0.44f, 0.24f, 0.98f), true, Color4(0.48f, 1.0f, 0.64f));
        UIRenderer::drawStringCentered("CLAIM ALL", allX + allW * 0.5f, tabY + 10.0f * scale, 9.0f * scale, Color4(1, 1, 1));

        float claimW = 112.0f * scale, claimH = 34.0f * scale;
        const auto& defs = UpgradeManager::getAchievementDefs();
        static const char* kTierPip[4] = { "B", "S", "G", "D" };
        for (int r = 0; r < visRows; r++) {
            int idx = sc + r;
            if (idx >= UpgradeManager::ACHIEVEMENT_COUNT) break;
            uint32_t prog = upgrades.getAchievementProgress(idx);
            int claimedTier = upgrades.getAchievementClaimedTier(idx);
            int unlockedTier = upgrades.getAchievementUnlockedTier(idx);
            bool maxed = (claimedTier >= UpgradeManager::ACHIEVEMENT_TIER_COUNT);
            int activeTier = maxed ? 3 : claimedTier;
            uint32_t target = defs[idx].targets[activeTier];
            bool ready = upgrades.canClaimAchievement(idx);
            Color4 tierCol = getAchieveTierColor(activeTier);

            float ry = listY + (float)r * (rowH + rowGap);
            Color4 bg = maxed ? Color4(0.06f, 0.11f, 0.14f, 0.92f)
                              : (ready ? Color4(0.12f, 0.22f, 0.14f, 0.97f) : Color4(0.08f, 0.10f, 0.15f, 0.95f));
            Color4 bd = maxed ? Color4(0.42f, 0.94f, 1.00f, 0.80f)
                              : (ready ? Color4(0.48f, 1.00f, 0.64f) : Color4(tierCol.r * 0.65f, tierCol.g * 0.65f, tierCol.b * 0.65f, 0.85f));
            UIRenderer::drawRect(listX, ry, listW, rowH, bg, true, bd);

            // Left Tier Emblem Plaque
            float embS = rowH - 14.0f * scale;
            float embX = listX + 10.0f * scale, embY = ry + 7.0f * scale;
            UIRenderer::drawRect(embX, embY, embS, embS,
                                 Color4(tierCol.r * 0.22f, tierCol.g * 0.22f, tierCol.b * 0.22f, 0.98f), true, tierCol);
            drawButtonIcon(23, embX + embS * 0.5f, embY + embS * 0.42f, embS * 0.28f, tierCol);
            UIRenderer::drawStringCentered(maxed ? "MAX" : UpgradeManager::getAchievementTierName(activeTier),
                                           embX + embS * 0.5f, embY + embS - 11.5f * scale, 6.4f * scale, tierCol);

            // Title + Tier Badge + 4 Tier Pips (B / S / G / D)
            float textX = embX + embS + 12.0f * scale;
            std::string titleStr = std::to_string(idx + 1) + ". " + std::string(defs[idx].title)
                + (maxed ? "  [DIAMOND MASTERED]" : ("  [" + std::string(UpgradeManager::getAchievementTierName(activeTier)) + "]"));
            UIRenderer::drawString(titleStr, textX, ry + 8.0f * scale, 9.2f * scale, ready ? Color4(1.0f, 0.95f, 0.42f) : tierCol);

            // 4 Miniature Tier Pips
            float pipStartX = listX + listW - claimW - 220.0f * scale;
            for (int t = 0; t < 4; t++) {
                Color4 pc = getAchieveTierColor(t);
                bool pClaimed = (t < claimedTier);
                bool pReady = (t >= claimedTier && t < unlockedTier);
                float px = pipStartX + (float)t * 24.0f * scale;
                float py = ry + 8.0f * scale;
                Color4 pBg = pClaimed ? Color4(pc.r * 0.55f, pc.g * 0.55f, pc.b * 0.55f, 0.98f)
                                      : (pReady ? Color4(0.16f, 0.56f, 0.28f, 0.98f) : Color4(0.10f, 0.12f, 0.17f, 0.95f));
                Color4 pBd = (pClaimed || pReady) ? pc : Color4(0.30f, 0.34f, 0.42f);
                UIRenderer::drawRect(px, py, 20.0f * scale, 16.0f * scale, pBg, true, pBd);
                UIRenderer::drawStringCentered(kTierPip[t], px + 10.0f * scale, py + 2.5f * scale, 7.0f * scale, Color4(1, 1, 1));
            }

            // Description + Progress Bar
            UIRenderer::drawString(std::string(defs[idx].desc) + "   (" + std::to_string(std::min(prog, target)) + "/" + std::to_string(target) + ")",
                                   textX, ry + 27.0f * scale, 7.8f * scale, Color4(0.76f, 0.86f, 0.96f));
            float pBarW = std::max(120.0f * scale, pipStartX - textX - 18.0f * scale);
            float pBarY = ry + rowH - 13.0f * scale;
            float pct = std::clamp((float)prog / (float)std::max(1u, target), 0.0f, 1.0f);
            UIRenderer::drawRect(textX, pBarY, pBarW, 6.0f * scale, Color4(0.04f, 0.06f, 0.10f), true, Color4(0.28f, 0.36f, 0.48f));
            if (pct > 0.005f) {
                UIRenderer::drawRect(textX + 1.0f, pBarY + 1.0f, std::max(0.0f, (pBarW - 2.0f) * pct), 6.0f * scale - 2.0f, tierCol);
            }

            // Stone Reward Label + Claim Button
            if (maxed) {
                UIRenderer::drawString("ALL 4 TIERS", listX + listW - claimW - 114.0f * scale, ry + 32.0f * scale, 8.2f * scale, Color4(0.42f, 0.94f, 1.00f));
            } else {
                uint64_t rew = UpgradeManager::getAchievementTierReward(activeTier);
                UIRenderer::drawString("+" + std::to_string(rew) + " STONES",
                                       listX + listW - claimW - 114.0f * scale, ry + 32.0f * scale, 8.8f * scale, tierCol);
            }

            float cx = listX + listW - claimW - 12.0f * scale;
            float cy = ry + (rowH - claimH) * 0.5f;
            Color4 cBg = maxed ? Color4(0.12f, 0.22f, 0.28f) : (ready ? Color4(0.16f, 0.56f, 0.28f) : Color4(0.16f, 0.18f, 0.25f));
            UIRenderer::drawRect(cx, cy, claimW, claimH, cBg, true, bd);
            UIRenderer::drawStringCentered(maxed ? "MAXED" : (ready ? "CLAIM!" : "LOCKED"),
                                           cx + claimW * 0.5f, cy + 10.0f * scale, 8.6f * scale, Color4(1, 1, 1));
        }
        UIRenderer::drawString(questModalMsg.empty() ? "EACH ACHIEVEMENT HAS 4 TIERS: BRONZE (+10), SILVER (+15), GOLD (+20), DIAMOND (+30)!" : questModalMsg,
                               mx0 + 20.0f * scale, my0 + mh - 28.0f * scale, 8.1f * scale, Color4(1.0f, 0.90f, 0.50f));
    }

    void renderMainQuestModal(int screenW, int screenH, float scale, const UpgradeManager& upgrades) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.80f));
        float mw = std::min(840.0f * scale, (float)screenW - 32.0f);
        float mh = std::min(590.0f * scale, (float)screenH - 28.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.05f, 0.08f, 0.12f, 0.99f), true, Color4(0.36f, 0.96f, 0.68f));
        UIRenderer::drawRect(mx0, my0, mw, 48.0f * scale, Color4(0.07f, 0.18f, 0.16f, 0.98f), true, Color4(0.36f, 0.96f, 0.68f, 0.65f));
        int mqDone = (int)upgrades.countClaimedMainQuestsHelper();
        UIRenderer::drawString("MAIN STORY QUESTS (" + std::to_string(mqDone) + "/24)  -  CITADEL EXP & ASTRAL STONES",
                               mx0 + 20.0f * scale, my0 + 16.0f * scale, 10.8f * scale, Color4(0.54f, 1.0f, 0.76f));

        float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 9.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        float listX = mx0 + 20.0f * scale, listY = my0 + 104.0f * scale;
        float listW = mw - 40.0f * scale, listH = mh - 148.0f * scale;
        float rowH = 62.0f * scale, rowGap = 7.0f * scale;
        int visRows = std::max(1, (int)(listH / (rowH + rowGap)));
        int sc = std::clamp(mainQuestScroll, 0, std::max(0, UpgradeManager::MAIN_QUEST_COUNT - visRows));

        float tabY = my0 + 58.0f * scale, tabH = 34.0f * scale;
        UIRenderer::drawRect(mx0 + 20.0f * scale, tabY, 92.0f * scale, tabH, Color4(0.10f, 0.14f, 0.22f), true, Color4(0.45f, 0.72f, 0.95f));
        UIRenderer::drawStringCentered("< PREV", mx0 + 66.0f * scale, tabY + 10.0f * scale, 8.2f * scale, Color4(1, 1, 1));
        UIRenderer::drawRect(mx0 + 120.0f * scale, tabY, 92.0f * scale, tabH, Color4(0.10f, 0.14f, 0.22f), true, Color4(0.45f, 0.72f, 0.95f));
        UIRenderer::drawStringCentered("NEXT >", mx0 + 166.0f * scale, tabY + 10.0f * scale, 8.2f * scale, Color4(1, 1, 1));
        UIRenderer::drawString("CHAPTERS #" + std::to_string(sc + 1) + "-" + std::to_string(std::min(UpgradeManager::MAIN_QUEST_COUNT, sc + visRows)) + " OF 24 (SCROLL WHEEL)",
                               mx0 + 224.0f * scale, tabY + 11.0f * scale, 8.0f * scale, Color4(0.76f, 0.92f, 0.88f));
        float allW = 160.0f * scale, allX = mx0 + mw - 20.0f * scale - allW;
        UIRenderer::drawRect(allX, tabY, allW, tabH, Color4(0.14f, 0.44f, 0.24f, 0.98f), true, Color4(0.48f, 1.0f, 0.64f));
        UIRenderer::drawStringCentered("CLAIM ALL", allX + allW * 0.5f, tabY + 10.0f * scale, 9.0f * scale, Color4(1, 1, 1));

        float claimW = 112.0f * scale, claimH = 34.0f * scale;
        const auto& defs = UpgradeManager::getMainQuestDefs();
        for (int r = 0; r < visRows; r++) {
            int idx = sc + r;
            if (idx >= UpgradeManager::MAIN_QUEST_COUNT) break;
            uint32_t prog = upgrades.getMainQuestProgress(idx);
            bool claimed = upgrades.isMainQuestClaimed(idx);
            bool ready = upgrades.canClaimMainQuest(idx);
            float ry = listY + (float)r * (rowH + rowGap);
            Color4 bg = claimed ? Color4(0.06f, 0.08f, 0.12f, 0.90f)
                                : (ready ? Color4(0.10f, 0.25f, 0.22f, 0.96f) : Color4(0.08f, 0.11f, 0.17f, 0.94f));
            Color4 bd = claimed ? Color4(0.28f, 0.34f, 0.44f)
                                : (ready ? Color4(0.45f, 1.0f, 0.65f) : Color4(0.36f, 0.60f, 0.88f));
            UIRenderer::drawRect(listX, ry, listW, rowH, bg, true, bd);
            UIRenderer::drawString(defs[idx].title, listX + 14.0f * scale, ry + 10.0f * scale, 9.4f * scale,
                                   ready ? Color4(1.0f, 0.94f, 0.42f) : Color4(0.92f, 0.96f, 1.0f));
            UIRenderer::drawString(std::string(defs[idx].desc) + "   (" + std::to_string(std::min(prog, defs[idx].target)) + "/" + std::to_string(defs[idx].target) + ")",
                                   listX + 14.0f * scale, ry + 32.0f * scale, 8.0f * scale, Color4(0.72f, 0.86f, 0.98f));
            UIRenderer::drawString("+" + std::to_string(defs[idx].citadelExpReward) + " EXP | +" + std::to_string(defs[idx].stoneReward) + " STN",
                                   listX + listW - claimW - 196.0f * scale, ry + 22.0f * scale, 8.4f * scale, Color4(0.48f, 0.96f, 1.0f));
            float cx = listX + listW - claimW - 12.0f * scale;
            float cy = ry + (rowH - claimH) * 0.5f;
            Color4 cBg = claimed ? Color4(0.16f, 0.19f, 0.25f) : (ready ? Color4(0.16f, 0.54f, 0.28f) : Color4(0.18f, 0.20f, 0.28f));
            UIRenderer::drawRect(cx, cy, claimW, claimH, cBg, true, bd);
            UIRenderer::drawStringCentered(claimed ? "CLAIMED" : (ready ? "CLAIM!" : "LOCKED"),
                                           cx + claimW * 0.5f, cy + 10.0f * scale, 8.6f * scale, Color4(1, 1, 1));
        }
        UIRenderer::drawString(questModalMsg.empty() ? "COMPLETE MAIN STORY CHAPTERS TO EARN CITADEL EXP, COINS & ASTRAL STONES!" : questModalMsg,
                               mx0 + 20.0f * scale, my0 + mh - 28.0f * scale, 8.2f * scale, Color4(0.58f, 0.98f, 0.78f));
    }

    void renderLevelRewardModal(int screenW, int screenH, float scale, const UpgradeManager& upgrades) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.80f));
        float mw = std::min(860.0f * scale, (float)screenW - 32.0f);
        float mh = std::min(600.0f * scale, (float)screenH - 28.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.06f, 0.07f, 0.12f, 0.99f), true, Color4(0.96f, 0.56f, 0.28f));
        UIRenderer::drawRect(mx0, my0, mw, 48.0f * scale, Color4(0.18f, 0.10f, 0.08f, 0.98f), true, Color4(0.96f, 0.56f, 0.28f, 0.65f));
        UIRenderer::drawString("CITADEL LEVEL REWARDS (LV." + std::to_string(upgrades.citadelLevel) + "/2000)",
                               mx0 + 20.0f * scale, my0 + 16.0f * scale, 11.2f * scale, Color4(1.0f, 0.84f, 0.44f));

        float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 9.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        float barY = my0 + 56.0f * scale, barH = 44.0f * scale;
        float barW = mw - 40.0f * scale;
        int lv = upgrades.citadelLevel;
        uint64_t need = UpgradeManager::getCitadelExpForNextLevel(lv);
        float pct = (lv >= UpgradeManager::MAX_CITADEL_LEVEL) ? 1.0f : std::clamp((float)upgrades.citadelExp / (float)std::max<uint64_t>(1ULL, need), 0.0f, 1.0f);
        UIRenderer::drawRect(mx0 + 20.0f * scale, barY, barW, barH, Color4(0.06f, 0.10f, 0.17f, 0.96f), true, Color4(0.96f, 0.62f, 0.30f));
        UIRenderer::drawRect(mx0 + 22.0f * scale, barY + 2.0f * scale, std::max(0.0f, (barW - 4.0f * scale) * pct), barH - 4.0f * scale, Color4(0.42f, 0.22f, 0.10f, 0.65f));
        char cBuf[180];
        std::snprintf(cBuf, sizeof(cBuf), "CITADEL LV.%d / 2000  |  EXP: %llu / %llu  |  MAX STAMINA: %d (LV.1=60, +20/5LV, MAX +600)",
                      lv, (unsigned long long)upgrades.citadelExp, (unsigned long long)need, upgrades.getMaxFarmStamina());
        UIRenderer::drawString(cBuf, mx0 + 30.0f * scale, barY + 8.0f * scale, 8.2f * scale, Color4(0.96f, 0.96f, 1.0f));
        UIRenderer::drawString("EXP SOURCES:  CAMPAIGN +20   |   FARM +50   |   BOSS +200   |   MAIN QUESTS (+60 TO +2,000)",
                               mx0 + 30.0f * scale, barY + 25.5f * scale, 7.6f * scale, Color4(0.98f, 0.80f, 0.50f));

        float listX = mx0 + 20.0f * scale, listY = my0 + 110.0f * scale;
        float listW = mw - 40.0f * scale, listH = mh - 152.0f * scale;
        int lvReady = upgrades.countClaimableCitadelRewards();

        // Top Milestone Summary Box
        float sumH = 148.0f * scale;
        UIRenderer::drawRect(listX, listY, listW, sumH, Color4(0.07f, 0.09f, 0.15f, 0.95f), true, Color4(0.42f, 0.56f, 0.78f));
        UIRenderer::drawString("MILESTONE TIERS (LV.2 - LV.2000):", listX + 14.0f * scale, listY + 10.0f * scale, 9.2f * scale, Color4(1.0f, 0.90f, 0.42f));
        UIRenderer::drawString("- Every Level:   +80 Astral Stones, +5,000 Coins", listX + 16.0f * scale, listY + 32.0f * scale, 8.0f * scale, Color4(0.86f, 0.95f, 1.0f));
        UIRenderer::drawString("- Every 5 Lv:    +20 Max Stamina (Cap +600), +160 Stones, +15,000 Coins", listX + 16.0f * scale, listY + 52.0f * scale, 8.0f * scale, Color4(0.86f, 0.95f, 1.0f));
        UIRenderer::drawString("- Every 10 Lv:   +320 Stones, +40,000 Coins, +10 Hero Stones", listX + 16.0f * scale, listY + 72.0f * scale, 8.0f * scale, Color4(0.56f, 0.96f, 1.0f));
        UIRenderer::drawString("- Every 50 Lv:   +800 Stones, +100,000 Coins, +25 Hero Stones, +1 Recruit Pass", listX + 16.0f * scale, listY + 92.0f * scale, 8.0f * scale, Color4(0.56f, 1.0f, 0.72f));
        UIRenderer::drawString("- Lv.2000 Apex:  +3,200 Stones, +500,000 Coins, +200 Hero Stones, +5 Passes & Tickets", listX + 16.0f * scale, listY + 112.0f * scale, 8.0f * scale, Color4(1.0f, 0.82f, 0.30f));

        // Scrollable Level Reward Ladder Preview
        float ladY = listY + sumH + 8.0f * scale;
        float ladH = listH - sumH - 62.0f * scale;
        float rH = 32.0f * scale, rGap = 4.0f * scale;
        int visLvs = std::max(1, (int)(ladH / (rH + rGap)));
        int startLv = std::clamp(levelRewardScroll + 2, 2, std::max(2, UpgradeManager::MAX_CITADEL_LEVEL - visLvs + 1));
        for (int i = 0; i < visLvs; i++) {
            int checkLv = startLv + i;
            if (checkLv > UpgradeManager::MAX_CITADEL_LEVEL) break;
            auto r = UpgradeManager::getCitadelLevelReward(checkLv);
            bool claimed = (checkLv <= upgrades.citadelRewardClaimedUpTo);
            bool ready = (!claimed && checkLv <= upgrades.citadelLevel);
            float ry = ladY + (float)i * (rH + rGap);
            Color4 rBg = claimed ? Color4(0.06f, 0.08f, 0.12f, 0.90f)
                                 : (ready ? Color4(0.12f, 0.26f, 0.18f, 0.96f) : Color4(0.08f, 0.11f, 0.16f, 0.94f));
            Color4 rBd = claimed ? Color4(0.28f, 0.34f, 0.44f)
                                 : (ready ? Color4(0.45f, 1.0f, 0.65f) : Color4(0.34f, 0.48f, 0.68f));
            UIRenderer::drawRect(listX, ry, listW, rH, rBg, true, rBd);
            UIRenderer::drawString("CITADEL LV." + std::to_string(checkLv), listX + 12.0f * scale, ry + 9.0f * scale, 8.6f * scale,
                                   ready ? Color4(1.0f, 0.92f, 0.42f) : Color4(0.90f, 0.95f, 1.0f));
            std::string rTxt = "+" + std::to_string(r.astralStones) + " STN  |  +" + formatCurrency(r.coins) + "C"
                + (r.enhStones > 0 ? ("  |  +" + std::to_string(r.enhStones) + " HERO STN") : "")
                + (r.passes > 0 ? ("  |  +" + std::to_string(r.passes) + " PASS") : "")
                + (r.tickets > 0 ? ("  |  +" + std::to_string(r.tickets) + " TKT") : "");
            UIRenderer::drawString(rTxt, listX + 150.0f * scale, ry + 9.5f * scale, 8.0f * scale, Color4(0.56f, 0.94f, 1.0f));
            UIRenderer::drawString(claimed ? "[CLAIMED]" : (ready ? "[READY]" : "[LOCKED]"),
                                   listX + listW - 92.0f * scale, ry + 9.5f * scale, 8.0f * scale,
                                   claimed ? Color4(0.55f, 0.60f, 0.68f) : (ready ? Color4(0.45f, 1.0f, 0.62f) : Color4(0.62f, 0.68f, 0.78f)));
        }

        float btnY = listY + listH - 46.0f * scale, btnH = 38.0f * scale;
        float nxtW = 240.0f * scale, allLvW = 260.0f * scale;
        UIRenderer::drawRect(listX, btnY, nxtW, btnH, lvReady > 0 ? Color4(0.16f, 0.46f, 0.28f) : Color4(0.16f, 0.19f, 0.24f),
                             true, lvReady > 0 ? Color4(0.48f, 1.0f, 0.68f) : Color4(0.32f, 0.38f, 0.46f));
        UIRenderer::drawStringCentered("CLAIM NEXT LV", listX + nxtW * 0.5f, btnY + 12.0f * scale, 9.2f * scale, Color4(1, 1, 1));
        UIRenderer::drawRect(listX + nxtW + 14.0f * scale, btnY, allLvW, btnH, lvReady > 0 ? Color4(0.24f, 0.42f, 0.62f) : Color4(0.16f, 0.19f, 0.24f),
                             true, lvReady > 0 ? Color4(0.48f, 0.96f, 1.0f) : Color4(0.32f, 0.38f, 0.46f));
        UIRenderer::drawStringCentered("CLAIM ALL (" + std::to_string(lvReady) + " LVS)",
                                       listX + nxtW + 14.0f * scale + allLvW * 0.5f, btnY + 12.0f * scale, 9.2f * scale, Color4(1, 1, 1));

        float upW = 72.0f * scale;
        float scUpX = listX + listW - upW * 2.0f - 8.0f * scale;
        float scDnX = listX + listW - upW;
        UIRenderer::drawRect(scUpX, btnY, upW, btnH, Color4(0.10f, 0.15f, 0.24f), true, Color4(0.45f, 0.72f, 0.95f));
        UIRenderer::drawStringCentered("< UP", scUpX + upW * 0.5f, btnY + 12.0f * scale, 8.4f * scale, Color4(1, 1, 1));
        UIRenderer::drawRect(scDnX, btnY, upW, btnH, Color4(0.10f, 0.15f, 0.24f), true, Color4(0.45f, 0.72f, 0.95f));
        UIRenderer::drawStringCentered("DN >", scDnX + upW * 0.5f, btnY + 12.0f * scale, 8.4f * scale, Color4(1, 1, 1));

        UIRenderer::drawString(questModalMsg.empty() ? ("CLAIMED UP TO LV." + std::to_string(upgrades.citadelRewardClaimedUpTo) + "  |  PENDING: " + std::to_string(lvReady) + " LEVELS (WHEEL TO SCROLL)") : questModalMsg,
                               mx0 + 20.0f * scale, my0 + mh - 28.0f * scale, 8.2f * scale, Color4(1.0f, 0.86f, 0.48f));
    }

    void renderMailModal(int screenW, int screenH, float scale, const UpgradeManager& upgrades) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.78f));
        float mw = std::min(780.0f * scale, (float)screenW - 40.0f);
        float mh = std::min(480.0f * scale, (float)screenH - 40.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.06f, 0.09f, 0.14f, 0.99f), true, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawRect(mx0, my0, mw, 50.0f * scale, Color4(0.11f, 0.16f, 0.24f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.7f));
        drawButtonIcon(14, mx0 + 24.0f * scale, my0 + 25.0f * scale, 11.0f * scale, Color4(1.0f, 0.88f, 0.35f));
        UIRenderer::drawString("ROYAL CITADEL MAILBOX  //  TREASURY GRANTS & SYSTEM NOTICES", mx0 + 46.0f * scale, my0 + 17.0f * scale, 13.5f * scale, Color4(1.0f, 0.88f, 0.35f));

        float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        const auto& mails = UpgradeManager::getMailboxEntries();
        int sel = std::clamp(mailSelectedIdx, 0, (int)mails.size() - 1);
        float listX = mx0 + 18.0f * scale, listW = 285.0f * scale, startY = my0 + 66.0f * scale;
        float rowH = 56.0f * scale, rowGap = 7.0f * scale;
        for (int i = 0; i < (int)mails.size(); i++) {
            float ry = startY + (float)i * (rowH + rowGap);
            bool active = (i == sel);
            bool claimed = upgrades.isMailClaimed(i);
            Color4 bg = active ? Color4(0.16f, 0.24f, 0.36f, 0.98f) : Color4(0.09f, 0.12f, 0.18f, 0.95f);
            Color4 bd = active ? Color4(1.0f, 0.85f, 0.25f) : (claimed ? Color4(0.30f, 0.36f, 0.45f) : Color4(0.42f, 0.96f, 0.58f));
            UIRenderer::drawRect(listX, ry, listW, rowH, bg, true, bd);
            UIRenderer::drawString(mails[i].title, listX + 10.0f * scale, ry + 8.0f * scale, 8.8f * scale, Color4(0.96f, 0.97f, 1.0f));
            UIRenderer::drawString("REWARD: +" + formatCurrency(mails[i].coinReward) + " C",
                                   listX + 10.0f * scale, ry + 30.0f * scale, 8.2f * scale,
                                   claimed ? Color4(0.55f, 0.62f, 0.70f) : Color4(1.0f, 0.88f, 0.30f));
            UIRenderer::drawString(claimed ? "[CLAIMED]" : "[NEW]", listX + listW - 68.0f * scale, ry + 30.0f * scale, 8.0f * scale,
                                   claimed ? Color4(0.55f, 0.62f, 0.70f) : Color4(0.42f, 1.0f, 0.58f));
        }

        // Right Reader Pane
        float rightX = listX + listW + 16.0f * scale;
        float rightW = mw - (rightX - mx0) - 18.0f * scale;
        float paneH = mh - 142.0f * scale;
        UIRenderer::drawRect(rightX, startY, rightW, paneH, Color4(0.04f, 0.06f, 0.11f, 0.96f), true, Color4(0.36f, 0.52f, 0.74f));
        UIRenderer::drawString(mails[sel].title, rightX + 16.0f * scale, startY + 14.0f * scale, 12.0f * scale, Color4(1.0f, 0.90f, 0.38f));
        UIRenderer::drawString(std::string("FROM: ") + mails[sel].sender, rightX + 16.0f * scale, startY + 38.0f * scale, 9.0f * scale, Color4(0.52f, 0.88f, 1.0f));
        UIRenderer::drawRect(rightX + 16.0f * scale, startY + 58.0f * scale, rightW - 32.0f * scale, 1.5f, Color4(0.45f, 0.62f, 0.85f, 0.45f));

        // Word wrap mail body inside reader pane
        std::string body = mails[sel].body;
        size_t pos = 0;
        float lineY = startY + 74.0f * scale;
        const size_t maxCols = 48;
        while (pos < body.size()) {
            size_t len = std::min(maxCols, body.size() - pos);
            if (pos + len < body.size()) {
                size_t sp = body.rfind(' ', pos + len);
                if (sp != std::string::npos && sp > pos) len = sp - pos;
            }
            UIRenderer::drawString(body.substr(pos, len), rightX + 16.0f * scale, lineY, 9.6f * scale, Color4(0.90f, 0.94f, 1.0f));
            lineY += 20.0f * scale;
            pos += len;
            while (pos < body.size() && body[pos] == ' ') pos++;
        }

        // Attached Coin Gift Card
        bool selClaimed = upgrades.isMailClaimed(sel);
        UIRenderer::drawRect(rightX + 16.0f * scale, startY + paneH - 72.0f * scale, rightW - 32.0f * scale, 54.0f * scale,
                             Color4(0.10f, 0.14f, 0.22f, 0.96f), true, selClaimed ? Color4(0.40f, 0.46f, 0.56f) : Color4(1.0f, 0.84f, 0.24f));
        UIRenderer::drawString("ATTACHMENT:  +" + formatCurrency(mails[sel].coinReward) + " GOLD COINS",
                               rightX + 28.0f * scale, startY + paneH - 54.0f * scale, 11.0f * scale,
                               selClaimed ? Color4(0.60f, 0.68f, 0.76f) : Color4(1.0f, 0.90f, 0.36f));
        UIRenderer::drawString(selClaimed ? "STATUS: RECEIVED" : "STATUS: READY TO CLAIM",
                               rightX + 28.0f * scale, startY + paneH - 34.0f * scale, 8.6f * scale,
                               selClaimed ? Color4(0.60f, 0.68f, 0.76f) : Color4(0.45f, 1.0f, 0.60f));

        if (!mailStatusMsg.empty()) {
            UIRenderer::drawStringCentered(mailStatusMsg, mx0 + mw * 0.5f, my0 + mh - 74.0f * scale, 9.6f * scale, Color4(0.45f, 1.0f, 0.62f));
        }

        float bH = 38.0f * scale, bY = my0 + mh - 56.0f * scale;
        float bW = (rightW - 12.0f * scale) * 0.5f;
        UIRenderer::drawRect(rightX, bY, bW, bH,
                             selClaimed ? Color4(0.20f, 0.24f, 0.30f) : Color4(0.16f, 0.52f, 0.26f),
                             true, selClaimed ? Color4(0.45f, 0.52f, 0.62f) : Color4(0.48f, 1.0f, 0.62f));
        UIRenderer::drawStringCentered(selClaimed ? "CLAIMED" : "CLAIM REWARD", rightX + bW * 0.5f, bY + 11.0f * scale, 10.0f * scale, Color4(1, 1, 1));

        UIRenderer::drawRect(rightX + bW + 12.0f * scale, bY, bW, bH, Color4(0.48f, 0.32f, 0.08f), true, Color4(1.0f, 0.88f, 0.30f));
        UIRenderer::drawStringCentered("CLAIM ALL MAILS", rightX + bW + 12.0f * scale + bW * 0.5f, bY + 11.0f * scale, 10.0f * scale, Color4(1.0f, 0.96f, 0.76f));
    }

    void renderCheckInModal(int screenW, int screenH, float scale, const UpgradeManager& upgrades, float animTime) const {
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.78f));
        float mw = std::min(840.0f * scale, (float)screenW - 40.0f);
        float mh = std::min(430.0f * scale, (float)screenH - 40.0f);
        float mx0 = ((float)screenW - mw) * 0.5f;
        float my0 = ((float)screenH - mh) * 0.5f;

        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.07f, 0.08f, 0.14f, 0.99f), true, Color4(0.45f, 1.0f, 0.62f));
        UIRenderer::drawRect(mx0, my0, mw, 50.0f * scale, Color4(0.11f, 0.14f, 0.24f, 0.98f), true, Color4(0.45f, 1.0f, 0.62f, 0.7f));
        drawButtonIcon(15, mx0 + 24.0f * scale, my0 + 25.0f * scale, 11.0f * scale, Color4(0.45f, 1.0f, 0.62f));
        UIRenderer::drawString("7-DAY COMMANDER CHECK-IN  //  1,000,000 COINS DAILY TEST SUPPLY",
                               mx0 + 46.0f * scale, my0 + 17.0f * scale, 13.0f * scale, Color4(0.52f, 1.0f, 0.72f));

        float closeX = mx0 + mw - 42.0f * scale, closeY = my0 + 10.0f * scale, closeS = 30.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
        UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

        UIRenderer::drawStringCentered("SIGN IN DAILY (OR USE TEST UNLOCK) TO RECEIVE 1,000,000 GOLD PER DAY",
                                       mx0 + mw * 0.5f, my0 + 66.0f * scale, 10.0f * scale, Color4(1.0f, 0.90f, 0.42f));

        float gridX = mx0 + 22.0f * scale, gridW = mw - 44.0f * scale;
        float gap = 8.0f * scale;
        float cW = (gridW - 6.0f * gap) / 7.0f;
        float cY = my0 + 96.0f * scale, cH = 215.0f * scale;
        float pulse = 0.70f + 0.30f * std::sin(animTime * 4.5f);

        for (int d = 0; d < 7; d++) {
            float cx = gridX + (float)d * (cW + gap);
            bool claimed = upgrades.isCheckInClaimed(d);
            bool canClaim = upgrades.canClaimCheckInDay(d);
            Color4 bg = claimed ? Color4(0.08f, 0.12f, 0.16f, 0.92f)
                                : (canClaim ? Color4(0.12f, 0.28f, 0.18f, 0.98f) : Color4(0.09f, 0.10f, 0.16f, 0.92f));
            Color4 bd = claimed ? Color4(0.36f, 0.44f, 0.54f)
                                : (canClaim ? Color4(0.45f, 1.0f, 0.62f, pulse) : Color4(0.30f, 0.34f, 0.44f));
            UIRenderer::drawRect(cx, cY, cW, cH, bg, true, bd);

            UIRenderer::drawRect(cx, cY, cW, 28.0f * scale,
                                 claimed ? Color4(0.16f, 0.20f, 0.26f) : (canClaim ? Color4(0.16f, 0.52f, 0.26f) : Color4(0.16f, 0.18f, 0.26f)));
            UIRenderer::drawStringCentered("DAY " + std::to_string(d + 1), cx + cW * 0.5f, cY + 7.0f * scale, 10.0f * scale, Color4(1, 1, 1));

            // Giant Coin Stack Emblem
            drawDisk(cx + cW * 0.5f, cY + 86.0f * scale, 24.0f * scale,
                     claimed ? Color4(0.40f, 0.38f, 0.28f) : Color4(0.96f, 0.78f, 0.20f), 16);
            UIRenderer::drawStringCentered("1M", cx + cW * 0.5f, cY + 79.0f * scale, 12.0f * scale, Color4(0.12f, 0.08f, 0.02f));

            UIRenderer::drawStringCentered(formatCurrency(1000000), cx + cW * 0.5f, cY + 128.0f * scale, 10.6f * scale,
                                           claimed ? Color4(0.55f, 0.62f, 0.70f) : Color4(1.0f, 0.90f, 0.36f));
            UIRenderer::drawStringCentered("COINS", cx + cW * 0.5f, cY + 144.0f * scale, 8.4f * scale, Color4(0.80f, 0.88f, 0.96f));

            Color4 stBg = claimed ? Color4(0.18f, 0.22f, 0.28f) : (canClaim ? Color4(0.20f, 0.62f, 0.32f) : Color4(0.20f, 0.16f, 0.24f));
            UIRenderer::drawRect(cx + 8.0f * scale, cY + cH - 36.0f * scale, cW - 16.0f * scale, 26.0f * scale, stBg, true, bd);
            UIRenderer::drawStringCentered(claimed ? "CLAIMED" : (canClaim ? "CLAIM!" : "LOCKED"),
                                           cx + cW * 0.5f, cY + cH - 29.0f * scale, 8.8f * scale, Color4(1, 1, 1));
        }

        if (!checkInStatusMsg.empty()) {
            UIRenderer::drawStringCentered(checkInStatusMsg, mx0 + mw * 0.5f, my0 + mh - 76.0f * scale, 9.8f * scale, Color4(0.45f, 1.0f, 0.62f));
        }

        float bY = my0 + mh - 54.0f * scale, bH = 36.0f * scale;
        float btn1X = mx0 + 22.0f * scale, btn1W = 240.0f * scale;
        float btn2X = btn1X + btn1W + 12.0f * scale, btn2W = 260.0f * scale;
        UIRenderer::drawRect(btn1X, bY, btn1W, bH, Color4(0.16f, 0.52f, 0.26f), true, Color4(0.45f, 1.0f, 0.62f));
        UIRenderer::drawStringCentered("CLAIM AVAILABLE DAYS", btn1X + btn1W * 0.5f, bY + 10.0f * scale, 10.0f * scale, Color4(1, 1, 1));

        UIRenderer::drawRect(btn2X, bY, btn2W, bH, Color4(0.26f, 0.22f, 0.44f), true, Color4(0.76f, 0.62f, 1.0f));
        UIRenderer::drawStringCentered("TEST: UNLOCK NEXT DAY", btn2X + btn2W * 0.5f, bY + 10.0f * scale, 9.6f * scale, Color4(0.95f, 0.90f, 1.0f));
    }
    void renderSettingsModal(int screenW, int screenH, float scale, bool isAudioMuted) {
        UIRenderer::drawRect(0, 0, screenW, screenH, Color4(0.02f, 0.03f, 0.05f, 0.86f));

        float mx0, my0, mw, mh;
        getSettingsModalRect(screenW, screenH, scale, mx0, my0, mw, mh);

        // Modal Obsidian Frame + Gold Rim
        UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.07f, 0.10f, 0.15f, 0.98f), true, Color4(0.45f, 0.80f, 1.0f, 0.95f));
        UIRenderer::drawRect(mx0 + 4, my0 + 4, mw - 8, mh - 8, Color4(0, 0, 0, 0), true, Color4(0.96f, 0.77f, 0.24f, 0.35f));

        // Header Bar
        UIRenderer::drawRect(mx0, my0, mw, 50.0f * scale, Color4(0.11f, 0.16f, 0.24f, 0.98f), true, Color4(0.45f, 0.80f, 1.0f, 0.6f));
        drawButtonIcon(10, mx0 + 24.0f * scale, my0 + 25.0f * scale, 10.5f * scale, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawString("GAME SETTINGS // AUDIO VOLUME & WINDOW SIZE", mx0 + 44.0f * scale, my0 + 16.0f * scale, 14.5f * scale, Color4(0.96f, 0.77f, 0.24f));

        float closeX = mx0 + mw - 44.0f * scale;
        float closeY = my0 + 10.0f * scale;
        float closeS = 32.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.38f, 0.14f, 0.14f, 0.95f), true, Color4(0.9f, 0.3f, 0.3f));
        UIRenderer::drawString("X", closeX + 11.0f * scale, closeY + 8.0f * scale, 15.0f * scale, Color4(1, 1, 1));

        // Section 1: Audio Volume Sliders
        UIRenderer::drawString("AUDIO MIXER (DRAG OR CLICK SLIDERS)", mx0 + 28.0f * scale, my0 + 66.0f * scale, 11.5f * scale, Color4(0.55f, 0.88f, 1.0f));

        const char* sliderNames[3] = { "MASTER VOLUME", "MUSIC (BGM)", "SOUND EFFECTS" };
        float vals[3] = { masterVol, bgmVol, sfxVol };
        Color4 barCols[3] = {
            Color4(0.96f, 0.77f, 0.24f),
            Color4(0.42f, 0.88f, 1.0f),
            Color4(0.48f, 0.96f, 0.56f)
        };
        float trackX = mx0 + 210.0f * scale;
        float trackW = mw - 300.0f * scale;
        for (int i = 0; i < 3; i++) {
            float rowY = my0 + (98.0f + i * 44.0f) * scale;
            UIRenderer::drawString(sliderNames[i], mx0 + 28.0f * scale, rowY + 2.0f * scale, 11.5f * scale, Color4(0.90f, 0.94f, 0.98f));

            // Track Backdrop & Fill
            float trackY = rowY + 6.0f * scale;
            float trackH = 10.0f * scale;
            UIRenderer::drawRect(trackX, trackY, trackW, trackH, Color4(0.14f, 0.18f, 0.25f, 1.0f), true, Color4(0.32f, 0.42f, 0.55f, 0.8f));
            UIRenderer::drawRect(trackX, trackY, trackW * vals[i], trackH, barCols[i]);

            // Knob Thumb
            float knobX = trackX + trackW * vals[i] - 7.0f * scale;
            UIRenderer::drawRect(knobX, trackY - 5.0f * scale, 14.0f * scale, 20.0f * scale, Color4(0.98f, 0.98f, 1.0f), true, barCols[i]);

            int pctInt = (int)std::round(vals[i] * 100.0f);
            UIRenderer::drawString(std::to_string(pctInt) + "%", trackX + trackW + 16.0f * scale, rowY + 2.0f * scale, 12.0f * scale, barCols[i]);
        }

        // Mute / Unmute Toggle inside Settings
        float muteInX = mx0 + 28.0f * scale;
        float muteInY = my0 + 234.0f * scale;
        float muteInW = mw - 56.0f * scale;
        float muteInH = 32.0f * scale;
        Color4 mBg = isAudioMuted ? Color4(0.36f, 0.14f, 0.14f, 0.95f) : Color4(0.12f, 0.26f, 0.20f, 0.95f);
        Color4 mBd = isAudioMuted ? Color4(0.98f, 0.36f, 0.34f) : Color4(0.45f, 0.95f, 0.58f);
        UIRenderer::drawRect(muteInX, muteInY, muteInW, muteInH, mBg, true, mBd);
        drawButtonIcon(8, muteInX + 22.0f * scale, muteInY + 16.0f * scale, 9.0f * scale, mBd, isAudioMuted);
        UIRenderer::drawStringCentered(isAudioMuted ? "AUDIO STATUS: MUTED (CLICK TO UNMUTE)" : "AUDIO STATUS: ACTIVE (CLICK TO MUTE ALL SOUND)",
                                       mx0 + mw * 0.5f + 10.0f * scale, muteInY + 10.0f * scale, 11.2f * scale, Color4(1, 1, 1));

        // Divider + Section 2: Display / Window Size
        UIRenderer::drawRect(mx0 + 24.0f * scale, my0 + 280.0f * scale, mw - 48.0f * scale, 1.5f, Color4(0.96f, 0.77f, 0.24f, 0.35f));
        UIRenderer::drawString("GAME DISPLAY SIZE & WINDOW RESOLUTION", mx0 + 28.0f * scale, my0 + 292.0f * scale, 11.5f * scale, Color4(0.96f, 0.77f, 0.24f));

        const char* resTitles[5] = { "FULLSCREEN", "1920 x 1080", "1600 x 900", "1280 x 720", "1024 x 600" };
        const char* resSubs[5]   = { "BORDERLESS", "FULL HD", "WIDESCREEN", "HD WINDOW", "COMPACT" };
        float resStartX = mx0 + 24.0f * scale;
        float resW = (mw - 48.0f * scale - 4 * 8.0f * scale) / 5.0f;
        float resY = my0 + 318.0f * scale;
        float resH = 52.0f * scale;
        for (int r = 0; r < 5; r++) {
            float rx = resStartX + r * (resW + 8.0f * scale);
            bool sel = (displayModeIdx == r);
            Color4 bg = sel ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.12f, 0.16f, 0.24f, 0.92f);
            Color4 bd = sel ? Color4(1, 1, 1) : Color4(0.40f, 0.52f, 0.68f, 0.8f);
            Color4 tc = sel ? Color4(0.08f, 0.08f, 0.10f) : Color4(0.92f, 0.96f, 1.0f);
            Color4 sc = sel ? Color4(0.20f, 0.14f, 0.05f) : Color4(0.62f, 0.78f, 0.92f);
            UIRenderer::drawRect(rx, resY, resW, resH, bg, true, bd);
            UIRenderer::drawStringCentered(resTitles[r], rx + resW * 0.5f, resY + 13.0f * scale, 10.5f * scale, tc);
            UIRenderer::drawStringCentered(resSubs[r], rx + resW * 0.5f, resY + 32.0f * scale, 8.8f * scale, sc);
        }

        // Section 3: Target Frame Rate (24 FPS / 30 FPS / 60 FPS / UNLOCKED)
        UIRenderer::drawString("TARGET FRAME RATE (24 / 30 / 60 FPS PACING)", mx0 + 28.0f * scale, my0 + 384.0f * scale, 11.2f * scale, Color4(0.45f, 0.96f, 0.68f));
        const char* fpsTitles[4] = { "24 FPS CAP", "30 FPS CAP", "60 FPS CAP", "UNLOCKED" };
        const char* fpsSubs[4]   = { "CINEMATIC / COOL", "STABLE", "SMOOTH", "MAX REFRESH" };
        float fpsW = (mw - 48.0f * scale - 3 * 8.0f * scale) / 4.0f;
        float fpsY = my0 + 408.0f * scale;
        float fpsH = 50.0f * scale;
        for (int f = 0; f < 4; f++) {
            float fx = resStartX + f * (fpsW + 8.0f * scale);
            bool sel = (fpsCapMode == f);
            Color4 bg = sel ? Color4(0.22f, 0.78f, 0.48f, 0.95f) : Color4(0.11f, 0.16f, 0.24f, 0.92f);
            Color4 bd = sel ? Color4(1, 1, 1) : Color4(0.36f, 0.52f, 0.68f, 0.8f);
            Color4 tc = sel ? Color4(0.05f, 0.08f, 0.06f) : Color4(0.92f, 0.96f, 1.0f);
            Color4 sc = sel ? Color4(0.06f, 0.18f, 0.10f) : Color4(0.58f, 0.84f, 0.95f);
            UIRenderer::drawRect(fx, fpsY, fpsW, fpsH, bg, true, bd);
            UIRenderer::drawStringCentered(fpsTitles[f], fx + fpsW * 0.5f, fpsY + 12.0f * scale, 10.2f * scale, tc);
            UIRenderer::drawStringCentered(fpsSubs[f], fx + fpsW * 0.5f, fpsY + 31.0f * scale, 8.2f * scale, sc);
        }

        UIRenderer::drawString("TIP: YOU CAN ALSO RESIZE OR TOGGLE WINDOW SIZE ANYTIME WITH ALT+F11",
                               mx0 + 28.0f * scale, my0 + 474.0f * scale, 9.2f * scale, Color4(0.62f, 0.74f, 0.88f));

        // Bottom Save & Close Button
        float doneW = 220.0f * scale;
        float doneH = 34.0f * scale;
        float doneX = mx0 + (mw - doneW) * 0.5f;
        float doneY = my0 + mh - 50.0f * scale;
        UIRenderer::drawRect(doneX, doneY, doneW, doneH, Color4(0.96f, 0.77f, 0.24f, 0.95f), true, Color4(1, 1, 1));
        UIRenderer::drawStringCentered("SAVE & CLOSE", doneX + doneW * 0.5f, doneY + 10.0f * scale, 12.5f * scale, Color4(0.08f, 0.08f, 0.10f));
    }

    void renderChangelogModal(int screenW, int screenH, float scale) {
        // Dimmed backdrop overlay
        UIRenderer::drawRect(0, 0, screenW, screenH, Color4(0.02f, 0.03f, 0.05f, 0.88f));

        // Centered Modal Window
        float modalW = std::min(880.0f * scale, (float)screenW - 30.0f);
        float modalH = std::min(630.0f * scale, (float)screenH - 30.0f);
        float mx = (screenW - modalW) * 0.5f;
        float my = (screenH - modalH) * 0.5f;

        // Modal Frame & Outer Obsidian Panel
        UIRenderer::drawRect(mx, my, modalW, modalH, Color4(0.07f, 0.09f, 0.13f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.95f));
        UIRenderer::drawRect(mx + 4, my + 4, modalW - 8, modalH - 8, Color4(0, 0, 0, 0), true, Color4(0.96f, 0.77f, 0.24f, 0.35f));

        // AAA Studio Header Bar
        UIRenderer::drawRect(mx, my, modalW, 52.0f * scale, Color4(0.12f, 0.16f, 0.24f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
        UIRenderer::drawString("[BETA 0.0.21] COMPLETE FACTION TIER LIST (D TO SSS) FOR HUMAN, UNDEAD & VAMPIRE", mx + 20.0f * scale, my + 12.0f * scale, 11.0f * scale, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawString("CODEX CHAPTER VIII TIER LIST (HUMAN / UNDEAD / VAMPIRE) + D..SSS BADGES ON ALL CARDS & DECK", mx + 20.0f * scale, my + 32.0f * scale, 9.0f * scale, Color4(0.70f, 0.85f, 0.95f));

        // Top-Right Close Button [X]
        float closeX = mx + modalW - 44.0f * scale;
        float closeY = my + 10.0f * scale;
        float closeS = 32.0f * scale;
        UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.38f, 0.14f, 0.14f, 0.95f), true, Color4(0.9f, 0.3f, 0.3f));
        UIRenderer::drawString("X", closeX + 11.0f * scale, closeY + 8.0f * scale, 15.0f * scale, Color4(1, 1, 1));

        // Category Navigation Filter Bar (5 Tabs)
        float tabY = my + 56.0f * scale;
        float tabH = 30.0f * scale;
        float tabW = (modalW - 32.0f * scale - 4 * 8.0f * scale) / 5.0f;
        const char* catNames[5] = { "ALL NOTES", "BOSSES & COMBAT", "GRAPHICS & 3D", "UNITS & RIGS", "SYSTEM" };

        for (int c = 0; c < 5; c++) {
            float tx = mx + 16.0f * scale + c * (tabW + 8.0f * scale);
            bool isSel = (changelogCategory == c);
            Color4 bg = isSel ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.12f, 0.16f, 0.22f, 0.85f);
            Color4 border = isSel ? Color4(1.0f, 1.0f, 1.0f) : Color4(0.96f, 0.77f, 0.24f, 0.4f);
            Color4 textCol = isSel ? Color4(0.08f, 0.08f, 0.10f) : Color4(0.85f, 0.90f, 0.95f);

            UIRenderer::drawRect(tx, tabY, tabW, tabH, bg, true, border);
            UIRenderer::drawStringCentered(catNames[c], tx + tabW * 0.5f, tabY + 8.0f * scale, 10.0f * scale, textCol);
        }

        // Structured Patch Notes (Latest v1.5.1 on top, word-wrapped cards)
        struct AAANote {
            int category; // 1 = Bosses & Combat, 2 = Graphics & 3D, 3 = Units & Rigs, 4 = System
            std::string badge;
            Color4 badgeCol;
            std::string title;
            std::string desc;
            std::string devNote;
        };

        std::vector<AAANote> allNotes = {
            { 3, "[BETA 0.0.21]", Color4(1.0f, 0.45f, 0.65f),
              "BETA 0.0.21 | COMPLETE FACTION TIER LIST (D TO SSS) FOR HUMAN, UNDEAD & VAMPIRE",
              "Added unified 9-tier combat classification (D -> C -> B -> A -> A+ -> S -> S+ -> SS -> SSS) spanning EVERY unit across Human Kingdom (Soldiers, Maidens, 32 Wu Village Legends, 50 Shop Troops, 6 Generals, 10 Ultimates, Cyclops), Undead Horde (9 Folklore Jiangshis, +45 Act 6+ Undead, Elites, Calamities, Bosses), and Vampire Dominion (6 Core + 80 Bloodlines + Vladrik)! Open Tome of Lore -> Chapter VIII. TIER LIST to filter by Human/Undead/Vampire and rank SSS..D, with colored tier badges on every Codex card & Battle Deck slot!",
              "Inspect VIII. TIER LIST inside the Tome of Lore & Bestiary to compare Human, Undead, and Vampire power tiers from D to SSS!" },
            { 1, "[BETA 0.0.20]", Color4(1.0f, 0.82f, 0.25f),
              "BETA 0.0.20 | FULL ACT 6-7 WU VILLAGE (32 LEGENDS + 9 JIANSHIS), REBEL QUEEN HORDE & DRAG DEPLOY",
              "Acts 6 & 7 (6-1 to 6-19 and 7-1 to 7-19) now recruit all 32 legendary Wu Village residents (20,000G Wu Guard Hound up to 250,000G Supreme Ancestor Wu, strictly Max 1 active on field!) alongside 9 Wu Village Jiangshi Undead (including Iron-Chain, Swept-Out, Herbalist, Stone-Mill Brute, Rogue Qi, Lantern Specter & Ancestral General). From Act 6 onward, defiant remnants of Empress Xuan Yu's old Undead occasionally disobey orders and charge the Castle Wall alongside the Vampires! Plus 10 Dual-Female Act 3-5 stages, Hold-LMB Drag-to-Deploy, and strictly fixed match Coin payouts.",
              "Save Gold carefully in Acts 6-7 to summon 20,000G-250,000G Wu Village Legends, watch for Queen's Rebel Undead raids, and sweep LMB to deploy battle lines quickly!" },
            { 1, "[BETA 0.0.19]", Color4(0.35f, 0.98f, 0.65f),
              "BETA 0.0.19 | 30 AR-TO-SR GUNSMITH, 30 ATTACHMENTS, 40 SHOP TROOPS & FULL ENGLISH",
              "300M Watchtower Gunsmith Armory upgraded with 30 custom tactical firearms across AR (Kestrel-47, Wraith-55S, Ranger-15, Valkyrie-416, Gilded Forge-47, Alpine-553, Bullpup-56, Verdant-A3, Spearhead-LT, Nightshade-9), BR/DMR (Bastion-H, Ironclad-14, Warden-110, Templar-3G, Tzar-54, Whisper-9, Legion-76, Sovereign-X7), and SR (Scout-08, Wyrm-338, Crimson Rail-50, Glacier-338, Resonance-338, Timberwolf-338, Duelist Twin-Bore, Nightwatch-24, Emerald-98, Interceptor-408, Longshot-50, Colossus-82), plus 30 tactical attachments across 5 slots (Muzzle, Grip/Bipod, Barrel, Stock, Rail/AP Ammo), 8 optics (Iron 1x to Ballistic 16x), custom 3-120 mag, Live 3D rotating weapon showcase + 2D gun silhouettes! Combat features [RMB] mouse lock + Scope ADS, spring-damper recoil, full-auto AR spray, rear ammo crate, 40 new Shop Troops, 128 Act 5-12 Stage Troops, 48 Milestone Minigames, anti-farm 0 kill gold fix, Citadel behind-wall realism, and 100% English UI!",
              "Browse AR / DMR / SR tabs in Armory, watch every optic & attachment render live in 3D, and hold LMB with Full-Auto ARs or click RMB for precision 300m Sniper shots!" },
            { 2, "[BETA 0.0.18]", Color4(0.35f, 0.95f, 1.0f),
              "BETA 0.0.18 | ELITE ACT 4-5, FLYING VAMPIRES, DIALOGUE, COINS & RIGGED CASINO",
              "Refocused Act IV (40 waves, ALL 57 Undead types + 5 Calamity Mini-Bosses continuously across 4-1..4-20!) & Act V (20 waves) into high-quality Elite Champion challenge! All 6 Vampire classes now fly and attack downward! Removed ALL stage-unlockable troops/Ultimates/Generals from shops; 5 Generals (Xuan Yu, Galahad, Zephyr, Lyra, Aldric) unlock strictly upon clearing 4-20 to 5-4! Casino trimmed to 3 lucky plays (max 5,000 Coin bet) and ALWAYS cheats from Play #4 onward!",
              "Beware winged downward-striking Vampires in Act V and stop gambling after your 3rd lucky Casino win!" },

            { 1, "[BETA 0.0.17]", Color4(0.98f, 0.80f, 0.24f),
              "BETA 0.0.17 | GRAND EXPANDED MAP & BRIDGES, 1-9 SQUADS, 1000G NORMAL & SCOUT INTRO",
              "Expanded Act I (1300x720) & Act II+ (1520x880) warzones with 2x wider bridges (108u deck, 72u span) and 90u Gatehouses so 9-unit phalanxes never jam! Every x-10 & x-20 milestone (10 total) now unlocks a Same-Type Sacrifice Ultimate Champion (1-10 Ascended Knight: 45% Armor Mit., 5x ATK, 4x HP, 4000G + 100 Knights -> scaling down to 8x Seraph on 5-20) whose 10-15s skills blast AoE damage + strongly net-heal allies with friendly shockwaves! Expanded to 4 Economy Troops, 1,000G Normal start, Battlefield scout camera intro, 70m Wall Archers & 1-9 squad adjuster [- xN +]!",
              "Expand squads up to x9 on the widened bridge, manage 1,000G Normal economy, and watch 70m Wall Archers!" },

            { 1, "[DIFFICULTY]", Color4(1.0f, 0.38f, 0.32f),
              "BETA 0.0.16 | HARD, VERY HARD, NIGHTMARE & ULTIMATE MODES + MASTERY BUFFS",
              "Select Normal, Hard (1.2x HP / 1.8x DMG), Very Hard (1.5x / 2.7x), Nightmare (2.1x / 4.0x), or Ultimate (2.5x / 6.0x) inside Campaign or Endless! Higher modes boost Undead move speed, tighten Gold income, scale spawn counts from 1-1, and add extra Boss mechanics. Switching Campaign tier starts at 1-1 while keeping all unlocked troops! Clearing any stage on Hard/VH/NM/Ult permanently grants that stage's troop +10% ATK / -15% Cost / +25% HP / +45% Attack Spd (Miners also gain +20% Gather Spd per higher tier!).",
              "Endless Mode also supports Difficulty Tiers on top of its x1.75/day scaling!" },

            { 1, "[UNDEAD +30]", Color4(0.82f, 0.36f, 1.0f),
              "BETA 0.0.16 | 30 NEW UNDEAD VARIANTS & HEADLESS HORSEMAN + WAVE SCALING",
              "Added 30 distinct Undead variants across Acts I-V, led by the flagship Headless Horseman (2,600 HP, 190 Armor, 145 DMG, 48.0 Speed, 46u AoE Cleave, Hellfire Burn, Armor Shred & Blast Resist) alongside custom 3D rigs! Act wave progression now scales: Act I = 10, Act II = 20, Act III = 28, Act IV = 84, Act V = 28 massive waves at 6x Act IV horde density, with per-stage 1.4x-5.0x swarm density and batched streaming.",
              "All 30 new Undead breeds include custom 3D armor/weapons/mounts and Tome entries!" },

            { 3, "[ROSTER & HUD]", Color4(0.35f, 0.92f, 1.0f),
              "BETA 0.0.16 | 35-TROOP DECK, 2-ROW ICONS & 1-GENERAL 3-SKILL COMMAND HUD",
              "Every non-milestone stage (excluding x-5/10/15/20) now unlocks its own distinct Defender (35 total Defenders), presented in a 2-row scrollable battle deck with unique vector unit icons! Generals from 5-1 onward have a strict 1-at-a-time field cap with ~50,000 HP, [W/A/S/D] movement, and clickable/hotkeyed [1][2][3] Skills plus [RALLY ARMY] & [CHARGE EAST] buttons.",
              "Click any deployed General on the field or use keys 1-3 to fire bespoke abilities!" },

            { 2, "[FIX & MOTION]", Color4(0.45f, 1.0f, 0.62f),
              "BETA 0.0.16 | ANTI-STUCK FLANKING, FLUID ANIMATIONS & LOGICAL STORY BRIEFINGS",
              "Fixed troops jamming behind fighting teammates or halting prematurely on the cobblestone gatehouse: units now detect crowded allies ahead and smoothly flank left/right into melee reach with gradual yaw turning. Upgraded computeBipedalPose idle/attack blending and rebuilt all StoryDialogue chapters for lore/unlock consistency plus smooth listener eye-tracking, phased 3D gestures, camera pan & action cue effects.",
              "Gatehouse exits, combat clusters, and Story Council scenes all animate fluidly!" },

            { 2, "[CINEMA & 3D MAP]", Color4(0.98f, 0.72f, 0.28f),
              "BETA 0.0.16 | MOVIE-STYLE CUTSCENES, FULL MAP MODEL OVERHAUL & RAMPART ARCHERS",
              "Upgraded StoryDialogue into a widescreen 2.39:1 animated movie with letterbox bars, multi-shot dynamic cameras, physical walk-in entrances, 4 Act-themed 3D sets (torches, Jade Taiji ring, rising Blood Moon), floating particles & MOVIE AUTO-PLAY ([A] key). Overhauled the entire 3D map (fortress buttresses, moat & drawbridges, Vaulted Gatehouse, Palace, double-roof Cathedral with rose window, Windmill, Citadel Fountain, half-timber Tudor houses, multi-tier trees) and gave Rampart Archers articulated legs/arms, capes, Oak Pavise shields & flexing recurve bows!",
              "Toggle [MOVIE AUTO] in story cutscenes with [A] or inspect the rebuilt castle town and ramparts!" },

            { 3, "[WATER & 5X SPD]", Color4(0.35f, 0.92f, 1.0f),
              "BETA 0.0.16 | STRICT MOAT BRIDGE PATHING, 0.5X-5.0X SPEED SLIDER & UNLOCK ORDER",
              "Widened castle drawbridges (56u) and enforced strict dry-land & bridge routing across GameManager so soldiers, Miners, WASD Generals, knockbacks, and Undead NEVER walk into moat water or the Citadel Fountain. Added a draggable HUD Speed Slider (0.5x to 5.0x) with sub-stepped simulation physics, plus synchronized 1-1 Knight -> 1-2 Miner -> +1 new troop per cleared stage across all difficulties and unlock-sorted Deck cards!",
              "Drag the top-right SPEED slider smoothly from 0.5x slow-motion up to 5.0x ultra-speed!" },

            { 2, "[FULL-MAP MOVE]", Color4(0.45f, 1.0f, 0.62f),
              "BETA 0.0.16 | FULL-MAP CITADEL CITY TRAVERSAL, OPEN GATES & ANTI-WALL-STUCK",
              "Removed left-wall movement clamps and opened walkable Castle Gatehouse archways with swung-open oak doors so troops, Miners, Generals (WASD), right-click orders & camera panning can traverse both the entire Citadel City (West to -892) and Battlefield! Units auto-route cleanly through Gatehouse arches & Drawbridges, steer around Citadel buildings without touching water, and measure true forward progress so wall-sliding never loops in place.",
              "Right-click or pan west behind the Fortress Wall to march troops across the whole Citadel City!" },

            { 3, "[120 WEAPON SKINS]", Color4(0.98f, 0.72f, 0.25f),
              "BETA 0.0.16 | 20 SKINS PER SOLDIER WEAPON + EMISSIVE 3D MODELS & LIVE VFX",
              "Overhauled the Armory & Skin Showroom with 6 Soldier Weapon classes (Sword, Hammer/Axe, Spear/Lance, Bow/Crossbow, Staff/Orb, Shield) featuring 20 distinct sculpted 3D skins EACH (120 Weapon Skins total)! Added 9 animated emissive/additive VFX styles (Solar Fire, Glacial Frost, Shadow Void, Storm Lightning, Holy Radiant, Blood Dragon, Emerald Nature, Astral Prism), tiered Armor shoulder pauldrons & battle auras on Defenders, Rampart Archers & Generals, and a Royal Marble Pedestal 3D Showroom.",
              "Open [SKINS] from the Main Menu to preview all 120 Weapon Skins & live 3D VFX auras!" },

            { 4, "[LIBER CODEX]", Color4(0.94f, 0.78f, 0.40f),
              "BETA 0.0.16 | ILLUMINATED BOOK CODEX + COMPLETE ROSTER & X-5/10/15/20 SYNC",
              "Rebuilt the Tome of Lore into an authentic Open Illuminated Leather Book (Liber Royalis) with brass corner plates, dual aged vellum pages, chapter ribbon bookmarks & Prev/Next page turns! Classified all 65 Soldiers, 6 Act V Generals (50,000+ HP & 3 active skills), Boutique Shop + 20 x-5/10/15/20 Milestones, 57 Undead (incl. 15 Elites & 3 Heavy 5,000 HP/2,000 Armor Juggernauts), 5 Vampires & 9 Bosses. Clearing x-5/10/15/20 now stocks new items in both Shop and Codex!",
              "Open [CODEX] or [SKINS -> x-5/20] from the Main Menu to read every folio!" },

            { 1, "[ELITE HORDE & WIDE CAM]", Color4(0.96f, 0.28f, 0.36f),
              "BETA 0.0.16 | WIDE ELEVATED CAMERA, 15 ELITES, 2,000-ARMOR JUGGERNAUTS & EAST EDGE FIX",
              "Restored the wide elevated battlefield overview camera (with clear long-range visibility & 1.0x-6.0x mouse-wheel zoom) & fixed the eastern corner invisible-wall bug so soldiers can reach Undead Archers anywhere on the map! Stage 1 starts light; clearing 1-10 unleashes 15 Elite Undead variants; Act 2+ promotes ALL Undead to fast Elites; and 3 colossal non-boss 5,000 HP / 2,000 Armor Juggernauts deploy 3/stage (Act 2), 10/stage (Act 3) & 25/stage (Act 4) with upgraded 3D models!",
              "Scroll Wheel zooms 1.0x-6.0x & pan with Arrows/MMB/Edge Scroll -- counter 2,000-Armor Juggernauts!" },

            { 1, "[GENERALS]", Color4(0.35f, 0.92f, 1.0f),
              "BETA 0.0.15 | ACT V WASD GENERALS & DEFECTED ALLIED EMPRESS XUAN YU",
              "Clearing Stage 5-1 recruits Humanity's first playable General instead of standard troops: defeated Daoist Empress Xuan Yu defects in brand-new Ivory-Sapphire Kingdom robes! Five additional Generals unlock across Act V (Sir Galahad, Lady Zephyr, Captain Lyra, Grim Ironbeard & Lord Aldric). Steer active Generals directly on the battlefield: [A] Retreat into Castle (3% HP/s Sanctuary), [D] Advance to Frontline, [W] North, [S] South.",
              "HEROES Tab: Deploy Heroes from the new Battle Deck HEROES tab and inspect them in Tome of Lore Tab 2!" },

            { 3, "[REWARDS]", Color4(0.96f, 0.77f, 0.24f),
              "BETA 0.0.15 | STAGE TROOP VARIETY & X-5/10/15/20 SHOP ITEM MILESTONES",
              "Added 8 distinct tactical Specialist Defenders (Arbalestier, Halberdier, Tempest Mage, Shieldbreaker, Sun Cleric, Ballista, Sentinel Thorn Warden, and Winged Valkyrie) unlocked sequentially across regular stages. Every x-5, x-10, x-15, and x-20 milestone awards a Cosmetic Shop Item instead of a troop unlock.",
              "Tactical Progression: Preview every stage's Troop, Shop Item, or General reward directly on the Campaign Map!" },

            { 4, "[BALANCE]", Color4(0.45f, 1.0f, 0.62f),
              "BETA 0.0.15 | WEAPON & ARMOR TIER POWERCREEP REMOVED",
              "Removed Tier 1-40 weapon/armor rank multipliers and legacy Capitalist Equipment stat stacking so units retain clean tactical identities and never powercreep the Undead or Vampire Dominion. Rebuilt Exchange into Citadel Exchange & Generals Hall focusing on Castle Walls and Support Contracts.",
              "Save Format MTD6: Persists Castle fortifications, Support Contracts, Boutique Shop items, and Act V Generals." },

            { 1, "[VAMPIRES]", Color4(0.95f, 0.22f, 0.35f),
              "BETA 0.0.14 | 100-STAGE CAMPAIGN (ACTS I-V), ACT IV EMPRESS & VAMPIRE FACTION",
              "Expanded Campaign Mode to 5 Acts x 20 Stages (100 total): 5 Calamity Mini-Bosses now deploy on Stages 1-15, 1-20, 2-5, 2-10, 2-15, 2-20, 3-5, 3-10, 3-15, and 3-20. Act IV (4-1 to 4-20) culminates in the 5-phase mortal battle against Daoist Empress Xuan Yu, unlocking Act V: The Vampire Dominion (5-1 to 5-20) led by 6 new Vampire units (Thralls, Nightwing Bats, Dusk Arbalesters, Dread Nightmares, Blood Countesses & Boss Lord Vladrik).",
              "Bestiary Tab 3: Inspect all 6 Vampire Dominion units and Lord Vladrik directly inside the Tome of Lore." },

            { 1, "[ENDLESS]", Color4(1.0f, 0.65f, 0.25f),
              "BETA 0.0.14 | DESTRUCTIBLE OUTPOST TENTS, 1.75X DAILY SCALING & 20S DAWN BREAK",
              "Hostile units now actively attack and destroy Endless Mode Outpost Tents (detonating for 4,000 blast damage upon collapse). Each new Endless day scales hostile HP and Attack Damage by 1.75x cumulatively, separated by a 20-second Dawn Setup Break where spawns pause and Gold Miners rest cleanly.",
              "RTS HUD Meter: Displays live Dawn Setup Countdown and Day scaling status at the top of the battlefield." },

            { 3, "[RTS OBEY]", Color4(0.35f, 1.0f, 0.65f),
              "BETA 0.0.14 | STRICT RTS UNIT OBEDIENCE & ENHANCED MARQUEE SELECTION",
              "Fixed troops ignoring or overriding box-select + right-click commands when zombies were nearby. Ordered troops march directly to their commanded coordinates or targets without aborting for nearby aggro, and hold their new guard position instead of drifting down-lane. Marquee drag boxes now probe feet, torso, and head heights.",
              "Command Priority: Player move orders take precedence over AI idle/lane patrols for all combat units." },

            { 4, "[SETTINGS]", Color4(0.45f, 0.88f, 1.0f),
              "BETA 0.0.13 | GAME SETTINGS MODAL: AUDIO MIXER & DISPLAY RESOLUTION",
              "Added a dedicated Game Settings panel on the Main Menu with live draggable sliders for Master Volume, Music (BGM), and Sound Effects (SFX), paired with a Quick Mute header button and 5 instant Display Size presets (Borderless Fullscreen, 1920x1080, 1600x900, 1280x720, 1024x600).",
              "Live Mixing: PCM sound effects and MIDI/MP3 background tracks scale cleanly without stopping playback." },

            { 3, "[GEAR FIXES]", Color4(0.55f, 1.0f, 0.62f),
              "BETA 0.0.13 | SHIELD FACING & WEAPON GRIP ORIENTATION OVERHAUL",
              "Fixed inverted shields and backwards-tilted weapons across Knights, Heavy Knights, Paladins, Aegis Knights, Shield Smiths, Sky Riders, Miners, Assassins, Frost Mages, Chaplains, and Skeleton Archers. Rebuilt double-sided curved heater shields with steel rims, inner handles, and forward-facing heraldry.",
              "Bow Realism: Replaced box bows with curved recurve bone bows whose arrows aim cleanly downrange." },

            { 2, "[EMPRESS V2]", Color4(1.0f, 0.45f, 0.58f),
              "BETA 0.0.13 | EMPRESS REBUILD, FULL CODEX ROSTER, WHEEL ZOOM & MAP/CAMERA FIXES",
              "Rebuilt Daoist Empress Xuan Yu with continuous GL_QUAD_STRIP silk hair, shoulder-wrapped X-halter & open crown. Expanded Tome of Lore to full-height lists (all 21 Defenders & 16 Undead at once) with mouse-wheel 3D model zoom (0.5x-3.2x). Fixed map-stuck bugs (sidestep march recovery, wall clamp clear of masonry, flying separation, Act 2 deploy & Vaelgor anchor) and tightened camera bounds so view no longer overshoots past the Undead edge.",
              "Lighting Clarity: Refined 5-light scene specular balance, studio showcase contrast, and pedestal framing." },

            { 3, "[TACTICS]", Color4(0.45f, 1.0f, 0.58f),
              "BETA 0.0.12 | COMBAT WEAPON DRAW & HIP SCABBARD SHEATHING LOGIC",
              "Armed defenders (Knights, Heavy Knights, Cavalry, Assassins, Paladins, Aegis Knights) keep weapons visibly sheathed in waist scabbards during peace, draw blades/hammers/lances immediately when undead enter the field, and only re-sheathe once every zombie falls.",
              "Rig Polish: Smooth reach-to-hip draw animation blends hip reach to battle stance without popping." },

            { 2, "[EMPRESS]", Color4(1.0f, 0.45f, 0.55f),
              "BETA 0.0.12 | DAOIST EMPRESS XUAN YU 3D SCULPT & PORTAL VISUALS",
              "Rebuilt Daoist Empress Xuan Yu from the ground up with porcelain face sculpt, flush amber eyes, honey-blonde hime hair, serrated golden Daoist crown with forehead talisman, crossed gold-crimson halter straps, bare midriff, talisman skirt panels, and flowing crimson crescent Qi ribbons.",
              "Showroom Lighting: Rebalanced Tome of Lore light falloff and spotlight contrast so pale/golden textures never blow out." },

            { 4, "[BESTIARY & UI]", Color4(0.98f, 0.80f, 0.28f),
              "BETA 0.0.12 | FULL-BODY BESTIARY, LOCKED ROSTER STATES & MENU ICONS",
              "Expanded Tome of Lore with per-unit dynamic camera framing from crown crest to boots/hooves, paginated roster support for all 21 defenders and 16 undead, clear [LOCK] badges + dark silhouettes + unlock rules on locked troops, and distinct vector icons on every Main Menu button.",
              "3D Story Mode: Replaced 2D story boxes with 3D articulated stage briefings, speaker spotlight gestures, typewriter reveal controls, and full Act I (1-10) + Act II (2-10) storyline continuity." },

            { 3, "[KINEMATICS]", Color4(0.35f, 0.92f, 1.0f),
              "BETA 0.0.11 | HIERARCHICAL SKELETAL JOINTS & EQUINE BIOMECHANICS",
              "All units now articulate from anatomically correct hip, knee, ankle, shoulder, elbow, and wrist joints instead of centered boxes. Standing units freeze gait in a grounded tactical stance while melee strikes execute a proper windup-to-follow-through swing.",
              "Equine Upgrade: Warhorses and skeletal steeds feature asymmetric 4-beat gallop physics with backward-folding carpus knees, stifle, forward-angled hock, and fetlock hooves." },

            { 2, "[GRAPHICS]", Color4(1.0f, 0.82f, 0.28f),
              "BETA 0.0.11 | SCULPTED 3D ANATOMY, FACES & 5-LIGHT PBR SHADING",
              "Added tapered elliptical limb geometry, lofted ribcage-to-waist armor torsos, and sculpted 3D faces with brow ridges, nasal bridges, cheekbones, eyes, and jawlines. Scene lighting now pairs cool sky fill (GL_LIGHT3) with a warm ground rim light (GL_LIGHT4).",
              "Facing Fix: Re-aligned Heavy Tanks, Sprinters, Snipers, Overlord Pauldrons, Support units, and all 5 Endless Mini-Bosses to face +X forward cleanly." },

            { 1, "[ACT BOSS]", Color4(1.0f, 0.30f, 0.35f),
              "BETA 0.0.11 | TELEGRAPHED BOSS PHASES & GROUND HAZARD ZONES",
              "Act Bosses (Stage 1-10 Malakor & Stage 2-10 Vaelgor) now project a visible 60-unit ground warning ring during their 7s Phase Nova charge, giving commanders time to pull frontlines clear while summoning meteor/glacial barrage circles from Phase 3 onward.",
              "Counterplay: Empress Xuan Yu in Stage 1-5 unleashes Crimson Qi Crescent Waves every 10s and lets commanders claim victory after surviving 120s or clearing the final wave (+500 CR bonus)." },

            { 1, "[STAGE 2-10]", Color4(0.35f, 0.88f, 1.0f),
              "BETA 0.0.11 | PRIMORDIAL LICH LORD VAELGOR (STAGE 2-10 FINAL BOSS)",
              "Added the missing Stage 2-10 Act II Boss encounter! Primordial Lich Lord Vaelgor (30,000 HP, 220 DMG, 110 Armor) wields a frosty azure phylactery model, chilling glacial bolts, frost-slowing sky strikes, and persistent Ice Pools.",
              "HUD Upgrade: Added dedicated Act II Boss HP bar, Phase 1-5 crystal indicators, and a live Mini-Boss / Empress banner below the wave bar." },

            { 3, "[CALAMITY]", Color4(0.85f, 0.45f, 1.0f),
              "BETA 0.0.11 | TELEGRAPHED ENDLESS MINI-BOSSES & SUPPORT LEGS",
              "All 5 Endless Calamity Mini-Bosses now enter an unmistakable raised-weapon windup stance with orange/violet ground circle or charge-lane telegraphs before executing Seismic Stomp, Bulldozer Charge, Blade Tempest, Acid Pools, or Gravity Pull.",
              "Support Roster: All 10 Support units now have articulated legs, marching boots, grounded stances, and +X front-facing tower shields." },

            { 4, "[UI & DOCS]", Color4(0.65f, 0.90f, 1.0f),
              "BETA 0.0.11 | WRAPPED PATCH CARDS & READABLE CHANGELOG LAYOUT",
              "Redesigned the in-game Changelog Modal with word-wrapped multi-line typography, dynamic card heights, accent borders, category filtering, and synchronized 100% English documentation in CHANGELOG.md.",
              "Quality: Fixed Stage 1-5 / Stage 2-10 win condition comment bug and eliminated text overflow inside modal cards." },

            { 4, "[ACCOUNTS]", Color4(0.42f, 0.94f, 0.62f),
              "BETA 0.0.11 | ROYAL ACCOUNT REGISTRATION, PASSWORD LOGIN & SAVE PROTECTION",
              "Added persistent account registration with password setup (AccountManager.hpp). Returning logged-in commanders remain signed in automatically; logging out saves progress and returns to the account gate without deleting accounts or per-account saves (medieval_accounts.dat & medieval_save_acc_*.dat).",
              "Persistence Fix: Fixed MTDP/MTDO save-load header check in UpgradeManager::loadGame() so Coins, Stages, Walls, Gear, Skills & Pity never reset on exit." },

            { 2, "[BALANCE]", Color4(0.98f, 0.80f, 0.26f),
              "BETA 0.0.11 | PASSIVE NON-MINING ECONOMY ANTI-POWERCREEP REBALANCE",
              "Extended mint intervals and scaled back direct passive gold payouts on non-mining stewards to prevent runaway idle income: Supply Quartermaster (+18G/15s), Royal Mint Steward (+40G/13.5s), Shop Economy Stewards 13-21 (+35..680G every 9.0..13.5s), and SubMaiden20 (+135G/12.5s).",
              "Tactical Focus: Active Ore Miners, Gold Caravans, and Arcane Balloons remain the primary economic backbone." },

            { 3, "[HYPNOSIS]", Color4(0.84f, 0.36f, 0.98f),
              "BETA 0.0.11 | 55 HYPNOSIS UNDEAD + 70 HYPNOSIS VAMPIRES & NOVEL 3D MODELS",
              "Added 55 distinct Undead Mesmerizers (UndeadHypno01..55 across 8 hypnotic 3D models) and 70 Gothic Vampire Mesmerists (VampireHypno01..70 across 8 brand-new archetypes: Parasol Lady, Opera Aristocrat, Chandelier Warlock, Moth Siren, Lyre Enchantress, Coffin Shrine, Silk-Fan Phantom, Gargoyle Mirror).",
              "6 Hypnosis Mechanics: Mind-Control Betrayal (attacks allies), Sleep Trance, Confusion Reverse-March, Puppeteer Skill-Seal, Armor-Shatter Trance, and Phantasm Bleed." },

            { 1, "[40+ BOSSES]", Color4(1.0f, 0.24f, 0.32f),
              "BETA 0.0.11 | 40+ BOSSES ROSTER & STAGE 12-20 VLADRIK NON-QUEEN BOSS COHORT",
              "Expanded Undead Boss diversity by +35 unique Overlord Bosses (BossUndead01..35 with towering multi-horn 3D silhouettes), bringing the total boss roster past 40+. Added rotating Acts 6-12 boss spawns and Tome of Lore entries.",
              "Stage 12-20 Finale: Supreme Vampire Emperor Vladrik XII now summons ALL 41 non-Queen Undead Bosses (strictly excluding Empress Xuan Yu / ZombieQueen)." },

            { 2, "[ANIME GLB]", Color4(1.0f, 0.72f, 0.92f),
              "BETA 0.0.11 | GLOBAL GLB ANIME MODELS & NON-REPEATING COSTUMES",
              "Replaced old blocky unit geometry across every Allied troop, Hero General, Wu Village Master, Support specialist, Shop soldier, Sub-Maiden, Undead, Vampire, Mini-Boss, and Overlord with the articulated Male & Female T-pose .glb anime meshes in assets/ (environment models kept unchanged).",
              "Anti-Repetition Wardrobe: Combinatorial generator assigns 16 hairstyles, 14 helmets/crowns/hats, 12 outfits, 8 pauldrons, 10 back props (angel/bat/moth wings, capes, halos), and 5 anime eye styles so large armies no longer share cloned silhouettes." },

            { 1, "[CAMERA]", Color4(0.96f, 0.77f, 0.24f),
              "BETA 0.0.10 | AGE OF EMPIRES RTS CAMERA PAN & 10X TACTICAL ZOOM",
              "Zooming in (1.0x to 10.0x) unlocks RTS battlefield panning via MMB/RMB drag, automatic screen-edge scrolling, WASD/Arrow keys, and instant RESET [C] recentering.",
              "Swarm & Wave Upgrades: 3x undead wave density, right-to-left tactical wave meter, 25s opening formation prep phase, and 450+ starting deployment Gold." },

            { 2, "[FORTRESS]", Color4(0.96f, 0.77f, 0.24f),
              "BETA 0.0.8 | CELESTIAL SUNFIRE BASTION & INSTANT EXPLOSIVE BARRELS",
              "Fortress battlements feature 5 permanent rampart archers firing up to 25-arrow fan volleys, Lv10 Divine Breakthrough (+6,000 HP, +160 Armor, 100 DMG Sunfire Bows), and instant-detonating thrown gunpowder barrels (1,800 AoE).",
              "Economy: Gold Miners haul heavy ore packs on a deliberate stride across Act I and Act II mineral veins." },

            { 4, "[FOUNDATION]", Color4(0.85f, 0.45f, 1.0f),
              "BETA 0.0.1 - 0.0.3 | CITADEL FOUNDATION, CAMPAIGN MAP & UNDERWORLD POKER",
              "Launched the 3D OpenGL Citadel foundation (Beta 0.0.1 artillery & passive gold -> Beta 0.0.2 Royal Casino & 3D warzone -> Beta 0.0.3 interactive Campaign Map, Liar's Den Texas Hold'em poker, and 100% English UI).",
              "All Game Modes remain in active Beta testing under continuous 0.0.1 incremental updates." }
        };

        // Filter list based on selected category
        std::vector<AAANote> filtered;
        for (const auto& n : allNotes) {
            if (changelogCategory == 0 || n.category == changelogCategory) {
                filtered.push_back(n);
            }
        }

        // Scrollable Area Bounds
        float viewX = mx + 16.0f * scale;
        float viewY = my + 94.0f * scale;
        float viewW = modalW - 54.0f * scale;
        float viewH = modalH - 150.0f * scale;

        float descSize = 10.5f * scale;
        float noteSize = 9.8f * scale;
        float bodyMaxW = viewW - 32.0f * scale;
        float cardGap = 12.0f * scale;

        // Precompute dynamic height per card so wrapped lines never clip
        std::vector<float> cardHeights(filtered.size(), 112.0f * scale);
        float totalContentH = 0.0f;
        for (size_t i = 0; i < filtered.size(); ++i) {
            int descLines = std::max(1, (int)UIRenderer::wrapTextLines(filtered[i].desc, bodyMaxW, descSize).size());
            int noteLines = std::max(1, (int)UIRenderer::wrapTextLines(filtered[i].devNote, bodyMaxW, noteSize).size());
            float h = 44.0f * scale + (float)descLines * (descSize * 1.42f) + 8.0f * scale + (float)noteLines * (noteSize * 1.40f) + 12.0f * scale;
            cardHeights[i] = h;
            totalContentH += h + cardGap;
        }
        maxChangelogScrollY = std::max(0.0f, totalContentH - viewH);
        changelogScrollY = std::clamp(changelogScrollY, 0.0f, maxChangelogScrollY);

        // Scissor Test for Clean Scroll Clipping
        glEnable(GL_SCISSOR_TEST);
        glScissor((GLint)viewX, (GLint)(screenH - (viewY + viewH)), (GLsizei)viewW, (GLsizei)viewH);

        float curCardOffset = 0.0f;
        for (size_t i = 0; i < filtered.size(); i++) {
            const auto& item = filtered[i];
            float cardH = cardHeights[i];
            float cardY = viewY + curCardOffset - changelogScrollY;
            curCardOffset += cardH + cardGap;

            // Frustum Culling
            if (cardY + cardH < viewY || cardY > viewY + viewH) continue;

            // Card Frame + Left Category Accent Strip
            UIRenderer::drawRect(viewX, cardY, viewW, cardH, Color4(0.10f, 0.13f, 0.19f, 0.96f), true, Color4(0.26f, 0.34f, 0.48f, 0.72f));
            UIRenderer::drawRect(viewX, cardY, 4.0f * scale, cardH, item.badgeCol);

            // Category Badge Box
            float badgeW = UIRenderer::getStringWidth(item.badge, 10.5f * scale) + 14.0f * scale;
            UIRenderer::drawRect(viewX + 12.0f * scale, cardY + 9.0f * scale, badgeW, 20.0f * scale,
                Color4(item.badgeCol.r * 0.24f, item.badgeCol.g * 0.24f, item.badgeCol.b * 0.24f, 0.95f), true, item.badgeCol);
            UIRenderer::drawString(item.badge, viewX + 19.0f * scale, cardY + 13.0f * scale, 10.2f * scale, item.badgeCol);

            // Title safely offset to the right of the badge box
            float titleX = viewX + 16.0f * scale + badgeW + 8.0f * scale;
            UIRenderer::drawString(item.title, titleX, cardY + 12.0f * scale, 12.0f * scale, Color4(0.98f, 0.80f, 0.28f));

            // Interior Divider Line
            UIRenderer::drawRect(viewX + 12.0f * scale, cardY + 35.0f * scale, viewW - 24.0f * scale, 1.0f, Color4(item.badgeCol.r, item.badgeCol.g, item.badgeCol.b, 0.30f));

            // Word-Wrapped Description Body & Developer Note
            float bodyY = cardY + 42.0f * scale;
            float usedH = UIRenderer::drawWrappedString(item.desc, viewX + 14.0f * scale, bodyY, bodyMaxW, descSize, Color4(0.92f, 0.94f, 0.98f), 1.42f);
            UIRenderer::drawWrappedString(item.devNote, viewX + 14.0f * scale, bodyY + usedH + 6.0f * scale, bodyMaxW, noteSize, Color4(0.62f, 0.86f, 1.0f), 1.40f);
        }

        glDisable(GL_SCISSOR_TEST);

        // Vertical Scrollbar on Right Side
        float trackX = mx + modalW - 24.0f * scale;
        float trackW = 10.0f * scale;
        float trackH = viewH;

        // Up arrow button [▲]
        UIRenderer::drawRect(trackX, viewY - 18.0f * scale, trackW, 14.0f * scale, Color4(0.18f, 0.22f, 0.30f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
        UIRenderer::drawString("^", trackX + 2.0f * scale, viewY - 17.0f * scale, 10.0f * scale, Color4(0.96f, 0.77f, 0.24f));

        // Track background
        UIRenderer::drawRect(trackX, viewY, trackW, trackH, Color4(0.08f, 0.10f, 0.15f, 0.95f), true, Color4(0.25f, 0.30f, 0.40f, 0.6f));

        // Down arrow button [▼]
        UIRenderer::drawRect(trackX, viewY + trackH + 4.0f * scale, trackW, 14.0f * scale, Color4(0.18f, 0.22f, 0.30f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
        UIRenderer::drawString("v", trackX + 2.0f * scale, viewY + trackH + 3.0f * scale, 10.0f * scale, Color4(0.96f, 0.77f, 0.24f));

        // Scrollbar Thumb
        if (totalContentH > 0) {
            float thumbH = std::max(32.0f * scale, trackH * (viewH / std::max(viewH, totalContentH)));
            float thumbY = viewY + (maxChangelogScrollY > 0 ? (changelogScrollY / maxChangelogScrollY) * (trackH - thumbH) : 0);
            UIRenderer::drawRect(trackX, thumbY, trackW, thumbH, Color4(0.96f, 0.77f, 0.24f, 0.9f), true, Color4(1.0f, 1.0f, 1.0f));
        }

        // Bottom Bar & Return Button
        float bottomBarY = my + modalH - 46.0f * scale;
        float btnH = 34.0f * scale;

        // Hint Text: Scroll with mouse wheel or drag scrollbar
        UIRenderer::drawString("SCROLL BOARD: USE MOUSE WHEEL, DRAG SCROLLBAR, OR CLICK ARROWS TO READ", mx + 20.0f * scale, bottomBarY + 11.0f * scale, 10.5f * scale, Color4(0.70f, 0.85f, 0.95f));

        // Center "RETURN TO FORTRESS" Button
        float returnW = 210.0f * scale;
        float returnX = mx + modalW - returnW - 20.0f * scale;
        UIRenderer::drawRect(returnX, bottomBarY, returnW, btnH, Color4(0.85f, 0.65f, 0.15f), true, Color4(1, 1, 1));
        UIRenderer::drawString("CLOSE CHANGELOG", returnX + 38.0f * scale, bottomBarY + 9.0f * scale, 12.0f * scale, Color4(0.08f, 0.08f, 0.10f));
    }

public:
    // =========================================================================
    // CO-OP WAR ROOM LOBBY (UP TO 10 PLAYERS, ROOM CODE, HOST STAGE/SPEED, SHARED GOLD)
    // =========================================================================
    struct CoopLobbyLayout {
        float scale;
        MenuRect btnBack;
        MenuRect fldName;
        MenuRect fldHostCode;
        MenuRect btnCreateRoom;
        MenuRect fldJoinCode;
        MenuRect btnJoinRoom;
        MenuRect btnNearbyRoom[3];
        MenuRect btnLeaveRoom;
        MenuRect btnStagePrev;
        MenuRect btnStageNext;
        MenuRect btnEndlessToggle;
        MenuRect btnDiffNext;
        MenuRect btnStartMatch;
    };

    static CoopLobbyLayout computeCoopLayout(int screenW, int screenH) {
        CoopLobbyLayout C{};
        float s = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.72f, 1.30f);
        C.scale = s;
        C.btnBack = { 24.0f * s, 18.0f * s, 165.0f * s, 38.0f * s };

        float leftX = 36.0f * s;
        float leftW = std::min(430.0f * s, (float)screenW * 0.36f);
        float topY = 84.0f * s;
        C.fldName       = { leftX + 18.0f * s, topY + 72.0f * s, leftW - 36.0f * s, 30.0f * s };
        C.fldHostCode   = { leftX + 18.0f * s, topY + 132.0f * s, leftW - 36.0f * s, 30.0f * s };
        C.btnCreateRoom = { leftX + 18.0f * s, topY + 170.0f * s, leftW - 36.0f * s, 38.0f * s };

        float joinY = topY + 226.0f * s;
        C.fldJoinCode = { leftX + 18.0f * s, joinY + 38.0f * s, leftW - 36.0f * s, 32.0f * s };
        C.btnJoinRoom = { leftX + 18.0f * s, joinY + 78.0f * s, leftW - 36.0f * s, 38.0f * s };
        for (int i = 0; i < 3; ++i) {
            C.btnNearbyRoom[i] = { leftX + 18.0f * s, joinY + (142.0f + i * 32.0f) * s, leftW - 36.0f * s, 28.0f * s };
        }
        C.btnLeaveRoom = { leftX + 18.0f * s, (float)screenH - 78.0f * s, leftW - 36.0f * s, 38.0f * s };

        float rightX = leftX + leftW + 24.0f * s;
        float rightW = (float)screenW - rightX - 36.0f * s;
        float ctrlY = (float)screenH - 186.0f * s;
        C.btnStagePrev     = { rightX + 18.0f * s, ctrlY + 42.0f * s, 48.0f * s, 36.0f * s };
        C.btnStageNext     = { rightX + 318.0f * s, ctrlY + 42.0f * s, 48.0f * s, 36.0f * s };
        C.btnEndlessToggle = { rightX + 382.0f * s, ctrlY + 42.0f * s, 165.0f * s, 36.0f * s };
        C.btnDiffNext      = { rightX + 558.0f * s, ctrlY + 42.0f * s, std::max(140.0f * s, rightW - 576.0f * s), 36.0f * s };
        C.btnStartMatch    = { rightX + 18.0f * s, ctrlY + 92.0f * s, rightW - 36.0f * s, 48.0f * s };
        return C;
    }

    void handleCoopHover(int mx, int my, int screenW, int screenH) {
        hoverMouseX = mx;
        hoverMouseY = my;
        CoopLobbyLayout C = computeCoopLayout(screenW, screenH);
        uint32_t hk = 0;
        if (C.btnBack.contains(mx, my)) hk = 701;
        else if (C.btnCreateRoom.contains(mx, my)) hk = 702;
        else if (C.btnJoinRoom.contains(mx, my)) hk = 703;
        else if (C.btnLeaveRoom.contains(mx, my)) hk = 704;
        else if (C.btnStagePrev.contains(mx, my)) hk = 705;
        else if (C.btnStageNext.contains(mx, my)) hk = 706;
        else if (C.btnEndlessToggle.contains(mx, my)) hk = 707;
        else if (C.btnDiffNext.contains(mx, my)) hk = 708;
        else if (C.btnStartMatch.contains(mx, my)) hk = 709;
        for (int i = 0; i < 3; ++i) {
            if (C.btnNearbyRoom[i].contains(mx, my)) hk = 710 + i;
        }
        UIRenderer::notifyHover(hk);
    }

    void renderCoopLobby(int screenW, int screenH, const CoopManager& coop, float animTime = 0.0f) const {
        Renderer3D::setup2DProjection(screenW, screenH);
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.03f, 0.05f, 0.09f, 0.98f));

        CoopLobbyLayout C = computeCoopLayout(screenW, screenH);
        float s = C.scale;

        // Top Bar
        UIRenderer::drawRect(0, 0, (float)screenW, 70.0f * s, Color4(0.05f, 0.09f, 0.16f, 0.98f), true, Color4(0.28f, 0.80f, 0.98f, 0.65f));
        bool hovBack = C.btnBack.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(C.btnBack.x, C.btnBack.y, C.btnBack.w, C.btnBack.h,
                             hovBack ? Color4(0.22f, 0.30f, 0.42f) : Color4(0.11f, 0.16f, 0.24f), true, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawStringCentered("< MAIN MENU", C.btnBack.x + C.btnBack.w * 0.5f, C.btnBack.y + 11.0f * s, 11.0f * s, Color4(1.0f, 0.88f, 0.38f));

        UIRenderer::drawStringCentered("WI-FI CO-OP CITADEL WAR ROOM (MAX 10 PLAYERS | ROOM CODE MATCHMAKING)",
                                       (float)screenW * 0.5f + 40.0f * s, 16.0f * s, 15.5f * s, Color4(0.45f, 0.94f, 1.0f));
        UIRenderer::drawStringCentered("AUTO WI-FI DISCOVERY | HOST CONTROLS STAGE & SPEED (UP TO 10X) | SHARED TEAM GOLD POOL",
                                       (float)screenW * 0.5f + 40.0f * s, 42.0f * s, 9.6f * s, Color4(0.76f, 0.90f, 0.98f));

        // Left Panel: Create / Join Room (Zero IP or Port prompts!)
        float leftX = 36.0f * s;
        float leftW = std::min(430.0f * s, (float)screenW * 0.36f);
        float topY = 84.0f * s;
        UIRenderer::drawRect(leftX, topY, leftW, (float)screenH - topY - 26.0f * s,
                             Color4(0.06f, 0.09f, 0.15f, 0.96f), true, Color4(0.32f, 0.82f, 0.98f, 0.72f));

        // Wi-Fi Status Pill at top of Left Panel
        bool wifiOk = coop.wifiConnectedCached;
        UIRenderer::drawRect(leftX + 18.0f * s, topY + 10.0f * s, leftW - 36.0f * s, 24.0f * s,
                             wifiOk ? Color4(0.08f, 0.26f, 0.16f, 0.95f) : Color4(0.34f, 0.10f, 0.12f, 0.95f),
                             true, wifiOk ? Color4(0.38f, 0.98f, 0.62f) : Color4(1.0f, 0.38f, 0.36f));
        UIRenderer::drawStringCentered(wifiOk ? "WI-FI ONLINE // AUTO ROOM MATCHMAKING READY"
                                              : "NO WI-FI // CONNECT TO WI-FI TO HOST OR JOIN CO-OP",
                                       leftX + leftW * 0.5f, topY + 15.0f * s, 9.2f * s,
                                       wifiOk ? Color4(0.65f, 1.0f, 0.78f) : Color4(1.0f, 0.82f, 0.82f));

        auto drawInputField = [&](const MenuRect& r, const std::string& label, const std::string& val, int fid, const std::string& hint) {
            UIRenderer::drawString(label, r.x, r.y - 14.0f * s, 9.2f * s, Color4(0.75f, 0.86f, 0.98f));
            bool focused = (coopFocusField == fid);
            UIRenderer::drawRect(r.x, r.y, r.w, r.h,
                                 focused ? Color4(0.08f, 0.16f, 0.25f) : Color4(0.04f, 0.06f, 0.10f),
                                 true, focused ? Color4(0.45f, 0.96f, 1.0f) : Color4(0.28f, 0.36f, 0.48f));
            std::string disp = val.empty() ? hint : (val + (focused && ((int)(animTime * 2.0f) % 2 == 0) ? "_" : ""));
            UIRenderer::drawString(disp, r.x + 10.0f * s, r.y + 8.0f * s, 10.8f * s,
                                   val.empty() ? Color4(0.42f, 0.48f, 0.58f) : Color4(1.0f, 1.0f, 1.0f));
        };

        UIRenderer::drawString("1. COMMANDER IDENTITY & HOST ROOM", leftX + 18.0f * s, topY + 42.0f * s, 11.2f * s, Color4(0.98f, 0.82f, 0.30f));
        drawInputField(C.fldName, "PLAYER NAME", coopInputName, 0, "Knight1");
        drawInputField(C.fldHostCode, "CUSTOM ROOM CODE (BLANK = RANDOM 6-CHAR)", coopHostCode, 4, "AUTO e.g. A7K9P2");

        bool hovCreate = C.btnCreateRoom.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(C.btnCreateRoom.x, C.btnCreateRoom.y, C.btnCreateRoom.w, C.btnCreateRoom.h,
                             hovCreate ? Color4(0.14f, 0.48f, 0.32f) : Color4(0.10f, 0.34f, 0.22f),
                             true, Color4(0.42f, 1.0f, 0.62f));
        UIRenderer::drawStringCentered("CREATE WI-FI ROOM (MAX 10 PLAYERS)", C.btnCreateRoom.x + C.btnCreateRoom.w * 0.5f, C.btnCreateRoom.y + 11.0f * s, 11.0f * s, Color4(0.92f, 1.0f, 0.94f));

        float joinY = topY + 226.0f * s;
        UIRenderer::drawString("2. JOIN WI-FI ROOM BY CODE (NO IP NEEDED)", leftX + 18.0f * s, joinY + 4.0f * s, 11.2f * s, Color4(0.48f, 0.92f, 1.0f));
        drawInputField(C.fldJoinCode, "ENTER 6-CHAR ROOM CODE", coopInputCode, 3, "TYPE ROOM CODE TO JOIN");

        bool hovJoin = C.btnJoinRoom.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(C.btnJoinRoom.x, C.btnJoinRoom.y, C.btnJoinRoom.w, C.btnJoinRoom.h,
                             hovJoin ? Color4(0.16f, 0.38f, 0.62f) : Color4(0.11f, 0.26f, 0.44f),
                             true, Color4(0.45f, 0.88f, 1.0f));
        UIRenderer::drawStringCentered("JOIN WI-FI ROOM WITH CODE", C.btnJoinRoom.x + C.btnJoinRoom.w * 0.5f, C.btnJoinRoom.y + 11.0f * s, 11.0f * s, Color4(0.92f, 0.98f, 1.0f));

        // Auto-Discovered Nearby Wi-Fi Rooms List
        UIRenderer::drawString("NEARBY WI-FI ROOMS (" + std::to_string(coop.discoveredRooms.size()) + " FOUND):",
                               leftX + 18.0f * s, joinY + 124.0f * s, 9.6f * s, Color4(0.98f, 0.84f, 0.38f));
        for (int i = 0; i < 3; ++i) {
            const MenuRect& rr = C.btnNearbyRoom[i];
            if (i < (int)coop.discoveredRooms.size()) {
                const auto& dr = coop.discoveredRooms[i];
                bool hovR = rr.contains(hoverMouseX, hoverMouseY);
                bool selR = (selectedCoopRoomIdx == i);
                UIRenderer::drawRect(rr.x, rr.y, rr.w, rr.h,
                                     selR ? Color4(0.14f, 0.28f, 0.42f) : (hovR ? Color4(0.10f, 0.20f, 0.32f) : Color4(0.05f, 0.09f, 0.15f)),
                                     true, selR ? Color4(0.45f, 0.96f, 1.0f) : Color4(0.30f, 0.52f, 0.72f));
                int act = (dr.stageIdx / STAGES_PER_ACT) + 1;
                int sub = (dr.stageIdx % STAGES_PER_ACT) + 1;
                std::string stgS = dr.isEndless ? "ENDLESS" : ("STG " + std::to_string(act) + "-" + std::to_string(sub));
                std::string rowTxt = "HOST: " + dr.hostName + " | " + std::to_string(dr.playerCount) + "/10 | " + stgS + " [CODE LOCKED]";
                UIRenderer::drawString(rowTxt, rr.x + 8.0f * s, rr.y + 7.0f * s, 8.9f * s, Color4(0.85f, 0.96f, 1.0f));
            } else {
                UIRenderer::drawRect(rr.x, rr.y, rr.w, rr.h, Color4(0.03f, 0.05f, 0.08f, 0.7f), true, Color4(0.18f, 0.24f, 0.32f, 0.5f));
                UIRenderer::drawString(i == 0 ? "SCANNING WI-FI FOR ACTIVE ROOMS..." : "--- OPEN WI-FI CHANNEL ---",
                                       rr.x + 8.0f * s, rr.y + 7.0f * s, 8.6f * s, Color4(0.42f, 0.48f, 0.58f));
            }
        }

        // Status & Active Room Code Box
        float stY = joinY + 242.0f * s;
        UIRenderer::drawRect(leftX + 18.0f * s, stY, leftW - 36.0f * s, 68.0f * s, Color4(0.03f, 0.05f, 0.08f), true, Color4(0.96f, 0.77f, 0.24f, 0.65f));
        if (coop.isInRoom()) {
            UIRenderer::drawString("ACTIVE ROOM CODE: " + coop.roomCode + "  |  WI-FI SQUAD READY",
                                   leftX + 28.0f * s, stY + 10.0f * s, 11.0f * s, Color4(0.42f, 1.0f, 0.62f));
        } else {
            UIRenderer::drawString("NOT IN A ROOM YET", leftX + 28.0f * s, stY + 10.0f * s, 10.5f * s, Color4(0.75f, 0.80f, 0.88f));
        }
        UIRenderer::drawWrappedString(coop.statusBanner, leftX + 28.0f * s, stY + 32.0f * s, leftW - 56.0f * s, 9.2f * s, Color4(1.0f, 0.86f, 0.42f), 1.30f);

        if (coop.isInRoom()) {
            bool hovLeave = C.btnLeaveRoom.contains(hoverMouseX, hoverMouseY);
            UIRenderer::drawRect(C.btnLeaveRoom.x, C.btnLeaveRoom.y, C.btnLeaveRoom.w, C.btnLeaveRoom.h,
                                 hovLeave ? Color4(0.55f, 0.16f, 0.18f) : Color4(0.36f, 0.11f, 0.13f),
                                 true, Color4(1.0f, 0.42f, 0.42f));
            UIRenderer::drawStringCentered("LEAVE / CLOSE ROOM", C.btnLeaveRoom.x + C.btnLeaveRoom.w * 0.5f, C.btnLeaveRoom.y + 12.0f * s, 11.0f * s, Color4(1, 1, 1));
        }

        // Right Panel: 10-Player Roster & Host Mission Controls
        float rightX = leftX + leftW + 24.0f * s;
        float rightW = (float)screenW - rightX - 36.0f * s;
        UIRenderer::drawRect(rightX, topY, rightW, (float)screenH - topY - 26.0f * s,
                             Color4(0.05f, 0.08f, 0.14f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f, 0.72f));

        int pCount = coop.countPlayers();
        std::string rosterHdr = "SQUAD ROSTER (" + std::to_string(pCount) + " / " + std::to_string(CoopManager::MAX_COOP_PLAYERS) + " PLAYERS)";
        UIRenderer::drawString(rosterHdr, rightX + 18.0f * s, topY + 14.0f * s, 13.0f * s, Color4(0.98f, 0.82f, 0.30f));

        float slotW = (rightW - 48.0f * s) * 0.5f;
        float slotH = 52.0f * s;
        for (int i = 0; i < CoopManager::MAX_COOP_PLAYERS; i++) {
            int col = i % 2;
            int row = i / 2;
            float sx = rightX + 18.0f * s + (float)col * (slotW + 12.0f * s);
            float sy = topY + 48.0f * s + (float)row * (slotH + 10.0f * s);
            bool occ = coop.members[i].occupied;
            bool isH = (occ && coop.members[i].isHost);
            bool isMe = (occ && i == coop.localSlotIdx);
            Color4 sbg = occ ? (isH ? Color4(0.20f, 0.16f, 0.06f, 0.96f) : Color4(0.09f, 0.16f, 0.24f, 0.96f))
                             : Color4(0.04f, 0.05f, 0.08f, 0.75f);
            Color4 sbd = occ ? (isH ? Color4(1.0f, 0.82f, 0.28f) : Color4(0.38f, 0.86f, 1.0f))
                             : Color4(0.22f, 0.26f, 0.34f, 0.55f);
            UIRenderer::drawRect(sx, sy, slotW, slotH, sbg, true, sbd);
            std::string slotTag = "SLOT " + std::to_string(i + 1);
            if (occ) {
                std::string roleStr = isH ? "[HOST] " : "[ALLY] ";
                if (isMe) roleStr += "(YOU) ";
                UIRenderer::drawString(slotTag + " // " + roleStr + std::string(coop.members[i].name), sx + 12.0f * s, sy + 9.0f * s, 10.5f * s, sbd);
                UIRenderer::drawString(isH ? "AUTHORITY: STAGE, SPEED & SHARED BANK" : "CONNECTED - SHARED GOLD DEPLOY READY",
                                       sx + 12.0f * s, sy + 29.0f * s, 8.6f * s, Color4(0.75f, 0.90f, 0.84f));
            } else {
                UIRenderer::drawString(slotTag + " // OPEN SLOT (WAITING...)", sx + 12.0f * s, sy + 18.0f * s, 9.8f * s, Color4(0.45f, 0.50f, 0.60f));
            }
        }

        // Bottom Host Controls Area
        float ctrlY = (float)screenH - 186.0f * s;
        UIRenderer::drawRect(rightX + 18.0f * s, ctrlY, rightW - 36.0f * s, 148.0f * s,
                             Color4(0.04f, 0.06f, 0.11f, 0.96f), true, Color4(0.45f, 0.82f, 1.0f, 0.65f));
        bool amHost = coop.isHost() || !coop.isInRoom();
        UIRenderer::drawString(coop.isHost() ? "HOST MISSION CONFIGURATION (YOU CONTROL STAGE & SPEED)"
                                             : (coop.isInRoom() ? "MISSION SELECTED BY HOST (READ-ONLY FOR GUEST)"
                                                                : "HOST A ROOM OR JOIN WITH CODE TO BEGIN"),
                               rightX + 28.0f * s, ctrlY + 12.0f * s, 10.2f * s,
                               amHost ? Color4(0.45f, 1.0f, 0.65f) : Color4(0.98f, 0.82f, 0.35f));

        int stg = coop.hostSelectedStage;
        int act = (stg / STAGES_PER_ACT) + 1;
        int sub = (stg % STAGES_PER_ACT) + 1;
        std::string stgLabel = coop.hostEndlessMode
            ? "MODE: ENDLESS SURVIVAL"
            : ("STAGE " + std::to_string(act) + "-" + std::to_string(sub) + " (#" + std::to_string(stg + 1) + ")");

        UIRenderer::drawRect(C.btnStagePrev.x, C.btnStagePrev.y, C.btnStagePrev.w, C.btnStagePrev.h,
                             amHost ? Color4(0.14f, 0.22f, 0.32f) : Color4(0.08f, 0.10f, 0.14f), true, Color4(0.55f, 0.82f, 1.0f));
        UIRenderer::drawStringCentered("<", C.btnStagePrev.x + C.btnStagePrev.w * 0.5f, C.btnStagePrev.y + 10.0f * s, 13.0f * s, Color4(1, 1, 1));

        UIRenderer::drawRect(C.btnStagePrev.x + 54.0f * s, C.btnStagePrev.y, 240.0f * s, C.btnStagePrev.h,
                             Color4(0.07f, 0.11f, 0.18f), true, Color4(0.96f, 0.77f, 0.24f, 0.65f));
        UIRenderer::drawStringCentered(stgLabel, C.btnStagePrev.x + 174.0f * s, C.btnStagePrev.y + 11.0f * s, 10.6f * s, Color4(1.0f, 0.90f, 0.42f));

        UIRenderer::drawRect(C.btnStageNext.x, C.btnStageNext.y, C.btnStageNext.w, C.btnStageNext.h,
                             amHost ? Color4(0.14f, 0.22f, 0.32f) : Color4(0.08f, 0.10f, 0.14f), true, Color4(0.55f, 0.82f, 1.0f));
        UIRenderer::drawStringCentered(">", C.btnStageNext.x + C.btnStageNext.w * 0.5f, C.btnStageNext.y + 10.0f * s, 13.0f * s, Color4(1, 1, 1));

        UIRenderer::drawRect(C.btnEndlessToggle.x, C.btnEndlessToggle.y, C.btnEndlessToggle.w, C.btnEndlessToggle.h,
                             coop.hostEndlessMode ? Color4(0.38f, 0.14f, 0.16f) : Color4(0.12f, 0.22f, 0.32f),
                             true, coop.hostEndlessMode ? Color4(1.0f, 0.45f, 0.42f) : Color4(0.45f, 0.85f, 1.0f));
        UIRenderer::drawStringCentered(coop.hostEndlessMode ? "SWITCH TO CAMPAIGN" : "SWITCH TO ENDLESS",
                                       C.btnEndlessToggle.x + C.btnEndlessToggle.w * 0.5f, C.btnEndlessToggle.y + 11.0f * s, 9.4f * s, Color4(1, 1, 1));

        static const char* kDiffNames[] = { "NORMAL", "HARD", "NIGHTMARE", "HELL", "EXTREME" };
        int dIdx = std::clamp(coop.hostDifficulty, 0, 4);
        UIRenderer::drawRect(C.btnDiffNext.x, C.btnDiffNext.y, C.btnDiffNext.w, C.btnDiffNext.h,
                             Color4(0.18f, 0.14f, 0.26f), true, Color4(0.84f, 0.56f, 1.0f));
        UIRenderer::drawStringCentered(std::string("DIFF: ") + kDiffNames[dIdx],
                                       C.btnDiffNext.x + C.btnDiffNext.w * 0.5f, C.btnDiffNext.y + 11.0f * s, 9.8f * s, Color4(0.95f, 0.82f, 1.0f));

        bool canStart = coop.isHost();
        bool hovStart = canStart && C.btnStartMatch.contains(hoverMouseX, hoverMouseY);
        UIRenderer::drawRect(C.btnStartMatch.x, C.btnStartMatch.y, C.btnStartMatch.w, C.btnStartMatch.h,
                             canStart ? (hovStart ? Color4(0.18f, 0.56f, 0.26f) : Color4(0.12f, 0.42f, 0.20f))
                                      : Color4(0.10f, 0.12f, 0.16f),
                             true, canStart ? Color4(0.42f, 1.0f, 0.58f) : Color4(0.32f, 0.36f, 0.44f));
        UIRenderer::drawStringCentered(
            canStart ? ("START CO-OP BATTLE (" + std::to_string(pCount) + "/10 PLAYERS) ->")
                     : (coop.isGuest() ? "WAITING FOR HOST TO START MATCH..." : "HOST A ROOM ON THE LEFT TO LAUNCH CO-OP"),
            C.btnStartMatch.x + C.btnStartMatch.w * 0.5f, C.btnStartMatch.y + 16.0f * s, 12.2f * s,
            canStart ? Color4(1.0f, 0.98f, 0.82f) : Color4(0.55f, 0.60f, 0.68f));
    }

    MenuAction handleCoopClick(int mx, int my, int screenW, int screenH, CoopManager& coop) {
        CoopLobbyLayout C = computeCoopLayout(screenW, screenH);
        if (C.btnBack.contains(mx, my)) {
            if (coop.isInRoom()) coop.closeRoom();
            return MenuAction::None;
        }
        if (C.fldName.contains(mx, my))     { coopFocusField = 0; return MenuAction::None; }
        if (C.fldJoinCode.contains(mx, my)) { coopFocusField = 3; return MenuAction::None; }
        if (C.fldHostCode.contains(mx, my)) { coopFocusField = 4; return MenuAction::None; }

        for (int i = 0; i < 3; ++i) {
            if (C.btnNearbyRoom[i].contains(mx, my) && i < (int)coop.discoveredRooms.size()) {
                selectedCoopRoomIdx = i;
                coopFocusField = 3;
                coop.statusBanner = "SELECTED HOST [" + coop.discoveredRooms[i].hostName + "] -> ENTER 6-CHAR ROOM CODE & CLICK JOIN!";
                return MenuAction::None;
            }
        }

        if (C.btnCreateRoom.contains(mx, my)) {
            coop.hostRoom(coopInputName.empty() ? "HostKnight" : coopInputName,
                          coop.hostSelectedStage, coop.hostDifficulty, coopHostCode);
            return MenuAction::None;
        }
        if (C.btnJoinRoom.contains(mx, my)) {
            coop.joinRoomByCode(coopInputCode, coopInputName.empty() ? "AllyKnight" : coopInputName);
            return MenuAction::None;
        }
        if (coop.isInRoom() && C.btnLeaveRoom.contains(mx, my)) {
            coop.closeRoom();
            return MenuAction::None;
        }
        if (coop.isHost()) {
            if (C.btnStagePrev.contains(mx, my)) {
                coop.hostSelectedStage = std::max(0, coop.hostSelectedStage - 1);
                coop.broadcastRoster();
            } else if (C.btnStageNext.contains(mx, my)) {
                coop.hostSelectedStage = std::min(TOTAL_CAMPAIGN_STAGES - 1, coop.hostSelectedStage + 1);
                coop.broadcastRoster();
            } else if (C.btnEndlessToggle.contains(mx, my)) {
                coop.hostEndlessMode = !coop.hostEndlessMode;
                coop.broadcastRoster();
            } else if (C.btnDiffNext.contains(mx, my)) {
                coop.hostDifficulty = (coop.hostDifficulty + 1) % 5;
                coop.broadcastRoster();
            } else if (C.btnStartMatch.contains(mx, my)) {
                return MenuAction::CoopStartMatch;
            }
        }
        return MenuAction::None;
    }

    static bool isCoopBackHit(int mx, int my, int screenW, int screenH) {
        return computeCoopLayout(screenW, screenH).btnBack.contains(mx, my);
    }

    void handleCoopChar(wchar_t ch) {
        std::string* target = nullptr;
        size_t maxLen = 16;
        bool upper = false;
        if (coopFocusField == 0) { target = &coopInputName; maxLen = 16; }
        else if (coopFocusField == 3) { target = &coopInputCode; maxLen = 11; upper = true; }
        else if (coopFocusField == 4) { target = &coopHostCode; maxLen = 11; upper = true; }
        if (!target) return;
        if (ch == 8) {
            if (!target->empty()) target->pop_back();
            return;
        }
        if (ch >= 32 && ch < 127 && target->size() < maxLen) {
            char c = (char)ch;
            if (upper && c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
            target->push_back(c);
        }
    }
};

} // namespace MedievalTD

