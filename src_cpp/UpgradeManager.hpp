#pragma once

#include "Common.hpp"
#include "SkinManager.hpp"
#include "GearSystem.hpp"
#include <string>
#include <vector>
#include <cmath>
#include <cstdio>
#include <ctime>

namespace MedievalTD {

struct UpgradeOption {
    UnitType unitType;
    bool isCastle;
    std::string name;
    std::string description;
    int level;
    int maxLevel;
    int baseCost;
    int costStep;
};

class UpgradeManager {
public:
    static constexpr int64_t MAX_TREASURY = 999999999999999LL; // 999.99T cap prevents signed wrap-around
    int64_t treasury = 500; // Everyday Silver Coins investment pouch (500 COINS starter)
    mutable bool repairedNegativeTreasury = false;
    bool appliedCoinDeflation1500x = true; // True for fresh profiles; legacy pre-MTDd saves are deflated /1500 once on load

    void clampTreasury() {
        treasury = std::clamp<int64_t>(treasury, 0LL, MAX_TREASURY);
    }

    void addCoins(int64_t delta) {
        if (treasury < 0) treasury = 0;
        if (delta <= 0) return;
        if (treasury >= MAX_TREASURY - delta) treasury = MAX_TREASURY;
        else treasury += delta;
    }

    bool spendCoins(int64_t cost) {
        if (treasury < 0) treasury = 0;
        if (cost <= 0) return true;
        if (treasury < cost) return false;
        treasury -= cost;
        return true;
    }

    // Castle Wall upgrade level, Rampart Archer Garrison & Breakthrough
    int castleWallLevel = 0;
    int wallArcherLevel = 0;
    bool isCastleBreakthrough = false;
    int maxUnlockedStage = 0; // 0-based stage index: Stage 1-1 (idx 0) up to Stage 5-20 (idx 99)

    // Per-unit configurable deployment squad count (1..15, default 3 for Knight, 1 for others)
    static constexpr int LEGACY_SLOT_CAP = 384;
    static constexpr int SLOT_CAP_512 = 512;
    static constexpr int SLOT_CAP_640 = 640;
    static constexpr int SLOT_CAP_704 = 704;
    static constexpr int UNIT_SLOT_CAP = 768; // 12 * 64 slots
    static constexpr int CHRONO_GENERAL_PRICE = 200000000;
    uint8_t unitDeployCounts[UNIT_SLOT_CAP] = {};

    // Specialized Support & Economy Unit Contracts (Optional early purchase in Citadel Exchange)
    bool isPriestPurchased = false;
    bool isShieldSmithPurchased = false;
    bool isAegisKnightPurchased = false;
    bool isChaplainPurchased = false;
    bool isGoldCaravanPurchased = false;
    bool isTreasuryMintPurchased = false;
    bool isArcaneAirshipPurchased = false;

    // Specialized Support & Aerial Rewards
    bool isAlchemistUnlocked = false;
    bool isWarDrummerUnlocked = false;
    bool isSkyRiderUnlocked = false;

    // Early Coin Recruit bitmask (768 unit slots) & Casino first-3-play big-win luck counters (6 games)
    uint64_t purchasedTroopsMask[UNIT_SLOT_CAP / 64] = {};
    int casinoFirstFivePlays[6] = { 0, 0, 0, 0, 0, 0 };
    bool hasSeenCasinoGuide = false;                  // Shows bottom-left 3D Casino Hostess guide on first Casino entry

    // Time-Based Progression Tracking & Autosave Timestamp
    double totalPlayTimeSec = 0.0;
    mutable int64_t lastSavedUnixTime = 0;

    std::string formatPlayTime() const {
        long long totalSec = (long long)std::max(0.0, totalPlayTimeSec);
        int h = (int)(totalSec / 3600);
        int m = (int)((totalSec % 3600) / 60);
        int s = (int)(totalSec % 60);
        char buf[32];
        snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, s);
        return std::string(buf);
    }

    std::string formatLastSavedAgo() const {
        if (lastSavedUnixTime <= 0) return "NEVER";
        long long diff = (long long)std::time(nullptr) - (long long)lastSavedUnixTime;
        if (diff < 3) return "JUST NOW";
        if (diff < 60) return std::to_string((int)diff) + "S AGO";
        if (diff < 3600) return std::to_string((int)(diff / 60)) + "M AGO";
        return std::to_string((int)(diff / 3600)) + "H AGO";
    }

    // Unlocked Playable Generals Bitmask (Bits 0..7 correspond to HeroEmpressXuanYu..HeroChronoTraveler + HeroYume)
    uint32_t unlockedGeneralsMask = 0;

    // Unlocked x-10 / x-20 Milestone Ultimate Champions Bitmask (Bits 0..9 -> Stage 10, 20, ..., 100)
    uint32_t ultimateMilestonesMask = 0;

    // Selected Battle Difficulty (persisted in MTD9)
    GameDifficulty selectedDifficulty = GameDifficulty::Normal;
    int maxUnlockedStageByDiff[5] = { 0, 0, 0, 0, 0 }; // 0-based frontier per difficulty (0=Normal .. 4=Ultimate)
    uint64_t unitDiffMasteryMask[4][UNIT_SLOT_CAP / 64] = {}; // 768-bit mask per tier

    // Beta 0.0.21+: Gacha Gear Inventory (50,000 slots for Generals & Forge Vault) + 60-Turn Monthly Soldier Training Cores
    static constexpr size_t MAX_GEAR_INVENTORY = 50000;
    static constexpr int TRAINING_TOTAL_TURNS = 60; // 1 Month = 30 Days x 2 Sessions (Morning & Afternoon)
    static constexpr int MAX_TRAINING_MENTORS = 9;  // Up to 9 Mentor General slots at Turn 1 Start
    static constexpr size_t MAX_TRAINING_CORES = 5000;

    struct TrainingCore {
        uint32_t uid = 0;
        uint16_t sourceUnitType = 0;
        uint8_t grade = 0; // 0=D, 1=C, 2=B, 3=A, 4=S, 5=SS, 6=SSS, 7=EX
        uint8_t reserved = 0;
        int32_t totalScore = 500;
        float hpPct = 0.0f;
        float atkPct = 0.0f;
        float armorFlat = 0.0f;
        float atkSpdPct = 0.0f;
        float critPct = 0.0f;
        float moveSpdPct = 0.0f;
    };

    struct TrainingSessionState {
        uint8_t active = 0;
        uint8_t turn = 0;      // 0..60 completed turns
        uint8_t energy = 100;  // 0..100
        uint8_t mood = 2;      // 0=Awful, 1=Bad, 2=Normal, 3=Good, 4=Great
        uint16_t traineeUnit = 0;
        uint8_t isAngry = 0;   // 1 = Angry (triggered on mood drop -> injury risk & stat loss)
        uint8_t badStatus = 0; // 0=None, 1=Dislocated (Trat Khop), 2=Muscle Strain, 3=Burnout
        int32_t statHp = 100;
        int32_t statAtk = 100;
        int32_t statArm = 100;
        int32_t statSpd = 100;
        int32_t statCrit = 100;
        int32_t bonusScore = 0;
        uint8_t drillLv[5] = { 1, 1, 1, 1, 1 };
        uint8_t drillCount[5] = {};
        uint8_t greatCount = 0;
        uint8_t failCount = 0;
        uint32_t lastMintedCoreUid = 0;
    };

    uint32_t gearNextUid = 1;
    std::vector<GearItem> gearInventory;
    uint32_t equippedGearIds[UNIT_SLOT_CAP][6] = {};
    uint8_t unitSkillLevel[UNIT_SLOT_CAP] = {};       // Legacy Skill Slot 0 mirror (Generals only)
    uint8_t unitSkillLevels[UNIT_SLOT_CAP][3] = {};   // [0]=Basic/Yield, [1]=Resonance/Prod, [2]=Liberation/Burst (Lv 0..10, Generals only)
    uint32_t trainingCoreNextUid = 1;
    std::vector<TrainingCore> trainingCores;
    uint32_t equippedTrainingCoreId[UNIT_SLOT_CAP] = {};
    TrainingSessionState trainingSession{};
    uint16_t trainingMentorSlots[MAX_TRAINING_MENTORS] = {};   // Pre-run 9 Mentor General slots (0 = empty, else (int)UnitType + 1)
    uint16_t activeTrainingMentors[MAX_TRAINING_MENTORS] = {}; // Snapshot active inside current training session
    uint8_t trainingBadStatusTurns = 0;                        // Remaining turns on badStatus injury
    int64_t lastFreeSkinGachaHour = 0;
    int gachaPityCounter[CHEST_TIER_COUNT] = { 0, 0, 0, 0, 0, 0, 0 }; // 75-Roll Guaranteed Pos 4..7 Pity per Chest Level (1..7)
    std::vector<uint8_t> lastGachaPityFlags;          // Transient per-roll pity highlight flags for UI modal
    uint16_t chestAutoDiscardMask = 0;                // Bitmask 0..10: auto-discard rolled gear on chest open
    uint8_t  chestAutoDiscardMode = 0;                // 0 = Break -> Forge Dust & Stones, 1 = Sell -> Coins
    int      lastChestAutoDiscardedCount = 0;
    uint64_t lastChestAutoDust = 0;
    uint64_t lastChestAutoCrystals = 0;
    int64_t  lastChestAutoCoins = 0;
    std::vector<uint8_t> lastGachaAutoDiscardedFlags;
    uint32_t subStageClearedMask = 0;                 // 20-bit clear mask for Act 6-7 Sub-Stages (6-1S..7-19S)
    bool isNenePossessed = false;                     // True while Vampire Lord Vladrik holds Rabbit-Kin Nene captive until Stage 12-20 rescue

    // Forge Enhancement, Hero Build (Lv 1..400 + Breakthrough every 20 Lv) & 5-Tier EXP Books
    static constexpr uint64_t HERO_EXP_BOOK_VALS[5] = { 1000ULL, 12500ULL, 50000ULL, 200000ULL, 1000000ULL };
    uint64_t forgeDust = 0;                           // Material from Breaking Gacha Gear -> used to Forge gear +0..+20
    uint64_t heroEnhCrystals = 0;                     // Upgrade stones from Stage Clears & Dismantling -> used for Hero Breakthrough
    uint64_t heroExpBank = 0;                         // Legacy save field (<=999 sub-book EXP shard buffer; >=1000 migrated to Books on load)
    uint64_t heroExpBooks[5] = {};                    // 0:White(1K), 1:Green(12.5K), 2:Blue(50K), 3:Purple(200K), 4:Gold(1M)
    static constexpr int LEGACY_HERO_SLOT_COUNT   = 8;
    static constexpr int FEATURED_GENERAL_COUNT   = 8;
    static constexpr int OFFBANNER_GENERAL_COUNT  = 17;
    static constexpr int HERO_SLOT_COUNT          = 25; // 8 Featured + 17 Off-Banner (5F + 12M)
    static constexpr int DUAL_BANNER_COUNT        = 4;
    uint16_t heroLevels[HERO_SLOT_COUNT] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
    uint8_t  heroBreakthroughTier[HERO_SLOT_COUNT] = {};              // 0..16 Breakthrough tiers unlocked every 20 levels
    uint64_t heroExp[HERO_SLOT_COUNT] = {};                           // Invested EXP bar toward next level for each General
    uint8_t  heroTalentLevel[HERO_SLOT_COUNT] = {};                   // 0..6 activated duplicate Talent Rank (T1..T6)
    uint16_t heroTalentSeals[HERO_SLOT_COUNT] = {};                   // Owned duplicate Talent Seals per General
    uint32_t recruitRollCount = 0;                                    // 0..99 rolls toward next General Recruit Ticket
    uint32_t recruitTotalRolls = 0;                                   // Lifetime Character Recruit rolls
    uint32_t generalRecruitTickets = 0;                               // +1 Ticket earned every 100 Character Recruit rolls
    uint32_t recruitPasses = 0;                                       // Free single-roll Character Recruit Passes
    uint8_t  recruitFocusGeneralIdx = 7;                              // 0..7 selected Focus General (Weapon Banner, default 7 = Yume)
    uint8_t  activeDualBannerIdx = 0;                                 // 0..3 selected Dual-5* Character Banner
    bool     charBannerGuaranteedUp = false;                          // True if previous 5* lost 50/50 -> guarantees Featured Duo on next 5*
    static constexpr uint64_t RECRUIT_SINGLE_STONE_COST = 160ULL;     // Astral Stones per pull (NEVER Coins!)
    static constexpr uint64_t RECRUIT_TEN_STONE_COST    = 1600ULL;
    static constexpr int      RECRUIT_GOLD_RATE_PER_1000 = 5;         // Exact 0.5% base 5-Star Gold drop rate
    static constexpr uint32_t RECRUIT_CHAR_HARD_PITY     = 90;        // Hard Pity for Character Banner
    static constexpr uint32_t RECRUIT_WEAPON_HARD_PITY   = 80;        // Hard Pity for Weapon Banner
    static constexpr uint32_t RECRUIT_TICKET_THRESHOLD   = 100;
    uint64_t astralStones = 0;                                        // Earned from Daily Quests, Achievements & Citadel Rewards
    uint32_t charBannerPity = 0;
    uint32_t weaponBannerPity = 0;
    int64_t  dailyQuestEpochDay = -1;
    uint32_t dailyQuestClaimedMask = 0;
    uint32_t dailyStagesCleared = 0;
    uint32_t dailyRecruitRolls = 0;
    uint32_t dailyUpgradesDone = 0;
    uint32_t achievementClaimedMask = 0;
    uint32_t totalStagesCleared = 0;
    uint32_t totalWeaponsPulled = 0;

    // Citadel Level (1..2000), Main Quests (24), 40 Achievements (64-bit) & One-Time Story Flags
    static constexpr int      DAILY_QUEST_COUNT = 6;
    static constexpr int      ACHIEVEMENT_COUNT = 16;
    static constexpr int      ACHIEVEMENT_TIER_COUNT = 4; // 0=Bronze, 1=Silver, 2=Gold, 3=Diamond
    static constexpr int      ACHIEVEMENT_TOTAL_TROPHIES = ACHIEVEMENT_COUNT * ACHIEVEMENT_TIER_COUNT; // 64
    static constexpr uint64_t ACHIEVEMENT_TIER_REWARDS[ACHIEVEMENT_TIER_COUNT] = { 10ULL, 15ULL, 20ULL, 30ULL };
    static constexpr int      MAIN_QUEST_COUNT  = 24;
    static constexpr int      MAX_CITADEL_LEVEL     = 2000;
    static constexpr int      CITADEL_LV1_STAMINA   = 60;
    static constexpr uint64_t CITADEL_EXP_CAMPAIGN  = 20ULL;
    static constexpr uint64_t CITADEL_EXP_FARM      = 50ULL;
    static constexpr uint64_t CITADEL_EXP_BOSS      = 200ULL;
    int      citadelLevel = 1;
    uint64_t citadelExp = 0;
    int      citadelRewardClaimedUpTo = 1;
    uint32_t mainQuestClaimedMask = 0;
    uint64_t achievementClaimedMask64 = 0;
    uint8_t  achievementClaimedTier[ACHIEVEMENT_COUNT] = {};
    uint32_t totalBossesCleared = 0;
    uint32_t totalFarmsCleared = 0;
    uint64_t seenPreStoryMask[4] = {};
    uint64_t seenPostStoryMask[4] = {};
    uint32_t seenSubPreStoryMask = 0;
    uint32_t seenSubPostStoryMask = 0;
    bool     seenVladCutscene = false;
    bool     seenStage11IntroCutscene = false;
    bool     part0Cleared1220 = false;
    int      part1MaxUnlocked = 0;
    uint32_t part1ClearedMask = 0u;
    static constexpr int MAX_LOADOUT_GENERALS = 5;
    static constexpr int MAX_LOADOUT_SOLDIERS = 25;
    bool battleLoadoutCustom = false;
    uint64_t battleLoadoutMask[UNIT_SLOT_CAP / 64] = {};
    uint64_t materialBag[128] = {};                   // 108 Gacha Materials & Consumables (Skill Books, Relics, EXP, Ores, Boss Trophies)

    // Farm Domain Stamina System (Unlocks at Act 2! Lv 1 Citadel = 60 Max Stamina, +20 every 5 levels up to +600 max bonus => 660 total; +1/7m30s + Reserve)
    static constexpr int MAX_CITADEL_STAMINA_BONUS = 600;
    static constexpr int MAX_FARM_STAMINA = CITADEL_LV1_STAMINA + MAX_CITADEL_STAMINA_BONUS;
    static constexpr int MAX_FARM_RESERVE = 5000;
    static constexpr int STAMINA_REGEN_SEC = 450; // 1 Stamina per 7 minutes 30 seconds
    static constexpr int FARM_RUN_STAMINA_COST = 40;
    int farmStamina = CITADEL_LV1_STAMINA;
    int farmReserveStamina = 0;
    int64_t lastStaminaUnixTime = 0;

    int getCitadelStaminaBonus() const {
        return std::min(MAX_CITADEL_STAMINA_BONUS, (std::max(1, citadelLevel) / 5) * 20);
    }

    int getMaxFarmStamina() const {
        return CITADEL_LV1_STAMINA + getCitadelStaminaBonus();
    }

    // Raid Quota System: Max 7 Raids / Week (Monday reset) & Max 30 Raids / Month (1st of month reset)
    static constexpr int MAX_RAID_WEEKLY  = 7;
    static constexpr int MAX_RAID_MONTHLY = 30;
    int64_t  raidWeekKey = 0;
    int64_t  raidMonthKey = 0;
    int32_t  raidWeeklyUsed = 0;
    int32_t  raidMonthlyUsed = 0;
    uint32_t raidBossClearedMask = 0u;

    static std::tm getLocalCalendarTm(std::time_t t) {
        std::tm out{};
        localtime_s(&out, &t);
        return out;
    }

    static int64_t getCurrentLocalMonthKey() {
        std::tm lt = getLocalCalendarTm(std::time(nullptr));
        return (int64_t)(lt.tm_year + 1900) * 100LL + (int64_t)(lt.tm_mon + 1);
    }

    static int64_t getCurrentLocalWeekKey() {
        std::tm lt = getLocalCalendarTm(std::time(nullptr));
        int daysSinceMon = (lt.tm_wday + 6) % 7; // Mon=0 .. Sun=6
        lt.tm_mday -= daysSinceMon;
        lt.tm_hour = 0; lt.tm_min = 0; lt.tm_sec = 0; lt.tm_isdst = -1;
        std::mktime(&lt);
        return (int64_t)(lt.tm_year + 1900) * 10000LL + (int64_t)(lt.tm_mon + 1) * 100LL + (int64_t)lt.tm_mday;
    }

    static int64_t getSecondsUntilNextWeekReset() {
        std::time_t now = std::time(nullptr);
        std::tm lt = getLocalCalendarTm(now);
        int daysUntilMon = 7 - ((lt.tm_wday + 6) % 7);
        lt.tm_mday += daysUntilMon;
        lt.tm_hour = 0; lt.tm_min = 0; lt.tm_sec = 0; lt.tm_isdst = -1;
        std::time_t nextMon = std::mktime(&lt);
        return std::max<int64_t>(0LL, (int64_t)nextMon - (int64_t)now);
    }

    static int64_t getSecondsUntilNextMonthReset() {
        std::time_t now = std::time(nullptr);
        std::tm lt = getLocalCalendarTm(now);
        lt.tm_mon += 1;
        lt.tm_mday = 1;
        lt.tm_hour = 0; lt.tm_min = 0; lt.tm_sec = 0; lt.tm_isdst = -1;
        std::time_t nextMo = std::mktime(&lt);
        return std::max<int64_t>(0LL, (int64_t)nextMo - (int64_t)now);
    }

    void syncRaidQuotaRollover() {
        int64_t wk = getCurrentLocalWeekKey();
        int64_t mo = getCurrentLocalMonthKey();
        if (raidWeekKey != wk) {
            raidWeekKey = wk;
            raidWeeklyUsed = 0;
        }
        if (raidMonthKey != mo) {
            raidMonthKey = mo;
            raidMonthlyUsed = 0;
        }
        raidWeeklyUsed = std::clamp(raidWeeklyUsed, 0, MAX_RAID_WEEKLY);
        raidMonthlyUsed = std::clamp(raidMonthlyUsed, 0, MAX_RAID_MONTHLY);
    }

    int getRaidWeeklyUsed() const {
        return (raidWeekKey == getCurrentLocalWeekKey()) ? std::clamp(raidWeeklyUsed, 0, MAX_RAID_WEEKLY) : 0;
    }

    int getRaidMonthlyUsed() const {
        return (raidMonthKey == getCurrentLocalMonthKey()) ? std::clamp(raidMonthlyUsed, 0, MAX_RAID_MONTHLY) : 0;
    }

    int getRaidWeeklyRemaining() const {
        return std::max(0, MAX_RAID_WEEKLY - getRaidWeeklyUsed());
    }

    int getRaidMonthlyRemaining() const {
        return std::max(0, MAX_RAID_MONTHLY - getRaidMonthlyUsed());
    }

    int getRaidEffectiveRemaining() const {
        return std::min(getRaidWeeklyRemaining(), getRaidMonthlyRemaining());
    }

    bool isRaidBossCleared(int bossIdx) const {
        if (bossIdx < 0 || bossIdx >= RAID_BOSS_COUNT) return false;
        return (raidBossClearedMask & (1u << bossIdx)) != 0u;
    }

    bool canStartRaid(int attempts = 1, std::string* outReason = nullptr) {
        syncRaidQuotaRollover();
        int req = std::max(1, attempts);
        int moRem = getRaidMonthlyRemaining();
        int wkRem = getRaidWeeklyRemaining();
        if (moRem <= 0) {
            if (outReason) *outReason = "MONTHLY RAID LIMIT REACHED (30/30) - WAIT UNTIL NEXT MONTH!";
            return false;
        }
        if (wkRem <= 0) {
            if (outReason) *outReason = "WEEKLY RAID LIMIT REACHED (7/7) - WAIT UNTIL NEXT WEEK!";
            return false;
        }
        int effRem = std::min(wkRem, moRem);
        if (req > effRem) {
            if (outReason) *outReason = "ONLY " + std::to_string(effRem) + " RAID ATTEMPT(S) LEFT (WK " +
                                        std::to_string(wkRem) + "/7 | MO " + std::to_string(moRem) + "/30)!";
            return false;
        }
        return true;
    }

    bool consumeRaidAttempts(int attempts = 1) {
        std::string reason;
        if (!canStartRaid(attempts, &reason)) return false;
        int req = std::max(1, attempts);
        raidWeeklyUsed = std::clamp(raidWeeklyUsed + req, 0, MAX_RAID_WEEKLY);
        raidMonthlyUsed = std::clamp(raidMonthlyUsed + req, 0, MAX_RAID_MONTHLY);
        saveGame();
        return true;
    }

    void refundRaidAttempts(int attempts = 1) {
        syncRaidQuotaRollover();
        int req = std::max(1, attempts);
        raidWeeklyUsed = std::max(0, raidWeeklyUsed - req);
        raidMonthlyUsed = std::max(0, raidMonthlyUsed - req);
        saveGame();
    }

    bool isFarmUnlocked() const {
        if (maxUnlockedStage >= 20) return true;
        for (int i = 0; i < 5; i++) {
            if (maxUnlockedStageByDiff[i] >= 20) return true;
        }
        return false;
    }

    // 30-Item Daily Gacha Coin Bazaar (10 Random Discounts, +50 Stamina Pack, Fair Rarity Pricing, Daily Restock)
    static constexpr int DAILY_BAZAAR_COUNT = 30;
    struct DailyBazaarOffer {
        uint8_t kind = 0;        // 0 = CraftMat (108), 1 = +50 Farm Stamina Pack, 2 = Direct Gacha Gear, 3 = Mystery Chest Pull, 4 = Forge/Stone/EXP Pack
        uint8_t rarity = 0;      // 0..5 for Shop/Mats/Packs, 0..10 for Direct Gear
        uint8_t discountPct = 0; // 0 or 20..60% (randomly 10 out of 30 items)
        uint8_t stock = 1;
        uint8_t maxStock = 1;
        uint8_t bundleQty = 1;
        uint16_t itemId = 0;     // MatId (0..107), Stamina amount (50), ChestTier (0..4), Pack tier (0..4)
        int baseCoinPrice = 500;
        GearItem gearPreview{};
    };
    int64_t dailyBazaarEpochDay = -1;
    DailyBazaarOffer dailyBazaar[DAILY_BAZAAR_COUNT] = {};

    void syncFarmStamina() {
        int64_t now = static_cast<int64_t>(std::time(nullptr));
        int maxStam = getMaxFarmStamina();
        if (lastStaminaUnixTime <= 0 || lastStaminaUnixTime > now) {
            lastStaminaUnixTime = now;
            return;
        }
        if (farmStamina >= maxStam && farmReserveStamina >= MAX_FARM_RESERVE) {
            lastStaminaUnixTime = now;
            return;
        }
        int64_t elapsed = now - lastStaminaUnixTime;
        if (elapsed < STAMINA_REGEN_SEC) return;
        int64_t gained = elapsed / STAMINA_REGEN_SEC;
        lastStaminaUnixTime += gained * STAMINA_REGEN_SEC;

        if (farmStamina < maxStam) {
            int64_t room = maxStam - farmStamina;
            int64_t addMain = std::min(gained, room);
            farmStamina += (int)addMain;
            gained -= addMain;
        }
        if (gained > 0 && farmStamina >= maxStam && farmReserveStamina < MAX_FARM_RESERVE) {
            int64_t roomRes = MAX_FARM_RESERVE - farmReserveStamina;
            farmReserveStamina += (int)std::min(gained, roomRes);
        }
        if (farmStamina >= maxStam && farmReserveStamina >= MAX_FARM_RESERVE) {
            lastStaminaUnixTime = now;
        }
    }

    int getSecondsToNextStamina() const {
        if (farmStamina >= getMaxFarmStamina() && farmReserveStamina >= MAX_FARM_RESERVE) return 0;
        int64_t now = static_cast<int64_t>(std::time(nullptr));
        if (lastStaminaUnixTime <= 0 || lastStaminaUnixTime > now) return STAMINA_REGEN_SEC;
        int64_t rem = (now - lastStaminaUnixTime) % STAMINA_REGEN_SEC;
        return std::max(1, STAMINA_REGEN_SEC - (int)rem);
    }

    bool consumeFarmStamina(int cost = FARM_RUN_STAMINA_COST) {
        if (cost <= 0) return true;
        syncFarmStamina();
        int maxStam = getMaxFarmStamina();
        // Always spend primary stamina first, then automatically draw any remainder from the 5,000 Reserve!
        if (farmStamina + farmReserveStamina < cost) return false;
        bool wasAtCap = (farmStamina >= maxStam && farmReserveStamina >= MAX_FARM_RESERVE);
        int fromMain = std::min(farmStamina, cost);
        int fromRes = cost - fromMain;
        farmStamina -= fromMain;
        farmReserveStamina -= fromRes;
        if (wasAtCap || lastStaminaUnixTime <= 0) {
            lastStaminaUnixTime = static_cast<int64_t>(std::time(nullptr));
        }
        saveGame();
        return true;
    }

    int transferReserveStamina(int wantAmount = MAX_FARM_STAMINA) {
        syncFarmStamina();
        int room = getMaxFarmStamina() - farmStamina;
        int take = std::min({ wantAmount, room, farmReserveStamina });
        if (take <= 0) return 0;
        farmReserveStamina -= take;
        farmStamina += take;
        saveGame();
        return take;
    }

    void grantFarmStaminaWithOverflow(int add) {
        syncFarmStamina();
        if (add <= 0) return;
        int mainRoom = std::max(0, getMaxFarmStamina() - farmStamina);
        int toMain = std::min(add, mainRoom);
        farmStamina += toMain;
        int rem = add - toMain;
        if (rem > 0) {
            farmReserveStamina = std::min(MAX_FARM_RESERVE, farmReserveStamina + rem);
        }
    }

    void refundFarmStamina(int amount) {
        if (amount <= 0) return;
        grantFarmStaminaWithOverflow(amount);
        saveGame();
    }

    bool useCraftMatItem(int matId, std::string& outMsg) {
        if (matId < 0 || matId >= CRAFT_MAT_COUNT || materialBag[matId] == 0) return false;
        if (!IsCraftMatUsable(matId)) return false;
        const CraftMatMeta& m = GetCraftMatMeta(matId);
        materialBag[matId]--;
        treasury += m.coinsGain;
        uint64_t mintedBooks[5] = {};
        if (m.expGain > 0) awardExpAsBooks((uint64_t)m.expGain, mintedBooks);
        forgeDust += (uint64_t)m.dustGain;
        heroEnhCrystals += (uint64_t)m.stonesGain;
        if (m.stamGain > 0) grantFarmStaminaWithOverflow(m.stamGain);

        outMsg = std::string(m.name) + " USED:";
        if (m.coinsGain > 0)  outMsg += " +" + formatCurrency(m.coinsGain) + " Coins";
        if (m.expGain > 0)    outMsg += " +" + std::to_string(m.expGain) + " EXP (Books)";
        if (m.dustGain > 0)   outMsg += " +" + std::to_string(m.dustGain) + " Dust";
        if (m.stonesGain > 0) outMsg += " +" + std::to_string(m.stonesGain) + " Stones";
        if (m.stamGain > 0)   outMsg += " +" + std::to_string(m.stamGain) + " Stam";
        outMsg += "!";
        saveGame();
        return true;
    }

    bool isSubStageCleared(int subIdx) const {
        if (subIdx < 0 || subIdx >= 20) return false;
        return (subStageClearedMask & (1u << subIdx)) != 0;
    }

    void markSubStageCleared(int subIdx) {
        if (subIdx >= 0 && subIdx < 20) {
            subStageClearedMask |= (1u << subIdx);
        }
    }

    int getSubStageClearCount() const {
        int c = 0;
        for (int i = 0; i < 20; i++) if (isSubStageCleared(i)) c++;
        return c;
    }

    int getGachaPityCount(int chestTier) const {
        if (chestTier < 0 || chestTier >= CHEST_TIER_COUNT) return 0;
        return gachaPityCounter[chestTier];
    }

    // Beta 0.0.21+: Random 5-Unit Shop Sale Rotation (5%..30% off original price)
    int64_t shopSaleHourBucket = 0;
    uint32_t shopSaleRerollCount = 0;
    int shopSaleUnitIdx[5] = { -1, -1, -1, -1, -1 };
    uint8_t shopSaleDiscountPct[5] = { 0, 0, 0, 0, 0 };

    // Beta 0.0.22: Persistent Settings, Main Menu Mailbox & 7-Day Daily Check-In (1,000,000 Coins / Day)
    float cfgMasterVol = 0.85f;
    float cfgBgmVol = 0.78f;
    float cfgSfxVol = 0.85f;
    bool cfgMuted = false;
    int cfgDisplayModeIdx = 0; // 0=Fullscreen, 1=1920x1080, 2=1600x900, 3=1280x720, 4=1024x600
    int cfgFpsCapMode = 0;     // 0=24 FPS (Default Smooth), 1=30 FPS, 2=60 FPS, 3=UNLOCKED

    uint32_t mailClaimedMask = 0;
    uint8_t checkInClaimedMask = 0;
    int checkInUnlockedDays = 1; // Starts at Day 1 claimable immediately; auto-advances daily or via test button
    int64_t lastCheckInEpochDay = -1;

    struct RoyalMailItem {
        const char* title;
        const char* sender;
        const char* body;
        int coinReward;
    };

    static const std::vector<RoyalMailItem>& getMailboxEntries() {
        static const std::vector<RoyalMailItem> kMails = {
            {
                "Royal Treasury Welcome Grant",
                "High Steward of Citadel",
                "Welcome Commander! Claim this 1,000,000 Coin starter grant to test Gear Chests, 200 Skins & Elite Shop Troops.",
                1000000
            },
            {
                "3-Skill Mastery Workstation Gift",
                "Archmage Training Council",
                "Every Soldier now features 3 independent Combat Skills! Use these Coins to test Rank 0 -> Lv.10 Crown breakthroughs.",
                1000000
            },
            {
                "21 Shop Economy Contracts Subsidy",
                "Merchant Guild Directorate",
                "21 new Ore Haulers & Mint Stewards are stocked in Citadel Exchange with 5 random daily deals (5%-30% OFF).",
                500000
            },
            {
                "Chest Drop-Rate & Stat Audit Supply",
                "Royal Blacksmith Guild",
                "Use these funds to open Normal (500C), Knight (2,500C), and Imperial (10,000C) Gear Chests for weighted stat testing.",
                500000
            },
            {
                "Beta 0.0.22 Live-Ops Celebration",
                "HvU Operations Team",
                "Thank you for testing Human vs Undead! All Settings, Audio Sliders, and 7-Day Check-Ins now persist automatically.",
                1000000
            }
        };
        return kMails;
    }

    bool isMailClaimed(int idx) const {
        if (idx < 0 || idx >= (int)getMailboxEntries().size() || idx >= 31) return true;
        return (mailClaimedMask & (1u << idx)) != 0;
    }

    int countUnclaimedMails() const {
        int cnt = 0;
        const auto& mails = getMailboxEntries();
        for (int i = 0; i < (int)mails.size(); i++) {
            if (!isMailClaimed(i)) cnt++;
        }
        return cnt;
    }

    bool claimMail(int idx) {
        const auto& mails = getMailboxEntries();
        if (idx < 0 || idx >= (int)mails.size() || isMailClaimed(idx)) return false;
        mailClaimedMask |= (1u << idx);
        treasury += mails[idx].coinReward;
        saveGame();
        return true;
    }

    int claimAllMails() {
        int totalGranted = 0;
        const auto& mails = getMailboxEntries();
        for (int i = 0; i < (int)mails.size(); i++) {
            if (!isMailClaimed(i)) {
                mailClaimedMask |= (1u << i);
                totalGranted += mails[i].coinReward;
            }
        }
        if (totalGranted > 0) {
            treasury += totalGranted;
            saveGame();
        }
        return totalGranted;
    }

    void refreshDailyBazaarImpl(int64_t curDay) {
        dailyBazaarEpochDay = curDay;
        static const int kMatPriceLow[6]  = { 350,  1100, 2600,  6500, 16000, 36000 };
        static const int kMatPriceHigh[6] = { 900,  2200, 5500, 14000, 32000, 65000 };
        static const int kGearPrice[GEAR_RARITY_COUNT] = {
            420, 720, 1100, 1750, 2700, 4100, 6200, 9200, 13800, 20500, 30000, 42000, 56000, 75000, 98000
        };

        // Deterministic daily seed blended with rand() for rich gacha variety
        uint32_t rng = static_cast<uint32_t>(curDay * 2654435761LL) ^ static_cast<uint32_t>(rand() * 1103515245u + 12345u);
        auto nextRng = [&]() -> uint32_t {
            rng ^= (rng << 13);
            rng ^= (rng >> 17);
            rng ^= (rng << 5);
            return rng;
        };

        // Eligible progression mats from the 108 pool (skip pure Coin Treasury exchange items so prices never loop coins)
        std::vector<int> matPool;
        matPool.reserve(CRAFT_MAT_COUNT);
        for (int m = 0; m < CRAFT_MAT_COUNT; m++) {
            const CraftMatMeta& meta = GetCraftMatMeta(m);
            int r = std::clamp((int)meta.rarity, 0, 5);
            if (meta.coinsGain >= kMatPriceLow[r]) continue;
            matPool.push_back(m);
        }
        for (int i = (int)matPool.size() - 1; i > 0; i--) {
            int j = (int)(nextRng() % (uint32_t)(i + 1));
            std::swap(matPool[i], matPool[j]);
        }

        for (int i = 0; i < DAILY_BAZAAR_COUNT; i++) {
            dailyBazaar[i] = DailyBazaarOffer{};
        }

        // Slot 0: Guaranteed +50 Farm Stamina Battery Pack (Rare tier, fair price <= Rare tier)
        {
            DailyBazaarOffer& o = dailyBazaar[0];
            o.kind = 1;
            o.itemId = 50;
            o.rarity = 2; // Rare
            o.bundleQty = 1;
            o.baseCoinPrice = 4500;
            o.maxStock = 3;
            o.stock = o.maxStock;
        }

        // Slots 1..7: 7 Direct Gacha Gear Pieces across unlocked chest tiers (distinct Set Kits, fair rarity price)
        int maxChestPool = std::max(1, getUnlockedChestTierCount());
        for (int i = 1; i <= 7; i++) {
            DailyBazaarOffer& o = dailyBazaar[i];
            int cTier = (int)(nextRng() % (uint32_t)maxChestPool);
            GearItem g = RollSingleGachaGear(cTier, 9000000u + (uint32_t)(curDay * 64 + i));
            int gr = std::clamp((int)g.rarity, 0, GEAR_RARITY_COUNT - 1);
            o.kind = 2;
            o.itemId = (uint16_t)cTier;
            o.rarity = (uint8_t)gr;
            o.bundleQty = 1;
            o.baseCoinPrice = kGearPrice[gr];
            o.maxStock = 1;
            o.stock = 1;
            o.gearPreview = g;
        }

        // Slots 8..23: 16 Diverse Gacha Materials / Skill Books / Breakthrough Relics / EXP / Alchemy / Boss Trophies
        for (int i = 8; i <= 23; i++) {
            DailyBazaarOffer& o = dailyBazaar[i];
            int mId = matPool[(size_t)(i - 8) % matPool.size()];
            const CraftMatMeta& meta = GetCraftMatMeta(mId);
            int mr = std::clamp((int)meta.rarity, 0, 5);
            int span = std::max(100, kMatPriceHigh[mr] - kMatPriceLow[mr]);
            int unitPrice = kMatPriceLow[mr] + (int)(nextRng() % (uint32_t)(span + 1));
            unitPrice = (unitPrice / 50) * 50;
            uint8_t qty = (mr == 0) ? 3 : ((mr == 1) ? 2 : 1);
            int packPrice = std::min(kMatPriceHigh[mr], unitPrice + (qty - 1) * (unitPrice / 3));
            o.kind = 0;
            o.itemId = (uint16_t)mId;
            o.rarity = (uint8_t)mr;
            o.bundleQty = qty;
            o.baseCoinPrice = std::max(300, packPrice);
            o.maxStock = (mr <= 1) ? 5 : ((mr <= 3) ? 3 : 2);
            o.stock = o.maxStock;
        }

        // Slots 24..26: 3 Forge Dust, Hero EXP & Enhancement Stone Gacha Supply Crates
        static const int kPackRar[3]   = { 1, 2, 3 };
        static const int kPackPrice[3] = { 1500, 4200, 11500 };
        for (int i = 0; i < 3; i++) {
            DailyBazaarOffer& o = dailyBazaar[24 + i];
            o.kind = 4;
            o.itemId = (uint16_t)i;
            o.rarity = (uint8_t)kPackRar[i];
            o.bundleQty = 1;
            o.baseCoinPrice = kPackPrice[i];
            o.maxStock = 3;
            o.stock = 3;
        }

        // Slots 27..29: 3 Discounted Gacha Chest Vouchers / Sovereign Mystery Pulls
        static const int kChestVouchers[3] = { 1, 2, 3 }; // Lv.2, Lv.3, Lv.4 chest direct rolls
        static const int kChestFairPrice[3] = { 1800, 6800, 21000 };
        static const uint8_t kChestFairRar[3] = { 1, 3, 4 };
        for (int i = 0; i < 3; i++) {
            DailyBazaarOffer& o = dailyBazaar[27 + i];
            o.kind = 3;
            o.itemId = (uint16_t)kChestVouchers[i];
            o.rarity = kChestFairRar[i];
            o.bundleQty = 1;
            o.baseCoinPrice = kChestFairPrice[i];
            o.maxStock = 2;
            o.stock = 2;
        }

        // Pick EXACTLY 10 distinct random offers to receive 20%..60% discounts!
        int indices[DAILY_BAZAAR_COUNT];
        for (int i = 0; i < DAILY_BAZAAR_COUNT; i++) indices[i] = i;
        for (int i = DAILY_BAZAAR_COUNT - 1; i > 0; i--) {
            int j = (int)(nextRng() % (uint32_t)(i + 1));
            std::swap(indices[i], indices[j]);
        }
        static const uint8_t kDiscounts[7] = { 20, 25, 30, 35, 40, 50, 60 };
        for (int k = 0; k < 10; k++) {
            dailyBazaar[indices[k]].discountPct = kDiscounts[nextRng() % 7u];
        }
    }

    int getDailyBazaarFinalPrice(int slotIdx) const {
        if (slotIdx < 0 || slotIdx >= DAILY_BAZAAR_COUNT) return 0;
        const DailyBazaarOffer& o = dailyBazaar[slotIdx];
        int disc = std::clamp((int)o.discountPct, 0, 75);
        int finalP = (o.baseCoinPrice * (100 - disc)) / 100;
        return std::max(100, finalP);
    }

    int getSecondsToBazaarRestock() const {
        int64_t now = static_cast<int64_t>(std::time(nullptr));
        int rem = 86400 - (int)(now % 86400LL);
        return (rem <= 0) ? 86400 : rem;
    }

    void syncDailyBazaarRollover(bool force = false) {
        int64_t curDay = static_cast<int64_t>(std::time(nullptr)) / 86400LL;
        bool needInit = force || (dailyBazaarEpochDay < 0) || (curDay != dailyBazaarEpochDay) || (dailyBazaar[0].maxStock == 0);
        if (!needInit) return;
        refreshDailyBazaarImpl(curDay);
        saveGame();
    }

    bool buyDailyBazaarOffer(int slotIdx, std::string& outMsg) {
        syncDailyBazaarRollover(false);
        if (slotIdx < 0 || slotIdx >= DAILY_BAZAAR_COUNT) return false;
        DailyBazaarOffer& o = dailyBazaar[slotIdx];
        if (o.stock == 0) {
            outMsg = "SOLD OUT TODAY! RESTOCKS AT DAILY RESET!";
            return false;
        }
        int price = getDailyBazaarFinalPrice(slotIdx);
        if (treasury < price) {
            outMsg = "NEED " + formatCurrency(price - treasury) + " MORE COINS!";
            return false;
        }
        if ((o.kind == 2 || o.kind == 3) && !isGearGachaUnlocked()) {
            outMsg = "REACH STAGE 5-1 TO UNLOCK GACHA GEAR & CHESTS!";
            return false;
        }

        treasury -= price;
        o.stock--;

        if (o.kind == 0) {
            int mId = std::clamp((int)o.itemId, 0, CRAFT_MAT_COUNT - 1);
            materialBag[mId] += (uint64_t)std::max<uint8_t>(1, o.bundleQty);
            outMsg = "BOUGHT " + std::to_string((int)o.bundleQty) + "x " + std::string(GetCraftMatName(mId)) + " (-" + formatCurrency(price) + "C)!";
        } else if (o.kind == 1) {
            int stamAdd = std::max(50, (int)o.itemId);
            grantFarmStaminaWithOverflow(stamAdd);
            outMsg = "RECHARGED +" + std::to_string(stamAdd) + " FARM STAMINA (-" + formatCurrency(price) + "C)!";
        } else if (o.kind == 2) {
            GearItem g = o.gearPreview;
            g.uid = gearNextUid++;
            if (gearNextUid == 0) gearNextUid = 1;
            gearInventory.push_back(g);
            outMsg = "BOUGHT " + GetGearItemDisplayName(g) + " (-" + formatCurrency(price) + "C)!";
        } else if (o.kind == 3) {
            int maxCTier = std::max(0, getUnlockedChestTierCount() - 1);
            int cTier = std::clamp((int)o.itemId, 0, maxCTier);
            bool pity = false;
            GearItem g = RollSingleGachaGear(cTier, gearNextUid++, &gachaPityCounter[cTier], &pity);
            if (gearNextUid == 0) gearNextUid = 1;
            gearInventory.push_back(g);
            outMsg = "CHEST PULL -> " + GetGearItemDisplayName(g) + "!";
        } else {
            int pTier = std::clamp((int)o.itemId, 0, 2);
            static const uint64_t kDust[3]   = { 180, 520, 1400 };
            static const uint64_t kStones[3] = { 6,   18,  45 };
            static const uint64_t kExp[3]    = { 6000, 22000, 65000 };
            forgeDust += kDust[pTier];
            heroEnhCrystals += kStones[pTier];
            awardExpAsBooks(kExp[pTier]);
            outMsg = "CRATE: +" + std::to_string(kDust[pTier]) + " DUST, +" + std::to_string(kStones[pTier]) + " STONES + EXP BOOKS!";
        }
        saveGame();
        return true;
    }

    void syncDailyCheckInRollover() {
        int64_t curDay = static_cast<int64_t>(std::time(nullptr)) / 86400LL;
        if (lastCheckInEpochDay < 0) {
            lastCheckInEpochDay = curDay;
            checkInUnlockedDays = std::max(1, checkInUnlockedDays);
            return;
        }
        if (curDay > lastCheckInEpochDay) {
            int64_t diff = curDay - lastCheckInEpochDay;
            checkInUnlockedDays = std::clamp(checkInUnlockedDays + (int)diff, 1, 7);
            lastCheckInEpochDay = curDay;
        }
    }

    static int getCheckInRewardCoins(int dayIdx) {
        (void)dayIdx;
        return 1000000; // 1,000,000 Gold per day across all 7 days for testing!
    }

    bool isCheckInClaimed(int dayIdx) const {
        if (dayIdx < 0 || dayIdx >= 7) return false;
        return (checkInClaimedMask & (uint8_t)(1u << dayIdx)) != 0;
    }

    bool canClaimCheckInDay(int dayIdx) const {
        if (dayIdx < 0 || dayIdx >= 7) return false;
        if (isCheckInClaimed(dayIdx)) return false;
        return dayIdx < std::clamp(checkInUnlockedDays, 1, 7);
    }

    int countClaimableCheckInDays() const {
        int cnt = 0;
        for (int d = 0; d < 7; d++) {
            if (canClaimCheckInDay(d)) cnt++;
        }
        return cnt;
    }

    bool claimCheckInDay(int dayIdx) {
        syncDailyCheckInRollover();
        if (!canClaimCheckInDay(dayIdx)) return false;
        checkInClaimedMask |= (uint8_t)(1u << dayIdx);
        treasury += getCheckInRewardCoins(dayIdx);
        saveGame();
        return true;
    }

    void devUnlockNextCheckInDay() {
        checkInUnlockedDays = std::min(7, std::max(1, checkInUnlockedDays) + 1);
        saveGame();
    }

    // =========================================================================
    // DAILY QUESTS (6) & ACHIEVEMENTS (12) -> EARN ASTRAL STONES FOR RECRUIT
    // =========================================================================
    struct AstralQuestDef {
        const char* title;
        const char* desc;
        uint32_t target;
        uint64_t stoneReward;
    };

    struct TieredAchievementDef {
        const char* title;
        const char* desc;
        uint32_t targets[ACHIEVEMENT_TIER_COUNT];
    };

    static const char* getAchievementTierName(int tier) {
        static const char* kNames[ACHIEVEMENT_TIER_COUNT] = { "BRONZE", "SILVER", "GOLD", "DIAMOND" };
        return kNames[std::clamp(tier, 0, ACHIEVEMENT_TIER_COUNT - 1)];
    }

    static uint64_t getAchievementTierReward(int tier) {
        return ACHIEVEMENT_TIER_REWARDS[std::clamp(tier, 0, ACHIEVEMENT_TIER_COUNT - 1)];
    }

    struct MainQuestDef {
        const char* title;
        const char* desc;
        uint32_t target;
        uint64_t citadelExpReward;
        uint64_t stoneReward;
        int64_t  coinReward;
    };

    struct CitadelLevelReward {
        uint64_t astralStones;
        int64_t  coins;
        uint64_t enhStones;
        uint32_t passes;
        uint32_t tickets;
    };

    static const std::array<AstralQuestDef, DAILY_QUEST_COUNT>& getDailyQuestDefs() {
        static const std::array<AstralQuestDef, DAILY_QUEST_COUNT> kDefs = {{
            { "CITADEL ROLL CALL",    "Report for duty at the Royal Citadel today",       1, 15ULL },
            { "FRONTLINE VICTORY I",  "Clear 1 Campaign, Sub-Stage or Farm battle today", 1, 20ULL },
            { "FRONTLINE VICTORY II", "Clear 3 Campaign, Sub-Stage or Farm battles today",3, 30ULL },
            { "ROYAL ARMORY DUTY",    "Upgrade a Hero Level, Skill, Gear, or Train",      1, 20ULL },
            { "STARLIGHT SUMMON",     "Perform 1 Recruit pull on Character/Weapon Banner",1, 25ULL },
            { "VETERAN CAMPAIGN",     "Clear 5 Campaign, Sub-Stage or Farm battles today",5, 40ULL }
        }};
        return kDefs;
    }

    static const std::array<TieredAchievementDef, ACHIEVEMENT_COUNT>& getAchievementDefs() {
        static const std::array<TieredAchievementDef, ACHIEVEMENT_COUNT> kDefs = {{
            { "CAMPAIGN CONQUEROR",   "Advance Campaign frontier stages",                  { 10u, 60u, 140u, 240u } },
            { "BATTLEFIELD VETERAN",  "Clear total Campaign, Sub-Stage & Farm battles",    {  5u, 25u, 100u, 300u } },
            { "DREADLORD SLAYER",     "Defeat Act, Milestone & Raid Bosses",               {  1u, 10u,  35u, 100u } },
            { "RAID BOSS HUNTER",     "Defeat unique Raid Bosses (12 total)",              {  1u,  4u,   8u,  12u } },
            { "HARVEST STEWARD",      "Complete Resource Farm runs (Act 2+)",              {  1u, 15u,  50u, 150u } },
            { "CITADEL ARCHITECT",    "Raise your Citadel Level",                          { 10u, 50u, 250u,1000u } },
            { "ROYAL WAR COUNCIL",    "Unlock Playable Generals",                          {  2u,  5u,  10u,  18u } },
            { "ASTRAL CONSTELLATION", "Activate General Talent Tiers (T1-T6)",             {  1u,  2u,   4u,   6u } },
            { "HERO ASCENSION",       "Raise any General's Level",                         { 15u, 40u,  70u, 100u } },
            { "FATED SUMMONER",       "Perform total Banner Summons",                      { 10u, 50u, 150u, 400u } },
            { "ARMORY COLLECTOR",     "Collect Weapons & Gear pieces",                     { 10u, 30u,  75u, 150u } },
            { "WU VILLAGE GUARDIAN",  "Clear Wu Village Sub-Stages (6-S..7-S)",            {  3u,  8u,  14u,  20u } },
            { "CHRONICLE KEEPER",     "Claim Main Story Quests",                           {  4u, 10u,  16u,  24u } },
            { "FORTIFICATION MASTER", "Upgrade Fortified Castle Wall Level",               {  3u,  6u,  10u,  15u } },
            { "LEGION RECRUITER",     "Unlock & recruit Troop units",                      {  5u, 20u,  50u, 100u } },
            { "NEW WORLD VANGUARD",   "Clear Part 1 Frontier Stages",                      {  1u,  3u,   6u,  10u } }
        }};
        return kDefs;
    }

    static const std::array<MainQuestDef, MAIN_QUEST_COUNT>& getMainQuestDefs() {
        static const std::array<MainQuestDef, MAIN_QUEST_COUNT> kMain = {{
            { "CH.1: HOLD THE GATE",      "Clear Stage 1-1 to defend the Eastern Wall",        1,   60ULL, 160ULL,   5000LL },
            { "CH.2: SUNSTONE ROAD",      "Advance Campaign to Stage 1-5",                     5,  100ULL, 160ULL,  10000LL },
            { "CH.3: ACT I BOSS",         "Clear Stage 1-10 & defeat Overlord Vanguard",      10,  160ULL, 320ULL,  20000LL },
            { "CH.4: UNLOCK THE FARM",    "Clear Act I (1-20) to unlock Farm Domains!",       20,  220ULL, 320ULL,  30000LL },
            { "CH.5: FIRST HARVEST",      "Complete 1 Farm run (Gold/EXP/Forge/Boss)",         1,  180ULL, 320ULL,  25000LL },
            { "CH.6: CITADEL LV.3",       "Grow Citadel Level to Lv.3",                        3,  200ULL, 320ULL,  35000LL },
            { "CH.7: TWIN GATES",         "Clear Act II through Stage 2-20",                  40,  280ULL, 480ULL,  50000LL },
            { "CH.8: TWO COMMANDERS",     "Unlock at least 2 Playable Generals",               2,  240ULL, 320ULL,  40000LL },
            { "CH.9: ASTRAL SUMMONS",     "Perform 10 total Summons on Recruit Banners",      10,  260ULL, 480ULL,  45000LL },
            { "CH.10: NETHERMARCH",       "Clear Act III through Stage 3-20",                 60,  360ULL, 480ULL,  70000LL },
            { "CH.11: CITADEL LV.10",     "Grow Citadel Level to Lv.10",                      10,  400ULL, 480ULL,  80000LL },
            { "CH.12: JADE SANCTUARY",    "Clear Act IV through Stage 4-20",                  80,  480ULL, 640ULL, 100000LL },
            { "CH.13: GIANT SLAYER",      "Defeat 5 Act / Raid Bosses",                        5,  450ULL, 480ULL,  90000LL },
            { "CH.14: BLOOD ECLIPSE",     "Clear Act V through Stage 5-20",                  100,  600ULL, 640ULL, 120000LL },
            { "CH.15: ENTER WU VILLAGE",  "Clear Wu Village Act VI (Stage 6-20)",            120,  700ULL, 800ULL, 150000LL },
            { "CH.16: VILLAGE ALLIES",    "Clear 5 Wu Village Sub-Stages (6-1S..7-19S)",       5,  650ULL, 640ULL, 140000LL },
            { "CH.17: ANCESTRAL HALL",    "Clear Wu Village Act VII (Stage 7-20)",           140,  850ULL, 800ULL, 180000LL },
            { "CH.18: TALENT SEALING",    "Activate Talent T1+ on any General",                1,  500ULL, 480ULL, 110000LL },
            { "CH.19: CITADEL LV.25",     "Grow Citadel Level to Lv.25",                      25,  900ULL, 800ULL, 220000LL },
            { "CH.20: CRIMSON FRONTIER",  "Clear Act VIII through Stage 8-20",               160, 1050ULL, 960ULL, 250000LL },
            { "CH.21: ABYSSAL KEEPS",     "Clear Act X through Stage 10-20",                 200, 1250ULL,1120ULL, 300000LL },
            { "CH.22: BOSS CONQUEROR",    "Defeat 25 Boss encounters",                        25, 1100ULL, 960ULL, 280000LL },
            { "CH.23: CITADEL LV.50",     "Grow Citadel Level to Lv.50",                      50, 1500ULL,1280ULL, 400000LL },
            { "CH.24: ETERNAL DAWN",      "Clear Final Act XII (Stage 12-20)",               240, 2000ULL,1600ULL, 600000LL }
        }};
        return kMain;
    }

    static uint64_t getCitadelExpForNextLevel(int lv) {
        uint64_t d = (uint64_t)std::max(0, lv - 1);
        return 750ULL + d * 150ULL + d * d * 25ULL;
    }

    int addCitadelExp(uint64_t expAmt) {
        if (expAmt == 0ULL || citadelLevel >= MAX_CITADEL_LEVEL) {
            if (citadelLevel >= MAX_CITADEL_LEVEL) citadelExp = 0;
            return 0;
        }
        int gained = 0;
        citadelExp += expAmt;
        while (citadelLevel < MAX_CITADEL_LEVEL) {
            uint64_t need = getCitadelExpForNextLevel(citadelLevel);
            if (citadelExp < need) break;
            citadelExp -= need;
            int prevBonus = getCitadelStaminaBonus();
            citadelLevel++;
            gained++;
            int newBonus = getCitadelStaminaBonus();
            if (newBonus > prevBonus) {
                grantFarmStaminaWithOverflow(newBonus - prevBonus);
            }
        }
        if (citadelLevel >= MAX_CITADEL_LEVEL) {
            citadelLevel = MAX_CITADEL_LEVEL;
            citadelExp = 0;
        }
        return gained;
    }

    static CitadelLevelReward getCitadelLevelReward(int lv) {
        CitadelLevelReward r{};
        if (lv <= 1) return r;
        r.astralStones = 80ULL;
        r.coins = 5000LL;
        if ((lv % 5) == 0)   { r.astralStones = 160ULL;  r.coins = 15000LL; }
        if ((lv % 10) == 0)  { r.astralStones = 320ULL;  r.coins = 40000LL;  r.enhStones = 10ULL; }
        if ((lv % 50) == 0)  { r.astralStones = 800ULL;  r.coins = 100000LL; r.enhStones = 25ULL; r.passes = 1u; }
        if (lv == MAX_CITADEL_LEVEL) {
            r.astralStones = 3200ULL; r.coins = 500000LL; r.enhStones = 200ULL; r.passes = 5u; r.tickets = 5u;
        }
        return r;
    }

    int countClaimableCitadelRewards() const {
        return std::max(0, citadelLevel - citadelRewardClaimedUpTo);
    }

    bool claimNextCitadelLevelReward(CitadelLevelReward& outRew) {
        if (citadelRewardClaimedUpTo >= citadelLevel) return false;
        int nextLv = citadelRewardClaimedUpTo + 1;
        citadelRewardClaimedUpTo = nextLv;
        outRew = getCitadelLevelReward(nextLv);
        astralStones += outRew.astralStones;
        addCoins(outRew.coins);
        heroEnhCrystals += outRew.enhStones;
        recruitPasses += outRew.passes;
        generalRecruitTickets += outRew.tickets;
        saveGame();
        return true;
    }

    int claimAllCitadelLevelRewards(uint64_t& outStones, int64_t& outCoins, uint32_t& outPasses, uint32_t& outTickets) {
        outStones = 0; outCoins = 0; outPasses = 0; outTickets = 0;
        int cnt = 0;
        while (citadelRewardClaimedUpTo < citadelLevel) {
            int nextLv = ++citadelRewardClaimedUpTo;
            CitadelLevelReward r = getCitadelLevelReward(nextLv);
            astralStones += r.astralStones; outStones += r.astralStones;
            addCoins(r.coins); outCoins += r.coins;
            heroEnhCrystals += r.enhStones;
            recruitPasses += r.passes; outPasses += r.passes;
            generalRecruitTickets += r.tickets; outTickets += r.tickets;
            cnt++;
        }
        if (cnt > 0) saveGame();
        return cnt;
    }

    void syncDailyQuestRollover() {
        int64_t curDay = static_cast<int64_t>(std::time(nullptr)) / 86400LL;
        if (dailyQuestEpochDay != curDay) {
            dailyQuestEpochDay = curDay;
            dailyQuestClaimedMask = 0;
            dailyStagesCleared = 0;
            dailyRecruitRolls = 0;
            dailyUpgradesDone = 0;
        }
    }

    void recordDailyStageClear() {
        syncDailyQuestRollover();
        dailyStagesCleared++;
        totalStagesCleared++;
    }

    void recordCampaignClear(bool isBossStage, int mult = 1) {
        int m = std::max(1, mult);
        recordDailyStageClear();
        if (isBossStage) {
            totalBossesCleared++;
            addCitadelExp(CITADEL_EXP_BOSS * (uint64_t)m);
        } else {
            addCitadelExp(CITADEL_EXP_CAMPAIGN * (uint64_t)m);
        }
    }

    void recordFarmClear(int mult = 1) {
        int m = std::max(1, mult);
        recordDailyStageClear();
        totalFarmsCleared += (uint32_t)m;
        addCitadelExp(CITADEL_EXP_FARM * (uint64_t)m);
    }

    void recordRaidBossClear(int bossIdx, int mult = 1) {
        int m = std::max(1, mult);
        recordDailyStageClear();
        totalBossesCleared += (uint32_t)m;
        totalFarmsCleared += (uint32_t)m;
        if (bossIdx >= 0 && bossIdx < RAID_BOSS_COUNT) {
            raidBossClearedMask |= (1u << bossIdx);
        }
        addCitadelExp(CITADEL_EXP_BOSS * (uint64_t)m);
    }

    void recordDailyUpgrade() {
        syncDailyQuestRollover();
        dailyUpgradesDone++;
    }

    uint32_t getDailyQuestProgress(int idx) const {
        switch (idx) {
            case 0: return 1u;
            case 1:
            case 2:
            case 5: return dailyStagesCleared;
            case 3: return dailyUpgradesDone;
            case 4: return dailyRecruitRolls;
            default: return 0u;
        }
    }

    bool isDailyQuestClaimed(int idx) const {
        if (idx < 0 || idx >= DAILY_QUEST_COUNT) return true;
        return (dailyQuestClaimedMask & (1u << idx)) != 0u;
    }

    bool canClaimDailyQuest(int idx) const {
        if (idx < 0 || idx >= DAILY_QUEST_COUNT || isDailyQuestClaimed(idx)) return false;
        return getDailyQuestProgress(idx) >= getDailyQuestDefs()[idx].target;
    }

    bool claimDailyQuest(int idx) {
        syncDailyQuestRollover();
        if (!canClaimDailyQuest(idx)) return false;
        dailyQuestClaimedMask |= (1u << idx);
        astralStones += getDailyQuestDefs()[idx].stoneReward;
        saveGame();
        return true;
    }

    uint64_t claimAllDailyQuests(int& outClaimedCount) {
        syncDailyQuestRollover();
        outClaimedCount = 0;
        uint64_t totalStones = 0;
        const auto& defs = getDailyQuestDefs();
        for (int i = 0; i < DAILY_QUEST_COUNT; i++) {
            if (canClaimDailyQuest(i)) {
                dailyQuestClaimedMask |= (1u << i);
                astralStones += defs[i].stoneReward;
                totalStones += defs[i].stoneReward;
                outClaimedCount++;
            }
        }
        if (outClaimedCount > 0) saveGame();
        return totalStones;
    }

    int countClaimableDailyQuests() const {
        int c = 0;
        for (int i = 0; i < DAILY_QUEST_COUNT; i++) if (canClaimDailyQuest(i)) c++;
        return c;
    }

    static UnitType GetGeneralTypeBySlot(int slot) {
        static const UnitType kAllGens[HERO_SLOT_COUNT] = {
            UnitType::HeroEmpressXuanYu, UnitType::HeroSirGalahad, UnitType::HeroLadyZephyr,
            UnitType::HeroCaptainLyra, UnitType::HeroGrimIronbeard, UnitType::HeroLordDave,
            UnitType::HeroChronoTraveler, UnitType::HeroYume,
            UnitType::HeroOffFem01, UnitType::HeroOffFem02, UnitType::HeroOffFem03,
            UnitType::HeroOffFem04, UnitType::HeroOffFem05,
            UnitType::HeroOffMale01, UnitType::HeroOffMale02, UnitType::HeroOffMale03,
            UnitType::HeroOffMale04, UnitType::HeroOffMale05, UnitType::HeroOffMale06,
            UnitType::HeroOffMale07, UnitType::HeroOffMale08, UnitType::HeroOffMale09,
            UnitType::HeroOffMale10, UnitType::HeroOffMale11, UnitType::HeroOffMale12
        };
        if (slot < 0 || slot >= HERO_SLOT_COUNT) return UnitType::HeroYume;
        return kAllGens[slot];
    }

    uint32_t countUnlockedGeneralsHelper() const {
        uint32_t c = 0;
        for (int i = 0; i < HERO_SLOT_COUNT; i++) {
            if (isGeneralUnlocked(GetGeneralTypeBySlot(i))) c++;
        }
        return c;
    }

    uint32_t getMaxHeroTalentLvHelper() const {
        uint32_t mx = 0;
        for (int i = 0; i < HERO_SLOT_COUNT; i++) mx = std::max<uint32_t>(mx, heroTalentLevel[i]);
        return mx;
    }

    static uint32_t countBits64Helper(uint64_t v) {
        uint32_t c = 0;
        while (v != 0ULL) {
            c += (uint32_t)(v & 1ULL);
            v >>= 1;
        }
        return c;
    }

    uint32_t getMaxHeroLevelHelper() const {
        uint32_t mx = 1;
        for (int i = 0; i < HERO_SLOT_COUNT; i++) {
            mx = std::max<uint32_t>(mx, (uint32_t)std::clamp<int>(heroLevels[i], 1, MAX_HERO_LEVEL));
        }
        return mx;
    }

    uint32_t countRaidBossesClearedHelper() const {
        uint32_t c = 0;
        for (int i = 0; i < RAID_BOSS_COUNT; i++) {
            if ((raidBossClearedMask & (1u << i)) != 0u) c++;
        }
        return c;
    }

    uint32_t countClaimedMainQuestsHelper() const {
        uint32_t c = 0;
        for (int i = 0; i < MAIN_QUEST_COUNT; i++) {
            if ((mainQuestClaimedMask & (1u << i)) != 0u) c++;
        }
        return c;
    }

    uint32_t countPurchasedTroopsHelper() const {
        uint32_t c = 0;
        for (int i = 0; i < UNIT_SLOT_CAP / 64; i++) {
            c += countBits64Helper(purchasedTroopsMask[i]);
        }
        return c;
    }

    uint32_t countPart1ClearedHelper() const {
        uint32_t c = 0;
        for (int i = 0; i < PART1_STAGE_COUNT; i++) {
            if ((part1ClearedMask & (1u << i)) != 0u) c++;
        }
        return c;
    }

    uint32_t getAchievementProgress(int idx) const {
        switch (idx) {
            case 0:  return (uint32_t)std::max(0, maxUnlockedStage);
            case 1:  return std::max<uint32_t>((uint32_t)std::max(0, maxUnlockedStage), totalStagesCleared);
            case 2:  return totalBossesCleared;
            case 3:  return countRaidBossesClearedHelper();
            case 4:  return totalFarmsCleared;
            case 5:  return (uint32_t)std::max(1, citadelLevel);
            case 6:  return countUnlockedGeneralsHelper();
            case 7:  return getMaxHeroTalentLvHelper();
            case 8:  return getMaxHeroLevelHelper();
            case 9:  return recruitTotalRolls;
            case 10: return std::max<uint32_t>((uint32_t)gearInventory.size(), totalWeaponsPulled);
            case 11: return (uint32_t)getSubStageClearCount();
            case 12: return countClaimedMainQuestsHelper();
            case 13: return (uint32_t)std::max(0, castleWallLevel);
            case 14: return countPurchasedTroopsHelper();
            case 15: return countPart1ClearedHelper();
            default: return 0u;
        }
    }

    int getAchievementClaimedTier(int idx) const {
        if (idx < 0 || idx >= ACHIEVEMENT_COUNT) return ACHIEVEMENT_TIER_COUNT;
        return std::clamp<int>(achievementClaimedTier[idx], 0, ACHIEVEMENT_TIER_COUNT);
    }

    int getAchievementUnlockedTier(int idx) const {
        if (idx < 0 || idx >= ACHIEVEMENT_COUNT) return 0;
        uint32_t prog = getAchievementProgress(idx);
        const auto& targets = getAchievementDefs()[idx].targets;
        int unlocked = 0;
        for (int t = 0; t < ACHIEVEMENT_TIER_COUNT; t++) {
            if (prog >= targets[t]) unlocked++;
            else break;
        }
        return unlocked;
    }

    bool isAchievementClaimed(int idx) const {
        return getAchievementClaimedTier(idx) >= ACHIEVEMENT_TIER_COUNT;
    }

    bool canClaimAchievement(int idx) const {
        int ct = getAchievementClaimedTier(idx);
        if (ct >= ACHIEVEMENT_TIER_COUNT) return false;
        return getAchievementProgress(idx) >= getAchievementDefs()[idx].targets[ct];
    }

    uint64_t claimAchievement(int idx, int* outClaimedTier = nullptr) {
        if (!canClaimAchievement(idx)) return 0ULL;
        int ct = getAchievementClaimedTier(idx);
        achievementClaimedTier[idx] = static_cast<uint8_t>(ct + 1);
        uint64_t rew = ACHIEVEMENT_TIER_REWARDS[ct];
        astralStones += rew;
        if (outClaimedTier) *outClaimedTier = ct;
        saveGame();
        return rew;
    }

    uint64_t claimAllAchievements(int& outClaimedCount) {
        outClaimedCount = 0;
        uint64_t totalStones = 0ULL;
        for (int i = 0; i < ACHIEVEMENT_COUNT; i++) {
            while (canClaimAchievement(i)) {
                int ct = getAchievementClaimedTier(i);
                achievementClaimedTier[i] = static_cast<uint8_t>(ct + 1);
                uint64_t rew = ACHIEVEMENT_TIER_REWARDS[ct];
                astralStones += rew;
                totalStones += rew;
                outClaimedCount++;
            }
        }
        if (outClaimedCount > 0) saveGame();
        return totalStones;
    }

    int countClaimableAchievements() const {
        int c = 0;
        for (int i = 0; i < ACHIEVEMENT_COUNT; i++) {
            c += std::max(0, getAchievementUnlockedTier(i) - getAchievementClaimedTier(i));
        }
        return c;
    }

    int countClaimedAchievementTrophies() const {
        int c = 0;
        for (int i = 0; i < ACHIEVEMENT_COUNT; i++) {
            c += getAchievementClaimedTier(i);
        }
        return c;
    }

    uint32_t getMainQuestProgress(int idx) const {
        switch (idx) {
            case 0: return std::max<uint32_t>((uint32_t)std::max(0, maxUnlockedStage), totalStagesCleared);
            case 1: case 2: case 3: case 6: case 9: case 11: case 13:
            case 14: case 16: case 19: case 20: case 23:
                return (uint32_t)std::max(0, maxUnlockedStage);
            case 4:  return totalFarmsCleared;
            case 5: case 10: case 18: case 22:
                return (uint32_t)std::max(1, citadelLevel);
            case 7:  return countUnlockedGeneralsHelper();
            case 8:  return recruitTotalRolls;
            case 12: case 21:
                return totalBossesCleared;
            case 15: return (uint32_t)getSubStageClearCount();
            case 17: return getMaxHeroTalentLvHelper();
            default: return 0u;
        }
    }

    bool isMainQuestClaimed(int idx) const {
        if (idx < 0 || idx >= MAIN_QUEST_COUNT) return true;
        return (mainQuestClaimedMask & (1u << idx)) != 0u;
    }

    bool canClaimMainQuest(int idx) const {
        if (idx < 0 || idx >= MAIN_QUEST_COUNT || isMainQuestClaimed(idx)) return false;
        return getMainQuestProgress(idx) >= getMainQuestDefs()[idx].target;
    }

    bool claimMainQuest(int idx, int* outCitadelLvsGained = nullptr) {
        if (!canClaimMainQuest(idx)) return false;
        mainQuestClaimedMask |= (1u << idx);
        const auto& def = getMainQuestDefs()[idx];
        int lvs = addCitadelExp(def.citadelExpReward);
        astralStones += def.stoneReward;
        addCoins(def.coinReward);
        if (outCitadelLvsGained) *outCitadelLvsGained = lvs;
        saveGame();
        return true;
    }

    int claimAllMainQuests(uint64_t& outExp, uint64_t& outStones) {
        int cnt = 0;
        outExp = 0;
        outStones = 0;
        const auto& defs = getMainQuestDefs();
        for (int i = 0; i < MAIN_QUEST_COUNT; i++) {
            if (canClaimMainQuest(i)) {
                mainQuestClaimedMask |= (1u << i);
                addCitadelExp(defs[i].citadelExpReward);
                astralStones += defs[i].stoneReward;
                addCoins(defs[i].coinReward);
                outExp += defs[i].citadelExpReward;
                outStones += defs[i].stoneReward;
                cnt++;
            }
        }
        if (cnt > 0) saveGame();
        return cnt;
    }

    int countClaimableMainQuests() const {
        int c = 0;
        for (int i = 0; i < MAIN_QUEST_COUNT; i++) if (canClaimMainQuest(i)) c++;
        return c;
    }

    bool hasSeenStory(int stageNum1Based, bool postBattle, bool isSubStage, int subIdx) const {
        if (isSubStage) {
            if (subIdx < 0 || subIdx >= 20) return false;
            uint32_t mask = postBattle ? seenSubPostStoryMask : seenSubPreStoryMask;
            return (mask & (1u << subIdx)) != 0u;
        }
        int idx = stageNum1Based - 1;
        if (idx < 0 || idx >= 256) return false;
        const uint64_t* arr = postBattle ? seenPostStoryMask : seenPreStoryMask;
        return (arr[idx / 64] & (1ULL << (idx % 64))) != 0ULL;
    }

    void markStorySeen(int stageNum1Based, bool postBattle, bool isSubStage, int subIdx) {
        if (isSubStage) {
            if (subIdx < 0 || subIdx >= 20) return;
            if (postBattle) seenSubPostStoryMask |= (1u << subIdx);
            else seenSubPreStoryMask |= (1u << subIdx);
            return;
        }
        int idx = stageNum1Based - 1;
        if (idx < 0 || idx >= 256) return;
        uint64_t* arr = postBattle ? seenPostStoryMask : seenPreStoryMask;
        arr[idx / 64] |= (1ULL << (idx % 64));
    }

    int getMaxClearedMainStage() const {
        if (part0Cleared1220) return TOTAL_CAMPAIGN_STAGES;
        int mx = maxUnlockedStage;
        for (int i = 0; i < 5; i++) {
            mx = std::max(mx, maxUnlockedStageByDiff[i]);
        }
        return std::clamp(mx, 0, TOTAL_CAMPAIGN_STAGES - 1);
    }

    bool isMainStageCleared(int stageNum1Based) const {
        return stageNum1Based >= 1 && stageNum1Based <= getMaxClearedMainStage();
    }

    bool isMainStageClearedNormal(int stageNum1Based) const {
        if (stageNum1Based < 1 || stageNum1Based > TOTAL_CAMPAIGN_STAGES) return false;
        if (stageNum1Based == TOTAL_CAMPAIGN_STAGES) return part0Cleared1220;
        return maxUnlockedStageByDiff[0] >= stageNum1Based;
    }

    bool isStoryArchiveUnlocked() const {
        // Archive screen is always accessible from Main Menu; individual chapters,
        // Part 1 chronicles, 3D cutscenes, and spoiler dossiers unlock with campaign progress.
        return true;
    }

    bool shouldPlayStage11OpeningCutscene(int stageNum1Based, GameDifficulty diff) const {
        return stageNum1Based == 1 && diff == GameDifficulty::Normal && !isMainStageClearedNormal(1) && !seenStage11IntroCutscene;
    }

    bool shouldPlayPreBattleStory(int stageNum1Based, bool isSubStage, int subIdx, GameDifficulty diff) const {
        if (diff != GameDifficulty::Normal) return false;
        if (isSubStage) {
            if (isSubStageCleared(subIdx)) return false;
        } else {
            if (isMainStageClearedNormal(stageNum1Based)) return false;
        }
        return !hasSeenStory(stageNum1Based, false, isSubStage, subIdx);
    }

    bool shouldPlayPostBattleStory(int stageNum1Based, bool isSubStage, int subIdx, GameDifficulty diff) const {
        if (diff != GameDifficulty::Normal) return false;
        return !hasSeenStory(stageNum1Based, true, isSubStage, subIdx);
    }

    bool shouldPlayVlad520Cutscene(GameDifficulty diff) const {
        return diff == GameDifficulty::Normal && !seenVladCutscene;
    }

    // Per-account persistent save filename (defaults to medieval_save.dat for legacy compatibility)
    mutable bool saveWriteLocked = false;
    std::string activeSaveFilename = "medieval_save.dat";

    void setAccountSaveFilename(const std::string& fname) {
        activeSaveFilename = fname.empty() ? std::string("medieval_save.dat") : fname;
    }

    std::string getSaveFilePath() const {
        return GetExeFilePath(activeSaveFilename.c_str());
    }

    void resetToFreshProfile() {
        saveWriteLocked = false;
        appliedCoinDeflation1500x = true;
        treasury = 500;
        castleWallLevel = 0;
        wallArcherLevel = 0;
        isCastleBreakthrough = false;
        maxUnlockedStage = 0;
        part0Cleared1220 = false;
        part1MaxUnlocked = 0;
        part1ClearedMask = 0u;
        isPriestPurchased = false;
        isShieldSmithPurchased = false;
        isAegisKnightPurchased = false;
        isChaplainPurchased = false;
        isGoldCaravanPurchased = false;
        isTreasuryMintPurchased = false;
        isArcaneAirshipPurchased = false;
        isAlchemistUnlocked = false;
        isWarDrummerUnlocked = false;
        isSkyRiderUnlocked = false;
        std::memset(purchasedTroopsMask, 0, sizeof(purchasedTroopsMask));
        std::memset(casinoFirstFivePlays, 0, sizeof(casinoFirstFivePlays));
        hasSeenCasinoGuide = false;
        totalPlayTimeSec = 0.0;
        lastSavedUnixTime = 0;
        unlockedGeneralsMask = 0;
        ultimateMilestonesMask = 0;
        selectedDifficulty = GameDifficulty::Normal;
        std::memset(maxUnlockedStageByDiff, 0, sizeof(maxUnlockedStageByDiff));
        std::memset(unitDiffMasteryMask, 0, sizeof(unitDiffMasteryMask));
        gearNextUid = 1;
        gearInventory.clear();
        std::memset(equippedGearIds, 0, sizeof(equippedGearIds));
        std::memset(unitSkillLevel, 0, sizeof(unitSkillLevel));
        std::memset(unitSkillLevels, 0, sizeof(unitSkillLevels));
        trainingCoreNextUid = 1;
        trainingCores.clear();
        std::memset(equippedTrainingCoreId, 0, sizeof(equippedTrainingCoreId));
        trainingSession = TrainingSessionState{};
        std::memset(trainingMentorSlots, 0, sizeof(trainingMentorSlots));
        std::memset(activeTrainingMentors, 0, sizeof(activeTrainingMentors));
        trainingBadStatusTurns = 0;
        lastFreeSkinGachaHour = 0;
        std::memset(gachaPityCounter, 0, sizeof(gachaPityCounter));
        lastGachaPityFlags.clear();
        chestAutoDiscardMask = 0;
        chestAutoDiscardMode = 0;
        lastChestAutoDiscardedCount = 0;
        lastChestAutoDust = 0;
        lastChestAutoCrystals = 0;
        lastChestAutoCoins = 0;
        lastGachaAutoDiscardedFlags.clear();
        subStageClearedMask = 0;
        isNenePossessed = false;
        forgeDust = 0;
        heroEnhCrystals = 0;
        heroExpBank = 0;
        std::memset(heroExpBooks, 0, sizeof(heroExpBooks));
        std::memset(materialBag, 0, sizeof(materialBag));
        farmStamina = CITADEL_LV1_STAMINA;
        farmReserveStamina = 0;
        lastStaminaUnixTime = static_cast<int64_t>(std::time(nullptr));
        for (int i = 0; i < HERO_SLOT_COUNT; i++) {
            heroLevels[i] = 1;
            heroBreakthroughTier[i] = 0;
            heroExp[i] = 0;
            heroTalentLevel[i] = 0;
            heroTalentSeals[i] = 0;
        }
        recruitRollCount = 0;
        recruitTotalRolls = 0;
        generalRecruitTickets = 0;
        recruitPasses = 0;
        recruitFocusGeneralIdx = 7;
        activeDualBannerIdx = 0;
        charBannerGuaranteedUp = false;
        astralStones = 0;
        charBannerPity = 0;
        weaponBannerPity = 0;
        dailyQuestEpochDay = -1;
        dailyQuestClaimedMask = 0;
        dailyStagesCleared = 0;
        dailyRecruitRolls = 0;
        dailyUpgradesDone = 0;
        achievementClaimedMask = 0;
        totalStagesCleared = 0;
        totalWeaponsPulled = 0;
        citadelLevel = 1;
        citadelExp = 0;
        citadelRewardClaimedUpTo = 1;
        mainQuestClaimedMask = 0;
        achievementClaimedMask64 = 0;
        std::memset(achievementClaimedTier, 0, sizeof(achievementClaimedTier));
        totalBossesCleared = 0;
        totalFarmsCleared = 0;
        raidWeekKey = 0;
        raidMonthKey = 0;
        raidWeeklyUsed = 0;
        raidMonthlyUsed = 0;
        raidBossClearedMask = 0u;
        syncRaidQuotaRollover();
        std::memset(seenPreStoryMask, 0, sizeof(seenPreStoryMask));
        std::memset(seenPostStoryMask, 0, sizeof(seenPostStoryMask));
        seenSubPreStoryMask = 0;
        seenSubPostStoryMask = 0;
        seenVladCutscene = false;
        seenStage11IntroCutscene = false;
        battleLoadoutCustom = false;
        std::memset(battleLoadoutMask, 0, sizeof(battleLoadoutMask));
        shopSaleHourBucket = 0;
        shopSaleRerollCount = 0;
        for (int i = 0; i < 5; i++) {
            shopSaleUnitIdx[i] = -1;
            shopSaleDiscountPct[i] = 0;
        }
        mailClaimedMask = 0;
        checkInClaimedMask = 0;
        checkInUnlockedDays = 1;
        lastCheckInEpochDay = -1;
        dailyBazaarEpochDay = -1;
        std::memset(dailyBazaar, 0, sizeof(dailyBazaar));
        init();
        g_skins.init();
    }

    void saveSettingsConfig() const {
        std::string cfgPath = GetExeFilePath("hvu_settings.cfg");
        FILE* f = fopen(cfgPath.c_str(), "wb");
        if (!f) return;
        std::fprintf(f, "masterVol=%.4f\nbgmVol=%.4f\nsfxVol=%.4f\nmuted=%d\ndisplayMode=%d\ndifficulty=%d\nfpsCap=%d\n",
                     std::clamp(cfgMasterVol, 0.0f, 1.0f),
                     std::clamp(cfgBgmVol, 0.0f, 1.0f),
                     std::clamp(cfgSfxVol, 0.0f, 1.0f),
                     cfgMuted ? 1 : 0,
                     std::clamp(cfgDisplayModeIdx, 0, 4),
                     static_cast<int>(selectedDifficulty),
                     std::clamp(cfgFpsCapMode, 0, 3));
        fclose(f);
    }

    void loadSettingsConfig(bool applyDifficulty = true) {
        std::string cfgPath = GetExeFilePath("hvu_settings.cfg");
        FILE* f = fopen(cfgPath.c_str(), "rb");
        if (!f) return;
        char line[128];
        while (fgets(line, sizeof(line), f)) {
            float fv = 0.0f;
            int iv = 0;
            if (std::sscanf(line, "masterVol=%f", &fv) == 1) cfgMasterVol = std::clamp(fv, 0.0f, 1.0f);
            else if (std::sscanf(line, "bgmVol=%f", &fv) == 1) cfgBgmVol = std::clamp(fv, 0.0f, 1.0f);
            else if (std::sscanf(line, "sfxVol=%f", &fv) == 1) cfgSfxVol = std::clamp(fv, 0.0f, 1.0f);
            else if (std::sscanf(line, "muted=%d", &iv) == 1) cfgMuted = (iv != 0);
            else if (std::sscanf(line, "displayMode=%d", &iv) == 1) cfgDisplayModeIdx = std::clamp(iv, 0, 4);
            else if (applyDifficulty && std::sscanf(line, "difficulty=%d", &iv) == 1) selectedDifficulty = static_cast<GameDifficulty>(std::clamp(iv, 0, 4));
            else if (std::sscanf(line, "fpsCap=%d", &iv) == 1) cfgFpsCapMode = std::clamp(iv, 0, 3);
        }
        fclose(f);
    }

    bool isMinigameUnlocked() const {
        if (maxUnlockedStage >= 35) return true; // Stage 2-15 cleared (35 = (2-1)*20 + 15)
        for (int i = 0; i < 5; i++) {
            if (maxUnlockedStageByDiff[i] >= 35) return true;
        }
        return false;
    }

    bool isCodexUnlocked() const {
        return getMaxClearedMainStage() >= 41; // Complete Stage 3-1 (1-based stage 41)
    }

    bool isGeneralsMenuUnlocked() const {
        return getMaxClearedMainStage() >= 80; // Reach Stage 5-1 (clear 4-20, 80 stages)
    }

    bool isTierListUnlocked() const {
        return getMaxClearedMainStage() >= 99; // Reach Stage 5-20 (clear 5-19, 99 stages)
    }

    int getUnitSkillLevel(UnitType t, int slot = 0) const {
        int uIdx = static_cast<int>(t);
        int sIdx = std::clamp(slot, 0, 2);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return 0;
        return std::clamp((int)unitSkillLevels[uIdx][sIdx], 0, 10);
    }

    void getUnitSkillUpgradeReq(UnitType t, int slot, int& outCoins, int& outMatId, int& outMatQty) const {
        int lvl = getUnitSkillLevel(t, slot);
        if (lvl >= 10) {
            outCoins = 999999999;
            outMatId = Mat_DivineGrimoire;
            outMatQty = 0;
            return;
        }
        // Balanced 10-step General Skill upgrade coin curve (Total 900,500 Coins per skill; ~2.7M for all 3 skills)
        static const int kSkillCoinBase[10] = {
            2500, 5000, 10000, 18000, 30000, 50000, 85000, 135000, 215000, 350000
        };
        outCoins = kSkillCoinBase[std::clamp(lvl, 0, 9)];
        GetSkillUpgradeMaterialReq(lvl, outMatId, outMatQty);
        if (IsGeneralUnitType(t) && lvl >= 7) {
            outMatQty += 1;
        }
    }

    int getUnitSkillUpgradeCost(UnitType t, int slot = 0) const {
        int c = 0, mid = 0, mqty = 0;
        getUnitSkillUpgradeReq(t, slot, c, mid, mqty);
        return c;
    }

    bool upgradeUnitSkill(UnitType t, int slot = 0) {
        if (!IsGeneralUnitType(t) || IsWuVillageUnit(t) || !isSupportUnlocked(t)) return false;
        int uIdx = static_cast<int>(t);
        int sIdx = std::clamp(slot, 0, 2);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return false;
        int lvl = getUnitSkillLevel(t, sIdx);
        if (lvl >= 10) return false;
        int cost = 0, matId = 0, matQty = 0;
        getUnitSkillUpgradeReq(t, sIdx, cost, matId, matQty);
        if (treasury < cost || matId < 0 || matId >= CRAFT_MAT_COUNT || materialBag[matId] < (uint64_t)matQty) return false;
        treasury -= cost;
        materialBag[matId] -= (uint64_t)matQty;
        unitSkillLevels[uIdx][sIdx] = static_cast<uint8_t>(lvl + 1);
        unitSkillLevel[uIdx] = unitSkillLevels[uIdx][0];
        recordDailyUpgrade();
        saveGame();
        return true;
    }

    static bool canUnitEquipGear(UnitType t, const GearItem& g) {
        if (!IsGeneralUnitType(t) || IsWuVillageUnit(t)) return false;
        if (g.slot == static_cast<uint8_t>(GearSlot::Weapon)) {
            return (g.weaponKind % 5) == static_cast<uint8_t>(GetUnitRequiredWeaponKind(t));
        }
        return true;
    }

    struct SkinGachaDrop {
        int skinIndex = 0;
        bool isDuplicate = false;
        int coinRebate = 0;
    };

    bool isFreeHourlySkinGachaReady() const {
        return SkinManager::getCurrentHourBucket() > lastFreeSkinGachaHour;
    }

    static int GetSkinGachaCostCoins(int count) {
        if (count == 10) return 2800;
        return 300 * std::max(1, count);
    }

    std::vector<SkinGachaDrop> rollHourlySkinGacha(int count, bool useFreeHourly = false) {
        std::vector<SkinGachaDrop> drops;
        if (count != 1 && count != 10) return drops;
        int64_t curHour = SkinManager::getCurrentHourBucket();
        if (useFreeHourly && count == 1 && isFreeHourlySkinGachaReady()) {
            lastFreeSkinGachaHour = curHour;
        } else {
            int cost = GetSkinGachaCostCoins(count);
            if (treasury < cost) return drops;
            treasury -= cost;
        }

        drops.reserve((size_t)count);
        for (int i = 0; i < count; i++) {
            int sIdx = g_skins.rollSingleCosmeticSkinIndex(curHour);
            SkinGachaDrop d{};
            d.skinIndex = sIdx;
            if (sIdx >= 0 && sIdx < (int)g_skins.skins.size()) {
                auto& sk = g_skins.skins[sIdx];
                if (sk.isOwned) {
                    d.isDuplicate = true;
                    d.coinRebate = std::max(100, sk.cost / 2);
                    treasury += d.coinRebate;
                } else {
                    d.isDuplicate = false;
                    d.coinRebate = 0;
                    sk.isOwned = true;
                }
            }
            drops.push_back(d);
        }
        saveGame();
        return drops;
    }

    int getTotalCampaignStagesCleared() const {
        int part1ClearedCount = 0;
        for (int i = 0; i < PART1_STAGE_COUNT; i++) {
            if ((part1ClearedMask & (1u << i)) != 0u) part1ClearedCount++;
        }
        return getMaxClearedMainStage() + part1ClearedCount;
    }

    bool isGearGachaUnlocked() const {
        return getMaxClearedMainStage() >= 80; // Unlocks at Stage 5-1
    }

    bool isChestTierUnlocked(int chestTier) const {
        if (chestTier < 0 || chestTier >= CHEST_TIER_COUNT) return false;
        return isGearGachaUnlocked() && getTotalCampaignStagesCleared() >= GetChestUnlockClearedReq(chestTier);
    }

    int getUnlockedChestTierCount() const {
        if (!isGearGachaUnlocked()) return 0;
        int cnt = 0;
        for (int c = 0; c < CHEST_TIER_COUNT; c++) {
            if (isChestTierUnlocked(c)) cnt++;
        }
        return cnt;
    }

    const GearItem* findGearByUid(uint32_t uid) const {
        if (uid == 0) return nullptr;
        for (const auto& it : gearInventory) {
            if (it.uid == uid) return &it;
        }
        return nullptr;
    }

    int getGearEquipOwnerUnitIdx(uint32_t uid) const {
        if (uid == 0) return -1;
        for (int u = 0; u < UNIT_SLOT_CAP; u++) {
            for (int s = 0; s < 6; s++) {
                if (equippedGearIds[u][s] == uid) return u;
            }
        }
        return -1;
    }

    std::vector<GearItem> openGachaChests(int chestTier, int rollCount) {
        std::vector<GearItem> dropped;
        if (!isChestTierUnlocked(chestTier)) return dropped;
        if (rollCount != 1 && rollCount != 10 && rollCount != 50) return dropped;
        int totalCost = GetChestPriceCoins(chestTier) * rollCount;
        if (treasury < totalCost) return dropped;
        treasury -= totalCost;
        dropped.reserve((size_t)rollCount);
        lastGachaPityFlags.assign((size_t)rollCount, 0);
        lastGachaAutoDiscardedFlags.assign((size_t)rollCount, 0);
        lastChestAutoDiscardedCount = 0;
        lastChestAutoDust = 0;
        lastChestAutoCrystals = 0;
        lastChestAutoCoins = 0;
        int cTier = std::clamp(chestTier, 0, CHEST_TIER_COUNT - 1);
        for (int i = 0; i < rollCount; i++) {
            bool triggeredPity = false;
            GearItem g = RollSingleGachaGear(cTier, gearNextUid++, &gachaPityCounter[cTier], &triggeredPity);
            if (gearNextUid == 0) gearNextUid = 1;
            dropped.push_back(g);
            if (triggeredPity) lastGachaPityFlags[(size_t)i] = 1;
            uint16_t rBit = static_cast<uint16_t>(1u << std::min<uint8_t>(GEAR_RARITY_COUNT - 1, g.rarity));
            if ((chestAutoDiscardMask & rBit) != 0u) {
                lastGachaAutoDiscardedFlags[(size_t)i] = 1;
                lastChestAutoDiscardedCount++;
                if (chestAutoDiscardMode == 1) {
                    int coins = GetGearSalvageCoins(g);
                    addCoins((int64_t)coins);
                    lastChestAutoCoins += coins;
                } else {
                    uint64_t dust = 0, cry = 0;
                    GetGearDismantleRewards(g, dust, cry);
                    forgeDust += dust;
                    heroEnhCrystals += cry;
                    lastChestAutoDust += dust;
                    lastChestAutoCrystals += cry;
                }
            } else {
                gearInventory.push_back(g);
            }
        }
        if (gearInventory.size() > MAX_GEAR_INVENTORY) {
            // Sort highest power / rarity to front, protect equipped items, trim excess Black/Gray fodder
            std::vector<GearItem> kept;
            kept.reserve(MAX_GEAR_INVENTORY);
            for (const auto& it : gearInventory) {
                if (getGearEquipOwnerUnitIdx(it.uid) >= 0) kept.push_back(it);
            }
            std::vector<GearItem> unequipped;
            for (const auto& it : gearInventory) {
                if (getGearEquipOwnerUnitIdx(it.uid) < 0) unequipped.push_back(it);
            }
            std::sort(unequipped.begin(), unequipped.end(), [](const GearItem& a, const GearItem& b) {
                if (a.rarity != b.rarity) return a.rarity > b.rarity;
                return GetGearPowerScore(a) > GetGearPowerScore(b);
            });
            for (const auto& it : unequipped) {
                if (kept.size() >= MAX_GEAR_INVENTORY) break;
                kept.push_back(it);
            }
            gearInventory.swap(kept);
        }
        saveGame();
        return dropped;
    }

    bool equipGearToUnit(UnitType t, uint32_t uid) {
        if (!isGearGachaUnlocked() || !IsGeneralUnitType(t) || IsWuVillageUnit(t) || !isSupportUnlocked(t)) return false;
        const GearItem* item = findGearByUid(uid);
        if (!item || !canUnitEquipGear(t, *item)) return false;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return false;
        int slot = std::clamp((int)item->slot, 0, 5);
        for (int u = 0; u < UNIT_SLOT_CAP; u++) {
            if (equippedGearIds[u][slot] == uid) equippedGearIds[u][slot] = 0;
        }
        equippedGearIds[uIdx][slot] = uid;
        saveGame();
        return true;
    }

    void unequipSlotFromUnit(UnitType t, int slot) {
        if (!isSupportUnlocked(t)) return;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP || slot < 0 || slot >= 6) return;
        equippedGearIds[uIdx][slot] = 0;
        saveGame();
    }

    void unequipAllFromUnit(UnitType t) {
        if (!isSupportUnlocked(t)) return;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return;
        for (int s = 0; s < 6; s++) equippedGearIds[uIdx][s] = 0;
        saveGame();
    }

    void autoEquipBestForUnit(UnitType t) {
        if (!isGearGachaUnlocked() || !IsGeneralUnitType(t) || IsWuVillageUnit(t) || !isSupportUnlocked(t)) return;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return;
        for (int s = 0; s < 6; s++) {
            uint32_t bestUid = equippedGearIds[uIdx][s];
            int bestScore = 0;
            if (const GearItem* cur = findGearByUid(bestUid)) {
                if (canUnitEquipGear(t, *cur)) bestScore = GetGearPowerScore(*cur);
                else bestUid = 0;
            }
            for (const auto& it : gearInventory) {
                if ((int)it.slot != s) continue;
                if (!canUnitEquipGear(t, it)) continue;
                int owner = getGearEquipOwnerUnitIdx(it.uid);
                if (owner >= 0 && owner != uIdx) continue;
                int sc = GetGearPowerScore(it);
                if (sc > bestScore) {
                    bestScore = sc;
                    bestUid = it.uid;
                }
            }
            equippedGearIds[uIdx][s] = bestUid;
        }
        saveGame();
    }

    void detachGearUidFromUnits(uint32_t uid) {
        int owner = getGearEquipOwnerUnitIdx(uid);
        if (owner >= 0) {
            for (int s = 0; s < 6; s++) {
                if (equippedGearIds[owner][s] == uid) equippedGearIds[owner][s] = 0;
            }
        }
    }

    // --- 60-TURN MONTHLY SOLDIER TRAINING CORES (30 DAYS x MORNING & AFTERNOON) ---
    static uint8_t GetTrainingGradeFromScore(int32_t score) {
        if (score >= 3200) return 7; // EX
        if (score >= 2700) return 6; // SSS
        if (score >= 2250) return 5; // SS
        if (score >= 1850) return 4; // S
        if (score >= 1500) return 3; // A
        if (score >= 1200) return 2; // B
        if (score >= 950)  return 1; // C
        return 0;                    // D
    }

    static const char* GetTrainingGradeName(uint8_t grade) {
        static const char* kGrades[8] = { "D", "C", "B", "A", "S", "SS", "SSS", "EX" };
        return kGrades[std::min<uint8_t>(7, grade)];
    }

    static float GetTrainingGradeMult(uint8_t grade) {
        static const float kMult[8] = { 1.00f, 1.20f, 1.45f, 1.75f, 2.15f, 2.65f, 3.25f, 4.00f };
        return kMult[std::min<uint8_t>(7, grade)];
    }

    static Color4 GetTrainingGradeColor(uint8_t grade) {
        static const Color4 kCols[8] = {
            Color4(0.68f, 0.72f, 0.78f), // D
            Color4(0.45f, 0.90f, 0.56f), // C
            Color4(0.38f, 0.78f, 1.00f), // B
            Color4(0.84f, 0.46f, 1.00f), // A
            Color4(1.00f, 0.84f, 0.26f), // S
            Color4(1.00f, 0.60f, 0.22f), // SS
            Color4(1.00f, 0.34f, 0.52f), // SSS
            Color4(0.36f, 1.00f, 0.94f)  // EX
        };
        return kCols[std::min<uint8_t>(7, grade)];
    }

    static const char* GetTrainingMoodName(uint8_t mood, uint8_t isAngry = 0) {
        if (isAngry != 0) return "ANGRY (TUC)";
        static const char* kMoods[5] = { "AWFUL (TUC)", "BAD (TUC)", "NORMAL", "GOOD", "GREAT" };
        return kMoods[std::min<uint8_t>(4, mood)];
    }

    static const char* GetTrainingBadStatusName(uint8_t badStatus) {
        static const char* kBad[4] = { "HEALTHY", "DISLOCATED (TRAT KHOP)", "MUSCLE STRAIN", "BURNOUT" };
        return kBad[std::min<uint8_t>(3, badStatus)];
    }

    static constexpr int MENTOR_GENERAL_COUNT = 8;

    static UnitType GetMentorGeneralByIndex(int idx) {
        static const UnitType kGens[MENTOR_GENERAL_COUNT] = {
            UnitType::HeroEmpressXuanYu,
            UnitType::HeroSirGalahad,
            UnitType::HeroLadyZephyr,
            UnitType::HeroCaptainLyra,
            UnitType::HeroGrimIronbeard,
            UnitType::HeroLordDave,
            UnitType::HeroChronoTraveler,
            UnitType::HeroYume
        };
        return kGens[std::clamp(idx, 0, MENTOR_GENERAL_COUNT - 1)];
    }

    static int GetMentorGeneralIndex(UnitType gen) {
        for (int i = 0; i < MENTOR_GENERAL_COUNT; i++) {
            if (GetMentorGeneralByIndex(i) == gen) return i;
        }
        return -1;
    }

    static const char* GetMentorGeneralShortName(UnitType gen) {
        if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(gen)) return osp->shortName;
        int idx = GetMentorGeneralIndex(gen);
        static const char* kShort[MENTOR_GENERAL_COUNT] = {
            "XUAN YU", "GALAHAD", "ZEPHYR", "LYRA", "GRIM", "ALDRIC", "NENE", "YUME"
        };
        return idx >= 0 ? kShort[idx] : "GENERAL";
    }

    static const char* GetMentorGeneralSpecialtyLabel(UnitType gen) {
        int idx = GetMentorGeneralIndex(gen);
        static const char* kSpec[MENTOR_GENERAL_COUNT] = {
            "CRIT/ATK", "ARM/HP", "SPD/CRIT", "ATK/SPD", "HP/ARM", "ATK/HP", "CRIT/SPD", "HP/ATK"
        };
        return idx >= 0 ? kSpec[idx] : "ALL";
    }

    static UnitType GetFavoriteGeneralForSoldier(UnitType trainee) {
        switch (trainee) {
            case UnitType::Knight:
            case UnitType::HeavyKnight:
            case UnitType::Paladin:
            case UnitType::SentinelWarden:
            case UnitType::AegisKnight:
                return UnitType::HeroSirGalahad;
            case UnitType::Crossbowman:
            case UnitType::SkyRider:
            case UnitType::Ballista:
                return UnitType::HeroCaptainLyra;
            case UnitType::IceMage:
            case UnitType::Pyromancer:
            case UnitType::TempestMage:
            case UnitType::Alchemist:
                return UnitType::HeroLadyZephyr;
            case UnitType::Halberdier:
            case UnitType::Shieldbreaker:
            case UnitType::ShieldSmith:
            case UnitType::Miner:
            case UnitType::Cannonball:
                return UnitType::HeroGrimIronbeard;
            case UnitType::StandardBearer:
            case UnitType::WarDrummer:
            case UnitType::Bannerman:
            case UnitType::SupplyQuartermaster:
                return UnitType::HeroLordDave;
            case UnitType::Priest:
            case UnitType::BattleMedic:
            case UnitType::SunCleric:
            case UnitType::Chaplain:
            case UnitType::SupportThrower:
                return UnitType::HeroYume;
            case UnitType::Assassin:
            case UnitType::MountedKnight:
                return UnitType::HeroEmpressXuanYu;
            case UnitType::Valkyrie:
                return UnitType::HeroChronoTraveler;
            default: {
                int idx = static_cast<int>((static_cast<uint32_t>(trainee) * 5u + 3u) % static_cast<uint32_t>(MENTOR_GENERAL_COUNT));
                return GetMentorGeneralByIndex(idx);
            }
        }
    }

    void getMentorTurn1Contribution(UnitType gen, UnitType trainee, int32_t outStats[5], int32_t& outScore, bool& outIsFav) const {
        for (int i = 0; i < 5; i++) outStats[i] = 6;
        int gIdx = GetMentorGeneralIndex(gen);
        outScore = 20;
        outIsFav = (gIdx >= 0 && gen == GetFavoriteGeneralForSoldier(trainee));
        if (gIdx < 0) {
            for (int i = 0; i < 5; i++) outStats[i] = 0;
            outScore = 0;
            return;
        }
        int heroLvBonus = std::clamp<int>(heroLevels[gIdx], 1, MAX_HERO_LEVEL) / 6;
        static const int kPri[MENTOR_GENERAL_COUNT] = { 4, 2, 3, 1, 0, 1, 4, 0 }; // 0=HP,1=ATK,2=ARM,3=SPD,4=CRIT
        static const int kSec[MENTOR_GENERAL_COUNT] = { 1, 0, 4, 3, 2, 0, 3, 1 };
        outStats[kPri[gIdx]] = 22 + heroLvBonus;
        outStats[kSec[gIdx]] = 12 + heroLvBonus / 2;
        if (outIsFav) {
            for (int i = 0; i < 5; i++) outStats[i] *= 2;
            outScore = 55;
        }
    }

    static float GetTrainingMoodMult(uint8_t mood, uint8_t isAngry = 0) {
        static const float kMoodM[5] = { 0.85f, 0.92f, 1.00f, 1.10f, 1.20f };
        float m = kMoodM[std::min<uint8_t>(4, mood)];
        if (isAngry != 0) m = std::min(m, 0.78f);
        return m;
    }

    static int GetTrainingDrillFailPct(int energy, uint8_t isAngry = 0, uint8_t badStatus = 0) {
        int pct = (energy >= 45) ? 0 : std::clamp((45 - energy) * 2, 0, 80);
        if (isAngry != 0) pct = std::max(pct, 25);
        if (badStatus != 0) pct = std::min(90, pct + 15);
        return pct;
    }

    static int GetTrainingCoreSellCoins(uint8_t grade) {
        static const int kSell[8] = { 150, 300, 600, 1200, 2500, 5000, 10000, 25000 };
        return kSell[std::min<uint8_t>(7, grade)];
    }

    static TrainingCore BuildTrainingCoreFromStats(uint32_t uid, UnitType src,
                                                   int32_t sHp, int32_t sAtk, int32_t sArm, int32_t sSpd, int32_t sCrit,
                                                   int32_t bonusScore) {
        TrainingCore c{};
        c.uid = uid;
        c.sourceUnitType = static_cast<uint16_t>(src);
        c.totalScore = std::max(0, sHp) + std::max(0, sAtk) + std::max(0, sArm) + std::max(0, sSpd) + std::max(0, sCrit) + std::max(0, bonusScore);
        c.grade = GetTrainingGradeFromScore(c.totalScore);
        float m = GetTrainingGradeMult(c.grade);
        c.hpPct      = (0.04f + (float)std::max(0, sHp   - 100) * 0.00022f) * m;
        c.atkPct     = (0.04f + (float)std::max(0, sAtk  - 100) * 0.00022f) * m;
        c.armorFlat  = (8.0f  + (float)std::max(0, sArm  - 100) * 0.045f)   * m;
        c.atkSpdPct  = (0.02f + (float)std::max(0, sSpd  - 100) * 0.00012f) * m;
        c.critPct    = (0.015f + (float)std::max(0, sCrit - 100) * 0.00009f) * m;
        c.moveSpdPct = (0.02f + (float)std::max(0, sSpd  - 100) * 0.00008f) * m;
        return c;
    }

    int32_t getCurrentTrainingScore() const {
        return trainingSession.statHp + trainingSession.statAtk + trainingSession.statArm +
               trainingSession.statSpd + trainingSession.statCrit + trainingSession.bonusScore;
    }

    const TrainingCore* findTrainingCoreByUid(uint32_t uid) const {
        if (uid == 0) return nullptr;
        for (const auto& c : trainingCores) {
            if (c.uid == uid) return &c;
        }
        return nullptr;
    }

    int getTrainingCoreOwnerUnitIdx(uint32_t uid) const {
        if (uid == 0) return -1;
        for (int u = 0; u < UNIT_SLOT_CAP; u++) {
            if (equippedTrainingCoreId[u] == uid) return u;
        }
        return -1;
    }

    const TrainingCore* getEquippedTrainingCore(UnitType t) const {
        if (IsGeneralUnitType(t) || IsWuVillageUnit(t)) return nullptr;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return nullptr;
        return findTrainingCoreByUid(equippedTrainingCoreId[uIdx]);
    }

    bool equipTrainingCoreToUnit(UnitType t, uint32_t uid) {
        if (IsGeneralUnitType(t) || IsWuVillageUnit(t) || !isSupportUnlocked(t)) return false;
        if (!findTrainingCoreByUid(uid)) return false;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return false;
        for (int u = 0; u < UNIT_SLOT_CAP; u++) {
            if (equippedTrainingCoreId[u] == uid) equippedTrainingCoreId[u] = 0;
        }
        equippedTrainingCoreId[uIdx] = uid;
        saveGame();
        return true;
    }

    void unequipTrainingCoreFromUnit(UnitType t) {
        if (!isSupportUnlocked(t)) return;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return;
        equippedTrainingCoreId[uIdx] = 0;
        saveGame();
    }

    bool autoEquipBestTrainingCore(UnitType t) {
        if (IsGeneralUnitType(t) || IsWuVillageUnit(t) || !isSupportUnlocked(t)) return false;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return false;
        uint32_t bestUid = equippedTrainingCoreId[uIdx];
        int32_t bestScore = -1;
        if (const TrainingCore* cur = findTrainingCoreByUid(bestUid)) {
            bestScore = cur->totalScore;
        } else {
            bestUid = 0;
        }
        for (const auto& c : trainingCores) {
            int owner = getTrainingCoreOwnerUnitIdx(c.uid);
            if (owner >= 0 && owner != uIdx) continue;
            if (c.totalScore > bestScore) {
                bestScore = c.totalScore;
                bestUid = c.uid;
            }
        }
        if (bestUid == 0) return false;
        equippedTrainingCoreId[uIdx] = bestUid;
        saveGame();
        return true;
    }

    bool salvageTrainingCore(uint32_t uid) {
        for (size_t i = 0; i < trainingCores.size(); i++) {
            if (trainingCores[i].uid == uid) {
                int owner = getTrainingCoreOwnerUnitIdx(uid);
                if (owner >= 0) equippedTrainingCoreId[owner] = 0;
                addCoins(GetTrainingCoreSellCoins(trainingCores[i].grade));
                trainingCores.erase(trainingCores.begin() + (ptrdiff_t)i);
                saveGame();
                return true;
            }
        }
        return false;
    }

    UnitType getTrainingMentorSlot(int slotIdx, bool fromActive = false) const {
        if (slotIdx < 0 || slotIdx >= MAX_TRAINING_MENTORS) return UnitType::Knight;
        uint16_t raw = fromActive ? activeTrainingMentors[slotIdx] : trainingMentorSlots[slotIdx];
        if (raw == 0) return UnitType::Knight;
        return static_cast<UnitType>(raw - 1);
    }

    bool isTrainingMentorSlotOccupied(int slotIdx, bool fromActive = false) const {
        if (slotIdx < 0 || slotIdx >= MAX_TRAINING_MENTORS) return false;
        uint16_t raw = fromActive ? activeTrainingMentors[slotIdx] : trainingMentorSlots[slotIdx];
        return raw != 0 && GetMentorGeneralIndex(static_cast<UnitType>(raw - 1)) >= 0;
    }

    bool setTrainingMentorSlot(int slotIdx, UnitType gen) {
        if (slotIdx < 0 || slotIdx >= MAX_TRAINING_MENTORS) return false;
        if (GetMentorGeneralIndex(gen) < 0) return false;
        trainingMentorSlots[slotIdx] = static_cast<uint16_t>(static_cast<int>(gen) + 1);
        saveGame();
        return true;
    }

    bool assignMentorToNextFreeSlot(UnitType gen) {
        if (GetMentorGeneralIndex(gen) < 0) return false;
        for (int i = 0; i < MAX_TRAINING_MENTORS; i++) {
            if (!isTrainingMentorSlotOccupied(i, false)) {
                return setTrainingMentorSlot(i, gen);
            }
        }
        return false;
    }

    void clearTrainingMentorSlot(int slotIdx) {
        if (slotIdx < 0 || slotIdx >= MAX_TRAINING_MENTORS) return;
        trainingMentorSlots[slotIdx] = 0;
        saveGame();
    }

    void clearAllTrainingMentors() {
        std::memset(trainingMentorSlots, 0, sizeof(trainingMentorSlots));
        saveGame();
    }

    void autoFillTrainingMentors(UnitType trainee) {
        UnitType fav = GetFavoriteGeneralForSoldier(trainee);
        int slot = 0;
        for (; slot < 3 && slot < MAX_TRAINING_MENTORS; slot++) {
            trainingMentorSlots[slot] = static_cast<uint16_t>(static_cast<int>(fav) + 1);
        }
        for (int g = 0; slot < MAX_TRAINING_MENTORS; slot++, g++) {
            UnitType gen = GetMentorGeneralByIndex(g % MENTOR_GENERAL_COUNT);
            trainingMentorSlots[slot] = static_cast<uint16_t>(static_cast<int>(gen) + 1);
        }
        saveGame();
    }

    void computeMentorStartBonuses(UnitType trainee, int32_t outStats[5], int32_t& outBonusScore,
                                   int& outTotalMentors, int& outFavCount, bool fromActive = false) const {
        for (int i = 0; i < 5; i++) outStats[i] = 0;
        outBonusScore = 0;
        outTotalMentors = 0;
        outFavCount = 0;
        for (int s = 0; s < MAX_TRAINING_MENTORS; s++) {
            if (!isTrainingMentorSlotOccupied(s, fromActive)) continue;
            UnitType gen = getTrainingMentorSlot(s, fromActive);
            int32_t addS[5] = {};
            int32_t addB = 0;
            bool isFav = false;
            getMentorTurn1Contribution(gen, trainee, addS, addB, isFav);
            for (int i = 0; i < 5; i++) outStats[i] += addS[i];
            outBonusScore += addB;
            outTotalMentors++;
            if (isFav) outFavCount++;
        }
    }

    void dropTrainingMood(int dropAmt) {
        if (dropAmt <= 0) return;
        trainingSession.mood = static_cast<uint8_t>(std::max(0, (int)trainingSession.mood - dropAmt));
        trainingSession.isAngry = 1; // Mood drop puts soldier into ANGRY state
    }

    bool startTrainingCareer(UnitType trainee) {
        if (IsGeneralUnitType(trainee) || IsWuVillageUnit(trainee) || !isSupportUnlocked(trainee)) return false;
        std::memcpy(activeTrainingMentors, trainingMentorSlots, sizeof(activeTrainingMentors));
        int32_t mStats[5] = {};
        int32_t mBonus = 0;
        int mCnt = 0, favCnt = 0;
        computeMentorStartBonuses(trainee, mStats, mBonus, mCnt, favCnt, true);

        trainingSession = TrainingSessionState{};
        trainingSession.active = 1;
        trainingSession.turn = 0;
        trainingSession.energy = 100;
        trainingSession.mood = (favCnt > 0) ? 3 : 2;
        trainingSession.traineeUnit = static_cast<uint16_t>(trainee);
        trainingSession.isAngry = 0;
        trainingSession.badStatus = 0;
        trainingBadStatusTurns = 0;
        trainingSession.statHp   = 100 + mStats[0];
        trainingSession.statAtk  = 100 + mStats[1];
        trainingSession.statArm  = 100 + mStats[2];
        trainingSession.statSpd  = 100 + mStats[3];
        trainingSession.statCrit = 100 + mStats[4];
        trainingSession.bonusScore = mBonus;
        for (int i = 0; i < 5; i++) {
            trainingSession.drillLv[i] = 1;
            trainingSession.drillCount[i] = 0;
        }
        saveGame();
        return true;
    }

    void abandonTrainingCareer() {
        trainingSession.active = 0;
        saveGame();
    }

    TrainingCore finalizeTrainingMonth(std::string& outLog, bool autoSave = true) {
        UnitType src = static_cast<UnitType>(trainingSession.traineeUnit);
        TrainingCore minted = BuildTrainingCoreFromStats(
            trainingCoreNextUid++, src,
            trainingSession.statHp, trainingSession.statAtk, trainingSession.statArm,
            trainingSession.statSpd, trainingSession.statCrit, trainingSession.bonusScore);
        if (trainingCoreNextUid == 0) trainingCoreNextUid = 1;
        trainingCores.push_back(minted);
        if (trainingCores.size() > MAX_TRAINING_CORES) {
            // Protect equipped cores and trim lowest-score unequipped cores
            std::vector<TrainingCore> kept;
            kept.reserve(MAX_TRAINING_CORES);
            std::vector<TrainingCore> freeCores;
            for (const auto& c : trainingCores) {
                if (getTrainingCoreOwnerUnitIdx(c.uid) >= 0) kept.push_back(c);
                else freeCores.push_back(c);
            }
            std::sort(freeCores.begin(), freeCores.end(), [](const TrainingCore& a, const TrainingCore& b) {
                return a.totalScore > b.totalScore;
            });
            for (const auto& c : freeCores) {
                if (kept.size() >= MAX_TRAINING_CORES) break;
                kept.push_back(c);
            }
            trainingCores.swap(kept);
        }
        trainingSession.active = 0;
        trainingSession.lastMintedCoreUid = minted.uid;
        outLog = "MONTH COMPLETE [60/60]! GRADE [" + std::string(GetTrainingGradeName(minted.grade)) +
                 "] CORE MINTED (SCORE " + std::to_string(minted.totalScore) + ")!";
        if (autoSave) saveGame();
        return minted;
    }

    // action: 0=HP, 1=ATK, 2=ARMOR, 3=SPD, 4=CRIT, 5=REST, 6=MORALE/RECREATION
    bool executeTrainingTurn(int action, std::string& outLog, bool autoSave = true) {
        if (!trainingSession.active || trainingSession.turn >= TRAINING_TOTAL_TURNS) return false;
        static const char* kDrillNames[5] = { "HP ENDURANCE", "ATK POWER", "ARMOR GUARD", "AGILITY SPD", "CRIT FOCUS" };
        static const int kEnergyCosts[5]  = { 16, 17, 15, 16, 18 };

        int nextTurn = (int)trainingSession.turn + 1;
        int dayNum = ((nextTurn - 1) / 2) + 1;
        const char* sessionTag = ((nextTurn - 1) % 2 == 0) ? "MORNING" : "AFTERNOON";
        std::string prefix = "DAY " + std::to_string(dayNum) + " " + sessionTag + " (" + std::to_string(nextTurn) + "/60): ";

        if (action >= 0 && action <= 4) {
            int cost = kEnergyCosts[action];
            int failPct = GetTrainingDrillFailPct((int)trainingSession.energy, trainingSession.isAngry, trainingSession.badStatus);
            bool failed = ((rand() % 100) < failPct);
            trainingSession.energy = static_cast<uint8_t>(std::max(0, (int)trainingSession.energy - cost));
            int32_t* statPtrs[5] = { &trainingSession.statHp, &trainingSession.statAtk, &trainingSession.statArm, &trainingSession.statSpd, &trainingSession.statCrit };

            // Overwork drop -> triggers Anger
            bool overworkAnger = false;
            if ((int)trainingSession.energy < 22 && (rand() % 100) < 35) {
                dropTrainingMood(1);
                overworkAnger = true;
            }

            if (trainingSession.isAngry != 0) {
                int backfirePct = (trainingSession.badStatus != 0) ? 60 : 45;
                bool angryBackfire = ((rand() % 100) < backfirePct);
                bool injuryHit = ((rand() % 100) < 35);
                if (injuryHit) {
                    trainingSession.badStatus = (trainingSession.badStatus == 0)
                        ? ((rand() % 100) < 65 ? 1 : (2 + (rand() % 2)))
                        : 1; // Escalates to Dislocated (Trat Khop)
                    trainingBadStatusTurns = 4;
                }
                if (angryBackfire || failed) {
                    trainingSession.failCount++;
                    int loss = 14 + (rand() % 13);
                    *statPtrs[action] = std::max(40, *statPtrs[action] - loss);
                    *statPtrs[(action + 1) % 5] = std::max(40, *statPtrs[(action + 1) % 5] - 6);
                    outLog = prefix + "ANGRY BACKFIRE! " + kDrillNames[action] +
                             " -" + std::to_string(loss) + " Stat" +
                             (trainingSession.badStatus != 0 ? (" [" + std::string(GetTrainingBadStatusName(trainingSession.badStatus)) + "]") : "");
                    failed = true;
                }
            } else if (failed) {
                trainingSession.failCount++;
                dropTrainingMood(1);
                *statPtrs[action] = std::max(40, *statPtrs[action] - 10);
                if ((rand() % 100) < 30) {
                    trainingSession.badStatus = 1; // Dislocated (Trat Khop)
                    trainingBadStatusTurns = 4;
                }
                outLog = prefix + kDrillNames[action] + " FAILED -> ANGRY (-10 Stat, -1 Mood" +
                         (trainingSession.badStatus != 0 ? ", DISLOCATED!" : "!");
                if (trainingSession.badStatus != 0) outLog += ")";
            }

            if (!failed) {
                int32_t mDummy[5] = {};
                int32_t bDummy = 0;
                int mCnt = 0, favCnt = 0;
                computeMentorStartBonuses(static_cast<UnitType>(trainingSession.traineeUnit), mDummy, bDummy, mCnt, favCnt, true);
                int lv = std::clamp<int>(trainingSession.drillLv[action], 1, 5);
                int baseGain = 22 + lv * 7 + (rand() % 9);
                bool great = (trainingSession.isAngry == 0 && trainingSession.badStatus == 0 && (rand() % 100) < 18);
                float moodM = GetTrainingMoodMult(trainingSession.mood, trainingSession.isAngry);
                float favM = 1.0f + 0.06f * (float)favCnt;
                float injM = (trainingSession.badStatus != 0) ? 0.50f : 1.0f;
                int gain = std::max(6, (int)std::lround((float)baseGain * moodM * favM * injM * (great ? 1.50f : 1.0f)));
                int subGain = std::max(2, gain / 4);
                *statPtrs[action] += gain;
                *statPtrs[(action + 1) % 5] += subGain;
                trainingSession.drillCount[action]++;
                if ((trainingSession.drillCount[action] % 4) == 0 && trainingSession.drillLv[action] < 5) {
                    trainingSession.drillLv[action]++;
                }
                if (great) {
                    trainingSession.greatCount++;
                    trainingSession.bonusScore += 35;
                }
                if (trainingSession.badStatus != 0 && trainingBadStatusTurns > 0) {
                    trainingBadStatusTurns--;
                    if (trainingBadStatusTurns == 0) trainingSession.badStatus = 0;
                }
                outLog = prefix + kDrillNames[action] + (great ? " GREAT SUCCESS! +" : " +") +
                         std::to_string(gain) + " (+" + std::to_string(subGain) + " Sub)" +
                         (overworkAnger ? " [LOW ENERGY -> ANGRY!]" : "") +
                         (trainingSession.badStatus != 0 ? " [INJURED -50% GAIN]" : "");
            }
        } else if (action == 5) {
            int rec = 46 + (rand() % 11);
            trainingSession.energy = static_cast<uint8_t>(std::min(100, (int)trainingSession.energy + rec));
            bool cured = (trainingSession.badStatus != 0);
            trainingSession.badStatus = 0;
            trainingBadStatusTurns = 0;
            bool moodUp = ((rand() % 100) < 45 && trainingSession.mood < 4);
            if (moodUp) trainingSession.mood++;
            if (trainingSession.mood >= 2) trainingSession.isAngry = 0;
            outLog = prefix + "RESTED (+" + std::to_string(rec) + " Energy" +
                     (cured ? ", CURED INJURY" : "") + (moodUp ? ", +1 Mood)" : ")");
        } else {
            int rec = 20 + (rand() % 7);
            trainingSession.energy = static_cast<uint8_t>(std::min(100, (int)trainingSession.energy + rec));
            int moodAdd = ((rand() % 100) < 35) ? 2 : 1;
            trainingSession.mood = static_cast<uint8_t>(std::min(4, (int)trainingSession.mood + moodAdd));
            if (trainingSession.mood >= 2) {
                trainingSession.isAngry = 0;
                if (trainingSession.badStatus != 0) {
                    trainingSession.badStatus = 0;
                    trainingBadStatusTurns = 0;
                }
            }
            trainingSession.statHp += 10;
            trainingSession.statAtk += 10;
            trainingSession.statArm += 10;
            trainingSession.statSpd += 10;
            trainingSession.statCrit += 10;
            trainingSession.bonusScore += 20;
            outLog = prefix + "RECREATION (+Mood, CALMED, +" + std::to_string(rec) + " Energy, +10 All Stats)";
        }

        trainingSession.turn = static_cast<uint8_t>(nextTurn);
        // Milestone Monthly Evaluation Checks at Day 10 (Turn 20), Day 20 (Turn 40), Day 30 (Turn 60)
        if (nextTurn == 20 || nextTurn == 40 || nextTurn == 60) {
            int32_t avgStat = (trainingSession.statHp + trainingSession.statAtk + trainingSession.statArm +
                               trainingSession.statSpd + trainingSession.statCrit) / 5;
            int32_t examBonus = std::clamp((avgStat - 100) / 3 + (int32_t)trainingSession.mood * 15, 25, 220);
            trainingSession.bonusScore += examBonus;
            outLog += " | EVAL BONUS +" + std::to_string(examBonus) + " PTS!";
        }

        if (trainingSession.turn >= TRAINING_TOTAL_TURNS) {
            finalizeTrainingMonth(outLog, autoSave);
        } else {
            recordDailyUpgrade();
            if (autoSave) saveGame();
        }
        return true;
    }

    int autoTrainTurns(int count, std::string& outLog) {
        if (!trainingSession.active || count <= 0) return 0;
        int done = 0;
        for (int i = 0; i < count && trainingSession.active && trainingSession.turn < TRAINING_TOTAL_TURNS; i++) {
            int act = 0;
            if (trainingSession.isAngry != 0 || trainingSession.mood <= 1) {
                act = 6; // Calm anger & boost mood via Recreation
            } else if (trainingSession.badStatus != 0 || trainingSession.energy < 38) {
                act = 5; // Rest to cure injury and recover energy
            } else if (trainingSession.mood < 3 && trainingSession.energy < 76) {
                act = 6; // Boost mood to Great
            } else {
                // Train lowest drill stat to earn balanced high evaluation grade
                int32_t vals[5] = { trainingSession.statHp, trainingSession.statAtk, trainingSession.statArm, trainingSession.statSpd, trainingSession.statCrit };
                int bestIdx = 0;
                for (int k = 1; k < 5; k++) if (vals[k] < vals[bestIdx]) bestIdx = k;
                act = bestIdx;
            }
            if (!executeTrainingTurn(act, outLog, false)) break;
            done++;
        }
        saveGame();
        return done;
    }

    // Normal Sell: converts Gacha gear into Gold Coins
    bool salvageGearItem(uint32_t uid) {
        for (size_t i = 0; i < gearInventory.size(); i++) {
            if (gearInventory[i].uid == uid) {
                detachGearUidFromUnits(uid);
                treasury += GetGearSalvageCoins(gearInventory[i]);
                gearInventory.erase(gearInventory.begin() + (ptrdiff_t)i);
                saveGame();
                return true;
            }
        }
        return false;
    }

    // Dismantle / Break Gear: destroys gear -> grants Forge Dust (to +enhance armor) & Hero Stones!
    bool dismantleGearItem(uint32_t uid, uint64_t* outDust = nullptr, uint64_t* outCrystals = nullptr) {
        for (size_t i = 0; i < gearInventory.size(); i++) {
            if (gearInventory[i].uid == uid) {
                uint64_t dust = 0, cry = 0;
                GetGearDismantleRewards(gearInventory[i], dust, cry);
                detachGearUidFromUnits(uid);
                forgeDust += dust;
                heroEnhCrystals += cry;
                gearInventory.erase(gearInventory.begin() + (ptrdiff_t)i);
                if (outDust) *outDust = dust;
                if (outCrystals) *outCrystals = cry;
                saveGame();
                return true;
            }
        }
        return false;
    }

    // Forge Gear +1 (up to +20) using Forge Dust + Gold Coins
    bool enhanceGearItem(uint32_t uid) {
        for (auto& g : gearInventory) {
            if (g.uid == uid) {
                int needCoins = 0;
                uint64_t needDust = 0;
                if (!GetGearEnhanceCost(g, needCoins, needDust)) return false;
                if (treasury < needCoins || forgeDust < needDust) return false;
                treasury -= needCoins;
                forgeDust -= needDust;
                g.enhanceLevel = static_cast<uint8_t>(std::min<int>(20, (int)g.enhanceLevel + 1));
                recordDailyUpgrade();
                saveGame();
                return true;
            }
        }
        return false;
    }

    // Forge Tier Ascension: upgrade gear rarity tier (T -> N -> ... -> LR -> LR+1 .. LR+50)
    bool upgradeGearRarity(uint32_t uid, std::string* outMsg = nullptr) {
        for (auto& g : gearInventory) {
            if (g.uid == uid) {
                int needCoins = 0;
                uint64_t needDust = 0, needCry = 0;
                if (!GetGearTierUpgradeCost(g, needCoins, needDust, needCry)) {
                    if (outMsg) *outMsg = "ALREADY MAX LR+50 TIER!";
                    return false;
                }
                if (forgeDust < needDust) {
                    if (outMsg) *outMsg = "NEED " + std::to_string(needDust - forgeDust) + " MORE FORGE DUST!";
                    return false;
                }
                if (treasury < needCoins) {
                    if (outMsg) *outMsg = "NEED " + formatCurrency(needCoins - treasury) + " MORE COINS!";
                    return false;
                }
                if (heroEnhCrystals < needCry) {
                    if (outMsg) *outMsg = "NEED " + std::to_string(needCry - heroEnhCrystals) + " MORE HERO STONES!";
                    return false;
                }
                forgeDust -= needDust;
                treasury -= needCoins;
                heroEnhCrystals -= needCry;
                UpgradeGearItemRarityInPlace(g);
                recordDailyUpgrade();
                saveGame();
                if (outMsg) *outMsg = std::string("FORGE ASCENDED -> ") + GetGearRarityDisplayTag(g) + "!";
                return true;
            }
        }
        if (outMsg) *outMsg = "SELECT A GEAR ITEM FIRST!";
        return false;
    }

    // Bulk dismantle or sell unequipped low-tier bag items (rarity <= maxRarity)
    int bulkDisposeUnequippedGear(uint8_t maxRarity, bool dismantleForMats, int& outCoins, uint64_t& outDust, uint64_t& outCrystals) {
        outCoins = 0;
        outDust = 0;
        outCrystals = 0;
        int removed = 0;
        std::vector<GearItem> kept;
        kept.reserve(gearInventory.size());
        for (const auto& g : gearInventory) {
            bool isFree = (getGearEquipOwnerUnitIdx(g.uid) < 0);
            if (isFree && g.rarity <= maxRarity) {
                removed++;
                if (dismantleForMats) {
                    uint64_t d = 0, c = 0;
                    GetGearDismantleRewards(g, d, c);
                    forgeDust += d;
                    heroEnhCrystals += c;
                    outDust += d;
                    outCrystals += c;
                } else {
                    int coins = GetGearSalvageCoins(g);
                    treasury += coins;
                    outCoins += coins;
                }
            } else {
                kept.push_back(g);
            }
        }
        if (removed > 0) {
            gearInventory.swap(kept);
            saveGame();
        }
        return removed;
    }

    // =========================================================================
    // GENERAL / HERO BUILD SYSTEM (LV 1..300, 16 ASCENSION TIERS, NENE CRIT)
    // =========================================================================
    static constexpr int MAX_HERO_LEVEL = 300;
    static constexpr int MAX_HERO_BREAKTHROUGH = 16;

    static int getHeroBreakthroughGateLevel(int brkTier) {
        static const int kGates[17] = {
            20, 40, 50, 60, 70, 80, 100,
            120, 140, 160, 180, 200, 220, 240, 260, 280, 300
        };
        return kGates[std::clamp(brkTier, 0, 16)];
    }

    static int getGeneralSlotIndex(UnitType t) {
        switch (t) {
            case UnitType::HeroEmpressXuanYu:  return 0;
            case UnitType::HeroSirGalahad:     return 1;
            case UnitType::HeroLadyZephyr:     return 2;
            case UnitType::HeroCaptainLyra:    return 3;
            case UnitType::HeroGrimIronbeard:  return 4;
            case UnitType::HeroLordDave:       return 5;
            case UnitType::HeroChronoTraveler: return 6;
            case UnitType::HeroYume:           return 7;
            default: {
                int v = static_cast<int>(t);
                if (v >= static_cast<int>(UnitType::HeroOffFem01) && v <= static_cast<int>(UnitType::HeroOffMale12)) {
                    return FEATURED_GENERAL_COUNT + (v - static_cast<int>(UnitType::HeroOffFem01));
                }
                return -1;
            }
        }
    }

    int getHeroLevel(UnitType t) const {
        int gi = getGeneralSlotIndex(t);
        if (gi < 0) return 1;
        return std::clamp((int)heroLevels[gi], 1, MAX_HERO_LEVEL);
    }

    int getHeroBreakthroughTier(UnitType t) const {
        int gi = getGeneralSlotIndex(t);
        if (gi < 0) return 0;
        return std::clamp((int)heroBreakthroughTier[gi], 0, MAX_HERO_BREAKTHROUGH);
    }

    uint64_t getHeroExp(UnitType t) const {
        int gi = getGeneralSlotIndex(t);
        return (gi >= 0) ? heroExp[gi] : 0ULL;
    }

    bool needsHeroBreakthrough(UnitType t) const {
        int lv = getHeroLevel(t);
        int brk = getHeroBreakthroughTier(t);
        return (brk < MAX_HERO_BREAKTHROUGH) && (lv >= getHeroBreakthroughGateLevel(brk));
    }

    // Action-RPG Lv 1..300 EXP Curve (Lv 1..99 preserved; Lv 100..299 continues same exponential tier progression)
    static uint64_t getHeroExpRequiredFor(int lv, int tier) {
        (void)tier;
        if (lv >= MAX_HERO_LEVEL) return 0ULL;
        lv = std::clamp(lv, 1, MAX_HERO_LEVEL - 1);
        if (lv < 20)  return 1000ULL + (uint64_t)(lv - 1) * 590ULL;
        if (lv < 40)  return 14000ULL + (uint64_t)(lv - 20) * 1570ULL;
        if (lv < 50)  return 45500ULL + (uint64_t)(lv - 40) * 2760ULL;
        if (lv < 60)  return 71500ULL + (uint64_t)(lv - 50) * 3090ULL;
        if (lv < 70)  return 102500ULL + (uint64_t)(lv - 60) * 3800ULL;
        if (lv < 80)  return 141000ULL + (uint64_t)(lv - 70) * 4485ULL;
        if (lv < 90)  return 235000ULL + (uint64_t)(lv - 80) * 23850ULL;
        if (lv < 100) return 452000ULL + (uint64_t)(lv - 90) * 28500ULL;
        if (lv < 120) return 760000ULL + (uint64_t)(lv - 100) * 34000ULL;
        if (lv < 140) return 1480000ULL + (uint64_t)(lv - 120) * 52000ULL;
        if (lv < 160) return 2600000ULL + (uint64_t)(lv - 140) * 78000ULL;
        if (lv < 180) return 4280000ULL + (uint64_t)(lv - 160) * 115000ULL;
        if (lv < 200) return 6750000ULL + (uint64_t)(lv - 180) * 165000ULL;
        if (lv < 220) return 10300000ULL + (uint64_t)(lv - 200) * 230000ULL;
        if (lv < 240) return 15200000ULL + (uint64_t)(lv - 220) * 315000ULL;
        if (lv < 260) return 21900000ULL + (uint64_t)(lv - 240) * 425000ULL;
        if (lv < 280) return 31000000ULL + (uint64_t)(lv - 260) * 560000ULL;
        return 43000000ULL + (uint64_t)(lv - 280) * 740000ULL;
    }

    static int64_t getHeroLevelUpCoinPerLevel(int lv) {
        if (lv < 100 || lv >= MAX_HERO_LEVEL) return 0LL;
        if (lv < 120) return 4000LL + (int64_t)(lv - 100) * 250LL;
        if (lv < 160) return 9500LL + (int64_t)(lv - 120) * 550LL;
        if (lv < 200) return 32000LL + (int64_t)(lv - 160) * 1100LL;
        if (lv < 240) return 76000LL + (int64_t)(lv - 200) * 1900LL;
        if (lv < 280) return 152000LL + (int64_t)(lv - 240) * 3000LL;
        return 275000LL + (int64_t)(lv - 280) * 4500LL;
    }

    static int64_t getHeroLevelRangeCoinCost(int startLv, int endLv) {
        int a = std::max(1, startLv);
        int b = std::min(MAX_HERO_LEVEL, endLv);
        int64_t sum = 0;
        for (int L = a; L < b; L++) sum += getHeroLevelUpCoinPerLevel(L);
        return sum;
    }

    uint64_t getHeroExpRequired(UnitType t) const {
        int lv = getHeroLevel(t);
        if (lv >= MAX_HERO_LEVEL) return 0ULL;
        return getHeroExpRequiredFor(lv, getHeroBreakthroughTier(t));
    }

    uint64_t getTotalBookExp() const {
        uint64_t total = 0;
        for (int i = 0; i < 5; i++) total += heroExpBooks[i] * HERO_EXP_BOOK_VALS[i];
        return total;
    }

    static void decomposeExpToBooks(uint64_t expAmount, uint64_t outBooks[5], uint64_t* outRem = nullptr) {
        uint64_t rem = expAmount;
        for (int i = 4; i >= 0; i--) {
            uint64_t cnt = rem / HERO_EXP_BOOK_VALS[i];
            if (outBooks) outBooks[i] = cnt;
            rem %= HERO_EXP_BOOK_VALS[i];
        }
        if (outRem) *outRem = rem;
    }

    // Mint EXP rewards directly into the 5 EXP Book tiers (preserving <1,000 sub-book shards silently in heroExpBank)
    void awardExpAsBooks(uint64_t expAmount, uint64_t outMinted[5] = nullptr) {
        if (outMinted) { for (int i = 0; i < 5; i++) outMinted[i] = 0; }
        if (expAmount == 0) return;
        uint64_t total = expAmount + heroExpBank;
        heroExpBank = 0;
        uint64_t minted[5] = {};
        uint64_t rem = 0;
        decomposeExpToBooks(total, minted, &rem);
        for (int i = 0; i < 5; i++) {
            heroExpBooks[i] += minted[i];
            if (outMinted) outMinted[i] = minted[i];
        }
        heroExpBank = rem; // Silent <1000 shard buffer so no EXP point is lost across rewards/refunds
    }

    // Guarantee EXP Book drops on every Stage / Sub-Stage / Endless clear scaled by Act & Difficulty
    void awardStageClearExpBooks(int stage1Based, float diffRewardMult, int dropMult, uint64_t outDroppedBooks[5]) {
        for (int i = 0; i < 5; i++) if (outDroppedBooks) outDroppedBooks[i] = 0;
        int st = std::clamp(stage1Based, 1, TOTAL_CAMPAIGN_STAGES);
        int act = GetStageAct(st);
        bool isBossStage = ((st % 20) == 0);
        bool isMiniStage = ((st % 10) == 0);
        uint64_t books[5] = {};
        uint64_t mult = (uint64_t)std::max(1, dropMult);
        uint64_t diffScale = (uint64_t)std::max<int>(1, (int)std::lround(std::max(1.0f, diffRewardMult)));

        if (act <= 1) {
            books[0] = (uint64_t)(1 + (st >= 10 ? 1 : 0) + (isBossStage ? 2 : 0)) * mult; // White 1K
            if (isBossStage) books[1] = 1ULL * mult;                                       // Green 12.5K on 1-20
        } else if (act <= 3) {
            books[0] = (uint64_t)(2 + (rand() % 2)) * mult;
            books[1] = (uint64_t)(1 + (act >= 3 ? 1 : 0) + (isMiniStage ? 1 : 0)) * mult;  // Green 12.5K
        } else if (act <= 5) {
            books[0] = (uint64_t)(2 + (rand() % 3)) * mult;
            books[1] = (uint64_t)(1 + (act >= 5 ? 1 : 0)) * mult;
            books[2] = (uint64_t)(1 + (isBossStage ? 1 : 0)) * mult;                       // Blue 50K
        } else if (act <= 8) {
            books[1] = (uint64_t)(2 + (rand() % 2)) * mult;
            books[2] = (uint64_t)(1 + (act >= 7 ? 1 : 0)) * mult;
            books[3] = (uint64_t)(1 + (isBossStage ? 1 : 0)) * mult;                       // Purple 200K
        } else {
            books[2] = (uint64_t)(2 + (rand() % 2)) * mult;
            books[3] = (uint64_t)(1 + (act >= 11 ? 1 : 0)) * mult;
            books[4] = (uint64_t)(1 + (isBossStage ? 1 : 0)) * mult;                       // Gold 1M
        }
        for (int b = 0; b < 5; b++) {
            if (diffScale > 1 && books[b] > 0) books[b] *= diffScale;
            heroExpBooks[b] += books[b];
            if (outDroppedBooks) outDroppedBooks[b] = books[b];
        }
    }

    // Exact remaining EXP capacity before next Ascension Gate (20,40,50,60,70,80) or Lv 100 cap
    uint64_t getHeroExpCapUntilGate(UnitType t) const {
        int gi = getGeneralSlotIndex(t);
        if (gi < 0) return 0ULL;
        int lv = getHeroLevel(t);
        int brk = getHeroBreakthroughTier(t);
        if (lv >= MAX_HERO_LEVEL || needsHeroBreakthrough(t)) return 0ULL;
        int gateLv = getHeroBreakthroughGateLevel(brk);
        if (lv >= gateLv) return 0ULL;
        uint64_t sum = 0;
        for (int L = lv; L < gateLv; L++) {
            sum += getHeroExpRequiredFor(L, brk);
        }
        return (sum > heroExp[gi]) ? (sum - heroExp[gi]) : 0ULL;
    }

    // Preview feeding a staged set of 5 EXP Books to a General without mutating state
    void previewFeedExpToHero(UnitType t, const uint64_t stagedBooks[5],
                              int& outTargetLv, uint64_t& outCurExp, uint64_t& outReqExp,
                              uint64_t& outFedExp, uint64_t& outAppliedExp, uint64_t& outExcessExp,
                              uint64_t outRefundBooks[5], bool& outHitsGate) const {
        for (int i = 0; i < 5; i++) if (outRefundBooks) outRefundBooks[i] = 0;
        int gi = getGeneralSlotIndex(t);
        if (gi < 0) {
            outTargetLv = 1; outCurExp = 0; outReqExp = 0;
            outFedExp = 0; outAppliedExp = 0; outExcessExp = 0; outHitsGate = false;
            return;
        }
        outFedExp = 0;
        for (int i = 0; i < 5; i++) outFedExp += stagedBooks[i] * HERO_EXP_BOOK_VALS[i];

        int lv = getHeroLevel(t);
        int brk = getHeroBreakthroughTier(t);
        int gateLv = getHeroBreakthroughGateLevel(brk);
        uint64_t exp = heroExp[gi];
        uint64_t cap = getHeroExpCapUntilGate(t);
        outAppliedExp = std::min(outFedExp, cap);
        outExcessExp = (outFedExp > outAppliedExp) ? (outFedExp - outAppliedExp) : 0ULL;

        exp += outAppliedExp;
        while (lv < gateLv) {
            uint64_t req = getHeroExpRequiredFor(lv, brk);
            if (req == 0 || exp < req) break;
            exp -= req;
            lv++;
        }
        outTargetLv = lv;
        outCurExp = exp;
        outReqExp = (lv >= MAX_HERO_LEVEL) ? 0ULL : getHeroExpRequiredFor(lv, brk);
        outHitsGate = (lv >= MAX_HERO_LEVEL) || (brk < MAX_HERO_BREAKTHROUGH && lv >= gateLv);
        if (outRefundBooks) {
            uint64_t rem = 0;
            decomposeExpToBooks(outExcessExp, outRefundBooks, &rem);
        }
    }

    // Pick optimal EXP books to stage up to targetSteps levels (targetSteps <= 0 => fill to current Ascension Gate / Lv 100)
    void computeAutoStageBooksForHero(UnitType t, int targetSteps, uint64_t outBooks[5]) const {
        for (int i = 0; i < 5; i++) outBooks[i] = 0;
        int gi = getGeneralSlotIndex(t);
        if (gi < 0) return;
        int lv = getHeroLevel(t);
        int brk = getHeroBreakthroughTier(t);
        if (lv >= MAX_HERO_LEVEL || needsHeroBreakthrough(t)) return;

        uint64_t needed = 0;
        if (targetSteps <= 0) {
            needed = getHeroExpCapUntilGate(t);
        } else {
            int gateLv = getHeroBreakthroughGateLevel(brk);
            int endLv = std::min(gateLv, lv + targetSteps);
            uint64_t sum = 0;
            for (int L = lv; L < endLv; L++) sum += getHeroExpRequiredFor(L, brk);
            needed = (sum > heroExp[gi]) ? (sum - heroExp[gi]) : 0ULL;
        }
        if (needed == 0) return;

        uint64_t avail[5];
        for (int i = 0; i < 5; i++) avail[i] = heroExpBooks[i];
        uint64_t rem = needed;
        // Pass 1: fit without overshooting where possible (largest <= rem)
        for (int i = 4; i >= 0; i--) {
            uint64_t want = rem / HERO_EXP_BOOK_VALS[i];
            uint64_t take = std::min(want, avail[i]);
            outBooks[i] += take;
            avail[i] -= take;
            rem -= take * HERO_EXP_BOOK_VALS[i];
        }
        // Pass 2: if exact fit unavailable, add smallest book(s) to clear remaining EXP
        for (int i = 0; i < 5 && rem > 0; i++) {
            while (avail[i] > 0 && rem > 0) {
                outBooks[i]++;
                avail[i]--;
                if (HERO_EXP_BOOK_VALS[i] >= rem) rem = 0;
                else rem -= HERO_EXP_BOOK_VALS[i];
            }
        }
    }

    // Consume minimum books needed to supply at least `neededExp`, returning actual EXP fed
    bool consumeBooksForExp(uint64_t neededExp, uint64_t& outFedExp) {
        outFedExp = 0;
        if (neededExp == 0) return true;
        if (getTotalBookExp() < neededExp) return false;
        uint64_t rem = neededExp;
        for (int i = 4; i >= 0; i--) {
            uint64_t want = rem / HERO_EXP_BOOK_VALS[i];
            uint64_t take = std::min(want, heroExpBooks[i]);
            heroExpBooks[i] -= take;
            uint64_t v = take * HERO_EXP_BOOK_VALS[i];
            outFedExp += v;
            rem -= v;
        }
        for (int i = 0; i < 5 && rem > 0; i++) {
            while (heroExpBooks[i] > 0 && rem > 0) {
                heroExpBooks[i]--;
                uint64_t v = HERO_EXP_BOOK_VALS[i];
                outFedExp += v;
                if (v >= rem) rem = 0;
                else rem -= v;
            }
        }
        return true;
    }

    void getHeroLevelUpCost(UnitType t, int& outCoins, uint64_t& outCrystals) const {
        outCrystals = 0ULL;
        int64_t c = getHeroLevelUpCoinPerLevel(getHeroLevel(t));
        outCoins = static_cast<int>(std::clamp<int64_t>(c, 0LL, 2000000000LL));
    }

    void getHeroBreakthroughFullReq(UnitType t, int& outCoins, uint64_t& outCrystals,
                                    int& outMatId, int& outMatQty, int& outNeneCoreQty) const {
        int nextTier = std::min(MAX_HERO_BREAKTHROUGH, getHeroBreakthroughTier(t) + 1);
        static const int kBrkCoins[16] = {
            20000, 40000, 60000, 80000, 100000, 120000,
            220000, 380000, 620000, 980000, 1500000, 2250000, 3300000, 4800000, 6800000, 9500000
        };
        static const uint64_t kBrkStones[16] = {
            18, 28, 38, 48, 58, 68,
            110, 165, 240, 340, 470, 630, 830, 1080, 1400, 1800
        };
        int idx = std::clamp(nextTier - 1, 0, 15);
        outCrystals = kBrkStones[idx];
        outCoins    = kBrkCoins[idx];
        GetHeroBreakthroughMatReq(nextTier, outMatId, outMatQty);
        outNeneCoreQty = (t == UnitType::HeroChronoTraveler) ? GetNeneBreakthroughChronoCoreReq(nextTier) : 0;
    }

    void getHeroBreakthroughCatalystReq(UnitType t, int& outCatId, int& outCatQty) const {
        int nextTier = std::min(MAX_HERO_BREAKTHROUGH, getHeroBreakthroughTier(t) + 1);
        GetHeroBreakthroughCatalystReq(nextTier, outCatId, outCatQty);
    }

    void getHeroBreakthroughCost(UnitType t, int& outCoins, uint64_t& outCrystals) const {
        int mId = 0, mQty = 0, nQty = 0;
        getHeroBreakthroughFullReq(t, outCoins, outCrystals, mId, mQty, nQty);
    }

    int autoLevelSingleGeneral(int gi) {
        if (gi < 0 || gi >= HERO_SLOT_COUNT) return 0;
        UnitType t = GetGeneralTypeBySlot(gi);
        int gained = 0;
        while (getHeroLevel(t) < MAX_HERO_LEVEL && !needsHeroBreakthrough(t)) {
            uint64_t reqExp = getHeroExpRequired(t);
            if (reqExp == 0 || heroExp[gi] < reqExp) break;
            heroExp[gi] -= reqExp;
            heroLevels[gi] = static_cast<uint16_t>(heroLevels[gi] + 1);
            gained++;
        }
        return gained;
    }

    int applyDirectExpWithBookOverflow(int gi, uint64_t expGain, uint64_t outRefund[5] = nullptr) {
        if (outRefund) { for (int i = 0; i < 5; i++) outRefund[i] = 0; }
        if (gi < 0 || gi >= HERO_SLOT_COUNT || expGain == 0) return 0;
        uint64_t cap = getHeroExpCapUntilGate(GetGeneralTypeBySlot(gi));
        uint64_t applied = std::min(expGain, cap);
        uint64_t excess = (expGain > applied) ? (expGain - applied) : 0ULL;
        heroExp[gi] += applied;
        int lvGained = autoLevelSingleGeneral(gi);
        if (excess > 0) {
            awardExpAsBooks(excess, outRefund);
        }
        return lvGained;
    }

    int awardCampaignExpToGenerals(uint64_t expGain, int& outGeneralsFed, int& outLevelsGained) {
        outGeneralsFed = 0;
        outLevelsGained = 0;
        if (expGain == 0) return 0;
        for (int gi = 0; gi < HERO_SLOT_COUNT; gi++) {
            if (!isGeneralUnlocked(GetGeneralTypeBySlot(gi))) continue;
            outGeneralsFed++;
            outLevelsGained += applyDirectExpWithBookOverflow(gi, expGain);
        }
        if (outGeneralsFed == 0) {
            awardExpAsBooks(expGain);
        }
        saveGame();
        return outLevelsGained;
    }

    // Feed spare bag gear directly to General as EXP fodder (excess past Gate/Lv.300 converts to EXP Books!)
    bool feedGearToHeroExp(UnitType heroType, uint32_t gearUid, uint64_t* outExpGained = nullptr) {
        int gi = getGeneralSlotIndex(heroType);
        if (gi < 0 || !isSupportUnlocked(heroType)) return false;
        for (size_t i = 0; i < gearInventory.size(); i++) {
            if (gearInventory[i].uid == gearUid) {
                uint64_t xp = GetGearFeedExp(gearInventory[i]);
                detachGearUidFromUnits(gearUid);
                applyDirectExpWithBookOverflow(gi, xp);
                gearInventory.erase(gearInventory.begin() + (ptrdiff_t)i);
                if (outExpGained) *outExpGained = xp;
                saveGame();
                return true;
            }
        }
        return false;
    }

    // Feed staged 5-tier EXP Books directly to a Hero; any excess past Breakthrough Gate / Lv.300 converts back to Books!
    bool applyExpBooksToHero(UnitType heroType, const uint64_t stagedBooks[5], int& outLevelsGained, uint64_t outRefundBooks[5]) {
        outLevelsGained = 0;
        for (int i = 0; i < 5; i++) if (outRefundBooks) outRefundBooks[i] = 0;
        int gi = getGeneralSlotIndex(heroType);
        if (gi < 0 || !isSupportUnlocked(heroType)) return false;
        uint64_t totalFed = 0;
        for (int i = 0; i < 5; i++) {
            if (stagedBooks[i] > heroExpBooks[i]) return false;
            totalFed += stagedBooks[i] * HERO_EXP_BOOK_VALS[i];
        }
        if (totalFed == 0) return false;
        int startLv = getHeroLevel(heroType);
        int predLv = startLv;
        uint64_t pCur = 0, pReq = 0, pFed = 0, pApp = 0, pExc = 0;
        uint64_t pRef[5] = {};
        bool pHit = false;
        previewFeedExpToHero(heroType, stagedBooks, predLv, pCur, pReq, pFed, pApp, pExc, pRef, pHit);
        int64_t coinCost = getHeroLevelRangeCoinCost(startLv, predLv);
        if (treasury < coinCost) return false;
        if (coinCost > 0) treasury -= coinCost;
        for (int i = 0; i < 5; i++) heroExpBooks[i] -= stagedBooks[i];
        outLevelsGained = applyDirectExpWithBookOverflow(gi, totalFed, outRefundBooks);
        saveGame();
        return true;
    }

    // Level up Hero directly using owned EXP Books (smallest-needed consumed, excess converted cleanly back to Books!)
    int levelUpHero(UnitType t, int maxSteps = 1) {
        int gi = getGeneralSlotIndex(t);
        if (gi < 0 || maxSteps <= 0 || !isSupportUnlocked(t)) return 0;
        int gained = 0;
        for (int s = 0; s < maxSteps; s++) {
            int lv = getHeroLevel(t);
            if (lv >= MAX_HERO_LEVEL || needsHeroBreakthrough(t)) break;
            int64_t stepCoins = getHeroLevelUpCoinPerLevel(lv);
            if (treasury < stepCoins) break;
            uint64_t reqExp = getHeroExpRequired(t);
            if (heroExp[gi] < reqExp) {
                uint64_t shortage = reqExp - heroExp[gi];
                uint64_t fed = 0;
                if (!consumeBooksForExp(shortage, fed)) break;
                heroExp[gi] += shortage;
                if (fed > shortage) {
                    awardExpAsBooks(fed - shortage);
                }
            }
            if (stepCoins > 0) treasury -= stepCoins;
            heroExp[gi] -= reqExp;
            heroLevels[gi] = static_cast<uint16_t>(lv + 1);
            gained++;
        }
        if (gained > 0) {
            recordDailyUpgrade();
            saveGame();
        }
        return gained;
    }

    bool breakthroughHero(UnitType t) {
        int gi = getGeneralSlotIndex(t);
        if (gi < 0 || !isSupportUnlocked(t) || !needsHeroBreakthrough(t)) return false;
        int reqCoins = 0, matId = 0, matQty = 0, neneCoreQty = 0, catId = -1, catQty = 0;
        uint64_t reqCry = 0;
        getHeroBreakthroughFullReq(t, reqCoins, reqCry, matId, matQty, neneCoreQty);
        getHeroBreakthroughCatalystReq(t, catId, catQty);
        if (treasury < reqCoins || heroEnhCrystals < reqCry) return false;
        if (matId < 0 || matId >= CRAFT_MAT_COUNT || materialBag[matId] < (uint64_t)matQty) return false;
        if (catQty > 0 && (catId < 0 || catId >= CRAFT_MAT_COUNT || materialBag[catId] < (uint64_t)catQty)) return false;
        if (neneCoreQty > 0 && materialBag[Mat_ChronoCore] < (uint64_t)neneCoreQty) return false;
        treasury -= reqCoins;
        heroEnhCrystals -= reqCry;
        materialBag[matId] -= (uint64_t)matQty;
        if (catQty > 0 && catId >= 0) materialBag[catId] -= (uint64_t)catQty;
        if (neneCoreQty > 0) materialBag[Mat_ChronoCore] -= (uint64_t)neneCoreQty;
        heroBreakthroughTier[gi] = static_cast<uint8_t>(std::min(MAX_HERO_BREAKTHROUGH, (int)heroBreakthroughTier[gi] + 1));
        recordDailyUpgrade();
        saveGame();
        return true;
    }

    // Fixed Signature Sub-Stat per General scaling automatically on EVEN Breakthrough tiers (2, 4, 6, 8, 10, 12, 14, 16)
    struct HeroEvenBreakthroughBonus {
        const char* statName = "";
        const char* perStepLabel = "";
        const char* totalLabel = "";
        int evenSteps = 0;          // brkTier / 2 (0..8)
        int nextEvenTier = 2;       // Next even breakthrough (2..16, or 16 if maxed)
        float healBonus = 0.0f;     // Outgoing Heal+ (Xuan Yu, Yume)
        float armorFlat = 0.0f;     // Flat Defense/Armor (Galahad)
        float skillDmgBonus = 0.0f; // Resonance Skill DMG+ (Zephyr)
        float critRate = 0.0f;      // Crit Rate+ (Lyra)
        float dmgReduce = 0.0f;     // Damage Reduction+ (Grim)
        float burstDmgBonus = 0.0f; // Liberation Burst DMG+ (Lord Dave)
        float critDmg = 0.0f;       // Crit DMG+ (Chrono Nene)
    };

    static HeroEvenBreakthroughBonus ComputeEvenBreakthroughBonusFor(UnitType t, int brkTier) {
        HeroEvenBreakthroughBonus b{};
        int clampedBrk = std::clamp(brkTier, 0, MAX_HERO_BREAKTHROUGH);
        b.evenSteps = clampedBrk / 2;
        b.nextEvenTier = std::min(MAX_HERO_BREAKTHROUGH, ((clampedBrk / 2) + 1) * 2);

        auto fmtPct = [](float pctVal, char* buf, size_t cap) {
            std::snprintf(buf, cap, "+%.1f%%", pctVal * 100.0f);
        };
        static char s_totalBuf[HERO_SLOT_COUNT][32];
        int slot = std::clamp(getGeneralSlotIndex(t), 0, HERO_SLOT_COUNT - 1);

        switch (t) {
            case UnitType::HeroEmpressXuanYu:
                b.statName = "OUTGOING HEAL+";
                b.perStepLabel = "+6.0%/Even Asc";
                b.healBonus = (float)b.evenSteps * 0.060f;
                fmtPct(b.healBonus, s_totalBuf[slot], 32);
                b.totalLabel = s_totalBuf[slot];
                break;
            case UnitType::HeroSirGalahad:
                b.statName = "DEFENSE / ARMOR";
                b.perStepLabel = "+35 ARM/Even Asc";
                b.armorFlat = (float)b.evenSteps * 35.0f;
                std::snprintf(s_totalBuf[slot], 32, "+%d ARM", (int)std::lround(b.armorFlat));
                b.totalLabel = s_totalBuf[slot];
                break;
            case UnitType::HeroLadyZephyr:
                b.statName = "SKILL [E] DMG+";
                b.perStepLabel = "+7.0%/Even Asc";
                b.skillDmgBonus = (float)b.evenSteps * 0.070f;
                fmtPct(b.skillDmgBonus, s_totalBuf[slot], 32);
                b.totalLabel = s_totalBuf[slot];
                break;
            case UnitType::HeroCaptainLyra:
                b.statName = "CRIT RATE+";
                b.perStepLabel = "+3.5%/Even Asc";
                b.critRate = (float)b.evenSteps * 0.035f;
                fmtPct(b.critRate, s_totalBuf[slot], 32);
                b.totalLabel = s_totalBuf[slot];
                break;
            case UnitType::HeroGrimIronbeard:
                b.statName = "DMG REDUCE+";
                b.perStepLabel = "+3.0%/Even Asc";
                b.dmgReduce = (float)b.evenSteps * 0.030f;
                fmtPct(b.dmgReduce, s_totalBuf[slot], 32);
                b.totalLabel = s_totalBuf[slot];
                break;
            case UnitType::HeroLordDave:
                b.statName = "BURST [Q] DMG+";
                b.perStepLabel = "+8.0%/Even Asc";
                b.burstDmgBonus = (float)b.evenSteps * 0.080f;
                fmtPct(b.burstDmgBonus, s_totalBuf[slot], 32);
                b.totalLabel = s_totalBuf[slot];
                break;
            case UnitType::HeroChronoTraveler:
                b.statName = "CRIT DMG+";
                b.perStepLabel = "+20.0%/Even Asc";
                b.critDmg = (float)b.evenSteps * 0.200f;
                fmtPct(b.critDmg, s_totalBuf[slot], 32);
                b.totalLabel = s_totalBuf[slot];
                break;
            case UnitType::HeroYume:
                b.statName = "OUTGOING HEAL+";
                b.perStepLabel = "+8.5%/Even Asc";
                b.healBonus = (float)b.evenSteps * 0.085f;
                fmtPct(b.healBonus, s_totalBuf[slot], 32);
                b.totalLabel = s_totalBuf[slot];
                break;
            default:
                if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(t)) {
                    if (osp->roleCat == UnitRoleCat::Support) {
                        b.statName = "OUTGOING HEAL+";
                        b.perStepLabel = "+7.0%/Even Asc";
                        b.healBonus = (float)b.evenSteps * 0.070f;
                        fmtPct(b.healBonus, s_totalBuf[slot], 32);
                    } else if (osp->roleCat == UnitRoleCat::Tank) {
                        b.statName = "DEFENSE / ARMOR";
                        b.perStepLabel = "+35 ARM/Even Asc";
                        b.armorFlat = (float)b.evenSteps * 35.0f;
                        std::snprintf(s_totalBuf[slot], 32, "+%d ARM", (int)std::lround(b.armorFlat));
                    } else if (osp->roleCat == UnitRoleCat::Control) {
                        b.statName = "SKILL [E] DMG+";
                        b.perStepLabel = "+7.0%/Even Asc";
                        b.skillDmgBonus = (float)b.evenSteps * 0.070f;
                        fmtPct(b.skillDmgBonus, s_totalBuf[slot], 32);
                    } else if (osp->roleCat == UnitRoleCat::SubDps) {
                        b.statName = "CRIT RATE+";
                        b.perStepLabel = "+3.5%/Even Asc";
                        b.critRate = (float)b.evenSteps * 0.035f;
                        fmtPct(b.critRate, s_totalBuf[slot], 32);
                    } else {
                        b.statName = "CRIT DMG+";
                        b.perStepLabel = "+16.0%/Even Asc";
                        b.critDmg = (float)b.evenSteps * 0.160f;
                        fmtPct(b.critDmg, s_totalBuf[slot], 32);
                    }
                    b.totalLabel = s_totalBuf[slot];
                    break;
                }
                b.statName = "SUB-STAT";
                b.perStepLabel = "-";
                b.totalLabel = "+0";
                break;
        }
        return b;
    }

    HeroEvenBreakthroughBonus getHeroEvenBreakthroughBonus(UnitType t) const {
        return ComputeEvenBreakthroughBonusFor(t, getHeroBreakthroughTier(t));
    }

    static int getNeneCritMilestoneCount(int lv, int brkTier) {
        (void)lv;
        return std::clamp(brkTier, 0, MAX_HERO_BREAKTHROUGH) / 2;
    }

    // Authentic Action-RPG Lv 1..300 & 16-Ascension Stat Growth (~3.85x HP at Lv.100, up to ~11.2x HP / ~9.6x ATK at Lv.300 Asc.16)
    void getHeroStatScale(UnitType t, float& outHpMult, float& outDmgMult, float& outNeneCritDmgBonus) const {
        int lv = getHeroLevel(t);
        int brk = getHeroBreakthroughTier(t);
        int lowLv = std::min(lv, 100);
        int hiLv  = std::max(0, lv - 100);
        int lowBrk = std::min(brk, 6);
        int hiBrk  = std::max(0, brk - 6);
        outHpMult  = 1.0f + (float)(lowLv - 1) * 0.020f + (float)lowBrk * 0.145f
                          + (float)hiLv * 0.028f + (float)hiBrk * 0.240f;
        outDmgMult = 1.0f + (float)(lowLv - 1) * 0.017f + (float)lowBrk * 0.120f
                          + (float)hiLv * 0.024f + (float)hiBrk * 0.210f;
        outNeneCritDmgBonus = (t == UnitType::HeroChronoTraveler)
            ? getHeroEvenBreakthroughBonus(t).critDmg
            : 0.0f;
    }

    // =========================================================================
    // DUPLICATE GENERAL TALENT SYSTEM (T1..T6) & 100-ROLL GENERAL RECRUIT
    // =========================================================================
    struct HeroTalentDesc {
        const char* name;
        const char* summary;
    };

    static HeroTalentDesc GetHeroTalentDesc(UnitType gen, int tier /*1..6*/) {
        int ti = std::clamp(tier, 1, 6);
        if (gen == UnitType::HeroYume) {
            static const HeroTalentDesc kYume[6] = {
                { "T1: GENTLE WARMTH",       "+18% Max HP & +25% Outgoing Healing Power (Keeps Direct DMG Tiny)" },
                { "T2: BESTIE CADENCE",      "-10% All Skill Cooldowns, +10% Move & +10% Cast Speed" },
                { "T3: PETAL MEND+",         "Skill 1 & Skill 2 Resonance Power +18% & Heal Output Boosted" },
                { "T4: SHARED HEARTBEAT",    "Dream Blossom Aura & Petal Mend grant extra +15% Team DMG Buff" },
                { "T5: SANCTUARY HYMN+",     "Ultimate Lullaby Sanctuary Power +22% (Huge Team Heal + Overdrive)" },
                { "T6: ETERNAL DREAM BOND",  "+25% Max HP, +35% Heal, +15% Crit Rate & Lullaby grants +35% DMG + -3s Nene CD" }
            };
            return kYume[ti - 1];
        }
        if (gen == UnitType::HeroChronoTraveler) {
            static const HeroTalentDesc kNene[6] = {
                { "T1: PARADOX SLEEVE",      "+12% Max HP, +12% ATK & +18% Crit Damage" },
                { "T2: CLOCKWORK TEMPO",     "-10% Skill Cooldowns, +10% Move Speed & +10% Attack Speed" },
                { "T3: SPATIAL RIFT+",       "Skill 1 & Skill 2 Resonance +18% & Basic Attack +14%" },
                { "T4: CHRONO HARMONY",      "+20% Outgoing Heal & +15% Elemental/Skill Damage" },
                { "T5: HORIZON APEX+",       "Ultimate Paradox Horizon Liberation Power +22%" },
                { "T6: SOVEREIGN ETERNITY",  "+25% Max HP, +25% Burst DMG & +15% Critical Rate" }
            };
            return kNene[ti - 1];
        }
        static const HeroTalentDesc kGen[6] = {
            { "T1: AWAKENED SIGIL",      "+12% Max HP & +12% Attack Power" },
            { "T2: SWIFT COMMAND",       "-10% All Skill Cooldowns, +10% Move & +10% Attack Speed" },
            { "T3: MARTIAL MASTERY+",    "Skill 1 & Skill 2 Resonance Power +18% & Basic +14%" },
            { "T4: SANCTUM BLESSING",    "+20% Outgoing Heal & +15% Active Skill Damage" },
            { "T5: SUPREME LIBERATION+", "Skill 3 Ultimate Liberation Power +22%" },
            { "T6: CROWNED LEGEND",      "+25% Max HP, +25% Ultimate Burst DMG & +15% Critical Rate" }
        };
        return kGen[ti - 1];
    }

    int getHeroTalentLevel(UnitType t) const {
        int gi = getGeneralSlotIndex(t);
        return (gi >= 0) ? std::clamp<int>(heroTalentLevel[gi], 0, 6) : 0;
    }

    int getHeroTalentSeals(UnitType t) const {
        int gi = getGeneralSlotIndex(t);
        return (gi >= 0) ? (int)heroTalentSeals[gi] : 0;
    }

    bool canActivateHeroTalent(UnitType t) const {
        int gi = getGeneralSlotIndex(t);
        if (gi < 0 || !isGeneralUnlocked(t)) return false;
        return heroTalentLevel[gi] < 6 && heroTalentSeals[gi] >= 1;
    }

    bool activateHeroTalent(UnitType t, std::string& outMsg) {
        int gi = getGeneralSlotIndex(t);
        if (gi < 0) { outMsg = "INVALID GENERAL!"; return false; }
        if (!isGeneralUnlocked(t)) { outMsg = "UNLOCK GENERAL FIRST!"; return false; }
        if (heroTalentLevel[gi] >= 6) { outMsg = "TALENT T6 ALREADY MAXED!"; return false; }
        if (heroTalentSeals[gi] < 1) { outMsg = "NEED 1 TALENT SEAL FROM DUPLICATE RECRUIT!"; return false; }
        heroTalentSeals[gi]--;
        heroTalentLevel[gi]++;
        HeroTalentDesc desc = GetHeroTalentDesc(t, heroTalentLevel[gi]);
        outMsg = "ACTIVATED " + std::string(desc.name) + "!";
        saveGame();
        return true;
    }

    struct DualBannerDef {
        const char* title;
        const char* subtitle;
        UnitType featuredA;
        UnitType featuredB;
        Color4 themeCol;
    };

    static const DualBannerDef& GetDualBannerDef(int idx) {
        static const DualBannerDef kBanners[DUAL_BANNER_COUNT] = {
            { "IMPERIAL SOVEREIGNS",  "Empress Xuan Yu & Lord Aldric",     UnitType::HeroEmpressXuanYu,  UnitType::HeroLordDave,      Color4(1.00f, 0.72f, 0.28f) },
            { "AEGIS & GLACIER",      "Sir Galahad & Lady Zephyr",         UnitType::HeroSirGalahad,     UnitType::HeroLadyZephyr,    Color4(0.45f, 0.90f, 1.00f) },
            { "TEMPEST & EARTHFORGE", "Captain Lyra & Grim Ironbeard",     UnitType::HeroCaptainLyra,    UnitType::HeroGrimIronbeard, Color4(0.38f, 0.96f, 0.74f) },
            { "CHRONO BLOSSOM",       "Chrono Nene & Bestie Yume",         UnitType::HeroChronoTraveler, UnitType::HeroYume,          Color4(0.98f, 0.56f, 0.84f) }
        };
        return kBanners[std::clamp(idx, 0, DUAL_BANNER_COUNT - 1)];
    }

    struct RecruitRollResult {
        UnitType unitType = UnitType::Knight;
        bool isGeneral = false;
        bool isWeapon = false;
        bool isNewUnlock = false;
        bool isTalentSeal = false;
        bool isMaxOverflow = false;
        bool isOffBanner = false;
        uint8_t weaponKind = 0;
        uint8_t gearRarity = 0;
        uint32_t gearUid = 0;
        int rarityTier = 3; // 3=Blue Weapon, 4=Purple Weapon, 5=Gold General / Signature Weapon (0.5%)
        int bonusCoins = 0;
        int bonusStones = 0;
        std::string label;
        std::string subLabel;
    };

    static const char* GetGeneralSignatureWeaponName(UnitType gen) {
        if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(gen)) {
            return osp->sigWeaponName;
        }
        switch (gen) {
            case UnitType::HeroEmpressXuanYu:  return "Imperial Jade Grimoire";
            case UnitType::HeroSirGalahad:     return "Dawnbreaker Bastion Blade";
            case UnitType::HeroLadyZephyr:     return "Frostwoven Starlight Staff";
            case UnitType::HeroCaptainLyra:    return "Valkyrie Skywind Longbow";
            case UnitType::HeroGrimIronbeard:  return "Runeforge Titan Cleaver";
            case UnitType::HeroLordDave:       return "Sovereign Sunfire Greatsword";
            case UnitType::HeroChronoTraveler: return "Paradox Chronal Edge";
            case UnitType::HeroYume:           return "Dreamblossom Nocturne Staff";
            default:                           return "Royal Signature Armament";
        }
    }

    GearItem mintBannerWeapon(UnitType focusGen, int tier, std::string& outName, std::string& outSub) {
        int chestTier = (tier >= 5) ? 4 : ((tier == 4) ? 2 : 0);
        bool dummyPity = false;
        GearItem g = RollSingleGachaGear(chestTier, gearNextUid++, nullptr, &dummyPity, static_cast<int>(GearSlot::Weapon));
        if (gearNextUid == 0) gearNextUid = 1;
        g.slot = static_cast<uint8_t>(GearSlot::Weapon);
        GearWeaponKind focWk = GetUnitRequiredWeaponKind(focusGen);
        if (tier >= 5 || (rand() % 100) < 55) {
            g.weaponKind = static_cast<uint8_t>(focWk);
        } else {
            g.weaponKind = static_cast<uint8_t>(rand() % 5);
        }
        if (tier >= 5) {
            g.rarity = static_cast<uint8_t>(GearRarity::SSRPlus);
            g.gearFlags |= GEAR_FLAG_SIGNATURE;
            g.setId = 6;
            if (focusGen == UnitType::HeroYume) {
                g.mainType = static_cast<uint8_t>(GearStatType::HpPct);
                g.mainVal = 26.0f;
            } else {
                g.mainType = static_cast<uint8_t>(GearStatType::DmgPct);
                g.mainVal = 22.0f;
            }
            outName = GetGeneralSignatureWeaponName(focusGen);
            outSub = std::string(GetGearWeaponKindName(g.weaponKind)) + " | " +
                     ((g.mainType == static_cast<uint8_t>(GearStatType::HpPct)) ? "HP +26.0%" : "ATK +22.0%");
        } else if (tier == 4) {
            g.rarity = static_cast<uint8_t>(GearRarity::Epic);
            outName = std::string("Royal ") + GetGearWeaponKindName(g.weaponKind);
            outSub = "4* WEAPON [" + std::string(GetGearWeaponKindName(g.weaponKind)) + "]";
        } else {
            g.rarity = static_cast<uint8_t>(GearRarity::Elite);
            outName = std::string("Vanguard ") + GetGearWeaponKindName(g.weaponKind);
            outSub = "3* WEAPON [" + std::string(GetGearWeaponKindName(g.weaponKind)) + "]";
        }
        if (gearInventory.size() < MAX_GEAR_INVENTORY) {
            gearInventory.push_back(g);
        }
        totalWeaponsPulled++;
        return g;
    }

    RecruitRollResult resolveGeneralPullOutcome(UnitType gType, bool isOffBannerRoll = false) {
        RecruitRollResult r{};
        r.unitType = gType;
        r.isGeneral = true;
        r.isOffBanner = isOffBannerRoll;
        r.rarityTier = 5;
        r.label = GetMentorGeneralShortName(gType);
        int gi = getGeneralSlotIndex(gType);
        if (!isGeneralUnlocked(gType)) {
            unlockGeneral(gType);
            setTroopPurchased(gType);
            r.isNewUnlock = true;
            r.subLabel = isOffBannerRoll ? "OFF-BANNER 5* UNLOCKED!" : "RATE-UP 5* UNLOCKED!";
        } else if (gi >= 0 && ((int)heroTalentLevel[gi] + (int)heroTalentSeals[gi]) < 6) {
            heroTalentSeals[gi]++;
            r.isTalentSeal = true;
            r.subLabel = isOffBannerRoll ? "OFF-BANNER -> +1 SEAL" : "RATE-UP -> +1 TALENT SEAL";
        } else {
            r.isMaxOverflow = true;
            r.bonusStones = 30;
            astralStones += 160ULL;
            heroEnhCrystals += 30;
            r.subLabel = "T6 MAXED -> +160 ASTRAL & +30 ENH";
        }
        return r;
    }

    bool performCharacterRecruit(int count, std::vector<RecruitRollResult>& outResults, int& outTicketsEarned, std::string& outMsg) {
        outResults.clear();
        outTicketsEarned = 0;
        if (count != 1 && count != 10) { outMsg = "INVALID ROLL COUNT!"; return false; }
        int passUse = std::min<int>(count, (int)recruitPasses);
        int paidRolls = count - passUse;
        uint64_t stoneCost = (uint64_t)paidRolls * RECRUIT_SINGLE_STONE_COST;
        if (astralStones < stoneCost) {
            outMsg = "NEED " + std::to_string(stoneCost) + " ASTRAL STONES (DAILY QUESTS & ACHIEVEMENTS)!";
            return false;
        }
        recruitPasses -= (uint32_t)passUse;
        astralStones -= stoneCost;
        syncDailyQuestRollover();

        const DualBannerDef& ban = GetDualBannerDef(activeDualBannerIdx);

        for (int i = 0; i < count; i++) {
            charBannerPity++;
            int roll = rand() % 1000; // 0..999 (0.5% Gold -> roll < 5)
            RecruitRollResult res{};
            if (roll < RECRUIT_GOLD_RATE_PER_1000 || charBannerPity >= RECRUIT_CHAR_HARD_PITY) {
                charBannerPity = 0;
                bool winRateUp = charBannerGuaranteedUp || ((rand() % 2) == 0);
                UnitType gType = ban.featuredA;
                bool offBan = false;
                if (winRateUp) {
                    gType = ((rand() % 2) == 0) ? ban.featuredA : ban.featuredB;
                    charBannerGuaranteedUp = false;
                } else {
                    gType = GetGeneralTypeBySlot(FEATURED_GENERAL_COUNT + (rand() % OFFBANNER_GENERAL_COUNT));
                    charBannerGuaranteedUp = true;
                    offBan = true;
                }
                res = resolveGeneralPullOutcome(gType, offBan);
            } else {
                // 3* (90.0%) and 4* (9.5%) drops on Character Banner are strictly Weapons Only -> Backpack!
                int tier = (roll < 100) ? 4 : 3;
                UnitType wRef = ((i % 2) == 0) ? ban.featuredA : ban.featuredB;
                res.unitType = wRef;
                res.isWeapon = true;
                res.isGeneral = false;
                res.rarityTier = tier;
                GearItem minted = mintBannerWeapon(wRef, tier, res.label, res.subLabel);
                res.weaponKind = minted.weaponKind;
                res.gearRarity = minted.rarity;
                res.gearUid = minted.uid;
            }
            outResults.push_back(res);

            dailyRecruitRolls++;
            recruitRollCount++;
            recruitTotalRolls++;
            if (recruitRollCount >= RECRUIT_TICKET_THRESHOLD) {
                recruitRollCount -= RECRUIT_TICKET_THRESHOLD;
                generalRecruitTickets++;
                outTicketsEarned++;
            }
        }
        outMsg = (outTicketsEarned > 0)
            ? ("CHARACTER BANNER COMPLETE! +" + std::to_string(outTicketsEarned) + " GEN TICKET!")
            : ("CHAR BANNER x" + std::to_string(count) + " DONE! (PITY " + std::to_string(charBannerPity) + "/90)");
        saveGame();
        return true;
    }

    bool performWeaponRecruit(int count, std::vector<RecruitRollResult>& outResults, int& outTicketsEarned, std::string& outMsg) {
        outResults.clear();
        outTicketsEarned = 0;
        if (count != 1 && count != 10) { outMsg = "INVALID ROLL COUNT!"; return false; }
        int passUse = std::min<int>(count, (int)recruitPasses);
        int paidRolls = count - passUse;
        uint64_t stoneCost = (uint64_t)paidRolls * RECRUIT_SINGLE_STONE_COST;
        if (astralStones < stoneCost) {
            outMsg = "NEED " + std::to_string(stoneCost) + " ASTRAL STONES (DAILY QUESTS & ACHIEVEMENTS)!";
            return false;
        }
        recruitPasses -= (uint32_t)passUse;
        astralStones -= stoneCost;
        syncDailyQuestRollover();

        int fIdx = std::clamp<int>(recruitFocusGeneralIdx, 0, MENTOR_GENERAL_COUNT - 1);
        UnitType focusGen = GetMentorGeneralByIndex(fIdx);
        for (int i = 0; i < count; i++) {
            weaponBannerPity++;
            int roll = rand() % 1000; // 0.5% Gold -> roll < 5
            int tier = 3;
            if (roll < RECRUIT_GOLD_RATE_PER_1000 || weaponBannerPity >= RECRUIT_WEAPON_HARD_PITY) {
                weaponBannerPity = 0;
                tier = 5;
            } else if (roll < 100) {
                tier = 4;
            }
            RecruitRollResult res{};
            res.unitType = focusGen;
            res.isWeapon = true;
            res.rarityTier = tier;
            GearItem minted = mintBannerWeapon(focusGen, tier, res.label, res.subLabel);
            res.weaponKind = minted.weaponKind;
            res.gearRarity = minted.rarity;
            res.gearUid = minted.uid;
            res.isNewUnlock = (tier >= 5);
            outResults.push_back(res);

            dailyRecruitRolls++;
            recruitRollCount++;
            recruitTotalRolls++;
            if (recruitRollCount >= RECRUIT_TICKET_THRESHOLD) {
                recruitRollCount -= RECRUIT_TICKET_THRESHOLD;
                generalRecruitTickets++;
                outTicketsEarned++;
            }
        }
        outMsg = (outTicketsEarned > 0)
            ? ("WEAPON BANNER COMPLETE! +" + std::to_string(outTicketsEarned) + " GEN TICKET!")
            : ("WEAPON BANNER x" + std::to_string(count) + " DONE! (PITY " + std::to_string(weaponBannerPity) + "/80)");
        saveGame();
        return true;
    }

    bool performGeneralTicketRecruit(int count, std::vector<RecruitRollResult>& outResults, std::string& outMsg) {
        outResults.clear();
        if (count != 1 && count != 10) { outMsg = "INVALID TICKET COUNT!"; return false; }
        if (generalRecruitTickets < (uint32_t)count) {
            outMsg = "NEED " + std::to_string(count) + " GENERAL TICKETS (ROLL 100 CHARACTERS PER TICKET)!";
            return false;
        }
        generalRecruitTickets -= (uint32_t)count;
        const DualBannerDef& ban = GetDualBannerDef(activeDualBannerIdx);
        for (int i = 0; i < count; i++) {
            UnitType gType = ((rand() % 2) == 0) ? ban.featuredA : ban.featuredB;
            outResults.push_back(resolveGeneralPullOutcome(gType, false));
        }
        outMsg = "GENERAL TICKET x" + std::to_string(count) + " RECRUITED!";
        saveGame();
        return true;
    }

    EquippedGearTotals computeEquippedGearBonus(UnitType t) const {
        EquippedGearTotals tot{};
        if (IsWuVillageUnit(t)) return tot;
        int uIdx = static_cast<int>(t);
        if (uIdx < 0 || uIdx >= UNIT_SLOT_CAP) return tot;

        int setCounts[7] = { 0, 0, 0, 0, 0, 0, 0 };
        auto addStat = [&](uint8_t st, float val) {
            switch (static_cast<GearStatType>(st)) {
                case GearStatType::HpFlat:     tot.hpFlat      += val; break;
                case GearStatType::HpPct:      tot.hpPct       += val * 0.01f; break;
                case GearStatType::DmgFlat:    tot.dmgFlat     += val; break;
                case GearStatType::DmgPct:     tot.dmgPct      += val * 0.01f; break;
                case GearStatType::ArmorFlat:  tot.armorFlat   += val; break;
                case GearStatType::AtkSpdPct:  tot.atkSpdPct   += val * 0.01f; break;
                case GearStatType::MoveSpdPct: tot.moveSpdPct  += val * 0.01f; break;
                case GearStatType::CritPct:    tot.critPct     += val * 0.01f; break;
                case GearStatType::HpRegen:    tot.hpRegenFlat += val; break;
                case GearStatType::CritDmgPct: tot.critDmgPct  += val * 0.01f; break;
                default: break;
            }
        };

        for (int s = 0; s < 6; s++) {
            const GearItem* g = findGearByUid(equippedGearIds[uIdx][s]);
            if (!g) continue;
            addStat(g->mainType, GetGearEnhanceMainVal(*g));
            for (int k = 0; k < 5; k++) {
                addStat(g->subTypes[k], GetGearEnhanceSubVal(*g, k));
            }
            if (g->rarity >= static_cast<uint8_t>(GearRarity::Green) && g->setId >= 1 && g->setId <= 6) {
                setCounts[g->setId]++;
            }
        }

        for (int sid = 1; sid <= 6; sid++) {
            int cnt = setCounts[sid];
            if (cnt >= 2) {
                tot.activeSetCount++;
                if (cnt > tot.bestSetPieces) {
                    tot.bestSetPieces = cnt;
                    tot.bestSetId = sid;
                }
                if (cnt >= 4) {
                    tot.hpPct += 0.22f;
                    tot.dmgPct += 0.18f;
                    tot.armorFlat += 42.0f;
                    tot.atkSpdPct += 0.08f;
                    tot.critPct += 0.06f;
                    tot.critDmgPct += 0.12f;
                    tot.hpRegenFlat += 24.0f;
                    tot.dmgReducePct += 0.05f;
                } else {
                    tot.hpPct += 0.10f;
                    tot.dmgPct += 0.08f;
                    tot.armorFlat += 18.0f;
                    tot.hpRegenFlat += 10.0f;
                }
            }
        }
        // Anti-Powercreep Clamps (accommodates +20 enhanced gear without absurd runaway)
        tot.hpFlat       = std::min(560.0f, tot.hpFlat);
        tot.hpPct        = std::min(0.75f,  tot.hpPct);
        tot.dmgFlat      = std::min(125.0f, tot.dmgFlat);
        tot.dmgPct       = std::min(0.65f,  tot.dmgPct);
        tot.armorFlat    = std::min(200.0f, tot.armorFlat);
        tot.atkSpdPct    = std::min(0.36f,  tot.atkSpdPct);
        tot.moveSpdPct   = std::min(0.32f,  tot.moveSpdPct);
        tot.critPct      = std::min(0.50f,  tot.critPct);
        tot.hpRegenFlat  = std::min(420.0f, tot.hpRegenFlat);
        tot.critDmgPct   = std::min(1.30f,  tot.critDmgPct);
        tot.dmgReducePct = std::min(0.18f,  tot.dmgReducePct);
        return tot;
    }

    int getDifficultyProgressStage(GameDifficulty d) const {
        int idx = std::clamp(static_cast<int>(d), 0, 4);
        return std::clamp(maxUnlockedStageByDiff[idx], 0, TOTAL_CAMPAIGN_STAGES - 1);
    }

    void syncStageProgressUnlocks() {
        for (int i = 0; i < 5; i++) {
            if (maxUnlockedStageByDiff[i] > maxUnlockedStage) {
                maxUnlockedStage = maxUnlockedStageByDiff[i];
            }
        }
        static const UnitType kStoryGens[7] = {
            UnitType::HeroEmpressXuanYu, UnitType::HeroSirGalahad, UnitType::HeroLadyZephyr,
            UnitType::HeroCaptainLyra, UnitType::HeroGrimIronbeard, UnitType::HeroLordDave,
            UnitType::HeroYume
        };
        for (UnitType g : kStoryGens) {
            if ((maxUnlockedStage + 1) >= getTroopUnlockStage(g)) {
                unlockGeneral(g);
            }
        }
    }

    bool isPart1Unlocked() const {
        return part0Cleared1220 || part1ClearedMask != 0u || part1MaxUnlocked > 0;
    }

    bool isPart1StageCleared(int idx) const {
        return idx >= 0 && idx < PART1_STAGE_COUNT && ((part1ClearedMask & (1u << idx)) != 0u);
    }

    void recordPart1StageClear(int p1Idx) {
        int idx = std::clamp(p1Idx, 0, PART1_STAGE_COUNT - 1);
        part0Cleared1220 = true;
        bool firstClear = ((part1ClearedMask & (1u << idx)) == 0u);
        const Part1StageSpec& sp = GetPart1StageSpec(idx);
        int64_t coinRw = firstClear ? (int64_t)sp.coinReward : (int64_t)std::max(50000, (sp.coinReward * 3) / 10);
        addCoins(coinRw);
        if (firstClear) {
            astralStones += (int64_t)sp.stoneReward;
            part1ClearedMask |= (1u << idx);
        }
        part1MaxUnlocked = std::max(part1MaxUnlocked, std::min(PART1_STAGE_COUNT - 1, idx + 1));
    }

    void advanceStageProgress(int clearedStage1Based, GameDifficulty d) {
        int diffIdx = std::clamp(static_cast<int>(d), 0, 4);
        int nextFrontier = std::clamp(clearedStage1Based, 0, TOTAL_CAMPAIGN_STAGES - 1);
        if (nextFrontier > maxUnlockedStageByDiff[diffIdx]) {
            maxUnlockedStageByDiff[diffIdx] = nextFrontier;
        }
        if (nextFrontier > maxUnlockedStage) {
            maxUnlockedStage = nextFrontier;
        }
        if (clearedStage1Based >= TOTAL_CAMPAIGN_STAGES) {
            part0Cleared1220 = true;
        }
        if (clearedStage1Based >= 10 && clearedStage1Based <= 100 && (clearedStage1Based % 10) == 0) {
            ultimateMilestonesMask |= (1u << ((clearedStage1Based / 10) - 1));
        }
        syncStageProgressUnlocks();
    }

    static UnitType getStageMasteryUnit(int stage1Based) {
        StageRewardInfo info = GetStageRewardInfo(stage1Based);
        if (info.kind != StageRewardKind::ShopItem) {
            return info.unitType;
        }
        static const UnitType kMilestoneMasteryPool[24] = {
            UnitType::Knight, UnitType::HeavyKnight, UnitType::IceMage, UnitType::Pyromancer,
            UnitType::Paladin, UnitType::StandardBearer, UnitType::Cannonball, UnitType::MountedKnight,
            UnitType::Assassin, UnitType::SkyRider, UnitType::Crossbowman, UnitType::Halberdier,
            UnitType::TempestMage, UnitType::Shieldbreaker, UnitType::SunCleric, UnitType::Ballista,
            UnitType::SentinelWarden, UnitType::Valkyrie, UnitType::HeroEmpressXuanYu, UnitType::HeroLordDave,
            UnitType::GoldCaravan, UnitType::ArcaneAirship, UnitType::TreasuryMint, UnitType::ColossusCyclops
        };
        int mIdx = ((stage1Based / 5) - 1) % 24;
        if (mIdx < 0) mIdx = 0;
        return kMilestoneMasteryPool[mIdx];
    }

    int countUnitMasteryBuffs(UnitType t) const {
        int c = 0;
        for (int b = 0; b < 4; b++) {
            if (hasUnitBuff(t, b)) c++;
        }
        return c;
    }

    bool hasAllFourMasteryBuffs(UnitType t) const {
        return countUnitMasteryBuffs(t) == 4;
    }

    int getStageMasteryBuffBitMask(int stage1Based) const {
        UnitType u = getStageMasteryUnit(stage1Based);
        int mask = 0;
        for (int b = 0; b < 4; b++) {
            if (hasUnitBuff(u, b)) mask |= (1 << b);
        }
        return mask;
    }

    int getTotalMasteryBuffsEarned() const {
        int total = 0;
        for (int b = 0; b < 4; b++) {
            for (int w = 0; w < (UNIT_SLOT_CAP / 64); w++) {
                uint64_t v = unitDiffMasteryMask[b][w];
                while (v) {
                    v &= (v - 1);
                    total++;
                }
            }
        }
        return total;
    }

    bool hasUnitBuff(UnitType t, int buffTier0to3) const {
        if (buffTier0to3 < 0 || buffTier0to3 >= 4) return false;
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return false;
        return (unitDiffMasteryMask[buffTier0to3][idx >> 6] & (1ULL << (idx & 63))) != 0;
    }

    void grantUnitDifficultyBuff(UnitType t, GameDifficulty d) {
        int tier = static_cast<int>(d) - 1; // Hard=0, VeryHard=1, Nightmare=2, Ultimate=3
        if (tier < 0 || tier >= 4) return;
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return;
        unitDiffMasteryMask[tier][idx >> 6] |= (1ULL << (idx & 63));
    }

    bool grantStageClearMastery(int clearedStage1Based, GameDifficulty d, UnitType& outPrimaryUnit) {
        outPrimaryUnit = getStageMasteryUnit(clearedStage1Based);
        if (d == GameDifficulty::Normal) return false;
        grantUnitDifficultyBuff(outPrimaryUnit, d);
        if (clearedStage1Based == 1) {
            grantUnitDifficultyBuff(UnitType::Knight, d);
        }
        return true;
    }

    int getUnitDeployCount(UnitType t) const {
        if (IsGeneralUnitType(t) || t == UnitType::ColossusCyclops || IsWuVillageUnit(t)) return 1;
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return 1;
        int c = (int)unitDeployCounts[idx];
        if (c < 1) return (t == UnitType::Knight) ? 3 : 1;
        return std::clamp(c, 1, 15);
    }

    bool adjustUnitDeployCount(UnitType t, int delta) {
        if (IsGeneralUnitType(t) || t == UnitType::ColossusCyclops || IsWuVillageUnit(t)) return false;
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return false;
        int cur = getUnitDeployCount(t);
        int nxt = std::clamp(cur + delta, 1, 15);
        if (nxt == cur) return false;
        unitDeployCounts[idx] = static_cast<uint8_t>(nxt);
        saveGame();
        return true;
    }

    int getEffectiveCost(UnitType t, int unitBaseCost) const {
        int totalCost = 0;
        int deployQty = getUnitDeployCount(t);
        if (t == UnitType::ColossusCyclops) {
            totalCost = 10000;
        } else if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            totalCost = usp->goldCost * deployQty;
        } else if (IsSacrificeEliteType(t)) {
            totalCost = ASCENDED_KNIGHT_GOLD_COST * deployQty;
        } else {
            totalCost = unitBaseCost * deployQty;
        }
        if (IsWuVillageUnit(t)) {
            // Wu Village residents strictly receive ZERO external discounts/buffs and enforce >= 20,000 G floor
            return std::max(20000, totalCost);
        }
        if (hasUnitBuff(t, 1)) { // Very Hard mastery: -15% Deploy Cost
            totalCost = std::max(1, (totalCost * 85 + 50) / 100);
        }
        if (hasAllFourMasteryBuffs(t)) { // 4/4 Omni-Mastery Resonance: extra -10% Deploy Cost!
            totalCost = std::max(1, (totalCost * 90 + 50) / 100);
        }
        return totalCost;
    }

    static int getGeneralBit(UnitType t) {
        return getGeneralSlotIndex(t);
    }

    static int getTroopUnlockStage(UnitType t) {
        if (t == UnitType::Knight) return 1; // Starter at 1-1
        if (IsSubMaidenUnit(t)) {
            // Unlocked strictly via 20 Act 6-7 Sub-Stages (6-1S..7-19S) in CampaignMap; return sentinel 999 so normal stage advance won't auto-grant!
            return 999;
        }
        if (t == UnitType::ArcaneAirship) return 4; // Unlocks after Stage 1-3 (or Economy Contract)
        if (t == UnitType::GoldCaravan) return 6;  // Unlocks after Stage 1-5 (or Economy Contract)
        if (t == UnitType::TreasuryMint) return 11; // Unlocks after Stage 1-10 (or Economy Contract)
        if (t == UnitType::ColossusCyclops) return 81; // Strictly Stage 5-1+ onward!
        // 7 Story Playable Generals: Unlocked strictly upon clearing Stages 4-20 through 5-6!
        if (t == UnitType::HeroEmpressXuanYu) return 81; // Clear Stage 4-20 (stage 80)
        if (t == UnitType::HeroSirGalahad)    return 82; // Clear Stage 5-1  (stage 81)
        if (t == UnitType::HeroLadyZephyr)    return 83; // Clear Stage 5-2  (stage 82)
        if (t == UnitType::HeroCaptainLyra)   return 84; // Clear Stage 5-3  (stage 83)
        if (t == UnitType::HeroGrimIronbeard) return 85; // Clear Stage 5-4  (stage 84)
        if (t == UnitType::HeroLordDave)      return 86; // Clear Stage 5-5  (stage 85)
        if (t == UnitType::HeroYume)          return 87; // Clear Stage 5-6  (stage 86)
        if (t == UnitType::HeroChronoTraveler) return 999; // Purchased for 200M Coins ONLY (non-story General)
        if (IsOffBannerGeneral(t)) return 999;             // Unlocked strictly via Recruit Gacha Banners!
        if (const ExtraTroopSpec* esp = GetExtraTroopSpec(t)) {
            if (esp->shopCoinPrice > 0) return 999; // Strictly unlocked by purchasing in Shop!
            if (esp->unlockStage > 0) return esp->unlockStage + 1;
        }
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            return usp->unlockStage + 1;
        }
        for (int s = 1; s <= TOTAL_CAMPAIGN_STAGES; s++) {
            StageRewardInfo info = GetStageRewardInfo(s);
            if ((info.kind == StageRewardKind::Troop || info.kind == StageRewardKind::General) && info.unitType == t) {
                return s + 1;
            }
        }
        return 1;
    }

    bool isTroopPurchased(UnitType t) const {
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return false;
        return (purchasedTroopsMask[idx / 64] & (1ULL << (idx % 64))) != 0;
    }

    void setTroopPurchased(UnitType t) {
        int idx = static_cast<int>(t);
        if (idx >= 0 && idx < UNIT_SLOT_CAP) {
            purchasedTroopsMask[idx / 64] |= (1ULL << (idx % 64));
        }
    }

    bool isGeneralUnlocked(UnitType t) const {
        if (!IsGeneralUnitType(t)) return false;
        if (t == UnitType::HeroChronoTraveler && isNenePossessed) return false;
        int bit = getGeneralBit(t);
        if (bit < 0) return false;
        if ((unlockedGeneralsMask & (1u << bit)) != 0) return true;
        if (t == UnitType::HeroChronoTraveler) return isTroopPurchased(t);
        return (maxUnlockedStage + 1) >= getTroopUnlockStage(t);
    }

    void unlockGeneral(UnitType t) {
        int bit = getGeneralBit(t);
        if (bit >= 0) {
            unlockedGeneralsMask |= (1u << bit);
        }
    }

    bool isUltimateMilestoneReached(const UltimateTroopSpec& usp) const {
        int bit = (usp.unlockStage / 10) - 1;
        bool bitOwned = (bit >= 0 && bit < 16) ? ((ultimateMilestonesMask & (1u << bit)) != 0) : false;
        return bitOwned || (maxUnlockedStage >= usp.unlockStage);
    }

    int getSupportCost(UnitType t) const {
        if (t == UnitType::HeroChronoTraveler) return CHRONO_GENERAL_PRICE;
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            return usp->coinUnlockCost;
        }
        if (const ExtraTroopSpec* esp = GetExtraTroopSpec(t)) {
            if (esp->shopCoinPrice > 0) return esp->shopCoinPrice;
        }
        if (t == UnitType::ArcaneAirship) return 150;
        if (t == UnitType::GoldCaravan) return 180;
        if (t == UnitType::TreasuryMint) return 300;
        return 0;
    }

    void refreshShopSales(bool forceReroll = false) {
        int64_t curHour = SkinManager::getCurrentHourBucket();
        if (!forceReroll && shopSaleHourBucket == curHour && shopSaleUnitIdx[0] >= 0) {
            return;
        }
        if (forceReroll) shopSaleRerollCount++;
        shopSaleHourBucket = curHour;

        std::vector<int> unownedPool;
        std::vector<int> allPool;
        auto pushCand = [&](UnitType ut) {
            int idx = static_cast<int>(ut);
            allPool.push_back(idx);
            if (!isSupportUnlocked(ut)) unownedPool.push_back(idx);
        };
        for (const auto& sp : GetExtraTroopSpecs()) {
            if (sp.shopCoinPrice > 0) pushCand(sp.type);
        }
        pushCand(UnitType::GoldCaravan);
        pushCand(UnitType::TreasuryMint);
        pushCand(UnitType::ArcaneAirship);

        std::vector<int>& pool = (unownedPool.size() >= 5) ? unownedPool : allPool;
        uint64_t rng = static_cast<uint64_t>(curHour) * 6364136223846793005ULL
                     ^ (static_cast<uint64_t>(shopSaleRerollCount + 1) * 0x9E3779B97F4A7C15ULL);
        auto nextRand = [&]() -> uint64_t {
            rng ^= rng >> 12;
            rng ^= rng << 25;
            rng ^= rng >> 27;
            return rng * 2685821657736338717ULL;
        };
        for (int i = (int)pool.size() - 1; i > 0; i--) {
            int j = (int)(nextRand() % (uint64_t)(i + 1));
            std::swap(pool[i], pool[j]);
        }
        for (int k = 0; k < 5; k++) {
            if (k < (int)pool.size()) {
                shopSaleUnitIdx[k] = pool[k];
                shopSaleDiscountPct[k] = static_cast<uint8_t>(5 + (nextRand() % 26ULL)); // 5%..30% inclusive!
            } else {
                shopSaleUnitIdx[k] = -1;
                shopSaleDiscountPct[k] = 0;
            }
        }
    }

    int getShopDiscountPct(UnitType t) const {
        int uIdx = static_cast<int>(t);
        for (int k = 0; k < 5; k++) {
            if (shopSaleUnitIdx[k] == uIdx && shopSaleDiscountPct[k] >= 5 && shopSaleDiscountPct[k] <= 30) {
                return (int)shopSaleDiscountPct[k];
            }
        }
        return 0;
    }

    int getDiscountedShopPrice(UnitType t) const {
        if (t == UnitType::HeroChronoTraveler) return CHRONO_GENERAL_PRICE;
        int baseCost = getSupportCost(t);
        int discPct = getShopDiscountPct(t);
        if (baseCost <= 0 || discPct <= 0) return baseCost;
        return std::max(1, (baseCost * (100 - discPct)) / 100);
    }

    int getEarlyRecruitCost(UnitType t) const {
        if (isSupportUnlocked(t)) return 0;
        return getDiscountedShopPrice(t);
    }

    bool purchaseTroopWithCoins(UnitType t) {
        if (t == UnitType::HeroChronoTraveler && isNenePossessed) return false;
        if (isSupportUnlocked(t)) return false;
        int cost = getEarlyRecruitCost(t);
        if (cost <= 0 || treasury < cost) return false;
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            if (!isUltimateMilestoneReached(*usp)) return false;
        } else if (t == UnitType::HeroChronoTraveler) {
            unlockGeneral(t);
        } else if (t == UnitType::ArcaneAirship) isArcaneAirshipPurchased = true;
        else if (t == UnitType::GoldCaravan) isGoldCaravanPurchased = true;
        else if (t == UnitType::TreasuryMint) isTreasuryMintPurchased = true;
        else {
            const ExtraTroopSpec* esp = GetExtraTroopSpec(t);
            if (!esp || esp->shopCoinPrice <= 0) return false;
        }
        treasury -= cost;
        setTroopPurchased(t);
        saveGame();
        return true;
    }

    std::string getSupportRequirement(UnitType t) const {
        if (t == UnitType::HeroChronoTraveler) {
            return isNenePossessed ? "Possessed by Vladrik! Rescue at Stage 12-20" : "Citadel Shop 200M Coins ONLY";
        }
        if (IsGeneralUnitType(t)) {
            int reqClear = std::max(1, getTroopUnlockStage(t) - 1);
            return "Clear Stage " + FormatStageCode(reqClear) + " ONLY";
        }
        if (IsSubMaidenUnit(t)) {
            int mIdx = static_cast<int>(t) - static_cast<int>(UnitType::SubMaiden01);
            int hostSt = GetSubStageHostStageNum(mIdx);
            return "Clear Sub-Stage " + FormatStageCode(hostSt) + "S ONLY";
        }
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            if (!isUltimateMilestoneReached(*usp)) {
                return "Clear Stage " + FormatStageCode(usp->unlockStage) + " + Buy (" + formatCurrency(usp->coinUnlockCost) + " COINS)";
            }
            return "Unlocked Stage " + FormatStageCode(usp->unlockStage) + " -> Buy in Ultimate Vault (" + formatCurrency(usp->coinUnlockCost) + " COINS)";
        }
        if (const ExtraTroopSpec* esp = GetExtraTroopSpec(t)) {
            if (esp->shopCoinPrice > 0) {
                return "Shop Exclusive (" + formatCurrency(esp->shopCoinPrice) + " COINS)";
            }
        }
        int unlockSt = getTroopUnlockStage(t);
        if (unlockSt > 1) {
            if (t == UnitType::ColossusCyclops) return "Stage 5-1+ ONLY (10,000G | 600s CD)";
            if (t == UnitType::ArcaneAirship) return "Clear 1-3 or Buy (150 COINS)";
            if (t == UnitType::GoldCaravan) return "Clear 1-5 or Buy (180 COINS)";
            if (t == UnitType::TreasuryMint) return "Clear 1-10 or Buy (300 COINS)";
            if (t == UnitType::Alchemist) return "Clear 1-19 or Minigame 1";
            if (t == UnitType::WarDrummer) return "Clear 1-17 or Minigame 2";
            return "Clear Stage " + FormatStageCode(unlockSt - 1) + " ONLY";
        }
        return "Unlocked";
    }

    std::string getSupportBadge(UnitType t) const {
        if (t == UnitType::HeroChronoTraveler) {
            if (isNenePossessed) return "[12-20]";
            return isGeneralUnlocked(t) ? "GENERAL" : "[200M]";
        }
        if (IsGeneralUnitType(t)) {
            if (isGeneralUnlocked(t)) return "GENERAL";
            int reqClear = std::max(1, getTroopUnlockStage(t) - 1);
            return "[" + FormatStageCode(reqClear) + "]";
        }
        if (IsSubMaidenUnit(t)) {
            int mIdx = static_cast<int>(t) - static_cast<int>(UnitType::SubMaiden01);
            int hostSt = GetSubStageHostStageNum(mIdx);
            if (isSubStageCleared(mIdx)) return "OWNED";
            return "[" + FormatStageCode(hostSt) + "S]";
        }
        if (isSupportUnlocked(t)) return "OWNED";
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            if (isUltimateMilestoneReached(*usp)) return "[BUY VAULT]";
            return "[" + FormatStageCode(usp->unlockStage) + "]";
        }
        if (const ExtraTroopSpec* esp = GetExtraTroopSpec(t)) {
            if (esp->shopCoinPrice > 0) return "[SHOP]";
        }
        int unlockSt = getTroopUnlockStage(t);
        if (unlockSt > 1) return "[" + FormatStageCode(unlockSt - 1) + "]";
        return "[LOCK]";
    }

    bool isSupportUnlocked(UnitType t) const {
        if (IsGeneralUnitType(t)) return isGeneralUnlocked(t);
        if (IsSubMaidenUnit(t)) {
            int mIdx = static_cast<int>(t) - static_cast<int>(UnitType::SubMaiden01);
            return isSubStageCleared(mIdx); // Unlocked strictly by clearing Act 6-7 Sub-Stages (6-1S..7-19S)!
        }
        if (IsShopEcoUnit(t)) return isTroopPurchased(t);
        if (const ExtraTroopSpec* esp = GetExtraTroopSpec(t)) {
            if (esp->shopCoinPrice > 0) return isTroopPurchased(t);
        }
        if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
            // Strictly requires BOTH clearing the milestone stage AND purchasing with Silver Coins!
            return isUltimateMilestoneReached(*usp) && isTroopPurchased(t);
        }
        if ((maxUnlockedStage + 1) >= getTroopUnlockStage(t)) return true;
        // Economy Contracts purchasable in Contracts Hall
        if (t == UnitType::ArcaneAirship) return isArcaneAirshipPurchased;
        if (t == UnitType::GoldCaravan) return isGoldCaravanPurchased;
        if (t == UnitType::TreasuryMint) return isTreasuryMintPurchased;
        // Minigame victory bonus unlocks
        if (t == UnitType::Alchemist) return isAlchemistUnlocked;
        if (t == UnitType::WarDrummer) return isWarDrummerUnlocked;
        return false;
    }

    uint64_t getUnlockStateSignature() const {
        uint64_t h = 14695981039346656037ULL;
        auto mix = [&](uint64_t v) {
            h ^= v;
            h *= 1099511628211ULL;
        };
        mix(static_cast<uint64_t>(maxUnlockedStage + 1));
        mix(static_cast<uint64_t>(unlockedGeneralsMask));
        mix(static_cast<uint64_t>(subStageClearedMask));
        mix(static_cast<uint64_t>(ultimateMilestonesMask));
        for (int i = 0; i < 11; i++) mix(purchasedTroopsMask[i]);
        uint64_t flags = (isPriestPurchased ? 1ULL : 0ULL) |
                         (isShieldSmithPurchased ? 2ULL : 0ULL) |
                         (isAegisKnightPurchased ? 4ULL : 0ULL) |
                         (isChaplainPurchased ? 8ULL : 0ULL) |
                         (isGoldCaravanPurchased ? 16ULL : 0ULL) |
                         (isTreasuryMintPurchased ? 32ULL : 0ULL) |
                         (isArcaneAirshipPurchased ? 64ULL : 0ULL) |
                         (isAlchemistUnlocked ? 128ULL : 0ULL) |
                         (isWarDrummerUnlocked ? 256ULL : 0ULL) |
                         (isSkyRiderUnlocked ? 512ULL : 0ULL) |
                         (isNenePossessed ? 1024ULL : 0ULL);
        mix(flags);
        return h ? h : 1ULL;
    }

    uint64_t getLoadoutStateSignature() const {
        uint64_t h = getUnlockStateSignature();
        auto mix = [&](uint64_t v) {
            h ^= v;
            h *= 1099511628211ULL;
        };
        mix(battleLoadoutCustom ? 0x9e3779b97f4a7c15ULL : 0x517cc1b727220a95ULL);
        for (int i = 0; i < UNIT_SLOT_CAP / 64; i++) mix(battleLoadoutMask[i]);
        return h ? h : 1ULL;
    }

    // =========================================================================
    // BATTLE SQUAD LOADOUT (MAX 5 GENERALS + 50 SOLDIERS)
    // =========================================================================
    static bool isPlayableSoldierLoadoutCandidate(UnitType t) {
        if (IsGeneralUnitType(t)) return false;
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return false;
        if (idx <= static_cast<int>(UnitType::SubMaiden20)) return true;
        if (t == UnitType::ColossusCyclops) return true;
        if (idx >= static_cast<int>(UnitType::UltimateHeavyBulwark) && idx <= static_cast<int>(UnitType::UltimateSeraphArchangel)) return true;
        if (idx >= static_cast<int>(UnitType::StageTroop001) && idx <= static_cast<int>(UnitType::StageTroop128)) return true;
        if (idx >= static_cast<int>(UnitType::ShopUnit11) && idx <= static_cast<int>(UnitType::ShopUnit50)) return true;
        if (IsShopEcoUnit(t)) return true;
        return false;
    }

    bool isBattleLoadoutBitSet(UnitType t) const {
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return false;
        return (battleLoadoutMask[idx / 64] & (1ULL << (idx % 64))) != 0ULL;
    }

    void setBattleLoadoutBit(UnitType t, bool on) {
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= UNIT_SLOT_CAP) return;
        if (on) battleLoadoutMask[idx / 64] |= (1ULL << (idx % 64));
        else    battleLoadoutMask[idx / 64] &= ~(1ULL << (idx % 64));
    }

    int countLoadoutGenerals() const {
        int cnt = 0;
        for (int i = 0; i < UNIT_SLOT_CAP; i++) {
            UnitType ut = static_cast<UnitType>(i);
            if (IsGeneralUnitType(ut) && isSupportUnlocked(ut) && isBattleLoadoutBitSet(ut)) cnt++;
        }
        return cnt;
    }

    int countLoadoutSoldiers() const {
        int cnt = 0;
        for (int i = 0; i < UNIT_SLOT_CAP; i++) {
            UnitType ut = static_cast<UnitType>(i);
            if (isPlayableSoldierLoadoutCandidate(ut) && isSupportUnlocked(ut) && isBattleLoadoutBitSet(ut)) cnt++;
        }
        return cnt;
    }

    void autoFillBestBattleLoadout(bool doSave = true) {
        std::memset(battleLoadoutMask, 0, sizeof(battleLoadoutMask));
        std::vector<UnitType> gens;
        std::vector<UnitType> sols;
        for (int i = 0; i < UNIT_SLOT_CAP; i++) {
            UnitType ut = static_cast<UnitType>(i);
            if (!isSupportUnlocked(ut)) continue;
            if (IsGeneralUnitType(ut)) gens.push_back(ut);
            else if (isPlayableSoldierLoadoutCandidate(ut)) sols.push_back(ut);
        }
        std::sort(gens.begin(), gens.end(), [&](UnitType a, UnitType b) {
            int sa = getHeroLevel(a) * 10 + static_cast<int>(GetUnitTierRank(a)) * 25;
            int sb = getHeroLevel(b) * 10 + static_cast<int>(GetUnitTierRank(b)) * 25;
            if (sa != sb) return sa > sb;
            return static_cast<int>(a) < static_cast<int>(b);
        });
        for (size_t i = 0; i < gens.size() && (int)i < MAX_LOADOUT_GENERALS; i++) {
            setBattleLoadoutBit(gens[i], true);
        }
        std::sort(sols.begin(), sols.end(), [&](UnitType a, UnitType b) {
            bool ecoA = IsOreHaulerType(a) || a == UnitType::TreasuryMint || IsShopEcoStewardUnit(a) || a == UnitType::SubMaiden20;
            bool ecoB = IsOreHaulerType(b) || b == UnitType::TreasuryMint || IsShopEcoStewardUnit(b) || b == UnitType::SubMaiden20;
            if (ecoA != ecoB) return ecoA;
            int ta = static_cast<int>(GetUnitTierRank(a));
            int tb = static_cast<int>(GetUnitTierRank(b));
            if (ta != tb) return ta > tb;
            int sa = getTroopUnlockStage(a), sb = getTroopUnlockStage(b);
            if (sa != sb) return sa > sb;
            return static_cast<int>(a) < static_cast<int>(b);
        });
        for (size_t i = 0; i < sols.size() && (int)i < MAX_LOADOUT_SOLDIERS; i++) {
            setBattleLoadoutBit(sols[i], true);
        }
        battleLoadoutCustom = true;
        if (doSave) saveGame();
    }

    void clearBattleLoadout() {
        std::memset(battleLoadoutMask, 0, sizeof(battleLoadoutMask));
        battleLoadoutCustom = true;
        saveGame();
    }

    void enforceBattleLoadoutCaps() {
        if (!battleLoadoutCustom) return;
        int genCnt = 0;
        int solCnt = 0;
        for (int i = 0; i < UNIT_SLOT_CAP; i++) {
            UnitType ut = static_cast<UnitType>(i);
            if (!isBattleLoadoutBitSet(ut)) continue;
            if (!isSupportUnlocked(ut)) {
                setBattleLoadoutBit(ut, false);
                continue;
            }
            if (IsGeneralUnitType(ut)) {
                if (genCnt < MAX_LOADOUT_GENERALS) genCnt++;
                else setBattleLoadoutBit(ut, false);
            } else {
                if (solCnt < MAX_LOADOUT_SOLDIERS) solCnt++;
                else setBattleLoadoutBit(ut, false);
            }
        }
    }

    bool toggleBattleLoadoutUnit(UnitType t) {
        if (!isSupportUnlocked(t)) return false;
        if (!battleLoadoutCustom) {
            autoFillBestBattleLoadout(false);
        }
        if (isBattleLoadoutBitSet(t)) {
            setBattleLoadoutBit(t, false);
            saveGame();
            return true;
        }
        if (IsGeneralUnitType(t)) {
            if (countLoadoutGenerals() >= MAX_LOADOUT_GENERALS) return false;
        } else {
            if (countLoadoutSoldiers() >= MAX_LOADOUT_SOLDIERS) return false;
        }
        setBattleLoadoutBit(t, true);
        saveGame();
        return true;
    }

    bool isUnitInBattleLoadout(UnitType t) const {
        if (!isSupportUnlocked(t)) return false;
        if (battleLoadoutCustom) return isBattleLoadoutBitSet(t);
        return true;
    }

    bool buySupport(UnitType t) {
        return purchaseTroopWithCoins(t);
    }

    // Fortress Upgrades only (Weapon & Armor Tier system removed to prevent undead powercreep)
    std::vector<UpgradeOption> options;

    UpgradeManager() {
        init();
    }

    void init() {
        for (int i = 0; i < UNIT_SLOT_CAP; i++) unitDeployCounts[i] = 1;
        unitDeployCounts[static_cast<int>(UnitType::Knight)] = 3;

        options.clear();
        options.push_back({
            UnitType::Knight, true, "Fortified Castle Wall",
            "+650 Wall HP & +24 Armor per rank (Max Lv 15). Lv 10 enables Sunfire Breakthrough! (+Arrows every 2 ranks)",
            0, 15, 220, 160
        });
        options.push_back({
            UnitType::Crossbowman, true, "Rampart Garrison (Bow -> Crossbow -> Magic AR -> Magic SR)",
            "Lv0-4: Bow 70m | Lv5+: Xbow 105m | Lv10+: AR 110m (150m if >50 near gate) | Lv16+: SR Full-Map Tank-First!",
            0, 20, 250, 165
        });
        refreshShopSales(false);
    }

    int64_t calculateNetWorth() const {
        int64_t total = std::max<int64_t>(0LL, treasury) + static_cast<int64_t>(g_skins.calculateSkinPortfolioValue());
        for (const auto& opt : options) {
            for (int lvl = 0; lvl < opt.level; lvl++) {
                total += static_cast<int64_t>(opt.baseCost + static_cast<int>(opt.costStep * (lvl * 1.5f + lvl * lvl * 0.75f)));
            }
        }
        return std::clamp<int64_t>(total, 0LL, MAX_TREASURY);
    }

    int64_t calculateBankInterest(int64_t baseAmount) const {
        if (baseAmount <= 0) return 0;
        int64_t yield = static_cast<int64_t>(static_cast<double>(baseAmount) * 0.015);
        return std::clamp<int64_t>(yield, 0LL, 45LL);
    }

    int getCost(size_t idx) const {
        if (idx >= options.size()) return 999999;
        const auto& opt = options[idx];
        if (opt.level >= opt.maxLevel) return 999999;
        int lvl = opt.level;
        return opt.baseCost + static_cast<int>(opt.costStep * (lvl * 1.5f + lvl * lvl * 0.75f));
    }

    bool canAfford(size_t idx) const {
        if (idx >= options.size()) return false;
        return (options[idx].level < options[idx].maxLevel) && (treasury >= getCost(idx));
    }

    bool canBreakthrough() const {
        return (castleWallLevel >= 10 && !isCastleBreakthrough && treasury >= 3500);
    }

    bool performBreakthrough() {
        if (!canBreakthrough()) return false;
        treasury -= 3500;
        isCastleBreakthrough = true;
        saveGame();
        return true;
    }

    bool purchaseUpgrade(size_t idx) {
        if (!canAfford(idx)) return false;
        treasury -= getCost(idx);
        options[idx].level++;
        if (idx == 0) {
            castleWallLevel = options[0].level;
        } else if (idx == 1) {
            wallArcherLevel = options[1].level;
        }
        saveGame();
        return true;
    }

    void buildSaveBytes(std::vector<uint8_t>& out) const {
        out.clear();
        out.reserve(1024);
        lastSavedUnixTime = static_cast<int64_t>(std::time(nullptr));
        uint32_t magic = 0x4D544471; // "MTDq" (extends MTDp with 16x4 Tiered Achievements)
        AppendPodBytes(out, &magic);
        int32_t compatTreasury32 = static_cast<int32_t>(std::clamp<int64_t>(treasury, 0LL, 2147483647LL));
        AppendPodBytes(out, &compatTreasury32);
        AppendPodBytes(out, &castleWallLevel);
        int breakthroughInt = isCastleBreakthrough ? 1 : 0;
        AppendPodBytes(out, &breakthroughInt);
        AppendPodBytes(out, &maxUnlockedStage);

        int p1 = isPriestPurchased ? 1 : 0;
        int p2 = isShieldSmithPurchased ? 1 : 0;
        int p3 = isAegisKnightPurchased ? 1 : 0;
        int p4 = isChaplainPurchased ? 1 : 0;
        int p5 = isAlchemistUnlocked ? 1 : 0;
        int p6 = isWarDrummerUnlocked ? 1 : 0;
        int p7 = isSkyRiderUnlocked ? 1 : 0;
        AppendPodBytes(out, &p1);
        AppendPodBytes(out, &p2);
        AppendPodBytes(out, &p3);
        AppendPodBytes(out, &p4);
        AppendPodBytes(out, &p5);
        AppendPodBytes(out, &p6);
        AppendPodBytes(out, &p7);

        AppendPodBytes(out, &unlockedGeneralsMask);
        uint32_t skinOwned = g_skins.getOwnedMask();
        uint32_t skinEquipped = g_skins.getEquippedMask();
        AppendPodBytes(out, &skinOwned);
        AppendPodBytes(out, &skinEquipped);

        int diffInt = static_cast<int>(selectedDifficulty);
        AppendPodBytes(out, &diffInt);
        AppendPodBytes(out, maxUnlockedStageByDiff, 5);
        uint64_t compatMasks[4][2];
        for (int i = 0; i < 4; i++) { compatMasks[i][0] = unitDiffMasteryMask[i][0]; compatMasks[i][1] = unitDiffMasteryMask[i][1]; }
        AppendPodBytes(out, &compatMasks[0][0], 8);

        uint32_t numOptions = static_cast<uint32_t>(options.size());
        AppendPodBytes(out, &numOptions);
        for (const auto& opt : options) {
            AppendPodBytes(out, &opt.level);
        }

        uint64_t fullSkinOwned[3] = { 0ULL, 0ULL, 0ULL };
        int eqWeapon[6] = { -1, -1, -1, -1, -1, -1 };
        int eqCat[4] = { -1, -1, -1, -1 };
        g_skins.getSavePayload(fullSkinOwned, eqWeapon, eqCat);
        AppendPodBytes(out, fullSkinOwned, 3);
        AppendPodBytes(out, eqWeapon, 6);
        AppendPodBytes(out, eqCat, 4);
        AppendPodBytes(out, &wallArcherLevel);
        AppendPodBytes(out, unitDeployCounts, 128);
        // Extended 192-slot & Economy Contract payload (MTDC+)
        int pCaravan = isGoldCaravanPurchased ? 1 : 0;
        int pMint = isTreasuryMintPurchased ? 1 : 0;
        AppendPodBytes(out, &pCaravan);
        AppendPodBytes(out, &pMint);
        AppendPodBytes(out, &unitDeployCounts[128], 64);
        uint64_t extMasks[4] = { unitDiffMasteryMask[0][2], unitDiffMasteryMask[1][2], unitDiffMasteryMask[2][2], unitDiffMasteryMask[3][2] };
        AppendPodBytes(out, extMasks, 4);
        AppendPodBytes(out, &ultimateMilestonesMask);
        int pAirship = isArcaneAirshipPurchased ? 1 : 0;
        AppendPodBytes(out, &pAirship);
        AppendPodBytes(out, purchasedTroopsMask, 3);
        AppendPodBytes(out, casinoFirstFivePlays, 6);
        AppendPodBytes(out, &totalPlayTimeSec);
        int64_t savedTs = lastSavedUnixTime;
        AppendPodBytes(out, &savedTs);
        // Extended 384-slot legacy payload (MTDH+):
        AppendPodBytes(out, &unitDeployCounts[192], LEGACY_SLOT_CAP - 192);
        AppendPodBytes(out, &purchasedTroopsMask[3], 3);
        for (int i = 0; i < 4; i++) {
            AppendPodBytes(out, &unitDiffMasteryMask[i][3], 3);
        }
        // MTDI: Gear Inventory & Equipped Unit Slots (Legacy 384 slots)
        AppendPodBytes(out, &gearNextUid);
        uint32_t gearCnt = static_cast<uint32_t>(gearInventory.size());
        AppendPodBytes(out, &gearCnt);
        if (gearCnt > 0) {
            AppendPodBytes(out, gearInventory.data(), gearCnt);
        }
        AppendPodBytes(out, &equippedGearIds[0][0], LEGACY_SLOT_CAP * 6);
        // MTDJ: Extended 64-bit Skins (192..255) & Last Free Hourly Skin Gacha Hour
        uint64_t extraSkinMask = g_skins.getExtraOwnedMask64();
        AppendPodBytes(out, &extraSkinMask);
        AppendPodBytes(out, &lastFreeSkinGachaHour);
        // MTDK: Per-Unit Skill Levels (0..10, Legacy 384 slots)
        AppendPodBytes(out, unitSkillLevel, LEGACY_SLOT_CAP);
        // MTDL: Extended Slots (384..511 for ShopEco01..21) + Random 5 Shop Discounts (5%..30%)
        AppendPodBytes(out, &unitDeployCounts[LEGACY_SLOT_CAP], SLOT_CAP_512 - LEGACY_SLOT_CAP);
        AppendPodBytes(out, &purchasedTroopsMask[6], 2);
        for (int i = 0; i < 4; i++) {
            AppendPodBytes(out, &unitDiffMasteryMask[i][6], 2);
        }
        AppendPodBytes(out, &equippedGearIds[LEGACY_SLOT_CAP][0], (SLOT_CAP_512 - LEGACY_SLOT_CAP) * 6);
        AppendPodBytes(out, &unitSkillLevel[LEGACY_SLOT_CAP], SLOT_CAP_512 - LEGACY_SLOT_CAP);
        AppendPodBytes(out, &shopSaleHourBucket);
        AppendPodBytes(out, &shopSaleRerollCount);
        AppendPodBytes(out, shopSaleUnitIdx, 5);
        AppendPodBytes(out, shopSaleDiscountPct, 5);
        // MTDM: 3-Skill Array + Mail/Check-In + Persistent Settings Backup (Slots 0..511)
        AppendPodBytes(out, &unitSkillLevels[0][0], SLOT_CAP_512 * 3);
        AppendPodBytes(out, &mailClaimedMask);
        AppendPodBytes(out, &checkInClaimedMask);
        AppendPodBytes(out, &checkInUnlockedDays);
        AppendPodBytes(out, &lastCheckInEpochDay);
        AppendPodBytes(out, &cfgMasterVol);
        AppendPodBytes(out, &cfgBgmVol);
        AppendPodBytes(out, &cfgSfxVol);
        int mutedInt = cfgMuted ? 1 : 0;
        AppendPodBytes(out, &mutedInt);
        AppendPodBytes(out, &cfgDisplayModeIdx);
        // MTDO: 75-Roll Guaranteed Pos 4..7 Pity Counter per Chest Level (1..5)
        AppendPodBytes(out, gachaPityCounter, 5);
        // MTDP: Extended 128 Slots (512..639 for SubMaiden01..20 and future expansions)
        constexpr int ext640 = SLOT_CAP_640 - SLOT_CAP_512;
        AppendPodBytes(out, &unitDeployCounts[SLOT_CAP_512], ext640);
        AppendPodBytes(out, &purchasedTroopsMask[8], 2);
        for (int i = 0; i < 4; i++) {
            AppendPodBytes(out, &unitDiffMasteryMask[i][8], 2);
        }
        AppendPodBytes(out, &equippedGearIds[SLOT_CAP_512][0], ext640 * 6);
        AppendPodBytes(out, &unitSkillLevel[SLOT_CAP_512], ext640);
        AppendPodBytes(out, &unitSkillLevels[SLOT_CAP_512][0], ext640 * 3);
        // MTDQ: 20 Act 6-7 Sub-Stage Clear Mask (6-1S..7-19S)
        AppendPodBytes(out, &subStageClearedMask);
        // MTDR: Extended 64 Slots (640..703 for Chrono General & Yume — locked to SLOT_CAP_704 for binary compat)
        constexpr int ext704 = SLOT_CAP_704 - SLOT_CAP_640;
        AppendPodBytes(out, &unitDeployCounts[SLOT_CAP_640], ext704);
        AppendPodBytes(out, &purchasedTroopsMask[10], 1);
        for (int i = 0; i < 4; i++) {
            AppendPodBytes(out, &unitDiffMasteryMask[i][10], 1);
        }
        AppendPodBytes(out, &equippedGearIds[SLOT_CAP_640][0], ext704 * 6);
        AppendPodBytes(out, &unitSkillLevel[SLOT_CAP_640], ext704);
        AppendPodBytes(out, &unitSkillLevels[SLOT_CAP_640][0], ext704 * 3);
        // MTDS: Rabbit-Kin Nene Vladrik Possession Flag (Vanishes from Shop until Stage 12-20 rescue)
        uint8_t nenePossessedByte = isNenePossessed ? 1 : 0;
        AppendPodBytes(out, &nenePossessedByte);
        // MTDT: Forge Dust, Hero Enhancement Crystals, EXP Bank & 7 Generals Level/Breakthrough/EXP
        AppendPodBytes(out, &forgeDust);
        AppendPodBytes(out, &heroEnhCrystals);
        AppendPodBytes(out, &heroExpBank);
        AppendPodBytes(out, heroLevels, 7);
        AppendPodBytes(out, heroBreakthroughTier, 7);
        AppendPodBytes(out, heroExp, 7);
        // MTDU: First 16 Material slots
        AppendPodBytes(out, materialBag, 16);
        // MTDV: Extended Material slots (16..31) & Farm-Only Stamina (600 + 5000 Reserve)
        AppendPodBytes(out, &materialBag[16], 16);
        AppendPodBytes(out, &farmStamina);
        AppendPodBytes(out, &farmReserveStamina);
        AppendPodBytes(out, &lastStaminaUnixTime);
        // MTDW: Expanded Resource Slots (32..127 -> 108+ Materials!)
        AppendPodBytes(out, &materialBag[32], 96);
        // MTDX: 30-Item Daily Gacha Coin Bazaar state
        AppendPodBytes(out, &dailyBazaarEpochDay);
        AppendPodBytes(out, dailyBazaar, DAILY_BAZAAR_COUNT);
        // MTDY: First-Visit Casino Hostess Guide Seen Flag
        uint8_t seenCasByte = hasSeenCasinoGuide ? 1 : 0;
        AppendPodBytes(out, &seenCasByte);
        // MTDZ: 5-Tier Colored Hero EXP Books (1K, 12.5K, 50K, 200K, 1M)
        AppendPodBytes(out, heroExpBooks, 5);
        // MTDa: Full 64-bit Treasury (never wraps negative > 2.14B Coins)
        int64_t savedTreasury64 = std::clamp<int64_t>(treasury, 0LL, MAX_TREASURY);
        AppendPodBytes(out, &savedTreasury64);
        // MTDb: 60-Turn Monthly Soldier Training Cores & Active Session
        AppendPodBytes(out, &trainingCoreNextUid);
        uint32_t coreCnt = static_cast<uint32_t>(trainingCores.size());
        AppendPodBytes(out, &coreCnt);
        if (coreCnt > 0) {
            AppendPodBytes(out, trainingCores.data(), coreCnt);
        }
        AppendPodBytes(out, equippedTrainingCoreId, SLOT_CAP_704);
        AppendPodBytes(out, &trainingSession);
        // MTDc: 9 Mentor General Slots & Training Injury Duration
        AppendPodBytes(out, trainingMentorSlots, MAX_TRAINING_MENTORS);
        AppendPodBytes(out, activeTrainingMentors, MAX_TRAINING_MENTORS);
        AppendPodBytes(out, &trainingBadStatusTurns);
        // MTDd: One-Time 1500x Economy Deflation Applied Flag
        uint8_t deflatedByte = appliedCoinDeflation1500x ? 1 : 0;
        AppendPodBytes(out, &deflatedByte);
        // MTDe: 8th Playable General (HeroYume) Level, Breakthrough & EXP (backward-compatible extension beyond 7-slot MTDT)
        AppendPodBytes(out, &heroLevels[7]);
        AppendPodBytes(out, &heroBreakthroughTier[7]);
        AppendPodBytes(out, &heroExp[7]);
        // MTDf: General Duplicate Talents (T1-T6) & 100-Roll Recruit Progression (Keep LEGACY 8 slots for backward save alignment!)
        AppendPodBytes(out, heroTalentLevel, LEGACY_HERO_SLOT_COUNT);
        AppendPodBytes(out, heroTalentSeals, LEGACY_HERO_SLOT_COUNT);
        AppendPodBytes(out, &recruitRollCount);
        AppendPodBytes(out, &recruitTotalRolls);
        AppendPodBytes(out, &generalRecruitTickets);
        AppendPodBytes(out, &recruitPasses);
        AppendPodBytes(out, &recruitFocusGeneralIdx);
        // MTDg: Battle Squad Loadout (Max 5 Generals + 25 Soldiers)
        uint8_t loadoutCustomByte = battleLoadoutCustom ? 1 : 0;
        AppendPodBytes(out, &loadoutCustomByte);
        AppendPodBytes(out, battleLoadoutMask, SLOT_CAP_704 / 64);
        // MTDh: Astral Stones, Banner Pity, Daily Quests & Achievements
        AppendPodBytes(out, &astralStones);
        AppendPodBytes(out, &charBannerPity);
        AppendPodBytes(out, &weaponBannerPity);
        AppendPodBytes(out, &dailyQuestEpochDay);
        AppendPodBytes(out, &dailyQuestClaimedMask);
        AppendPodBytes(out, &dailyStagesCleared);
        AppendPodBytes(out, &dailyRecruitRolls);
        AppendPodBytes(out, &dailyUpgradesDone);
        uint32_t compatAch32 = static_cast<uint32_t>(achievementClaimedMask64 & 0xFFFFFFFFULL);
        AppendPodBytes(out, &compatAch32);
        AppendPodBytes(out, &totalStagesCleared);
        AppendPodBytes(out, &totalWeaponsPulled);
        // MTDi: Citadel Level (1-2000), Main Quests (24), 40 Achievements (64-bit), Story-Seen Flags
        AppendPodBytes(out, &citadelLevel);
        AppendPodBytes(out, &citadelExp);
        AppendPodBytes(out, &citadelRewardClaimedUpTo);
        AppendPodBytes(out, &mainQuestClaimedMask);
        AppendPodBytes(out, &achievementClaimedMask64);
        AppendPodBytes(out, &totalBossesCleared);
        AppendPodBytes(out, &totalFarmsCleared);
        AppendPodBytes(out, seenPreStoryMask, 4);
        AppendPodBytes(out, seenPostStoryMask, 4);
        AppendPodBytes(out, &seenSubPreStoryMask);
        AppendPodBytes(out, &seenSubPostStoryMask);
        uint8_t seenVladByte = seenVladCutscene ? 1 : 0;
        AppendPodBytes(out, &seenVladByte);
        // MTDj: Chest Opening Auto-Filter Bitmask & Discard Mode
        AppendPodBytes(out, &chestAutoDiscardMask);
        AppendPodBytes(out, &chestAutoDiscardMode);
        // MTDk: Off-Banner 5* General Slots (8..24), Active Dual Banner Index & 50/50 Guarantee Flag
        AppendPodBytes(out, heroLevels + LEGACY_HERO_SLOT_COUNT, OFFBANNER_GENERAL_COUNT);
        AppendPodBytes(out, heroBreakthroughTier + LEGACY_HERO_SLOT_COUNT, OFFBANNER_GENERAL_COUNT);
        AppendPodBytes(out, heroExp + LEGACY_HERO_SLOT_COUNT, OFFBANNER_GENERAL_COUNT);
        AppendPodBytes(out, heroTalentLevel + LEGACY_HERO_SLOT_COUNT, OFFBANNER_GENERAL_COUNT);
        AppendPodBytes(out, heroTalentSeals + LEGACY_HERO_SLOT_COUNT, OFFBANNER_GENERAL_COUNT);
        AppendPodBytes(out, &activeDualBannerIdx);
        uint8_t guarByte = charBannerGuaranteedUp ? 1 : 0;
        AppendPodBytes(out, &guarByte);
        // MTDl: Extended Slots (704..767 for 17 Off-Banner 5* Generals & future slots) without shifting legacy MTDR/b/g
        constexpr int ext768 = UNIT_SLOT_CAP - SLOT_CAP_704;
        AppendPodBytes(out, &unitDeployCounts[SLOT_CAP_704], ext768);
        AppendPodBytes(out, &purchasedTroopsMask[11], 1);
        for (int i = 0; i < 4; i++) {
            AppendPodBytes(out, &unitDiffMasteryMask[i][11], 1);
        }
        AppendPodBytes(out, &equippedGearIds[SLOT_CAP_704][0], ext768 * 6);
        AppendPodBytes(out, &unitSkillLevel[SLOT_CAP_704], ext768);
        AppendPodBytes(out, &unitSkillLevels[SLOT_CAP_704][0], ext768 * 3);
        AppendPodBytes(out, &equippedTrainingCoreId[SLOT_CAP_704], ext768);
        AppendPodBytes(out, &battleLoadoutMask[11], 1);
        // MTDm: Part 0 12-20 clear flag + Part 1 Stage progress
        uint8_t p0Clr = part0Cleared1220 ? 1 : 0;
        int32_t p1Max = std::clamp(part1MaxUnlocked, 0, PART1_STAGE_COUNT - 1);
        AppendPodBytes(out, &p0Clr);
        AppendPodBytes(out, &p1Max);
        AppendPodBytes(out, &part1ClearedMask);
        // MTDn: Stage 1-1 opening cinematic seen flag
        uint8_t seen11Byte = seenStage11IntroCutscene ? 1 : 0;
        AppendPodBytes(out, &seen11Byte);
        // MTDo: 7-Chest Pity extension (slots 5..6) & 15-tier gear rarity marker
        AppendPodBytes(out, &gachaPityCounter[5], 2);
        uint8_t gearRarityV2 = 1;
        AppendPodBytes(out, &gearRarityV2);
        // MTDp: Raid Weekly (7/wk) & Monthly (30/mo) Quota + 12-Boss Cleared Mask
        AppendPodBytes(out, &raidWeekKey);
        AppendPodBytes(out, &raidMonthKey);
        AppendPodBytes(out, &raidWeeklyUsed);
        AppendPodBytes(out, &raidMonthlyUsed);
        AppendPodBytes(out, &raidBossClearedMask);
        // MTDq: 4-Tier Progressive Achievements (Bronze/Silver/Gold/Diamond)
        AppendPodBytes(out, achievementClaimedTier, ACHIEVEMENT_COUNT);
    }

    static bool isValidSaveMagic(uint32_t m) {
        if ((m & 0xFFFFFF00u) != 0x4D544400u) return false;
        uint32_t v = (m & 0xFFu);
        return (v >= '2' && v <= '9') || (v >= 'A' && v <= 'Z') || (v >= 'a' && v <= 'z');
    }

    struct SaveHeaderProbe {
        bool exists = false;
        bool valid = false;
        size_t byteSize = 0;
        uint32_t magic = 0;
        int treasury = 500;
        int wall = 0;
        int brk = 0;
        int maxStage = 0;
        uint32_t genMask = 0;

        bool hasProgress() const {
            return valid && (treasury != 500 || wall > 0 || brk != 0 || maxStage > 0 || genMask != 0);
        }
        bool isFreshStarter() const {
            return valid && treasury == 500 && wall == 0 && brk == 0 && maxStage == 0 && genMask == 0;
        }
        int score() const {
            if (!valid) return -1;
            int s = maxStage * 1000 + wall * 25 + brk * 50 + (genMask != 0 ? 500 : 0) + (treasury != 500 ? 200 : 0);
            if (byteSize > 24000) s += 100;
            return s;
        }
    };

    static SaveHeaderProbe ProbeSaveBytes(const uint8_t* data, size_t sz) {
        SaveHeaderProbe p{};
        p.byteSize = sz;
        if (!data || sz < 52) return p;
        std::memcpy(&p.magic, data + 0, 4);
        if (!isValidSaveMagic(p.magic)) return p;
        p.valid = true;
        std::memcpy(&p.treasury, data + 4, 4);
        std::memcpy(&p.wall, data + 8, 4);
        std::memcpy(&p.brk, data + 12, 4);
        std::memcpy(&p.maxStage, data + 16, 4);
        std::memcpy(&p.genMask, data + 48, 4);
        return p;
    }

    static SaveHeaderProbe ProbeSaveFile(const std::string& path) {
        SaveHeaderProbe p{};
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) return p;
        p.exists = true;
        fseek(f, 0, SEEK_END);
        long sz = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (sz >= 52 && sz < 64 * 1024 * 1024) {
            uint8_t hdr[52] = {};
            if (fread(hdr, 1, 52, f) == 52) {
                p = ProbeSaveBytes(hdr, (size_t)sz);
                p.exists = true;
            }
        } else if (sz > 0) {
            p.byteSize = (size_t)sz;
        }
        fclose(f);
        return p;
    }

    static bool ReadFileAllBytes(const std::string& path, std::vector<uint8_t>& out) {
        out.clear();
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) return false;
        fseek(f, 0, SEEK_END);
        long sz = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (sz <= 0 || sz >= 64 * 1024 * 1024) { fclose(f); return false; }
        out.resize((size_t)sz);
        size_t rd = fread(out.data(), 1, (size_t)sz, f);
        fclose(f);
        if (rd != (size_t)sz) { out.clear(); return false; }
        return true;
    }

    static bool WriteProtectedSaveBytes(const std::string& savePath, const std::vector<uint8_t>& buf, bool alsoUpdateSafe) {
        SaveHeaderProbe nextHdr = ProbeSaveBytes(buf.data(), buf.size());
        if (!nextHdr.valid) return false;

        SaveHeaderProbe curHdr = ProbeSaveFile(savePath);
        SaveHeaderProbe bakHdr = ProbeSaveFile(savePath + ".bak");
        SaveHeaderProbe safeHdr = ProbeSaveFile(savePath + ".safe");

        // Block accidental fresh starter (500G / Stage 0) writes when existing save/backup has progress
        if (nextHdr.isFreshStarter() && (curHdr.hasProgress() || bakHdr.hasProgress() || safeHdr.hasProgress())) {
            return false;
        }

        std::vector<uint8_t> prev;
        if (curHdr.valid && ReadFileAllBytes(savePath, prev)) {
            if (curHdr.hasProgress() || !bakHdr.hasProgress()) {
                std::string bakPath = savePath + ".bak";
                AtomicWriteFileBytes(bakPath.c_str(), prev.data(), prev.size());
            }
            if (curHdr.hasProgress() && (!safeHdr.exists || !safeHdr.hasProgress())) {
                std::string safePath = savePath + ".safe";
                AtomicWriteFileBytes(safePath.c_str(), prev.data(), prev.size());
            }
        }

        bool ok = AtomicWriteFileBytes(savePath.c_str(), buf.data(), buf.size());
        if (ok && nextHdr.hasProgress() && (alsoUpdateSafe || !safeHdr.exists || !safeHdr.hasProgress())) {
            std::string safePath = savePath + ".safe";
            AtomicWriteFileBytes(safePath.c_str(), buf.data(), buf.size());
        }
        return ok;
    }

    void saveGame() const {
        if (saveWriteLocked) return;
        std::vector<uint8_t> buf;
        buildSaveBytes(buf);
        WriteProtectedSaveBytes(getSaveFilePath(), buf, true);
    }

    void loadGame() {
        resetToFreshProfile();
        repairedNegativeTreasury = false;
        std::string savePath = getSaveFilePath();
        std::string bakPath  = savePath + ".bak";
        std::string safePath = savePath + ".safe";

        SaveHeaderProbe curHdr  = ProbeSaveFile(savePath);
        SaveHeaderProbe bakHdr  = ProbeSaveFile(bakPath);
        SaveHeaderProbe safeHdr = ProbeSaveFile(safePath);

        std::vector<std::string> candidates;
        if (curHdr.valid && !(curHdr.isFreshStarter() && (bakHdr.hasProgress() || safeHdr.hasProgress()))) {
            candidates.push_back(savePath);
        }
        if (bakHdr.valid && (!safeHdr.valid || bakHdr.score() >= safeHdr.score())) {
            candidates.push_back(bakPath);
            if (safeHdr.valid) candidates.push_back(safePath);
        } else {
            if (safeHdr.valid) candidates.push_back(safePath);
            if (bakHdr.valid)  candidates.push_back(bakPath);
        }
        if (curHdr.valid && (candidates.empty() || candidates.front() != savePath)) {
            candidates.push_back(savePath);
        }

        bool loadedFromBackup = false;
        bool loadedOk = false;
        for (const std::string& cand : candidates) {
            if (loadFromFile(cand)) {
                loadedOk = true;
                loadedFromBackup = (cand != savePath);
                break;
            }
            resetToFreshProfile();
        }

        if (!loadedOk) {
            if (curHdr.exists && curHdr.byteSize > 64) {
                std::vector<uint8_t> raw;
                if (ReadFileAllBytes(savePath, raw)) {
                    std::string corruptPath = savePath + ".corrupt";
                    AtomicWriteFileBytes(corruptPath.c_str(), raw.data(), raw.size());
                }
                saveWriteLocked = true;
            }
            loadSettingsConfig(false);
            syncDailyCheckInRollover();
            syncDailyBazaarRollover(false);
            refreshShopSales(false);
            return;
        }

        if (loadedFromBackup || repairedNegativeTreasury) {
            std::vector<uint8_t> healed;
            buildSaveBytes(healed);
            AtomicWriteFileBytes(savePath.c_str(), healed.data(), healed.size());
            AtomicWriteFileBytes(bakPath.c_str(), healed.data(), healed.size());
            AtomicWriteFileBytes(safePath.c_str(), healed.data(), healed.size());
        }
    }

    bool loadFromFile(const std::string& path) {
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) return false;
        appliedCoinDeflation1500x = false;
        uint32_t magic = 0;
        if (fread(&magic, sizeof(uint32_t), 1, f) != 1 || !isValidSaveMagic(magic)) {
            fclose(f);
            return false;
        }
        int32_t legacyTreasury32 = 500;
        if (fread(&legacyTreasury32, sizeof(int32_t), 1, f) == 1) {
            if (legacyTreasury32 < -100000000) {
                // Recover exact coin count lost when legacy 32-bit int wrapped around INT_MAX (>2.14B)
                treasury = static_cast<int64_t>(static_cast<uint32_t>(legacyTreasury32));
                repairedNegativeTreasury = true;
            } else if (legacyTreasury32 < 0) {
                treasury = 0;
                repairedNegativeTreasury = true;
            } else {
                treasury = static_cast<int64_t>(legacyTreasury32);
            }
        }
        fread(&castleWallLevel, sizeof(int), 1, f);
        int breakthroughInt = 0;
        fread(&breakthroughInt, sizeof(int), 1, f);
        isCastleBreakthrough = (breakthroughInt != 0);

        if (magic >= 0x4D544434) {
            if (fread(&maxUnlockedStage, sizeof(int), 1, f) == 1) {
                maxUnlockedStage = std::clamp(maxUnlockedStage, 0, TOTAL_CAMPAIGN_STAGES - 1);
            } else {
                maxUnlockedStage = 0;
            }
            int p1 = 0, p2 = 0, p3 = 0, p4 = 0, p5 = 0, p6 = 0, p7 = 0;
            if (fread(&p1, sizeof(int), 1, f) == 1) isPriestPurchased = (p1 != 0);
            if (fread(&p2, sizeof(int), 1, f) == 1) isShieldSmithPurchased = (p2 != 0);
            if (fread(&p3, sizeof(int), 1, f) == 1) isAegisKnightPurchased = (p3 != 0);
            if (fread(&p4, sizeof(int), 1, f) == 1) isChaplainPurchased = (p4 != 0);
            if (fread(&p5, sizeof(int), 1, f) == 1) isAlchemistUnlocked = (p5 != 0);
            if (fread(&p6, sizeof(int), 1, f) == 1) isWarDrummerUnlocked = (p6 != 0);
            if (magic >= 0x4D544435) {
                if (fread(&p7, sizeof(int), 1, f) == 1) isSkyRiderUnlocked = (p7 != 0);
            }
            if (magic >= 0x4D544436) {
                uint32_t gMask = 0, sOwned = 0, sEq = 0;
                if (fread(&gMask, sizeof(uint32_t), 1, f) == 1) unlockedGeneralsMask = gMask;
                if (fread(&sOwned, sizeof(uint32_t), 1, f) == 1 &&
                    fread(&sEq, sizeof(uint32_t), 1, f) == 1) {
                    g_skins.applyMasks(sOwned, sEq);
                }
            }
            if (magic >= 0x4D544437) {
                int diffInt = 0;
                if (fread(&diffInt, sizeof(int), 1, f) == 1) {
                    selectedDifficulty = static_cast<GameDifficulty>(std::clamp(diffInt, 0, 4));
                }
            }
            maxUnlockedStageByDiff[0] = maxUnlockedStage;
            if (magic >= 0x4D544438) {
                int loadedDiffStages[5] = { 0, 0, 0, 0, 0 };
                if (fread(loadedDiffStages, sizeof(int), 5, f) == 5) {
                    for (int i = 0; i < 5; i++) {
                        maxUnlockedStageByDiff[i] = std::clamp(loadedDiffStages[i], 0, TOTAL_CAMPAIGN_STAGES - 1);
                    }
                    maxUnlockedStage = std::max(maxUnlockedStage, maxUnlockedStageByDiff[0]);
                }
                if (magic == 0x4D544438) {
                    uint64_t loadedMasks[4] = { 0, 0, 0, 0 };
                    if (fread(loadedMasks, sizeof(uint64_t), 4, f) == 4) {
                        for (int i = 0; i < 4; i++) {
                            unitDiffMasteryMask[i][0] = loadedMasks[i];
                            unitDiffMasteryMask[i][1] = 0ULL;
                        }
                    }
                } else {
                    uint64_t loadedMasks[4][2] = { {0, 0}, {0, 0}, {0, 0}, {0, 0} };
                    if (fread(loadedMasks, sizeof(uint64_t), 8, f) == 8) {
                        for (int i = 0; i < 4; i++) {
                            unitDiffMasteryMask[i][0] = loadedMasks[i][0];
                            unitDiffMasteryMask[i][1] = loadedMasks[i][1];
                        }
                    }
                }
            }
        } else if (magic == 0x4D544433) {
            if (fread(&maxUnlockedStage, sizeof(int), 1, f) == 1) {
                maxUnlockedStage = std::clamp(maxUnlockedStage, 0, TOTAL_CAMPAIGN_STAGES - 1);
            } else {
                maxUnlockedStage = 0;
            }
            maxUnlockedStageByDiff[0] = maxUnlockedStage;
        } else {
            maxUnlockedStage = 0;
            maxUnlockedStageByDiff[0] = 0;
        }

        uint32_t numOptions = 0;
        if (fread(&numOptions, sizeof(uint32_t), 1, f) == 1 && numOptions > 0) {
            for (uint32_t oi = 0; oi < numOptions; oi++) {
                int lvl = 0;
                if (fread(&lvl, sizeof(int), 1, f) != 1) break;
                if (oi < options.size()) {
                    options[oi].level = std::clamp(lvl, 0, options[oi].maxLevel);
                }
            }
        }
        int loadedEqWeapon[6] = { -1, -1, -1, -1, -1, -1 };
        int loadedEqCat[4] = { -1, -1, -1, -1 };
        if (magic >= 0x4D544441) {
            uint64_t fullSkinOwned[3] = { 0ULL, 0ULL, 0ULL };
            if (fread(fullSkinOwned, sizeof(uint64_t), 3, f) == 3 &&
                fread(loadedEqWeapon, sizeof(int), 6, f) == 6 &&
                fread(loadedEqCat, sizeof(int), 4, f) == 4) {
                g_skins.applySavePayload(fullSkinOwned, loadedEqWeapon, loadedEqCat);
            }
        }
        if (magic >= 0x4D544442) {
            int wArch = 0;
            if (fread(&wArch, sizeof(int), 1, f) == 1) {
                wallArcherLevel = std::clamp(wArch, 0, (options.size() > 1 ? options[1].maxLevel : 10));
                if (options.size() > 1) options[1].level = wallArcherLevel;
            }
            uint8_t loadedCounts[128] = {};
            if (fread(loadedCounts, sizeof(uint8_t), 128, f) == 128) {
                for (int i = 0; i < 128; i++) {
                    if (loadedCounts[i] >= 1 && loadedCounts[i] <= 15) {
                        unitDeployCounts[i] = loadedCounts[i];
                    }
                }
            }
        }
        if (magic >= 0x4D544443) {
            int pCaravan = 0, pMint = 0;
            if (fread(&pCaravan, sizeof(int), 1, f) == 1) isGoldCaravanPurchased = (pCaravan != 0);
            if (fread(&pMint, sizeof(int), 1, f) == 1) isTreasuryMintPurchased = (pMint != 0);
            uint8_t extraCounts[64] = {};
            if (fread(extraCounts, sizeof(uint8_t), 64, f) == 64) {
                for (int i = 0; i < 64; i++) {
                    if (extraCounts[i] >= 1 && extraCounts[i] <= 15) {
                        unitDeployCounts[128 + i] = extraCounts[i];
                    }
                }
            }
            uint64_t extMasks[4] = {};
            if (fread(extMasks, sizeof(uint64_t), 4, f) == 4) {
                for (int i = 0; i < 4; i++) unitDiffMasteryMask[i][2] = extMasks[i];
            }
        }
        if (magic >= 0x4D544444) {
            uint32_t ultMask = 0;
            if (fread(&ultMask, sizeof(uint32_t), 1, f) == 1) {
                ultimateMilestonesMask = ultMask;
            }
        }
        if (magic >= 0x4D544445) {
            int pAirship = 0;
            if (fread(&pAirship, sizeof(int), 1, f) == 1) {
                isArcaneAirshipPurchased = (pAirship != 0);
            }
        }
        if (magic >= 0x4D544446) {
            uint64_t pMask[3] = { 0ULL, 0ULL, 0ULL };
            if (fread(pMask, sizeof(uint64_t), 3, f) == 3) {
                for (int i = 0; i < 3; i++) purchasedTroopsMask[i] = pMask[i];
            }
            int cPlays[6] = { 0, 0, 0, 0, 0, 0 };
            if (fread(cPlays, sizeof(int), 6, f) == 6) {
                for (int i = 0; i < 6; i++) casinoFirstFivePlays[i] = cPlays[i];
            }
        }
        if (magic >= 0x4D544447) {
            double pt = 0.0;
            if (fread(&pt, sizeof(double), 1, f) == 1 && pt >= 0.0) {
                totalPlayTimeSec = pt;
            }
            int64_t ts = 0;
            if (fread(&ts, sizeof(int64_t), 1, f) == 1 && ts > 0) {
                lastSavedUnixTime = ts;
            }
        }
        if (magic >= 0x4D544448) {
            uint8_t extraCounts384[LEGACY_SLOT_CAP - 192] = {};
            if (fread(extraCounts384, sizeof(uint8_t), LEGACY_SLOT_CAP - 192, f) == (size_t)(LEGACY_SLOT_CAP - 192)) {
                for (int i = 0; i < LEGACY_SLOT_CAP - 192; i++) {
                    if (extraCounts384[i] >= 1 && extraCounts384[i] <= 15) {
                        unitDeployCounts[192 + i] = extraCounts384[i];
                    }
                }
            }
            uint64_t pMaskExt[3] = { 0ULL, 0ULL, 0ULL };
            if (fread(pMaskExt, sizeof(uint64_t), 3, f) == 3) {
                for (int i = 0; i < 3; i++) purchasedTroopsMask[3 + i] = pMaskExt[i];
            }
            for (int b = 0; b < 4; b++) {
                uint64_t mExt[3] = { 0ULL, 0ULL, 0ULL };
                if (fread(mExt, sizeof(uint64_t), 3, f) == 3) {
                    for (int w = 0; w < 3; w++) unitDiffMasteryMask[b][3 + w] = mExt[w];
                }
            }
        }
        if (magic >= 0x4D544449) {
            uint32_t nextUid = 1, gearCnt = 0;
            if (fread(&nextUid, sizeof(uint32_t), 1, f) == 1) gearNextUid = std::max(1u, nextUid);
            if (fread(&gearCnt, sizeof(uint32_t), 1, f) == 1 && gearCnt <= MAX_GEAR_INVENTORY) {
                gearInventory.resize(gearCnt);
                if (gearCnt > 0) {
                    if (fread(gearInventory.data(), sizeof(GearItem), gearCnt, f) != gearCnt) {
                        gearInventory.clear();
                    } else if (magic < 0x4D544454) {
                        for (auto& gi : gearInventory) {
                            gi.enhanceLevel = 0;
                            gi.gearFlags = 0;
                        }
                    } else {
                        for (auto& gi : gearInventory) {
                            if (gi.enhanceLevel > 20) gi.enhanceLevel = 20;
                        }
                    }
                }
            }
            if (fread(&equippedGearIds[0][0], sizeof(uint32_t), LEGACY_SLOT_CAP * 6, f) != (size_t)(LEGACY_SLOT_CAP * 6)) {
                std::memset(equippedGearIds, 0, sizeof(equippedGearIds));
            }
        }
        if (magic >= 0x4D54444A) {
            uint64_t extraSkinMask = 0ULL;
            int64_t freeHour = 0;
            if (fread(&extraSkinMask, sizeof(uint64_t), 1, f) == 1) {
                g_skins.applyExtraOwnedMask64(extraSkinMask, loadedEqWeapon, loadedEqCat);
            }
            if (fread(&freeHour, sizeof(int64_t), 1, f) == 1) {
                lastFreeSkinGachaHour = freeHour;
            }
        }
        if (magic >= 0x4D54444B) {
            uint8_t skLvls[LEGACY_SLOT_CAP] = {};
            if (fread(skLvls, sizeof(uint8_t), LEGACY_SLOT_CAP, f) == LEGACY_SLOT_CAP) {
                for (int i = 0; i < LEGACY_SLOT_CAP; i++) {
                    uint8_t legacyLv = std::min<uint8_t>(10, skLvls[i]);
                    unitSkillLevel[i] = legacyLv;
                    unitSkillLevels[i][0] = legacyLv;
                    unitSkillLevels[i][1] = legacyLv;
                    unitSkillLevels[i][2] = legacyLv;
                }
            }
        }
        if (magic >= 0x4D54444C) {
            constexpr int extN = SLOT_CAP_512 - LEGACY_SLOT_CAP;
            uint8_t extDc[extN] = {};
            if (fread(extDc, sizeof(uint8_t), extN, f) == (size_t)extN) {
                for (int i = 0; i < extN; i++) {
                    if (extDc[i] >= 1 && extDc[i] <= 15) unitDeployCounts[LEGACY_SLOT_CAP + i] = extDc[i];
                }
            }
            uint64_t pMask512[2] = {};
            if (fread(pMask512, sizeof(uint64_t), 2, f) == 2) {
                purchasedTroopsMask[6] = pMask512[0];
                purchasedTroopsMask[7] = pMask512[1];
            }
            for (int b = 0; b < 4; b++) {
                uint64_t m512[2] = {};
                if (fread(m512, sizeof(uint64_t), 2, f) == 2) {
                    unitDiffMasteryMask[b][6] = m512[0];
                    unitDiffMasteryMask[b][7] = m512[1];
                }
            }
            fread(&equippedGearIds[LEGACY_SLOT_CAP][0], sizeof(uint32_t), extN * 6, f);
            uint8_t extSk[extN] = {};
            if (fread(extSk, sizeof(uint8_t), extN, f) == (size_t)extN) {
                for (int i = 0; i < extN; i++) {
                    uint8_t lv = std::min<uint8_t>(10, extSk[i]);
                    unitSkillLevel[LEGACY_SLOT_CAP + i] = lv;
                    unitSkillLevels[LEGACY_SLOT_CAP + i][0] = lv;
                    unitSkillLevels[LEGACY_SLOT_CAP + i][1] = lv;
                    unitSkillLevels[LEGACY_SLOT_CAP + i][2] = lv;
                }
            }
            fread(&shopSaleHourBucket, sizeof(int64_t), 1, f);
            fread(&shopSaleRerollCount, sizeof(uint32_t), 1, f);
            fread(shopSaleUnitIdx, sizeof(int), 5, f);
            fread(shopSaleDiscountPct, sizeof(uint8_t), 5, f);
        }
        if (magic >= 0x4D54444D) {
            uint8_t loadedSk3[SLOT_CAP_512][3] = {};
            if (fread(&loadedSk3[0][0], sizeof(uint8_t), SLOT_CAP_512 * 3, f) == (size_t)(SLOT_CAP_512 * 3)) {
                for (int i = 0; i < SLOT_CAP_512; i++) {
                    for (int s = 0; s < 3; s++) unitSkillLevels[i][s] = std::min<uint8_t>(10, loadedSk3[i][s]);
                    unitSkillLevel[i] = unitSkillLevels[i][0];
                }
            }
            fread(&mailClaimedMask, sizeof(uint32_t), 1, f);
            fread(&checkInClaimedMask, sizeof(uint8_t), 1, f);
            fread(&checkInUnlockedDays, sizeof(int), 1, f);
            fread(&lastCheckInEpochDay, sizeof(int64_t), 1, f);
            float mv = cfgMasterVol, bv = cfgBgmVol, sv = cfgSfxVol;
            int mutedInt = cfgMuted ? 1 : 0, dm = cfgDisplayModeIdx;
            if (fread(&mv, sizeof(float), 1, f) == 1) cfgMasterVol = std::clamp(mv, 0.0f, 1.0f);
            if (fread(&bv, sizeof(float), 1, f) == 1) cfgBgmVol = std::clamp(bv, 0.0f, 1.0f);
            if (fread(&sv, sizeof(float), 1, f) == 1) cfgSfxVol = std::clamp(sv, 0.0f, 1.0f);
            if (fread(&mutedInt, sizeof(int), 1, f) == 1) cfgMuted = (mutedInt != 0);
            if (fread(&dm, sizeof(int), 1, f) == 1) cfgDisplayModeIdx = std::clamp(dm, 0, 4);
        }
        if (magic == 0x4D54444E) {
            fread(gachaPityCounter, sizeof(int), 3, f);
        } else if (magic >= 0x4D54444F) {
            fread(gachaPityCounter, sizeof(int), 5, f);
        }
        for (int p = 0; p < 5; p++) {
            gachaPityCounter[p] = std::clamp(gachaPityCounter[p], 0, 74);
        }
        if (magic >= 0x4D544450) {
            constexpr int ext640 = SLOT_CAP_640 - SLOT_CAP_512;
            uint8_t extDc640[ext640] = {};
            if (fread(extDc640, sizeof(uint8_t), ext640, f) == (size_t)ext640) {
                for (int i = 0; i < ext640; i++) {
                    if (extDc640[i] >= 1 && extDc640[i] <= 15) unitDeployCounts[SLOT_CAP_512 + i] = extDc640[i];
                }
            }
            uint64_t pMask640[2] = {};
            if (fread(pMask640, sizeof(uint64_t), 2, f) == 2) {
                purchasedTroopsMask[8] = pMask640[0];
                purchasedTroopsMask[9] = pMask640[1];
            }
            for (int b = 0; b < 4; b++) {
                uint64_t m640[2] = {};
                if (fread(m640, sizeof(uint64_t), 2, f) == 2) {
                    unitDiffMasteryMask[b][8] = m640[0];
                    unitDiffMasteryMask[b][9] = m640[1];
                }
            }
            fread(&equippedGearIds[SLOT_CAP_512][0], sizeof(uint32_t), ext640 * 6, f);
            uint8_t extSk640[ext640] = {};
            if (fread(extSk640, sizeof(uint8_t), ext640, f) == (size_t)ext640) {
                for (int i = 0; i < ext640; i++) {
                    unitSkillLevel[SLOT_CAP_512 + i] = std::min<uint8_t>(10, extSk640[i]);
                }
            }
            uint8_t loadedSk640[ext640][3] = {};
            if (fread(&loadedSk640[0][0], sizeof(uint8_t), ext640 * 3, f) == (size_t)(ext640 * 3)) {
                for (int i = 0; i < ext640; i++) {
                    for (int s = 0; s < 3; s++) unitSkillLevels[SLOT_CAP_512 + i][s] = std::min<uint8_t>(10, loadedSk640[i][s]);
                    unitSkillLevel[SLOT_CAP_512 + i] = unitSkillLevels[SLOT_CAP_512 + i][0];
                }
            }
        }
        if (magic >= 0x4D544451) {
            uint32_t subMask = 0;
            if (fread(&subMask, sizeof(uint32_t), 1, f) == 1) {
                subStageClearedMask = subMask;
            }
        }
        bool legacyMtdkWide768 = false;
        if (magic == 0x4D54446B) {
            long mtdrStart = ftell(f);
            if (mtdrStart >= 0 && fseek(f, 0, SEEK_END) == 0) {
                long fileEnd = ftell(f);
                fseek(f, mtdrStart, SEEK_SET);
                if (fileEnd > mtdrStart) {
                    size_t remBytes = static_cast<size_t>(fileEnd - mtdrStart);
                    constexpr size_t tail704Bytes =
                        ((SLOT_CAP_704 - SLOT_CAP_640) * (1 + 6 * 4 + 1 + 3) + 8 + 32) +
                        (1 + 24 + 14 + 7 + 56 + 128 + 128 + 16 + 768 + 8 + sizeof(DailyBazaarOffer) * DAILY_BAZAAR_COUNT + 1 + 40 + 8) +
                        (4 + 4 + SLOT_CAP_704 * 4 + sizeof(TrainingSessionState)) +
                        (MAX_TRAINING_MENTORS * 4 + 1) +
                        1 + (2 + 1 + 8) +
                        (LEGACY_HERO_SLOT_COUNT * (1 + 2) + 17) +
                        (1 + (SLOT_CAP_704 / 64) * 8) +
                        (8 + 4 + 4 + 8 + 7 * 4) +
                        (4 + 8 + 4 + 4 + 8 + 4 + 4 + 32 + 32 + 4 + 4 + 1) +
                        (2 + 1) +
                        (OFFBANNER_GENERAL_COUNT * (2 + 1 + 8 + 1 + 2) + 2);
                    constexpr size_t tail768BugDelta = (UNIT_SLOT_CAP - SLOT_CAP_704) * (1 + 6 * 4 + 1 + 3 + 4) + ((UNIT_SLOT_CAP - SLOT_CAP_704) / 64) * 8;
                    if (remBytes >= tail704Bytes + tail768BugDelta &&
                        ((remBytes - (tail704Bytes + tail768BugDelta)) % sizeof(TrainingCore) == 0)) {
                        legacyMtdkWide768 = true;
                    }
                }
            }
        }
        if (magic >= 0x4D544452) {
            const int ext704 = legacyMtdkWide768 ? (UNIT_SLOT_CAP - SLOT_CAP_640) : (SLOT_CAP_704 - SLOT_CAP_640);
            uint8_t extDc704[UNIT_SLOT_CAP - SLOT_CAP_640] = {};
            if (fread(extDc704, sizeof(uint8_t), ext704, f) == (size_t)ext704) {
                for (int i = 0; i < ext704; i++) {
                    if (extDc704[i] >= 1 && extDc704[i] <= 15) unitDeployCounts[SLOT_CAP_640 + i] = extDc704[i];
                }
            }
            uint64_t pMask704 = 0ULL;
            if (fread(&pMask704, sizeof(uint64_t), 1, f) == 1) {
                purchasedTroopsMask[10] = pMask704;
            }
            for (int b = 0; b < 4; b++) {
                uint64_t m704 = 0ULL;
                if (fread(&m704, sizeof(uint64_t), 1, f) == 1) {
                    unitDiffMasteryMask[b][10] = m704;
                }
            }
            fread(&equippedGearIds[SLOT_CAP_640][0], sizeof(uint32_t), ext704 * 6, f);
            uint8_t extSk704[UNIT_SLOT_CAP - SLOT_CAP_640] = {};
            if (fread(extSk704, sizeof(uint8_t), ext704, f) == (size_t)ext704) {
                for (int i = 0; i < ext704; i++) {
                    unitSkillLevel[SLOT_CAP_640 + i] = std::min<uint8_t>(10, extSk704[i]);
                }
            }
            uint8_t loadedSk704[UNIT_SLOT_CAP - SLOT_CAP_640][3] = {};
            if (fread(&loadedSk704[0][0], sizeof(uint8_t), ext704 * 3, f) == (size_t)(ext704 * 3)) {
                for (int i = 0; i < ext704; i++) {
                    for (int s = 0; s < 3; s++) unitSkillLevels[SLOT_CAP_640 + i][s] = std::min<uint8_t>(10, loadedSk704[i][s]);
                    unitSkillLevel[SLOT_CAP_640 + i] = unitSkillLevels[SLOT_CAP_640 + i][0];
                }
            }
        }
        if (magic >= 0x4D544453) {
            uint8_t np = 0;
            if (fread(&np, sizeof(uint8_t), 1, f) == 1) {
                isNenePossessed = (np != 0);
            }
        }
        if (magic >= 0x4D544454) {
            fread(&forgeDust, sizeof(uint64_t), 1, f);
            fread(&heroEnhCrystals, sizeof(uint64_t), 1, f);
            fread(&heroExpBank, sizeof(uint64_t), 1, f);
            if (fread(heroLevels, sizeof(uint16_t), 7, f) == 7) {
                for (int i = 0; i < 7; i++) heroLevels[i] = (uint16_t)std::clamp<int>(heroLevels[i], 1, MAX_HERO_LEVEL);
            }
            if (fread(heroBreakthroughTier, sizeof(uint8_t), 7, f) == 7) {
                for (int i = 0; i < 7; i++) heroBreakthroughTier[i] = (uint8_t)std::clamp<int>(heroBreakthroughTier[i], 0, MAX_HERO_BREAKTHROUGH);
            }
            fread(heroExp, sizeof(uint64_t), 7, f);
        }
        if (magic >= 0x4D544455) {
            fread(materialBag, sizeof(uint64_t), 16, f);
        }
        if (magic >= 0x4D544456) {
            fread(&materialBag[16], sizeof(uint64_t), 16, f);
            if (fread(&farmStamina, sizeof(int), 1, f) == 1) {
                farmStamina = std::clamp(farmStamina, 0, MAX_FARM_STAMINA);
            }
            if (fread(&farmReserveStamina, sizeof(int), 1, f) == 1) {
                farmReserveStamina = std::clamp(farmReserveStamina, 0, MAX_FARM_RESERVE);
            }
            fread(&lastStaminaUnixTime, sizeof(int64_t), 1, f);
        }
        if (magic >= 0x4D544457) {
            fread(&materialBag[32], sizeof(uint64_t), 96, f);
        }
        if (magic >= 0x4D544458) {
            fread(&dailyBazaarEpochDay, sizeof(int64_t), 1, f);
            fread(dailyBazaar, sizeof(DailyBazaarOffer), DAILY_BAZAAR_COUNT, f);
        }
        if (magic >= 0x4D544459) {
            uint8_t sc = 0;
            if (fread(&sc, sizeof(uint8_t), 1, f) == 1) {
                hasSeenCasinoGuide = (sc != 0);
            }
        }
        if (magic >= 0x4D54445A) {
            fread(heroExpBooks, sizeof(uint64_t), 5, f);
        }
        if (magic >= 0x4D544461) {
            int64_t t64 = 0;
            if (fread(&t64, sizeof(int64_t), 1, f) == 1) {
                treasury = t64;
            }
        }
        if (magic >= 0x4D544462) {
            uint32_t nextCid = 1, coreCnt = 0;
            if (fread(&nextCid, sizeof(uint32_t), 1, f) == 1) trainingCoreNextUid = std::max(1u, nextCid);
            if (fread(&coreCnt, sizeof(uint32_t), 1, f) == 1 && coreCnt <= MAX_TRAINING_CORES) {
                trainingCores.resize(coreCnt);
                if (coreCnt > 0 && fread(trainingCores.data(), sizeof(TrainingCore), coreCnt, f) != coreCnt) {
                    trainingCores.clear();
                }
            }
            const size_t eqCoreCount = legacyMtdkWide768 ? (size_t)UNIT_SLOT_CAP : (size_t)SLOT_CAP_704;
            if (fread(equippedTrainingCoreId, sizeof(uint32_t), eqCoreCount, f) != eqCoreCount) {
                std::memset(equippedTrainingCoreId, 0, sizeof(equippedTrainingCoreId));
            }
            if (fread(&trainingSession, sizeof(TrainingSessionState), 1, f) == 1) {
                trainingSession.turn = std::min<uint8_t>(TRAINING_TOTAL_TURNS, trainingSession.turn);
                trainingSession.energy = std::min<uint8_t>(100, trainingSession.energy);
                trainingSession.mood = std::min<uint8_t>(4, trainingSession.mood);
                trainingSession.isAngry = (trainingSession.isAngry != 0) ? 1 : 0;
                trainingSession.badStatus = std::min<uint8_t>(3, trainingSession.badStatus);
            } else {
                trainingSession = TrainingSessionState{};
            }
        }
        if (magic >= 0x4D544463) {
            if (fread(trainingMentorSlots, sizeof(uint16_t), MAX_TRAINING_MENTORS, f) != MAX_TRAINING_MENTORS) {
                std::memset(trainingMentorSlots, 0, sizeof(trainingMentorSlots));
            }
            if (fread(activeTrainingMentors, sizeof(uint16_t), MAX_TRAINING_MENTORS, f) != MAX_TRAINING_MENTORS) {
                std::memset(activeTrainingMentors, 0, sizeof(activeTrainingMentors));
            }
            if (fread(&trainingBadStatusTurns, sizeof(uint8_t), 1, f) != 1) {
                trainingBadStatusTurns = 0;
            }
        }
        if (magic >= 0x4D544464) {
            uint8_t defl = 0;
            if (fread(&defl, sizeof(uint8_t), 1, f) == 1) {
                appliedCoinDeflation1500x = (defl != 0);
            }
        }
        if (magic >= 0x4D544465) {
            if (fread(&heroLevels[7], sizeof(uint16_t), 1, f) == 1) {
                heroLevels[7] = (uint16_t)std::clamp<int>(heroLevels[7], 1, MAX_HERO_LEVEL);
            }
            if (fread(&heroBreakthroughTier[7], sizeof(uint8_t), 1, f) == 1) {
                heroBreakthroughTier[7] = (uint8_t)std::clamp<int>(heroBreakthroughTier[7], 0, MAX_HERO_BREAKTHROUGH);
            }
            fread(&heroExp[7], sizeof(uint64_t), 1, f);
        }
        if (magic >= 0x4D544466) {
            if (fread(heroTalentLevel, sizeof(uint8_t), LEGACY_HERO_SLOT_COUNT, f) == LEGACY_HERO_SLOT_COUNT) {
                for (int i = 0; i < LEGACY_HERO_SLOT_COUNT; i++) {
                    heroTalentLevel[i] = (uint8_t)std::clamp<int>(heroTalentLevel[i], 0, 6);
                }
            } else {
                std::memset(heroTalentLevel, 0, sizeof(heroTalentLevel));
            }
            if (fread(heroTalentSeals, sizeof(uint16_t), LEGACY_HERO_SLOT_COUNT, f) != LEGACY_HERO_SLOT_COUNT) {
                std::memset(heroTalentSeals, 0, sizeof(heroTalentSeals));
            }
            if (fread(&recruitRollCount, sizeof(uint32_t), 1, f) != 1) recruitRollCount = 0;
            recruitRollCount %= RECRUIT_TICKET_THRESHOLD;
            if (fread(&recruitTotalRolls, sizeof(uint32_t), 1, f) != 1) recruitTotalRolls = 0;
            if (fread(&generalRecruitTickets, sizeof(uint32_t), 1, f) != 1) generalRecruitTickets = 0;
            if (fread(&recruitPasses, sizeof(uint32_t), 1, f) != 1) recruitPasses = 0;
            if (fread(&recruitFocusGeneralIdx, sizeof(uint8_t), 1, f) == 1) {
                recruitFocusGeneralIdx = (uint8_t)std::clamp<int>(recruitFocusGeneralIdx, 0, HERO_SLOT_COUNT - 1);
            } else {
                recruitFocusGeneralIdx = 7;
            }
        }
        if (magic >= 0x4D544467) {
            uint8_t loByte = 0;
            if (fread(&loByte, sizeof(uint8_t), 1, f) == 1) battleLoadoutCustom = (loByte != 0);
            else battleLoadoutCustom = false;
            const size_t loWords = legacyMtdkWide768 ? (size_t)(UNIT_SLOT_CAP / 64) : (size_t)(SLOT_CAP_704 / 64);
            if (fread(battleLoadoutMask, sizeof(uint64_t), loWords, f) != loWords) {
                std::memset(battleLoadoutMask, 0, sizeof(battleLoadoutMask));
                battleLoadoutCustom = false;
            }
        } else {
            battleLoadoutCustom = false;
            std::memset(battleLoadoutMask, 0, sizeof(battleLoadoutMask));
        }
        if (magic >= 0x4D544468) {
            if (fread(&astralStones, sizeof(uint64_t), 1, f) != 1) astralStones = 0;
            if (fread(&charBannerPity, sizeof(uint32_t), 1, f) != 1) charBannerPity = 0;
            if (fread(&weaponBannerPity, sizeof(uint32_t), 1, f) != 1) weaponBannerPity = 0;
            if (fread(&dailyQuestEpochDay, sizeof(int64_t), 1, f) != 1) dailyQuestEpochDay = -1;
            if (fread(&dailyQuestClaimedMask, sizeof(uint32_t), 1, f) != 1) dailyQuestClaimedMask = 0;
            if (fread(&dailyStagesCleared, sizeof(uint32_t), 1, f) != 1) dailyStagesCleared = 0;
            if (fread(&dailyRecruitRolls, sizeof(uint32_t), 1, f) != 1) dailyRecruitRolls = 0;
            if (fread(&dailyUpgradesDone, sizeof(uint32_t), 1, f) != 1) dailyUpgradesDone = 0;
            if (fread(&achievementClaimedMask, sizeof(uint32_t), 1, f) != 1) achievementClaimedMask = 0;
            if (fread(&totalStagesCleared, sizeof(uint32_t), 1, f) != 1) totalStagesCleared = 0;
            if (fread(&totalWeaponsPulled, sizeof(uint32_t), 1, f) != 1) totalWeaponsPulled = 0;
        } else {
            astralStones = 0;
            charBannerPity = 0;
            weaponBannerPity = 0;
            dailyQuestEpochDay = -1;
            dailyQuestClaimedMask = 0;
            dailyStagesCleared = 0;
            dailyRecruitRolls = 0;
            dailyUpgradesDone = 0;
            achievementClaimedMask = 0;
            totalStagesCleared = 0;
            totalWeaponsPulled = 0;
        }
        if (magic >= 0x4D544469) {
            if (fread(&citadelLevel, sizeof(int), 1, f) != 1) citadelLevel = 1;
            citadelLevel = std::clamp(citadelLevel, 1, MAX_CITADEL_LEVEL);
            if (fread(&citadelExp, sizeof(uint64_t), 1, f) != 1) citadelExp = 0;
            if (fread(&citadelRewardClaimedUpTo, sizeof(int), 1, f) != 1) citadelRewardClaimedUpTo = 1;
            citadelRewardClaimedUpTo = std::clamp(citadelRewardClaimedUpTo, 1, citadelLevel);
            if (fread(&mainQuestClaimedMask, sizeof(uint32_t), 1, f) != 1) mainQuestClaimedMask = 0;
            if (fread(&achievementClaimedMask64, sizeof(uint64_t), 1, f) != 1) achievementClaimedMask64 = (uint64_t)achievementClaimedMask;
            if (fread(&totalBossesCleared, sizeof(uint32_t), 1, f) != 1) totalBossesCleared = 0;
            if (fread(&totalFarmsCleared, sizeof(uint32_t), 1, f) != 1) totalFarmsCleared = 0;
            if (fread(seenPreStoryMask, sizeof(uint64_t), 4, f) != 4) std::memset(seenPreStoryMask, 0, sizeof(seenPreStoryMask));
            if (fread(seenPostStoryMask, sizeof(uint64_t), 4, f) != 4) std::memset(seenPostStoryMask, 0, sizeof(seenPostStoryMask));
            if (fread(&seenSubPreStoryMask, sizeof(uint32_t), 1, f) != 1) seenSubPreStoryMask = 0;
            if (fread(&seenSubPostStoryMask, sizeof(uint32_t), 1, f) != 1) seenSubPostStoryMask = 0;
            uint8_t seenVladByte = 0;
            if (fread(&seenVladByte, sizeof(uint8_t), 1, f) == 1) seenVladCutscene = (seenVladByte != 0);
            else seenVladCutscene = false;
        } else {
            citadelLevel = 1;
            citadelExp = 0;
            citadelRewardClaimedUpTo = 1;
            mainQuestClaimedMask = 0;
            achievementClaimedMask64 = (uint64_t)achievementClaimedMask;
            totalBossesCleared = 0;
            totalFarmsCleared = 0;
            std::memset(seenPreStoryMask, 0, sizeof(seenPreStoryMask));
            std::memset(seenPostStoryMask, 0, sizeof(seenPostStoryMask));
            seenSubPreStoryMask = 0;
            seenSubPostStoryMask = 0;
            seenVladCutscene = false;
            seenStage11IntroCutscene = false;
        }
        if (magic >= 0x4D54446A) {
            if (fread(&chestAutoDiscardMask, sizeof(uint16_t), 1, f) != 1) chestAutoDiscardMask = 0;
            if (fread(&chestAutoDiscardMode, sizeof(uint8_t), 1, f) != 1) chestAutoDiscardMode = 0;
            chestAutoDiscardMask &= 0x7FFFu;
            if (chestAutoDiscardMode > 1) chestAutoDiscardMode = 0;
        } else {
            chestAutoDiscardMask = 0;
            chestAutoDiscardMode = 0;
        }
        if (magic >= 0x4D54446B) {
            if (fread(heroLevels + LEGACY_HERO_SLOT_COUNT, sizeof(uint16_t), OFFBANNER_GENERAL_COUNT, f) == OFFBANNER_GENERAL_COUNT) {
                for (int i = LEGACY_HERO_SLOT_COUNT; i < HERO_SLOT_COUNT; i++) {
                    heroLevels[i] = (uint16_t)std::clamp<int>(heroLevels[i], 1, MAX_HERO_LEVEL);
                }
            } else {
                for (int i = LEGACY_HERO_SLOT_COUNT; i < HERO_SLOT_COUNT; i++) heroLevels[i] = 1;
            }
            if (fread(heroBreakthroughTier + LEGACY_HERO_SLOT_COUNT, sizeof(uint8_t), OFFBANNER_GENERAL_COUNT, f) == OFFBANNER_GENERAL_COUNT) {
                for (int i = LEGACY_HERO_SLOT_COUNT; i < HERO_SLOT_COUNT; i++) {
                    heroBreakthroughTier[i] = (uint8_t)std::clamp<int>(heroBreakthroughTier[i], 0, MAX_HERO_BREAKTHROUGH);
                }
            } else {
                std::memset(heroBreakthroughTier + LEGACY_HERO_SLOT_COUNT, 0, OFFBANNER_GENERAL_COUNT * sizeof(uint8_t));
            }
            if (fread(heroExp + LEGACY_HERO_SLOT_COUNT, sizeof(uint64_t), OFFBANNER_GENERAL_COUNT, f) != OFFBANNER_GENERAL_COUNT) {
                std::memset(heroExp + LEGACY_HERO_SLOT_COUNT, 0, OFFBANNER_GENERAL_COUNT * sizeof(uint64_t));
            }
            if (fread(heroTalentLevel + LEGACY_HERO_SLOT_COUNT, sizeof(uint8_t), OFFBANNER_GENERAL_COUNT, f) == OFFBANNER_GENERAL_COUNT) {
                for (int i = LEGACY_HERO_SLOT_COUNT; i < HERO_SLOT_COUNT; i++) {
                    heroTalentLevel[i] = (uint8_t)std::clamp<int>(heroTalentLevel[i], 0, 6);
                }
            } else {
                std::memset(heroTalentLevel + LEGACY_HERO_SLOT_COUNT, 0, OFFBANNER_GENERAL_COUNT * sizeof(uint8_t));
            }
            if (fread(heroTalentSeals + LEGACY_HERO_SLOT_COUNT, sizeof(uint16_t), OFFBANNER_GENERAL_COUNT, f) != OFFBANNER_GENERAL_COUNT) {
                std::memset(heroTalentSeals + LEGACY_HERO_SLOT_COUNT, 0, OFFBANNER_GENERAL_COUNT * sizeof(uint16_t));
            }
            if (fread(&activeDualBannerIdx, sizeof(uint8_t), 1, f) == 1) {
                activeDualBannerIdx = (uint8_t)std::clamp<int>(activeDualBannerIdx, 0, DUAL_BANNER_COUNT - 1);
            } else {
                activeDualBannerIdx = 0;
            }
            uint8_t guarByte = 0;
            if (fread(&guarByte, sizeof(uint8_t), 1, f) == 1) charBannerGuaranteedUp = (guarByte != 0);
            else charBannerGuaranteedUp = false;
        } else {
            for (int i = LEGACY_HERO_SLOT_COUNT; i < HERO_SLOT_COUNT; i++) {
                heroLevels[i] = 1;
                heroBreakthroughTier[i] = 0;
                heroExp[i] = 0;
                heroTalentLevel[i] = 0;
                heroTalentSeals[i] = 0;
            }
            activeDualBannerIdx = 0;
            charBannerGuaranteedUp = false;
        }
        if (magic >= 0x4D54446C) {
            constexpr int ext768 = UNIT_SLOT_CAP - SLOT_CAP_704;
            uint8_t extDc768[ext768] = {};
            if (fread(extDc768, sizeof(uint8_t), ext768, f) == (size_t)ext768) {
                for (int i = 0; i < ext768; i++) {
                    if (extDc768[i] >= 1 && extDc768[i] <= 15) unitDeployCounts[SLOT_CAP_704 + i] = extDc768[i];
                }
            }
            uint64_t pMask768 = 0ULL;
            if (fread(&pMask768, sizeof(uint64_t), 1, f) == 1) {
                purchasedTroopsMask[11] = pMask768;
            }
            for (int b = 0; b < 4; b++) {
                uint64_t m768 = 0ULL;
                if (fread(&m768, sizeof(uint64_t), 1, f) == 1) {
                    unitDiffMasteryMask[b][11] = m768;
                }
            }
            fread(&equippedGearIds[SLOT_CAP_704][0], sizeof(uint32_t), ext768 * 6, f);
            uint8_t extSk768[ext768] = {};
            if (fread(extSk768, sizeof(uint8_t), ext768, f) == (size_t)ext768) {
                for (int i = 0; i < ext768; i++) {
                    unitSkillLevel[SLOT_CAP_704 + i] = std::min<uint8_t>(10, extSk768[i]);
                }
            }
            uint8_t loadedSk768[ext768][3] = {};
            if (fread(&loadedSk768[0][0], sizeof(uint8_t), ext768 * 3, f) == (size_t)(ext768 * 3)) {
                for (int i = 0; i < ext768; i++) {
                    for (int s = 0; s < 3; s++) unitSkillLevels[SLOT_CAP_704 + i][s] = std::min<uint8_t>(10, loadedSk768[i][s]);
                    unitSkillLevel[SLOT_CAP_704 + i] = unitSkillLevels[SLOT_CAP_704 + i][0];
                }
            }
            if (fread(&equippedTrainingCoreId[SLOT_CAP_704], sizeof(uint32_t), ext768, f) != (size_t)ext768) {
                std::memset(&equippedTrainingCoreId[SLOT_CAP_704], 0, (size_t)ext768 * sizeof(uint32_t));
            }
            uint64_t loMask768 = 0ULL;
            if (fread(&loMask768, sizeof(uint64_t), 1, f) == 1) {
                battleLoadoutMask[11] = loMask768;
            }
        }
        if (magic >= 0x4D54446D) {
            uint8_t p0Clr = 0;
            int32_t p1Max = 0;
            uint32_t p1Mask = 0u;
            if (fread(&p0Clr, sizeof(uint8_t), 1, f) == 1) part0Cleared1220 = (p0Clr != 0);
            else part0Cleared1220 = false;
            if (fread(&p1Max, sizeof(int32_t), 1, f) == 1) part1MaxUnlocked = std::clamp<int>(p1Max, 0, PART1_STAGE_COUNT - 1);
            else part1MaxUnlocked = 0;
            if (fread(&p1Mask, sizeof(uint32_t), 1, f) == 1) part1ClearedMask = p1Mask;
            else part1ClearedMask = 0u;
        } else {
            part0Cleared1220 = false;
            part1MaxUnlocked = 0;
            part1ClearedMask = 0u;
        }
        if (magic >= 0x4D54446E) {
            uint8_t seen11Byte = 0;
            if (fread(&seen11Byte, sizeof(uint8_t), 1, f) == 1) seenStage11IntroCutscene = (seen11Byte != 0);
            else seenStage11IntroCutscene = false;
        } else {
            seenStage11IntroCutscene = false;
        }
        if (magic >= 0x4D54446F) {
            if (fread(&gachaPityCounter[5], sizeof(int), 2, f) != 2) {
                gachaPityCounter[5] = 0;
                gachaPityCounter[6] = 0;
            }
            for (int p = 5; p < CHEST_TIER_COUNT; p++) {
                gachaPityCounter[p] = std::clamp(gachaPityCounter[p], 0, 74);
            }
            uint8_t gearRarityV2 = 0;
            (void)fread(&gearRarityV2, sizeof(uint8_t), 1, f);
            for (auto& gi : gearInventory) {
                gi.rarity = static_cast<uint8_t>(std::min<int>(GEAR_RARITY_COUNT - 1, (int)gi.rarity));
                if (gi.rarity != static_cast<uint8_t>(GearRarity::LR)) {
                    SetGearLrPlusRank(gi, 0);
                } else {
                    SetGearLrPlusRank(gi, GetGearLrPlusRank(gi));
                }
            }
        } else {
            gachaPityCounter[5] = 0;
            gachaPityCounter[6] = 0;
            static const uint8_t kLegacyToV2Rarity[11] = { 0, 1, 2, 3, 6, 8, 9, 10, 12, 13, 14 };
            for (auto& gi : gearInventory) {
                uint8_t oldR = static_cast<uint8_t>(std::min<int>(10, (int)gi.rarity));
                gi.rarity = kLegacyToV2Rarity[oldR];
                SetGearLrPlusRank(gi, 0);
            }
            uint16_t oldMask = chestAutoDiscardMask;
            uint16_t newMask = 0;
            for (int b = 0; b < 11; b++) {
                if ((oldMask & (1u << b)) != 0u) {
                    newMask |= static_cast<uint16_t>(1u << kLegacyToV2Rarity[b]);
                }
            }
            chestAutoDiscardMask = newMask;
        }
        if (magic >= 0x4D544470) {
            if (fread(&raidWeekKey, sizeof(int64_t), 1, f) != 1) raidWeekKey = 0;
            if (fread(&raidMonthKey, sizeof(int64_t), 1, f) != 1) raidMonthKey = 0;
            if (fread(&raidWeeklyUsed, sizeof(int32_t), 1, f) != 1) raidWeeklyUsed = 0;
            if (fread(&raidMonthlyUsed, sizeof(int32_t), 1, f) != 1) raidMonthlyUsed = 0;
            if (fread(&raidBossClearedMask, sizeof(uint32_t), 1, f) != 1) raidBossClearedMask = 0u;
            raidWeeklyUsed = std::clamp(raidWeeklyUsed, 0, MAX_RAID_WEEKLY);
            raidMonthlyUsed = std::clamp(raidMonthlyUsed, 0, MAX_RAID_MONTHLY);
        } else {
            raidWeekKey = 0;
            raidMonthKey = 0;
            raidWeeklyUsed = 0;
            raidMonthlyUsed = 0;
            raidBossClearedMask = 0u;
        }
        if (magic >= 0x4D544471) {
            if (fread(achievementClaimedTier, sizeof(uint8_t), ACHIEVEMENT_COUNT, f) == ACHIEVEMENT_COUNT) {
                for (int i = 0; i < ACHIEVEMENT_COUNT; i++) {
                    achievementClaimedTier[i] = (uint8_t)std::clamp<int>(achievementClaimedTier[i], 0, ACHIEVEMENT_TIER_COUNT);
                }
            } else {
                std::memset(achievementClaimedTier, 0, sizeof(achievementClaimedTier));
            }
        } else {
            std::memset(achievementClaimedTier, 0, sizeof(achievementClaimedTier));
        }
        syncRaidQuotaRollover();
        syncDailyQuestRollover();
        syncStageProgressUnlocks();
        enforceBattleLoadoutCaps();
        if (treasury < 0) {
            treasury = 0;
            repairedNegativeTreasury = true;
        }
        clampTreasury();
        if (!appliedCoinDeflation1500x) {
            treasury = std::max<int64_t>(0LL, treasury / 1500LL);
            appliedCoinDeflation1500x = true;
            repairedNegativeTreasury = true;
        }
        // Migrate any legacy Hero EXP Bank (>=1,000) seamlessly into the 5 EXP Book tiers without resetting save data
        if (heroExpBank >= HERO_EXP_BOOK_VALS[0]) {
            uint64_t legacyBank = heroExpBank;
            heroExpBank = 0;
            awardExpAsBooks(legacyBank);
        }
        syncFarmStamina();
        loadSettingsConfig(false); // Preserve audio/display/FPS preferences without overwriting account difficulty
        syncDailyCheckInRollover();
        syncDailyBazaarRollover(false);
        refreshShopSales(false);
        if (options.size() > 0) castleWallLevel = options[0].level;
        if (options.size() > 1) wallArcherLevel = options[1].level;
        fclose(f);
        return true;
    }

    static int GetRampartWeaponTier(int wArchLvl) {
        if (wArchLvl >= 16) return 3; // Arcane Magic Sniper Riflemen (SR: 640+ DMG, 3.0s, 68u Magic Splash)
        if (wArchLvl >= 10) return 2; // Arcane Magic Assault Riflemen (AR: Rapid Auto-Fire)
        if (wArchLvl >= 5) return 1;  // Heavy Steel Crossbowmen
        return 0;                     // Royal Longbowmen
    }

    static const char* GetRampartWeaponName(int wArchLvl) {
        int tier = GetRampartWeaponTier(wArchLvl);
        if (tier == 3) return "TIER IV: ARCANE MAGIC SR";
        if (tier == 2) return "TIER III: ARCANE MAGIC AR";
        if (tier == 1) return "TIER II: HEAVY CROSSBOWS";
        return "TIER I: ROYAL LONGBOWS";
    }

    static float GetRampartFireInterval(int wArchLvl) {
        if (wArchLvl >= 16) return 4.80f; // Nerfed Heavy Magic Sniper reload (4.80s)
        if (wArchLvl >= 10) return std::max(0.14f, 0.19f - (float)(wArchLvl - 10) * 0.01f); // Fast full-auto AR mag-dump w/ chaotic spray & reload!
        if (wArchLvl >= 5)  return 1.55f - (float)(wArchLvl - 5) * 0.08f; // Heavy Crossbow Multishot reload
        return 2.35f - (float)wArchLvl * 0.15f;
    }

    static float GetRampartArrowDamage(int cWallLvl, int wArchLvl, bool breakthrough) {
        if (wArchLvl >= 16) {
            float wallBonus = breakthrough ? 35.0f : (cWallLvl > 4 ? (float)(cWallLvl - 4) * 3.5f : 0.0f);
            return 215.0f + (float)(wArchLvl - 16) * 18.0f + wallBonus; // Nerfed SR single-shot damage
        }
        if (wArchLvl >= 10) {
            float base = breakthrough ? 14.0f : (8.0f + (cWallLvl > 4 ? (float)(cWallLvl - 4) * 1.1f : 0.0f));
            return base + (float)(wArchLvl - 10) * 2.2f + 14.0f; // Balanced full-auto AR bullet DMG (~24-40 DMG per stray/hit round)
        }
        float base = breakthrough ? 62.0f : (22.0f + (cWallLvl > 4 ? (float)(cWallLvl - 4) * 4.0f : 0.0f));
        return base + (float)wArchLvl * 9.0f + (wArchLvl >= 5 ? 8.0f : 0.0f);
    }

    static float GetRampartWeaponRange(int wArchLvl, bool arOverdrive = false) {
        if (wArchLvl >= 16) return 720.0f;                         // Nerfed SR: 144m (not infinite full-map!)
        if (wArchLvl >= 10) return arOverdrive ? 500.0f : 430.0f;  // Nerfed AR: 86m normal, 100m overdrive
        if (wArchLvl >= 5)  return 500.0f;                         // Crossbow: 100m
        return RAMPART_ARCHER_RANGE;                               // Longbow: 70m (350u)
    }

    static const char* GetRampartRangeLabel(int wArchLvl) {
        int tier = GetRampartWeaponTier(wArchLvl);
        if (tier == 3) return "144m MAX";
        if (tier == 2) return "86m/100m";
        if (tier == 1) return "100m";
        return "70m";
    }

    int getRampartWeaponTier() const { return GetRampartWeaponTier(wallArcherLevel); }

    float getCastleMaxHp() const {
        float hp = CASTLE_MAX_HP + (float)castleWallLevel * 650.0f;
        if (isCastleBreakthrough) hp += 6000.0f;
        return hp;
    }

    float getCastleArmor() const {
        float arm = (float)castleWallLevel * 24.0f;
        if (isCastleBreakthrough) arm += 160.0f;
        return arm;
    }

    int getCastleArchersCount() const {
        return 9;
    }

    int getArrowsPerArcher() const {
        int tier = GetRampartWeaponTier(wallArcherLevel);
        if (tier == 3) return 1; // Nerfed SR: strictly 1 precision shot per gunner
        if (tier == 2) return 1; // Chaotic AR: strictly 1 rapid-fire bullet per trigger tick
        if (tier == 1) return std::min(5, 2 + (castleWallLevel / 4));
        return std::min(6, 1 + (castleWallLevel / 2) + ((wallArcherLevel + 1) / 4));
    }

    float getArcherArrowDamage() const {
        return GetRampartArrowDamage(castleWallLevel, wallArcherLevel, isCastleBreakthrough);
    }

    float getArcherFireInterval() const {
        return GetRampartFireInterval(wallArcherLevel);
    }
};

} // namespace MedievalTD
