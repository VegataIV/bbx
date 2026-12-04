#pragma once

#include "Common.hpp"
#include <cstdint>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>

namespace MedievalTD {

enum class GearSlot : uint8_t {
    Helmet = 0,     // Mu -> +HP
    Chestplate = 1, // Giap Nguc -> +Armor
    Gauntlets = 2,  // Gang Tay -> +Damage
    Weapon = 3,     // Vu Khi -> +Damage
    Greaves = 4,    // Quan -> +HP
    Boots = 5,      // Giay -> +Move Speed %
    Count = 6
};

// 15 Rarity Grades: T -> N -> N+ -> U -> U+ -> R- -> R -> R+ -> SR -> SR+ -> SSR- -> SSR -> SSR+ -> UR -> LR (+1..+50)
enum class GearRarity : uint8_t {
    T = 0,          // Black
    N = 1,          // Dark Gray
    NPlus = 2,      // Gray
    U = 3,          // Dark Green (Set bonuses unlock at U and above!)
    UPlus = 4,      // Light Green
    RMinus = 5,     // Light Blue
    R = 6,          // Blue
    RPlus = 7,      // Dark Blue
    SR = 8,         // Light Purple
    SRPlus = 9,     // Purple
    SSRMinus = 10,  // Orange
    SSR = 11,       // Light Yellow
    SSRPlus = 12,   // Yellow
    UR = 13,        // Red
    LR = 14,        // Rainbow (Ascends LR+1 .. LR+50)
    Count = 15,

    // Aliases to maintain backward compatibility across codebase:
    Common = 0, Uncommon = 1, Refined = 2, Rare = 3, Elite = 6, Epic = 8,
    Legendary = 9, Mythic = 10, Ancient = 12, Divine = 13, Celestial = 14,
    Black = 0, Gray = 1, White = 2, Green = 3, Blue = 6, Purple = 8,
    Pink = 9, Orange = 10, Yellow = 12, Red = 13, Rainbow = 14
};

static constexpr int GEAR_RARITY_COUNT = 15;
static constexpr uint8_t GEAR_FLAG_SIGNATURE = 0x01u;
static constexpr uint8_t MAX_LR_PLUS_RANK = 50;
static constexpr int CHEST_TIER_COUNT = 7;

enum class GearStatType : uint8_t {
    HpFlat = 0,     // +Max HP
    HpPct = 1,      // +Max HP %
    DmgFlat = 2,    // +Attack Damage
    DmgPct = 3,     // +Attack Damage % (%ATK - low gacha rate)
    ArmorFlat = 4,  // +Armor
    AtkSpdPct = 5,  // +Attack Speed %
    MoveSpdPct = 6, // +Move Speed %
    CritPct = 7,    // +Crit Rate % (Ty le bao - low gacha rate)
    HpRegen = 8,    // +HP Regen per 3s (Hoi mau moi 3s)
    CritDmgPct = 9, // +Crit Damage % (Sat thuong bao - low gacha rate)
    Count = 10
};

enum class GearWeaponKind : uint8_t {
    Sword = 0,   // Sword/Blade users (Knight, Assassin, Aegis, Generals)
    Polearm = 1, // Spear/Lance/Halberd (Halberdier, Cavalry, SkyRider, Valkyrie)
    Bow = 2,     // Bow/Crossbow/Siege (Crossbowman, Sniper, Ballista)
    Staff = 3,   // Staff/Wand/Orb/Relic (Mages, Priests, Clerics, Alchemist, Mint)
    Pickaxe = 4, // Pickaxe/Hammer (Miner, Caravan, Airship, HeavyKnight, ShieldSmith)
    Count = 5
};

struct GearItem {
    uint32_t uid = 0;
    uint8_t slot = 0;       // 0..5 (GearSlot)
    uint8_t rarity = 0;     // 0..10 (GearRarity)
    uint8_t setId = 0;      // 0 = No Set (Black/Gray/White), 1..6 = Armor Set (Green..Rainbow)
    uint8_t mainType = 0;   // GearStatType
    float mainVal = 0.0f;
    uint8_t subTypes[5] = { 0, 1, 2, 3, 4 }; // Strictly 5 DISTINCT random substats
    uint8_t weaponKind = 0;   // 0..4 weapon class lock
    uint8_t enhanceLevel = 0; // +0 .. +20 Forge Enhancement level (replaces 1 padding byte)
    uint8_t gearFlags = 0;    // Bit 0: Signature flag; Bits 1..7: LR+ rank (0..50)
    float subVals[5] = { 0, 0, 0, 0, 0 };
};
static_assert(sizeof(GearItem) == 40, "GearItem layout must remain 40 bytes for binary save compatibility");

inline uint8_t GetGearLrPlusRank(const GearItem& g) {
    if (g.rarity != static_cast<uint8_t>(GearRarity::LR)) return 0;
    return std::min<uint8_t>(MAX_LR_PLUS_RANK, static_cast<uint8_t>(g.gearFlags >> 1));
}

inline void SetGearLrPlusRank(GearItem& g, uint8_t rank) {
    uint8_t clamped = std::min<uint8_t>(MAX_LR_PLUS_RANK, rank);
    g.gearFlags = static_cast<uint8_t>((g.gearFlags & GEAR_FLAG_SIGNATURE) | (clamped << 1));
}

struct EquippedGearTotals {
    float hpFlat = 0.0f;
    float hpPct = 0.0f;
    float dmgFlat = 0.0f;
    float dmgPct = 0.0f;
    float armorFlat = 0.0f;
    float atkSpdPct = 0.0f;
    float moveSpdPct = 0.0f;
    float critPct = 0.0f;
    float hpRegenFlat = 0.0f;
    float critDmgPct = 0.0f;
    float dmgReducePct = 0.0f;
    int activeSetCount = 0;
    int bestSetId = 0;
    int bestSetPieces = 0;
};

inline const char* GetGearWeaponKindName(uint8_t wk) {
    switch (static_cast<GearWeaponKind>(wk % 5)) {
        case GearWeaponKind::Sword:   return "SWORD";
        case GearWeaponKind::Polearm: return "SPEAR";
        case GearWeaponKind::Bow:     return "BOW";
        case GearWeaponKind::Staff:   return "STAFF / BOOK";
        case GearWeaponKind::Pickaxe: return "PICKAXE";
        default:                      return "SWORD";
    }
}
inline const char* GetGearWeaponKindName(GearWeaponKind wk) { return GetGearWeaponKindName(static_cast<uint8_t>(wk)); }

inline GearWeaponKind GetUnitRequiredWeaponKind(UnitType t) {
    switch (t) {
        case UnitType::Miner:
        case UnitType::GoldCaravan:
        case UnitType::ArcaneAirship:
            return GearWeaponKind::Pickaxe;

        case UnitType::Halberdier:
        case UnitType::MountedKnight:
        case UnitType::SkyRider:
        case UnitType::Valkyrie:
        case UnitType::StandardBearer:
        case UnitType::Bannerman:
        case UnitType::SpearPhalanx:
        case UnitType::ThunderCavalry:
        case UnitType::RoyalDragoon:
        case UnitType::AegisPegasus:
        case UnitType::UltimateCavalryMarshal:
        case UnitType::UltimateValkyrieSeraph:
        case UnitType::FemaleSkyGryphoness:
        case UnitType::FemaleDawnValkyrie:
        case UnitType::ShopStormFalconRider:
            return GearWeaponKind::Polearm;

        case UnitType::Crossbowman:
        case UnitType::LongbowSniper:
        case UnitType::Ballista:
        case UnitType::SiegeMortar:
        case UnitType::HeavyCatapult:
        case UnitType::GryphonBomber:
        case UnitType::FemaleStormHuntress:
        case UnitType::ShopFalconMarksman:
        case UnitType::ShopDragonfireArtillery:
        case UnitType::HeroCaptainLyra:
            return GearWeaponKind::Bow;

        case UnitType::IceMage:
        case UnitType::Pyromancer:
        case UnitType::TempestMage:
        case UnitType::Priest:
        case UnitType::BattleMedic:
        case UnitType::WarDrummer:
        case UnitType::Alchemist:
        case UnitType::Chaplain:
        case UnitType::SunCleric:
        case UnitType::TreasuryMint:
        case UnitType::SupplyQuartermaster:
        case UnitType::SupportThrower:
        case UnitType::PlagueChemist:
        case UnitType::ChronoMage:
        case UnitType::FemaleFlameMaiden:
        case UnitType::FemaleLotusNun:
        case UnitType::FemaleWarDiva:
        case UnitType::ShopArcaneBard:
        case UnitType::ShopVenomAlchemist:
        case UnitType::ShopSacredHierophant:
        case UnitType::ShopChronoArbiter:
        case UnitType::ShopVoidStarWeaver:
        case UnitType::ShopCelestialArchangel:
        case UnitType::UltimateFrostArchon:
        case UnitType::UltimateTempestSovereign:
        case UnitType::UltimateSeraphArchangel:
        case UnitType::HeroEmpressXuanYu:
        case UnitType::HeroLadyZephyr:
        case UnitType::HeroYume:
            return GearWeaponKind::Staff;

        default: {
            if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) {
                switch (sp->weaponKind) {
                    case 1:  return GearWeaponKind::Bow;
                    case 2:  return GearWeaponKind::Staff;
                    case 3:  return GearWeaponKind::Pickaxe;
                    case 4:  return GearWeaponKind::Polearm;
                    default: return GearWeaponKind::Sword;
                }
            }
            if (IsSubMaidenUnit(t)) return GearWeaponKind::Staff;
            if (IsShopEcoHaulerUnit(t)) return GearWeaponKind::Pickaxe;
            if (IsShopEcoStewardUnit(t)) return GearWeaponKind::Staff;
            int idx = static_cast<int>(t);
            if (idx >= static_cast<int>(UnitType::StageTroop001) && idx <= static_cast<int>(UnitType::StageTroop128)) {
                return static_cast<GearWeaponKind>(idx % 5);
            }
            if (idx >= static_cast<int>(UnitType::ShopUnit11) && idx <= static_cast<int>(UnitType::ShopUnit50)) {
                return static_cast<GearWeaponKind>(idx % 5);
            }
            return GearWeaponKind::Sword;
        }
    }
}

inline const char* GetGeneralWeaponDisplayName(UnitType t) {
    switch (t) {
        case UnitType::HeroEmpressXuanYu:  return "GRIMOIRE (BOOK)";
        case UnitType::HeroLadyZephyr:     return "ARCANE STAFF";
        case UnitType::HeroYume:           return "HARMONY STAFF";
        case UnitType::HeroSirGalahad:     return "GREATSWORD";
        case UnitType::HeroLordDave:       return "ROYAL BLADE";
        case UnitType::HeroCaptainLyra:    return "SKY POLEARM";
        case UnitType::HeroGrimIronbeard:  return "WARHAMMER";
        case UnitType::HeroChronoTraveler: return "CHRONO BLADE";
        default:
            if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) {
                return sp->weaponDisplay;
            }
            return GetGearWeaponKindName(GetUnitRequiredWeaponKind(t));
    }
}

inline const char* GetGearSlotName(uint8_t slot) {
    switch (static_cast<GearSlot>(slot)) {
        case GearSlot::Helmet:     return "HELMET";
        case GearSlot::Chestplate: return "CHESTPLATE";
        case GearSlot::Gauntlets:  return "GAUNTLETS";
        case GearSlot::Weapon:     return "WEAPON";
        case GearSlot::Greaves:    return "GREAVES";
        case GearSlot::Boots:      return "BOOTS";
        default:                   return "GEAR";
    }
}

inline const char* GetGearSlotShortTag(uint8_t slot) {
    switch (static_cast<GearSlot>(slot)) {
        case GearSlot::Helmet:     return "HELM";
        case GearSlot::Chestplate: return "CHEST";
        case GearSlot::Gauntlets:  return "GLOVE";
        case GearSlot::Weapon:     return "WEAP";
        case GearSlot::Greaves:    return "PANTS";
        case GearSlot::Boots:      return "BOOTS";
        default:                   return "GEAR";
    }
}

inline const char* GetGearRarityName(uint8_t rarity) {
    switch (static_cast<GearRarity>(rarity)) {
        case GearRarity::T:        return "T";
        case GearRarity::N:        return "N";
        case GearRarity::NPlus:    return "N+";
        case GearRarity::U:        return "U";
        case GearRarity::UPlus:    return "U+";
        case GearRarity::RMinus:   return "R-";
        case GearRarity::R:        return "R";
        case GearRarity::RPlus:    return "R+";
        case GearRarity::SR:       return "SR";
        case GearRarity::SRPlus:   return "SR+";
        case GearRarity::SSRMinus: return "SSR-";
        case GearRarity::SSR:      return "SSR";
        case GearRarity::SSRPlus:  return "SSR+";
        case GearRarity::UR:       return "UR";
        case GearRarity::LR:       return "LR";
        default:                   return "T";
    }
}

inline std::string GetGearRarityDisplayTag(const GearItem& g) {
    if (g.rarity == static_cast<uint8_t>(GearRarity::LR)) {
        uint8_t rank = GetGearLrPlusRank(g);
        if (rank > 0) return "LR+" + std::to_string((int)rank);
    }
    return std::string(GetGearRarityName(g.rarity));
}

inline Color4 GetGearRarityColor(uint8_t rarity, float animTime = 0.0f, float phaseOffset = 0.0f) {
    switch (static_cast<GearRarity>(rarity)) {
        case GearRarity::T:        return Color4(0.32f, 0.34f, 0.40f, 1.0f); // Black (visible obsidian edge)
        case GearRarity::N:        return Color4(0.54f, 0.57f, 0.63f, 1.0f); // Dark Gray
        case GearRarity::NPlus:    return Color4(0.78f, 0.81f, 0.86f, 1.0f); // Gray
        case GearRarity::U:        return Color4(0.14f, 0.62f, 0.28f, 1.0f); // Dark Green
        case GearRarity::UPlus:    return Color4(0.46f, 0.98f, 0.56f, 1.0f); // Light Green
        case GearRarity::RMinus:   return Color4(0.48f, 0.86f, 1.00f, 1.0f); // Light Blue
        case GearRarity::R:        return Color4(0.20f, 0.56f, 1.00f, 1.0f); // Blue
        case GearRarity::RPlus:    return Color4(0.16f, 0.32f, 0.88f, 1.0f); // Dark Blue
        case GearRarity::SR:       return Color4(0.82f, 0.58f, 1.00f, 1.0f); // Light Purple
        case GearRarity::SRPlus:   return Color4(0.62f, 0.24f, 0.96f, 1.0f); // Purple
        case GearRarity::SSRMinus: return Color4(1.00f, 0.54f, 0.14f, 1.0f); // Orange
        case GearRarity::SSR:      return Color4(1.00f, 0.95f, 0.58f, 1.0f); // Light Yellow
        case GearRarity::SSRPlus:  return Color4(1.00f, 0.84f, 0.12f, 1.0f); // Yellow
        case GearRarity::UR:       return Color4(0.98f, 0.20f, 0.24f, 1.0f); // Red
        case GearRarity::LR: {
            float t = animTime * 4.2f + phaseOffset;
            float r = 0.58f + 0.42f * std::sin(t);
            float g = 0.58f + 0.42f * std::sin(t + 2.0944f);
            float b = 0.58f + 0.42f * std::sin(t + 4.1888f);
            return Color4(r, g, b, 1.0f);
        }
        default: return Color4(0.32f, 0.34f, 0.40f, 1.0f);
    }
}

inline Color4 GetGearRarityFillBg(uint8_t rarity, float animTime = 0.0f) {
    if (rarity == static_cast<uint8_t>(GearRarity::T)) {
        return Color4(0.04f, 0.045f, 0.06f, 0.98f);
    }
    Color4 c = GetGearRarityColor(rarity, animTime);
    return Color4(0.05f + c.r * 0.17f, 0.06f + c.g * 0.17f, 0.09f + c.b * 0.17f, 0.96f);
}

inline const char* GetGearSetName(uint8_t setId) {
    switch (setId) {
        case 1: return "Verdant Vanguard";
        case 2: return "Sapphire Bastion";
        case 3: return "Amethyst Arcanum";
        case 4: return "Crimson Valkyrie";
        case 5: return "Solar Imperial";
        case 6: return "Prismatic Eternal";
        default: return "No Set";
    }
}

inline const char* GetGearTetrisModuleTag(uint8_t setId, uint8_t slot) {
    static const char* kShapes[6] = { "T-BLK", "O-BLK", "L-BLK", "I-BLK", "Z-BLK", "S-BLK" };
    return kShapes[(slot + setId) % 6];
}

inline std::string FormatGearStatLine(uint8_t statType, float val) {
    char buf[48];
    switch (static_cast<GearStatType>(statType)) {
        case GearStatType::HpFlat:     std::snprintf(buf, sizeof(buf), "+%d HP", (int)std::lround(val)); break;
        case GearStatType::HpPct:      std::snprintf(buf, sizeof(buf), "+%.1f%% HP", val); break;
        case GearStatType::DmgFlat:    std::snprintf(buf, sizeof(buf), "+%d DMG", (int)std::lround(val)); break;
        case GearStatType::DmgPct:     std::snprintf(buf, sizeof(buf), "+%.1f%% ATK", val); break;
        case GearStatType::ArmorFlat:  std::snprintf(buf, sizeof(buf), "+%d ARM", (int)std::lround(val)); break;
        case GearStatType::AtkSpdPct:  std::snprintf(buf, sizeof(buf), "+%.1f%% ASPD", val); break;
        case GearStatType::MoveSpdPct: std::snprintf(buf, sizeof(buf), "+%.1f%% MSPD", val); break;
        case GearStatType::CritPct:    std::snprintf(buf, sizeof(buf), "+%.1f%% CRIT", val); break;
        case GearStatType::HpRegen:    std::snprintf(buf, sizeof(buf), "+%d HP/3S", (int)std::lround(val)); break;
        case GearStatType::CritDmgPct: std::snprintf(buf, sizeof(buf), "+%.1f%% CDMG", val); break;
        default:                       std::snprintf(buf, sizeof(buf), "+%.0f STAT", val); break;
    }
    return std::string(buf);
}

inline float GetGearEnhanceMainVal(const GearItem& g) {
    int lv = std::clamp((int)g.enhanceLevel, 0, 20);
    return g.mainVal * (1.0f + (float)lv * 0.08f);
}

inline float GetGearEnhanceSubVal(const GearItem& g, int subIdx) {
    if (subIdx < 0 || subIdx >= 5) return 0.0f;
    int lv = std::clamp((int)g.enhanceLevel, 0, 20);
    return g.subVals[subIdx] * (1.0f + (float)(lv / 4) * 0.05f);
}

inline std::string GetGearItemDisplayName(const GearItem& g) {
    std::string slotTitle = (g.slot == static_cast<uint8_t>(GearSlot::Weapon))
        ? std::string(GetGearWeaponKindName(g.weaponKind))
        : std::string(GetGearSlotName(g.slot));
    std::string plusSuffix = (g.enhanceLevel > 0) ? (" +" + std::to_string((int)g.enhanceLevel)) : "";
    if (g.setId > 0) {
        return GetGearRarityDisplayTag(g) + " " + GetGearSetName(g.setId) + " " + slotTitle + plusSuffix;
    }
    return GetGearRarityDisplayTag(g) + " Citadel " + slotTitle + plusSuffix;
}

inline int GetGearPowerScore(const GearItem& g) {
    int rScore = (g.rarity + 1) * 120 + (int)GetGearLrPlusRank(g) * 140 + (g.setId > 0 ? 150 : 0) + (int)g.enhanceLevel * 35;
    return rScore + (int)std::lround(GetGearEnhanceMainVal(g) * 0.6f);
}

inline int GetGearSalvageCoins(const GearItem& g) {
    static const int kSalvage[15] = { 35, 55, 85, 140, 210, 320, 480, 700, 1050, 1550, 2300, 3400, 4800, 7200, 12000 };
    return kSalvage[std::clamp((int)g.rarity, 0, 14)] + (int)g.enhanceLevel * 45 + (int)GetGearLrPlusRank(g) * 650;
}

inline bool GetGearEnhanceCost(const GearItem& g, int& outCoins, uint64_t& outForgeDust) {
    int cur = std::clamp((int)g.enhanceLevel, 0, 20);
    if (cur >= 20) {
        outCoins = 0;
        outForgeDust = 0;
        return false;
    }
    int nextLv = cur + 1;
    int rar = std::clamp((int)g.rarity, 0, 14);
    outForgeDust = (uint64_t)(8 + nextLv * 7 + rar * 5);
    outCoins     = (75 + nextLv * 55) * (1 + rar / 3);
    return true;
}

inline void GetGearDismantleRewards(const GearItem& g, uint64_t& outForgeDust, uint64_t& outHeroCrystals) {
    int rar = std::clamp((int)g.rarity, 0, 14);
    int enh = std::clamp((int)g.enhanceLevel, 0, 20);
    int lrP = (int)GetGearLrPlusRank(g);
    outForgeDust = (uint64_t)(8 + rar * rar * 4 + enh * 12 + lrP * 180);
    outHeroCrystals = ((rar >= 3) ? (uint64_t)((rar - 2) * 3 + enh / 2) : (uint64_t)(enh / 4)) + (uint64_t)(lrP * 4);
}

inline float GetGearRarityScale(uint8_t rarity) {
    static const float kScale[15] = {
        1.00f, 1.12f, 1.25f, 1.40f, 1.56f, 1.74f, 1.94f, 2.16f, 2.40f, 2.66f, 2.94f, 3.24f, 3.56f, 3.90f, 4.30f
    };
    return kScale[std::clamp<int>((int)rarity, 0, 14)];
}

inline float GetGearEffectiveTierScale(uint8_t rarity, uint8_t lrPlusRank = 0) {
    float base = GetGearRarityScale(rarity);
    if (rarity == static_cast<uint8_t>(GearRarity::LR) && lrPlusRank > 0) {
        return base * (1.0f + 0.06f * (float)std::min<int>(MAX_LR_PLUS_RANK, (int)lrPlusRank));
    }
    return base;
}

inline bool GetGearTierUpgradeCost(const GearItem& g, int& outCoins, uint64_t& outForgeDust, uint64_t& outHeroCrystals) {
    int r = std::clamp((int)g.rarity, 0, 14);
    if (r < static_cast<int>(GearRarity::LR)) {
        int nxt = r + 1;
        outForgeDust    = (uint64_t)(40 + nxt * nxt * 24);
        outCoins        = 350 * nxt * nxt;
        outHeroCrystals = (r >= 2) ? (uint64_t)((r - 1) * 4) : 0ULL;
        return true;
    }
    uint8_t curP = GetGearLrPlusRank(g);
    if (curP < MAX_LR_PLUS_RANK) {
        uint8_t np = static_cast<uint8_t>(curP + 1);
        outForgeDust    = 5000ULL + (uint64_t)np * 450ULL;
        outCoins        = 75000 + (int)np * 12000;
        outHeroCrystals = 55ULL + (uint64_t)np * 6ULL;
        return true;
    }
    outCoins = 0;
    outForgeDust = 0;
    outHeroCrystals = 0;
    return false;
}

inline bool UpgradeGearItemRarityInPlace(GearItem& g) {
    if (g.rarity < static_cast<uint8_t>(GearRarity::LR)) {
        uint8_t oldR = g.rarity;
        uint8_t newR = static_cast<uint8_t>(oldR + 1);
        float ratio = GetGearRarityScale(newR) / std::max(0.01f, GetGearRarityScale(oldR));
        g.rarity = newR;
        SetGearLrPlusRank(g, 0);
        g.mainVal *= ratio;
        for (int k = 0; k < 5; k++) g.subVals[k] *= ratio;
        if (newR >= static_cast<uint8_t>(GearRarity::U) && g.setId == 0) {
            g.setId = static_cast<uint8_t>(1 + (g.uid % 6));
        }
        return true;
    }
    uint8_t oldP = GetGearLrPlusRank(g);
    if (oldP < MAX_LR_PLUS_RANK) {
        uint8_t newP = static_cast<uint8_t>(oldP + 1);
        float ratio = GetGearEffectiveTierScale(static_cast<uint8_t>(GearRarity::LR), newP)
                    / std::max(0.01f, GetGearEffectiveTierScale(static_cast<uint8_t>(GearRarity::LR), oldP));
        SetGearLrPlusRank(g, newP);
        g.mainVal *= ratio;
        for (int k = 0; k < 5; k++) g.subVals[k] *= ratio;
        if (g.setId == 0) {
            g.setId = static_cast<uint8_t>(1 + (g.uid % 6));
        }
        return true;
    }
    return false;
}

inline uint64_t GetGearFeedExp(const GearItem& g) {
    static const uint64_t kGearExp[15] = {
        25ULL, 55ULL, 120ULL, 260ULL, 540ULL, 1100ULL, 2200ULL, 4200ULL,
        7800ULL, 14500ULL, 26000ULL, 46000ULL, 82000ULL, 145000ULL, 240000ULL
    };
    int rar = std::clamp((int)g.rarity, 0, 14);
    return kGearExp[rar] + (uint64_t)g.enhanceLevel * 250ULL + (uint64_t)GetGearLrPlusRank(g) * 15000ULL;
}

// Per-Act Campaign Stage Clear Hero EXP (Act 1..12) & Hero Enhancement Stones
inline uint64_t GetStageClearHeroExp(int stage1Based) {
    int act = std::clamp(GetStageAct(stage1Based), 1, 12);
    static const uint64_t kActExp[12] = {
        10ULL,      // Act 1
        43ULL,      // Act 2
        104ULL,     // Act 3
        392ULL,     // Act 4
        4000ULL,    // Act 5
        8129ULL,    // Act 6
        15000ULL,   // Act 7
        27182ULL,   // Act 8
        40000ULL,   // Act 9
        55000ULL,   // Act 10
        105000ULL,  // Act 11
        176000ULL   // Act 12
    };
    return kActExp[act - 1];
}

inline uint64_t GetStageClearHeroCrystals(int stage1Based) {
    int act = std::clamp(GetStageAct(stage1Based), 1, 12);
    return (uint64_t)(2 + act * 3 + ((stage1Based % 5 == 0) ? act * 2 : 0));
}

// =========================================================================
// 108 GACHA CAMPAIGN & DOMAIN RESOURCES (GACHA / CITADEL / FORGE)
// =========================================================================
static constexpr int CRAFT_MAT_COUNT = 108;
enum CraftMatId : int {
    // 0..23: Core Skill Books, Breakthrough Relics, EXP Reports & Ooparts (Preserved IDs!)
    Mat_WarScroll = 0,
    Mat_ArcaneTome = 1,
    Mat_SovereignCodex = 2,
    Mat_DivineGrimoire = 3,
    Mat_BrkIronCrest = 4,
    Mat_BrkSilverSigil = 5,
    Mat_BrkCobaltOrb = 6,
    Mat_BrkCrimsonRelic = 7,
    Mat_BrkSolarHeart = 8,
    Mat_BrkAstralCrown = 9,
    Mat_ChronoCore = 10,
    Mat_DragonSeal = 11,
    Mat_ExpChip = 12,
    Mat_HeroWrit = 13,
    Mat_ExpCore = 14,
    Mat_ForgingOre = 15,
    Mat_EchoTuner = 16,
    Mat_Hypertune = 17,
    Mat_WolfseggIngot = 18,
    Mat_NebraDisc = 19,
    Mat_RohoncSlab = 20,
    Mat_VoynichVial = 21,
    Mat_WaveWhisper = 22,
    Mat_AetherBattery = 23
};

struct CraftMatMeta {
    const char* name;
    const char* shortTag;
    const char* desc;
    uint8_t rarity;      // 0=Common..5=Mythic
    uint8_t shapeKind;   // Vector icon shape (0..23)
    uint8_t domainHint;  // 0=Gold Vault, 1=EXP Archive, 2=Forge Calyx, 3=Boss Raid
    int coinsGain;
    int expGain;
    int dustGain;
    int stonesGain;
    int stamGain;
};

inline const CraftMatMeta& GetCraftMatMeta(int matId) {
    static const CraftMatMeta kTable[CRAFT_MAT_COUNT] = {
        // 0..23 Core Materials
        { "War Scroll",        "SCRL",  "Skill Lv 1-3 Manual",                             0, 0,  1, 0,     0,    0,   0,  0 },
        { "Arcane Tome",       "TOME",  "Skill Lv 4-6 Tech Tome",                          2, 0,  1, 0,     0,    0,   0,  0 },
        { "Sovereign Codex",   "CODEX", "Skill Lv 7-9 Sovereign Codex",                    3, 0,  1, 0,     0,    0,   0,  0 },
        { "Divine Grimoire",   "GRIM",  "Skill Lv 10 Crown Grimoire",                      5, 0,  3, 0,     0,    0,   0,  0 },
        { "Iron Crest",        "CREST", "Ascension Tier I Crest (Lv 20)",                  0, 4,  2, 0,     0,    0,   0,  0 },
        { "Silver Circuit",    "CIRC",  "Silver Overclock Circuit (Lv 40-60)",             1, 5,  2, 0,     0,    0,   0,  0 },
        { "Cobalt Wave Core",  "W.ORE", "Cobalt Wave Core (Lv 80-120)",                    2, 6,  2, 0,     0,    0,   0,  0 },
        { "Crimson Abyss Vial","VIAL",  "Crimson Abyss Oopart Vial (Lv 140-200)",          3, 7,  3, 0,     0,    0,   0,  0 },
        { "Solar Heart",       "HEART", "Solar Phlogiston Heart (Lv 180-240)",             4, 8,  3, 0,     0,    0,   0,  0 },
        { "Astral Halo",       "HALO",  "Astral Halo Crown (Lv 240-300)",                  5, 9,  3, 0,     0,    0,   0,  0 },
        { "Chrono Core",       "CHRNO", "Act 4+ Exclusive: Nene Lv40+ Breakthrough",       4, 10, 3, 0,     0,    0,   0,  0 },
        { "Dragon Scale",      "SCALE", "Use: +50,000 Coins + 400 Dust + 25 Stones",       5, 11, 3, 50000, 0,    400, 25, 0 },
        { "EXP Data Pod",      "EXP-S", "Use: +600 Hero EXP (Books)",                      1, 12, 1, 0,     600,  0,   0,  0 },
        { "Hero's Writ",       "WRIT",  "Use: +3,200 Hero EXP (Books)",                    2, 13, 1, 0,     3200, 0,   0,  0 },
        { "Sovereign EXP Core","EXP-L", "Use: +18,000 Hero EXP (Books)",                   4, 14, 1, 0,     18000,0,   0,  0 },
        { "Mystic Forge Ore",  "ORE+",  "Use: +90 Forge Dust (Enhance Gear)",              2, 15, 2, 0,     0,    90,  0,  0 },
        { "Resonance Tuner",   "TUNER", "Use: +200 Forge Dust + 5 Stones",                 3, 16, 2, 0,     0,    200, 5,  0 },
        { "Hypertune Matrix",  "HYPER", "Use: +450 Forge Dust + 14 Stones",                5, 16, 3, 0,     0,    450, 14, 0 },
        { "Wolfsegg Ingot",    "INGOT", "Oopart - Use: +2,500 Coins + 40 Dust",            1, 18, 0, 2500,  0,    40,  0,  0 },
        { "Nebra Sky Disc",    "DISC",  "Oopart - Use: +6,500 Coins + 8 Stones",           2, 19, 0, 6500,  0,    0,   8,  0 },
        { "Rohonc Cipher Slab","SLAB",  "Oopart - Use: +15,000 Coins + 15 Stones",         3, 20, 0, 15000, 0,    0,   15, 0 },
        { "Voynich Leaf Vial", "LEAF",  "Oopart - Use: +35,000 Coins + 2,500 EXP",         4, 21, 1, 35000, 2500, 0,   0,  0 },
        { "Waveworn Diamond",  "WAVE",  "Wave Core - Use: +4,000 Coins + 1,000 EXP",       2, 22, 2, 4000,  1000, 0,   0,  0 },
        { "Aether Battery",    "STAM+", "Use: +60 Farm Stamina (Overflows Reserve)",       4, 23, 3, 0,     0,    0,   0,  60 },

        // 24..37: Precious Ores & Ingots (14) - Forge Calyx & Gold Vault
        { "Copper Nugget",     "COPPR", "Use: +450 Coins + 15 Dust",                       0, 15, 2, 450,   0,    15,  0,  0 },
        { "Tin Ore Chunk",     "TIN",   "Use: +600 Coins + 20 Dust",                       0, 15, 2, 600,   0,    20,  0,  0 },
        { "Pig Iron Bar",      "IRON",  "Use: +950 Coins + 30 Dust",                       0, 18, 2, 950,   0,    30,  0,  0 },
        { "Fine Silver Bar",   "SILVR", "Use: +1,800 Coins + 45 Dust",                     1, 18, 0, 1800,  0,    45,  0,  0 },
        { "Cobalt Alloy",      "COBALT","Use: +2,400 Coins + 65 Dust",                     1, 18, 2, 2400,  0,    65,  0,  0 },
        { "Mithril Ingot",     "MITHR", "Use: +4,200 Coins + 95 Dust + 2 Stones",          2, 18, 2, 4200,  0,    95,  2,  0 },
        { "Orichalcum Bar",    "ORICH", "Use: +6,800 Coins + 135 Dust + 4 Stones",         2, 18, 2, 6800,  0,    135, 4,  0 },
        { "Adamantite Slab",   "ADAMT", "Use: +9,500 Coins + 180 Dust + 6 Stones",         3, 20, 2, 9500,  0,    180, 6,  0 },
        { "Obsidian Shard",    "OBSID", "Use: +8,200 Coins + 210 Dust + 5 Stones",         3, 15, 2, 8200,  0,    210, 5,  0 },
        { "Titanium Plate",    "TITAN", "Use: +12,000 Coins + 240 Dust + 7 Stones",        3, 18, 2, 12000, 0,    240, 7,  0 },
        { "Starlight Iron",    "STARI", "Use: +18,500 Coins + 320 Dust + 10 Stones",       4, 15, 2, 18500, 0,    320, 10, 0 },
        { "Crimson Gold Bar",  "CGOLD", "Use: +28,000 Coins + 360 Dust + 12 Stones",       4, 18, 0, 28000, 0,    360, 12, 0 },
        { "Astral Platinum",   "PLATN", "Use: +42,000 Coins + 500 Dust + 18 Stones",       5, 18, 2, 42000, 0,    500, 18, 0 },
        { "Meteorite Core",    "METEO", "Use: +60,000 Coins + 650 Dust + 24 Stones",       5, 15, 3, 60000, 0,    650, 24, 0 },

        // 38..51: Elemental Cores & Crystals (14) - Boss Raid & EXP Archive
        { "Pyre Spark",        "PYRE",  "Use: +450 EXP + 25 Dust",                         0, 22, 1, 0,     450,  25,  0,  0 },
        { "Ember Ruby",        "RUBY",  "Use: +1,400 EXP + 55 Dust + 2 Stones",            1, 22, 2, 0,     1400, 55,  2,  0 },
        { "Frost Shard",       "FROST", "Use: +650 EXP + 30 Dust",                         0, 15, 1, 0,     650,  30,  0,  0 },
        { "Glacial Sapphire",  "SAPPH", "Use: +2,200 EXP + 75 Dust + 3 Stones",            2, 22, 2, 0,     2200, 75,  3,  0 },
        { "Gale Feather",      "GALE",  "Use: +1,200 EXP + 1,200 Coins",                   1, 21, 1, 1200,  1200, 0,   0,  0 },
        { "Tempest Emerald",   "EMRLD", "Use: +3,800 Coins + 3,000 EXP + 4 Stones",        2, 22, 0, 3800,  3000, 0,   4,  0 },
        { "Terra Amber",       "AMBER", "Use: +1,800 EXP + 90 Dust",                       1, 15, 2, 0,     1800, 90,  0,  0 },
        { "Quake Topaz",       "TOPAZ", "Use: +7,500 Coins + 150 Dust + 6 Stones",         3, 22, 2, 7500,  0,    150, 6,  0 },
        { "Shadow Onyx",       "ONYX",  "Use: +5,200 EXP + 180 Dust + 7 Stones",           3, 16, 3, 0,     5200, 180, 7,  0 },
        { "Void Amethyst",     "AMETH", "Use: +8,800 EXP + 260 Dust + 10 Stones",          3, 22, 3, 0,     8800, 260, 10, 0 },
        { "Radiant Pearl",     "PEARL", "Use: +22,000 Coins + 6,000 EXP + 12 Stones",      4, 19, 0, 22000, 6000, 0,   12, 0 },
        { "Solar Quartz",      "QUART", "Use: +14,000 EXP + 320 Dust + 14 Stones",         4, 8,  1, 0,     14000,320, 14, 0 },
        { "Chrono Opal",       "OPAL",  "Use: +24,000 EXP + 350 Dust + 16 Stones",         5, 10, 3, 0,     24000,350, 16, 0 },
        { "Abyssal Prism",     "PRISM", "Use: +45,000 Coins + 30,000 EXP + 25 Stones",     5, 22, 3, 45000, 30000,0,   25, 0 },

        // 52..65: Tactical EXP Tomes & Hero Chronicles (14) - EXP Archive
        { "Apprentice Note",   "NOTE",  "Use: +350 Hero EXP (Books)",                      0, 13, 1, 0,     350,  0,   0,  0 },
        { "Field Manual",      "MANUL", "Use: +850 Hero EXP (Books)",                      0, 0,  1, 0,     850,  0,   0,  0 },
        { "Knight Chronicle",  "CHRNL", "Use: +1,600 Hero EXP + 1 Stone",                 1, 0,  1, 0,     1600, 0,   1,  0 },
        { "Strategist Folio",  "FOLIO", "Use: +2,600 Hero EXP + 2 Stones",                1, 13, 1, 0,     2600, 0,   2,  0 },
        { "Warlord Memoir",    "MEMOR", "Use: +4,500 Hero EXP + 3 Stones",                2, 0,  1, 0,     4500, 0,   3,  0 },
        { "Royal Edict",       "EDICT", "Use: +6,800 Hero EXP + 3,000 Coins",              2, 13, 1, 3000,  6800, 0,   0,  0 },
        { "Archmage Codex",    "ARCMG", "Use: +11,000 Hero EXP + 5 Stones",                3, 0,  1, 0,     11000,0,   5,  0 },
        { "Sovereign Treatise","TREAT", "Use: +15,500 Hero EXP + 7 Stones",                3, 13, 1, 0,     15500,0,   7,  0 },
        { "Celestial Scroll",  "CSCRL", "Use: +22,000 Hero EXP + 10 Stones",               4, 0,  1, 0,     22000,0,   10, 0 },
        { "Hero Memory Shard", "MEMRY", "Use: +9,500 Hero EXP + 6 Stones",                 3, 14, 1, 0,     9500, 0,   6,  0 },
        { "Valor Insight",     "VALOR", "Use: +28,000 Hero EXP + 12 Stones",               4, 14, 1, 0,     28000,0,   12, 0 },
        { "Awakening Spark",   "AWAKE", "Use: +36,000 Hero EXP + 15 Stones",               4, 8,  1, 0,     36000,0,   15, 0 },
        { "Legend Blueprint",  "LGNDB", "Use: +48,000 Hero EXP + 200 Dust + 18 Stones",    5, 20, 1, 0,     48000,200, 18, 0 },
        { "Eternal Chronicle", "ETRNC", "Use: +75,000 Hero EXP + 25 Stones",               5, 0,  3, 0,     75000,0,   25, 0 },

        // 66..79: Ancient Coins & Royal Treasury Treasures (14) - Gold Vault
        { "Bronze Crownlet",   "BRNZC", "Use: +900 Coins",                                 0, 9,  0, 900,   0,    0,   0,  0 },
        { "Silver Ducat",      "DUCAT", "Use: +1,600 Coins",                               0, 19, 0, 1600,  0,    0,   0,  0 },
        { "Gilded Florin",     "FLORN", "Use: +3,000 Coins",                               1, 19, 0, 3000,  0,    0,   0,  0 },
        { "Merchant Seal",     "MSEAL", "Use: +4,800 Coins + 25 Dust",                     1, 4,  0, 4800,  0,    25,  0,  0 },
        { "Noble Signet",      "SIGNT", "Use: +7,500 Coins + 3 Stones",                    2, 19, 0, 7500,  0,    0,   3,  0 },
        { "Emerald Cameo",     "CAMEO", "Use: +11,500 Coins + 4 Stones",                   2, 22, 0, 11500, 0,    0,   4,  0 },
        { "Sapphire Chalice",  "CHALC", "Use: +16,000 Coins + 6 Stones",                   3, 7,  0, 16000, 0,    0,   6,  0 },
        { "Ivory Idol",        "IDOL",  "Use: +21,000 Coins + 80 Dust",                    3, 4,  0, 21000, 0,    80,  0,  0 },
        { "Golden Astrolabe",  "ASTRO", "Use: +29,000 Coins + 10 Stones",                  3, 19, 0, 29000, 0,    0,   10, 0 },
        { "Pharaoh Scarab",    "SCARB", "Use: +40,000 Coins + 120 Dust",                   4, 11, 0, 40000, 0,    120, 0,  0 },
        { "Jade Dragon Coin",  "JADE",  "Use: +54,000 Coins + 14 Stones",                  4, 19, 0, 54000, 0,    0,   14, 0 },
        { "Imperial Scepter",  "SCPTR", "Use: +75,000 Coins + 18 Stones",                  4, 9,  0, 75000, 0,    0,   18, 0 },
        { "King's Bullion",    "BULLN", "Use: +110,000 Coins + 220 Dust",                  5, 18, 0, 110000,0,    220, 0,  0 },
        { "Crown Vault Gem",   "CRWNG", "Use: +160,000 Coins + 25 Stones",                 5, 22, 3, 160000,0,    0,   25, 0 },

        // 80..93: Alchemy Herbs, Elixirs & Stamina Tonics (14) - All Domains
        { "Sunleaf Herb",      "SUNLF", "Use: +400 Coins + 350 EXP",                       0, 21, 1, 400,   350,  0,   0,  0 },
        { "Moonpetal Dew",     "MOONP", "Use: +750 Coins + 650 EXP",                       0, 7,  1, 750,   650,  0,   0,  0 },
        { "Crimson Lotus",     "LOTUS", "Use: +1,800 Coins + 1,400 EXP",                   1, 21, 1, 1800,  1400, 0,   0,  0 },
        { "Frostmint Sprig",   "FMINT", "Use: +2,400 Coins + 35 Dust",                     1, 21, 2, 2400,  0,    35,  0,  0 },
        { "Starbloom Root",    "STBLR", "Use: +4,500 EXP + 50 Dust",                       2, 21, 1, 0,     4500, 50,  0,  0 },
        { "Vitality Tonic",    "TONIC", "Use: +5,000 Coins + 2,500 EXP + 10 Stam",         2, 7,  0, 5000,  2500, 0,   0,  10 },
        { "Mana Essence",      "ESSNC", "Use: +4,200 EXP + 80 Dust + 15 Stam",             2, 7,  1, 0,     4200, 80,  0,  15 },
        { "Alkahest Vial",     "ALKAH", "Use: +9,000 Coins + 140 Dust + 6 Stones",         3, 7,  2, 9000,  0,    140, 6,  0 },
        { "Phoenix Ash",       "PHASH", "Use: +12,000 EXP + 220 Dust + 8 Stones",          3, 8,  3, 0,     12000,220, 8,  0 },
        { "Ambrosia Nectar",   "AMBRO", "Use: +25,000 Coins + 12,000 EXP + 25 Stam",       4, 7,  1, 25000, 12000,0,   0,  25 },
        { "Chrono Elixir",     "CELXR", "Use: +18,000 EXP + 40 Farm Stamina",              4, 10, 3, 0,     18000,0,   0,  40 },
        { "Energy Capsule",    "ENRG+", "Use: +30 Farm Stamina (Overflows Reserve)",       2, 12, 0, 0,     0,    0,   0,  30 },
        { "Hyper Reserve Cell","HCELL", "Use: +90 Farm Stamina (Overflows Reserve)",       4, 23, 2, 0,     0,    0,   0,  90 },
        { "Overdrive Battery", "OVRDV", "Use: +150 Farm Stamina (Overflows Reserve)",      5, 23, 3, 0,     0,    0,   0,  150 },

        // 94..107: Undead & Vampire Boss Trophies / Relics (14) - Boss Raid
        { "Bone Fragment",     "BONE",  "Use: +650 Coins + 25 Dust",                       0, 4,  3, 650,   0,    25,  0,  0 },
        { "Risen Marrow",      "MAROW", "Use: +1,200 Coins + 45 Dust",                     0, 7,  3, 1200,  0,    45,  0,  0 },
        { "Ghoul Fang",        "FANG",  "Use: +2,200 Coins + 70 Dust + 2 Stones",          1, 11, 3, 2200,  0,    70,  2,  0 },
        { "Wraith Ectoplasm",  "ECTO",  "Use: +3,600 Coins + 2,200 EXP",                   1, 7,  3, 3600,  2200, 0,   0,  0 },
        { "Lich Phylactery",   "LICH",  "Use: +6,200 Coins + 130 Dust + 5 Stones",         2, 16, 3, 6200,  0,    130, 5,  0 },
        { "Dread Knight Crest","DRDKC", "Use: +9,500 Coins + 180 Dust + 7 Stones",         2, 4,  3, 9500,  0,    180, 7,  0 },
        { "Necro Bone Idol",   "NECRO", "Use: +14,000 Coins + 5,500 EXP + 9 Stones",       3, 20, 3, 14000, 5500, 0,   9,  0 },
        { "Vampire Fang",      "VFANG", "Use: +18,000 Coins + 240 Dust + 10 Stones",       3, 11, 3, 18000, 0,    240, 10, 0 },
        { "Crimson Chalice",   "VCHAL", "Use: +26,000 Coins + 9,000 EXP + 12 Stones",      3, 7,  3, 26000, 9000, 0,   12, 0 },
        { "Shadow Bat Wing",   "BATWG", "Use: +32,000 Coins + 310 Dust + 14 Stones",       4, 11, 3, 32000, 0,    310, 14, 0 },
        { "Bloodmoon Sigil",   "BMOON", "Use: +48,000 Coins + 16,000 EXP + 16 Stones",     4, 19, 3, 48000, 16000,0,   16, 0 },
        { "Nightmare Crest",   "NMRCR", "Use: +65,000 Coins + 420 Dust + 20 Stones",       4, 4,  3, 65000, 0,    420, 20, 0 },
        { "Vladrik Crest",     "VLADC", "Use: +95,000 Coins + 32,000 EXP + 25 Stones",     5, 9,  3, 95000, 32000,0,   25, 0 },
        { "Eternal Boss Heart","EBRHT", "Use: +140,000 Coins + 45K EXP + 500 Dust + 32 St",5, 8,  3, 140000,45000,500, 32, 0 }
    };
    return kTable[std::clamp(matId, 0, CRAFT_MAT_COUNT - 1)];
}

inline const char* GetCraftMatName(int matId) { return GetCraftMatMeta(matId).name; }
inline const char* GetCraftMatShort(int matId) { return GetCraftMatMeta(matId).shortTag; }
inline const char* GetCraftMatDesc(int matId) { return GetCraftMatMeta(matId).desc; }
inline int GetCraftMatRarityTier(int matId) { return static_cast<int>(GetCraftMatMeta(matId).rarity); }

inline const char* GetCraftMatRarityName(int matId) {
    static const char* kRar[6] = { "COMMON", "UNCOMMON", "RARE", "EPIC", "LEGENDARY", "MYTHIC" };
    return kRar[std::clamp(GetCraftMatRarityTier(matId), 0, 5)];
}

inline Color4 GetCraftMatColor(int matId) {
    switch (GetCraftMatRarityTier(matId)) {
        case 0:  return Color4(0.76f, 0.82f, 0.90f);
        case 1:  return Color4(0.36f, 0.96f, 0.54f);
        case 2:  return Color4(0.36f, 0.78f, 1.00f);
        case 3:  return Color4(0.84f, 0.46f, 1.00f);
        case 4:  return Color4(1.00f, 0.78f, 0.24f);
        default: return Color4(1.00f, 0.36f, 0.48f);
    }
}

inline bool IsCraftMatUsable(int matId) {
    const CraftMatMeta& m = GetCraftMatMeta(matId);
    return (m.coinsGain > 0 || m.expGain > 0 || m.dustGain > 0 || m.stonesGain > 0 || m.stamGain > 0);
}

inline void GetSkillUpgradeMaterialReq(int curSkillLv, int& outMatId, int& outMatQty) {
    int lv = std::clamp(curSkillLv, 0, 9);
    if (lv < 3) {
        outMatId = Mat_WarScroll;
        outMatQty = 2 + lv * 2;        // 2, 4, 6
    } else if (lv < 6) {
        outMatId = Mat_ArcaneTome;
        outMatQty = 3 + (lv - 3) * 3;  // 3, 6, 9
    } else if (lv < 9) {
        outMatId = Mat_SovereignCodex;
        outMatQty = 4 + (lv - 6) * 4;  // 4, 8, 12
    } else {
        outMatId = Mat_DivineGrimoire;
        outMatQty = 6;                 // Lv 10 Crown!
    }
}

inline void GetHeroBreakthroughMatReq(int nextTier, int& outMatId, int& outMatQty) {
    int t = std::clamp(nextTier, 1, 16);
    if (t == 1)       { outMatId = Mat_BrkIronCrest;    outMatQty = 3; }
    else if (t <= 3)  { outMatId = Mat_BrkSilverSigil;  outMatQty = 3 + (t - 2) * 3; }
    else if (t <= 6)  { outMatId = Mat_BrkCobaltOrb;    outMatQty = 4 + (t - 4) * 3; }
    else if (t == 7)  { outMatId = Mat_BrkCobaltOrb;    outMatQty = 15; }
    else if (t <= 10) {
        static const int kCrimson[3] = { 12, 20, 30 };
        outMatId = Mat_BrkCrimsonRelic;
        outMatQty = kCrimson[t - 8];
    } else if (t <= 13) {
        static const int kSolar[3] = { 16, 26, 38 };
        outMatId = Mat_BrkSolarHeart;
        outMatQty = kSolar[t - 11];
    } else {
        static const int kAstral[3] = { 20, 32, 48 };
        outMatId = Mat_BrkAstralCrown;
        outMatQty = kAstral[t - 14];
    }
}

inline void GetHeroBreakthroughCatalystReq(int nextTier, int& outCatId, int& outCatQty) {
    int t = std::clamp(nextTier, 1, 16);
    if (t < 7) {
        outCatId = -1;
        outCatQty = 0;
    } else if (t <= 8) {
        outCatId = Mat_ForgingOre;
        outCatQty = (t == 7) ? 10 : 18;
    } else if (t <= 12) {
        static const int kTuner[4] = { 12, 20, 30, 42 };
        outCatId = Mat_EchoTuner;
        outCatQty = kTuner[t - 9];
    } else {
        static const int kHyper[4] = { 16, 24, 34, 48 };
        outCatId = Mat_Hypertune;
        outCatQty = kHyper[t - 13];
    }
}

inline int GetNeneBreakthroughChronoCoreReq(int nextTier) {
    // Strictly requires Act 4+ Chrono Cores for Lv 40 Breakthrough (nextTier >= 2) and beyond!
    if (nextTier < 2) return 0;
    return 2 + (nextTier - 2) * 2;
}

struct CampaignDropSummary {
    std::vector<std::pair<int, int>> materials;
    uint64_t bonusForgeDust = 0;
};

inline CampaignDropSummary RollCampaignMaterialDrops(int stage1Based, uint64_t matBag[128], uint64_t& forgeDust, int domainHint = -1) {
    CampaignDropSummary res{};
    int stg = std::clamp(stage1Based, 1, TOTAL_CAMPAIGN_STAGES);
    int act = std::clamp(GetStageAct(stg), 1, 12);
    bool isBossStage = ((stg % 20) == 0);
    bool isMiniStage = ((stg % 5) == 0);

    auto addDrop = [&](int id, int qty) {
        if (id < 0 || id >= CRAFT_MAT_COUNT || qty <= 0) return;
        matBag[id] += (uint64_t)qty;
        for (auto& p : res.materials) {
            if (p.first == id) { p.second += qty; return; }
        }
        res.materials.push_back({ id, qty });
    };

    // 1. Skill Talent Manuals (Skill Manuals & Tech Tomes)
    int rollRolls = 1 + (rand() % 2) + (isMiniStage ? 1 : 0);
    for (int i = 0; i < rollRolls; i++) {
        int r = rand() % 100;
        if (act <= 3) {
            addDrop((r < 72) ? Mat_WarScroll : Mat_ArcaneTome, 1 + (rand() % 2));
        } else if (act <= 6) {
            int mid = (r < 38) ? Mat_WarScroll : ((r < 80) ? Mat_ArcaneTome : Mat_SovereignCodex);
            addDrop(mid, 1 + (rand() % 3));
        } else if (act <= 9) {
            int mid = (r < 36) ? Mat_ArcaneTome : ((r < 82) ? Mat_SovereignCodex : Mat_DivineGrimoire);
            addDrop(mid, 1 + (rand() % 3));
        } else {
            addDrop((r < 55) ? Mat_SovereignCodex : Mat_DivineGrimoire, 2 + (rand() % 3));
        }
    }

    // 2. Ascension / Overclock Relics (Tier-scaled rarity!)
    int brkRolls = 1 + (rand() % 2) + (isBossStage ? 1 : 0);
    for (int i = 0; i < brkRolls; i++) {
        int r = rand() % 100;
        if (act == 1) {
            addDrop((r < 80) ? Mat_BrkIronCrest : Mat_BrkSilverSigil, 1 + (rand() % 2));
        } else if (act <= 3) {
            int mid = (r < 44) ? Mat_BrkIronCrest : ((r < 86) ? Mat_BrkSilverSigil : Mat_BrkCobaltOrb);
            addDrop(mid, 1 + (rand() % 2));
        } else if (act <= 6) {
            int mid = (r < 32) ? Mat_BrkSilverSigil : ((r < 76) ? Mat_BrkCobaltOrb : Mat_BrkCrimsonRelic);
            addDrop(mid, 1 + (rand() % 3));
        } else if (act <= 9) {
            int mid = (r < 32) ? Mat_BrkCobaltOrb : ((r < 76) ? Mat_BrkCrimsonRelic : Mat_BrkSolarHeart);
            addDrop(mid, 2 + (rand() % 3));
        } else {
            int mid = (r < 30) ? Mat_BrkCrimsonRelic : ((r < 70) ? Mat_BrkSolarHeart : Mat_BrkAstralCrown);
            addDrop(mid, 2 + (rand() % 3));
        }
    }

    // 3. Diverse 108-Material Domain & World Drops (Ores, Elemental Cores, EXP Tomes, Antiques, Herbs & Boss Trophies!)
    int maxRarAllowed = (act <= 2) ? 2 : ((act <= 4) ? 3 : ((act <= 7) ? 4 : 5));
    int extraPools = (domainHint >= 0) ? (3 + (domainHint == 3 ? 2 : 0)) : 2;
    for (int e = 0; e < extraPools; e++) {
        int cands[32];
        int nCand = 0;
        for (int id = 24; id < CRAFT_MAT_COUNT; id++) {
            const CraftMatMeta& m = GetCraftMatMeta(id);
            if ((int)m.rarity > maxRarAllowed) continue;
            if (domainHint < 0 || (int)m.domainHint == domainHint || (e == 0 && (rand() % 3) == 0)) {
                cands[nCand++] = id;
                if (nCand >= 32) break;
            }
        }
        if (nCand > 0) {
            int chosen = cands[rand() % nCand];
            addDrop(chosen, 1 + (rand() % 3));
        }
    }

    // 4. Royal EXP Reports (Always drop 1-2 EXP items)
    {
        int rExp = rand() % 100;
        if (act <= 2)       addDrop((rExp < 82) ? Mat_ExpChip : Mat_HeroWrit, 1 + (rand() % 2));
        else if (act <= 5)  addDrop((rExp < 45) ? Mat_ExpChip : ((rExp < 88) ? Mat_HeroWrit : Mat_ExpCore), 1 + (rand() % 3));
        else                addDrop((rExp < 45) ? Mat_HeroWrit : Mat_ExpCore, 1 + (rand() % 3));
    }

    // 5. Citadel Forge Ore, Tuners & Hypertune Catalysts
    {
        int rF = rand() % 100;
        if (act <= 3)       addDrop(Mat_ForgingOre, 1 + (rand() % 2));
        else if (act <= 7)  addDrop((rF < 62) ? Mat_ForgingOre : Mat_EchoTuner, 1 + (rand() % 2));
        else                addDrop((rF < 40) ? Mat_EchoTuner : Mat_Hypertune, 1 + (rand() % 2));
    }

    // 6. Ancient Ooparts & Waveworn Relics (2 diverse rolls!)
    {
        static const int kOoparts[5] = { Mat_WolfseggIngot, Mat_NebraDisc, Mat_WaveWhisper, Mat_RohoncSlab, Mat_VoynichVial };
        int maxPool = (act <= 2) ? 3 : ((act <= 4) ? 4 : 5);
        int oRolls = 1 + (rand() % 2);
        for (int i = 0; i < oRolls; i++) {
            addDrop(kOoparts[rand() % maxPool], 1 + (rand() % 2));
        }
    }

    // 7. Act 4+ Exclusive Nene Lv40+ Chrono Core Drop (ZERO chance in Act 1..3!) + Rare Aether Battery
    if (act >= 4) {
        if (isMiniStage || (rand() % 100) < 76) {
            int cQty = 1 + (act >= 7 ? 1 : 0) + (isBossStage ? 1 : 0) + (rand() % 2);
            addDrop(Mat_ChronoCore, cQty);
        }
        if (act >= 6 && (isMiniStage || (rand() % 100) < 35)) {
            addDrop(Mat_DragonSeal, 1 + (rand() % 2));
        }
    }
    if ((rand() % 100) < (isBossStage ? 45 : 18)) {
        addDrop(Mat_AetherBattery, 1);
    }

    // 8. Random Bonus Forge Dust
    res.bonusForgeDust = (uint64_t)(12 + act * 8 + (rand() % (10 + act * 10)));
    forgeDust += res.bonusForgeDust;
    return res;
}

inline int GetChestUnlockClearedReq(int chestTier) {
    return 80 + std::clamp(chestTier, 0, CHEST_TIER_COUNT - 1) * 25;
}

inline std::string GetChestUnlockStageCode(int chestTier) {
    return FormatStageCode(GetChestUnlockClearedReq(chestTier) + 1);
}

inline int GetChestStartRarity(int chestTier) {
    static const int kStart[CHEST_TIER_COUNT] = { 0, 1, 2, 4, 5, 7, 8 };
    return kStart[std::clamp(chestTier, 0, CHEST_TIER_COUNT - 1)];
}

inline int GetChestPriceCoins(int chestTier) {
    static const int kPrices[CHEST_TIER_COUNT] = { 500, 1800, 5500, 15000, 38000, 85000, 180000 };
    return kPrices[std::clamp(chestTier, 0, CHEST_TIER_COUNT - 1)];
}

inline const char* GetChestDisplayName(int chestTier) {
    switch (std::clamp(chestTier, 0, CHEST_TIER_COUNT - 1)) {
        case 1:  return "LV.2 APPRENTICE CHEST";
        case 2:  return "LV.3 VANGUARD CHEST";
        case 3:  return "LV.4 VETERAN CHEST";
        case 4:  return "LV.5 WARLORD CHEST";
        case 5:  return "LV.6 IMPERIAL CHEST";
        case 6:  return "LV.7 SOVEREIGN CHEST";
        default: return "LV.1 NOVICE CHEST";
    }
}

inline const int* GetChestRarityBps(int chestTier) {
    // Basis points per rarity out of 10,000 (= 100.00%):
    // 7 Progressive Chest Levels unlocking at Stage 5-1 + every 25 campaign stages:
    // Lv.1 (5-1):   T..R     (0..6)   | High-tier (Pos 4..7) = 5.00%
    // Lv.2 (6-6):   N..R+    (1..7)   | High-tier (Pos 4..7) = 7.50%
    // Lv.3 (7-11):  N+..SR   (2..8)   | High-tier (Pos 4..7) = 10.00%
    // Lv.4 (8-16):  U+..SSR- (4..10)  | High-tier (Pos 4..7) = 13.00%
    // Lv.5 (10-1):  R-..SSR  (5..11)  | High-tier (Pos 4..7) = 16.00%
    // Lv.6 (11-6):  R+..UR   (7..13)  | High-tier (Pos 4..7) = 19.00%
    // Lv.7 (12-11): SR..LR   (8..14)  | High-tier (Pos 4..7) = 22.00%
    static const int kWeights[CHEST_TIER_COUNT][GEAR_RARITY_COUNT] = {
        //  0     1     2     3     4     5     6     7     8     9    10    11    12    13    14
        //  T     N    N+     U    U+    R-     R    R+    SR   SR+  SSR-  SSR  SSR+   UR    LR
        { 4800, 3200, 1500,  380,  100,   18,    2,    0,    0,    0,    0,    0,    0,    0,    0 },
        {    0, 4400, 3150, 1700,  530,  165,   47,    8,    0,    0,    0,    0,    0,    0,    0 },
        {    0,    0, 4000, 3100, 1900,  680,  230,   75,   15,    0,    0,    0,    0,    0,    0 },
        {    0,    0,    0,    0, 3600, 3100, 2000,  860,  320,  100,   20,    0,    0,    0,    0 },
        {    0,    0,    0,    0,    0, 3200, 3050, 2150, 1020,  410,  140,   30,    0,    0,    0 },
        {    0,    0,    0,    0,    0,    0,    0, 2850, 3000, 2250, 1200,  490,  170,   40,    0 },
        {    0,    0,    0,    0,    0,    0,    0,    0, 2500, 2900, 2400, 1340,  580,  220,   60 }
    };
    return kWeights[std::clamp(chestTier, 0, CHEST_TIER_COUNT - 1)];
}

inline GearItem RollSingleGachaGear(int chestTier, uint32_t nextUid, int* pPityCounter = nullptr, bool* pOutPityTriggered = nullptr, int forcedSlot = -1) {
    int c = std::clamp(chestTier, 0, CHEST_TIER_COUNT - 1);
    int startTier = GetChestStartRarity(c); // Each chest spans exactly 7 consecutive tiers
    uint8_t rar = static_cast<uint8_t>(startTier);

    bool isPityTrigger = false;
    if (pPityCounter) {
        (*pPityCounter)++;
        if (*pPityCounter >= 75) {
            isPityTrigger = true;
            *pPityCounter = 0; // Hard 75-roll guarantee triggers & resets cleanly!
        }
    }
    if (pOutPityTriggered) *pOutPityTriggered = isPityTrigger;

    if (isPityTrigger) {
        // Guaranteed Position 4..7 at 75 rolls:
        // Position 4: 40%, Position 5: 35%, Position 6: 15%, Position 7: 10% (5% + 5% bonus jackpot)
        int r = rand() % 1000;
        int chosenPos = 4;
        if (r < 400)       chosenPos = 4; // 40.0%
        else if (r < 750)  chosenPos = 5; // 35.0%
        else if (r < 900)  chosenPos = 6; // 15.0%
        else               chosenPos = 7; // 10.0% (5% + 5% jackpot)
        rar = static_cast<uint8_t>(std::min(GEAR_RARITY_COUNT - 1, startTier + (chosenPos - 1)));
    } else {
        const int* weights = GetChestRarityBps(c);
        int roll = rand() % 10000;
        int acc = 0;
        for (int i = 0; i < GEAR_RARITY_COUNT; i++) {
            acc += weights[i];
            if (roll < acc) {
                rar = static_cast<uint8_t>(i);
                break;
            }
        }
    }

    GearItem it{};
    it.uid = nextUid;
    if (forcedSlot >= 0 && forcedSlot <= 5) {
        it.slot = static_cast<uint8_t>(forcedSlot);
        it.weaponKind = (it.slot == static_cast<uint8_t>(GearSlot::Weapon)) ? static_cast<uint8_t>(rand() % 5) : 0;
    } else {
        // Chests drop ONLY the 5 Armor slots (Weapons come exclusively from Recruit Gacha Banners)
        static const uint8_t kArmorSlots[5] = {
            static_cast<uint8_t>(GearSlot::Helmet),
            static_cast<uint8_t>(GearSlot::Chestplate),
            static_cast<uint8_t>(GearSlot::Gauntlets),
            static_cast<uint8_t>(GearSlot::Greaves),
            static_cast<uint8_t>(GearSlot::Boots)
        };
        it.slot = kArmorSlots[rand() % 5];
        it.weaponKind = 0;
    }
    it.rarity = rar;
    // Set belongs ONLY to U (3) and above!
    if (rar >= static_cast<uint8_t>(GearRarity::U)) {
        if (rar >= static_cast<uint8_t>(GearRarity::UR)) {
            it.setId = static_cast<uint8_t>(5 + (rand() % 2)); // Solar Imperial / Prismatic Eternal bias
        } else {
            it.setId = static_cast<uint8_t>(1 + (rand() % 6));
        }
    } else {
        it.setId = 0;
    }

    // Gacha-realistic roll quality skew: low-to-mid rolls much more common than max rolls!
    auto skewedRand01 = []() -> float {
        float u = (float)(rand() % 1001) / 1000.0f;
        return std::pow(u, 2.15f);
    };
    float sc = GetGearRarityScale(rar) * (0.88f + 0.18f * skewedRand01());
    float fineRoll = 0.88f + 0.18f * skewedRand01();

    auto pickWeighted = [](const std::pair<GearStatType, int>* cand, int n) -> GearStatType {
        int tot = 0;
        for (int i = 0; i < n; i++) tot += cand[i].second;
        int r = rand() % std::max(1, tot);
        int a = 0;
        for (int i = 0; i < n; i++) {
            a += cand[i].second;
            if (r < a) return cand[i].first;
        }
        return cand[0].first;
    };

    // Weighted Main Stat pools: Flat HP / Flat DEF / HP% / HP Regen/3s roll commonly;
    // Good offensive stats (%ATK, Crit Rate, Crit DMG) have strictly reduced drop rates!
    GearStatType chosenMain = GearStatType::HpFlat;
    switch (static_cast<GearSlot>(it.slot)) {
        case GearSlot::Helmet: {
            static const std::pair<GearStatType, int> p[] = {
                {GearStatType::HpFlat, 52}, {GearStatType::HpPct, 22}, {GearStatType::HpRegen, 14},
                {GearStatType::DmgFlat, 8}, {GearStatType::CritPct, 2}, {GearStatType::CritDmgPct, 2}
            };
            chosenMain = pickWeighted(p, 6);
            break;
        }
        case GearSlot::Chestplate: {
            static const std::pair<GearStatType, int> p[] = {
                {GearStatType::ArmorFlat, 50}, {GearStatType::HpPct, 24}, {GearStatType::HpRegen, 14},
                {GearStatType::HpFlat, 9}, {GearStatType::AtkSpdPct, 3}
            };
            chosenMain = pickWeighted(p, 5);
            break;
        }
        case GearSlot::Gauntlets: {
            static const std::pair<GearStatType, int> p[] = {
                {GearStatType::HpFlat, 38}, {GearStatType::ArmorFlat, 34}, {GearStatType::HpRegen, 12},
                {GearStatType::AtkSpdPct, 6}, {GearStatType::DmgPct, 6}, {GearStatType::CritPct, 2}, {GearStatType::CritDmgPct, 2}
            };
            chosenMain = pickWeighted(p, 7);
            break;
        }
        case GearSlot::Weapon: {
            static const std::pair<GearStatType, int> p[] = {
                {GearStatType::DmgFlat, 48}, {GearStatType::HpFlat, 28}, {GearStatType::HpRegen, 8},
                {GearStatType::AtkSpdPct, 6}, {GearStatType::DmgPct, 6}, {GearStatType::CritPct, 2}, {GearStatType::CritDmgPct, 2}
            };
            chosenMain = pickWeighted(p, 7);
            break;
        }
        case GearSlot::Greaves: {
            static const std::pair<GearStatType, int> p[] = {
                {GearStatType::HpFlat, 40}, {GearStatType::ArmorFlat, 30}, {GearStatType::HpPct, 18},
                {GearStatType::HpRegen, 8}, {GearStatType::DmgPct, 4}
            };
            chosenMain = pickWeighted(p, 5);
            break;
        }
        case GearSlot::Boots: {
            static const std::pair<GearStatType, int> p[] = {
                {GearStatType::HpFlat, 38}, {GearStatType::ArmorFlat, 32}, {GearStatType::MoveSpdPct, 20},
                {GearStatType::AtkSpdPct, 6}, {GearStatType::CritPct, 2}, {GearStatType::CritDmgPct, 2}
            };
            chosenMain = pickWeighted(p, 6);
            break;
        }
        default: chosenMain = GearStatType::HpFlat; break;
    }

    it.mainType = static_cast<uint8_t>(chosenMain);
    switch (chosenMain) {
        case GearStatType::HpFlat:     it.mainVal = std::round(45.0f * sc); break;
        case GearStatType::ArmorFlat:  it.mainVal = std::round(12.0f * sc); break;
        case GearStatType::DmgFlat:    it.mainVal = std::round(8.0f * sc);  break;
        case GearStatType::HpPct:      it.mainVal = std::round((4.5f + rar * 1.5f) * fineRoll * 10.0f) * 0.1f; break;
        case GearStatType::DmgPct:     it.mainVal = std::round((4.0f + rar * 1.4f) * fineRoll * 10.0f) * 0.1f; break;
        case GearStatType::AtkSpdPct:  it.mainVal = std::round((3.0f + rar * 1.1f) * fineRoll * 10.0f) * 0.1f; break;
        case GearStatType::MoveSpdPct: it.mainVal = std::round((2.0f + rar * 1.0f) * fineRoll * 10.0f) * 0.1f; break;
        case GearStatType::CritPct:    it.mainVal = std::round((2.6f + rar * 1.05f) * fineRoll * 10.0f) * 0.1f; break;
        case GearStatType::HpRegen:    it.mainVal = std::max(4.0f, std::round(14.0f * sc)); break;
        case GearStatType::CritDmgPct: it.mainVal = std::round((6.0f + rar * 2.2f) * fineRoll * 10.0f) * 0.1f; break;
        default:                       it.mainVal = std::round(45.0f * sc); break;
    }

    // Roll 5 STRICTLY DISTINCT Substats using Weighted Sampling WITHOUT Replacement:
    // Common/defensive stats (HpFlat 34, ArmorFlat 32, HpRegen/3s 24, DmgFlat 20, HpPct 16, MoveSpdPct 10) roll frequently;
    // Good offensive chase stats (DmgPct %ATK = 3, CritPct = 2, CritDmgPct = 2) have heavily reduced gacha drop rates!
    static const int kSubWeights[10] = { 34, 16, 20, 3, 32, 5, 10, 2, 24, 2 };
    bool usedSub[10] = {};
    for (int i = 0; i < 5; i++) {
        int totW = 0;
        for (int s = 0; s < 10; s++) {
            if (!usedSub[s]) totW += kSubWeights[s];
        }
        int pickR = rand() % std::max(1, totW);
        int accW = 0;
        uint8_t st = 0;
        for (int s = 0; s < 10; s++) {
            if (usedSub[s]) continue;
            accW += kSubWeights[s];
            if (pickR < accW) { st = static_cast<uint8_t>(s); break; }
        }
        usedSub[st] = true;
        it.subTypes[i] = st;
        float subRand = 0.78f + 0.36f * skewedRand01(); // Skewed low; high substat rolls rare!
        switch (static_cast<GearStatType>(st)) {
            case GearStatType::HpFlat:     it.subVals[i] = std::round(16.0f * sc * subRand); break;
            case GearStatType::HpPct:      it.subVals[i] = std::min(6.5f,  (1.1f + rar * 0.42f) * subRand); break;
            case GearStatType::DmgFlat:    it.subVals[i] = std::round(2.4f * sc * subRand); break;
            case GearStatType::DmgPct:     it.subVals[i] = std::min(6.0f,  (0.9f + rar * 0.38f) * subRand); break;
            case GearStatType::ArmorFlat:  it.subVals[i] = std::round(2.8f * sc * subRand); break;
            case GearStatType::AtkSpdPct:  it.subVals[i] = std::min(5.0f,  (0.8f + rar * 0.32f) * subRand); break;
            case GearStatType::MoveSpdPct: it.subVals[i] = std::min(4.2f,  (0.7f + rar * 0.28f) * subRand); break;
            case GearStatType::CritPct:    it.subVals[i] = std::min(6.8f,  (1.1f + rar * 0.45f) * subRand); break;
            case GearStatType::HpRegen:    it.subVals[i] = std::max(2.0f,  std::round(5.5f * sc * subRand)); break;
            case GearStatType::CritDmgPct: it.subVals[i] = std::min(14.0f, (2.2f + rar * 0.85f) * subRand); break;
            default:                       it.subVals[i] = 2.0f; break;
        }
    }
    return it;
}

} // namespace MedievalTD
