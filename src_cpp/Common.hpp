#pragma once

#ifndef NOMINMAX
#define NOMINMAX 1
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <array>
#include <algorithm>

namespace MedievalTD {

// --- 3D MATH VECTORS ---
struct Vec3 {
    float x, y, z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator/(float s) const { return (std::abs(s) > 0.00001f) ? Vec3(x / s, y / s, z / s) : Vec3(0, 0, 0); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }

    float lengthSq() const { return x * x + y * y + z * z; }
    float length() const { return std::sqrt(lengthSq()); }

    Vec3 normalized() const {
        float l = length();
        if (l < 0.0001f) return Vec3(0, 0, 0);
        return Vec3(x / l, y / l, z / l);
    }

    static float distance(const Vec3& a, const Vec3& b) {
        return (a - b).length();
    }

    static Vec3 lerp(const Vec3& a, const Vec3& b, float t) {
        return Vec3(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t);
    }
};

struct Color4 {
    float r, g, b, a;
    Color4() : r(1), g(1), b(1), a(1) {}
    Color4(float _r, float _g, float _b, float _a = 1.0f) : r(_r), g(_g), b(_b), a(_a) {}
};

// --- GAME ENUMS ---
enum class GameDifficulty {
    Normal = 0,
    Hard = 1,
    VeryHard = 2,
    Nightmare = 3,
    Ultimate = 4
};

struct DifficultyConfig {
    GameDifficulty id;
    const char* name;
    const char* shortName;
    const char* mechSummary;
    int startingGold;
    float hpMult;
    float dmgMult;
    float moveSpeedMult;
    float goldMult;
    float crRewardMult;
    float bossWindupMult;
    float bossIntervalMult;
    float spawnCountMult;
    float spawnIntervalMult;
    Color4 color;
};

inline const DifficultyConfig& GetDifficultyConfig(GameDifficulty diff) {
    static const DifficultyConfig kConfigs[5] = {
        { GameDifficulty::Normal,    "NORMAL",    "NORMAL",
          "5,000G Start (100%) | Same HP | 1.00x Horde",
          5000, 1.0f, 1.0f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, Color4(0.42f, 0.90f, 0.55f, 1.0f) },
        { GameDifficulty::Hard,      "HARD",      "HARD",
          "4,000G Start (-20%) | Same HP | 1.35x Horde + Tankier Units",
          4000, 1.0f, 1.0f, 1.04f, 0.85f, 1.25f, 0.90f, 0.88f, 1.35f, 0.80f, Color4(0.96f, 0.77f, 0.24f, 1.0f) },
        { GameDifficulty::VeryHard,  "VERY HARD", "V.HARD",
          "3,250G Start (-35%) | Same HP | 1.75x Horde + Tankier Units",
          3250, 1.0f, 1.0f, 1.08f, 0.75f, 1.60f, 0.82f, 0.78f, 1.75f, 0.65f, Color4(1.00f, 0.52f, 0.18f, 1.0f) },
        { GameDifficulty::Nightmare, "NIGHTMARE", "NGHTMRE",
          "2,500G Start (-50%) | Same HP | 2.25x Horde + Tankier Units",
          2500, 1.0f, 1.0f, 1.12f, 0.62f, 2.10f, 0.75f, 0.68f, 2.25f, 0.52f, Color4(0.98f, 0.24f, 0.30f, 1.0f) },
        { GameDifficulty::Ultimate,  "ULTIMATE",  "ULTIMATE",
          "1,500G Start (-70%) | Same HP | 2.85x Horde + Tankier Units",
          1500, 1.0f, 1.0f, 1.16f, 0.50f, 3.00f, 0.68f, 0.58f, 2.85f, 0.42f, Color4(0.86f, 0.28f, 1.00f, 1.0f) }
    };
    int idx = std::clamp(static_cast<int>(diff), 0, 4);
    return kConfigs[idx];
}

enum class FarmDomainType : int {
    Gold = 0,
    Exp = 1,
    Forge = 2,
    Boss = 3
};

inline const char* GetRomanNumeral(int tier1To10) {
    static const char* kRomans[10] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X" };
    return kRomans[std::clamp(tier1To10, 1, 10) - 1];
}

inline const char* GetFarmDomainName(FarmDomainType d) {
    switch (d) {
        case FarmDomainType::Gold:  return "GOLD VAULT";
        case FarmDomainType::Exp:   return "EXP ARCHIVE";
        case FarmDomainType::Forge: return "FORGE CALYX";
        case FarmDomainType::Boss:  return "RAID";
        default:                    return "GOLD VAULT";
    }
}

inline int GetFarmStaminaCost(FarmDomainType d) {
    // Normal Farm = 40 Stamina/run; Boss Raid = 2.5x Stamina (100/run) with huge rewards!
    return (d == FarmDomainType::Boss) ? 100 : 40;
}

// Farm Domain Gold Rule: Normal = 100% (5,000G start), Harder modes = -20% / -35% / -50% / -70%
inline float GetFarmGoldMultiplier(GameDifficulty diff) {
    static const float kMult[5] = { 1.00f, 0.80f, 0.65f, 0.50f, 0.30f };
    return kMult[std::clamp(static_cast<int>(diff), 0, 4)];
}

// Balanced Tier Curve (I -> X): approachable & rewarding instead of impossible exponential spikes!
inline double GetFarmEnemyHpScale(int tier1To10) {
    static const double kHp[10] = { 1.0, 1.6, 2.6, 4.2, 6.8, 11.0, 17.5, 28.0, 45.0, 72.0 };
    return kHp[std::clamp(tier1To10, 1, 10) - 1];
}

inline float GetFarmEnemyDmgScale(int tier1To10) {
    static const float kDmg[10] = { 1.00f, 1.15f, 1.32f, 1.52f, 1.75f, 2.00f, 2.30f, 2.65f, 3.05f, 3.50f };
    return kDmg[std::clamp(tier1To10, 1, 10) - 1];
}

// Effective simulation speed curve:
//   UI 0.5x -> 1.0x real-world speed
//   UI 1.0x -> 2.0x real-world speed
//   UI 1.0x..10.0x -> smoothly scales from 2.0x up to exact 10.0x real-world speed
inline float GetEffectiveSimSpeedMultiplier(float uiSpeed) {
    float s = std::clamp(uiSpeed, 0.5f, 10.0f);
    if (s <= 1.0f) return s * 2.0f;
    return 2.0f + (s - 1.0f) * (8.0f / 9.0f);
}

enum class GameScreen {
    LoadingScreen,
    AccountAuth,
    MainMenu,
    CoopLobby,
    StoryDialogue,
    StoryArchive,
    Stage11IntroCutscene,
    VladNeneCutscene,
    UpgradeMenu,
    TomeOfLore,
    Battlefield,
    StageClear,
    GameOver,
    SkinShop,
    Casino,
    CampaignMap,
    MinigameMenu,
    MinigameBarrelRoll,
    MinigameSniperDrill,
    MinigameArcade
};

enum class UnitType {
    // Defenders
    Knight,
    HeavyKnight,
    Miner,
    Cannonball,
    ExplosiveBarrel,
    IceMage,
    Assassin,
    MountedKnight,
    Paladin,        // NEW: Holy Radiance Healer & Undead Smiter
    Pyromancer,     // NEW: Greek Fire Cone & Lingering Ground Flames
    StandardBearer, // NEW: Royal War Banner & Army Morale Buff
    SkyRider,       // Aerial Sky Griffin Rider (attacks from above, only damaged by archers & mages)

    // 8 Specialized Defender Units (Distinct tactical roles across Acts I-II):
    Crossbowman,         // Armor-piercing heavy bolt marksman
    Halberdier,          // Long-reach polearm (+60% vs Cavalry & Bosses)
    TempestMage,         // Chain-lightning stormweaver (hits up to 3 enemies + stun)
    Shieldbreaker,       // Warhammer vanguard (shreds -50 enemy Armor + knockback)
    SunCleric,           // Solar purifier (+80% damage vs Undead/Vampires + cleanse)
    Ballista,            // Repeating high-velocity siege bolt engine
    SentinelWarden,      // Ironwood thorns tank (reflects 35% melee damage)
    Valkyrie,            // Heavenly diving winged lancer (aerial, immune to ground melee)

    // 6 Playable Allied Generals (Unlocked starting at Stage 5-1, WASD controlled):
    HeroEmpressXuanYu,   // General 1 (5-1): Defected Empress Xuan Yu in new Kingdom Outfit
    HeroSirGalahad,      // General 2 (5-2): Citadel Lion Champion
    HeroLadyZephyr,      // General 3 (5-3): Royal Frost Arch-Cryomancer
    HeroCaptainLyra,     // General 4 (5-4): Celestial Skybreaker Marshal
    HeroGrimIronbeard,   // General 5 (5-6): Seismic Forgemaster Warlord
    HeroLordDave,        // General 6 (5-7): High Commander of Aldric's Citadel

    // 10 Specialized Support Units & Support Throwables:
    Priest,              // 1. Holy Cleric: Continuous healing light on lowest-HP ally (+45 HP/s)
    BattleMedic,         // 2. Combat Field Doctor: Throws restorative elixir splash flasks
    ShieldSmith,         // 3. Runesmith Enchanter: Adds +40 Armor to allies & repairs castle wall
    WarDrummer,          // 4. Skald / War Drummer: Rhythmic beats grant +45% Damage & +35% Attack Speed
    AegisKnight,         // 5. Sanctuary Guardian: Projects Aegis dome mitigating 50% all incoming damage
    Alchemist,           // 6. Grand Chemist: Throws Rejuvenation Vapor (+HP) & Acid Flask (-Armor)
    Bannerman,           // 7. March Herald: Gives +50% Movement Speed & rapid tactical response
    Chaplain,            // 8. Exorcist Inquisitor: Repels undead with Holy Turn Undead aura & smite blessing
    SupplyQuartermaster, // 9. Logistics Quartermaster: Drops field rations (+HP) & gold resource crates (+20 CR)
    SupportThrower,      // 10. Holy Water & Flashbomb Grenadier: Lobs holy water AoE healing allies & blinding undead

    // Undead
    ZombieStandard,
    ZombieHorn,
    ZombieArcher,
    ZombieMounted,
    ZombieWarlock,
    ZombieQueen,
    ZombieTank,
    ZombieSprint,
    ZombieSniper,
    Necromancer,    // NEW: Dark Corpse Raiser Lich
    OverlordBoss,   // Stage 1-10 Stationary Mini-Boss (20,000 HP, 5 Phases)

    // 5 Endless Mode Calamity Mini-Bosses (Spawn every 5 days):
    MiniBossGraveTitan,     // Day 5, 30... Seismic Stomp (Earthquake knocks back defenders & stuns)
    MiniBossAbyssalButcher,  // Day 10, 35... Bulldozer Charge (Charges through lines, flinging defenders aside)
    MiniBossDreadRevenant,   // Blade Tempest (Whirlwind cyclone & shield concussive shockwave)
    MiniBossBlightBehemoth,  // Toxic Eruption (Caustic slime blast pushes frontlines back)
    MiniBossNetherColossus,  // Singularity Cataclysm (Nether gravity pull & chaotic dispersal)
    // Act V Vampire Dominion Faction
    VampireThrall,           // Fast nocturnal melee vampire with lifesteal fangs
    VampireBatStalker,       // Winged vampire bat-stalker swooping over frontlines
    VampireCrossbow,         // Gothic crimson repeating-crossbow marksman
    VampireNightmare,        // Dread vampire knight riding a shadow nightmare steed
    VampireBloodMage,        // Sanguine Countess casting crimson orbs & blood healing
    VampireLordBoss,         // Stage 5-20 Faction Boss: Lord Vladrik, Crimson Vampire Sovereign

    // 35 Progressive Campaign Roster Troops (Acts II-IV, Every non-milestone stage 2-17 .. 4-19):
    SpearPhalanx, LongbowSniper, PlagueChemist,
    FlameTemplar, RunicGolem, StormArcher, IronLancer, FrostSentinel, WarMonk, SiegeMortar, ChronoMage,
    ShadowBlade, GryphonBomber, TowerShielder, SolarKnight, ArcaneMusketeer, ThunderCavalry, BloodhoundRanger, BastionEngineer,
    JadeMonk, CelestialArcher, DragonHalberdier, StarfireWizard, PhoenixPaladin, AegisPegasus, HeavyCatapult, OracleHealer,
    VanguardBerserker, VoidHunter, LightTemplar, StormDrummer, RoyalDragoon, SunburstMage, CitadelJuggernaut, SeraphVanguard,

    // 30 New Undead Variants (Including Headless Horseman: tanky, fast & deadly!)
    UndeadRisenMilitia,
    UndeadPlagueRat,
    UndeadBoneShielder,
    UndeadCrazedGhoul,
    UndeadBlightBomber,
    UndeadGraveDigger,
    UndeadCryptHound,
    UndeadSkeletalPikeman,
    UndeadRottingJuggernaut,
    UndeadFrostWight,
    UndeadEmberSkeleton,
    UndeadShadowStalker,
    UndeadCrossbowWraith,
    UndeadPyrePyromancer,
    UndeadBansheeWailer,
    UndeadPlagueDoctor,
    UndeadStoneGargoyle,
    UndeadDreadMummy,
    UndeadBloodGhast,
    UndeadDoomSlinger,
    UndeadLichAcolyte,
    UndeadIronExecutioner,
    UndeadSpectralRider,
    UndeadBoneDragonet,
    UndeadVoidHarbinger,
    UndeadObsidianKnight,
    UndeadAbominationHulk,
    UndeadPhantomLancer,
    UndeadNetherArchlich,
    UndeadHeadlessHorseman,

    // 15 Elite Undead Variants (Unlocked after clearing Stage 1-10 -> Stage 1-11+)
    UndeadEliteVanguard,
    UndeadEliteReaper,
    UndeadEliteCrossbow,
    UndeadElitePyromancer,
    UndeadEliteFrostblade,
    UndeadEliteBerserker,
    UndeadEliteCavalier,
    UndeadEliteGargoyle,
    UndeadEliteNecroPriest,
    UndeadEliteShadowAssassin,
    UndeadEliteShieldWall,
    UndeadEliteStormWraith,
    UndeadEliteHellhound,
    UndeadEliteMortar,
    UndeadEliteTempestKnight,

    // 3 Heavy-Armored Non-Boss Juggernaut Undead (5,000 HP / 2,000 Armor: 3 in Act 2, 10 in Act 3, 25 in Act 4)
    UndeadIroncladColossus,
    UndeadDreadBastion,
    UndeadAbyssalBulwark,

    // Advanced Mid/Late Economy Defenders (Added cleanly without shifting earlier enum indices)
    GoldCaravan,         // Fast armored Dwarven Ore Wagon (180G haul capacity)
    TreasuryMint,        // Royal Mint Steward (+40G/13.5s passive mint + +35% Ore Hauler haste aura)
    AscendedKnight,      // Stage 1-10: Sacrifice 100 Knight | 4,000G
    UltimateHeavyBulwark,// Stage 1-20: Sacrifice 40 HeavyKnight | 5,500G
    UltimateFrostArchon, // Stage 2-10: Sacrifice 32 IceMage | 5,000G
    UltimateCavalryMarshal,// Stage 2-20: Sacrifice 26 MountedKnight | 5,800G
    UltimatePaladinExarch, // Stage 3-10: Sacrifice 24 Paladin | 6,000G
    UltimateTempestSovereign,// Stage 3-20: Sacrifice 20 TempestMage | 6,200G
    UltimateValkyrieSeraph,  // Stage 4-10: Sacrifice 16 Valkyrie | 6,800G
    UltimateRunicColossus,   // Stage 4-20: Sacrifice 12 RunicGolem | 7,500G
    UltimateDragonEmperor,   // Stage 5-10: Sacrifice 10 DragonHalberdier | 8,500G
    UltimateSeraphArchangel, // Stage 5-20: Sacrifice 8 SeraphVanguard | 10,000G
    ArcaneAirship,           // Aerial Magic Mining Balloon (mines from above at y=32, 220G)
    ColossusCyclops,         // 20m (100u) Allied Titan Cyclops: Stage 5-1+ only, 10,000G, 10B DMG, 600s CD

    // 10 Shop-Exclusive Elite Support, Ranged, Aerial, Effect-Damage & Power-Buff Units (>10,000 COINS, Steeply Scaled):
    ShopArcaneBard,          // 1.  12,500 COINS: Support & Attack/Speed Buff Bard + Ally Heal
    ShopVenomAlchemist,      // 2.  19,000 COINS: Ranged Acid/Blight AoE + Burn + 40% Slow + Armor Shred
    ShopFalconMarksman,      // 3.  28,500 COINS: Extreme-Range 380u Armor-Piercing Sniper + Stun
    ShopSacredHierophant,    // 4.  42,000 COINS: High Sun Hierophant + Ally Heal/Buff + Solar Burst AoE
    ShopStormFalconRider,    // 5.  65,000 COINS: Aerial Tempest Hawk Rider [FLY] + Chain Lightning Slow/Stun
    ShopChronoArbiter,       // 6.  95,000 COINS: Ranged Temporal Orb (65% Slow AoE) + Ally Heal & Haste Buff
    ShopDragonfireArtillery, // 7. 140,000 COINS: Long-Range 420u Dragon Bombard + 65px Hellfire Burn AoE
    ShopPhoenixSkyLord,      // 8. 210,000 COINS: Aerial Solar Phoenix [FLY] + Firestorm AoE + Ally Heal & Buff
    ShopVoidStarWeaver,      // 9. 310,000 COINS: Ranged Abyssal Star-Weaver + 85% Pierce + Burn/Stun/Slow AoE
    ShopCelestialArchangel,  // 10. 480,000 COINS: Supreme Aerial Archangel [FLY] + 980 DMG Holy Lance AoE + Mega Buff/Heal

    // 40 Additional Shop-Exclusive Units (ShopUnit11 .. ShopUnit50, total 50 Shop Units):
    ShopUnit11, ShopUnit12, ShopUnit13, ShopUnit14, ShopUnit15,
    ShopUnit16, ShopUnit17, ShopUnit18, ShopUnit19, ShopUnit20,
    ShopUnit21, ShopUnit22, ShopUnit23, ShopUnit24, ShopUnit25,
    ShopUnit26, ShopUnit27, ShopUnit28, ShopUnit29, ShopUnit30,
    ShopUnit31, ShopUnit32, ShopUnit33, ShopUnit34, ShopUnit35,
    ShopUnit36, ShopUnit37, ShopUnit38, ShopUnit39, ShopUnit40,
    ShopUnit41, ShopUnit42, ShopUnit43, ShopUnit44, ShopUnit45,
    ShopUnit46, ShopUnit47, ShopUnit48, ShopUnit49, ShopUnit50,

    // 128 New Campaign Troops Unlocked from Stage 5-1 to 12-19 (Every non-milestone stage in Acts V-XII):
    StageTroop001, StageTroop002, StageTroop003, StageTroop004, StageTroop005, StageTroop006, StageTroop007, StageTroop008,
    StageTroop009, StageTroop010, StageTroop011, StageTroop012, StageTroop013, StageTroop014, StageTroop015, StageTroop016,
    StageTroop017, StageTroop018, StageTroop019, StageTroop020, StageTroop021, StageTroop022, StageTroop023, StageTroop024,
    StageTroop025, StageTroop026, StageTroop027, StageTroop028, StageTroop029, StageTroop030, StageTroop031, StageTroop032,
    StageTroop033, StageTroop034, StageTroop035, StageTroop036, StageTroop037, StageTroop038, StageTroop039, StageTroop040,
    StageTroop041, StageTroop042, StageTroop043, StageTroop044, StageTroop045, StageTroop046, StageTroop047, StageTroop048,
    StageTroop049, StageTroop050, StageTroop051, StageTroop052, StageTroop053, StageTroop054, StageTroop055, StageTroop056,
    StageTroop057, StageTroop058, StageTroop059, StageTroop060, StageTroop061, StageTroop062, StageTroop063, StageTroop064,
    StageTroop065, StageTroop066, StageTroop067, StageTroop068, StageTroop069, StageTroop070, StageTroop071, StageTroop072,
    StageTroop073, StageTroop074, StageTroop075, StageTroop076, StageTroop077, StageTroop078, StageTroop079, StageTroop080,
    StageTroop081, StageTroop082, StageTroop083, StageTroop084, StageTroop085, StageTroop086, StageTroop087, StageTroop088,
    StageTroop089, StageTroop090, StageTroop091, StageTroop092, StageTroop093, StageTroop094, StageTroop095, StageTroop096,
    StageTroop097, StageTroop098, StageTroop099, StageTroop100, StageTroop101, StageTroop102, StageTroop103, StageTroop104,
    StageTroop105, StageTroop106, StageTroop107, StageTroop108, StageTroop109, StageTroop110, StageTroop111, StageTroop112,
    StageTroop113, StageTroop114, StageTroop115, StageTroop116, StageTroop117, StageTroop118, StageTroop119, StageTroop120,
    StageTroop121, StageTroop122, StageTroop123, StageTroop124, StageTroop125, StageTroop126, StageTroop127, StageTroop128,

    // 10 Act III-V Female Companion Troops (10 Stages across Acts 3-5 grant 2 Female Defenders):
    FemaleFlameMaiden,    // Stage 3-1  (41)
    FemaleStormHuntress,  // Stage 3-3  (43)
    FemaleLotusNun,       // Stage 3-7  (47)
    FemaleSkyGryphoness,  // Stage 3-12 (52)
    FemaleStarMaiden,     // Stage 4-2  (62)
    FemalePegasusMaiden,  // Stage 4-7  (67)
    FemaleWarDiva,        // Stage 4-14 (74)
    FemaleRoseDuelist,    // Stage 5-2  (82)
    FemaleMoonPriestess,  // Stage 5-7  (87)
    FemaleDawnValkyrie,   // Stage 5-14 (94)

    // 9 Act VI-VII Wu Village (Wujia Village / Ngo Gia Thon) Undead Jiangshi:
    UndeadWuWeakestJiangshi,   // Act 6-1+ (101): "Weakest Jiangshi of Wu Village" carrying stone dumbbell
    UndeadWuBoulderJiangshi,   // Act 6-1+ (101): Chain-bound Jiangshi hauling massive Wu Village boulder
    UndeadWuIronChainJiangshi, // Act 6-1+ (101): Heavy iron-chain & stone-lock courtyard Jiangshi
    UndeadWuBroomHusk,         // Act 6-1+ (101): Fast knocked-crooked Jiangshi swept out by Auntie Wu
    UndeadWuHerbalistZombie,   // Act 6-1+ (101): Toxic medicine-cauldron Herbalist Jiangshi
    UndeadWuStoneMillBrute,    // Act 6-1+ (101): Giant Brute hoisting massive circular Wu stone millwheel
    UndeadWuRogueCultivator,   // Act 6-1+ (101): Fallen Qi cultivator hurling cracked Bagua energy spheres
    UndeadWuLanternSpecter,    // Act 6-1+ (101): Floating [FLY] spectral Jiangshi with green ghost lantern
    UndeadWuAncestralGeneral,  // Act 6-1+ (101): Bronze Qing-armored Ancestral Hall Halberd Jiangshi

    // 45 Act VI+ High-Tier Undead Variants (Spawning from Stage 6-1 [101] onward!):
    UndeadAct6_01, UndeadAct6_02, UndeadAct6_03, UndeadAct6_04, UndeadAct6_05,
    UndeadAct6_06, UndeadAct6_07, UndeadAct6_08, UndeadAct6_09, UndeadAct6_10,
    UndeadAct6_11, UndeadAct6_12, UndeadAct6_13, UndeadAct6_14, UndeadAct6_15,
    UndeadAct6_16, UndeadAct6_17, UndeadAct6_18, UndeadAct6_19, UndeadAct6_20,
    UndeadAct6_21, UndeadAct6_22, UndeadAct6_23, UndeadAct6_24, UndeadAct6_25,
    UndeadAct6_26, UndeadAct6_27, UndeadAct6_28, UndeadAct6_29, UndeadAct6_30,
    UndeadAct6_31, UndeadAct6_32, UndeadAct6_33, UndeadAct6_34, UndeadAct6_35,
    UndeadAct6_36, UndeadAct6_37, UndeadAct6_38, UndeadAct6_39, UndeadAct6_40,
    UndeadAct6_41, UndeadAct6_42, UndeadAct6_43, UndeadAct6_44, UndeadAct6_45,

    // 80 Vampire Dominion Types & Variants (Acts V-XII):
    VampireExt01, VampireExt02, VampireExt03, VampireExt04, VampireExt05, VampireExt06, VampireExt07, VampireExt08, VampireExt09, VampireExt10,
    VampireExt11, VampireExt12, VampireExt13, VampireExt14, VampireExt15, VampireExt16, VampireExt17, VampireExt18, VampireExt19, VampireExt20,
    VampireExt21, VampireExt22, VampireExt23, VampireExt24, VampireExt25, VampireExt26, VampireExt27, VampireExt28, VampireExt29, VampireExt30,
    VampireExt31, VampireExt32, VampireExt33, VampireExt34, VampireExt35, VampireExt36, VampireExt37, VampireExt38, VampireExt39, VampireExt40,
    VampireExt41, VampireExt42, VampireExt43, VampireExt44, VampireExt45, VampireExt46, VampireExt47, VampireExt48, VampireExt49, VampireExt50,
    VampireExt51, VampireExt52, VampireExt53, VampireExt54, VampireExt55, VampireExt56, VampireExt57, VampireExt58, VampireExt59, VampireExt60,
    VampireExt61, VampireExt62, VampireExt63, VampireExt64, VampireExt65, VampireExt66, VampireExt67, VampireExt68, VampireExt69, VampireExt70,
    VampireExt71, VampireExt72, VampireExt73, VampireExt74, VampireExt75, VampireExt76, VampireExt77, VampireExt78, VampireExt79, VampireExt80,

    // 21 Additional Shop-Exclusive Economy Specialists (ShopEco01..12 = Ore/Gold Haulers, ShopEco13..21 = Passive Mints/Bankers):
    ShopEco01, ShopEco02, ShopEco03, ShopEco04, ShopEco05, ShopEco06, ShopEco07,
    ShopEco08, ShopEco09, ShopEco10, ShopEco11, ShopEco12, ShopEco13, ShopEco14,
    ShopEco15, ShopEco16, ShopEco17, ShopEco18, ShopEco19, ShopEco20, ShopEco21,

    // 20 Act VI-VII Sub-Stage Maidens (Unlocked across 20 Sub-Stages of Stages 6-1 to 7-20 | 19 Support + 1 Economy, all Female):
    SubMaiden01, SubMaiden02, SubMaiden03, SubMaiden04, SubMaiden05,
    SubMaiden06, SubMaiden07, SubMaiden08, SubMaiden09, SubMaiden10,
    SubMaiden11, SubMaiden12, SubMaiden13, SubMaiden14, SubMaiden15,
    SubMaiden16, SubMaiden17, SubMaiden18, SubMaiden19, SubMaiden20,

    // 55 Hypnotic Undead Variants (Mind-Control / Sleep / Reverse-March / Puppet-Seal / Shatter-Trance / Illusion):
    UndeadHypno01, UndeadHypno02, UndeadHypno03, UndeadHypno04, UndeadHypno05, UndeadHypno06, UndeadHypno07, UndeadHypno08, UndeadHypno09, UndeadHypno10,
    UndeadHypno11, UndeadHypno12, UndeadHypno13, UndeadHypno14, UndeadHypno15, UndeadHypno16, UndeadHypno17, UndeadHypno18, UndeadHypno19, UndeadHypno20,
    UndeadHypno21, UndeadHypno22, UndeadHypno23, UndeadHypno24, UndeadHypno25, UndeadHypno26, UndeadHypno27, UndeadHypno28, UndeadHypno29, UndeadHypno30,
    UndeadHypno31, UndeadHypno32, UndeadHypno33, UndeadHypno34, UndeadHypno35, UndeadHypno36, UndeadHypno37, UndeadHypno38, UndeadHypno39, UndeadHypno40,
    UndeadHypno41, UndeadHypno42, UndeadHypno43, UndeadHypno44, UndeadHypno45, UndeadHypno46, UndeadHypno47, UndeadHypno48, UndeadHypno49, UndeadHypno50,
    UndeadHypno51, UndeadHypno52, UndeadHypno53, UndeadHypno54, UndeadHypno55,

    // 70 Hypnotic Vampire Dominion Variants (Novel Gothic Models & Sanguine Hypnosis Powers):
    VampireHypno01, VampireHypno02, VampireHypno03, VampireHypno04, VampireHypno05, VampireHypno06, VampireHypno07, VampireHypno08, VampireHypno09, VampireHypno10,
    VampireHypno11, VampireHypno12, VampireHypno13, VampireHypno14, VampireHypno15, VampireHypno16, VampireHypno17, VampireHypno18, VampireHypno19, VampireHypno20,
    VampireHypno21, VampireHypno22, VampireHypno23, VampireHypno24, VampireHypno25, VampireHypno26, VampireHypno27, VampireHypno28, VampireHypno29, VampireHypno30,
    VampireHypno31, VampireHypno32, VampireHypno33, VampireHypno34, VampireHypno35, VampireHypno36, VampireHypno37, VampireHypno38, VampireHypno39, VampireHypno40,
    VampireHypno41, VampireHypno42, VampireHypno43, VampireHypno44, VampireHypno45, VampireHypno46, VampireHypno47, VampireHypno48, VampireHypno49, VampireHypno50,
    VampireHypno51, VampireHypno52, VampireHypno53, VampireHypno54, VampireHypno55, VampireHypno56, VampireHypno57, VampireHypno58, VampireHypno59, VampireHypno60,
    VampireHypno61, VampireHypno62, VampireHypno63, VampireHypno64, VampireHypno65, VampireHypno66, VampireHypno67, VampireHypno68, VampireHypno69, VampireHypno70,

    // 35 New Named Undead Bosses (Expanding Boss Roster to 40+ for Campaign & Stage 12-20 Vladrik Summon Pool):
    BossUndead01, BossUndead02, BossUndead03, BossUndead04, BossUndead05, BossUndead06, BossUndead07,
    BossUndead08, BossUndead09, BossUndead10, BossUndead11, BossUndead12, BossUndead13, BossUndead14,
    BossUndead15, BossUndead16, BossUndead17, BossUndead18, BossUndead19, BossUndead20, BossUndead21,
    BossUndead22, BossUndead23, BossUndead24, BossUndead25, BossUndead26, BossUndead27, BossUndead28,
    BossUndead29, BossUndead30, BossUndead31, BossUndead32, BossUndead33, BossUndead34, BossUndead35,
    HeroChronoTraveler, // Non-Story General (200M Coins Shop): Future Space-Time Archmage (assets/AvatarSample_E.vrm)
    VladNeneBoss,       // Boss Form II: Eclipse Succubus Nene (Vladrik Possessed Rabbit-Kin Vessel)

    // 6 Tactical Specialist Undead Variants (Healer, Power/Speed Buffer, Armor Bulwark, Evasion, DMG Resist, Self-Revive):
    UndeadHealer,
    UndeadWarBuff,
    UndeadArmorWard,
    UndeadPhantomEvade,
    UndeadDamageWard,
    UndeadRebornWight,

    // 6 Tactical Specialist Vampire Variants (Blood Healer, Frenzy Buffer, Blood Aegis, Mist Evasion, Abyss Resist, Blood Rebirth):
    VampireHealer,
    VampireFrenzyBuff,
    VampireBloodBulwark,
    VampireMistEvade,
    VampireAbyssResist,
    VampireRebornCount,
    HeroYume,            // Best Friend of Nene: Dedicated Support General (Tiny Direct DMG, Huge Team Heal & +ATK%)
    // 5 Female Off-Banner 5-Star Generals (includes 3 Petite Main DPS + 2 Distinct Taller Roles)
    HeroOffFem01,        // Kira Emberfang (136cm Petite Pyro Sword Main DPS)
    HeroOffFem02,        // Mina Frostneedle (142cm Petite Frost Bow Main DPS)
    HeroOffFem03,        // Lulu Thundermite (147cm Petite Wind Hammer Main DPS)
    HeroOffFem04,        // Seraphina Dawnblade (165cm Light Polearm Sub-DPS)
    HeroOffFem05,        // Valeria Tideweaver (176cm Hydro Staff Support)
    // 12 Male Off-Banner 5-Star Generals (Diverse Varied Heights 158cm..208cm)
    HeroOffMale01,       // Ren Swiftblade (158cm Wind Sword Main DPS)
    HeroOffMale02,       // Soren Mistbow (163cm Frost Bow Sub-DPS)
    HeroOffMale03,       // Taro Runefist (169cm Geo Hammer Main DPS)
    HeroOffMale04,       // Kaelen Starlance (173cm Chrono Polearm Main DPS)
    HeroOffMale05,       // Dorian Sunwarden (177cm Light Staff Support)
    HeroOffMale06,       // Lucian Ashbrand (180cm Pyro Sword Main DPS)
    HeroOffMale07,       // Bram Ironhide (185cm Geo Hammer Tank)
    HeroOffMale08,       // Alaric Stormcrow (190cm Wind Staff Control)
    HeroOffMale09,       // Cassian Dreadspear (193cm Hydro Polearm Sub-DPS)
    HeroOffMale10,       // Garrick Lionmane (197cm Light Sword Tank)
    HeroOffMale11,       // Valkor Frostgiant (202cm Frost Hammer Control)
    HeroOffMale12,       // Magnus Titanborn (208cm Pyro Polearm Main DPS)
    // 12 Distinct Multi-Headed (>2 Heads), 4-Armed Raid Bosses (Escalating Difficulty I..XII)
    RaidBoss01, RaidBoss02, RaidBoss03, RaidBoss04, RaidBoss05, RaidBoss06,
    RaidBoss07, RaidBoss08, RaidBoss09, RaidBoss10, RaidBoss11, RaidBoss12
};

inline bool IsOffBannerFemaleGeneral(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::HeroOffFem01) &&
           v <= static_cast<int>(UnitType::HeroOffFem05);
}

inline bool IsOffBannerMaleGeneral(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::HeroOffMale01) &&
           v <= static_cast<int>(UnitType::HeroOffMale12);
}

inline bool IsOffBannerGeneral(UnitType t) {
    return IsOffBannerFemaleGeneral(t) || IsOffBannerMaleGeneral(t);
}

inline bool IsSubMaidenUnit(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::SubMaiden01) &&
           v <= static_cast<int>(UnitType::SubMaiden20);
}

inline bool IsShopEcoUnit(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::ShopEco01) &&
           v <= static_cast<int>(UnitType::ShopEco21);
}

inline bool IsShopEcoHaulerUnit(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::ShopEco01) &&
           v <= static_cast<int>(UnitType::ShopEco12);
}

inline bool IsShopEcoStewardUnit(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::ShopEco13) &&
           v <= static_cast<int>(UnitType::ShopEco21);
}

inline int GetShopEcoGoldValue(UnitType t) {
    if (!IsShopEcoUnit(t)) return 0;
    int idx = static_cast<int>(t) - static_cast<int>(UnitType::ShopEco01); // 0..20
    if (idx <= 11) {
        // Haulers: 110G/trip up to 2,800G/trip
        static const int kHaul[12] = { 110, 145, 190, 250, 320, 410, 520, 680, 900, 1250, 1850, 2800 };
        return kHaul[idx];
    }
    // Mint Stewards (non-mining passive gold, heavily rebalanced to curb powercreep: +35G to +680G per long cycle):
    static const int kMint[9] = { 35, 55, 80, 115, 165, 240, 340, 480, 680 };
    return kMint[idx - 12];
}

inline bool IsHypnoUndeadType(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::UndeadHypno01) &&
           v <= static_cast<int>(UnitType::UndeadHypno55);
}

inline bool IsHypnoVampireType(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::VampireHypno01) &&
           v <= static_cast<int>(UnitType::VampireHypno70);
}

inline bool IsExtraBossType(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::BossUndead01) &&
           v <= static_cast<int>(UnitType::BossUndead35);
}

static constexpr int RAID_BOSS_COUNT = 12;

inline bool IsRaidBossType(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::RaidBoss01) &&
           v <= static_cast<int>(UnitType::RaidBoss12);
}

inline int GetRaidBossIndex(UnitType t) {
    if (!IsRaidBossType(t)) return -1;
    return static_cast<int>(t) - static_cast<int>(UnitType::RaidBoss01);
}

inline UnitType GetRaidBossUnitType(int idx) {
    return static_cast<UnitType>(static_cast<int>(UnitType::RaidBoss01) + std::clamp(idx, 0, RAID_BOSS_COUNT - 1));
}

struct RaidBossSpec {
    int index;
    const char* rankRoman;
    const char* diffLabel;
    const char* name;
    const char* shortName;
    const char* title;
    int headCount;      // Always > 2 (3..7 heads)
    int armCount;       // Always 4 arms
    float baseHp;
    float baseDmg;
    float baseArmor;
    float moveSpeed;
    float attackRange;
    float attackCooldown;
    float splashRadius;
    float lifestealRatio;
    float modelScale;
    bool isRanged;
    int weaponStyle;    // 0..11 distinct quad-weapon silhouettes
    int backStyle;      // 0..5 dorsal architecture
    double rewardMult;
    Color4 primaryCol;
    Color4 secondaryCol;
    Color4 accentCol;
    Color4 glowCol;
};

inline const std::array<RaidBossSpec, RAID_BOSS_COUNT>& GetRaidBossSpecs() {
    static const std::array<RaidBossSpec, RAID_BOSS_COUNT> kSpecs = {{
        { 0,  "I",    "NOVICE",     "Cerberon, Ash-Hound Warden",        "CERBERON",     "3-Headed 4-Arm Ash Ravager",
          3, 4,   38000.0f,  185.0f, 110.0f, 18.0f,  45.0f, 1.30f, 26.0f, 0.00f, 1.55f, false,  0, 0,  1.00,
          Color4(0.24f, 0.22f, 0.24f), Color4(0.14f, 0.12f, 0.14f), Color4(0.84f, 0.72f, 0.56f), Color4(1.00f, 0.48f, 0.18f) },
        { 1,  "II",   "ADEPT",      "Vexara, Plague-Hydra Matron",       "VEXARA",       "3-Headed 4-Arm Blight Caster",
          3, 4,   62000.0f,  235.0f, 135.0f, 16.5f, 175.0f, 1.38f, 22.0f, 0.00f, 1.58f, true,   1, 1,  1.35,
          Color4(0.22f, 0.34f, 0.18f), Color4(0.14f, 0.20f, 0.12f), Color4(0.42f, 0.62f, 0.26f), Color4(0.45f, 1.00f, 0.25f) },
        { 2,  "III",  "VETERAN",    "Kragmor, Quad-Hammer Titan",        "KRAGMOR",      "3-Headed 4-Arm Siege Breaker",
          3, 4,   98000.0f,  295.0f, 180.0f, 15.0f,  52.0f, 1.48f, 34.0f, 0.00f, 1.64f, false,  2, 1,  1.75,
          Color4(0.32f, 0.30f, 0.28f), Color4(0.20f, 0.20f, 0.22f), Color4(0.76f, 0.54f, 0.24f), Color4(1.00f, 0.72f, 0.20f) },
        { 3,  "IV",   "ELITE",      "Glacior, Frost-Crown Shogun",       "GLACIOR",      "4-Headed 4-Arm Cryo Blademaster",
          4, 4,  150000.0f,  360.0f, 205.0f, 19.5f,  56.0f, 1.20f, 28.0f, 0.00f, 1.66f, false,  3, 2,  2.25,
          Color4(0.22f, 0.42f, 0.62f), Color4(0.14f, 0.22f, 0.34f), Color4(0.78f, 0.88f, 0.96f), Color4(0.32f, 0.92f, 1.00f) },
        { 4,  "V",    "MASTER",     "Pyroclast, Cinder-Forge Lord",      "PYROCLAST",    "4-Headed 4-Arm Magma Reaver",
          4, 4,  235000.0f,  440.0f, 230.0f, 17.5f,  62.0f, 1.28f, 36.0f, 0.00f, 1.70f, false,  4, 1,  2.90,
          Color4(0.16f, 0.12f, 0.14f), Color4(0.26f, 0.16f, 0.14f), Color4(0.88f, 0.28f, 0.14f), Color4(1.00f, 0.26f, 0.10f) },
        { 5,  "VI",   "WARLORD",    "Tempestus, Storm-Choir Archon",     "TEMPESTUS",    "4-Headed 4-Arm Volt Sovereign",
          4, 4,  360000.0f,  530.0f, 255.0f, 18.0f, 205.0f, 1.24f, 26.0f, 0.00f, 1.72f, true,   5, 2,  3.75,
          Color4(0.18f, 0.20f, 0.42f), Color4(0.12f, 0.14f, 0.26f), Color4(0.82f, 0.68f, 0.28f), Color4(0.28f, 0.96f, 1.00f) },
        { 6,  "VII",  "DREADLORD",  "Sanguinis, Crimson Seraph-Fiend",   "SANGUINIS",    "5-Headed 4-Arm Blood Reaper",
          5, 4,  560000.0f,  640.0f, 285.0f, 20.5f,  64.0f, 1.15f, 34.0f, 0.12f, 1.76f, false,  6, 4,  4.80,
          Color4(0.36f, 0.08f, 0.14f), Color4(0.18f, 0.06f, 0.10f), Color4(0.92f, 0.74f, 0.28f), Color4(1.00f, 0.16f, 0.34f) },
        { 7,  "VIII", "OVERLORD",   "Netherox, Abyssal Singularity",     "NETHEROX",     "5-Headed 4-Arm Void Archmage",
          5, 4,  860000.0f,  770.0f, 315.0f, 17.0f, 220.0f, 1.22f, 32.0f, 0.00f, 1.80f, true,   7, 3,  6.20,
          Color4(0.12f, 0.08f, 0.20f), Color4(0.22f, 0.12f, 0.34f), Color4(0.68f, 0.28f, 0.92f), Color4(0.94f, 0.24f, 1.00f) },
        { 8,  "IX",   "SOVEREIGN",  "Aurelion, Fallen Solar Chimera",    "AURELION",     "5-Headed 4-Arm Solar Sentinel",
          5, 4, 1350000.0f,  920.0f, 350.0f, 19.0f,  70.0f, 1.16f, 40.0f, 0.00f, 1.84f, false,  8, 4,  8.00,
          Color4(0.46f, 0.32f, 0.14f), Color4(0.82f, 0.76f, 0.64f), Color4(1.00f, 0.80f, 0.22f), Color4(1.00f, 0.88f, 0.28f) },
        { 9,  "X",    "CALAMITY",   "Chronovex, Six-Faced Paradox",      "CHRONOVEX",    "6-Headed 4-Arm Time Arbiter",
          6, 4, 2150000.0f, 1120.0f, 390.0f, 18.5f, 230.0f, 1.12f, 36.0f, 0.00f, 1.88f, true,   9, 5, 10.50,
          Color4(0.44f, 0.38f, 0.24f), Color4(0.16f, 0.24f, 0.42f), Color4(0.76f, 0.82f, 0.90f), Color4(0.24f, 0.98f, 0.86f) },
        { 10, "XI",   "APOCALYPSE", "Malakor-Apex, Eclipse Hydra-King",  "MALAKOR-APEX", "6-Headed 4-Arm Eclipse Destroyer",
          6, 4, 3500000.0f, 1380.0f, 440.0f, 21.0f,  76.0f, 1.08f, 44.0f, 0.15f, 1.94f, false, 10, 3, 13.80,
          Color4(0.10f, 0.10f, 0.14f), Color4(0.76f, 0.78f, 0.84f), Color4(0.84f, 0.20f, 0.56f), Color4(1.00f, 0.32f, 0.72f) },
        { 11, "XII",  "MYTHIC",     "Omnivorus, Primordial Seven-Crown", "OMNIVORUS",    "7-Headed 4-Arm Cosmic Sovereign",
          7, 4, 6000000.0f, 1720.0f, 500.0f, 20.0f, 240.0f, 1.02f, 48.0f, 0.18f, 2.02f, true,  11, 5, 18.00,
          Color4(0.18f, 0.14f, 0.26f), Color4(0.92f, 0.78f, 0.32f), Color4(0.94f, 0.96f, 1.00f), Color4(1.00f, 0.95f, 0.70f) }
    }};
    return kSpecs;
}

inline const RaidBossSpec& GetRaidBossSpec(int idx) {
    return GetRaidBossSpecs()[std::clamp(idx, 0, RAID_BOSS_COUNT - 1)];
}

inline bool IsVampireVariantType(UnitType t) {
    int v = static_cast<int>(t);
    return (v >= static_cast<int>(UnitType::VampireExt01) && v <= static_cast<int>(UnitType::VampireExt80)) ||
           (v >= static_cast<int>(UnitType::VampireHealer) && v <= static_cast<int>(UnitType::VampireRebornCount)) ||
           IsHypnoVampireType(t);
}

inline bool IsTacticalUndeadVariantType(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::UndeadHealer) && v <= static_cast<int>(UnitType::UndeadRebornWight);
}

inline bool IsTacticalVampireVariantType(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::VampireHealer) && v <= static_cast<int>(UnitType::VampireRebornCount);
}

inline bool IsAct6PlusUndeadType(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::UndeadAct6_01) &&
           v <= static_cast<int>(UnitType::UndeadAct6_45);
}

inline bool IsWuVillageUnit(UnitType t) {
    int v = static_cast<int>(t);
    return v >= static_cast<int>(UnitType::StageTroop017) &&
           v <= static_cast<int>(UnitType::StageTroop048); // Full Act 6 (6-1..6-19) & Act 7 (7-1..7-19) = 32 Residents
}

inline bool IsOreHaulerType(UnitType t) {
    return t == UnitType::Miner || t == UnitType::GoldCaravan || t == UnitType::ArcaneAirship || IsShopEcoHaulerUnit(t);
}

inline bool IsSacrificeEliteType(UnitType t) {
    return t == UnitType::AscendedKnight ||
           t == UnitType::UltimateHeavyBulwark ||
           t == UnitType::UltimateFrostArchon ||
           t == UnitType::UltimateCavalryMarshal ||
           t == UnitType::UltimatePaladinExarch ||
           t == UnitType::UltimateTempestSovereign ||
           t == UnitType::UltimateValkyrieSeraph ||
           t == UnitType::UltimateRunicColossus ||
           t == UnitType::UltimateDragonEmperor ||
           t == UnitType::UltimateSeraphArchangel;
}

constexpr int ASCENDED_KNIGHT_GOLD_COST = 4000;
constexpr int ASCENDED_KNIGHT_SACRIFICE_REQ = 100;

enum class CardCategory {
    All,
    Melee,
    Ranged,
    Support,
    Siege,
    Hero,
    Ultimate,
    Shop
};

struct UltimateTroopSpec {
    int unlockStage;        // 1-based milestone clear stage: 10, 20, 30, ..., 100
    UnitType type;
    UnitType sacrificeBaseType;
    const char* sacBaseName;
    int sacrificeCount;
    int goldCost;
    int coinUnlockCost;     // Required Silver Coins to purchase in Ultimate Vault after clearing unlockStage!
    float maxHp;
    float armor;            // >= 450 (45%+) mitigation
    float damage;
    float attackSpeed;
    float vision;
    float range;
    float moveSpeed;
    bool isFlying;
    bool isRanged;
    float skill1EnemyDmg;
    float skill1AllyHeal;
    float skill1AllyDmg;    // Friendly shockwave damage before net healing benefit
    float skill2EnemyDmg;
    float skill2AllyHeal;
    float skill2AllyDmg;
    CardCategory category;
    const char* cardName;
    const char* shortName;
    const char* iconTag;
    const char* fullTitle;
    const char* roleSubtitle;
    const char* quote;
    const char* statScaleNote;
    const char* lore;
    Color4 auraCol;
};

inline const std::vector<UltimateTroopSpec>& GetUltimateTroopSpecs() {
    static const std::vector<UltimateTroopSpec> kUltimates = {
        { 10, UnitType::AscendedKnight, UnitType::Knight, "KNIGHT", 100, 4000, 15000,
          2000.0f, 450.0f, 225.0f, 1.35f, 155.0f, 30.0f, 34.0f, false, false,
          450.0f, 380.0f, 85.0f, 260.0f, 480.0f, 75.0f,
          CardCategory::Ultimate, "ASCENDED KNIGHT", "ASCENDED", "[ASC]",
          "ASCENDED SOVEREIGN KNIGHT", "STAGE 1-10 APEX KNIGHT (100x KNIGHT)",
          "\"ONE HUNDRED SWORDS FORGED INTO ONE UNBREAKABLE CROWN!\"",
          "5x ATK (225 vs 45) | 4x HP (2,000 vs 500) | 45% Armor Mit. (450)",
          "Clear Stage 1-10 + Purchase Contract (15,000 COINS). Sacrifices 100 Standard Knights and 4,000G per unit.",
          Color4(1.0f, 0.88f, 0.28f) },

        { 20, UnitType::UltimateHeavyBulwark, UnitType::HeavyKnight, "HEAVY KNIGHT", 40, 5500, 22000,
          40000.0f, 750.0f, 450.0f, 1.75f, 150.0f, 32.0f, 20.0f, false, false,
          720.0f, 650.0f, 110.0f, 440.0f, 820.0f, 95.0f,
          CardCategory::Ultimate, "TITAN IMPERATOR", "IMPERATOR", "[IMP]",
          "TITAN IMPERATOR BULWARK", "STAGE 1-20 ULTIMATE TANK (40x HEAVY KNIGHT)",
          "\"FORTY STEEL BASTIONS FUSED INTO AN ETERNAL CITADEL WALL!\"",
          "5x ATK (450 vs 90) | 4x HP (40,000 vs 10,000) | 75% Armor Mit. (750)",
          "Clear Stage 1-20 + Purchase Contract (22,000 COINS). Requires 40 Heavy Knights + 5,500G per unit.",
          Color4(0.92f, 0.86f, 0.55f) },

        { 30, UnitType::UltimateFrostArchon, UnitType::IceMage, "FROST MAGE", 32, 5000, 32000,
          1600.0f, 450.0f, 200.0f, 1.45f, 240.0f, 215.0f, 24.0f, false, true,
          520.0f, 440.0f, 80.0f, 340.0f, 560.0f, 70.0f,
          CardCategory::Ultimate, "FROST ARCHON", "ARCHON", "[FRZ]",
          "GLACIAL ETERNITY ARCHON", "STAGE 2-10 ULTIMATE MAGE (32x FROST MAGE)",
          "\"WINTER'S HEART SHATTERS BONES YET PRESERVES THE FAITHFUL!\"",
          "5x ATK (200 vs 40) | 5x HP (1,600 vs 320) | 45% Armor Mit. (450)",
          "Clear Stage 2-10 + Purchase Contract (32,000 COINS). Sacrifices 32 Frost Mages to unleash freezing AoE novas.",
          Color4(0.42f, 0.90f, 1.00f) },

        { 40, UnitType::UltimateCavalryMarshal, UnitType::MountedKnight, "CAVALRY", 26, 5800, 45000,
          3400.0f, 550.0f, 275.0f, 1.30f, 175.0f, 34.0f, 50.0f, false, false,
          650.0f, 520.0f, 95.0f, 400.0f, 680.0f, 85.0f,
          CardCategory::Ultimate, "SUN MARSHAL", "MARSHAL", "[MRS]",
          "APEX SUN-LANCE MARSHAL", "STAGE 2-20 ULTIMATE CAVALRY (26x CAVALRY)",
          "\"THUNDER OF TWENTY-SIX CHARGERS IN ONE GOLDEN LANCE!\"",
          "5x ATK (275 vs 55) | 4x HP (3,400 vs 850) | 55% Armor Mit. (550)",
          "Clear Stage 2-20 + Purchase Contract (45,000 COINS). Sacrifices 26 Mounted Cavalry per unit.",
          Color4(1.00f, 0.78f, 0.25f) },

        { 50, UnitType::UltimatePaladinExarch, UnitType::Paladin, "PALADIN", 24, 6000, 62000,
          3200.0f, 600.0f, 275.0f, 1.35f, 160.0f, 32.0f, 28.0f, false, false,
          680.0f, 700.0f, 100.0f, 450.0f, 920.0f, 90.0f,
          CardCategory::Ultimate, "PALADIN EXARCH", "EXARCH", "[EXR]",
          "DIVINE RADIANCE EXARCH", "STAGE 3-10 ULTIMATE PALADIN (24x PALADIN)",
          "\"HOLY JUDGMENT BURNS FLESH AND CROWN ALIKE - YET HEALS ALL SOULS!\"",
          "5x ATK (275 vs 55) | ~5x HP (3,200 vs 650) | 60% Armor Mit. (600)",
          "Clear Stage 3-10 + Purchase Contract (62,000 COINS). Sacrifices 24 Paladins to manifest the Radiant War-Healer.",
          Color4(1.00f, 0.94f, 0.45f) },

        { 60, UnitType::UltimateTempestSovereign, UnitType::TempestMage, "TEMPEST MAGE", 20, 6200, 85000,
          2200.0f, 450.0f, 350.0f, 1.30f, 250.0f, 225.0f, 24.0f, false, true,
          780.0f, 540.0f, 105.0f, 480.0f, 720.0f, 90.0f,
          CardCategory::Ultimate, "STORMLORD", "STORMLRD", "[STM]",
          "STORMLORD SOVEREIGN", "STAGE 3-20 ULTIMATE MAGE (20x TEMPEST)",
          "\"LIGHTNING OVERLOADS FRIENDLY SHIELDS WHILE TURNING UNDEAD TO ASH!\"",
          "5x Storm DPS (350) | 4x+ HP (2,200) | 45% Armor Mit. (450)",
          "Clear Stage 3-20 + Purchase Contract (85,000 COINS). Sacrifices 20 Tempest Mages per unit.",
          Color4(0.50f, 0.85f, 1.00f) },

        { 70, UnitType::UltimateValkyrieSeraph, UnitType::Valkyrie, "VALKYRIE", 16, 6800, 115000,
          5200.0f, 500.0f, 550.0f, 1.15f, 260.0f, 155.0f, 44.0f, true, false,
          920.0f, 720.0f, 120.0f, 580.0f, 950.0f, 100.0f,
          CardCategory::Ultimate, "DAWN VALKYRIE", "VALK+", "[VLX]",
          "CELESTIAL DAWN VALKYRIE", "STAGE 4-10 ULTIMATE FLYER (16x VALKYRIE)",
          "\"SIXTEEN WINGED OATHS DESCEND AS DIVINE JUDGMENT FROM ABOVE!\"",
          "Aerial Champion | 5,200 HP | 50% Armor Mit. (500) | 550 DMG",
          "Clear Stage 4-10 + Purchase Contract (115,000 COINS). Sixteen Sky Valkyries fuse into an aerial sovereign.",
          Color4(0.98f, 0.88f, 0.45f) },

        { 80, UnitType::UltimateRunicColossus, UnitType::RunicGolem, "RUNIC GOLEM", 12, 7500, 155000,
          10500.0f, 680.0f, 460.0f, 1.45f, 165.0f, 34.0f, 18.0f, false, false,
          920.0f, 700.0f, 120.0f, 600.0f, 920.0f, 110.0f,
          CardCategory::Ultimate, "RUNIC COLOSSUS", "COLOSSUS", "[CLS]",
          "PRIMORDIAL MONOLITH COLOSSUS", "STAGE 4-20 ULTIMATE GOLEM (12x GOLEM)",
          "\"TWELVE RUNE MONOLITHS BECOME ONE TREMBLING CITADEL TITAN!\"",
          "4x ATK (460) | ~3.6x HP (10,500) | 68% Armor Mit. (680) [Rank S+]",
          "Clear Stage 4-20 + Purchase Contract (155,000 COINS). Sacrifices 12 Runic Golems per unit.",
          Color4(0.35f, 0.92f, 1.00f) },

        { 90, UnitType::UltimateDragonEmperor, UnitType::DragonHalberdier, "DRAGON GUARD", 10, 8500, 210000,
          8200.0f, 620.0f, 680.0f, 1.10f, 185.0f, 52.0f, 28.0f, false, false,
          1200.0f, 760.0f, 130.0f, 780.0f, 1000.0f, 115.0f,
          CardCategory::Ultimate, "DRAGON EMPEROR", "DRG EMP", "[DRE]",
          "DRAGONSPINE HIGH SOVEREIGN", "STAGE 5-10 ULTIMATE GUARD (10x DRAGON GRD)",
          "\"TEN IMPERIAL HALBERDS IGNITE ONE DRAGON-SLAYING NOVA!\"",
          "3.6x ATK (680) | ~3.9x HP (8,200) | 62% Armor Mit. (620) [Rank S+]",
          "Clear Stage 5-10 + Purchase Contract (210,000 COINS). Sacrifices 10 Dragon Guards per unit.",
          Color4(1.00f, 0.36f, 0.24f) },

        { 100, UnitType::UltimateSeraphArchangel, UnitType::SeraphVanguard, "SERAPH AVENGER", 8, 10000, 280000,
          9600.0f, 660.0f, 860.0f, 1.00f, 280.0f, 195.0f, 44.0f, true, false,
          1550.0f, 980.0f, 150.0f, 1050.0f, 1350.0f, 125.0f,
          CardCategory::Ultimate, "GENESIS SERAPH", "SERAPH+", "[SRA]",
          "ETERNAL GENESIS ARCHANGEL", "STAGE 5-20 FINAL ULTIMATE (8x SERAPH)",
          "\"EIGHT SERAPHIM BECOME THE DAWN THAT ENDLESS NIGHT CANNOT QUENCH!\"",
          "3.2x ATK (860) | 3.7x HP (9,600) | 66% Armor Mit. (660) [Rank S+]",
          "Clear Stage 5-20 + Purchase Contract (280,000 COINS). Sacrifices 8 Seraph Avengers per unit.",
          Color4(0.98f, 0.96f, 1.00f) }
    };
    return kUltimates;
}

inline const UltimateTroopSpec* GetUltimateTroopSpec(UnitType t) {
    static const std::array<const UltimateTroopSpec*, 768> kLut = []() {
        std::array<const UltimateTroopSpec*, 768> tbl{};
        for (const auto& u : GetUltimateTroopSpecs()) {
            int idx = static_cast<int>(u.type);
            if (idx >= 0 && idx < 768) tbl[idx] = &u;
        }
        return tbl;
    }();
    int idx = static_cast<int>(t);
    if (idx >= 0 && idx < 768) return kLut[idx];
    for (const auto& u : GetUltimateTroopSpecs()) {
        if (u.type == t) return &u;
    }
    return nullptr;
}

struct ExtraTroopSpec {
    int unlockStage; // Stage whose clear unlocks this unit (use in GetStageRewardInfo)
    UnitType type;
    const char* unitName;
    const char* cardName;
    const char* shortName;
    CardCategory category;
    const char* iconTag;
    const char* roleDesc;
    int cost;
    float cooldown;
    float maxHp;
    float armor;
    float damage;
    float attackSpeed;
    float vision;
    float range;
    float moveSpeed;
    float armorPierce;
    float splashRadius;
    float slowRatio;
    bool isFlying;
    bool healsAllies;
    int weaponStyle; // 0=Sword/Mace, 1=Halberd/Spear, 2=Bow/Xbow, 3=MageStaff, 4=Hammer/Axe, 5=ShieldTank, 6=Siege/Ballista
    Color4 armorCol;
    Color4 trimCol;
    Color4 cloakCol;
    int shopCoinPrice = 0; // >0 for Shop-Exclusive Elite Units (purchased with Silver Coins > 10,000)
    bool isFemale = false; // Renders female warrior/mage silhouette & hairstyle in 3D
    bool isWuVillage = false; // Wu Village Legend (Acts VI-VII): Max 1 summoned, >= 20,000G deploy cost
};

inline const std::vector<ExtraTroopSpec>& GetExtraTroopSpecs() {
    static const std::vector<ExtraTroopSpec> kSpecs = []() {
        static const ExtraTroopSpec kBaseSpecs[] = {
        { 37, UnitType::SpearPhalanx,     "Citadel Spear Phalanx",   "SPEAR PHALANX",   "PHALANX",  CardCategory::Melee,   "[PHL]", "Armored pike line dealing bonus damage vs Cavalry.",            210, 13.5f, 1050.0f, 145.0f,  86.0f, 1.15f, 140.0f,  44.0f, 22.0f, 0.25f,  0.0f, 0.0f, false, false, 1, Color4(0.55f,0.58f,0.65f), Color4(0.90f,0.72f,0.22f), Color4(0.18f,0.34f,0.62f) },
        { 38, UnitType::LongbowSniper,    "Royal Longbow Marksman",  "LONGBOW SNIPER",  "LONGBOW",  CardCategory::Ranged,  "[LBW]", "Extreme-range archer picking off Lich & Sniper undead.",        225, 14.0f,  360.0f,  30.0f, 138.0f, 2.00f, 380.0f, 360.0f, 20.0f, 0.65f,  0.0f, 0.0f, false, false, 2, Color4(0.20f,0.42f,0.24f), Color4(0.85f,0.75f,0.32f), Color4(0.14f,0.28f,0.16f) },
        { 39, UnitType::PlagueChemist,    "Royal Plague Apothecary", "APOTHECARY",      "APOTH",    CardCategory::Support, "[APT]", "Tosses toxic vials splashing armor shred & blight.",            220, 15.0f,  480.0f,  45.0f,  78.0f, 1.95f, 250.0f, 225.0f, 21.0f, 0.35f, 36.0f, 0.25f, false, true, 3, Color4(0.22f,0.45f,0.32f), Color4(0.42f,0.96f,0.45f), Color4(0.14f,0.28f,0.22f) },
        { 41, UnitType::FlameTemplar,     "Emberheart Maiden",       "EMBER MAIDEN",    "EMBER MD", CardCategory::Melee,   "[EMB]", "Act 3 Dual-Maiden: Searing greataxe ignites clustered undead.", 270, 16.5f, 1350.0f, 165.0f, 128.0f, 1.30f, 150.0f,  32.0f, 24.0f, 0.20f, 34.0f, 0.0f, false, false, 4, Color4(0.76f,0.24f,0.22f), Color4(1.00f,0.62f,0.18f), Color4(0.55f,0.14f,0.10f), 0, true, false },
        { 42, UnitType::RunicGolem,       "Citadel Runic Golem",     "RUNIC GOLEM",     "GOLEM",    CardCategory::Melee,   "[GLM]", "Animated fortress monolith absorbing massive punishment.",       380, 24.0f, 2900.0f, 310.0f, 115.0f, 1.75f, 120.0f,  28.0f, 14.0f, 0.00f, 28.0f, 0.0f, false, false, 5, Color4(0.42f,0.46f,0.52f), Color4(0.35f,0.88f,1.00f), Color4(0.25f,0.30f,0.38f) },
        { 43, UnitType::StormArcher,      "Stormbow Huntress",       "STORMBOW LDY",    "STMBOW+",  CardCategory::Ranged,  "[STB]", "Act 3 Dual-Maiden: Electrified arrows splash-jolt packs.",      245, 15.0f,  420.0f,  40.0f, 105.0f, 1.35f, 300.0f, 280.0f, 22.0f, 0.30f, 26.0f, 0.15f, false, false, 2, Color4(0.28f,0.40f,0.72f), Color4(0.45f,0.92f,1.00f), Color4(0.18f,0.28f,0.55f), 0, true, false },
        { 44, UnitType::IronLancer,       "Ironclad Shock Lancer",   "IRON LANCER",     "LANCER",   CardCategory::Melee,   "[LNC]", "High-speed armored vanguard breaking undead frontlines.",       280, 16.5f, 1280.0f, 175.0f, 134.0f, 1.25f, 170.0f,  36.0f, 34.0f, 0.40f,  0.0f, 0.0f, false, false, 1, Color4(0.52f,0.56f,0.62f), Color4(0.95f,0.82f,0.30f), Color4(0.28f,0.28f,0.36f) },
        { 46, UnitType::FrostSentinel,    "Glacial Shield Warden",   "FROST WARDEN",    "FRST WRD", CardCategory::Melee,   "[FRW]", "Chilled shield strikes slow advancing undead horrors.",          320, 19.0f, 1950.0f, 230.0f,  98.0f, 1.35f, 135.0f,  28.0f, 18.0f, 0.00f, 30.0f, 0.45f, false, false, 5, Color4(0.32f,0.64f,0.88f), Color4(0.75f,0.96f,1.00f), Color4(0.18f,0.42f,0.68f) },
        { 47, UnitType::WarMonk,          "Saffron Shrine Maiden",   "SHRINE MAIDEN",   "SHRINE",   CardCategory::Melee,   "[MNK]", "Act 3 Dual-Maiden: Rapid martial strikes + chi vitality heal.", 250, 14.0f, 1180.0f, 120.0f, 112.0f, 0.78f, 150.0f,  26.0f, 30.0f, 0.25f,  0.0f, 0.0f, false, true,  0, Color4(0.84f,0.52f,0.22f), Color4(0.98f,0.85f,0.32f), Color4(0.68f,0.28f,0.16f), 0, true, false },
        { 48, UnitType::SiegeMortar,      "Dwarven Siege Mortar",    "SIEGE MORTAR",    "MORTAR",   CardCategory::Siege,   "[MRT]", "Artillery crew shelling huge 58px explosive craters.",          390, 25.0f, 1150.0f, 140.0f, 380.0f, 2.70f, 430.0f, 410.0f, 10.0f, 0.65f, 58.0f, 0.0f, false, false, 6, Color4(0.45f,0.38f,0.28f), Color4(1.00f,0.58f,0.15f), Color4(0.32f,0.22f,0.15f) },
        { 49, UnitType::ChronoMage,       "Astral Chronomancer",     "CHRONOMANCER",    "CHRONO",   CardCategory::Ranged,  "[CHR]", "Time-warping orbs severely slow fast undead & sprinters.",      310, 18.0f,  460.0f,  45.0f, 125.0f, 1.65f, 300.0f, 275.0f, 20.0f, 0.50f, 32.0f, 0.55f, false, false, 3, Color4(0.42f,0.28f,0.68f), Color4(0.65f,0.85f,1.00f), Color4(0.26f,0.16f,0.52f) },
        { 51, UnitType::ShadowBlade,      "Nightstalker Duelist",    "SHADOW BLADE",    "SHADBLD",  CardCategory::Melee,   "[SHB]", "Lethal high-crit duelist slicing high-HP undead fast.",         310, 17.5f,  920.0f, 105.0f, 168.0f, 0.72f, 180.0f,  26.0f, 36.0f, 0.60f,  0.0f, 0.0f, false, false, 0, Color4(0.18f,0.18f,0.26f), Color4(0.75f,0.42f,0.98f), Color4(0.12f,0.10f,0.20f) },
        { 52, UnitType::GryphonBomber,    "Skyfire Gryphon Lady",    "GRYPHON LADY",    "GRYPHN+",  CardCategory::Siege,   "[GRP]", "Act 3 Dual-Maiden: Aerial bombardier immune to ground melee.",  380, 22.0f, 1150.0f,  95.0f, 165.0f, 1.85f, 270.0f, 210.0f, 36.0f, 0.35f, 40.0f, 0.0f, true,  false, 6, Color4(0.72f,0.48f,0.34f), Color4(1.00f,0.65f,0.20f), Color4(0.78f,0.24f,0.24f), 0, true, false },
        { 53, UnitType::TowerShielder,    "Imperial Tower Bastion",  "TOWER BASTION",   "BASTION",  CardCategory::Melee,   "[BST]", "Colossal fortress-shield wall built to stall Mini-Bosses.",     360, 22.0f, 2750.0f, 330.0f,  84.0f, 1.60f, 120.0f,  26.0f, 15.0f, 0.00f,  0.0f, 0.0f, false, false, 5, Color4(0.65f,0.68f,0.74f), Color4(0.96f,0.78f,0.25f), Color4(0.16f,0.26f,0.52f) },
        { 54, UnitType::SolarKnight,      "Dawnblade Sun Knight",    "SOLAR KNIGHT",    "SOLAR",    CardCategory::Melee,   "[SLR]", "Radiant sunsteel blade cleaving through Undead & Vampires.",    320, 17.5f, 1550.0f, 195.0f, 155.0f, 1.15f, 165.0f,  32.0f, 25.0f, 0.45f, 30.0f, 0.0f, false, false, 0, Color4(0.92f,0.82f,0.52f), Color4(1.00f,0.92f,0.35f), Color4(0.85f,0.52f,0.14f) },
        { 56, UnitType::ArcaneMusketeer,  "Royal Arcane Fusilier",   "ARCANE FUSILIER", "FUSILIR",  CardCategory::Ranged,  "[FSL]", "Runic rifleman punching straight through heavy enemy armor.",   290, 16.5f,  480.0f,  55.0f, 175.0f, 1.85f, 330.0f, 305.0f, 21.0f, 0.85f,  0.0f, 0.0f, false, false, 2, Color4(0.28f,0.32f,0.48f), Color4(0.45f,0.92f,1.00f), Color4(0.18f,0.22f,0.38f) },
        { 57, UnitType::ThunderCavalry,   "Stormhoof Royal Lancers", "THUNDER CAVALRY", "THND CAV", CardCategory::Melee,   "[THC]", "Lightning cavalry charging fast with shock impact cleave.",     350, 19.5f, 1650.0f, 185.0f, 162.0f, 1.10f, 210.0f,  34.0f, 40.0f, 0.30f, 32.0f, 0.25f, false, false, 1, Color4(0.32f,0.48f,0.78f), Color4(0.55f,0.95f,1.00f), Color4(0.20f,0.35f,0.65f) },
        { 58, UnitType::BloodhoundRanger, "Crimson Witch-Hunter",    "WITCH HUNTER",    "HUNTER",   CardCategory::Ranged,  "[HNT]", "Silver-bolt tracker devastating Necromancers & Vampires.",      300, 16.5f,  540.0f,  60.0f, 165.0f, 1.25f, 330.0f, 300.0f, 25.0f, 0.65f,  0.0f, 0.0f, false, false, 2, Color4(0.28f,0.16f,0.20f), Color4(0.95f,0.35f,0.38f), Color4(0.42f,0.12f,0.14f) },
        { 59, UnitType::BastionEngineer,  "Citadel Master Sappers",  "SAPPER ENGINEER", "ENGINEER", CardCategory::Support, "[ENG]", "Reinforces nearby allies & launches shrapnel charges.",         275, 16.0f,  780.0f, 110.0f, 115.0f, 1.55f, 240.0f, 215.0f, 20.0f, 0.30f, 38.0f, 0.0f, false, true,  6, Color4(0.54f,0.44f,0.28f), Color4(0.96f,0.78f,0.25f), Color4(0.35f,0.28f,0.18f) },
        { 61, UnitType::JadeMonk,         "Jade Sanctum Disciple",   "JADE DISCIPLE",   "JADE MNK", CardCategory::Melee,   "[JDM]", "Counters Empress Xuan Yu disciples with rapid jade strikes.",    340, 18.0f, 1520.0f, 165.0f, 175.0f, 0.80f, 170.0f,  32.0f, 28.0f, 0.35f,  0.0f, 0.0f, false, true,  1, Color4(0.18f,0.62f,0.52f), Color4(0.45f,0.98f,0.82f), Color4(0.12f,0.45f,0.38f) },
        { 62, UnitType::CelestialArcher,  "Astral Starbow Maiden",   "STARBOW MAIDEN",  "STARBOW",  CardCategory::Ranged,  "[STR]", "Act 4 Dual-Maiden: Celestial golden arrows pierce formations.", 330, 17.5f,  520.0f,  55.0f, 185.0f, 1.25f, 360.0f, 340.0f, 23.0f, 0.65f, 24.0f, 0.0f, false, false, 2, Color4(0.90f,0.86f,0.98f), Color4(0.45f,0.90f,1.00f), Color4(0.32f,0.46f,0.90f), 0, true, false },
        { 63, UnitType::DragonHalberdier, "Dragonspine Royal Guard", "DRAGON GUARD",    "DRG GRD",  CardCategory::Melee,   "[DRG]", "Elite imperial polearm slaying towering Bosses & Tanks.",       365, 19.5f, 2100.0f, 245.0f, 190.0f, 1.20f, 160.0f,  46.0f, 24.0f, 0.50f,  0.0f, 0.0f, false, false, 1, Color4(0.68f,0.18f,0.18f), Color4(0.98f,0.82f,0.28f), Color4(0.48f,0.12f,0.12f) },
        { 64, UnitType::StarfireWizard,   "Empyrean Starfire Mage",  "STARFIRE MAGE",   "STARFIRE", CardCategory::Ranged,  "[SFM]", "Calls blazing starfire meteors crashing down with splash AoE.", 360, 19.5f,  560.0f,  55.0f, 205.0f, 1.75f, 325.0f, 300.0f, 20.0f, 0.45f, 44.0f, 0.0f, false, false, 3, Color4(0.28f,0.22f,0.58f), Color4(1.00f,0.72f,0.25f), Color4(0.45f,0.18f,0.68f) },
        { 66, UnitType::PhoenixPaladin,   "Immortal Phoenix Knight", "PHOENIX KNIGHT",  "PHOENIX",  CardCategory::Melee,   "[PHX]", "Flame-wreathed paladin healing allies & burning undead.",       390, 20.5f, 2250.0f, 250.0f, 178.0f, 1.15f, 175.0f,  34.0f, 25.0f, 0.35f, 36.0f, 0.0f, false, true,  0, Color4(0.88f,0.34f,0.16f), Color4(1.00f,0.88f,0.30f), Color4(0.75f,0.18f,0.14f) },
        { 67, UnitType::AegisPegasus,     "Winged Aegis Lady",       "AEGIS LADY",      "AEGIS LD", CardCategory::Melee,   "[PGS]", "Act 4 Dual-Maiden: Aerial winged lanceress above melee hordes.",395, 21.0f, 1480.0f, 140.0f, 185.0f, 1.10f, 260.0f, 165.0f, 40.0f, 0.35f, 28.0f, 0.0f, true,  false, 1, Color4(0.94f,0.92f,0.98f), Color4(0.45f,0.92f,1.00f), Color4(0.34f,0.60f,0.95f), 0, true, false },
        { 68, UnitType::HeavyCatapult,    "Sunfire Heavy Trebuchet", "HEAVY CATAPULT",  "CATAPULT", CardCategory::Siege,   "[CTP]", "Long-range siege engine shattering huge Boss clusters.",        440, 28.0f, 1600.0f, 180.0f, 275.0f, 2.95f, 440.0f, 415.0f,  9.0f, 0.55f, 56.0f, 0.0f, false, false, 6, Color4(0.48f,0.32f,0.16f), Color4(0.98f,0.65f,0.20f), Color4(0.32f,0.20f,0.10f) },
        { 69, UnitType::OracleHealer,     "High Temple Arch-Oracle", "HIGH ORACLE",     "ORACLE",   CardCategory::Support, "[ORC]", "Blessed sanctuary bolts mend wounded frontline troops.",        315, 17.5f,  680.0f,  75.0f, 135.0f, 1.35f, 290.0f, 255.0f, 21.0f, 0.30f, 28.0f, 0.0f, false, true,  3, Color4(0.94f,0.90f,0.82f), Color4(0.35f,0.98f,0.68f), Color4(0.22f,0.72f,0.52f) },
        { 71, UnitType::VanguardBerserker,"Lionheart War Berserker",  "BERSERKER",       "BERSERK",  CardCategory::Melee,   "[BRS]", "Whirling twin-axe cleave shreds entire frontline cohorts.",     365, 19.0f, 1850.0f, 150.0f, 215.0f, 0.85f, 180.0f,  32.0f, 32.0f, 0.35f, 38.0f, 0.0f, false, false, 4, Color4(0.62f,0.22f,0.22f), Color4(0.98f,0.78f,0.28f), Color4(0.45f,0.12f,0.12f) },
        { 72, UnitType::VoidHunter,       "Abyssal Stalker Ranger",  "VOID HUNTER",     "VOID HNT", CardCategory::Ranged,  "[VDH]", "Piercing void bolts shred boss armor at extreme range.",        355, 19.0f,  620.0f,  65.0f, 225.0f, 1.30f, 370.0f, 345.0f, 24.0f, 0.85f,  0.0f, 0.0f, false, false, 2, Color4(0.22f,0.18f,0.34f), Color4(0.75f,0.42f,1.00f), Color4(0.16f,0.12f,0.28f) },
        { 73, UnitType::LightTemplar,     "Sanctified Dawn Warden",  "DAWN TEMPLAR",    "DAWN TMP", CardCategory::Melee,   "[DWT]", "Sacred radiant armor wall deflecting dark magic assaults.",     410, 20.5f, 2650.0f, 300.0f, 175.0f, 1.15f, 165.0f,  32.0f, 22.0f, 0.30f, 32.0f, 0.0f, false, true,  5, Color4(0.92f,0.88f,0.74f), Color4(1.00f,0.88f,0.35f), Color4(0.78f,0.62f,0.20f) },
        { 74, UnitType::StormDrummer,     "Citadel Chantress",       "CHANTRESS",       "CHANTRES", CardCategory::Support, "[GHR]", "Act 4 Dual-Maiden: War-hymns rally allies & blast foes back.",  335, 17.5f,  980.0f, 115.0f, 140.0f, 1.40f, 250.0f, 210.0f, 24.0f, 0.25f, 35.0f, 0.25f, false, true,  3, Color4(0.56f,0.24f,0.68f), Color4(0.98f,0.82f,0.28f), Color4(0.38f,0.16f,0.52f), 0, true, false },
        { 76, UnitType::RoyalDragoon,     "Imperial Sky Dragoon",    "ROYAL DRAGOON",   "DRAGOON",  CardCategory::Melee,   "[DRN]", "Soaring spear-champion shattering Empress honor guards.",       430, 21.5f, 1950.0f, 190.0f, 230.0f, 1.05f, 260.0f, 175.0f, 42.0f, 0.45f, 34.0f, 0.0f, true,  false, 1, Color4(0.24f,0.42f,0.78f), Color4(0.98f,0.84f,0.28f), Color4(0.18f,0.32f,0.65f) },
        { 77, UnitType::SunburstMage,     "Zenith Solar Archmage",   "SOLAR ARCHMAGE",  "ZENITH",   CardCategory::Ranged,  "[ZNT]", "Channelled solar flare beams obliterate Undead & Vampires.",    435, 21.5f,  720.0f,  75.0f, 245.0f, 1.55f, 350.0f, 325.0f, 21.0f, 0.55f, 46.0f, 0.0f, false, false, 3, Color4(0.96f,0.72f,0.20f), Color4(1.00f,0.95f,0.48f), Color4(0.85f,0.35f,0.12f) },
        { 78, UnitType::CitadelJuggernaut,"Monarch Iron Juggernaut", "JUGGERNAUT",      "JUGGRNT",  CardCategory::Melee,   "[JUG]", "Unstoppable colossus crushing armies with seismic slam.",       490, 24.0f, 3800.0f, 380.0f, 210.0f, 1.45f, 145.0f,  34.0f, 18.0f, 0.40f, 42.0f, 0.0f, false, false, 4, Color4(0.36f,0.40f,0.48f), Color4(0.98f,0.76f,0.22f), Color4(0.22f,0.24f,0.32f) },
        { 79, UnitType::SeraphVanguard,   "High Seraph Avenger",     "SERAPH AVENGER",  "SERAPH",   CardCategory::Melee,   "[SRP]", "Peak Act IV winged champion piercing armor & healing allies.",  540, 24.0f, 2600.0f, 240.0f, 265.0f, 1.00f, 280.0f, 195.0f, 42.0f, 0.55f, 40.0f, 0.0f, true,  true,  0, Color4(0.96f,0.96f,1.00f), Color4(1.00f,0.88f,0.30f), Color4(0.42f,0.85f,1.00f) },

        // 10 Original Shop-Exclusive Elite Units (>10,000 COINS):
        { 999, UnitType::ShopArcaneBard,          "Royal War Bard",           "ROYAL WAR BARD",  "WARBARD",  CardCategory::Support, "[BRD]", "Shop Support: Heals allies & buffs nearby squad +50% DMG / +25% SPD.",           280, 14.0f, 1150.0f, 120.0f, 135.0f, 1.25f, 260.0f, 240.0f, 24.0f, 0.25f, 36.0f, 0.20f, false, true,  3, Color4(0.24f,0.52f,0.34f), Color4(1.00f,0.86f,0.28f), Color4(0.78f,0.22f,0.28f),  12500 },
        { 999, UnitType::ShopVenomAlchemist,      "Venomblight Alchemist",    "VENOM CHEMIST",   "VENOM",    CardCategory::Support, "[VNM]", "Shop Effect Ranged: Acid flasks burn, slow 40% & shred 55% armor in 44px AoE.", 310, 15.0f, 1350.0f, 135.0f, 195.0f, 1.35f, 300.0f, 285.0f, 22.0f, 0.55f, 44.0f, 0.40f, false, false, 3, Color4(0.18f,0.46f,0.26f), Color4(0.48f,1.00f,0.32f), Color4(0.28f,0.16f,0.38f),  19000 },
        { 999, UnitType::ShopFalconMarksman,      "Skyhawk Longbowman",       "SKYHAWK SNIPER",  "SKYHAWK",  CardCategory::Ranged,  "[SHK]", "Shop Long-Range: 380u sniper bolts pierce 75% armor & stun elite targets.",      340, 15.5f, 1280.0f, 115.0f, 285.0f, 1.30f, 400.0f, 380.0f, 24.0f, 0.75f, 28.0f, 0.25f, false, false, 2, Color4(0.22f,0.38f,0.58f), Color4(0.98f,0.84f,0.28f), Color4(0.14f,0.26f,0.44f),  28500 },
        { 999, UnitType::ShopSacredHierophant,    "High Sun Hierophant",      "SUN HIEROPHANT",  "HIEROPH",  CardCategory::Support, "[HRO]", "Shop Buff & Burst: Radiates +50% DMG aura, heals allies & blasts 46px solar fire.",380, 16.5f, 1950.0f, 210.0f, 240.0f, 1.20f, 310.0f, 290.0f, 22.0f, 0.45f, 46.0f, 0.25f, false, true,  3, Color4(0.96f,0.90f,0.74f), Color4(1.00f,0.84f,0.22f), Color4(0.88f,0.42f,0.14f),  42000 },
        { 999, UnitType::ShopStormFalconRider,    "Tempest Hawk Rider",       "TEMPEST RIDER",   "TMPRIDR",  CardCategory::Ranged,  "[TMR]", "Shop Aerial Effect: Flying storm lancer hurling 48px lightning stun/slow bolts.", 420, 17.5f, 2200.0f, 195.0f, 310.0f, 1.15f, 300.0f, 275.0f, 38.0f, 0.55f, 48.0f, 0.45f, true,  false, 2, Color4(0.22f,0.44f,0.78f), Color4(0.52f,0.96f,1.00f), Color4(0.16f,0.28f,0.58f),  65000 },
        { 999, UnitType::ShopChronoArbiter,       "Astral Grand Arbiter",     "GRAND ARBITER",   "ARBITER",  CardCategory::Support, "[ARB]", "Shop Ranged Buff & CC: 65% temporal slow in 54px AoE + mass ally heal & rally.",  460, 18.0f, 2500.0f, 240.0f, 375.0f, 1.15f, 350.0f, 330.0f, 23.0f, 0.60f, 54.0f, 0.65f, false, true,  3, Color4(0.38f,0.24f,0.68f), Color4(0.62f,0.94f,1.00f), Color4(0.26f,0.14f,0.52f),  95000 },
        { 999, UnitType::ShopDragonfireArtillery, "Dragonfire Bombardier",    "DRAGON CANNON",   "DRGCANN",  CardCategory::Siege,   "[DRC]", "Shop Extreme Siege: 420u range hellfire shells deal 560 DMG + 65px burn crater.", 520, 19.5f, 3100.0f, 290.0f, 560.0f, 1.55f, 440.0f, 420.0f, 18.0f, 0.70f, 65.0f, 0.30f, false, false, 6, Color4(0.68f,0.18f,0.14f), Color4(1.00f,0.68f,0.18f), Color4(0.42f,0.12f,0.10f), 140000 },
        { 999, UnitType::ShopPhoenixSkyLord,      "Solar Phoenix Sky-Lord",   "PHOENIX LORD",    "PHXLORD",  CardCategory::Support, "[PXL]", "Shop Aerial Buff & Burn: Flying phoenix lord raining 56px fire & healing squad.", 580, 20.0f, 3200.0f, 280.0f, 420.0f, 1.05f, 320.0f, 300.0f, 40.0f, 0.65f, 56.0f, 0.35f, true,  true,  3, Color4(0.94f,0.36f,0.14f), Color4(1.00f,0.90f,0.28f), Color4(0.82f,0.18f,0.12f), 210000 },
        { 999, UnitType::ShopVoidStarWeaver,      "Abyssal Star-Weaver",      "STAR WEAVER",     "STRWEAV",  CardCategory::Ranged,  "[STW]", "Shop Apex Effect: 370u void meteors (85% pierce, 62px burn + stun + 55% slow).",  650, 21.0f, 3600.0f, 300.0f, 520.0f, 1.05f, 390.0f, 370.0f, 25.0f, 0.85f, 62.0f, 0.55f, false, true,  3, Color4(0.20f,0.14f,0.38f), Color4(0.86f,0.45f,1.00f), Color4(0.12f,0.08f,0.26f), 310000 },
        { 999, UnitType::ShopCelestialArchangel,  "Supreme Archangel Prime",  "ARCHANGEL PRIME", "ARCHANG",  CardCategory::Support, "[ARC]", "Shop Rank S+ Aerial: Balanced holy lance AoE + Squad Support Aura.", 780, 22.0f, 3900.0f, 320.0f, 520.0f, 1.00f, 360.0f, 340.0f, 44.0f, 0.72f, 58.0f, 0.45f, true,  true,  1, Color4(0.98f,0.97f,1.00f), Color4(1.00f,0.88f,0.28f), Color4(0.38f,0.88f,1.00f), 480000 }
        };
        std::vector<ExtraTroopSpec> list(std::begin(kBaseSpecs), std::end(kBaseSpecs));

        // 40 Additional Shop-Exclusive Units (ShopUnit11..ShopUnit50, total 50 Shop Troops):
        struct ShopSeed {
            const char* name; const char* card; const char* sh; const char* tag;
            CardCategory cat; int wStyle; bool fly; bool heal; int coinPrice; const char* desc;
        };
        static const ShopSeed kShop40[40] = {
            { "Ironwood Pavise Guard",    "PAVISE GUARD",   "PAVISE",  "[PVG]", CardCategory::Melee,   5, false, false,  14000, "Shop Heavy Wall: Reinforced ironwood pavise absorbing ranged volleys." },
            { "Gilded Repeater Gunner",   "GILDED GUNNER",  "GUNNER",  "[GGN]", CardCategory::Ranged,  2, false, false,  15500, "Shop Ranged: Rapid clockwork repeater piercing 60% undead armor." },
            { "Sanctuary Choir Cleric",   "CHOIR CLERIC",   "CHOIR",   "[CHC]", CardCategory::Support, 3, false, true,   17000, "Shop Support: Chants holy hymns healing allies & boosting morale." },
            { "Naphtha Flame Sapper",     "FLAME SAPPER",   "FLMSAP",  "[FSP]", CardCategory::Siege,   6, false, false,  21000, "Shop Siege: Hurls Greek fire canisters igniting 45px burn zones." },
            { "Silverwing Hawk Scout",    "SILVER HAWK",    "SLVHWK",  "[SHW]", CardCategory::Ranged,  2, true,  false,  23500, "Shop Aerial: Swift silver-tipped arrows dealing bonus damage to Vampires." },
            { "Runestone Bastion Knight", "RUNE BASTION",   "RNBAST",  "[RNB]", CardCategory::Melee,   5, false, true,   26000, "Shop Tank: Engraved rune shield pulsing restorative ward barriers." },
            { "Glacial Mortar Crew",      "FROST MORTAR",   "FRSMRT",  "[FMR]", CardCategory::Siege,   6, false, false,  31000, "Shop Siege CC: Cryo-shells freeze & slow undead by 55% in 52px AoE." },
            { "Emerald Qi Herbalist",     "QI HERBALIST",   "HERBAL",  "[HRB]", CardCategory::Support, 3, false, true,   34500, "Shop Support: Jade lotus mist heals allies & cleanses dark curses." },
            { "Thunderpike Cavalier",     "THUNDER PIKE",   "THPIKE",  "[TPK]", CardCategory::Melee,   1, false, false,  38000, "Shop Cavalry: High-speed electro-lance charge stunning frontlines." },
            { "Obsidian Greatbow Sniper", "GREATBOW SNPR",  "GRTBOW",  "[GBW]", CardCategory::Ranged,  2, false, false,  46000, "Shop Sniper: 395u heavy bodkin arrows with 80% armor penetration." },
            { "Solar Reliquary Bearer",   "SUN RELIQUARY",  "RELIQ",   "[RLQ]", CardCategory::Support, 3, false, true,   51000, "Shop Buff: Sacred sun shrine granting +50% ATK & continuous healing." },
            { "Crimson Wyvern Lancer",    "WYVERN LANCER",  "WYVERN",  "[WYV]", CardCategory::Melee,   1, true,  false,  57000, "Shop Aerial: Armored wyvern rider diving with searing flame lances." },
            { "Dwarven Steam Cannon",     "STEAM CANNON",   "STMCAN",  "[STC]", CardCategory::Siege,   6, false, false,  62000, "Shop Siege: High-pressure steam bombard blasting 58px shrapnel." },
            { "Astral Mirror Mage",       "MIRROR MAGE",    "MIRROR",  "[MRM]", CardCategory::Ranged,  3, false, true,   70000, "Shop Ranged Buff: Refracts prism beams slowing enemies & shielding allies." },
            { "Valkyrie Shieldmaiden",    "SHIELDMAIDEN",   "VALKMD",  "[VKM]", CardCategory::Melee,   5, true,  true,   78000, "Shop Aerial Tank: Winged aegis guardian protecting sky & ground lanes." },
            { "Hellfire Organ Battery",   "ORGAN BATTERY",  "ORGBAT",  "[ORG]", CardCategory::Siege,   6, false, false,  86000, "Shop Multi-Siege: Multi-barrel rocket organ saturating 60px zones." },
            { "Starlight Cantor",         "STAR CANTOR",    "CANTOR",  "[CNT]", CardCategory::Support, 3, false, true,  105000, "Shop Support: Celestial chorus accelerating ally attack speed & healing." },
            { "Adamantine Juggernaut",    "ADAMANT JUGG",   "ADAMNT",  "[ADM]", CardCategory::Melee,   4, false, false, 118000, "Shop Titan Melee: Unbreakable adamantine plate & seismic warhammer." },
            { " Stormcloud Eagle Archer", "STORM EAGLE",    "STEAGL",  "[SEG]", CardCategory::Ranged,  2, true,  false, 130000, "Shop Aerial Sniper: Fires chain-lightning arrows from high altitude." },
            { "Netherbane Inquisitor",    "INQUISITOR",     "INQUIS",  "[INQ]", CardCategory::Ranged,  2, false, true,  152000, "Shop Effect Ranged: Consecrated silver stakes stun & burn dark bosses." },
            { "Imperial War Shrine",      "WAR SHRINE",     "SHRINE",  "[SHR]", CardCategory::Support, 5, false, true,  168000, "Shop Fortress Buff: Mobile cathedral altar radiating massive heal & armor." },
            { "Frostwyrm Sky Knight",     "FROSTWYRM KNT",  "FRWYRM",  "[FWK]", CardCategory::Melee,   1, true,  false, 185000, "Shop Aerial CC: Glacial dragon mount freezing entire enemy cohorts." },
            { "Aether Rail Arbalest",     "RAIL ARBALEST",  "RAILAR",  "[RLA]", CardCategory::Ranged,  2, false, false, 200000, "Shop Extreme Ranged: 415u electromagnetic bolt piercing 85% armor." },
            { "Sunforged Titan Golem",    "SUN TITAN",      "SUNTIT",  "[SNT]", CardCategory::Melee,   5, false, true,  225000, "Shop Colossal Tank: Molten gold colossus burning attackers & mending walls." },
            { "Tempest Sovereign Mage",   "STORM MAGE+",    "STMMG+",  "[SM+]", CardCategory::Ranged,  3, false, false, 245000, "Shop Apex Caster: Calls localized hurricanes slowing & stunning 60px." },
            { "Celestial Pegasus Lord",   "PEGASUS LORD",   "PGSLRD",  "[PGL]", CardCategory::Melee,   1, true,  true,  270000, "Shop Aerial Paladin: Soaring holy marshal healing allies on every strike." },
            { "Cataclysm Siege Howitzer", "CATACLYSM GUN",  "HOWITZ",  "[HWT]", CardCategory::Siege,   6, false, false, 295000, "Shop Heavy Siege: 440u range shells creating 66px concussion craters." },
            { "Chronos High Oracle",      "CHRONO ORACLE",  "CHRORC",  "[COR]", CardCategory::Support, 3, false, true,  330000, "Shop Supreme Support: Rewinds ally wounds & freezes enemy advance 60%." },
            { "Bloodmoon Vampire Hunter", "VAMP HUNTER+",   "VMPHN+",  "[VH+]", CardCategory::Ranged,  2, false, false, 360000, "Shop Boss Killer: Blessed sun-bolts shred Act V-XII Vampire Lords." },
            { "Starfire Dragon Rider",    "STAR DRAGON",    "STRDRG",  "[SDG]", CardCategory::Siege,   6, true,  false, 395000, "Shop Aerial Siege: Cosmic dragon breathing 64px plasma firestorms." },
            { "Sanctified Seraph Choir",  "SERAPH CHOIR",   "SRPHCH",  "[SRC]", CardCategory::Support, 3, true,  true,  430000, "Shop Aerial Buff: Winged seraphim granting army-wide heal & +50% DMG." },
            { "Oblivion Void Gunner",     "VOID GUNNER",    "VDGUNR",  "[VDG]", CardCategory::Ranged,  2, false, false, 465000, "Shop Ranged Effect: Antimatter rounds implode armor & stun 62px." },
            { "Emperor's Golden Custodes","GOLD CUSTODES",  "CUSTOD",  "[CST]", CardCategory::Melee,   1, false, true,  510000, "Shop Royal Guard: Sovereign halberdier with auric shield & self-heal." },
            { "Solaris Nova Bombard",     "SOLARIS CANN",   "SOLCAN",  "[SLC]", CardCategory::Siege,   6, false, true,  560000, "Shop Mythic Siege: Fires miniature suns that incinerate undead & heal allies." },
            { "Arch-Luminary Hierophant", "ARCH LUMINARY",  "LUMINR",  "[LUM]", CardCategory::Support, 3, false, true,  615000, "Shop Mythic Buff: Radiates divine invulnerability aura & solar smite." },
            { "Astral Valkyrie Empress",  "VALK EMPRESS",   "VLKEMP",  "[VKE]", CardCategory::Melee,   0, true,  true,  675000, "Shop Mythic Aerial: Twin starblades cleaving air & ground with holy heal." },
            { "Omega Runic Dreadnought",  "DREADNOUGHT",    "DRDNGT",  "[DRD]", CardCategory::Siege,   5, false, true,  740000, "Shop Mythic Fortress: Walking arcane bastion with 85% pierce & AoE shock." },
            { "Nebula Star-Archon",       "NEBULA ARCHON",  "NEBULA",  "[NEB]", CardCategory::Ranged,  3, true,  true,  810000, "Shop Cosmic Caster: Rains nebula singularities slowing 70% & healing allies." },
            { "Radiant Seraphim Monarch", "SERAPH MONARCH", "SRPMON",  "[SPM]", CardCategory::Support, 1, true,  true,  890000, "Shop Transcendent Buff: 6-winged monarch blessing entire field +50% stats." },
            { "Supreme Dawn Avatar",      "DAWN AVATAR",    "AVATAR",  "[AVT]", CardCategory::Melee,   0, true,  true,  980000, "Shop Apex God-Unit: Ultimate 980,000-Coin avatar of Dawn obliterating hordes." }
        };

        for (int i = 0; i < 40; i++) {
            const auto& s = kShop40[i];
            UnitType ut = static_cast<UnitType>(static_cast<int>(UnitType::ShopUnit11) + i);
            float t = (float)i / 39.0f; // 0.0 -> 1.0 progression
            int deployGold = 300 + (int)(t * 580.0f);
            float cd = 14.5f + t * 8.0f;
            float hp = (s.cat == CardCategory::Melee ? 1600.0f : 1250.0f) + t * 3200.0f;
            float arm = (s.cat == CardCategory::Melee ? 180.0f : 120.0f) + t * 220.0f;
            float dmg = 150.0f + t * 450.0f;
            float atkSpd = std::max(0.85f, 1.35f - t * 0.42f);
            float rng = (s.cat == CardCategory::Melee) ? (s.fly ? 175.0f : 38.0f)
                      : ((s.cat == CardCategory::Siege) ? (380.0f + t * 65.0f) : (295.0f + t * 95.0f));
            float vis = std::max(185.0f, rng + 30.0f);
            float mv = s.fly ? (38.0f + t * 8.0f) : (s.cat == CardCategory::Siege ? 16.0f : 24.0f);
            float pierce = std::min(0.88f, 0.35f + t * 0.50f);
            float splash = (s.cat == CardCategory::Siege) ? (52.0f + t * 20.0f) : (32.0f + t * 34.0f);
            float slow = (s.cat == CardCategory::Support || s.wStyle == 3) ? (0.30f + t * 0.35f) : 0.20f;
            Color4 c1(0.22f + 0.65f * ((i * 37) % 10) / 9.0f, 0.25f + 0.60f * ((i * 53) % 10) / 9.0f, 0.30f + 0.65f * ((i * 71) % 10) / 9.0f);
            Color4 c2(1.00f, 0.84f, 0.26f);
            Color4 c3(0.18f + 0.55f * ((i * 29) % 10) / 9.0f, 0.14f + 0.45f * ((i * 43) % 10) / 9.0f, 0.28f + 0.60f * ((i * 61) % 10) / 9.0f);
            list.push_back({
                999, ut, s.name, s.card, s.sh, s.cat, s.tag, s.desc,
                deployGold, cd, hp, arm, dmg, atkSpd, vis, rng, mv, pierce, splash, slow,
                s.fly, s.heal, s.wStyle, c1, c2, c3, s.coinPrice
            });
        }

        // 128 Stage-Unlocked Campaign Troops across Acts V-XII (Every non-milestone stage from 5-1 [81] to 12-19 [239]):
        static std::string sUnitNames[128];
        static std::string sCardNames[128];
        static std::string sShortNames[128];
        static std::string sIconTags[128];
        static std::string sRoleDescs[128];

        static const char* kActThemes[8] = {
            "Crimson Hunter",   // Act V (Stages 5-1..5-19)
            "Bloodmoon Silver", // Act VI (Stages 6-1..6-19)
            "Shadowbane",       // Act VII (Stages 7-1..7-19)
            "Netherforge",      // Act VIII (Stages 8-1..8-19)
            "Eclipse Sun",      // Act IX (Stages 9-1..9-19)
            "Astral Sanctum",   // Act X (Stages 10-1..10-19)
            "Immortal Dawn",    // Act XI (Stages 11-1..11-19)
            "Sovereign Apex"    // Act XII (Stages 12-1..12-19)
        };
        static const char* kActShortPrefix[8] = {
            "CRIMSON", "SILVER", "SHADOW", "NETHER", "ECLIPSE", "ASTRAL", "DAWN", "APEX"
        };
        static const char* kRoleNouns[16] = {
            "Vanguard",   "Arbalest",   "Cleric",     "Halberdier",
            "Fusilier",   "Warpriest",  "Shieldwall", "Bombardier",
            "Sky Lancer", "Spellblade", "Archmage",   "Juggernaut",
            "Falconer",   "Hierophant", "Dragoon",    "Seraph"
        };
        static const char* kRoleShort[16] = {
            "VANG", "ARBL", "CLRC", "HALB",
            "FUSL", "WPRS", "SHLD", "BOMB",
            "SKYL", "SPBL", "MAGE", "JUGG",
            "FALC", "HIER", "DRGN", "SRPH"
        };
        static const CardCategory kRoleCats[16] = {
            CardCategory::Melee,   CardCategory::Ranged,  CardCategory::Support, CardCategory::Melee,
            CardCategory::Ranged,  CardCategory::Support, CardCategory::Melee,   CardCategory::Siege,
            CardCategory::Melee,   CardCategory::Melee,   CardCategory::Ranged,  CardCategory::Melee,
            CardCategory::Ranged,  CardCategory::Support, CardCategory::Melee,   CardCategory::Support
        };
        static const int kRoleWStyles[16] = {
            0, 2, 3, 1,
            2, 3, 5, 6,
            1, 0, 3, 4,
            2, 3, 1, 0
        };

        int idx128 = 0;
        for (int st = 81; st <= 239; st++) {
            if (st % 5 == 0) continue; // Skip x-5, x-10, x-15, x-20 milestone minigame stages
            if (idx128 >= 128) break;
            int actIdx = std::clamp((st - 81) / 20, 0, 7); // 0..7 for Acts V..XII
            int roleIdx = idx128 % 16;
            UnitType ut = static_cast<UnitType>(static_cast<int>(UnitType::StageTroop001) + idx128);

            sUnitNames[idx128] = std::string(kActThemes[actIdx]) + " " + kRoleNouns[roleIdx];
            sCardNames[idx128] = std::string(kActShortPrefix[actIdx]) + " " + kRoleNouns[roleIdx];
            for (char& ch : sCardNames[idx128]) if (ch >= 'a' && ch <= 'z') ch -= 32;
            sShortNames[idx128] = std::string(kRoleShort[roleIdx]) + std::to_string(actIdx + 5);
            sIconTags[idx128] = "[" + std::string(kRoleShort[roleIdx]).substr(0, 2) + std::to_string(actIdx + 5) + "]";

            int actNum = actIdx + 5;
            int subNum = ((st - 1) % 20) + 1;
            CardCategory cat = kRoleCats[roleIdx];
            int wStyle = kRoleWStyles[roleIdx];
            bool fly = (roleIdx == 8 || roleIdx == 12 || roleIdx == 14 || roleIdx == 15);
            bool heal = (cat == CardCategory::Support || roleIdx == 9 || roleIdx == 15);

            sRoleDescs[idx128] = "Stage " + std::to_string(actNum) + "-" + std::to_string(subNum) +
                                 " elite " + (fly ? "aerial " : "") +
                                 (cat == CardCategory::Ranged ? "ranged marksman" :
                                 (cat == CardCategory::Support ? "support & buff specialist" :
                                 (cat == CardCategory::Siege ? "heavy siege artillery" : "frontline champion"))) +
                                 " trained for Act " + std::to_string(actNum) + " vampire wars.";

            float p = (float)idx128 / 127.0f; // 0.0 -> 1.0 across Acts V..XII
            int cost = 360 + (int)(p * 420.0f);
            float cd = 16.0f + p * 7.0f;
            float hp = (cat == CardCategory::Melee ? 2100.0f : 1350.0f) + p * 3000.0f;
            float arm = (cat == CardCategory::Melee ? 220.0f : 130.0f) + p * 190.0f;
            float dmg = 200.0f + p * 380.0f;
            float atkSpd = std::max(0.82f, 1.30f - p * 0.38f);
            float rng = (cat == CardCategory::Melee) ? (fly ? 170.0f : 38.0f)
                      : ((cat == CardCategory::Siege) ? 410.0f : 320.0f);
            float vis = std::max(185.0f, rng + 30.0f);
            float mv = fly ? 40.0f : (cat == CardCategory::Siege ? 16.0f : 25.0f);
            float pierce = 0.40f + p * 0.42f;
            float splash = (cat == CardCategory::Siege) ? 56.0f : ((wStyle == 3 || heal) ? 38.0f : 24.0f);
            float slow = (wStyle == 3 || cat == CardCategory::Support) ? 0.35f : 0.0f;

            Color4 c1(0.25f + 0.08f * actIdx, 0.22f + 0.06f * (roleIdx % 8), 0.35f + 0.07f * ((actIdx + roleIdx) % 8));
            Color4 c2(0.96f, 0.80f, 0.26f);
            Color4 c3(0.45f + 0.05f * (actIdx % 5), 0.16f + 0.06f * (roleIdx % 6), 0.24f + 0.08f * (actIdx % 6));

            bool isAct3to5Female = (st == 82 || st == 87 || st == 94);
            bool isWuVillageResident = (st >= 101 && st <= 139 && (st % 5) != 0);
            if (isWuVillageResident) {
                // === FULL ACT VI (6-1..6-19) & ACT VII (7-1..7-19) WU VILLAGE LEGENDS (32 RESIDENTS, MAX 1, >= 20,000 G) ===
                struct WuSpec {
                    int stage; const char* uName; const char* cName; const char* shName; const char* tag;
                    CardCategory cat; int wStyle; bool fly; bool heal; bool female;
                    int cost; float hp; float arm; float dmg; float atkSpd; float rng; float mv; float pierce; float splash; float slow;
                    Color4 c1; Color4 c2; Color4 c3; const char* desc;
                };
                static const WuSpec kWuRoster[32] = {
                    // --- ACT 6: WU VILLAGE OUTER COURTYARD (6-1 .. 6-19) | FAIR POWER-SCALED PRICES (20,000G - 52,000G, RANK A+ TO S) ---
                    { 101, "Wu Village Guard Hound",         "WU GUARD HOUND",   "WUHOUND",  "[W01]", CardCategory::Melee,   0, false, false, false, 20000, 16500.0f, 260.0f,  760.0f, 0.58f,  42.0f, 48.0f, 0.72f, 45.0f, 0.30f, Color4(0.86f,0.66f,0.22f), Color4(1.00f,0.92f,0.32f), Color4(0.62f,0.18f,0.16f), "Wu Village (6-1 | A+): Weakest courtyard hound at 20,000G. Swift 9-skill Boss shredder (No Buffs, Max 1)." },
                    { 102, "Wu Village Bamboo Boy",          "BAMBOO BOY WU",    "WUBAMBOO", "[W02]", CardCategory::Melee,   1, false, false, false, 22000, 19500.0f, 280.0f,  860.0f, 0.65f,  48.0f, 40.0f, 0.65f, 52.0f, 0.30f, Color4(0.28f,0.62f,0.34f), Color4(0.95f,0.86f,0.30f), Color4(0.18f,0.38f,0.22f), "Wu Village (6-2 | A+): Iron-bamboo apprentice with 9 whirlwind pole skills (No Buffs, Max 1)." },
                    { 103, "Auntie Wu (Broommaster)",        "AUNTIE WU",        "AUNTIEWU", "[W03]", CardCategory::Melee,   1, false, false, true,  24500, 23500.0f, 300.0f,  980.0f, 0.72f,  52.0f, 34.0f, 0.65f, 62.0f, 0.45f, Color4(0.28f,0.52f,0.68f), Color4(0.98f,0.85f,0.28f), Color4(0.55f,0.20f,0.24f), "Wu Village (6-3 | A+): Sweeps Jiangshi & undead across lanes using 9 broom skills (No Buffs, Max 1)." },
                    { 104, "Wu Village Kettle Maid",         "KETTLE MAID WU",   "WUKETTLE", "[W04]", CardCategory::Support, 3, false, true,  true,  27000, 22000.0f, 290.0f, 1080.0f, 0.80f, 290.0f, 32.0f, 0.70f, 65.0f, 0.40f, Color4(0.24f,0.68f,0.72f), Color4(1.00f,0.88f,0.34f), Color4(0.18f,0.38f,0.48f), "Wu Village (6-4 | A+): Pours Qi tea healing allies & scalding foes with 9 skills (No Buffs, Max 1)." },
                    { 106, "Uncle Wu (Boulder Smith)",       "UNCLE WU",         "UNCLEWU",  "[W05]", CardCategory::Melee,   4, false, false, false, 30000, 31000.0f, 350.0f, 1240.0f, 0.90f,  56.0f, 28.0f, 0.62f, 70.0f, 0.50f, Color4(0.48f,0.34f,0.22f), Color4(1.00f,0.72f,0.20f), Color4(0.24f,0.22f,0.26f), "Wu Village (6-6 | S): Hoists Jiangshi as dumbbells & smashes craters via 9 skills (No Buffs, Max 1)." },
                    { 107, "Wu Village Noodle Auntie",       "NOODLE AUNTIE",    "WUNOODLE", "[W06]", CardCategory::Ranged,  2, false, false, true,  32500, 24500.0f, 310.0f, 1320.0f, 0.70f, 330.0f, 30.0f, 0.78f, 60.0f, 0.50f, Color4(0.86f,0.44f,0.24f), Color4(1.00f,0.90f,0.36f), Color4(0.56f,0.20f,0.16f), "Wu Village (6-7 | S): Snaps cosmic dough ribbons piercing 78% armor with 9 skills (No Buffs, Max 1)." },
                    { 108, "Wu Village Gong Striker",        "GONG STRIKER WU",  "WUGONG",   "[W07]", CardCategory::Support, 4, false, true,  false, 35000, 30000.0f, 340.0f, 1400.0f, 0.92f, 240.0f, 28.0f, 0.68f, 82.0f, 0.60f, Color4(0.76f,0.56f,0.18f), Color4(1.00f,0.88f,0.26f), Color4(0.46f,0.18f,0.14f), "Wu Village (6-8 | S): Bronze gong soundwaves stun & slow 60% via 9 skills (No Buffs, Max 1)." },
                    { 109, "Wu Village Wandering Daoist",    "DAOIST WU",        "DAOISTWU", "[W08]", CardCategory::Support, 3, false, true,  false, 38000, 28500.0f, 330.0f, 1520.0f, 0.85f, 340.0f, 30.0f, 0.75f, 75.0f, 0.55f, Color4(0.92f,0.88f,0.44f), Color4(0.35f,0.95f,1.00f), Color4(0.20f,0.32f,0.62f), "Wu Village (6-9 | S): Bagua lightning & Daoist healing mastery across 9 skills (No Buffs, Max 1)." },
                    { 111, "Wu Village Talisman Scribe",     "TALISMAN SCRIBE",  "WUSCRIBE", "[W09]", CardCategory::Ranged,  3, false, false, false, 40500, 29500.0f, 335.0f, 1620.0f, 0.76f, 355.0f, 30.0f, 0.82f, 68.0f, 0.55f, Color4(0.84f,0.74f,0.28f), Color4(1.00f,0.94f,0.34f), Color4(0.32f,0.22f,0.48f), "Wu Village (6-11 | S): Golden sealing talismans paralyze Vampires via 9 skills (No Buffs, Max 1)." },
                    { 112, "Wu Village Jade Fan Maiden",     "JADE FAN WU",      "WUJADEFN", "[W10]", CardCategory::Melee,   0, false, true,  true,  43000, 34000.0f, 360.0f, 1740.0f, 0.65f,  54.0f, 38.0f, 0.78f, 66.0f, 0.40f, Color4(0.22f,0.74f,0.58f), Color4(0.98f,0.90f,0.42f), Color4(0.14f,0.42f,0.36f), "Wu Village (6-12 | S): Jade-steel fan martial maiden wielding 9 agile skills (No Buffs, Max 1)." },
                    { 113, "Wu Village Iron-Wok Chef",       "WOK CHEF WU",      "WUWOKCHF", "[W11]", CardCategory::Melee,   4, false, false, false, 45500, 38500.0f, 385.0f, 1850.0f, 0.86f,  58.0f, 29.0f, 0.68f, 78.0f, 0.45f, Color4(0.38f,0.34f,0.36f), Color4(1.00f,0.46f,0.16f), Color4(0.72f,0.20f,0.14f), "Wu Village (6-13 | S): Flips blazing iron-wok dragon flares with 9 skills (No Buffs, Max 1)." },
                    { 114, "Wu Village Harvest Plowman",     "PLOWMAN WU",       "WUPLOWMN", "[W12]", CardCategory::Melee,   1, false, false, false, 47500, 40500.0f, 395.0f, 1940.0f, 0.88f,  60.0f, 28.0f, 0.74f, 76.0f, 0.45f, Color4(0.56f,0.42f,0.24f), Color4(0.95f,0.82f,0.32f), Color4(0.32f,0.24f,0.16f), "Wu Village (6-14 | S): Splits cursed armor with ancestral iron hoe & 9 skills (No Buffs, Max 1)." },
                    { 116, "Wu Village Kite-Rider Scout",    "KITE SCOUT WU",    "WUKITE",   "[W13]", CardCategory::Ranged,  2, true,  false, true,  49500, 32500.0f, 355.0f, 2040.0f, 0.74f, 370.0f, 44.0f, 0.84f, 68.0f, 0.40f, Color4(0.82f,0.28f,0.36f), Color4(1.00f,0.88f,0.32f), Color4(0.32f,0.68f,0.88f), "Wu Village (6-16 | S): Aerial [FLY] kite-sniping maiden with 9 sky skills (No Buffs, Max 1)." },
                    { 117, "Wu Village Lantern Keeper",      "LANTERN WU",       "WULANTRN", "[W14]", CardCategory::Support, 3, false, true,  true,  51500, 36000.0f, 375.0f, 2120.0f, 0.82f, 345.0f, 31.0f, 0.80f, 80.0f, 0.55f, Color4(0.92f,0.34f,0.22f), Color4(1.00f,0.86f,0.28f), Color4(0.46f,0.14f,0.14f), "Wu Village (6-17 | S): Crimson lantern purifies darkness & heals with 9 skills (No Buffs, Max 1)." },
                    { 118, "Wu Village Millstone Guard",     "MILLSTONE WU",     "WUMILL",   "[W15]", CardCategory::Melee,   4, false, false, false, 53500, 48000.0f, 430.0f, 2240.0f, 0.96f,  62.0f, 25.0f, 0.72f, 88.0f, 0.55f, Color4(0.48f,0.48f,0.52f), Color4(0.98f,0.80f,0.26f), Color4(0.28f,0.26f,0.30f), "Wu Village (6-18 | S+): Slams giant granite millwheel with 9 heavy skills (No Buffs, Max 1)." },
                    { 119, "Wu Village Gate Warden",         "GATE WARDEN WU",   "WUGATEWD", "[W16]", CardCategory::Melee,   1, false, false, false, 55500, 52000.0f, 450.0f, 2360.0f, 0.84f,  64.0f, 29.0f, 0.80f, 85.0f, 0.50f, Color4(0.68f,0.22f,0.22f), Color4(1.00f,0.84f,0.28f), Color4(0.26f,0.26f,0.34f), "Wu Village (6-19 | S+): Gatehouse halberd anchor wielding 9 bastion skills (No Buffs, Max 1)." },

                    // --- ACT 7: WU VILLAGE INNER SANCTUM & ANCESTORS (7-1 .. 7-19) | FAIR SCALED PRICES (57,500G - 88,000G, RANK S+ TO SS) ---
                    { 121, "Grandma Wu (Cosmic Weaver)",     "GRANDMA WU",       "GRNDMAWU", "[W17]", CardCategory::Ranged,  2, false, false, true,  57500, 42000.0f, 395.0f, 2480.0f, 0.74f, 385.0f, 29.0f, 0.88f, 72.0f, 0.45f, Color4(0.58f,0.24f,0.46f), Color4(1.00f,0.86f,0.34f), Color4(0.28f,0.16f,0.34f), "Wu Village (7-1 | S+): Starlight knitting needles piercing 88% armor + 9 skills (No Buffs, Max 1)." },
                    { 122, "Seventh Sister Wu (Silk Dancer)", "SISTER 7 WU",      "WUSIS7",   "[W18]", CardCategory::Support, 0, true,  true,  true,  59500, 44000.0f, 410.0f, 2580.0f, 0.70f, 230.0f, 45.0f, 0.82f, 80.0f, 0.45f, Color4(0.92f,0.48f,0.72f), Color4(1.00f,0.90f,0.38f), Color4(0.54f,0.20f,0.48f), "Wu Village (7-2 | S+): Aerial [FLY] silk-ribbon dancer healing & cleaving via 9 skills (No Buffs, Max 1)." },
                    { 123, "Elder Wu (Dragon Pipe Sage)",    "ELDER WU",         "ELDERWU",  "[W19]", CardCategory::Ranged,  3, false, false, false, 62000, 50000.0f, 435.0f, 2720.0f, 0.84f, 315.0f, 27.0f, 0.82f, 86.0f, 0.55f, Color4(0.74f,0.58f,0.36f), Color4(1.00f,0.55f,0.16f), Color4(0.38f,0.24f,0.16f), "Wu Village (7-3 | S+): Straw-hat bamboo pipe Qi waves with 9 sage skills (No Buffs, Max 1)." },
                    { 124, "Wu Village Rooster Spirit",      "ROOSTER SPIRIT",   "WUROOSTR", "[W20]", CardCategory::Melee,   0, true,  false, false, 64000, 47000.0f, 425.0f, 2820.0f, 0.54f, 175.0f, 52.0f, 0.84f, 78.0f, 0.45f, Color4(0.96f,0.82f,0.24f), Color4(1.00f,0.32f,0.18f), Color4(0.72f,0.18f,0.14f), "Wu Village (7-4 | S+): Solar dawn rooster [FLY] scorching Vampires with 9 skills (No Buffs, Max 1)." },
                    { 126, "Little Wu (Gate Prodigy)",       "LITTLE WU",        "LITTLEWU", "[W21]", CardCategory::Siege,   6, true,  false, false, 66500, 48000.0f, 430.0f, 2940.0f, 0.80f, 370.0f, 44.0f, 0.85f, 92.0f, 0.50f, Color4(0.24f,0.68f,0.82f), Color4(1.00f,0.88f,0.28f), Color4(0.78f,0.24f,0.24f), "Wu Village (7-6 | S+): Kid [FLY] flinging explosive courtyard meteors via 9 skills (No Buffs, Max 1)." },
                    { 127, "Third Aunt Wu (Herbalist)",      "HERBALIST WU",     "WUHERB",   "[W22]", CardCategory::Support, 3, false, true,  true,  68500, 51000.0f, 445.0f, 3040.0f, 0.78f, 350.0f, 30.0f, 0.84f, 92.0f, 0.60f, Color4(0.24f,0.72f,0.44f), Color4(0.45f,1.00f,0.76f), Color4(0.16f,0.42f,0.28f), "Wu Village (7-7 | S+): Cauldron herbalist granting team heals & mist via 9 skills (No Buffs, Max 1)." },
                    { 128, "Wu Village Drum Abbot",          "DRUM ABBOT WU",    "WUABBOT",  "[W23]", CardCategory::Melee,   4, false, false, false, 70500, 62000.0f, 485.0f, 3160.0f, 0.82f,  66.0f, 29.0f, 0.80f, 96.0f, 0.60f, Color4(0.84f,0.52f,0.18f), Color4(1.00f,0.86f,0.24f), Color4(0.48f,0.22f,0.12f), "Wu Village (7-8 | S+): Golden bell monk smashing tectonic waves with 9 skills (No Buffs, Max 1)." },
                    { 129, "Village Chief Wu (Sovereign)",   "CHIEF WU",         "CHIEFWU",  "[W24]", CardCategory::Support, 5, false, true,  false, 73000, 68000.0f, 510.0f, 3300.0f, 0.76f, 335.0f, 30.0f, 0.88f, 98.0f, 0.65f, Color4(0.92f,0.74f,0.24f), Color4(0.38f,1.00f,0.72f), Color4(0.68f,0.16f,0.18f), "Wu Village (7-9 | SS): Teacup Village Chief balancing healing & wave-clear 9 skills (No Buffs, Max 1)." },
                    { 131, "Wu Village Dragon-Well Guard",   "WELL GUARD WU",    "WUWELL",   "[W25]", CardCategory::Melee,   4, false, false, false, 75000, 72000.0f, 530.0f, 3400.0f, 0.84f,  68.0f, 28.0f, 0.82f, 98.0f, 0.55f, Color4(0.24f,0.48f,0.76f), Color4(0.48f,0.96f,1.00f), Color4(0.16f,0.28f,0.48f), "Wu Village (7-11 | SS): Swings chained dragon-well boulder with 9 skills (No Buffs, Max 1)." },
                    { 132, "Wu Village Twin-Bell Maiden",    "SHRINE BELL WU",   "WUBELL",   "[W26]", CardCategory::Ranged,  3, false, true,  true,  77000, 64000.0f, 495.0f, 3520.0f, 0.72f, 395.0f, 32.0f, 0.88f, 94.0f, 0.60f, Color4(0.88f,0.26f,0.34f), Color4(1.00f,0.90f,0.36f), Color4(0.58f,0.14f,0.22f), "Wu Village (7-12 | SS): Shrine maiden purging curses with phoenix bell 9 skills (No Buffs, Max 1)." },
                    { 133, "Wu Village Tea-Kettle Sage",     "TEA SAGE WU",      "WUTEASGE", "[W27]", CardCategory::Ranged,  3, false, true,  false, 79000, 67000.0f, 515.0f, 3640.0f, 0.76f, 380.0f, 30.0f, 0.88f, 98.0f, 0.60f, Color4(0.26f,0.62f,0.52f), Color4(0.98f,0.88f,0.36f), Color4(0.16f,0.36f,0.30f), "Wu Village (7-13 | SS): Astral-tea brewer blasting scalding torrents via 9 skills (No Buffs, Max 1)." },
                    { 134, "Wu Village Taiji Puppeteer",     "TAIJI PUPPETR",    "WUPUPPET", "[W28]", CardCategory::Ranged,  2, true,  false, true,  81000, 63000.0f, 505.0f, 3760.0f, 0.68f, 405.0f, 44.0f, 0.90f, 95.0f, 0.55f, Color4(0.90f,0.90f,0.96f), Color4(0.32f,0.86f,1.00f), Color4(0.18f,0.18f,0.26f), "Wu Village (7-14 | SS): Flying Yin-Yang puppeteer firing Bagua bursts via 9 skills (No Buffs, Max 1)." },
                    { 136, "Wu Ancestral Sword-Elder",       "SWORD ELDER WU",   "WUSWORD",  "[W29]", CardCategory::Melee,   0, true,  false, false, 83000, 74000.0f, 545.0f, 3880.0f, 0.60f, 195.0f, 48.0f, 0.90f, 98.0f, 0.55f, Color4(0.76f,0.82f,0.92f), Color4(0.45f,0.96f,1.00f), Color4(0.24f,0.32f,0.54f), "Wu Village (7-16 | SS): Sword-flight elder [FLY] summoning flying Bagua swords (No Buffs, Max 1)." },
                    { 137, "Matriarch Wu (Sky Sovereign)",   "MATRIARCH WU",     "WUMATRCH", "[W30]", CardCategory::Ranged,  3, true,  true,  true,  84500, 71000.0f, 535.0f, 4020.0f, 0.70f, 415.0f, 42.0f, 0.92f,102.0f, 0.65f, Color4(0.64f,0.22f,0.58f), Color4(1.00f,0.88f,0.34f), Color4(0.34f,0.14f,0.38f), "Wu Village (7-17 | SS): Aerial Matriarch [FLY] raining lotus seals via 9 skills (No Buffs, Max 1)." },
                    { 138, "Wu Village Brush Immortal",      "BRUSH IMMORTAL",   "WUBRUSH",  "[W31]", CardCategory::Siege,   6, false, false, false, 86000, 75000.0f, 555.0f, 4160.0f, 0.78f, 435.0f, 28.0f, 0.92f,108.0f, 0.60f, Color4(0.18f,0.20f,0.28f), Color4(1.00f,0.86f,0.26f), Color4(0.58f,0.22f,0.18f), "Wu Village (7-18 | SS): Calligraphy siege ink-beams cleaving lanes with 9 skills (No Buffs, Max 1)." },
                    { 139, "Supreme Ancestor Wu (Patriarch)","ANCESTOR WU",      "ANCESTWU", "[W32]", CardCategory::Support, 5, true,  true,  false, 88000, 82000.0f, 600.0f, 4400.0f, 0.66f, 380.0f, 44.0f, 0.92f,115.0f, 0.65f, Color4(0.96f,0.82f,0.28f), Color4(0.38f,1.00f,0.92f), Color4(0.72f,0.16f,0.18f), "Wu Village (7-19 | SS): Peak Founding Patriarch [FLY] sweeping enemies at SS cap (No Buffs, Max 1)." }
                };
                for (const auto& wu : kWuRoster) {
                    if (wu.stage == st) {
                        sUnitNames[idx128] = wu.uName;
                        sCardNames[idx128] = wu.cName;
                        sShortNames[idx128] = wu.shName;
                        sIconTags[idx128] = wu.tag;
                        sRoleDescs[idx128] = wu.desc;
                        list.push_back({
                            st, ut, sUnitNames[idx128].c_str(), sCardNames[idx128].c_str(), sShortNames[idx128].c_str(),
                            wu.cat, sIconTags[idx128].c_str(), sRoleDescs[idx128].c_str(),
                            wu.cost, 45.0f, wu.hp, wu.arm, wu.dmg, wu.atkSpd, wu.rng + 40.0f, wu.rng, wu.mv, wu.pierce, wu.splash, wu.slow,
                            wu.fly, wu.heal, wu.wStyle, wu.c1, wu.c2, wu.c3, 0, wu.female, true
                        });
                        break;
                    }
                }
                idx128++;
                continue;
            }

            if (isAct3to5Female) {
                if (st == 82) { sUnitNames[idx128] = "Scarlet Rose Huntress";  sCardNames[idx128] = "ROSE HUNTRESS"; }
                else if (st == 87) { sUnitNames[idx128] = "Crimson Shrine Miko"; sCardNames[idx128] = "CRIMSON MIKO"; }
                else { sUnitNames[idx128] = "Crimson Valkyrie"; sCardNames[idx128] = "CRIMSN VALK"; }
            }
            list.push_back({
                st, ut,
                sUnitNames[idx128].c_str(),
                sCardNames[idx128].c_str(),
                sShortNames[idx128].c_str(),
                cat,
                sIconTags[idx128].c_str(),
                sRoleDescs[idx128].c_str(),
                cost, cd, hp, arm, dmg, atkSpd, vis, rng, mv, pierce, splash, slow,
                fly, heal, wStyle, c1, c2, c3, 0, isAct3to5Female, false
            });
            idx128++;
        }

        // === 10 FEMALE COMPANION TROOPS FOR 10 DUAL-UNLOCK STAGES IN ACTS 3-5 (41,43,47,52, 62,67,74, 82,87,94) ===
        list.push_back({ 41, UnitType::FemaleFlameMaiden,   "Sister Ignis (Pyro Maiden)", "SISTER IGNIS",  "IGNIS",    CardCategory::Ranged,  "[IGN]", "Act 3 Dual-Maiden (3-1): Hurls blazing lotus spheres across waves.",   275, 15.5f,  720.0f,  75.0f, 155.0f, 1.25f, 305.0f, 285.0f, 23.0f, 0.45f, 40.0f, 0.0f, false, false, 3, Color4(0.88f,0.28f,0.22f), Color4(1.00f,0.82f,0.28f), Color4(0.62f,0.14f,0.14f), 0, true, false });
        list.push_back({ 43, UnitType::FemaleStormHuntress, "Tempest Wind Huntress",      "WIND HUNTRESS", "WINDHNT",  CardCategory::Ranged,  "[WND]", "Act 3 Dual-Maiden (3-3): Rapid twin-gale arrows shock enemy columns.",  260, 14.5f,  680.0f,  70.0f, 148.0f, 1.05f, 330.0f, 310.0f, 25.0f, 0.50f, 30.0f, 0.25f, false, false, 2, Color4(0.28f,0.62f,0.84f), Color4(0.58f,0.96f,1.00f), Color4(0.16f,0.34f,0.58f), 0, true, false });
        list.push_back({ 47, UnitType::FemaleLotusNun,      "Lotus Jade War-Nun",         "LOTUS NUN",     "LOTUSNUN", CardCategory::Support, "[LTN]", "Act 3 Dual-Maiden (3-7): Martial priestess mending wounded vanguard.",  265, 14.5f, 1120.0f, 125.0f, 125.0f, 0.90f, 240.0f, 210.0f, 27.0f, 0.30f, 32.0f, 0.15f, false, true,  3, Color4(0.24f,0.72f,0.62f), Color4(0.95f,0.92f,0.54f), Color4(0.16f,0.46f,0.40f), 0, true, false });
        list.push_back({ 52, UnitType::FemaleSkyGryphoness, "Skywing Falcon Lady",        "FALCON LADY",   "FALCON",   CardCategory::Melee,   "[FLC]", "Act 3 Dual-Maiden (3-12): Aerial spearwoman diving upon undead flocks.", 345, 18.0f, 1360.0f, 145.0f, 182.0f, 1.05f, 260.0f, 165.0f, 41.0f, 0.45f, 32.0f, 0.0f, true,  false, 1, Color4(0.86f,0.82f,0.94f), Color4(1.00f,0.72f,0.28f), Color4(0.42f,0.24f,0.68f), 0, true, false });
        list.push_back({ 62, UnitType::FemaleStarMaiden,    "Astral Moonbow Sentinel",    "MOONBOW LADY",  "MOONBOW",  CardCategory::Ranged,  "[MNB]", "Act 4 Dual-Maiden (4-2): Silver moon arrows pierce elite Boss plates.", 340, 17.5f,  760.0f,  85.0f, 215.0f, 1.15f, 375.0f, 355.0f, 24.0f, 0.72f, 28.0f, 0.20f, false, false, 2, Color4(0.76f,0.84f,0.98f), Color4(0.45f,0.92f,1.00f), Color4(0.26f,0.36f,0.72f), 0, true, false });
        list.push_back({ 67, UnitType::FemalePegasusMaiden, "Celestial Pegasus Maiden",   "PEGASUS LADY",  "PEGSLDY",  CardCategory::Melee,   "[PGL]", "Act 4 Dual-Maiden (4-7): Winged maiden healing allies as she charges.",  390, 19.5f, 1820.0f, 185.0f, 205.0f, 1.00f, 265.0f, 175.0f, 42.0f, 0.45f, 36.0f, 0.0f, true,  true,  1, Color4(0.98f,0.94f,1.00f), Color4(1.00f,0.86f,0.32f), Color4(0.42f,0.74f,0.98f), 0, true, false });
        list.push_back({ 74, UnitType::FemaleWarDiva,       "Royal Dawn Enchantress",     "ENCHANTRESS",   "ENCHNT",   CardCategory::Support, "[ENC]", "Act 4 Dual-Maiden (4-14): Battle diva inspiring speed & AoE heals.",    345, 17.5f, 1280.0f, 140.0f, 185.0f, 1.15f, 290.0f, 265.0f, 25.0f, 0.40f, 40.0f, 0.35f, false, true,  3, Color4(0.84f,0.34f,0.68f), Color4(1.00f,0.86f,0.34f), Color4(0.48f,0.16f,0.44f), 0, true, false });
        list.push_back({ 82, UnitType::FemaleRoseDuelist,   "Crimson Rose Fencer",        "ROSE DUELIST",  "ROSE",     CardCategory::Melee,   "[ROS]", "Act 5 Dual-Maiden (5-2): Lightning rapier bleeds & pierces Vampires.",  385, 16.5f, 2350.0f, 225.0f, 310.0f, 0.72f, 185.0f,  36.0f, 36.0f, 0.65f, 32.0f, 0.0f, false, false, 0, Color4(0.82f,0.18f,0.32f), Color4(1.00f,0.86f,0.36f), Color4(0.52f,0.10f,0.20f), 0, true, false });
        list.push_back({ 87, UnitType::FemaleMoonPriestess, "Moonshadow Shrine Priestess","MOON PRIESTSS", "MOONPRS",  CardCategory::Support, "[MPR]", "Act 5 Dual-Maiden (5-7): Silver talismans cleanse curses & heal team.", 395, 17.0f, 1850.0f, 185.0f, 280.0f, 1.10f, 325.0f, 300.0f, 24.0f, 0.55f, 42.0f, 0.40f, false, true,  3, Color4(0.88f,0.88f,0.96f), Color4(0.48f,0.96f,1.00f), Color4(0.32f,0.24f,0.64f), 0, true, false });
        list.push_back({ 94, UnitType::FemaleDawnValkyrie,  "Seraphic Dawn Valkyrie",     "DAWN VALKYRIE", "DAWNVLK",  CardCategory::Melee,   "[DVK]", "Act 5 Dual-Maiden (5-14): Airborne twin-blade heroine slaying Lords.",  450, 18.5f, 2850.0f, 260.0f, 360.0f, 0.88f, 280.0f, 190.0f, 44.0f, 0.60f, 44.0f, 0.0f, true,  true,  0, Color4(0.98f,0.95f,0.86f), Color4(1.00f,0.84f,0.24f), Color4(0.82f,0.38f,0.18f), 0, true, false });

        // 21 Additional Shop-Exclusive Economy Specialists (ShopEco01..ShopEco21):
        struct EcoSeed {
            const char* name; const char* card; const char* sh; const char* tag;
            bool fly; int coinPrice; int deployGold; const char* desc;
        };
        static const EcoSeed kShopEco[21] = {
            { "Copper Prospector",    "COPPER MINER",  "COPPR", "[EC1]", false,    450,  65, "Economy Hauler: Rapid pickaxe miner hauling +110G ore per trip." },
            { "Quarry Mule Cart",     "QUARRY CART",   "QUARY", "[EC2]", false,    750,  85, "Economy Hauler: Reinforced quarry wagon carrying +145G ore per trip." },
            { "Deepvein Excavator",   "EXCAVATOR",     "EXCAV", "[EC3]", false,   1200, 105, "Economy Hauler: Heavy iron pickaxe rig hauling +190G ore per trip." },
            { "Dwarven Ore Hauler",   "DWARF HAULER",  "DWRFH", "[EC4]", false,   1900, 130, "Economy Hauler: Tireless dwarven miner delivering +250G per trip." },
            { "Silver Dredger Rig",   "SILVR DREDGE",  "DREDG", "[EC5]", false,   3000, 160, "Economy Hauler: Clockwork dredge harvesting +320G silver ore/trip." },
            { "Windskiff Prospector", "WINDSKIFF",     "SKIFF", "[EC6]", true,    4800, 185, "Aerial Hauler: Low-flying skiff extracting +410G ore above lane." },
            { "Arcane Drill Crew",    "ARCANE DRILL",  "DRILL", "[EC7]", false,   7500, 220, "Economy Hauler: Gem-tipped drill shattering veins for +520G/trip." },
            { "CloudBarge Harvester", "CLOUDBARGE",    "CLDBR", "[EC8]", true,   12000, 260, "Aerial Hauler: Levitating sky barge hauling +680G crystal ore/trip." },
            { "Runic Ore Conveyor",   "RUNE HAULER",   "RUNEH", "[EC9]", false,  19500, 310, "Economy Hauler: Runic-hasted vault cart hauling +900G ore/trip." },
            { "Aether Zephyr Hauler", "AETHER ZEPHYR", "ZEPHY", "[E10]", true,   32000, 370, "Aerial Hauler: High-speed aether dirigible delivering +1,250G/trip." },
            { "Chrono Vein Miner",    "CHRONO MINER",  "CHRMN", "[E11]", false,  56000, 440, "Economy Hauler: Time-stepped prospector mining +1,850G/trip rapidly." },
            { "Solaris Sky-Galleon",  "SKY GALLEON",   "GALEO", "[E12]", true,   98000, 520, "Apex Aerial Hauler: Floating treasure galleon beaming +2,800G/trip!" },
            { "Royal Tax Collector",  "TAX COLLECT",   "TAXCL", "[E13]", false,   1500, 120, "Passive Mint Steward: Collects +35G every 13.5s & speeds up miners." },
            { "Guild Paymaster",      "PAYMASTER",     "PAYMS", "[E14]", false,   2800, 155, "Passive Mint Steward: Disburses +55G/13.0s & hastens haulers." },
            { "Alchemy Gold Smelter", "GOLD SMELTER",  "SMELT", "[E15]", false,   5200, 195, "Passive Mint Steward: Transmutes +80G/12.5s + nearby ore speed." },
            { "Clockwork Coinpress",  "COINPRESS",     "COINS", "[E16]", false,  10500, 240, "Passive Mint Steward: Auto-stamps +115G/12.0s + hauler tempo aura." },
            { "Vault Chamberlain",    "CHAMBERLAIN",   "CHMBR", "[E17]", false,  21000, 295, "Passive Mint Steward: Issues +165G/11.5s sovereign treasury bonds." },
            { "Imperial Assayist",    "ASSAYIST",      "ASSAY", "[E18]", false,  42000, 355, "Passive Mint Steward: Refines +240G/11.0s & hastens mine caravans." },
            { "Draconic Hoardkeeper", "HOARDKEEPER",   "HOARD", "[E19]", true,   78000, 430, "Aerial Mint Steward: Hovering wyrm-treasurer minting +340G/10.5s!" },
            { "Astral Vaultbinder",   "VAULTBINDER",   "VLTBN", "[E20]", true,  145000, 520, "Aerial Mint Steward: Cosmic vault spirit condensing +480G/10.0s!" },
            { "Celestial Exchequer",  "EXCHEQUER",     "EXCHQ", "[E21]", true,  260000, 640, "Apex Mint Steward: Supreme radiant mint yielding +680G/9.5s!" }
        };
        for (int i = 0; i < 21; i++) {
            const auto& e = kShopEco[i];
            UnitType ut = static_cast<UnitType>(static_cast<int>(UnitType::ShopEco01) + i);
            float t = (float)i / 20.0f;
            float hp = 480.0f + t * 2600.0f;
            float arm = 90.0f + t * 240.0f;
            float dmg = (i <= 11) ? 0.0f : (40.0f + (float)(i - 12) * 32.0f);
            float mv = e.fly ? (34.0f + t * 10.0f) : (26.0f + t * 9.0f);
            Color4 c1(0.72f - t * 0.25f, 0.56f + t * 0.30f, 0.16f + t * 0.55f);
            Color4 c2(1.00f, 0.88f, 0.24f);
            Color4 c3(0.22f, 0.32f, 0.45f);
            list.push_back({
                999, ut, e.name, e.card, e.sh, CardCategory::Support, e.tag, e.desc,
                e.deployGold, 11.5f + t * 5.0f, hp, arm, dmg, 1.35f, 220.0f, (i <= 11 ? 18.0f : 220.0f), mv, 0.20f, 0.0f, 0.0f,
                e.fly, false, (i <= 11 ? 4 : 3), c1, c2, c3, e.coinPrice
            });
        }

        // 20 Act VI-VII Sub-Stage Maidens (10 in Act 6: 6-1S..6-19S, 10 in Act 7: 7-1S..7-19S | 19 Support + 1 Economy, all Female):
        struct SubMaidenDef {
            int stage; UnitType ut; const char* uName; const char* cName; const char* shName; const char* tag;
            int cost; float cd; float hp; float arm; float dmg; float atkSpd; float rng; float mv; float pierce; float splash; float slow;
            Color4 c1; Color4 c2; Color4 c3; const char* desc;
        };
        static const SubMaidenDef kSubMaidens[20] = {
            // Act 6 Sub-Stages (6-1S .. 6-19S) - 10 Support Maidens:
            { 101, UnitType::SubMaiden01, "Springwater Spirit Maiden",  "SPRING MAIDEN",  "SPRING", "[SPM]", 380, 15.0f, 2150.0f, 190.0f, 180.0f, 1.10f, 250.0f, 28.0f, 0.35f, 36.0f, 0.25f, Color4(0.35f,0.85f,0.92f), Color4(1.00f,0.92f,0.40f), Color4(0.18f,0.45f,0.65f), "Act 6 Sub-Stage (6-1S): Purifying spring healer restoring +420 HP & cleansing debuffs." },
            { 103, UnitType::SubMaiden02, "Sacred Herb Brewstress",     "HERB MAIDEN",    "HRBMDN", "[SHB]", 400, 15.5f, 2280.0f, 200.0f, 195.0f, 1.10f, 255.0f, 28.0f, 0.38f, 38.0f, 0.25f, Color4(0.38f,0.88f,0.52f), Color4(0.98f,0.88f,0.35f), Color4(0.20f,0.52f,0.30f), "Act 6 Sub-Stage (6-3S): Daoist herbalist splashing restorative mist (+380 HP & +35 Armor)." },
            { 105, UnitType::SubMaiden03, "Celestial Silk Weaver",      "SILK WEAVER",    "SLKWEV", "[CSW]", 420, 16.0f, 2400.0f, 210.0f, 210.0f, 1.05f, 260.0f, 27.0f, 0.40f, 40.0f, 0.30f, Color4(0.85f,0.78f,0.98f), Color4(1.00f,0.90f,0.45f), Color4(0.55f,0.35f,0.78f), "Act 6 Sub-Stage (6-5S): Cloud silk weaver projecting 30% damage mitigation barriers." },
            { 107, UnitType::SubMaiden04, "Chime Bell Shrine Priestess", "CHIME MAIDEN",   "CHIMED", "[CBS]", 440, 16.0f, 2520.0f, 220.0f, 220.0f, 1.05f, 265.0f, 28.0f, 0.42f, 42.0f, 0.20f, Color4(0.92f,0.85f,0.38f), Color4(1.00f,0.95f,0.55f), Color4(0.68f,0.50f,0.18f), "Act 6 Sub-Stage (6-7S): Resonant chime bell boosts squad Attack Speed +25% & removes stuns." },
            { 109, UnitType::SubMaiden05, "Moon Orchid Herbalist",      "ORCHID MAIDEN",  "ORCHID", "[MOH]", 460, 16.5f, 2650.0f, 230.0f, 235.0f, 1.00f, 270.0f, 27.0f, 0.45f, 44.0f, 0.25f, Color4(0.68f,0.92f,0.62f), Color4(0.92f,0.98f,0.45f), Color4(0.24f,0.58f,0.40f), "Act 6 Sub-Stage (6-9S): Soothing moon orchid aroma granting nearby allies +35 HP/s regen." },
            { 111, UnitType::SubMaiden06, "Taiji Wind Fan Maiden",      "FAN MAIDEN",     "FANMDN", "[TFM]", 480, 16.5f, 2780.0f, 240.0f, 250.0f, 1.00f, 275.0f, 30.0f, 0.48f, 45.0f, 0.40f, Color4(0.42f,0.82f,0.92f), Color4(0.98f,0.90f,0.32f), Color4(0.18f,0.48f,0.58f), "Act 6 Sub-Stage (6-11S): Fans auspicious Qi gusts deflecting arrows and pushing horde frontlines." },
            { 113, UnitType::SubMaiden07, "Auspicious Banner Maiden",   "BANNER MAIDEN",  "BANMDN", "[ABM]", 500, 17.0f, 2900.0f, 250.0f, 265.0f, 0.98f, 280.0f, 28.0f, 0.50f, 46.0f, 0.20f, Color4(0.98f,0.72f,0.28f), Color4(1.00f,0.92f,0.42f), Color4(0.72f,0.25f,0.14f), "Act 6 Sub-Stage (6-13S): Plants sacred victory banner granting nearby allies +40% Attack Damage." },
            { 115, UnitType::SubMaiden08, "Sacred Censer Cleanser",     "CENSER MAIDEN",  "CNSRMD", "[SCC]", 520, 17.0f, 3050.0f, 260.0f, 280.0f, 0.98f, 285.0f, 27.0f, 0.52f, 48.0f, 0.35f, Color4(0.78f,0.62f,0.92f), Color4(0.98f,0.85f,0.38f), Color4(0.48f,0.25f,0.65f), "Act 6 Sub-Stage (6-15S): Holy incense smoke silencing vampire blood magic in 180u radius." },
            { 117, UnitType::SubMaiden09, "Astral Dew Diviner",         "DEW DIVINER",    "DEWDIV", "[ADD]", 540, 17.5f, 3180.0f, 270.0f, 295.0f, 0.95f, 290.0f, 28.0f, 0.55f, 50.0f, 0.30f, Color4(0.38f,0.68f,0.98f), Color4(0.75f,0.95f,1.00f), Color4(0.18f,0.35f,0.75f), "Act 6 Sub-Stage (6-17S): Channels celestial morning dew accelerating ally skill cooldowns by 30%." },
            { 119, UnitType::SubMaiden10, "Phoenix Flute Maiden",       "FLUTE MAIDEN",   "FLTMDN", "[PFM]", 560, 17.5f, 3320.0f, 280.0f, 310.0f, 0.95f, 295.0f, 31.0f, 0.58f, 52.0f, 0.25f, Color4(0.98f,0.52f,0.40f), Color4(1.00f,0.85f,0.32f), Color4(0.68f,0.18f,0.22f), "Act 6 Sub-Stage (6-19S): Uplifting phoenix melody granting +40% squad movement speed & morale." },

            // Act 7 Sub-Stages (7-1S .. 7-19S) - 9 Support Maidens + 1 Economy Maiden:
            { 121, UnitType::SubMaiden11, "Bagua Talisman Maiden",      "TALISMAN MAID",  "TLSMDN", "[BTM]", 580, 18.0f, 3450.0f, 290.0f, 325.0f, 0.92f, 300.0f, 27.0f, 0.60f, 54.0f, 0.35f, Color4(0.95f,0.82f,0.32f), Color4(1.00f,0.95f,0.45f), Color4(0.65f,0.42f,0.14f), "Act 7 Sub-Stage (7-1S): Inscribes golden Daoist ward talismans reflecting 25% damage to foes." },
            { 123, UnitType::SubMaiden12, "Twilight Exorcist Nun",      "EXORCIST NUN",   "EXRNUN", "[TEN]", 600, 18.0f, 3600.0f, 300.0f, 340.0f, 0.92f, 305.0f, 28.0f, 0.62f, 55.0f, 0.30f, Color4(0.75f,0.78f,0.96f), Color4(0.98f,0.88f,0.35f), Color4(0.35f,0.38f,0.68f), "Act 7 Sub-Stage (7-3S): Radiates twilight exorcism rays blinding vampires & suppressing regen." },
            { 125, UnitType::SubMaiden13, "Sanguine Ward Priestess",    "WARD PRIESTSS",  "WRDPRS", "[SWP]", 620, 18.5f, 3750.0f, 310.0f, 355.0f, 0.90f, 310.0f, 27.0f, 0.65f, 56.0f, 0.25f, Color4(0.92f,0.38f,0.48f), Color4(1.00f,0.82f,0.35f), Color4(0.60f,0.15f,0.25f), "Act 7 Sub-Stage (7-5S): Erects crystalline cinnabar barrier absorbing up to 4,500 damage." },
            { 127, UnitType::SubMaiden14, "Nine Skies Harpist",         "CELEST HARP",    "CLTHRP", "[NSH]", 640, 18.5f, 3900.0f, 320.0f, 370.0f, 0.90f, 315.0f, 28.0f, 0.68f, 58.0f, 0.50f, Color4(0.62f,0.85f,0.98f), Color4(0.95f,0.90f,0.45f), Color4(0.28f,0.45f,0.78f), "Act 7 Sub-Stage (7-7S): Plucks ethereal harp chords imposing a 50% domain slow over 140u area." },
            { 129, UnitType::SubMaiden15, "Frost Jade Alchemist",       "FROST JADE",     "FRJADE", "[FJA]", 660, 19.0f, 4050.0f, 330.0f, 385.0f, 0.88f, 320.0f, 27.0f, 0.70f, 60.0f, 0.40f, Color4(0.42f,0.88f,0.92f), Color4(0.82f,0.98f,1.00f), Color4(0.20f,0.48f,0.62f), "Act 7 Sub-Stage (7-9S): Cryogenic elixir vials freezing enemies while granting frost shields." },
            { 131, UnitType::SubMaiden16, "Radiant Sun Lantern Virgin",  "LANTERN VIRGIN", "LNTVRG", "[RLV]", 680, 19.0f, 4200.0f, 340.0f, 400.0f, 0.88f, 325.0f, 28.0f, 0.72f, 62.0f, 0.30f, Color4(0.98f,0.88f,0.38f), Color4(1.00f,0.98f,0.60f), Color4(0.72f,0.48f,0.14f), "Act 7 Sub-Stage (7-11S): Hoists solar spirit lantern revealing stealth units and burning vampires." },
            { 133, UnitType::SubMaiden17, "Mirror Deflection Maiden",   "MIRROR MAIDEN",  "MIRMDN", "[MDM]", 700, 19.5f, 4350.0f, 350.0f, 415.0f, 0.85f, 330.0f, 27.0f, 0.75f, 64.0f, 0.35f, Color4(0.85f,0.88f,0.98f), Color4(0.65f,0.92f,1.00f), Color4(0.38f,0.42f,0.72f), "Act 7 Sub-Stage (7-13S): Celestial spirit mirror deflecting enemy spells and boosting spell armor." },
            { 135, UnitType::SubMaiden18, "Soul-Mending Shrine Maiden", "SOUL MENDER",    "SOULMD", "[SMS]", 720, 19.5f, 4500.0f, 360.0f, 430.0f, 0.85f, 335.0f, 28.0f, 0.78f, 65.0f, 0.25f, Color4(0.48f,0.95f,0.72f), Color4(0.92f,0.98f,0.52f), Color4(0.22f,0.62f,0.38f), "Act 7 Sub-Stage (7-15S): Soul rejuvenation pulse restoring +650 HP to the lowest ally." },
            { 137, UnitType::SubMaiden19, "Ancestral Bell Chanter",     "BELL CHANTER",   "BLCHNT", "[ABC]", 740, 20.0f, 4650.0f, 370.0f, 445.0f, 0.82f, 340.0f, 27.0f, 0.80f, 66.0f, 0.45f, Color4(0.88f,0.75f,0.45f), Color4(1.00f,0.90f,0.35f), Color4(0.55f,0.38f,0.18f), "Act 7 Sub-Stage (7-17S): Ancient temple bell disorients undead (1.5s stun) & grants +50 Armor." },
            // THE 1 ECONOMY SPECIALIST MAIDEN:
            { 139, UnitType::SubMaiden20, "Daoist Treasury Alchemist",  "TREASURE MAID",  "TRSMDN", "[CWA]", 760, 20.0f, 4800.0f, 380.0f, 260.0f, 0.85f, 345.0f, 28.0f, 0.40f, 40.0f, 0.20f, Color4(1.00f,0.85f,0.25f), Color4(1.00f,0.95f,0.55f), Color4(0.78f,0.52f,0.12f), "Act 7 Sub-Stage (7-19S | ECO): Celestial alchemy maiden transmuting +135G gold/12.5s + 25% drop aura." }
        };
        for (const auto& sm : kSubMaidens) {
            list.push_back({
                sm.stage, sm.ut, sm.uName, sm.cName, sm.shName, CardCategory::Support, sm.tag, sm.desc,
                sm.cost, sm.cd, sm.hp, sm.arm, sm.dmg, sm.atkSpd, sm.rng + 30.0f, sm.rng, sm.mv, sm.pierce, sm.splash, sm.slow,
                false, true, 3, sm.c1, sm.c2, sm.c3, 0, true, false
            });
        }

        return list;
    }();
    return kSpecs;
}

inline const ExtraTroopSpec* GetExtraTroopSpec(UnitType t) {
    static const std::array<const ExtraTroopSpec*, 768> kLut = []() {
        std::array<const ExtraTroopSpec*, 768> tbl{};
        for (const auto& sp : GetExtraTroopSpecs()) {
            int idx = static_cast<int>(sp.type);
            if (idx >= 0 && idx < 768 && tbl[idx] == nullptr) tbl[idx] = &sp;
        }
        return tbl;
    }();
    int idx = static_cast<int>(t);
    if (idx >= 0 && idx < 768) return kLut[idx];
    for (const auto& sp : GetExtraTroopSpecs()) {
        if (sp.type == t) return &sp;
    }
    return nullptr;
}

// =========================================================================
// WU VILLAGE 9-SKILL SYSTEM (5 ACTIVE + 4 PASSIVE | PRESTIGE RANK SS TO SSS)
// Zero external buffs allowed; each resident executes 9 distinct combat skills.
// =========================================================================
struct WuSkillKit {
    const char* rankBadge;
    std::string activeNames[5];
    std::string activeDescs[5];
    std::string passiveNames[4];
    std::string passiveDescs[4];
    float activeDmgMult[5];
    float activeRadius[5];
    float damageReduction;
    float thornsReflect;
    float bossBonusPct;
    float armorShredPerHit;
};

inline WuSkillKit GetWuSkillKit(UnitType t) {
    WuSkillKit kit{};
    int idx = static_cast<int>(t) - static_cast<int>(UnitType::StageTroop017); // 0..31
    idx = std::clamp(idx, 0, 31);
    const ExtraTroopSpec* sp = GetExtraTroopSpec(t);
    std::string baseTag = sp ? std::string(sp->shortName) : "WU";

    if (idx < 16) kit.rankBadge = "SS";
    else          kit.rankBadge = "SSS";

    float tierF = (float)idx / 31.0f; // 0.0 -> 1.0 across Act 6-1 .. 7-19
    kit.activeDmgMult[0] = 1.35f + tierF * 0.25f;
    kit.activeDmgMult[1] = 1.60f + tierF * 0.30f;
    kit.activeDmgMult[2] = 1.25f + tierF * 0.25f;
    kit.activeDmgMult[3] = 1.80f + tierF * 0.35f;
    kit.activeDmgMult[4] = 2.05f + tierF * 0.40f;

    kit.activeRadius[0] = 68.0f + tierF * 22.0f;
    kit.activeRadius[1] = 75.0f + tierF * 25.0f;
    kit.activeRadius[2] = 65.0f + tierF * 20.0f;
    kit.activeRadius[3] = 62.0f + tierF * 24.0f;
    kit.activeRadius[4] = 92.0f + tierF * 28.0f;

    kit.damageReduction  = 0.16f + tierF * 0.12f; // 16% -> 28%
    kit.thornsReflect    = 0.18f + tierF * 0.16f; // 18% -> 34%
    kit.bossBonusPct     = 0.18f + tierF * 0.17f; // +18% -> +35% vs Boss/Jiangshi
    kit.armorShredPerHit = 8.0f  + tierF * 10.0f; // -8 -> -18 Armor per hit

    static const char* kSigAct1[32] = {
        "Courtyard Fang Sweep", "Bamboo Gale Flurry", "Lane-Sweeping Broom Arc", "Scalding Qi Kettle Pour",
        "Jiangshi Dumbbell Slam", "Razor Dough Ribbon Whip", "Ancestral Gong Shockwave", "Eight-Trigram Thunder Palm",
        "Golden Talisman Fan-Volley", "Jade Steel Whirlwind", "Meteor Iron-Wok Flip", "Spirit Hoe Earth-Cleave",
        "Sky-Kite Dive Barrage", "Crimson Lantern Flash", "Ten-Ton Millwheel Toss", "Black-Iron Gate Halberd",
        "Starlight Knitting Rain", "Flying Silk Crescent", "Dragon-Pipe Qi Exhale", "Dawn Rooster Solar Crow",
        "Village-Gate Meteor Pitch", "Jade Cauldron Mist Burst", "Golden Bell Tectonic Strike", "Serene Teacup Splash",
        "Dragon-Well Boulder Heave", "Phoenix Twin-Bell Chime", "Celestial Tea Flood", "Yin-Yang Puppet Volley",
        "Myriad Bagua Sword Rain", "Sky-Lotus Seal Shower", "Heaven-Ink Brush Sweep", "Founding Ancestor Palm"
    };
    static const char* kSigAct2[32] = {
        "Bark of Terror (Slow+Knk)", "Iron-Pole Vault Smash", "Backyard Dust-Devil Push", "Ginger-Tea Steam Eruption",
        "Twin-Boulder Crater Crush", "Boiling Noodle Lash Snare", "Bronze Echo Concussion", "Yellow-Seal Stun Strike",
        "Paralyzing Paper Binding", "Twin-Fan Crimson Cross", "Wok-Dragon Flame Burst", "Deep-Furrow Armor Split",
        "High-Altitude Arrow Rain", "Purifying Soul Blaze", "Rolling Granite Stampede", "Gatekeeper Iron Cleave",
        "88%-Pierce Astral Needle", "Jade Ribbon Entangle", "Space-Rending Smoke Ring", "Crow of Extinction",
        "Twin Courtyard Crater", "Emerald Venom Detox", "Thunder-Drum Quake", "Calm Cup Sovereign Wave",
        "Chained Well-Stone Slam", "Curse-Breaking Resonance", "Dragon-Scale Tea Surge", "Bagua Star Array",
        "Sword-Flight Horizon Cut", "Lotus Domain Descent", "World-Sealing Ink Stroke", "Ngo Gia Taiji Finale"
    };
    static const char* kAct3Name[4] = { "Courtyard Recovery", "Vital Qi Breathing", "Sanctuary Elixir Mist", "Inner-Gate Endurance" };
    static const char* kAct4Name[4] = { "Armor-Sunder Fang", "Village Piercing Thrust", "Seal-Breaker Ray", "Patriarch Guard Crush" };
    static const char* kAct5Name[4] = { "Ngo Gia Horizon Burst", "Bagua Courtyard Nova", "Ancient Village Domain", "Grand Village Resonance" };

    int q = idx % 4;
    kit.activeNames[0] = kSigAct1[idx];
    kit.activeNames[1] = kSigAct2[idx];
    kit.activeNames[2] = kAct3Name[q];
    kit.activeNames[3] = kAct4Name[q];
    kit.activeNames[4] = kAct5Name[q];

    char b[160];
    std::snprintf(b, sizeof(b), "AoE cleave dealing %.2fx ATK across %.0fu radius.", kit.activeDmgMult[0], kit.activeRadius[0]);
    kit.activeDescs[0] = b;
    std::snprintf(b, sizeof(b), "Signature CC dealing %.2fx ATK (%.0fu) + Stun & Knockback.", kit.activeDmgMult[1], kit.activeRadius[1]);
    kit.activeDescs[1] = b;
    std::snprintf(b, sizeof(b), "Restores 8%% Max HP & blasts nearby enemies for %.2fx ATK.", kit.activeDmgMult[2]);
    kit.activeDescs[2] = b;
    std::snprintf(b, sizeof(b), "Ignores 85%% Armor (%.2fx ATK) & strips -30 enemy Armor.", kit.activeDmgMult[3]);
    kit.activeDescs[3] = b;
    std::snprintf(b, sizeof(b), "[%s Nova] Sweeps %.0fu radius for %.2fx ATK + 50%% Slow.", kit.rankBadge, kit.activeRadius[4], kit.activeDmgMult[4]);
    kit.activeDescs[4] = b;

    kit.passiveNames[0] = "Wu Village Iron Body";
    std::snprintf(b, sizeof(b), "Flat %.0f%% DMG reduction + 70%% blast resist (Immune to buffs).", kit.damageReduction * 100.0f);
    kit.passiveDescs[0] = b;

    kit.passiveNames[1] = "Bagua Counter-Thorns";
    std::snprintf(b, sizeof(b), "Reflects %.0f%% of incoming melee damage back at attackers.", kit.thornsReflect * 100.0f);
    kit.passiveDescs[1] = b;

    kit.passiveNames[2] = "Unshakable Village Will";
    kit.passiveDescs[2] = "Immune to Stun & Fear; regenerates 0.8% Max HP every second.";

    kit.passiveNames[3] = "Ngo Gia Qi Pressure";
    std::snprintf(b, sizeof(b), "Hits shred -%.0f Armor, slow 25%%, & deal +%.0f%% vs Boss/Jiangshi.", kit.armorShredPerHit, kit.bossBonusPct * 100.0f);
    kit.passiveDescs[3] = b;
    return kit;
}

// Single source of truth for per-unit Gold deploy cost (scaled by combat power & utility)
inline int GetUnitBaseGoldCost(UnitType t) {
    if (const ExtraTroopSpec* esp = GetExtraTroopSpec(t)) {
        return esp->cost;
    }
    if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
        return usp->goldCost;
    }
    switch (t) {
        case UnitType::Knight:              return 45;  // Default x3 = 135G
        case UnitType::Miner:               return 80;  // High continuous Gold economy
        case UnitType::Crossbowman:         return 125;
        case UnitType::HeavyKnight:         return 135; // Armored taunt frontline
        case UnitType::SupplyQuartermaster: return 140; // +75 HP rations & +18G/15s supply crates
        case UnitType::Bannerman:           return 145; // +50% speed + fear immunity
        case UnitType::BattleMedic:         return 155; // AoE healing flasks
        case UnitType::Halberdier:          return 155;
        case UnitType::Priest:              return 165; // Focused heal & undead smite
        case UnitType::GoldCaravan:         return 180; // Fast armored 180-ore Gold Caravan
        case UnitType::ShieldSmith:         return 185; // Armor buff + wall repair
        case UnitType::IceMage:             return 190; // Chill slow AoE control
        case UnitType::SupportThrower:      return 190; // Heal + 2.5s stun ampoule
        case UnitType::WarDrummer:          return 195; // +45% ATK & +35% speed aura
        case UnitType::Alchemist:           return 195; // Vapor heal + acid melt
        case UnitType::ExplosiveBarrel:     return 200; // 2,000 dmg 35m tactical keg
        case UnitType::Pyromancer:          return 210; // Naphtha AoE burn
        case UnitType::ArcaneAirship:       return 220; // Fast aerial mine-harvester (220G/trip)
        case UnitType::Assassin:            return 220; // High-crit executioner
        case UnitType::StandardBearer:      return 225; // +50% DMG & +25% SPD rally
        case UnitType::Shieldbreaker:       return 230; // Armor shred specialist
        case UnitType::Chaplain:            return 230; // Cleanse + holy bless
        case UnitType::Paladin:             return 250;
        case UnitType::SunCleric:           return 255;
        case UnitType::MountedKnight:       return 260;
        case UnitType::TreasuryMint:        return 260; // +40G/13.5s Mint + +35% Hauler Haste Aura
        case UnitType::TempestMage:         return 265;
        case UnitType::Cannonball:          return 275; // Heavy fortress artillery
        case UnitType::AegisKnight:         return 280; // 50% damage reduction dome
        case UnitType::SkyRider:            return 290; // Aerial unit
        case UnitType::SentinelWarden:      return 310; // Elite bastion frontline
        case UnitType::Ballista:            return 320; // Rapid piercing siege
        case UnitType::Valkyrie:            return 360; // Elite winged champion
        case UnitType::HeroEmpressXuanYu:   return 680; // 50k HP General + 3 Skills
        case UnitType::HeroLadyZephyr:      return 720;
        case UnitType::HeroCaptainLyra:     return 720;
        case UnitType::HeroSirGalahad:      return 750;
        case UnitType::HeroGrimIronbeard:   return 780;
        case UnitType::HeroLordDave:        return 850;
        case UnitType::HeroChronoTraveler:  return 1200;
        case UnitType::HeroYume:            return 660;
        case UnitType::AscendedKnight:      return ASCENDED_KNIGHT_GOLD_COST;
        case UnitType::ColossusCyclops:     return 10000;
        default:                            return IsOffBannerGeneral(t) ? 880 : 150;
    }
}

struct ExtraUndeadSpec {
    UnitType type;
    int minStage;
    const char* name;
    float maxHp;
    float armor;
    float damage;
    float attackSpeed;
    float visionRange;
    float attackRange;
    float moveSpeed;
    float scale;
    float lifestealRatio;
    float cleaveRadius;
    float splashRadius;
    float armorShred;
    bool isRanged;
    bool isMagic;
    bool isFlying;
    bool hasBlastResistance;
    bool appliesSlow;
    bool appliesBurn;
    bool explodesOnDeath;
    bool isMounted;
    int archetype; // 0=Infantry, 1=HeavyHulk, 2=RangedCrossbow/Mortar, 3=Mage/Wraith, 4=Beast/Flying, 5=Mounted, 6=HeadlessHorseman
    Color4 skinCol;
    Color4 armorCol;
    Color4 glowCol;
    bool isElite;
    bool isArmoredJuggernaut;
    int hypnoKind = 0;       // 0=None, 1=MindControl Betrayal, 2=Sleep Trance, 3=Reverse March, 4=Puppet Seal, 5=Armor Shatter Trance, 6=Phantasm Bleed
    float hypnoDuration = 0.0f;
    int hypnoVisual = 0;     // 0=Default, 1..8=Hypno Visual Archetypes, 9..14=Extra Boss Visuals
    bool isBossUnit = false; // True for BossUndead01..35 (excluded ZombieQueen)
    int tacticalRole = 0;    // 0=None, 1=Healer, 2=ATK/Spd Buff, 3=Armor Buff, 4=Evade, 5=DMG Resist, 6=Revive
    float evadeChance = 0.0f;
    float dmgResistRatio = 0.0f;
    int reviveCount = 0;
};

inline const std::vector<ExtraUndeadSpec>& GetExtraUndeadSpecs() {
    static const std::vector<ExtraUndeadSpec> kUndeadSpecs = []() {
        static const ExtraUndeadSpec kBaseUndead[] = {
        { UnitType::UndeadRisenMilitia,     2,  "Risen Peasant Militia",   175.0f,  12.0f,  16.0f, 1.35f, 185.0f,  20.0f, 24.0f, 0.96f, 0.00f,  0.0f,  0.0f,  0.0f, false, false, false, false, false, false, false, false, 0, Color4(0.45f,0.52f,0.40f), Color4(0.32f,0.26f,0.20f), Color4(0.55f,0.92f,0.35f), false, false },
        { UnitType::UndeadPlagueRat,        3,  "Carrion Plague Hound",    210.0f,  10.0f,  24.0f, 1.00f, 220.0f,  20.0f, 41.0f, 0.85f, 0.08f,  0.0f,  0.0f,  8.0f, false, false, false, false, false, false, false, false, 4, Color4(0.36f,0.44f,0.30f), Color4(0.24f,0.28f,0.18f), Color4(0.42f,0.96f,0.28f), false, false },
        { UnitType::UndeadBoneShielder,     4,  "Cursed Bone Shielder",    620.0f, 125.0f,  22.0f, 1.85f, 180.0f,  21.0f, 17.0f, 1.08f, 0.00f,  0.0f,  0.0f,  0.0f, false, false, false, false, false, false, false, false, 1, Color4(0.76f,0.74f,0.66f), Color4(0.38f,0.34f,0.32f), Color4(0.35f,0.88f,0.95f), false, false },
        { UnitType::UndeadCrazedGhoul,      5,  "Frenzied Razor Ghoul",    265.0f,  15.0f,  34.0f, 0.90f, 220.0f,  20.0f, 38.0f, 0.95f, 0.12f,  0.0f,  0.0f,  0.0f, false, false, false, false, false, false, false, false, 0, Color4(0.52f,0.32f,0.30f), Color4(0.25f,0.16f,0.16f), Color4(0.98f,0.24f,0.24f), false, false },
        { UnitType::UndeadBlightBomber,     6,  "Blight Pox Carrier",      310.0f,  20.0f,  28.0f, 1.60f, 190.0f,  21.0f, 27.0f, 1.05f, 0.00f,  0.0f, 55.0f,  0.0f, false, false, false, false, false, false, true,  false, 1, Color4(0.38f,0.58f,0.26f), Color4(0.32f,0.45f,0.18f), Color4(0.65f,1.00f,0.20f), false, false },
        { UnitType::UndeadGraveDigger,      7,  "Crypt Spademan",          420.0f,  45.0f,  42.0f, 1.50f, 195.0f,  23.0f, 22.0f, 1.04f, 0.00f,  0.0f,  0.0f, 14.0f, false, false, false, false, false, false, false, false, 0, Color4(0.48f,0.50f,0.44f), Color4(0.30f,0.24f,0.18f), Color4(0.85f,0.72f,0.25f), false, false },
        { UnitType::UndeadCryptHound,       8,  "Abyssal Crypt Hellhound", 290.0f,  22.0f,  40.0f, 1.05f, 250.0f,  22.0f, 45.0f, 0.92f, 0.00f,  0.0f,  0.0f,  0.0f, false, false, false, false, false, true,  false, false, 4, Color4(0.22f,0.14f,0.14f), Color4(0.45f,0.16f,0.12f), Color4(1.00f,0.42f,0.12f), false, false },
        { UnitType::UndeadSkeletalPikeman,  9,  "Rusted Bone Halberdier",  490.0f,  58.0f,  46.0f, 1.45f, 200.0f,  38.0f, 23.0f, 1.02f, 0.00f,  0.0f,  0.0f, 10.0f, false, false, false, false, false, false, false, false, 0, Color4(0.78f,0.76f,0.68f), Color4(0.42f,0.30f,0.24f), Color4(0.95f,0.45f,0.22f), false, false },
        { UnitType::UndeadRottingJuggernaut,11, "Putrid Flesh Juggernaut", 1950.0f,145.0f,  84.0f, 2.15f, 190.0f,  26.0f, 14.5f, 1.38f, 0.00f, 34.0f,  0.0f,  0.0f, false, false, false, true,  false, false, false, false, 1, Color4(0.42f,0.50f,0.34f), Color4(0.26f,0.28f,0.22f), Color4(0.48f,0.95f,0.30f), false, false },
        { UnitType::UndeadFrostWight,       12, "Glacial Ice Wight",       560.0f,  60.0f,  52.0f, 1.50f, 210.0f,  24.0f, 26.0f, 1.04f, 0.00f,  0.0f,  0.0f,  0.0f, false, false, false, false, true,  false, false, false, 0, Color4(0.55f,0.78f,0.92f), Color4(0.22f,0.38f,0.56f), Color4(0.38f,0.92f,1.00f), false, false },
        { UnitType::UndeadEmberSkeleton,    13, "Hellfire Cinder Guard",   540.0f,  55.0f,  60.0f, 1.40f, 200.0f,  24.0f, 28.0f, 1.02f, 0.00f,  0.0f,  0.0f,  0.0f, false, false, false, false, false, true,  false, false, 0, Color4(0.32f,0.22f,0.20f), Color4(0.58f,0.22f,0.14f), Color4(1.00f,0.48f,0.14f), false, false },
        { UnitType::UndeadShadowStalker,    14, "Umbral Veil Stalker",     430.0f,  35.0f,  78.0f, 1.15f, 235.0f,  22.0f, 39.0f, 0.98f, 0.15f,  0.0f,  0.0f, 15.0f, false, false, false, false, false, false, false, false, 0, Color4(0.22f,0.20f,0.28f), Color4(0.14f,0.12f,0.20f), Color4(0.75f,0.35f,0.98f), false, false },
        { UnitType::UndeadCrossbowWraith,   15, "Phantom Arbalest",        380.0f,  30.0f,  64.0f, 1.80f, 275.0f, 235.0f, 22.0f, 1.00f, 0.00f,  0.0f,  0.0f,  0.0f, true,  false, false, false, false, false, false, false, 2, Color4(0.58f,0.68f,0.75f), Color4(0.24f,0.28f,0.36f), Color4(0.35f,0.95f,0.88f), false, false },
        { UnitType::UndeadPyrePyromancer,   16, "Ashen Pyre Cultist",      460.0f,  38.0f,  72.0f, 2.25f, 275.0f, 220.0f, 19.0f, 1.02f, 0.00f,  0.0f, 28.0f,  0.0f, true,  true,  false, false, false, true,  false, false, 3, Color4(0.45f,0.32f,0.28f), Color4(0.48f,0.16f,0.12f), Color4(1.00f,0.45f,0.10f), false, false },
        { UnitType::UndeadBansheeWailer,    17, "Wailing Nether Banshee",  510.0f,  42.0f,  68.0f, 2.00f, 270.0f, 200.0f, 24.0f, 1.04f, 0.10f,  0.0f, 24.0f,  0.0f, true,  true,  false, false, true,  false, false, false, 3, Color4(0.62f,0.78f,0.85f), Color4(0.26f,0.40f,0.52f), Color4(0.42f,0.95f,1.00f), false, false },
        { UnitType::UndeadPlagueDoctor,     18, "Pestilence Apothecary",   580.0f,  52.0f,  62.0f, 2.15f, 265.0f, 210.0f, 20.0f, 1.02f, 0.00f,  0.0f, 34.0f, 18.0f, true,  true,  false, false, true,  false, false, false, 3, Color4(0.42f,0.50f,0.42f), Color4(0.18f,0.26f,0.18f), Color4(0.45f,1.00f,0.32f), false, false },
        { UnitType::UndeadStoneGargoyle,    19, "Obsidian Stone Gargoyle", 890.0f, 140.0f,  68.0f, 1.60f, 250.0f,  26.0f, 34.0f, 1.10f, 0.00f,  0.0f,  0.0f,  0.0f, false, false, true,  true,  false, false, false, false, 4, Color4(0.32f,0.34f,0.38f), Color4(0.22f,0.22f,0.26f), Color4(0.92f,0.38f,0.24f), false, false },
        { UnitType::UndeadDreadMummy,       21, "Cursed Pharaoh Mummy",    1450.0f,120.0f,  76.0f, 1.75f, 205.0f,  25.0f, 19.0f, 1.15f, 0.12f,  0.0f,  0.0f, 12.0f, false, false, false, true,  true,  false, false, false, 1, Color4(0.76f,0.70f,0.52f), Color4(0.72f,0.58f,0.22f), Color4(0.95f,0.80f,0.22f), false, false },
        { UnitType::UndeadBloodGhast,       23, "Sanguine Flesh Ghast",    720.0f,  55.0f,  86.0f, 1.15f, 230.0f,  23.0f, 36.0f, 1.05f, 0.35f,  0.0f,  0.0f,  0.0f, false, false, false, false, false, false, false, false, 0, Color4(0.58f,0.18f,0.20f), Color4(0.32f,0.10f,0.12f), Color4(1.00f,0.16f,0.24f), false, false },
        { UnitType::UndeadDoomSlinger,      25, "Nether Mortar Bombard",   680.0f,  65.0f, 115.0f, 2.85f, 320.0f, 295.0f, 15.0f, 1.12f, 0.00f,  0.0f, 44.0f,  0.0f, true,  true,  false, false, false, true,  false, false, 2, Color4(0.45f,0.44f,0.48f), Color4(0.26f,0.24f,0.28f), Color4(1.00f,0.56f,0.18f), false, false },
        { UnitType::UndeadLichAcolyte,      27, "Frost-Lich Conjurer",     740.0f,  70.0f,  94.0f, 2.05f, 290.0f, 240.0f, 19.0f, 1.06f, 0.00f,  0.0f, 26.0f,  0.0f, true,  true,  false, false, true,  false, false, false, 3, Color4(0.62f,0.74f,0.88f), Color4(0.20f,0.24f,0.44f), Color4(0.38f,0.88f,1.00f), false, false },
        { UnitType::UndeadIronExecutioner,  29, "Black-Iron Headsman",     1680.0f,165.0f, 140.0f, 1.95f, 215.0f,  28.0f, 21.0f, 1.24f, 0.00f, 36.0f,  0.0f, 20.0f, false, false, false, true,  false, false, false, false, 1, Color4(0.42f,0.40f,0.42f), Color4(0.18f,0.18f,0.22f), Color4(0.95f,0.25f,0.20f), false, false },
        { UnitType::UndeadSpectralRider,    32, "Spectral Ghost Lancer",   1250.0f,110.0f,  98.0f, 1.45f, 250.0f,  28.0f, 41.0f, 1.10f, 0.00f,  0.0f,  0.0f, 18.0f, false, false, false, false, true,  false, false, true,  5, Color4(0.55f,0.82f,0.92f), Color4(0.22f,0.34f,0.48f), Color4(0.35f,0.95f,1.00f), true,  false },
        { UnitType::UndeadBoneDragonet,     35, "Winged Bone Wyvern",      1180.0f,120.0f,  96.0f, 1.75f, 275.0f, 190.0f, 36.0f, 1.18f, 0.00f,  0.0f, 30.0f,  0.0f, true,  true,  true,  false, false, true,  false, false, 4, Color4(0.78f,0.74f,0.62f), Color4(0.36f,0.28f,0.24f), Color4(0.52f,0.98f,0.38f), true,  false },
        { UnitType::UndeadVoidHarbinger,    38, "Void Rift Harbinger",     960.0f,  85.0f, 122.0f, 2.20f, 300.0f, 250.0f, 19.0f, 1.10f, 0.15f,  0.0f, 36.0f, 15.0f, true,  true,  false, false, false, false, false, false, 3, Color4(0.40f,0.30f,0.52f), Color4(0.18f,0.12f,0.30f), Color4(0.84f,0.30f,1.00f), true,  false },
        { UnitType::UndeadObsidianKnight,   42, "Obsidian Death Knight",   2150.0f,215.0f, 125.0f, 1.50f, 225.0f,  26.0f, 25.0f, 1.20f, 0.18f, 28.0f,  0.0f,  0.0f, false, false, false, true,  false, false, false, false, 1, Color4(0.24f,0.24f,0.30f), Color4(0.14f,0.14f,0.18f), Color4(0.95f,0.30f,0.82f), true,  false },
        { UnitType::UndeadAbominationHulk,  46, "Twin-Arm Abomination",    3100.0f,140.0f, 155.0f, 2.10f, 210.0f,  32.0f, 17.5f, 1.48f, 0.10f, 48.0f,  0.0f,  0.0f, false, false, false, true,  false, false, false, false, 1, Color4(0.48f,0.52f,0.36f), Color4(0.30f,0.24f,0.20f), Color4(0.75f,0.98f,0.22f), true,  false },
        { UnitType::UndeadPhantomLancer,    52, "Ether Mist Chevalier",    1620.0f,135.0f, 132.0f, 1.35f, 255.0f,  30.0f, 43.0f, 1.14f, 0.10f, 32.0f,  0.0f, 15.0f, false, false, false, false, true,  false, false, true,  5, Color4(0.48f,0.72f,0.88f), Color4(0.20f,0.26f,0.42f), Color4(0.40f,0.92f,1.00f), true,  false },
        { UnitType::UndeadNetherArchlich,    58, "High Nether Archlich",    1540.0f,115.0f, 148.0f, 1.95f, 315.0f, 265.0f, 20.0f, 1.18f, 0.20f,  0.0f, 40.0f, 20.0f, true,  true,  false, true,  true,  false, false, false, 3, Color4(0.68f,0.76f,0.82f), Color4(0.22f,0.16f,0.36f), Color4(0.45f,1.00f,0.78f), true,  false },
        { UnitType::UndeadHeadlessHorseman, 12, "Headless Horseman",       2600.0f,190.0f, 145.0f, 1.20f, 285.0f,  30.0f, 48.0f, 1.24f, 0.22f, 46.0f,  0.0f, 25.0f, false, false, false, true,  false, true,  false, true,  6, Color4(0.18f,0.16f,0.22f), Color4(0.34f,0.10f,0.14f), Color4(0.38f,1.00f,0.45f), true,  false },

        // 15 ELITE UNDEAD VARIANTS (Introduced after Stage 1-10 -> Stage 1-11+; Core Pool from Act 2+)
        { UnitType::UndeadEliteVanguard,     11, "Elite Bone Vanguard",      920.0f, 160.0f,  72.0f, 1.25f, 235.0f,  26.0f, 39.0f, 1.10f, 0.08f, 26.0f,  0.0f,  8.0f, false, false, false, true,  false, false, false, false, 0, Color4(0.76f,0.74f,0.68f), Color4(0.42f,0.16f,0.20f), Color4(1.00f,0.78f,0.24f), true,  false },
        { UnitType::UndeadEliteReaper,       11, "Elite Scythe Reaper",      840.0f, 120.0f,  95.0f, 1.15f, 250.0f,  30.0f, 42.0f, 1.12f, 0.20f, 38.0f,  0.0f, 18.0f, false, false, false, false, false, false, false, false, 0, Color4(0.28f,0.26f,0.32f), Color4(0.16f,0.14f,0.22f), Color4(0.95f,0.22f,0.42f), true,  false },
        { UnitType::UndeadEliteCrossbow,     11, "Elite Doom Marksman",      680.0f,  85.0f,  92.0f, 1.55f, 290.0f, 255.0f, 34.0f, 1.08f, 0.00f,  0.0f,  0.0f, 12.0f, true,  false, false, false, false, false, false, false, 2, Color4(0.70f,0.72f,0.74f), Color4(0.24f,0.20f,0.30f), Color4(1.00f,0.38f,0.18f), true,  false },
        { UnitType::UndeadElitePyromancer,   11, "Elite Hellfire Warlock",   760.0f,  95.0f, 102.0f, 1.85f, 285.0f, 235.0f, 32.0f, 1.10f, 0.00f,  0.0f, 34.0f,  0.0f, true,  true,  false, false, false, true,  false, false, 3, Color4(0.48f,0.28f,0.26f), Color4(0.54f,0.14f,0.12f), Color4(1.00f,0.52f,0.10f), true,  false },
        { UnitType::UndeadEliteFrostblade,   11, "Elite Permafrost Duelist", 880.0f, 130.0f,  82.0f, 1.10f, 240.0f,  25.0f, 44.0f, 1.08f, 0.00f, 26.0f,  0.0f,  0.0f, false, false, false, false, true,  false, false, false, 0, Color4(0.58f,0.82f,0.96f), Color4(0.20f,0.38f,0.58f), Color4(0.32f,0.94f,1.00f), true,  false },
        { UnitType::UndeadEliteBerserker,    11, "Elite Bloodfiend Cleaver", 980.0f, 110.0f, 108.0f, 0.95f, 245.0f,  25.0f, 45.0f, 1.12f, 0.25f, 32.0f,  0.0f,  0.0f, false, false, false, false, false, true,  false, false, 0, Color4(0.56f,0.22f,0.22f), Color4(0.34f,0.12f,0.12f), Color4(1.00f,0.20f,0.20f), true,  false },
        { UnitType::UndeadEliteCavalier,     11, "Elite Dread Outrider",    1380.0f, 175.0f, 104.0f, 1.30f, 270.0f,  29.0f, 47.0f, 1.16f, 0.12f, 30.0f,  0.0f, 14.0f, false, false, false, true,  false, false, false, true,  5, Color4(0.32f,0.28f,0.34f), Color4(0.24f,0.18f,0.26f), Color4(0.95f,0.45f,0.18f), true,  false },
        { UnitType::UndeadEliteGargoyle,     11, "Elite Obsidian Gargoyle", 1120.0f, 165.0f,  88.0f, 1.40f, 265.0f,  28.0f, 41.0f, 1.16f, 0.00f,  0.0f,  0.0f,  0.0f, false, false, true,  true,  false, false, false, false, 4, Color4(0.30f,0.32f,0.38f), Color4(0.18f,0.18f,0.24f), Color4(1.00f,0.35f,0.28f), true,  false },
        { UnitType::UndeadEliteNecroPriest,   11, "Elite Plague Hierophant",  820.0f, 105.0f,  90.0f, 1.85f, 285.0f, 240.0f, 32.0f, 1.10f, 0.12f,  0.0f, 38.0f, 22.0f, true,  true,  false, false, true,  false, false, false, 3, Color4(0.46f,0.56f,0.44f), Color4(0.22f,0.30f,0.22f), Color4(0.48f,1.00f,0.34f), true,  false },
        { UnitType::UndeadEliteShadowAssassin,11,"Elite Nightblade Wraith",  740.0f,  90.0f, 118.0f, 0.88f, 265.0f,  24.0f, 50.0f, 1.06f, 0.20f,  0.0f,  0.0f, 20.0f, false, false, false, false, false, false, false, false, 0, Color4(0.18f,0.16f,0.26f), Color4(0.12f,0.10f,0.18f), Color4(0.82f,0.28f,1.00f), true,  false },
        { UnitType::UndeadEliteShieldWall,   11, "Elite Crypt Phalanx",     1420.0f, 240.0f,  74.0f, 1.40f, 220.0f,  34.0f, 33.0f, 1.15f, 0.00f,  0.0f,  0.0f, 10.0f, false, false, false, true,  false, false, false, false, 1, Color4(0.76f,0.74f,0.68f), Color4(0.28f,0.26f,0.32f), Color4(0.42f,0.88f,1.00f), true,  false },
        { UnitType::UndeadEliteStormWraith,  11, "Elite Tempest Banshee",   790.0f,  95.0f,  96.0f, 1.75f, 290.0f, 225.0f, 37.0f, 1.10f, 0.15f,  0.0f, 30.0f,  0.0f, true,  true,  false, false, true,  false, false, false, 3, Color4(0.56f,0.78f,0.92f), Color4(0.22f,0.32f,0.48f), Color4(0.42f,0.95f,1.00f), true,  false },
        { UnitType::UndeadEliteHellhound,    11, "Elite Cerberus Direhound", 660.0f,  85.0f,  84.0f, 0.90f, 275.0f,  23.0f, 52.0f, 1.04f, 0.12f,  0.0f,  0.0f, 14.0f, false, false, false, false, false, true,  false, false, 4, Color4(0.24f,0.14f,0.16f), Color4(0.54f,0.16f,0.12f), Color4(1.00f,0.45f,0.12f), true,  false },
        { UnitType::UndeadEliteMortar,       11, "Elite Nether Bombardier", 860.0f, 115.0f, 128.0f, 2.25f, 325.0f, 290.0f, 30.0f, 1.14f, 0.00f,  0.0f, 46.0f,  0.0f, true,  true,  false, true,  false, true,  false, false, 2, Color4(0.46f,0.44f,0.50f), Color4(0.26f,0.22f,0.28f), Color4(1.00f,0.62f,0.16f), true,  false },
        { UnitType::UndeadEliteTempestKnight,11, "Elite Abyssal Champion",  1560.0f, 210.0f, 114.0f, 1.32f, 240.0f,  28.0f, 40.0f, 1.18f, 0.16f, 34.0f,  0.0f, 15.0f, false, false, false, true,  false, true,  false, false, 1, Color4(0.28f,0.26f,0.34f), Color4(0.20f,0.16f,0.26f), Color4(0.98f,0.26f,0.68f), true,  false },

        // 3 HEAVY-ARMORED NON-BOSS JUGGERNAUTS (5,000 HP / 2,000 ARMOR: 3/stage in Act 2, 10/stage in Act 3, 25/stage in Act 4)
        { UnitType::UndeadIroncladColossus,  21, "Adamantine Bone Colossus", 5000.0f, 2000.0f, 125.0f, 2.05f, 230.0f, 30.0f, 34.0f, 1.46f, 0.00f, 38.0f, 0.0f, 12.0f, false, false, false, true, false, false, false, false, 1, Color4(0.62f,0.64f,0.68f), Color4(0.26f,0.28f,0.34f), Color4(0.95f,0.75f,0.24f), true, true },
        { UnitType::UndeadDreadBastion,      21, "Obsidian Siege Bastion",   5000.0f, 2000.0f, 118.0f, 1.95f, 230.0f, 30.0f, 35.0f, 1.44f, 0.00f, 32.0f, 0.0f, 22.0f, false, false, false, true, true,  false, false, false, 1, Color4(0.32f,0.34f,0.40f), Color4(0.16f,0.18f,0.24f), Color4(0.36f,0.90f,1.00f), true, true },
        { UnitType::UndeadAbyssalBulwark,    21, "Abyssal Dreadnought",      5000.0f, 2000.0f, 138.0f, 2.00f, 235.0f, 32.0f, 36.0f, 1.48f, 0.12f, 42.0f, 0.0f, 16.0f, false, false, false, true, false, true,  false, false, 1, Color4(0.42f,0.22f,0.24f), Color4(0.22f,0.12f,0.16f), Color4(1.00f,0.36f,0.16f), true, true },

        // 9 CANONICAL EAST ASIAN FOLKLORE JIANGSHI RANKS (Baijiang -> Hanba Drought Sovereign, Acts VI+)
        { UnitType::UndeadWuWeakestJiangshi,   101, "Baijiang (White Jiangshi)",    7200.0f,  380.0f, 260.0f, 1.00f, 275.0f,  28.0f, 48.0f, 1.22f, 0.15f, 30.0f,  0.0f,  8.0f, false, false, false, false, false, false, false, false,  7, Color4(0.84f,0.88f,0.92f), Color4(0.18f,0.22f,0.38f), Color4(0.98f,0.88f,0.28f), true, false },
        { UnitType::UndeadWuBroomHusk,         101, "Lyujiang (Green Plague)",      8800.0f,  460.0f, 305.0f, 1.05f, 270.0f,  30.0f, 44.0f, 1.26f, 0.16f, 36.0f, 85.0f, 14.0f, false, false, false, false, false, false, true,  false, 10, Color4(0.52f,0.78f,0.48f), Color4(0.18f,0.30f,0.20f), Color4(0.38f,1.00f,0.44f), true, false },
        { UnitType::UndeadWuIronChainJiangshi, 101, "Heijiang (Black Shackler)",   12200.0f,  720.0f, 355.0f, 1.18f, 270.0f,  32.0f, 39.0f, 1.34f, 0.20f, 44.0f,  0.0f, 18.0f, false, false, false, true,  true,  false, false, false,  9, Color4(0.30f,0.32f,0.38f), Color4(0.12f,0.12f,0.16f), Color4(0.45f,0.86f,1.00f), true, false },
        { UnitType::UndeadWuHerbalistZombie,   101, "Maojiang (Furred Berserker)", 13800.0f,  580.0f, 425.0f, 0.96f, 285.0f,  34.0f, 48.0f, 1.32f, 0.25f, 42.0f,  0.0f, 20.0f, false, false, false, true,  false, false, false, false, 11, Color4(0.54f,0.24f,0.24f), Color4(0.24f,0.12f,0.14f), Color4(1.00f,0.28f,0.24f), true, false },
        { UnitType::UndeadWuBoulderJiangshi,   101, "Tongjia (Bronze Bell)",       17500.0f, 1100.0f, 460.0f, 1.35f, 275.0f,  36.0f, 34.0f, 1.44f, 0.18f, 56.0f,  0.0f, 26.0f, false, false, false, true,  false, false, false, false,  8, Color4(0.76f,0.54f,0.26f), Color4(0.36f,0.26f,0.14f), Color4(1.00f,0.74f,0.22f), true, false },
        { UnitType::UndeadWuRogueCultivator,   101, "Yinjia (Silver Bagua)",       19500.0f,  980.0f, 510.0f, 1.12f, 345.0f, 255.0f, 40.0f, 1.38f, 0.28f,  0.0f, 54.0f, 28.0f, true,  true,  false, true,  true,  false, false, false, 13, Color4(0.80f,0.86f,0.92f), Color4(0.24f,0.32f,0.48f), Color4(0.42f,0.96f,1.00f), true, false },
        { UnitType::UndeadWuStoneMillBrute,    101, "Jinjia (Golden Marshal)",     27500.0f, 1280.0f, 610.0f, 1.28f, 285.0f,  38.0f, 34.0f, 1.54f, 0.25f, 64.0f,  0.0f, 35.0f, false, false, false, true,  false, false, false, false, 12, Color4(0.96f,0.78f,0.24f), Color4(0.48f,0.30f,0.10f), Color4(1.00f,0.88f,0.28f), true, false },
        { UnitType::UndeadWuLanternSpecter,    101, "Feijiang (Flying Ghost)",     22500.0f,  900.0f, 560.0f, 1.00f, 350.0f, 230.0f, 52.0f, 1.38f, 0.35f,  0.0f, 54.0f, 24.0f, true,  true,  true,  true,  true,  false, false, false, 14, Color4(0.38f,0.72f,0.76f), Color4(0.14f,0.22f,0.32f), Color4(0.38f,1.00f,0.88f), true, false },
        { UnitType::UndeadWuAncestralGeneral,  101, "Hanba (Drought Sovereign)",   38000.0f, 1450.0f, 780.0f, 1.15f, 305.0f,  44.0f, 40.0f, 1.66f, 0.40f, 74.0f, 110.0f, 45.0f, false, false, false, true,  false, true,  false, false, 15, Color4(0.74f,0.26f,0.20f), Color4(0.86f,0.58f,0.16f), Color4(1.00f,0.42f,0.12f), true, false },
        };
        std::vector<ExtraUndeadSpec> list(std::begin(kBaseUndead), std::end(kBaseUndead));

        // 45 ACT VI+ HIGH-TIER UNDEAD VARIANTS (UndeadAct6_01 .. UndeadAct6_45, all spawning from Stage 6-1 [101]+)
        static std::string sAct6Names[45];
        static const char* kU6Domains[5] = { "Nether-Crypt", "Ash-Catacomb", "Frost-Barrow", "Plague-Charnel", "Eclipse-Tomb" };
        static const char* kU6Roles[9] = {
            "Dread Huskarl", "Bone-Glaive Reaver", "Abyssal Crossbowman", "Shadow Hex-Binder",
            "Iron-Sepulcher Hulk", "Rotting Hound", "Spectral Wyvern", "Nightmare Outrider", "Arch-Necromancer"
        };
        static const int kU6Arch[9]       = { 0, 0, 2, 3, 1, 4, 4, 5, 3 };
        static const bool kU6Ranged[9]    = { false, false, true, true, false, false, true, false, true };
        static const bool kU6Magic[9]     = { false, false, false, true, false, false, false, false, true };
        static const bool kU6Flying[9]    = { false, false, false, false, false, false, true, false, false };
        static const bool kU6Mounted[9]   = { false, false, false, false, false, false, false, true, false };
        static const Color4 kU6Prim[5] = {
            Color4(0.56f, 0.58f, 0.64f), Color4(0.44f, 0.36f, 0.38f), Color4(0.56f, 0.74f, 0.86f),
            Color4(0.46f, 0.56f, 0.42f), Color4(0.32f, 0.28f, 0.42f)
        };
        static const Color4 kU6Sec[5] = {
            Color4(0.20f, 0.16f, 0.26f), Color4(0.28f, 0.14f, 0.14f), Color4(0.18f, 0.28f, 0.44f),
            Color4(0.20f, 0.30f, 0.18f), Color4(0.16f, 0.12f, 0.26f)
        };
        static const Color4 kU6Glow[5] = {
            Color4(0.92f, 0.26f, 0.48f), Color4(1.00f, 0.48f, 0.16f), Color4(0.36f, 0.92f, 1.00f),
            Color4(0.52f, 1.00f, 0.32f), Color4(0.84f, 0.34f, 1.00f)
        };

        for (int i = 0; i < 45; i++) {
            int dom = i / 9;       // 0..4
            int rol = i % 9;       // 0..8
            float p = (float)i / 44.0f;
            sAct6Names[i] = std::string(kU6Domains[dom]) + " " + kU6Roles[rol];
            UnitType ut = static_cast<UnitType>(static_cast<int>(UnitType::UndeadAct6_01) + i);
            int minSt = 101 + (i % 9) * 2; // 101..117 -> all Act 6+!
            float hp  = (kU6Arch[rol] == 1 ? 3400.0f : (kU6Mounted[rol] ? 2750.0f : 1950.0f)) + p * 2200.0f;
            float arm = (kU6Arch[rol] == 1 ? 360.0f : 185.0f) + p * 220.0f;
            float dmg = 145.0f + p * 125.0f;
            float cd  = (rol == 5) ? 0.92f : (kU6Ranged[rol] ? 1.55f : 1.25f);
            float vis = kU6Ranged[rol] ? 335.0f : 255.0f;
            float rng = kU6Ranged[rol] ? (220.0f + p * 60.0f) : (kU6Mounted[rol] ? 32.0f : 27.0f);
            float mv  = kU6Mounted[rol] ? 46.0f : (rol == 5 ? 52.0f : (kU6Flying[rol] ? 40.0f : (kU6Arch[rol] == 1 ? 29.0f : 36.0f)));
            float sc  = (kU6Arch[rol] == 1) ? 1.42f : (kU6Mounted[rol] ? 1.24f : 1.16f + p * 0.14f);
            float life = (dom == 0 || dom == 4) ? 0.18f : 0.08f;
            float clv = (!kU6Ranged[rol] && (rol == 0 || rol == 1 || rol == 4 || rol == 7)) ? 34.0f : 0.0f;
            float spl = (kU6Magic[rol] || rol == 6) ? 36.0f : 0.0f;
            float shr = (rol == 0 || rol == 4 || dom == 3) ? (12.0f + p * 14.0f) : 0.0f;
            list.push_back({
                ut, minSt, sAct6Names[i].c_str(),
                hp, arm, dmg, cd, vis, rng, mv, sc, life, clv, spl, shr,
                kU6Ranged[rol], kU6Magic[rol], kU6Flying[rol],
                (kU6Arch[rol] == 1 || rol == 0), (dom == 2), (dom == 1), (dom == 3 && rol == 4),
                kU6Mounted[rol], kU6Arch[rol], kU6Prim[dom], kU6Sec[dom], kU6Glow[dom], true, false
            });
        }
        // 55 Hypnotic Undead Variants (UndeadHypno01..55: 11 Necro-Covens x 5 Hypnotic Roles across 6 Hypnosis Mechanics & 8 Visual Models):
        static std::string sHypUndeadNames[55];
        static const char* kUHypCovens[11] = {
            "Mesmer", "Dream-Eater", "Siren-Bell", "Puppet-Hex", "Pendulum", "Phantom-Mist",
            "Soul-Lure", "Mirror-Eye", "Obsidian-Trance", "Void-Chant", "Cursed-Censer"
        };
        static const char* kUHypRoles[5] = {
            "Jiangshi Chanter", "Pendulum Lich", "Bone-Flute Piper", "Mirror Wraith", "Puppeteer Knight"
        };
        static const int   kUHypArch[5]   = { 7, 3, 2, 3, 1 }; // 7=Jiangshi base or humanoid/mage/ranged/heavy
        static const bool  kUHypRng[5]    = { false, true, true, true, false };
        static const bool  kUHypMag[5]    = { false, true, false, true, false };
        static const bool  kUHypFly[5]    = { false, false, false, true, false };
        static const Color4 kUHypPrim[11] = {
            Color4(0.32f,0.14f,0.44f), Color4(0.18f,0.22f,0.42f), Color4(0.38f,0.26f,0.14f), Color4(0.24f,0.12f,0.30f),
            Color4(0.20f,0.34f,0.36f), Color4(0.30f,0.30f,0.38f), Color4(0.14f,0.28f,0.24f), Color4(0.36f,0.16f,0.38f),
            Color4(0.16f,0.16f,0.24f), Color4(0.28f,0.10f,0.46f), Color4(0.40f,0.20f,0.16f)
        };
        static const Color4 kUHypGlow[11] = {
            Color4(0.88f,0.28f,1.00f), Color4(0.45f,0.72f,1.00f), Color4(0.98f,0.82f,0.28f), Color4(0.95f,0.26f,0.72f),
            Color4(0.35f,0.96f,0.85f), Color4(0.75f,0.58f,1.00f), Color4(0.38f,1.00f,0.62f), Color4(1.00f,0.32f,0.92f),
            Color4(0.55f,0.42f,1.00f), Color4(0.86f,0.18f,1.00f), Color4(1.00f,0.52f,0.22f)
        };
        for (int i = 0; i < 55; i++) {
            int cov = i / 5;
            int rol = i % 5;
            float p = (float)i / 54.0f;
            sHypUndeadNames[i] = std::string(kUHypCovens[cov]) + " " + kUHypRoles[rol];
            UnitType ut = static_cast<UnitType>(static_cast<int>(UnitType::UndeadHypno01) + i);
            int minSt = 61 + (i * 170) / 55; // Spans Acts 4-12 (61..231)
            float hp  = (rol == 4 ? 2600.0f : (rol == 0 ? 2100.0f : 1450.0f)) + p * 3800.0f;
            float arm = (rol == 4 ? 260.0f : 130.0f) + p * 220.0f;
            float dmg = 95.0f + p * 175.0f;
            float cd  = kUHypRng[rol] ? 1.55f : 1.20f;
            float rng = kUHypRng[rol] ? (230.0f + p * 75.0f) : 28.0f;
            float vis = std::max(260.0f, rng + 40.0f);
            float mv  = kUHypFly[rol] ? 38.0f : (rol == 4 ? 26.0f : 33.0f);
            int hk    = (i % 6) + 1;          // 1..6 diverse Hypnosis mechanics
            float hDur = 2.4f + (float)(i % 4) * 0.45f;
            int hVis  = (i % 8) + 1;          // 1..8 distinct Hypno 3D Models
            list.push_back({
                ut, minSt, sHypUndeadNames[i].c_str(),
                hp, arm, dmg, cd, vis, rng, mv, 1.14f + p * 0.16f, 0.10f,
                (rol == 4 ? 32.0f : 0.0f), (kUHypMag[rol] ? 36.0f : 0.0f), (rol == 4 ? 14.0f : 0.0f),
                kUHypRng[rol], kUHypMag[rol], kUHypFly[rol], (rol == 4),
                (hk == 2 || hk == 4), (hk == 6), false, false, (rol == 0 ? 10 : kUHypArch[rol]),
                Color4(0.62f,0.68f,0.72f), kUHypPrim[cov], kUHypGlow[cov], true, false,
                hk, hDur, hVis, false
            });
        }

        // 35 New Named Undead Bosses (BossUndead01..35 -> expands total Boss roster to 40+ across Acts 6-12 & Vladrik Summons!):
        static const char* kBoss35Names[35] = {
            "Arch-Lich Pharaoh Khazad",      "Behemoth Bone Wyrm",           "Crimson Death Shogun",
            "Void Leviathan Sovereign",      "Plague-Furnace Colossus",      "Dread-Clockwork Warden",
            "Sanguine Seraph-Slayer",        "Obsidian Abyssal Kaiser",      "Shadow Hydra-Knight",
            "Eclipse Bone-Titan Rex",        "Necro-Alchemy Grandmaster",    "Ashen Doom Executioner",
            "Soul-Prison Gatekeeper",        "Ruin-Crow Archduke",           "Blackstone Tomb-Emperor",
            "Spectral Yin-Dragon",           "Hellfire Blight Monarch",      "Cursed Pagoda Behemoth",
            "Nightmare Frost Sovereign",     "Phantom Choir Patriarch",      "Iron-Maiden Dreadnought",
            "Astral Graveyard Marshal",      "Venom-Mist Ravager",           "Charnel War-Mammoth",
            "Blood-Moon Overlord III",       "Silent Crypt Pontiff",         "Netherworld War-Daimyo",
            "Shattered Mirror Tyrant",       "Doom-Spire Chimera",           "Abyssal Crown Revenant",
            "Cinder-Bone Colossus Prime",    "Sovereign Pendulum Arch-Lich", "Catacomb Siege Leviathan",
            "Primordial Eclipse Warlord",    "Apex Netherworld Doom-Titan"
        };
        for (int b = 0; b < 35; b++) {
            float p = (float)b / 34.0f;
            UnitType bt = static_cast<UnitType>(static_cast<int>(UnitType::BossUndead01) + b);
            int minSt = 105 + b * 3;
            float hp  = 48000.0f + p * 172000.0f;
            float arm = 180.0f + p * 360.0f;
            float dmg = 340.0f + p * 540.0f;
            bool isRng = (b % 3 == 0);
            bool isFly = (b % 4 == 1);
            int arch = (b % 2 == 0) ? 1 : 3;
            int hk = (b % 6) + 1;
            Color4 bArm(0.14f + 0.12f * (b % 4), 0.08f + 0.05f * ((b + 1) % 3), 0.18f + 0.10f * ((b + 2) % 4));
            Color4 bGlow = (b % 3 == 0) ? Color4(0.95f,0.24f,0.88f) : ((b % 3 == 1) ? Color4(1.00f,0.32f,0.22f) : Color4(0.32f,0.92f,1.00f));
            list.push_back({
                bt, minSt, kBoss35Names[b],
                hp, arm, dmg, (isRng ? 1.45f : 1.25f), 420.0f, (isRng ? 280.0f : 56.0f), (isFly ? 26.0f : 21.0f),
                1.62f + p * 0.30f, 0.18f + p * 0.14f, 64.0f, (isRng ? 48.0f : 0.0f), 25.0f + p * 30.0f,
                isRng, isRng, isFly, true, (b % 2 == 0), (b % 2 == 1), false, false, arch,
                Color4(0.55f,0.58f,0.62f), bArm, bGlow, true, false,
                hk, 2.8f, 9 + (b % 6), true
            });
        }

        // 6 Tactical Specialist Undead Variants (Healer, War Buff, Armor Bulwark, Evasion, DMG Resist, Self-Revive)
        list.push_back({ UnitType::UndeadHealer,       6,  "Necro Soul-Mender",      780.0f,  95.0f,  62.0f, 1.85f, 290.0f, 230.0f, 28.0f, 1.10f, 0.00f, 0.0f, 24.0f, 0.0f, true,  true,  false, false, false, false, false, false, 3, Color4(0.48f,0.74f,0.56f), Color4(0.22f,0.36f,0.28f), Color4(0.35f,1.00f,0.58f), true, false, 0, 0.0f, 0, false, 1, 0.00f, 0.00f, 0 });
        list.push_back({ UnitType::UndeadWarBuff,      8,  "Dread War-Chanter",      880.0f, 110.0f,  84.0f, 1.55f, 265.0f, 190.0f, 32.0f, 1.12f, 0.00f, 0.0f,  0.0f, 0.0f, true,  true,  false, false, false, false, false, false, 3, Color4(0.72f,0.42f,0.34f), Color4(0.36f,0.16f,0.16f), Color4(1.00f,0.48f,0.20f), true, false, 0, 0.0f, 0, false, 2, 0.00f, 0.00f, 0 });
        list.push_back({ UnitType::UndeadArmorWard,    10, "Iron-Crypt Bulwark",    1850.0f, 480.0f,  92.0f, 1.45f, 240.0f,  28.0f, 26.0f, 1.24f, 0.00f, 28.0f, 0.0f, 8.0f, false, false, false, true,  false, false, false, false, 1, Color4(0.56f,0.62f,0.68f), Color4(0.28f,0.34f,0.44f), Color4(0.45f,0.86f,1.00f), true, false, 0, 0.0f, 0, false, 3, 0.00f, 0.15f, 0 });
        list.push_back({ UnitType::UndeadPhantomEvade, 12, "Mist-Veil Phantom",      960.0f,  80.0f, 128.0f, 0.95f, 260.0f,  26.0f, 46.0f, 1.08f, 0.10f, 0.0f,  0.0f, 12.0f, false, false, false, false, false, false, false, false, 0, Color4(0.58f,0.68f,0.82f), Color4(0.22f,0.26f,0.40f), Color4(0.65f,0.88f,1.00f), true, false, 0, 0.0f, 0, false, 4, 0.42f, 0.00f, 0 });
        list.push_back({ UnitType::UndeadDamageWard,   15, "Runed Ward Sentinel",   1620.0f, 260.0f, 108.0f, 1.35f, 250.0f,  30.0f, 29.0f, 1.20f, 0.00f, 30.0f, 0.0f, 10.0f, false, false, false, true,  false, false, false, false, 1, Color4(0.44f,0.40f,0.58f), Color4(0.22f,0.18f,0.36f), Color4(0.76f,0.48f,1.00f), true, false, 0, 0.0f, 0, false, 5, 0.00f, 0.45f, 0 });
        list.push_back({ UnitType::UndeadRebornWight,  18, "Undying Phoenix Wight", 1240.0f, 155.0f, 116.0f, 1.20f, 255.0f,  28.0f, 36.0f, 1.15f, 0.15f, 32.0f, 0.0f, 10.0f, false, false, false, false, false, true,  false, false, 0, Color4(0.42f,0.78f,0.64f), Color4(0.18f,0.32f,0.28f), Color4(0.35f,1.00f,0.72f), true, false, 0, 0.0f, 0, false, 6, 0.00f, 0.15f, 1 });
        return list;
    }();
    return kUndeadSpecs;
}

inline const ExtraUndeadSpec* GetExtraUndeadSpec(UnitType t) {
    const auto& specs = GetExtraUndeadSpecs();
    int v = static_cast<int>(t);
    int wStart    = static_cast<int>(UnitType::UndeadWuWeakestJiangshi);
    int wEnd      = static_cast<int>(UnitType::UndeadWuAncestralGeneral);
    int a6Start   = static_cast<int>(UnitType::UndeadAct6_01);
    int a6End     = static_cast<int>(UnitType::UndeadAct6_45);
    int hypStart  = static_cast<int>(UnitType::UndeadHypno01);
    int hypEnd    = static_cast<int>(UnitType::UndeadHypno55);
    int bossStart = static_cast<int>(UnitType::BossUndead01);
    int bossEnd   = static_cast<int>(UnitType::BossUndead35);
    int tacStart  = static_cast<int>(UnitType::UndeadHealer);
    int tacEnd    = static_cast<int>(UnitType::UndeadRebornWight);
    if (v >= wStart && v <= wEnd)       return &specs[48 + (v - wStart)];
    if (v >= a6Start && v <= a6End)     return &specs[57 + (v - a6Start)];
    if (v >= hypStart && v <= hypEnd)   return &specs[102 + (v - hypStart)];
    if (v >= bossStart && v <= bossEnd) return &specs[157 + (v - bossStart)];
    if (v >= tacStart && v <= tacEnd)   return &specs[192 + (v - tacStart)];
    int idx = (int)t - (int)UnitType::UndeadRisenMilitia;
    if (idx >= 0 && idx < 48) {
        return &specs[idx];
    }
    return nullptr;
}

// Exact East Asian Folklore Jiangshi Rank Caps & Combat Skill Descriptions (Ranks 1..9)
inline int GetJiangshiMaxAliveCap(UnitType t) {
    switch (t) {
        case UnitType::UndeadWuWeakestJiangshi:   return 6; // Baijiang (White Jiangshi pack)
        case UnitType::UndeadWuBroomHusk:         return 5; // Lyujiang (Green Miasma Jiangshi)
        case UnitType::UndeadWuIronChainJiangshi: return 4; // Heijiang (Black Iron Jiangshi)
        case UnitType::UndeadWuHerbalistZombie:   return 4; // Maojiang (Blood-Furred Jiangshi)
        case UnitType::UndeadWuBoulderJiangshi:   return 3; // Tongjia (Bronze-Armored Jiangshi)
        case UnitType::UndeadWuRogueCultivator:   return 2; // Yinjia (Silver-Armored Jiangshi)
        case UnitType::UndeadWuStoneMillBrute:    return 2; // Jinjia (Golden-Armored Jiangshi)
        case UnitType::UndeadWuLanternSpecter:    return 2; // Feijiang (Flying Heaven Jiangshi)
        case UnitType::UndeadWuAncestralGeneral:  return 1; // Hanba (Supreme Drought Sovereign - STRICT MAX 1!)
        default: return 99;
    }
}

inline const char* GetJiangshiFolkloreSkill(UnitType t) {
    switch (t) {
        case UnitType::UndeadWuWeakestJiangshi:   return "Baijiang Vault-Leap [Max 6]: 25% Evasion & leaps RIGHT OVER frontline tanks onto backline archers/miners!";
        case UnitType::UndeadWuBroomHusk:         return "Lyujiang Corpse Plague [Max 5]: Inflicts Thi Doc poison; ANY poisoned soldier who dies rises as a Baijiang!";
        case UnitType::UndeadWuIronChainJiangshi: return "Heijiang Iron Shackles [Max 4]: Slams chains slowing ATK Spd -50%, Move -60%, sealing skills + 20% Thorns!";
        case UnitType::UndeadWuHerbalistZombie:   return "Maojiang Torn-Seal [Max 4]: Corpse fur deflects 55% arrows; rips forehead talisman at 50% HP for 2x Berserk!";
        case UnitType::UndeadWuBoulderJiangshi:   return "Tongjia Bronze Bell [Max 3]: Stun-Immune 1,100 Armor + 35% DR; bell shockwave knocks back & stuns frontline!";
        case UnitType::UndeadWuRogueCultivator:   return "Yinjia Bagua Seal [Max 2]: Raises 35% Projectile Reflect Mirror & shoots Yellow Talismans that Paralyze troops!";
        case UnitType::UndeadWuStoneMillBrute:    return "Jinjia Coffin Marshal [Max 2]: Summons Baijiang/Lyujiang reinforcements & grants +300 Armor + Stun Immunity aura!";
        case UnitType::UndeadWuLanternSpecter:    return "Feijiang Sky-Terror [Max 2 | FLY]: Bypasses melee, inflicts 85% Anti-Heal Ghost Fire, & shadow-blinks past!";
        case UnitType::UndeadWuAncestralGeneral:  return "HANBA DROUGHT SOVEREIGN [MAX 1]: 100% Anti-Heal Drought Aura + Armor Melt + Burn + Unrotting Bone 1x Rebirth!";
        default: return "";
    }
}

// =========================================================================
// 80 VAMPIRE DOMINION TYPES & VARIANTS (ACTS V-XII: 8 BLOODLINES x 10 CLASSES)
// =========================================================================
struct ExtraVampireSpec {
    UnitType type;
    int minStage;
    const char* name;
    float maxHp;
    float armor;
    float damage;
    float attackSpeed;
    float visionRange;
    float attackRange;
    float moveSpeed;
    float scale;
    float lifestealRatio;
    float cleaveRadius;
    float splashRadius;
    float armorShred;
    bool isRanged;
    bool isMagic;
    bool isFlying;
    bool isMounted;
    bool appliesSlow;
    bool appliesBurn;
    int archetype; // 0=Feral Stalker, 1=Arbalest/Duelist, 2=Coven Hemomancer, 3=Blood Juggernaut, 4=Nightmare Lancer, 5=Elder Blood-Baron
    Color4 primaryCol;
    Color4 secondaryCol;
    Color4 glowCol;
    int hypnoKind = 0;       // 0=None, 1..6=Vampire Hypnosis Mechanics
    float hypnoDuration = 0.0f;
    int hypnoVisual = 0;     // 0=Default, 1..8=Novel Vampire Hypnosis 3D Silhouettes
    int tacticalRole = 0;    // 0=None, 1=Blood Healer, 2=Frenzy Buff, 3=Blood Aegis, 4=Mist Evade, 5=DMG Resist, 6=Blood Rebirth
    float evadeChance = 0.0f;
    float dmgResistRatio = 0.0f;
    int reviveCount = 0;
};

inline const std::vector<ExtraVampireSpec>& GetExtraVampireSpecs() {
    static const std::vector<ExtraVampireSpec> kVampSpecs = []() {
        std::vector<ExtraVampireSpec> list;
        list.reserve(80);
        static std::string sVampNames[80];
        static const char* kHouses[8] = {
            "Crimson", "Nosferatu", "Sanguine", "Eclipse", "Obsidian", "Ashen", "Bloodmoon", "Progenitor"
        };
        static const char* kClasses[10] = {
            "Feral Thrall", "Night-Claw Stalker", "Crimson Arbalest", "Blood Rapier Baron", "Coven Hemomancer",
            "Storm-Bat Warlock", "Gargoyle Blood-Hulk", "Nightmare Sky-Lancer", "Blood-Bombardier", "Elder Archduke"
        };
        static const int   kArch[10]    = { 0, 0, 1, 1, 2, 2, 3, 4, 2, 5 };
        static const bool  kRanged[10]  = { false, false, true, false, true, true, false, false, true, false };
        static const bool  kMagic[10]   = { false, false, false, false, true, true, false, false, true, false };
        static const bool  kMounted[10] = { false, false, false, false, false, false, false, true, false, false };

        static const Color4 kHPrim[8] = {
            Color4(0.46f, 0.08f, 0.14f), Color4(0.24f, 0.22f, 0.28f), Color4(0.58f, 0.10f, 0.20f), Color4(0.22f, 0.14f, 0.34f),
            Color4(0.16f, 0.16f, 0.22f), Color4(0.38f, 0.28f, 0.30f), Color4(0.62f, 0.12f, 0.18f), Color4(0.30f, 0.06f, 0.14f)
        };
        static const Color4 kHSec[8] = {
            Color4(0.14f, 0.04f, 0.08f), Color4(0.12f, 0.12f, 0.16f), Color4(0.86f, 0.66f, 0.22f), Color4(0.10f, 0.06f, 0.20f),
            Color4(0.42f, 0.10f, 0.14f), Color4(0.18f, 0.14f, 0.16f), Color4(0.18f, 0.06f, 0.10f), Color4(0.92f, 0.72f, 0.24f)
        };
        static const Color4 kHGlow[8] = {
            Color4(1.00f, 0.18f, 0.26f), Color4(0.75f, 0.96f, 0.35f), Color4(1.00f, 0.24f, 0.42f), Color4(0.82f, 0.32f, 1.00f),
            Color4(1.00f, 0.36f, 0.18f), Color4(0.96f, 0.56f, 0.24f), Color4(1.00f, 0.16f, 0.22f), Color4(1.00f, 0.82f, 0.26f)
        };

        for (int i = 0; i < 80; i++) {
            int h = i / 10; // 0..7 Bloodlines
            int c = i % 10; // 0..9 Classes
            float p = (float)i / 79.0f;
            sVampNames[i] = std::string(kHouses[h]) + " " + kClasses[c];
            UnitType ut = static_cast<UnitType>(static_cast<int>(UnitType::VampireExt01) + i);

            // First 24 variants spawn immediately from Stage 5-1 (81), next 24 from 6-1 (101), rest across Acts 7-12
            int minSt = (i < 24) ? 81 : ((i < 48) ? 101 : (121 + ((i - 48) * 100) / 32));
            float baseHp = (c == 6 || c == 9) ? 2400.0f : (c == 7 ? 1850.0f : (c == 2 || c == 4 || c == 5 ? 920.0f : 1180.0f));
            float hp  = baseHp + p * 3600.0f;
            float arm = ((c == 6 || c == 7 || c == 9) ? 190.0f : 75.0f) + p * 260.0f;
            float dmg = (c == 9 || c == 8 ? 145.0f : 92.0f) + p * 210.0f;
            float spd = (c == 1 || c == 3) ? std::max(0.75f, 1.25f - p * 0.35f) : std::max(0.95f, 1.75f - p * 0.45f);
            float rng = kRanged[c] ? (220.0f + p * 90.0f) : (kMounted[c] || c == 9 ? 52.0f : 44.0f);
            float vis = std::max(245.0f, rng + 45.0f);
            float mv  = (c == 1 || c == 0) ? (38.0f + p * 12.0f) : (kMounted[c] ? (36.0f + p * 10.0f) : (24.0f + p * 8.0f));
            float sc  = (c == 9) ? 1.38f : ((c == 6 || c == 7) ? 1.26f : 1.08f + p * 0.16f);
            float life = 0.06f + (c == 4 || c == 9 ? 0.04f : 0.01f) + p * 0.03f;
            float clv  = (!kRanged[c] && (c == 3 || c == 6 || c == 7 || c == 9)) ? 34.0f : 0.0f;
            float spl  = kRanged[c] ? (kMagic[c] ? 32.0f : 0.0f) : 0.0f;
            float shr  = (c == 6 || c == 8 || c == 9 || h == 4) ? (10.0f + p * 18.0f) : 0.0f;

            list.push_back({
                ut, minSt, sVampNames[i].c_str(),
                hp, arm, dmg, spd, vis, rng, mv, sc, life, clv, spl, shr,
                kRanged[c], kMagic[c], true, kMounted[c], (h == 3 || c == 5), (h == 5 || c == 8),
                kArch[c], kHPrim[h], kHSec[h], kHGlow[h], 0, 0.0f, 0
            });
        }

        // 70 Hypnotic Vampire Dominion Variants (VampireHypno01..70: 10 Noble Covens x 7 Hypnotic Classes + 8 Novel Models):
        static std::string sVampHypNames[70];
        static const char* kVHypCovens[10] = {
            "Velvet-Gaze", "Nocturne", "Crimson-Mask", "Scarlet-Rose", "Blood-Chandelier",
            "Dream-Moth", "Sanguine-Lyre", "Coffin-Shrine", "Mirror-Dusk", "Progenitor-Charm"
        };
        static const char* kVHypClasses[7] = {
            "Parasol Mesmerist", "Opera Hypnotist", "Chandelier Warlock", "Moth-Wing Siren",
            "Blood-Harp Countess", "Coffin Dream-Stealer", "Fan-Phantom Archduke"
        };
        static const int  kVHypArch[7]  = { 2, 1, 2, 2, 2, 3, 5 };
        static const bool kVHypRng[7]   = { true, true, true, true, true, false, false };
        static const Color4 kVHypP[10]  = {
            Color4(0.56f,0.08f,0.22f), Color4(0.24f,0.10f,0.34f), Color4(0.68f,0.10f,0.16f), Color4(0.74f,0.14f,0.30f), Color4(0.42f,0.06f,0.14f),
            Color4(0.28f,0.16f,0.42f), Color4(0.62f,0.12f,0.26f), Color4(0.18f,0.10f,0.22f), Color4(0.32f,0.18f,0.38f), Color4(0.48f,0.06f,0.18f)
        };
        static const Color4 kVHypG[10]  = {
            Color4(1.00f,0.28f,0.68f), Color4(0.78f,0.34f,1.00f), Color4(1.00f,0.18f,0.28f), Color4(1.00f,0.42f,0.58f), Color4(1.00f,0.72f,0.24f),
            Color4(0.48f,0.92f,1.00f), Color4(0.96f,0.26f,0.88f), Color4(0.88f,0.24f,0.34f), Color4(0.68f,0.78f,1.00f), Color4(1.00f,0.82f,0.30f)
        };
        for (int j = 0; j < 70; j++) {
            int cov = j / 7;
            int cls = j % 7;
            float p = (float)j / 69.0f;
            sVampHypNames[j] = std::string(kVHypCovens[cov]) + " " + kVHypClasses[cls];
            UnitType ut = static_cast<UnitType>(static_cast<int>(UnitType::VampireHypno01) + j);
            int minSt = 81 + (j * 155) / 70; // Stages 5-1..12-18 (81..236)
            float hp  = (cls >= 5 ? 2500.0f : 1550.0f) + p * 4200.0f;
            float arm = (cls >= 5 ? 220.0f : 110.0f) + p * 250.0f;
            float dmg = 115.0f + p * 225.0f;
            float spd = std::max(0.82f, 1.45f - p * 0.42f);
            float rng = kVHypRng[cls] ? (235.0f + p * 85.0f) : 52.0f;
            float vis = std::max(265.0f, rng + 45.0f);
            float mv  = 28.0f + p * 12.0f;
            float sc  = (cls == 6) ? 1.38f : 1.15f + p * 0.18f;
            int hk    = (j % 6) + 1;
            float hDur = 2.6f + (float)(j % 4) * 0.45f;
            int hVis  = (j % 8) + 1; // 1..8 Novel Vampire Hypnosis 3D Archetypes
            list.push_back({
                ut, minSt, sVampHypNames[j].c_str(),
                hp, arm, dmg, spd, vis, rng, mv, sc, 0.08f + p * 0.05f,
                (!kVHypRng[cls] ? 38.0f : 0.0f), (kVHypRng[cls] ? 36.0f : 0.0f), (cls >= 5 ? 18.0f : 8.0f),
                kVHypRng[cls], kVHypRng[cls], true, false, (hk == 2 || hk == 4), (hk == 6),
                kVHypArch[cls], kVHypP[cov], Color4(0.92f,0.74f,0.28f), kVHypG[cov],
                hk, hDur, hVis
            });
        }

        // 6 Tactical Vampire Specialists (Healer, Frenzy Buff, Blood Aegis, Mist Evade, Abyss DMG Resist, Blood Rebirth)
        list.push_back({ UnitType::VampireHealer,       81, "Sanguine Chalice Priestess", 1680.0f, 140.0f, 145.0f, 1.55f, 310.0f, 245.0f, 29.0f, 1.14f, 0.08f, 0.0f, 30.0f,  0.0f, true,  true,  true, false, false, false, 2, Color4(0.68f,0.12f,0.28f), Color4(0.94f,0.72f,0.32f), Color4(1.00f,0.34f,0.62f), 0, 0.0f, 1, 1, 0.00f, 0.00f, 0 });
        list.push_back({ UnitType::VampireFrenzyBuff,   81, "Crimson Frenzy Cantor",      1840.0f, 160.0f, 165.0f, 1.40f, 295.0f, 220.0f, 33.0f, 1.16f, 0.07f, 0.0f,  0.0f,  8.0f, true,  true,  true, false, false, true,  2, Color4(0.76f,0.10f,0.16f), Color4(0.24f,0.08f,0.14f), Color4(1.00f,0.22f,0.26f), 0, 0.0f, 2, 2, 0.00f, 0.00f, 0 });
        list.push_back({ UnitType::VampireBloodBulwark, 81, "Bloodstone Aegis Baron",     3650.0f, 640.0f, 180.0f, 1.38f, 260.0f,  48.0f, 28.0f, 1.28f, 0.07f, 38.0f, 0.0f, 16.0f, false, false, true, false, false, false, 3, Color4(0.32f,0.14f,0.22f), Color4(0.86f,0.68f,0.26f), Color4(0.96f,0.38f,0.44f), 0, 0.0f, 6, 3, 0.00f, 0.18f, 0 });
        list.push_back({ UnitType::VampireMistEvade,    83, "Night-Mist Shadow Dancer",   1720.0f, 125.0f, 215.0f, 0.85f, 285.0f,  46.0f, 48.0f, 1.12f, 0.08f, 30.0f, 0.0f, 18.0f, false, false, true, false, true,  false, 1, Color4(0.26f,0.18f,0.38f), Color4(0.72f,0.52f,0.88f), Color4(0.76f,0.48f,1.00f), 0, 0.0f, 7, 4, 0.45f, 0.00f, 0 });
        list.push_back({ UnitType::VampireAbyssResist,  85, "Eclipse Abyssal Templar",    3120.0f, 340.0f, 198.0f, 1.28f, 270.0f,  50.0f, 30.0f, 1.24f, 0.08f, 36.0f, 0.0f, 20.0f, false, false, true, false, false, false, 3, Color4(0.20f,0.10f,0.26f), Color4(0.62f,0.18f,0.38f), Color4(0.94f,0.28f,0.72f), 0, 0.0f, 8, 5, 0.00f, 0.48f, 0 });
        list.push_back({ UnitType::VampireRebornCount,  88, "Immortal Coffin Archduke",   2480.0f, 250.0f, 210.0f, 1.12f, 280.0f,  50.0f, 36.0f, 1.22f, 0.10f, 40.0f, 0.0f, 18.0f, false, false, true, false, false, true,  5, Color4(0.52f,0.08f,0.18f), Color4(0.96f,0.78f,0.24f), Color4(1.00f,0.18f,0.44f), 0, 0.0f, 6, 6, 0.00f, 0.15f, 1 });
        return list;
    }();
    return kVampSpecs;
}

inline const ExtraVampireSpec* GetExtraVampireSpec(UnitType t) {
    int v = static_cast<int>(t);
    int vStart = static_cast<int>(UnitType::VampireExt01);
    int vEnd   = static_cast<int>(UnitType::VampireExt80);
    if (v >= vStart && v <= vEnd) {
        return &GetExtraVampireSpecs()[v - vStart];
    }
    int hStart = static_cast<int>(UnitType::VampireHypno01);
    int hEnd   = static_cast<int>(UnitType::VampireHypno70);
    if (v >= hStart && v <= hEnd) {
        return &GetExtraVampireSpecs()[80 + (v - hStart)];
    }
    int tvStart = static_cast<int>(UnitType::VampireHealer);
    int tvEnd   = static_cast<int>(UnitType::VampireRebornCount);
    if (v >= tvStart && v <= tvEnd) {
        return &GetExtraVampireSpecs()[150 + (v - tvStart)];
    }
    return nullptr;
}

// Complete non-Queen Undead Boss Roster (41 Bosses: OverlordBoss + 5 Calamity Mini-Bosses + 35 BossUndead01..35)
inline const std::vector<UnitType>& GetAllNonQueenUndeadBossPool() {
    static const std::vector<UnitType> kPool = []() {
        std::vector<UnitType> out = {
            UnitType::OverlordBoss,
            UnitType::MiniBossGraveTitan,
            UnitType::MiniBossAbyssalButcher,
            UnitType::MiniBossDreadRevenant,
            UnitType::MiniBossBlightBehemoth,
            UnitType::MiniBossNetherColossus
        };
        for (int b = 0; b < 35; b++) {
            out.push_back(static_cast<UnitType>(static_cast<int>(UnitType::BossUndead01) + b));
        }
        return out;
    }();
    return kPool;
}

constexpr int CAMPAIGN_ACTS = 12;
constexpr int STAGES_PER_ACT = 20;
constexpr int TOTAL_CAMPAIGN_STAGES = CAMPAIGN_ACTS * STAGES_PER_ACT;

inline int GetStageAct(int stageNum1Based) {
    int s = std::max(1, stageNum1Based);
    return (s - 1) / STAGES_PER_ACT + 1;
}

inline int GetStageInAct(int stageNum1Based) {
    int s = std::max(1, stageNum1Based);
    return (s - 1) % STAGES_PER_ACT + 1;
}

inline std::string FormatStageCode(int stageNum1Based) {
    return std::to_string(GetStageAct(stageNum1Based)) + "-" + std::to_string(GetStageInAct(stageNum1Based));
}

// -----------------------------------------------------------------------------
// 12-PART GRAND CAMPAIGN ARCHITECTURE (Part 0: Acts 1-12 [1-1..12-20], Part 1..11)
// -----------------------------------------------------------------------------
constexpr int TOTAL_CAMPAIGN_PARTS = 12; // Part 0 through Part 11
constexpr int PART1_STAGE_COUNT = 10;    // Part 1 Act 1: 1-1 .. 1-10 (Story + 3rd-Person Combat)

enum class CampaignNodeKind : uint8_t {
    ClassicTD         = 0,
    StoryNode         = 1,
    ThirdPersonCombat = 2,
    ComingSoon        = 3
};

struct CampaignPartInfo {
    int partIndex;
    const char* code;
    const char* title;
    const char* subtitle;
    bool implemented;
    bool usesThirdPersonCombat;
};

inline const CampaignPartInfo& GetCampaignPartInfo(int partIdx) {
    static const CampaignPartInfo kParts[TOTAL_CAMPAIGN_PARTS] = {
        { 0,  "PART 0",  "PROLOGUE: THE DAWN CRUSADE",   "12 Classic Acts (1-1 to 12-20)",                          true,  false },
        { 1,  "PART 1",  "SHATTERED HORIZON",            "Story & 3rd-Person Combat Chronicles (1-1 to 1-10)",      true,  true  },
        { 2,  "PART 2",  "FROSTBOUND SANCTUM",           "COMING SOON...",                                          false, true  },
        { 3,  "PART 3",  "SUNKEN SIREN ABYSS",           "COMING SOON...",                                          false, true  },
        { 4,  "PART 4",  "FORGE OF THE ROCK KINGS",      "COMING SOON...",                                          false, true  },
        { 5,  "PART 5",  "EMBER CITADEL OF ONI",         "COMING SOON...",                                          false, true  },
        { 6,  "PART 6",  "CHRONO CLOCKWORK VAULT",       "COMING SOON...",                                          false, true  },
        { 7,  "PART 7",  "STORM OF RAVEN PEAKS",         "COMING SOON...",                                          false, true  },
        { 8,  "PART 8",  "SOLAR ARCHON DOMINION",        "COMING SOON...",                                          false, true  },
        { 9,  "PART 9",  "DEMON SOVEREIGN RIFT",         "COMING SOON...",                                          false, true  },
        { 10, "PART 10", "DRAGON THRONE OF ASH",         "COMING SOON...",                                          false, true  },
        { 11, "PART 11", "ETERNAL DAWN FINALE",          "COMING SOON...",                                          false, true  }
    };
    return kParts[std::clamp(partIdx, 0, TOTAL_CAMPAIGN_PARTS - 1)];
}

struct Part1StageSpec {
    int index;
    const char* code;
    const char* name;
    const char* location;
    CampaignNodeKind kind;
    const char* briefing;
    const char* enemyIntel;
    int coinReward;
    int stoneReward;
    bool isBoss;
    bool isBattlefieldStage;
};

inline const Part1StageSpec& GetPart1StageSpec(int idx) {
    static const Part1StageSpec kStages[PART1_STAGE_COUNT] = {
        { 0, "1-1",  "ASHES OF THE ECLIPSE",     "Shattered Citadel Plaza",  CampaignNodeKind::StoryNode,
          "Story Chapter 1-1: After Stage 12-20, the Blood Moon breaks and an Astral Rift tears open above the citadel.",
          "Pure Narrative Chronicle (No Combat) - Witness the dawn of Part 1.",
          250000, 160, false, false },
        { 1, "1-2",  "VANGUARD OF THE RIFT",     "Astral Breach Wilds",      CampaignNodeKind::ThirdPersonCombat,
          "Open-World Combat 1-2: Roam freely in 3rd-person! Cast Skills [Q/E/R] and swap character positions [1-5].",
          "Rift Thralls, Blood Stalkers & Shadow Skeletons (6 Waves)",
          420000, 200, false, false },
        { 2, "1-3",  "ECHOES OF THE REALMS",     "Ruined Observatory",       CampaignNodeKind::StoryNode,
          "Story Chapter 1-3: Envoys from hidden realms warn of ten Rift Seal Guardians awakening across the horizon.",
          "Pure Narrative Chronicle - Councils of Elf, Fox-Kin & Automaton Envoys.",
          320000, 180, false, false },
        { 3, "1-4",  "CRIMSON CAUSEWAY",         "Scarlet Rift Plains",      CampaignNodeKind::ThirdPersonCombat,
          "Open-World Combat 1-4: Dash across the Scarlet Plains, unleash General Skills [Q/E/R] and swap heroes [1-5]!",
          "Dread Vampire Knights, Cultists & Heavy Rift Hulks (6 Waves)",
          560000, 220, false, false },
        { 4, "1-5",  "RIFT WARDEN DUEL",         "First Astral Glade",       CampaignNodeKind::ThirdPersonCombat,
          "Open-World Boss 1-5: Clash in open-world 3rd-person view against the First Rift Warden! [Q/E/R] & [1-5] Swap.",
          "MID-BOSS: Abyssal Warden + Eclipse Undead Vanguard (8 Waves)",
          850000, 320, true, false },
        { 5, "1-6",  "OATH OF THE NEW ORDER",    "Sanctum Hall of Pillars",  CampaignNodeKind::StoryNode,
          "Story Chapter 1-6: With the First Gate cracked open, Aldric and Xuan Yu forge a pact across all allied races.",
          "Pure Narrative Chronicle - Preparing for the Obsidian Bridge offensive.",
          450000, 220, false, false },
        { 6, "1-7",  "OBSIDIAN BRIDGE BREACH",   "Span of Broken Stars",     CampaignNodeKind::ThirdPersonCombat,
          "Battlefield 3rd-Person 1-7: Lead the breach across Obsidian Bridge while your wall gunners lay covering fire.",
          "Shadow Banshees, Vampire Countesses & Rift Golems (6 Waves)",
          780000, 260, false, true },
        { 7, "1-8",  "BEFORE THE ASTRAL SPIRE",  "Outer Spire Steps",        CampaignNodeKind::StoryNode,
          "Story Chapter 1-8: Beneath the towering Astral Spire, Yume & Lyra decipher the seal locking Parts 2 through 11.",
          "Pure Narrative Chronicle - Eve of the Act 1 Citadel assault.",
          600000, 240, false, false },
        { 8, "1-9",  "CITADEL OF SHATTERED STARS","Astral Outer Courtyard",  CampaignNodeKind::ThirdPersonCombat,
          "Open-World Combat 1-9: Cut through the Spire's outer garrison in dynamic open-world action! [Q/E/R] & [1-5] Swap.",
          "Progenitor Vampires, Bone Dragons & Rift Titans (6 Waves)",
          1050000, 300, false, false },
        { 9, "1-10", "ARCHON OF THE FIRST RIFT", "Summit of the Astral Spire",CampaignNodeKind::ThirdPersonCombat,
          "Act 1 Open-World Finale 1-10: Defeat the Rift Archon with [Q/E/R] skills and [1-5] hero position swaps!",
          "ACT 1 BOSS: Astral Rift Archon + High Undead Legions (8 Waves)",
          1600000, 500, true, false }
    };
    return kStages[std::clamp(idx, 0, PART1_STAGE_COUNT - 1)];
}

// Returns true if a campaign stage hosts Calamity Mini-Bosses
// Schedule: Early 1-15..3-20 (every 5 stages) + ALL Acts VI-XII every 5 stages (6-5..12-20)
inline bool GetCampaignMiniBossForStage(int stageNum1Based, UnitType& outType, std::string& outTitle) {
    static const UnitType kMiniBossRotation[5] = {
        UnitType::MiniBossGraveTitan,
        UnitType::MiniBossAbyssalButcher,
        UnitType::MiniBossDreadRevenant,
        UnitType::MiniBossBlightBehemoth,
        UnitType::MiniBossNetherColossus
    };
    static const char* kMiniBossNames[5] = {
        "GRAVE TITAN GOLEM",
        "ABYSSAL JUGGERNAUT BUTCHER",
        "DREAD REVENANT WARLORD",
        "BLIGHT BEHEMOTH ABOMINATION",
        "NETHER VOID COLOSSUS"
    };
    static const char* kLateActMiniNames[5] = {
        "CRIMSON GRAVE EMPEROR TITAN",
        "BLOODMOON ABYSSAL BUTCHER DUKE",
        "NOSFERATU DREAD REVENANT MARSHAL",
        "SANGUINE BLIGHT BEHEMOTH OVERLORD",
        "PROGENITOR NETHER VOID COLOSSUS"
    };
    if (stageNum1Based >= 15 && stageNum1Based <= 60 && stageNum1Based % 5 == 0) {
        int slot = (stageNum1Based - 15) / 5;
        int idx = slot % 5;
        outType = kMiniBossRotation[idx];
        outTitle = kMiniBossNames[idx];
        return true;
    }
    if (stageNum1Based >= 105 && stageNum1Based <= 240 && stageNum1Based % 5 == 0) {
        int slot = (stageNum1Based - 105) / 5;
        int idx = slot % 5;
        outType = kMiniBossRotation[idx];
        outTitle = kLateActMiniNames[idx];
        return true;
    }
    return false;
}

// Helper for 20 Act VI-VII Sub-Stages (indices 0..19 -> stages 6-1S..7-19S)
inline int GetSubStageHostStageNum(int subIdx) {
    int idx = std::clamp(subIdx, 0, 19);
    return (idx < 10) ? (101 + idx * 2) : (121 + (idx - 10) * 2);
}

inline int GetSubStageVillageCoinReward(int subIdx, bool firstClear) {
    int idx = std::clamp(subIdx, 0, 19);
    int base = 18000 + idx * 1400; // 18,000C (6-1S) -> 44,600C (7-19S)!
    return firstClear ? base : ((base * 65) / 100);
}

enum class UnitState {
    Idle,
    Move,
    Attack,
    Die
};

enum class StageRewardKind {
    Troop,
    ShopItem,
    General,
    VanguardSquad
};

struct StageRewardInfo {
    StageRewardKind kind = StageRewardKind::Troop;
    UnitType unitType = UnitType::Knight;
    int milestoneIndex = -1; // 0..19 when kind == ShopItem
    std::string title;
    std::string roleDesc;
};

inline bool IsGeneralUnitType(UnitType t) {
    return t == UnitType::HeroEmpressXuanYu ||
           t == UnitType::HeroSirGalahad ||
           t == UnitType::HeroLadyZephyr ||
           t == UnitType::HeroCaptainLyra ||
           t == UnitType::HeroGrimIronbeard ||
           t == UnitType::HeroLordDave ||
           t == UnitType::HeroChronoTraveler ||
           t == UnitType::HeroYume ||
           IsOffBannerGeneral(t);
}

// Complete non-Boss Field Undead roster (9 Base Undead + all 48 Extra/Elite/Juggernaut Variants = 57 types)
inline const std::vector<UnitType>& GetAllFieldUndeadRoster() {
    static const std::vector<UnitType> kAllFieldUndead = []() {
        std::vector<UnitType> list = {
            UnitType::ZombieStandard,
            UnitType::ZombieHorn,
            UnitType::ZombieArcher,
            UnitType::ZombieMounted,
            UnitType::ZombieWarlock,
            UnitType::ZombieTank,
            UnitType::ZombieSprint,
            UnitType::ZombieSniper,
            UnitType::Necromancer
        };
        for (const auto& sp : GetExtraUndeadSpecs()) {
            list.push_back(sp.type);
        }
        return list;
    }();
    return kAllFieldUndead;
}

// Per-Act wave count progression:
// Act 1: 10 waves
// Act 2: 20 waves (2.0x Act 1)
// Act 3: 28 waves (1.4x Act 2)
// Act 4: 40 high-quality elite waves (ALL Undead types spawn continuously across 4-1..4-20)
// Act 5: 20 high-quality airborne Vampire waves
inline int GetActTotalWaves(int stageNum1Based) {
    if (stageNum1Based == 1) return 3; // Stage 1-1: quick introductory skirmish (a few easy undead)
    int act = GetStageAct(stageNum1Based);
    switch (act) {
        case 1: return 10;
        case 2: return 20;
        case 3: return 28;
        case 4: return 40;
        case 5: return 20;
        case 6: return 24;
        case 7: return 26;
        case 8: return 28;
        case 9: return 30;
        case 10: return 32;
        case 11: return 36;
        case 12: return 45;
        default: return 10;
    }
}

// Unique Minigame name for every x-5, x-10, x-15, x-20 Milestone Stage across Acts I-XII (48 distinct Minigames):
inline std::string GetMilestoneMinigameName(int stageNum1Based) {
    int slot = std::clamp((stageNum1Based / 5) - 1, 0, 47);
    static const char* kMilestoneMinigames[16] = {
        "6-Round Sniper Rifle Defense (WASD + Rear Crate Resupply)",
        "Necropolis Whack-A-Skeleton Gauntlet",
        "Wall Defense Bowling (Explosive & Frost Kegs)",
        "Blind Fog Storm Siege",
        "Endless Graveyard Outpost Trial",
        "Nightmare Sniper Marksman: Headshot Protocol",
        "High-Speed Bone Smasher Frenzy",
        "Multishot Keg Bombardment Derby",
        "Zero-Visibility Thunderstorm Ambush",
        "Bloodmoon Survival Outpost",
        "Tactical 6-Shot Anti-Vampire Sniper Ops",
        "Crypt Lord Hammer Blitz",
        "Siege Bowling: Juggernaut Pin Alley",
        "Eclipse Blackout Defense",
        "Abyssal Garrison Last Stand",
        "Supreme Emperor Marksman Trial (6-Round Rifle)"
    };
    return std::string(kMilestoneMinigames[slot % 16]) + " [Tier " + std::to_string((slot / 16) + 1) + "]";
}

// Single source of truth for stage-by-stage Campaign Rewards:
// - Stages x-5, x-10, x-15, x-20 -> Unique Milestone Minigame + Boutique Relic (NO troop unlock)
// - Every non-milestone stage from 1-1 to 12-19 (including 5-1..12-19) -> Unlocks a distinct new Troop!
inline StageRewardInfo GetStageRewardInfo(int stageNum1Based) {
    int s = std::clamp(stageNum1Based, 1, TOTAL_CAMPAIGN_STAGES);

    // Every x-5, x-10, x-15, x-20 is a special Minigame Stage & awards a Store Item (NO troop unlock)
    if (s % 5 == 0) {
        int mIdx = ((s / 5) - 1) % 20; // 0..19 across Acts I-XII
        return { StageRewardKind::ShopItem, UnitType::Knight, mIdx,
                 "MINIGAME STAGE: " + GetMilestoneMinigameName(s),
                 "Special Milestone Minigame Challenge + Unlocks Boutique Relic #" + std::to_string(mIdx + 1) + " (No troop unlock on x-5/10/15/20)." };
    }

    // Sequential distinct Troop unlocks across Acts I-II (Stages 1-1 to 2-17 non-milestone)
    struct TroopUnlockEntry { int clearStage; UnitType type; const char* title; const char* role; };
    static const TroopUnlockEntry kTroopUnlocks[] = {
        { 1,  UnitType::Miner,               "TROOP: ROYAL GOLD MINER",      "Extracts ore veins & hauls gold back to the fortress." },
        { 2,  UnitType::HeavyKnight,         "TROOP: HEAVY BULWARK KNIGHT",  "Colossal high-armor pavise shield wall defender." },
        { 3,  UnitType::ExplosiveBarrel,     "TROOP: VOLATILE POWDER KEG",   "High-burst gunpowder AoE detonation trap." },
        { 4,  UnitType::IceMage,             "TROOP: FROST ARCHMAGE",        "Slows advancing undead & chills ranged attackers." },
        { 6,  UnitType::Pyromancer,          "TROOP: ALCHEMICAL PYROMANCER", "Ignites undead lines with Greek Fire AoE cones." },
        { 7,  UnitType::Paladin,             "TROOP: HOLY PALADIN",          "Heals nearby allies with Holy Radiance & smites evil." },
        { 8,  UnitType::StandardBearer,      "TROOP: ROYAL BANNER BEARER",   "Grants +50% Attack Damage morale aura to troops." },
        { 9,  UnitType::Cannonball,          "TROOP: SIEGE ARTILLERY",       "Long-range cannon barrage shattering heavy waves." },
        { 11, UnitType::MountedKnight,       "TROOP: MOUNTED CAVALRY",       "Fast armored warhorse charging across lanes." },
        { 12, UnitType::Assassin,            "TROOP: SHADOW INFILTRATOR",    "Executes necromancers & evades heavy blows." },
        { 13, UnitType::BattleMedic,         "TROOP: COMBAT FIELD MEDIC",    "Lobs restorative +140 HP AoE elixir flasks." },
        { 14, UnitType::Priest,              "TROOP: HOLY LIGHT PRIEST",     "Channels rapid single-target healing rays." },
        { 16, UnitType::ShieldSmith,         "TROOP: RUNESMITH ENCHANTER",   "Grants +40 Armor buffs & repairs the Castle Wall." },
        { 17, UnitType::WarDrummer,          "TROOP: ROYAL WAR DRUMMER",     "Boosts nearby ally Attack Damage & Attack Speed." },
        { 18, UnitType::AegisKnight,         "TROOP: AEGIS GUARDIAN",        "Projects 50% damage-mitigation Sanctuary Dome." },
        { 19, UnitType::Alchemist,           "TROOP: GRAND ALCHEMIST",       "Throws acid armor-shred vials & healing vapor." },
        { 21, UnitType::Bannerman,           "TROOP: MARCH HERALD",          "Grants +50% Movement Speed across the frontline." },
        { 22, UnitType::Chaplain,            "TROOP: EXORCIST CHAPLAIN",     "Repels undead away with Holy Turn Undead blasts." },
        { 23, UnitType::SupplyQuartermaster, "TROOP: QUARTERMASTER",         "Drops field +75 HP rations & +18 Gold supply crates every 15s." },
        { 24, UnitType::SupportThrower,      "TROOP: HOLY GRENADIER",        "Heals allies and stuns undead for 2.5 seconds." },
        { 26, UnitType::SkyRider,            "TROOP: SKY GRIFFIN RIDER",     "Aerial cavalry immune to ground melee strikes." },
        { 27, UnitType::Crossbowman,         "TROOP: DUSK CROSSBOWMAN",      "Heavy bolts pierce 80% of enemy armor." },
        { 28, UnitType::Halberdier,          "TROOP: ROYAL HALBERDIER",      "Long 42px polearm dealing +60% vs Cavalry & Bosses." },
        { 29, UnitType::TempestMage,         "TROOP: TEMPEST STORMWEAVER",   "Chain-lightning arcs across 3 enemies & mini-stuns." },
        { 31, UnitType::Shieldbreaker,       "TROOP: SIEGE HAMMERER",        "Heavy mace shreds -50 enemy Armor with knockback." },
        { 32, UnitType::SunCleric,           "TROOP: SOLAR SUN-PRIEST",      "Solar beams deal +80% damage vs Undead & Vampires." },
        { 33, UnitType::Ballista,            "TROOP: REPEATING BALLISTA",    "High-velocity siege turret firing rapid bolts." },
        { 34, UnitType::SentinelWarden,      "TROOP: IRONWOOD SENTINEL",     "Reflects 35% of melee damage back to attackers." },
        { 36, UnitType::Valkyrie,            "TROOP: CELESTIAL VALKYRIE",    "Winged aerial lancer immune to ground melee." }
    };

    for (const auto& e : kTroopUnlocks) {
        if (e.clearStage == s) {
            return { StageRewardKind::Troop, e.type, -1, e.title, e.role };
        }
    }

    // Acts II-XII non-milestone stages (2-17 .. 12-19): Every stage unlocks 1 Troop (10 stages in Acts 3-5 unlock 2 Female Troops; Acts 6-7 include Wu Village Legends!)
    std::vector<const ExtraTroopSpec*> stageMatches;
    for (const auto& sp : GetExtraTroopSpecs()) {
        if (sp.unlockStage == s && !IsSubMaidenUnit(sp.type)) stageMatches.push_back(&sp);
    }
    if (!stageMatches.empty()) {
        const ExtraTroopSpec* primary = stageMatches[0];
        std::string title = std::string("TROOP: ") + primary->cardName;
        std::string desc = primary->roleDesc;
        if (stageMatches.size() >= 2) {
            const ExtraTroopSpec* secondary = stageMatches[1];
            title = "DUAL MAIDENS: " + std::string(primary->cardName) + " + " + std::string(secondary->cardName);
            desc = "2 Female Defenders unlocked! " + std::string(secondary->roleDesc);
        } else if (primary->isWuVillage) {
            std::string costStr = std::to_string(primary->cost);
            if (primary->cost >= 1000 && (primary->cost % 1000) == 0) {
                costStr = std::to_string(primary->cost / 1000) + ",000";
            }
            title = "WU VILLAGE LEGEND: " + std::string(primary->cardName) + " [MAX 1 | " + costStr + "G]";
        }
        std::string extraGeneralNote;
        if (s == 81) extraGeneralNote = " [+ GENERAL SIR GALAHAD UNLOCKED!]";
        else if (s == 82) extraGeneralNote = " [+ GENERAL LADY ZEPHYR UNLOCKED!]";
        else if (s == 83) extraGeneralNote = " [+ GENERAL CAPTAIN LYRA UNLOCKED!]";
        else if (s == 84) extraGeneralNote = " [+ GENERAL HIGH COMMANDER ALDRIC UNLOCKED!]";
        return { StageRewardKind::Troop, primary->type, -1, title + extraGeneralNote, desc + extraGeneralNote };
    }

    // Fallback citation (only if somehow out of range)
    return { StageRewardKind::VanguardSquad, UnitType::Knight, -1,
             "CITADEL CITATION",
             "Grants a bonus Citadel Defense Citation." };
}

enum class WuXingElement {
    Fire,   // Burn AoE
    Water,  // Chill slow
    Earth,  // Stun
    Wood,   // Life drain
    Metal   // Armor pierce
};

// --- BATTLEFIELD & CASTLE CONSTANTS (1.5x COMPACT TACTICAL WARZONE FOR HIGH FPS) ---
constexpr float CASTLE_WALL_X = -340.0f;
constexpr float CASTLE_MAX_HP = 6000.0f;
constexpr float FIELD_MIN_X = -340.0f;
constexpr float FIELD_MAX_X = 1480.0f;
constexpr float FIELD_MIN_Z = -480.0f;
constexpr float FIELD_MAX_Z = 480.0f;

constexpr float PLAYER_DEPLOY_MIN_X = -290.0f;
constexpr float PLAYER_DEPLOY_MAX_X = 820.0f;
constexpr float ENEMY_SPAWN_X = 1420.0f;

// Exact Pixel Multipliers from Technical Specification:
constexpr float MELEE_ENGAGEMENT_DISTANCE = 22.0f;
constexpr float KNIGHT_VISION_RANGE = 115.0f;           // Narrowed local tactical combat vision (prevents full-map powercreep)
constexpr float ARCHER_ATTACK_RANGE = 250.0f;
constexpr float WARLOCK_ATTACK_RANGE = 375.0f;

// Explosive Powder Keg constants (35m AoE @ 5u/m, >= 2,500 base dmg + 10% Max HP drain vs >5000 HP targets)
constexpr float BARREL_EXPLOSION_RADIUS = 175.0f;
constexpr float BARREL_EXPLOSION_DAMAGE = 2500.0f;
constexpr float BARREL_CARD_COOLDOWN = 45.0f;
constexpr float RAMPART_ARCHER_RANGE = 350.0f; // 70m @ 5u/m engagement range from Castle Wall

constexpr float PASSIVE_GOLD_INTERVAL = 5.0f;           // Generous +35 Gold every 5.0s
constexpr int PASSIVE_GOLD_AMOUNT = 35;
constexpr int ENEMY_KILL_BOUNTY = 0;                    // 0 Gold per defeated undead (prevents infinite undead kill-farming exploit)

// Exact Armor Mitigation Formula:
// Damage Reduction (%) = (Armor / 20) * 2% = Armor / 1000
// Damage Taken = Raw Damage * (1 - (Armor / 1000))
inline float CalculateDamageTaken(float rawDamage, float armor) {
    float reduction = (armor / 20.0f) * 0.02f; // armor / 1000
    reduction = std::max(0.0f, std::min(0.95f, reduction));
    return std::max(1.0f, rawDamage * (1.0f - reduction));
}

// Rebalanced Campaign Investment Contract (Everyday Coin Budget, capped <= 300,000 Coins at x1):
// Stage 1: 180 COINS | Stage 2: 230 COINS | Stage 3: 290 COINS | Stage 4: 360 COINS | Stage 5: 440 COINS
static constexpr int64_t MAX_STAGE_COINS_X1 = 300000LL;

inline int CalculateStageInvestmentReward(int stageNum) {
    int s = std::max(1, stageNum);
    if (s <= 10) return 140 + s * 35 + (s * s) * 5;
    return 990 + (s - 10) * 115;
}

inline int64_t CalculateFarmDomainCoins(FarmDomainType dom, int tier1To10, float diffRewardMult, int runMult) {
    int tier = std::clamp(tier1To10, 1, 10);
    int mult = std::max(1, runMult);
    static const double kTierBase[10] = {
        5000.0, 12000.0, 25000.0, 45000.0, 75000.0, 115000.0, 160000.0, 210000.0, 255000.0, 300000.0
    };
    double domScale = (dom == FarmDomainType::Gold) ? 1.00
                    : ((dom == FarmDomainType::Boss) ? 0.80
                    : ((dom == FarmDomainType::Forge) ? 0.55 : 0.45));
    int64_t singleRun = std::min<int64_t>(
        MAX_STAGE_COINS_X1,
        std::max<int64_t>(0LL, static_cast<int64_t>(std::llround(kTierBase[tier - 1] * domScale * (double)diffRewardMult)))
    );
    return singleRun * static_cast<int64_t>(mult);
}

// --- REALISTIC MEDIEVAL COIN CURRENCY FORMATTER ---
// Formats integers with comma separators below 1,000,000 (e.g. 25,000),
// and abbreviates >= 1,000,000 cleanly with M, B, T suffixes (e.g. 1M, 1.25M, 2.5B).
inline std::string formatCurrency(int64_t amount) {
    bool neg = (amount < 0);
    uint64_t absVal = neg
        ? (static_cast<uint64_t>(-(amount + 1)) + 1ULL)
        : static_cast<uint64_t>(amount);

    auto appendAbbrev = [&](uint64_t unitDiv, char suffix) -> std::string {
        uint64_t hundredthsDiv = unitDiv / 100ULL;
        uint64_t totalHundredths = absVal / hundredthsDiv; // Floor to 2 decimals so UI never overstates affordability
        uint64_t whole = totalHundredths / 100ULL;
        uint64_t frac = totalHundredths % 100ULL;
        std::string res = (neg ? "-" : "") + std::to_string(whole);
        if (frac > 0) {
            if (frac % 10ULL == 0) {
                res += "." + std::to_string(frac / 10ULL);
            } else {
                res += (frac < 10ULL ? ".0" : ".") + std::to_string(frac);
            }
        }
        res.push_back(suffix);
        return res;
    };

    if (absVal >= 1000000000000ULL) return appendAbbrev(1000000000000ULL, 'T');
    if (absVal >= 1000000000ULL)    return appendAbbrev(1000000000ULL, 'B');
    if (absVal >= 1000000ULL)       return appendAbbrev(1000000ULL, 'M');

    std::string s = std::to_string(absVal);
    int n = static_cast<int>(s.length()) - 3;
    while (n > 0) {
        s.insert(n, ",");
        n -= 3;
    }
    return (neg ? "-" : "") + s;
}

// Formats amount with everyday Coins denomination (COINS)
inline std::string formatCoins(int64_t amount) {
    return formatCurrency(amount) + " COINS";
}

// Legacy alias kept for compatibility across helpers
inline std::string formatCrowns(int64_t amount) {
    return formatCoins(amount);
}

inline std::string GetExeFilePath(const char* filename) {
    static std::string s_exeDir = []() -> std::string {
        char exePath[MAX_PATH];
        DWORD len = GetModuleFileNameA(NULL, exePath, MAX_PATH);
        if (len == 0 || len >= MAX_PATH) return "";
        std::string full(exePath, len);
        size_t slash = full.find_last_of("\\/");
        return (slash != std::string::npos) ? full.substr(0, slash + 1) : "";
    }();
    return filename ? (s_exeDir + filename) : s_exeDir;
}

template <typename T>
inline void AppendPodBytes(std::vector<uint8_t>& out, const T* ptr, size_t count = 1) {
    if (!ptr || count == 0) return;
    size_t add = sizeof(T) * count;
    size_t old = out.size();
    out.resize(old + add);
    std::memcpy(out.data() + old, ptr, add);
}

inline bool AtomicWriteFileBytes(const char* path, const uint8_t* data, size_t size) {
    if (!path || (!data && size > 0)) return false;
    std::string tmpPath = std::string(path) + ".tmp";
    FILE* f = fopen(tmpPath.c_str(), "wb");
    if (!f) return false;
    size_t written = (size > 0) ? fwrite(data, 1, size, f) : 0;
    fclose(f);
    if (written != size) {
        DeleteFileA(tmpPath.c_str());
        return false;
    }
    if (!MoveFileExA(tmpPath.c_str(), path, MOVEFILE_REPLACE_EXISTING)) {
        FILE* f2 = fopen(path, "wb");
        if (f2) {
            if (size > 0) fwrite(data, 1, size, f2);
            fclose(f2);
        }
        DeleteFileA(tmpPath.c_str());
    }
    return true;
}

// =========================================================================
// BETA 0.0.21: UNIFIED FACTION TIER LIST (D -> SSS) FOR HUMAN, UNDEAD & VAMPIRE
// =========================================================================
enum class TierRank {
    D = 0,
    C = 1,
    B = 2,
    A = 3,
    APlus = 4,
    S = 5,
    SPlus = 6,
    SS = 7,
    SSS = 8
};

inline const char* GetTierRankLabel(TierRank r) {
    switch (r) {
        case TierRank::D:     return "D";
        case TierRank::C:     return "C";
        case TierRank::B:     return "B";
        case TierRank::A:     return "A";
        case TierRank::APlus: return "A+";
        case TierRank::S:     return "S";
        case TierRank::SPlus: return "S+";
        case TierRank::SS:    return "SS";
        case TierRank::SSS:   return "SSS";
        default:              return "B";
    }
}

inline Color4 GetTierRankColor(TierRank r) {
    switch (r) {
        case TierRank::D:     return Color4(0.62f, 0.68f, 0.74f, 1.0f); // Iron Slate
        case TierRank::C:     return Color4(0.32f, 0.86f, 0.50f, 1.0f); // Emerald
        case TierRank::B:     return Color4(0.28f, 0.76f, 0.98f, 1.0f); // Sky Azure
        case TierRank::A:     return Color4(0.64f, 0.56f, 1.00f, 1.0f); // Arcane Indigo
        case TierRank::APlus: return Color4(0.90f, 0.46f, 0.98f, 1.0f); // Imperial Violet
        case TierRank::S:     return Color4(0.98f, 0.78f, 0.18f, 1.0f); // Sovereign Gold
        case TierRank::SPlus: return Color4(1.00f, 0.52f, 0.16f, 1.0f); // Solar Flame
        case TierRank::SS:    return Color4(0.98f, 0.24f, 0.36f, 1.0f); // Crimson Ruby
        case TierRank::SSS:   return Color4(1.00f, 0.90f, 0.35f, 1.0f); // Radiant Mythic
        default:              return Color4(0.75f, 0.80f, 0.86f, 1.0f);
    }
}

inline Color4 GetTierRankBgColor(TierRank r) {
    switch (r) {
        case TierRank::D:     return Color4(0.18f, 0.20f, 0.24f, 0.95f);
        case TierRank::C:     return Color4(0.10f, 0.26f, 0.16f, 0.95f);
        case TierRank::B:     return Color4(0.08f, 0.22f, 0.34f, 0.95f);
        case TierRank::A:     return Color4(0.18f, 0.14f, 0.36f, 0.95f);
        case TierRank::APlus: return Color4(0.28f, 0.12f, 0.34f, 0.95f);
        case TierRank::S:     return Color4(0.32f, 0.22f, 0.05f, 0.96f);
        case TierRank::SPlus: return Color4(0.36f, 0.14f, 0.04f, 0.96f);
        case TierRank::SS:    return Color4(0.38f, 0.06f, 0.12f, 0.96f);
        case TierRank::SSS:   return Color4(0.46f, 0.08f, 0.22f, 0.98f);
        default:              return Color4(0.16f, 0.18f, 0.22f, 0.95f);
    }
}

// Returns 0 = Human, 1 = Undead, 2 = Vampire
inline int GetUnitFactionKind(UnitType t) {
    if (IsVampireVariantType(t)) return 2;
    if (t == UnitType::VampireThrall || t == UnitType::VampireBatStalker ||
        t == UnitType::VampireCrossbow || t == UnitType::VampireNightmare ||
        t == UnitType::VampireBloodMage || t == UnitType::VampireLordBoss ||
        t == UnitType::VladNeneBoss) {
        return 2;
    }
    int v = static_cast<int>(t);
    if ((v >= static_cast<int>(UnitType::ZombieStandard) && v <= static_cast<int>(UnitType::MiniBossNetherColossus)) ||
        (v >= static_cast<int>(UnitType::UndeadRisenMilitia) && v <= static_cast<int>(UnitType::UndeadAbyssalBulwark)) ||
        (v >= static_cast<int>(UnitType::UndeadWuWeakestJiangshi) && v <= static_cast<int>(UnitType::UndeadAct6_45)) ||
        IsHypnoUndeadType(t) || IsExtraBossType(t) || IsTacticalUndeadVariantType(t) || IsRaidBossType(t)) {
        return 1;
    }
    return 0;
}

inline const char* GetFactionDisplayName(int factionKind) {
    if (factionKind == 1) return "UNDEAD";
    if (factionKind == 2) return "VAMPIRE";
    return "HUMAN";
}

// Accurate Race Label for Codex & Tier List display (distinguishes non-Human allies!)
inline const char* GetUnitRaceLabel(UnitType t) {
    int f = GetUnitFactionKind(t);
    if (f == 1) return "UNDEAD";
    if (f == 2) return "VAMPIRE";

    if (t >= UnitType::HeroOffFem01 && t <= UnitType::HeroOffMale12) {
        static const char* kOffRaces[17] = {
            "FOX-KIN", "FROST ELF", "IMP-KIN", "SERAPH", "SIREN",
            "TENGU", "HIGH ELF", "ONI", "AUTOMATON", "SOLAR ARCHON", "DEMON-KIN",
            "ROCK DWARF", "RAVEN-KIN", "TRITON", "LION-KIN", "FROST GIANT", "DRAGON-KIN"
        };
        return kOffRaces[static_cast<int>(t) - static_cast<int>(UnitType::HeroOffFem01)];
    }

    switch (t) {
        case UnitType::HeroChronoTraveler:
            return "RABBIT-KIN";
        case UnitType::HeroEmpressXuanYu:
            return "JIANGSHI";
        case UnitType::HeroCaptainLyra:
        case UnitType::Valkyrie:
        case UnitType::FemaleDawnValkyrie:
        case UnitType::SeraphVanguard:
        case UnitType::UltimateValkyrieSeraph:
        case UnitType::UltimateSeraphArchangel:
        case UnitType::ShopCelestialArchangel:
        case UnitType::ShopUnit15: // Valkyrie Shieldmaiden
        case UnitType::ShopUnit31: // Sanctified Seraph Choir
        case UnitType::ShopUnit36: // Astral Valkyrie Empress
        case UnitType::ShopUnit39: // Radiant Seraphim Monarch
            return "ANGEL";
        case UnitType::HeroGrimIronbeard:
        case UnitType::GoldCaravan:
        case UnitType::SiegeMortar:
        case UnitType::ShopUnit13: // Dwarven Steam Cannon
        case UnitType::ShopEco04:  // Dwarven Ore Hauler
            return "DWARF";
        case UnitType::ColossusCyclops:
            return "CYCLOPS";
        case UnitType::RunicGolem:
        case UnitType::UltimateRunicColossus:
        case UnitType::ShopUnit24: // Sunforged Titan Golem
        case UnitType::ShopUnit37: // Omega Runic Dreadnought
            return "GOLEM";
        case UnitType::ShopPhoenixSkyLord:
            return "PHOENIX";
        case UnitType::ExplosiveBarrel:
        case UnitType::ArcaneAirship:
        case UnitType::Ballista:
        case UnitType::HeavyCatapult:
        case UnitType::Cannonball:
        case UnitType::ShopDragonfireArtillery:
        case UnitType::ShopUnit16:
        case UnitType::ShopUnit21:
        case UnitType::ShopUnit27:
        case UnitType::ShopUnit34:
        case UnitType::ShopEco05:
        case UnitType::ShopEco06:
        case UnitType::ShopEco07:
        case UnitType::ShopEco08:
        case UnitType::ShopEco09:
        case UnitType::ShopEco10:
        case UnitType::ShopEco12:
            return "CONSTRUCT";
        case UnitType::StageTroop017: // Stage 6-1 Wu Village Guard Hound
            return "SPIRIT BEAST";
        case UnitType::StageTroop036: // Stage 7-4 Wu Village Rooster Spirit
            return "SPIRIT";
        default:
            break;
    }
    int v = static_cast<int>(t);
    int s1 = static_cast<int>(UnitType::StageTroop001);
    int sN = static_cast<int>(UnitType::StageTroop128);
    if (v >= s1 && v <= sN) {
        int idx = v - s1;
        if ((idx % 16) == 15) return "ANGEL"; // Seraph roles across Acts V..XII (excl. Wu Village which skips 101..139)
    }
    return "HUMAN";
}

inline TierRank ComputeUnitTierRankSlow(UnitType t, int variantBossMode = 0) {
    int v = static_cast<int>(t);
    int f = GetUnitFactionKind(t);

    // --- 2. VAMPIRE DOMINION (D -> SSS across 6 Core + 80 Bloodline Variants) ---
    if (f == 2) {
        if (t == UnitType::VampireLordBoss || t == UnitType::VladNeneBoss) return TierRank::SSS;
        if (t == UnitType::VampireThrall || t == UnitType::VampireBatStalker) return TierRank::C;
        if (t == UnitType::VampireCrossbow)  return TierRank::B;
        if (t == UnitType::VampireNightmare) return TierRank::A;
        if (t == UnitType::VampireBloodMage) return TierRank::APlus;
        if (IsHypnoVampireType(t)) {
            int hIdx = v - static_cast<int>(UnitType::VampireHypno01);
            if (hIdx < 16) return TierRank::APlus;
            if (hIdx < 38) return TierRank::S;
            if (hIdx < 58) return TierRank::SPlus;
            return TierRank::SS;
        }
        if (IsTacticalVampireVariantType(t)) return TierRank::S;
        if (IsVampireVariantType(t)) {
            int idx = v - static_cast<int>(UnitType::VampireExt01); // 0..79
            if (idx <= 1 || idx == 10) return TierRank::D;
            if (idx <= 3 || idx <= 12) return TierRank::C;
            if (idx <= 6 || (idx >= 13 && idx <= 15) || idx <= 21) return TierRank::B;
            if (idx <= 9 || (idx >= 16 && idx <= 19) || idx <= 25 || idx <= 31) return TierRank::A;
            if (idx <= 29 || (idx >= 32 && idx <= 36) || idx <= 42) return TierRank::APlus;
            if (idx <= 53) return TierRank::S;
            if (idx <= 66) return TierRank::SPlus;
            if (idx <= 77) return TierRank::SS;
            return TierRank::SSS; // VampireExt79 & VampireExt80 (Progenitor Apex)
        }
        return TierRank::A;
    }

    // --- 1. UNDEAD HORDE (D -> SSS across Core, Elites, Jiangshis, Act 6+, Bosses) ---
    if (f == 1) {
        if (t == UnitType::ZombieStandard || t == UnitType::UndeadRisenMilitia || t == UnitType::UndeadPlagueRat)
            return TierRank::D;
        if (t == UnitType::ZombieHorn || t == UnitType::ZombieSprint || t == UnitType::ZombieArcher ||
            (v >= static_cast<int>(UnitType::UndeadBoneShielder) && v <= static_cast<int>(UnitType::UndeadCryptHound)))
            return TierRank::C;
        if (t == UnitType::ZombieTank || t == UnitType::ZombieWarlock || t == UnitType::ZombieMounted || t == UnitType::ZombieSniper ||
            (v >= static_cast<int>(UnitType::UndeadSkeletalPikeman) && v <= static_cast<int>(UnitType::UndeadCrossbowWraith)) ||
            t == UnitType::UndeadBlightBomber)
            return TierRank::B;
        if (t == UnitType::Necromancer ||
            t == UnitType::UndeadRottingJuggernaut ||
            (v >= static_cast<int>(UnitType::UndeadPyrePyromancer) && v <= static_cast<int>(UnitType::UndeadDoomSlinger)) ||
            (v >= static_cast<int>(UnitType::UndeadEliteVanguard) && v <= static_cast<int>(UnitType::UndeadEliteBerserker)) ||
            t == UnitType::UndeadWuWeakestJiangshi)
            return TierRank::A;
        if ((v >= static_cast<int>(UnitType::UndeadLichAcolyte) && v <= static_cast<int>(UnitType::UndeadVoidHarbinger)) ||
            (v >= static_cast<int>(UnitType::UndeadEliteCavalier) && v <= static_cast<int>(UnitType::UndeadEliteTempestKnight)) ||
            t == UnitType::UndeadWuBroomHusk || t == UnitType::UndeadWuIronChainJiangshi)
            return TierRank::APlus;
        if ((v >= static_cast<int>(UnitType::UndeadObsidianKnight) && v <= static_cast<int>(UnitType::UndeadNetherArchlich)) ||
            t == UnitType::UndeadIroncladColossus || t == UnitType::UndeadDreadBastion ||
            t == UnitType::UndeadWuHerbalistZombie || t == UnitType::UndeadWuBoulderJiangshi ||
            t == UnitType::MiniBossGraveTitan || t == UnitType::MiniBossAbyssalButcher)
            return TierRank::S;
        if (t == UnitType::UndeadHeadlessHorseman || t == UnitType::UndeadAbyssalBulwark ||
            t == UnitType::UndeadWuRogueCultivator || t == UnitType::UndeadWuStoneMillBrute ||
            t == UnitType::MiniBossDreadRevenant || t == UnitType::MiniBossBlightBehemoth ||
            (t == UnitType::OverlordBoss && variantBossMode == 0))
            return TierRank::SPlus;
        if (t == UnitType::UndeadWuLanternSpecter || t == UnitType::MiniBossNetherColossus ||
            (t == UnitType::OverlordBoss && variantBossMode != 0))
            return TierRank::SS;
        if (t == UnitType::UndeadWuAncestralGeneral || t == UnitType::ZombieQueen)
            return TierRank::SSS;
        if (IsHypnoUndeadType(t)) {
            int hIdx = v - static_cast<int>(UnitType::UndeadHypno01);
            if (hIdx < 15) return TierRank::APlus;
            if (hIdx < 35) return TierRank::S;
            if (hIdx < 48) return TierRank::SPlus;
            return TierRank::SS;
        }
        if (IsExtraBossType(t)) {
            int bIdx = v - static_cast<int>(UnitType::BossUndead01);
            return (bIdx < 18) ? TierRank::SS : TierRank::SSS;
        }
        if (IsRaidBossType(t)) {
            return TierRank::SSS;
        }
        if (IsAct6PlusUndeadType(t)) {
            int idx = v - static_cast<int>(UnitType::UndeadAct6_01); // 0..44
            if (idx < 12) return TierRank::APlus;
            if (idx < 28) return TierRank::S;
            if (idx < 40) return TierRank::SPlus;
            return TierRank::SS;
        }
        if (IsTacticalUndeadVariantType(t)) return TierRank::APlus;
        return TierRank::B;
    }

    // --- 0. HUMAN KINGDOM (D -> SSS exclusively led by Wu Village!) ---
    // Non-Wu Kingdom units are strictly balanced <= S+ so Wu Clan (Ngô Gia Thôn) holds SS..SSS exclusively.
    if (IsWuVillageUnit(t)) {
        int wuIdx = static_cast<int>(t) - static_cast<int>(UnitType::StageTroop017); // 0..31
        if (wuIdx < 16) return TierRank::SS;   // Outer Courtyard (6-1..6-19) -> Tier SS
        return TierRank::SSS;                  // Inner Sanctum & Ancestral Hall (7-1..7-19) -> Tier SSS
    }
    if (IsSubMaidenUnit(t)) {
        int mIdx = static_cast<int>(t) - static_cast<int>(UnitType::SubMaiden01); // 0..19
        if (mIdx < 10) return TierRank::APlus; // Act 6 Sub-Stages (6-1S..6-19S) -> Tier A+
        if (mIdx < 19) return TierRank::S;     // Act 7 Sub-Stages (7-1S..7-17S) -> Tier S
        return TierRank::SPlus;                // SubMaiden20 (Treasury Alchemist Eco) -> Tier S+
    }
    if (t == UnitType::Miner || t == UnitType::Cannonball || t == UnitType::ExplosiveBarrel)
        return TierRank::D;
    if (IsShopEcoUnit(t)) {
        int ecoIdx = v - static_cast<int>(UnitType::ShopEco01);
        if (ecoIdx <= 4)  return TierRank::B;
        if (ecoIdx <= 9)  return TierRank::A;
        if (ecoIdx <= 14) return TierRank::APlus;
        if (ecoIdx <= 18) return TierRank::S;
        return TierRank::SPlus;
    }
    if (t == UnitType::Knight || t == UnitType::StandardBearer || t == UnitType::GoldCaravan || t == UnitType::SpearPhalanx)
        return TierRank::C;
    if (t == UnitType::HeavyKnight || t == UnitType::Crossbowman || t == UnitType::Halberdier || t == UnitType::MountedKnight ||
        t == UnitType::Priest || t == UnitType::BattleMedic || t == UnitType::ShieldSmith || t == UnitType::Bannerman ||
        t == UnitType::Chaplain || t == UnitType::TreasuryMint || t == UnitType::LongbowSniper || t == UnitType::PlagueChemist)
        return TierRank::B;
    if ((v >= static_cast<int>(UnitType::IceMage) && v <= static_cast<int>(UnitType::SkyRider) && t != UnitType::MountedKnight) ||
        (v >= static_cast<int>(UnitType::TempestMage) && v <= static_cast<int>(UnitType::Valkyrie)) ||
        t == UnitType::WarDrummer || t == UnitType::AegisKnight || t == UnitType::Alchemist ||
        t == UnitType::SupplyQuartermaster || t == UnitType::SupportThrower ||
        (v >= static_cast<int>(UnitType::FlameTemplar) && v <= static_cast<int>(UnitType::ChronoMage)) ||
        t == UnitType::FemaleFlameMaiden || t == UnitType::FemaleStormHuntress || t == UnitType::FemaleLotusNun ||
        t == UnitType::ShopArcaneBard ||
        (v >= static_cast<int>(UnitType::ShopUnit11) && v <= static_cast<int>(UnitType::ShopUnit20)))
        return TierRank::A;
    if ((v >= static_cast<int>(UnitType::ShadowBlade) && v <= static_cast<int>(UnitType::BastionEngineer)) ||
        (v >= static_cast<int>(UnitType::FemaleSkyGryphoness) && v <= static_cast<int>(UnitType::FemaleWarDiva)) ||
        t == UnitType::ArcaneAirship || t == UnitType::ShopVenomAlchemist || t == UnitType::ShopFalconMarksman ||
        (v >= static_cast<int>(UnitType::ShopUnit21) && v <= static_cast<int>(UnitType::ShopUnit32)))
        return TierRank::APlus;
    if ((v >= static_cast<int>(UnitType::JadeMonk) && v <= static_cast<int>(UnitType::SeraphVanguard)) ||
        (v >= static_cast<int>(UnitType::FemaleRoseDuelist) && v <= static_cast<int>(UnitType::FemaleDawnValkyrie)) ||
        t == UnitType::ShopSacredHierophant || t == UnitType::ShopStormFalconRider ||
        t == UnitType::ShopChronoArbiter || t == UnitType::ShopDragonfireArtillery ||
        (v >= static_cast<int>(UnitType::ShopUnit33) && v <= static_cast<int>(UnitType::ShopUnit45)) ||
        t == UnitType::AscendedKnight || t == UnitType::UltimateHeavyBulwark || t == UnitType::UltimateFrostArchon ||
        t == UnitType::UltimateCavalryMarshal || t == UnitType::UltimatePaladinExarch ||
        t == UnitType::HeroSirGalahad || t == UnitType::HeroLadyZephyr || t == UnitType::HeroCaptainLyra ||
        t == UnitType::HeroGrimIronbeard || t == UnitType::ColossusCyclops)
        return TierRank::S;
    if (t == UnitType::ShopPhoenixSkyLord || t == UnitType::ShopVoidStarWeaver || t == UnitType::ShopCelestialArchangel ||
        (v >= static_cast<int>(UnitType::ShopUnit46) && v <= static_cast<int>(UnitType::ShopUnit50)) ||
        t == UnitType::UltimateTempestSovereign || t == UnitType::UltimateValkyrieSeraph ||
        t == UnitType::UltimateRunicColossus || t == UnitType::UltimateDragonEmperor || t == UnitType::UltimateSeraphArchangel ||
        t == UnitType::HeroEmpressXuanYu || t == UnitType::HeroLordDave ||
        t == UnitType::HeroChronoTraveler || t == UnitType::HeroYume ||
        IsOffBannerGeneral(t))
        return TierRank::SPlus;
    if (v >= static_cast<int>(UnitType::StageTroop001) && v <= static_cast<int>(UnitType::StageTroop128)) {
        int idx = v - static_cast<int>(UnitType::StageTroop001); // 0..127 (note 16..47 handled by IsWuVillageUnit above)
        if (idx <= 15)  return TierRank::A;
        if (idx <= 79)  return TierRank::S;
        return TierRank::SPlus;
    }
    return TierRank::A;
}

inline TierRank GetUnitTierRank(UnitType t, int variantBossMode = 0) {
    int v = static_cast<int>(t);
    if (variantBossMode == 0 && v >= 0 && v < 768) {
        static const std::array<TierRank, 768> kLut = []() {
            std::array<TierRank, 768> tbl{};
            for (int i = 0; i < 768; i++) {
                tbl[i] = ComputeUnitTierRankSlow(static_cast<UnitType>(i), 0);
            }
            return tbl;
        }();
        return kLut[v];
    }
    return ComputeUnitTierRankSlow(t, variantBossMode);
}

enum class UnitRoleCat : uint8_t {
    Tank = 0,
    MainDps = 1,
    SubDps = 2,
    Support = 3,
    Control = 4,
    Economy = 5
};

struct UnitRoleInfo {
    UnitRoleCat category;
    const char* roleTitle;
    const char* tag1;
    const char* tag2;
    const char* tag3;
    Color4 color;
    bool isEconomy;
};

enum class GeneralElement : uint8_t {
    Hydro = 0,
    Light = 1,
    Frost = 2,
    Wind = 3,
    Geo = 4,
    Pyro = 5,
    Chrono = 6,
    Blossom = 7,
    Physical = 8
};

struct GeneralElementInfo {
    GeneralElement elem;
    const char* name;
    const char* shortTag;
    const char* resonanceTag;
    Color4 color;
    Color4 bgColor;
};

struct OffBannerGeneralSpec {
    UnitType type;
    const char* fullName;
    const char* shortName;
    bool isFemale;
    int heightCm;
    float heightScale;
    float widthScale;
    UnitRoleCat roleCat;
    const char* roleTitle;
    const char* tag1;
    const char* tag2;
    const char* tag3;
    GeneralElement element;
    uint8_t weaponKind; // 0=Sword, 1=Bow, 2=Staff, 3=Hammer, 4=Polearm
    bool hasShield;
    const char* weaponDisplay;
    const char* sigWeaponName;
    float maxHp;
    float armor;
    float damage;
    float attackSpeed;
    float visionRange;
    float meleeRange;
    float moveSpeed;
    int hairStyle;
    int headgear;
    int outfitStyle;
    int backProp;
    uint8_t raceKind;      // 0..14 fantasy race anatomy on VRM
    uint8_t vrmOutfitKind; // 0..16 distinct VRM armor/robe/cloak silhouette
    const char* raceLabel;
    Color4 hairCol;
    Color4 hairTipCol;
    Color4 armorCol;
    Color4 clothCol;
    Color4 trimCol;
    Color4 auraCol;
    const char* skillNames[3];
    const char* skillDescs[3];
    float skillCds[3];
    float basicPct;
    float skillPct;
    float burstPct;
};

inline const std::array<OffBannerGeneralSpec, 17>& GetOffBannerGeneralSpecs() {
    static const std::array<OffBannerGeneralSpec, 17> kSpecs = {{
        // 5 Female Off-Banner 5-Star Generals (includes 3 Petite Main DPS heroines <= 147cm)
        {
            UnitType::HeroOffFem01, "Kira Emberfang", "KIRA", true, 136, 0.800f, 0.85f,
            UnitRoleCat::MainDps, "MAIN DPS · PETITE", "Petite Pyro", "Rapid Crit", "Ember Execute",
            GeneralElement::Pyro, 0, false, "RUNIC BLADE", "Solar Spark Blade",
            14800.0f, 220.0f, 445.0f, 0.72f, 220.0f, 56.0f, 78.0f,
            4, 5, 6, 3, 0, 0, "FOX-KIN",
            Color4(0.96f, 0.34f, 0.18f), Color4(1.00f, 0.78f, 0.28f),
            Color4(0.84f, 0.26f, 0.22f), Color4(0.32f, 0.10f, 0.12f), Color4(1.00f, 0.78f, 0.26f), Color4(1.00f, 0.42f, 0.22f),
            { "EMBERFLICKER SLASH", "BLAZE WHIRLWIND", "CRIMSON METEOR FINALE" },
            { "380% Pyro Cleave + Burn", "540% Spinning Flame + +35% SPD", "1140% Solar Nova Execute" },
            { 7.0f, 11.5f, 20.0f }, 125.0f, 510.0f, 1140.0f
        },
        {
            UnitType::HeroOffFem02, "Mina Frostneedle", "MINA", true, 142, 0.835f, 0.87f,
            UnitRoleCat::MainDps, "MAIN DPS · PETITE", "Petite Marksman", "Frost Volley", "Crit Barrage",
            GeneralElement::Frost, 1, false, "NEEDLE LONGBOW", "Glacial Needlebow",
            13600.0f, 185.0f, 465.0f, 0.68f, 265.0f, 215.0f, 76.0f,
            2, 5, 0, 2, 1, 1, "FROST ELF",
            Color4(0.45f, 0.84f, 1.00f), Color4(0.90f, 0.98f, 1.00f),
            Color4(0.36f, 0.72f, 0.94f), Color4(0.14f, 0.28f, 0.48f), Color4(0.86f, 0.96f, 1.00f), Color4(0.48f, 0.90f, 1.00f),
            { "GLACIAL PIERCE SHOT", "CRYSTAL HAILSTORM", "ZERO ABSOLUTE ARROW" },
            { "400% Armor-Pierce Shot", "520% Chill Rain + 2.0s Freeze", "1100% Glacial Barrage" },
            { 7.0f, 12.0f, 20.5f }, 122.0f, 520.0f, 1100.0f
        },
        {
            UnitType::HeroOffFem03, "Lulu Thundermite", "LULU", true, 147, 0.865f, 0.90f,
            UnitRoleCat::MainDps, "MAIN DPS · PETITE", "Petite Crusher", "Thunder Slam", "Armor Break",
            GeneralElement::Wind, 3, false, "STARFALL HAMMER", "Tempest Popper Maul",
            16200.0f, 265.0f, 455.0f, 0.78f, 225.0f, 62.0f, 74.0f,
            4, 7, 6, 4, 2, 2, "IMP-KIN",
            Color4(0.32f, 0.95f, 0.74f), Color4(1.00f, 0.92f, 0.45f),
            Color4(0.28f, 0.78f, 0.66f), Color4(0.14f, 0.34f, 0.32f), Color4(0.98f, 0.86f, 0.32f), Color4(0.36f, 0.98f, 0.78f),
            { "SONIC POPPER DROP", "CYCLONE SMASH", "HEAVENSPLIT THUNDER" },
            { "415% Seismic Hit + -35 ARM", "535% Wind Vortex Pull", "1120% Lightning Impact" },
            { 7.5f, 12.0f, 21.0f }, 124.0f, 515.0f, 1120.0f
        },
        {
            UnitType::HeroOffFem04, "Seraphina Dawnblade", "SERAPHINA", true, 165, 0.971f, 0.95f,
            UnitRoleCat::SubDps, "SUB-DPS · VALKYRIE", "Solar Lance", "Wave Cleave", "Light Rush",
            GeneralElement::Light, 4, false, "RADIANT POLEARM", "Aurora Halberd",
            16800.0f, 280.0f, 395.0f, 0.76f, 235.0f, 78.0f, 72.0f,
            0, 5, 0, 2, 3, 3, "SERAPH",
            Color4(0.98f, 0.88f, 0.48f), Color4(1.00f, 0.98f, 0.86f),
            Color4(0.94f, 0.88f, 0.62f), Color4(0.76f, 0.56f, 0.18f), Color4(1.00f, 0.92f, 0.42f), Color4(1.00f, 0.90f, 0.38f),
            { "DAWNLIGHT SWEEP", "AURORA BANNER CHARGE", "SOLAR VALKYRIE STORM" },
            { "360% Radiant Cone Cleave", "+35% Ally ATK/SPD + Strike", "960% Light Spear Barrage" },
            { 7.5f, 12.5f, 21.0f }, 115.0f, 440.0f, 960.0f
        },
        {
            UnitType::HeroOffFem05, "Valeria Tideweaver", "VALERIA", true, 176, 1.035f, 0.98f,
            UnitRoleCat::Support, "SUPPORT · ORACLE", "Tidal Heal", "Cleanse Surge", "Mana Tide",
            GeneralElement::Hydro, 2, false, "TIDEWEAVER STAFF", "Abyssal Tide Scepter",
            16200.0f, 215.0f, 240.0f, 0.92f, 250.0f, 200.0f, 66.0f,
            0, 5, 6, 9, 4, 4, "SIREN",
            Color4(0.22f, 0.62f, 0.96f), Color4(0.65f, 0.95f, 1.00f),
            Color4(0.20f, 0.48f, 0.84f), Color4(0.10f, 0.24f, 0.48f), Color4(0.55f, 0.92f, 1.00f), Color4(0.24f, 0.78f, 1.00f),
            { "TIDAL RESTORATION", "OCEANIC SANCTUARY", "LEVIATHAN BENEDICTION" },
            { "1650+7% Ally Heal + Cleanse", "Field Heal + +40% Ally DMG", "3200+14% Heal + Slow Foes" },
            { 7.5f, 12.0f, 20.5f }, 75.0f, 310.0f, 680.0f
        },
        // 12 Male Off-Banner 5-Star Generals (Diverse Varied Heights 158cm..208cm & Unique Races/Outfits)
        {
            UnitType::HeroOffMale01, "Ren Swiftblade", "REN", false, 158, 0.929f, 0.92f,
            UnitRoleCat::MainDps, "MAIN DPS · DUELIST", "Swift Slash", "Gale Phantom", "Crit Flash",
            GeneralElement::Wind, 0, false, "GALE KATANA", "Zephyr Fang",
            15400.0f, 230.0f, 435.0f, 0.70f, 220.0f, 58.0f, 80.0f,
            5, 0, 7, 1, 5, 5, "TENGU",
            Color4(0.26f, 0.78f, 0.64f), Color4(0.75f, 1.00f, 0.88f),
            Color4(0.22f, 0.34f, 0.36f), Color4(0.14f, 0.46f, 0.40f), Color4(0.45f, 0.98f, 0.82f), Color4(0.32f, 0.96f, 0.76f),
            { "TEMPEST FLICKER", "PHANTOM WIND STEP", "THOUSAND-CUT GALE" },
            { "395% Rapid Multi-Strike", "490% AoE Wind Slash + Haste", "1080% Cyclone Execute" },
            { 7.0f, 11.5f, 20.0f }, 126.0f, 490.0f, 1080.0f
        },
        {
            UnitType::HeroOffMale02, "Soren Mistbow", "SOREN", false, 163, 0.959f, 0.94f,
            UnitRoleCat::SubDps, "SUB-DPS · RANGER", "Frost Arrows", "Pierce Snipe", "Mist Volley",
            GeneralElement::Frost, 1, false, "RIMEBOW", "Rimehorn Longbow",
            14400.0f, 195.0f, 405.0f, 0.74f, 270.0f, 220.0f, 74.0f,
            13, 1, 0, 1, 1, 6, "HIGH ELF",
            Color4(0.68f, 0.82f, 0.96f), Color4(0.92f, 0.98f, 1.00f),
            Color4(0.34f, 0.50f, 0.68f), Color4(0.16f, 0.24f, 0.38f), Color4(0.62f, 0.92f, 1.00f), Color4(0.52f, 0.92f, 1.00f),
            { "FROSTFLETCH VOLLEY", "RIME PIERCING BOLT", "BLIZZARD HORIZON" },
            { "355% Multi-Target Volley", "460% Armor-Break Arrow", "950% Freezing Arrow Rain" },
            { 7.5f, 12.0f, 21.0f }, 114.0f, 440.0f, 950.0f
        },
        {
            UnitType::HeroOffMale03, "Taro Runefist", "TARO", false, 169, 0.994f, 1.04f,
            UnitRoleCat::MainDps, "MAIN DPS · BRAWLER", "Runic Impact", "Quake Cleave", "Earth Shatter",
            GeneralElement::Geo, 3, false, "RUNE HAMMER", "Obsidian Crusher",
            18400.0f, 340.0f, 430.0f, 0.86f, 215.0f, 60.0f, 66.0f,
            15, 7, 7, 1, 6, 7, "ONI",
            Color4(0.58f, 0.34f, 0.18f), Color4(1.00f, 0.72f, 0.26f),
            Color4(0.50f, 0.40f, 0.28f), Color4(0.36f, 0.20f, 0.12f), Color4(0.98f, 0.70f, 0.26f), Color4(0.96f, 0.68f, 0.24f),
            { "GRANITE CRUSH", "RUNESTONE QUAKE", "TECTONIC OBLITERATION" },
            { "390% Heavy Smash + Stun", "495% Geo Shockwave + +ARM", "1050% Tectonic Burst" },
            { 7.5f, 12.5f, 21.0f }, 120.0f, 485.0f, 1050.0f
        },
        {
            UnitType::HeroOffMale04, "Kaelen Starlance", "KAELEN", false, 173, 1.018f, 1.00f,
            UnitRoleCat::MainDps, "MAIN DPS · LANCER", "Astral Thrust", "Rift Dive", "Starlight Nova",
            GeneralElement::Chrono, 4, false, "STARLIGHT LANCE", "Astral Rift Lance",
            17200.0f, 260.0f, 440.0f, 0.76f, 230.0f, 82.0f, 72.0f,
            5, 5, 10, 1, 7, 8, "AUTOMATON",
            Color4(0.46f, 0.28f, 0.78f), Color4(0.84f, 0.62f, 1.00f),
            Color4(0.38f, 0.30f, 0.62f), Color4(0.18f, 0.12f, 0.34f), Color4(0.82f, 0.54f, 1.00f), Color4(0.76f, 0.44f, 1.00f),
            { "PARADOX PIERCE", "VOID LANCE FLURRY", "CELESTIAL RIFT COLLAPSE" },
            { "400% Chrono Thrust", "505% Pull + Haste + Crit", "1090% Astral Impalement" },
            { 7.5f, 12.0f, 21.0f }, 124.0f, 500.0f, 1090.0f
        },
        {
            UnitType::HeroOffMale05, "Dorian Sunwarden", "DORIAN", false, 177, 1.041f, 1.00f,
            UnitRoleCat::Support, "SUPPORT · CLERIC", "Solar Benediction", "Holy Ward", "Sunlit Hymn",
            GeneralElement::Light, 2, false, "SUNWARDEN STAFF", "Dawnbringer Rod",
            17600.0f, 260.0f, 235.0f, 0.92f, 245.0f, 200.0f, 66.0f,
            13, 5, 0, 1, 3, 9, "SOLAR ARCHON",
            Color4(0.95f, 0.84f, 0.42f), Color4(1.00f, 0.96f, 0.72f),
            Color4(0.90f, 0.86f, 0.74f), Color4(0.72f, 0.54f, 0.18f), Color4(1.00f, 0.88f, 0.32f), Color4(1.00f, 0.88f, 0.36f),
            { "DAWN MENDING PULSE", "SOLAR WARD AEGIS", "GOLDEN HYMN OF LIFE" },
            { "1700+8% Team Heal + +ARM", "+45% Team DMG & Shield", "3400+15% Heal + Cleanse" },
            { 7.5f, 12.5f, 20.5f }, 75.0f, 310.0f, 680.0f
        },
        {
            UnitType::HeroOffMale06, "Lucian Ashbrand", "LUCIAN", false, 180, 1.059f, 1.03f,
            UnitRoleCat::MainDps, "MAIN DPS · BLADE", "Cinder Cleave", "Pyre Surge", "Inferno Reckoning",
            GeneralElement::Pyro, 0, false, "ASH CLAYMORE", "Cinderclaw Claymore",
            18200.0f, 290.0f, 455.0f, 0.78f, 220.0f, 64.0f, 70.0f,
            5, 1, 10, 1, 8, 10, "DEMON-KIN",
            Color4(0.24f, 0.16f, 0.16f), Color4(1.00f, 0.42f, 0.18f),
            Color4(0.42f, 0.22f, 0.22f), Color4(0.68f, 0.16f, 0.14f), Color4(1.00f, 0.56f, 0.22f), Color4(1.00f, 0.40f, 0.24f),
            { "CINDER BLADE ARC", "PYRE OVERDRIVE", "ASHEN APOCALYPSE" },
            { "420% Fire Cleave", "520% Flame Dash + +40% DMG", "1130% Hellfire Slash" },
            { 7.5f, 12.0f, 21.5f }, 125.0f, 510.0f, 1130.0f
        },
        {
            UnitType::HeroOffMale07, "Bram Ironhide", "BRAM", false, 185, 1.088f, 1.14f,
            UnitRoleCat::Tank, "VANGUARD · TANK", "Bastion Slam", "Iron Taunt", "Fortress Wall",
            GeneralElement::Geo, 3, true, "CITADEL WARMAUL", "Citadel Warmaul",
            24600.0f, 480.0f, 325.0f, 0.94f, 210.0f, 60.0f, 58.0f,
            15, 7, 7, 1, 9, 11, "ROCK DWARF",
            Color4(0.46f, 0.42f, 0.38f), Color4(0.92f, 0.76f, 0.34f),
            Color4(0.56f, 0.52f, 0.46f), Color4(0.32f, 0.24f, 0.18f), Color4(0.96f, 0.74f, 0.26f), Color4(0.96f, 0.68f, 0.24f),
            { "BASTION SHIELD SLAM", "IRONWALL PHALANX", "EARTHFORGE TITAN GUARD" },
            { "340%ATK+240%ARM Stun", "+120 ARM + 450 Wall Repair", "780%ATK+400%ARM Quake" },
            { 8.0f, 13.5f, 22.0f }, 110.0f, 360.0f, 780.0f
        },
        {
            UnitType::HeroOffMale08, "Alaric Stormcrow", "ALARIC", false, 190, 1.118f, 1.04f,
            UnitRoleCat::Control, "MAGE · CONTROL", "Gale Vortex", "Tempest Bind", "Sky Maelstrom",
            GeneralElement::Wind, 2, false, "STORMCROW ROD", "Galeweaver Crozier",
            16000.0f, 230.0f, 375.0f, 0.84f, 260.0f, 215.0f, 68.0f,
            13, 5, 6, 9, 10, 12, "RAVEN-KIN",
            Color4(0.28f, 0.36f, 0.42f), Color4(0.46f, 0.96f, 0.80f),
            Color4(0.22f, 0.42f, 0.48f), Color4(0.10f, 0.22f, 0.28f), Color4(0.44f, 0.98f, 0.82f), Color4(0.32f, 0.96f, 0.76f),
            { "GALE TORNADO PULSE", "TEMPEST WIND BIND", "SOVEREIGN HURRICANE" },
            { "365% Pull + Heavy Slow", "455% AoE Wind Stun 2.2s", "940% Sky Maelstrom" },
            { 7.5f, 12.5f, 21.0f }, 100.0f, 460.0f, 940.0f
        },
        {
            UnitType::HeroOffMale09, "Cassian Dreadspear", "CASSIAN", false, 193, 1.135f, 1.07f,
            UnitRoleCat::SubDps, "SUB-DPS · TRIDENT", "Tide Impale", "Abyssal Surge", "Maelstrom Lance",
            GeneralElement::Hydro, 4, false, "ABYSS TRIDENT", "Leviathan Trident",
            19200.0f, 320.0f, 400.0f, 0.80f, 235.0f, 86.0f, 68.0f,
            13, 1, 0, 1, 11, 13, "TRITON",
            Color4(0.16f, 0.32f, 0.56f), Color4(0.42f, 0.90f, 1.00f),
            Color4(0.24f, 0.52f, 0.76f), Color4(0.10f, 0.22f, 0.42f), Color4(0.46f, 0.90f, 1.00f), Color4(0.24f, 0.78f, 1.00f),
            { "TRIDENT SURGE", "ABYSSAL WAVE SWEEP", "LEVIATHAN DELUGE" },
            { "370% Hydro Pierce + Slow", "465% Wave AoE + Team Heal", "980% Sea God's Wrath" },
            { 7.5f, 12.5f, 21.0f }, 116.0f, 450.0f, 980.0f
        },
        {
            UnitType::HeroOffMale10, "Garrick Lionmane", "GARRICK", false, 197, 1.159f, 1.18f,
            UnitRoleCat::Tank, "VANGUARD · PALADIN", "Lionheart Guard", "Solar Taunt", "Citadel Aegis",
            GeneralElement::Light, 0, true, "LIONGUARD BLADE", "Lionguard Greatsword",
            26000.0f, 510.0f, 345.0f, 0.88f, 215.0f, 64.0f, 60.0f,
            5, 1, 0, 1, 12, 14, "LION-KIN",
            Color4(0.86f, 0.72f, 0.28f), Color4(1.00f, 0.94f, 0.62f),
            Color4(0.92f, 0.86f, 0.64f), Color4(0.68f, 0.20f, 0.16f), Color4(1.00f, 0.86f, 0.26f), Color4(1.00f, 0.88f, 0.36f),
            { "LIONGUARD CLEAVE", "RADIANT CITADEL AEGIS", "IMMORTAL GOLDEN ROAR" },
            { "355%ATK+250%ARM Strike", "Army Shield + +130 Armor", "820%ATK+420%ARM Burst" },
            { 8.0f, 13.5f, 22.0f }, 112.0f, 370.0f, 820.0f
        },
        {
            UnitType::HeroOffMale11, "Valkor Frostgiant", "VALKOR", false, 202, 1.188f, 1.20f,
            UnitRoleCat::Control, "COLOSSUS · CONTROL", "Glacial Crush", "Rime Prison", "Absolute Winter",
            GeneralElement::Frost, 3, false, "FROST TITANMAUL", "Permafrost Titanmaul",
            23600.0f, 430.0f, 390.0f, 0.94f, 220.0f, 68.0f, 58.0f,
            15, 7, 7, 1, 13, 15, "FROST GIANT",
            Color4(0.76f, 0.88f, 0.98f), Color4(0.45f, 0.92f, 1.00f),
            Color4(0.46f, 0.64f, 0.82f), Color4(0.18f, 0.30f, 0.48f), Color4(0.72f, 0.96f, 1.00f), Color4(0.52f, 0.92f, 1.00f),
            { "PERMAFROST HAMMER", "GLACIAL ICE PRISON", "ETERNAL WINTER IMPACT" },
            { "380% Frozen Slam + Slow", "485% 2.6s AoE Deep Freeze", "990% Glacial Shatter" },
            { 8.0f, 13.0f, 22.0f }, 108.0f, 470.0f, 990.0f
        },
        {
            UnitType::HeroOffMale12, "Magnus Titanborn", "MAGNUS", false, 208, 1.224f, 1.24f,
            UnitRoleCat::MainDps, "TITAN · DESTRUCTION", "Titan Halberd", "Magma Cleave", "Worldbreaker Finale",
            GeneralElement::Pyro, 4, false, "TITAN HALBERD", "Titanforge Halberd",
            22400.0f, 380.0f, 480.0f, 0.84f, 235.0f, 88.0f, 62.0f,
            13, 1, 10, 1, 14, 16, "DRAGON-KIN",
            Color4(0.40f, 0.14f, 0.12f), Color4(1.00f, 0.56f, 0.18f),
            Color4(0.74f, 0.24f, 0.18f), Color4(0.42f, 0.10f, 0.10f), Color4(1.00f, 0.72f, 0.22f), Color4(1.00f, 0.40f, 0.24f),
            { "TITANFORGE SWEEP", "VOLCANIC SUNDER", "WORLDBREAKER SUPERNOVA" },
            { "430% Heavy Fire Halberd", "535% +60% ATK Self-Fury", "1160% Titanic Pyro Ult" },
            { 8.0f, 12.5f, 22.0f }, 128.0f, 525.0f, 1160.0f
        }
    }};
    return kSpecs;
}

inline const OffBannerGeneralSpec* GetOffBannerGeneralSpec(UnitType t) {
    for (const auto& sp : GetOffBannerGeneralSpecs()) {
        if (sp.type == t) return &sp;
    }
    return nullptr;
}

inline int GetGeneralHeightCm(UnitType t) {
    if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) return sp->heightCm;
    switch (t) {
        case UnitType::HeroGrimIronbeard:  return 154;
        case UnitType::HeroYume:           return 156;
        case UnitType::HeroChronoTraveler: return 161;
        case UnitType::HeroEmpressXuanYu:  return 168;
        case UnitType::HeroLadyZephyr:     return 171;
        case UnitType::HeroCaptainLyra:    return 174;
        case UnitType::HeroSirGalahad:     return 183;
        case UnitType::HeroLordDave:       return 188;
        default:                           return 170;
    }
}

inline float GetGeneralHeightScale(UnitType t) {
    if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) return sp->heightScale;
    return (float)GetGeneralHeightCm(t) / 170.0f;
}

inline bool IsGeneralFemale(UnitType t) {
    if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) return sp->isFemale;
    return t == UnitType::HeroEmpressXuanYu || t == UnitType::HeroLadyZephyr ||
           t == UnitType::HeroCaptainLyra || t == UnitType::HeroChronoTraveler ||
           t == UnitType::HeroYume;
}

inline GeneralElementInfo GetGeneralElementInfoByElem(GeneralElement el) {
    switch (el) {
        case GeneralElement::Hydro:   return { GeneralElement::Hydro,   "HYDRO",   "HYD", "Azure Tide (+15% Heal & Shield)",     Color4(0.24f, 0.78f, 1.00f), Color4(0.06f, 0.22f, 0.34f, 0.96f) };
        case GeneralElement::Light:   return { GeneralElement::Light,   "LIGHT",   "LGT", "Solar Aegis (+15% Armor & Guard)",     Color4(1.00f, 0.88f, 0.36f), Color4(0.28f, 0.22f, 0.06f, 0.96f) };
        case GeneralElement::Frost:   return { GeneralElement::Frost,   "FROST",   "FRS", "Glacial Gale (+15% Chill & Freeze)",  Color4(0.52f, 0.92f, 1.00f), Color4(0.08f, 0.24f, 0.32f, 0.96f) };
        case GeneralElement::Wind:    return { GeneralElement::Wind,    "WIND",    "WND", "Tempest Wing (+15% SPD & Crit)",      Color4(0.32f, 0.96f, 0.76f), Color4(0.06f, 0.24f, 0.20f, 0.96f) };
        case GeneralElement::Geo:     return { GeneralElement::Geo,     "GEO",     "GEO", "Earthforge (+15% Stun & Repair)",     Color4(0.96f, 0.68f, 0.24f), Color4(0.26f, 0.16f, 0.06f, 0.96f) };
        case GeneralElement::Pyro:    return { GeneralElement::Pyro,    "PYRO",    "PYR", "Solar Flame (+15% Burst & Cleave)",   Color4(1.00f, 0.40f, 0.24f), Color4(0.30f, 0.10f, 0.08f, 0.96f) };
        case GeneralElement::Chrono:  return { GeneralElement::Chrono,  "CHRONO",  "CHR", "Paradox Rift (+15% Crit DMG & Haste)",Color4(0.76f, 0.44f, 1.00f), Color4(0.20f, 0.09f, 0.30f, 0.96f) };
        case GeneralElement::Blossom: return { GeneralElement::Blossom, "BLOSSOM", "BLS", "Petal Harmony (+18% Heal & ATK+)",    Color4(1.00f, 0.58f, 0.82f), Color4(0.28f, 0.10f, 0.20f, 0.96f) };
        default:                      return { GeneralElement::Physical,"PHYSICAL","PHY", "Steel Might",                         Color4(0.80f, 0.84f, 0.92f), Color4(0.14f, 0.16f, 0.22f, 0.96f) };
    }
}

inline GeneralElementInfo GetGeneralElementInfo(UnitType t) {
    if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) {
        return GetGeneralElementInfoByElem(sp->element);
    }
    switch (t) {
        case UnitType::HeroEmpressXuanYu:  return GetGeneralElementInfoByElem(GeneralElement::Hydro);
        case UnitType::HeroSirGalahad:     return GetGeneralElementInfoByElem(GeneralElement::Light);
        case UnitType::HeroLadyZephyr:     return GetGeneralElementInfoByElem(GeneralElement::Frost);
        case UnitType::HeroCaptainLyra:    return GetGeneralElementInfoByElem(GeneralElement::Wind);
        case UnitType::HeroGrimIronbeard:  return GetGeneralElementInfoByElem(GeneralElement::Geo);
        case UnitType::HeroLordDave:       return GetGeneralElementInfoByElem(GeneralElement::Pyro);
        case UnitType::HeroChronoTraveler: return GetGeneralElementInfoByElem(GeneralElement::Chrono);
        case UnitType::HeroYume:           return GetGeneralElementInfoByElem(GeneralElement::Blossom);
        default:                           return GetGeneralElementInfoByElem(GeneralElement::Physical);
    }
}

inline UnitRoleInfo GetUnitKuroRoleInfo(UnitType t) {
    if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) {
        return { sp->roleCat, sp->roleTitle, sp->tag1, sp->tag2, sp->tag3, GetGeneralElementInfoByElem(sp->element).color, false };
    }
    if (t == UnitType::Miner || t == UnitType::GoldCaravan || t == UnitType::ArcaneAirship || t == UnitType::TreasuryMint || IsShopEcoUnit(t) || t == UnitType::SubMaiden20) {
        return { UnitRoleCat::Economy, (t == UnitType::SubMaiden20 ? "TREASURY ALCHEMIST" : "ECO HARVESTER"), "Gold Yield", "Tempo Engine", "Resource Scaling", Color4(1.0f, 0.84f, 0.24f), true };
    }
    if (IsSubMaidenUnit(t)) {
        return { UnitRoleCat::Support, "SUPPORT · MAIDEN", "Squad Heal", "Aura Ward", "Cleanse / Buff", Color4(0.35f, 0.96f, 0.58f), false };
    }
    if (t == UnitType::HeroEmpressXuanYu) {
        return { UnitRoleCat::Support, "SUPPORT · MAGE", "Sanctuary Heal", "Jade Decree +ATK", "Grimoire Mend", Color4(0.35f, 0.96f, 0.58f), false };
    }
    if (t == UnitType::HeroYume) {
        return { UnitRoleCat::Support, "SUPPORT · HEALER", "Dream Heal", "Massive +ATK%", "Tiny Direct DMG", Color4(0.98f, 0.56f, 0.78f), false };
    }
    if (t == UnitType::HeroLadyZephyr) {
        return { UnitRoleCat::Control, "MAGE · CONTROL", "Frost Staff", "Glacial Freeze", "AoE Permafrost", Color4(0.52f, 0.92f, 1.00f), false };
    }
    if (t == UnitType::Priest || t == UnitType::BattleMedic || t == UnitType::ShieldSmith ||
        t == UnitType::WarDrummer || t == UnitType::Bannerman || t == UnitType::StandardBearer ||
        t == UnitType::Chaplain || t == UnitType::SupplyQuartermaster || t == UnitType::SunCleric ||
        t == UnitType::ShopArcaneBard || t == UnitType::ShopSacredHierophant ||
        t == UnitType::FemaleLotusNun || t == UnitType::FemaleWarDiva) {
        return { UnitRoleCat::Support, "SUPPORT & HEALER", "Squad Heal", "Aura Amplify", "Sanctuary", Color4(0.35f, 0.96f, 0.58f), false };
    }
    if (t == UnitType::IceMage || t == UnitType::TempestMage || t == UnitType::Alchemist ||
        t == UnitType::SupportThrower || t == UnitType::PlagueChemist || t == UnitType::FrostSentinel ||
        t == UnitType::ShopVenomAlchemist || t == UnitType::ShopChronoArbiter || t == UnitType::ChronoMage ||
        t == UnitType::HeroChronoTraveler ||
        t == UnitType::UltimateFrostArchon || t == UnitType::UltimateTempestSovereign ||
        t == UnitType::ZombieWarlock || t == UnitType::Necromancer || t == UnitType::VampireBloodMage) {
        return { UnitRoleCat::Control, "CROWD CONTROL", "Chill / Stun", "Debuff Field", "Zone Control", Color4(0.42f, 0.86f, 1.00f), false };
    }
    if (t == UnitType::Knight || t == UnitType::HeavyKnight || t == UnitType::Paladin ||
        t == UnitType::AegisKnight || t == UnitType::SentinelWarden || t == UnitType::SpearPhalanx ||
        t == UnitType::Shieldbreaker || t == UnitType::AscendedKnight || t == UnitType::UltimateHeavyBulwark ||
        t == UnitType::UltimatePaladinExarch || t == UnitType::HeroSirGalahad || t == UnitType::HeroLordDave ||
        t == UnitType::ZombieTank || t == UnitType::UndeadBoneShielder || t == UnitType::UndeadIroncladColossus ||
        t == UnitType::UndeadDreadBastion || t == UnitType::UndeadAbyssalBulwark) {
        return { UnitRoleCat::Tank, "VANGUARD TANK", "Frontline Guard", "DMG Mitigation", "Wall Hold", Color4(0.36f, 0.72f, 1.00f), false };
    }
    if (t == UnitType::Pyromancer || t == UnitType::Crossbowman || t == UnitType::Ballista ||
        t == UnitType::LongbowSniper || t == UnitType::SkyRider || t == UnitType::Valkyrie ||
        t == UnitType::ShopDragonfireArtillery || t == UnitType::ShopPhoenixSkyLord ||
        t == UnitType::ShopStormFalconRider || t == UnitType::FemaleFlameMaiden ||
        t == UnitType::FemaleSkyGryphoness || t == UnitType::FemaleDawnValkyrie ||
        t == UnitType::UltimateDragonEmperor || t == UnitType::UltimateValkyrieSeraph ||
        t == UnitType::ExplosiveBarrel || t == UnitType::Cannonball) {
        return { UnitRoleCat::SubDps, "AOE / SUB-DPS", "Splash Cleave", "Ranged Volley", "Wave Clear", Color4(1.00f, 0.56f, 0.24f), false };
    }
    if (IsWuVillageUnit(t)) {
        int wuIdx = static_cast<int>(t) - static_cast<int>(UnitType::StageTroop017);
        if ((wuIdx % 3) == 0) return { UnitRoleCat::Tank,    "VANGUARD TANK",  "9-Skill Kit", "Thorns Reflect", "Boss Guard", Color4(0.36f, 0.72f, 1.00f), false };
        if ((wuIdx % 3) == 1) return { UnitRoleCat::MainDps, "MAIN DPS",       "9-Skill Kit", "85% Pierce",     "Anti-Jiangshi", Color4(1.00f, 0.34f, 0.44f), false };
        return                       { UnitRoleCat::Control, "CROWD CONTROL",  "9-Skill Kit", "Domain Slow",    "Self-Mend", Color4(0.42f, 0.86f, 1.00f), false };
    }
    return { UnitRoleCat::MainDps, "MAIN DPS", "Single-Target", "Crit Burst", "Duelist", Color4(1.00f, 0.34f, 0.44f), false };
}

inline const char* GetTierPhaseModeLabel(int phaseMode) {
    switch (phaseMode) {
        case 1: return "EARLY-GAME";
        case 2: return "MID-GAME";
        case 3: return "ENDGAME";
        default: return "OVERALL";
    }
}

// Shifts Unit Tier Rank across Overall / Early-Game / Mid-Game / Endgame (like competitive tier websites)
inline TierRank GetUnitTierRankForPhase(UnitType t, int phaseMode, int variantBossMode = 0) {
    TierRank base = GetUnitTierRank(t, variantBossMode);
    if (phaseMode <= 0 || phaseMode > 3) return base;
    int r = static_cast<int>(base); // 0=D .. 8=SSS
    int f = GetUnitFactionKind(t);

    if (f == 0) { // HUMAN KINGDOM
        if (IsWuVillageUnit(t)) return GetUnitTierRank(t); // Wu Village members exclusively occupy SS/SSS across all phases!
        constexpr int kMaxNonWuRank = static_cast<int>(TierRank::SPlus);
        if (IsSubMaidenUnit(t)) {
            if (phaseMode == 1 && t == UnitType::SubMaiden20) return TierRank::SPlus;
            return base;
        }
        UnitRoleInfo role = GetUnitKuroRoleInfo(t);
        if (phaseMode == 1) { // EARLY-GAME: cheap units & Economy rule; capped <= S+
            if (t == UnitType::Miner || t == UnitType::GoldCaravan || t == UnitType::ArcaneAirship || IsShopEcoUnit(t)) {
                return TierRank::SPlus;
            }
            if (t == UnitType::TreasuryMint) return TierRank::S;
            if (t == UnitType::Knight || t == UnitType::Crossbowman) return TierRank::S;
            if (t == UnitType::StandardBearer || t == UnitType::IceMage || t == UnitType::Pyromancer) return TierRank::APlus;
            if (t == UnitType::HeavyKnight || t == UnitType::Paladin || t == UnitType::Halberdier || t == UnitType::MountedKnight) return TierRank::A;
            if (t == UnitType::ColossusCyclops || GetUltimateTroopSpec(t)) return TierRank::B;
            if (IsGeneralUnitType(t)) return TierRank::B;
            if (role.category == UnitRoleCat::Support) r = std::min(kMaxNonWuRank, r + 1);
            else r = std::max(0, r - 2);
            return static_cast<TierRank>(std::clamp(r, 0, kMaxNonWuRank));
        }
        if (phaseMode == 2) { // MID-GAME: Act 2-5 bruisers, mages, flyers, buffers peak (<= S+)
            if (t == UnitType::Miner) return TierRank::B;
            if (t == UnitType::GoldCaravan || t == UnitType::TreasuryMint || t == UnitType::ArcaneAirship) return TierRank::S;
            if (t == UnitType::HeavyKnight || t == UnitType::Paladin || t == UnitType::IceMage ||
                t == UnitType::Pyromancer || t == UnitType::Assassin || t == UnitType::SkyRider ||
                t == UnitType::Valkyrie || t == UnitType::WarDrummer || t == UnitType::AegisKnight) return TierRank::S;
            if (IsGeneralUnitType(t)) return TierRank::SPlus;
            if (t == UnitType::ColossusCyclops || GetUltimateTroopSpec(t)) return TierRank::A;
            return static_cast<TierRank>(std::clamp(r, 0, kMaxNonWuRank));
        }
        // ENDGAME: capped strictly <= S+ so Ngô Gia Thôn retains exclusive SS/SSS supremacy
        if (t == UnitType::Miner || t == UnitType::Knight || t == UnitType::Cannonball || t == UnitType::ExplosiveBarrel) return TierRank::D;
        if (t == UnitType::StandardBearer || t == UnitType::Crossbowman || t == UnitType::SpearPhalanx) return TierRank::C;
        if (GetUltimateTroopSpec(t) || IsGeneralUnitType(t) || t == UnitType::ColossusCyclops) {
            r = std::min(kMaxNonWuRank, r + 1);
        }
        return static_cast<TierRank>(std::clamp(r, 0, kMaxNonWuRank));
    }

    // UNDEAD & VAMPIRE PHASE SCALING
    if (phaseMode == 1) { // Early-Game threat: fast/cheap raiders rank higher; late-act bosses drop
        if (t == UnitType::ZombieStandard || t == UnitType::ZombieSprint || t == UnitType::ZombieHorn ||
            t == UnitType::UndeadPlagueRat || t == UnitType::VampireThrall || t == UnitType::VampireBatStalker)
            return TierRank::S;
        if (t == UnitType::ZombieArcher || t == UnitType::VampireCrossbow || t == UnitType::UndeadCryptHound)
            return TierRank::APlus;
        if (r >= 6) r -= 3;
        return static_cast<TierRank>(std::clamp(r, 0, 8));
    }
    if (phaseMode == 2) { // Mid-Game threat: Necromancers, Jiangshi mid-tiers, Mini-Bosses
        if (t == UnitType::Necromancer || t == UnitType::ZombieTank || t == UnitType::VampireNightmare ||
            t == UnitType::VampireBloodMage) return TierRank::S;
        return static_cast<TierRank>(std::clamp(r, 0, 8));
    }
    // Endgame threat: Apex Jiangshis, Act 6+, Progenitor Vampires, Lords
    if (r <= 2) return TierRank::D;
    return static_cast<TierRank>(std::clamp(r, 0, 8));
}

// ============================================================================
// ROYAL CITADEL NON-LINEAR 3-SKILL SCALING
// ============================================================================
struct UnitSkillScaleProfile {
    int level;                // Rounded average / crown tracking (0..10)
    int levelBasic;           // Skill Slot 0: Basic / Extraction (0..10)
    int levelRes;             // Skill Slot 1: Resonance E / Production (0..10)
    int levelBurst;           // Skill Slot 2: Liberation Q / Mint Burst (0..10)
    int totalLevel;           // Sum of 3 skill ranks (0..30)
    const char* coreRank;     // "BASE", "CORE-D".."CORE-S", "TRIPLE-CRN"
    float basicMult;          // [I] Basic Attack / Core Strike multiplier
    float resonanceMult;      // [II] Active Resonance Skill / Heal / Buff / Mint multiplier
    float liberationMult;     // [III] Forte Liberation / Ultimate / Aura Burst multiplier
    float ecoYieldMult;       // Economy Gold Yield & Bag Carry multiplier (from Slot 0)
    float ecoProdMult;        // Economy Production / Mining Rate multiplier (from Slot 1)
    float ecoMoveMult;        // Economy Transit Move Speed multiplier (from Slot 2)
    float traceCritRate;      // +Crit Rate from Breakthrough Traces (totalLv >= 6 / 22)
    float traceCritDmg;       // +Crit DMG from Breakthrough Traces (totalLv >= 14 / 30)
    float tracePierce;        // +Armor Pierce from Breakthrough Traces (totalLv >= 14 / 30)
    float traceAtkSpd;        // +Attack Speed / Haste from Trace III (totalLv >= 22)
    float cooldownHaste;      // Active Ability Cooldown Reduction ratio (0..0.28)
    float skillDmgBonus;      // +Skill [E] DMG % (Skill E DMG %)
    float burstDmgBonus;      // +Burst [Q] DMG % (Burst Q DMG %)
    float healPowerBonus;     // +Outgoing Healing % (Gacha Outgoing Heal / BA Healing)
    float apexAmplify;        // Triple Crown (Lv.10/10/10) Final Resonance Amplify (1.0 or 1.15)
    bool hasTrace1;           // totalLevel >= 6
    bool hasTrace2;           // totalLevel >= 14
    bool hasTrace3;           // totalLevel >= 22
    bool isCrowned;           // Triple Crowned (10/10/10 -> 30/30)
    const char* kitNames[4];  // [0]=Basic, [1]=Resonance E, [2]=Liberation Q, [3]=Core Traces
};

inline UnitSkillScaleProfile GetKuroHoyoSkillProfile(UnitType t, int rawBasic, int rawRes, int rawBurst) {
    int lv0 = std::clamp(rawBasic, 0, 12);
    int lv1 = std::clamp(rawRes,   0, 12);
    int lv2 = std::clamp(rawBurst, 0, 12);
    int totLv = std::min(10, lv0) + std::min(10, lv1) + std::min(10, lv2);
    int avgLv = (totLv + 1) / 3;

    // Non-linear Action-RPG 13-tier baseline curves (soldiers & shared fallback)
    static const float kNormalCurve[13]     = { 1.00f, 1.08f, 1.16f, 1.26f, 1.37f, 1.49f, 1.62f, 1.77f, 1.93f, 2.10f, 2.30f, 2.52f, 2.76f };
    static const float kResonanceCurve[13]  = { 1.00f, 1.09f, 1.19f, 1.30f, 1.43f, 1.57f, 1.72f, 1.90f, 2.10f, 2.32f, 2.56f, 2.82f, 3.10f };
    static const float kLiberationCurve[13] = { 5.05f, 5.52f, 6.05f, 6.65f, 7.35f, 8.15f, 9.05f, 10.05f, 11.15f, 12.35f, 13.70f, 15.10f, 16.65f };

    // Distinct per-General 13-tier curves (Lv 0..10 base + Lv 11..12 via Duplicate Talents; S3 strictly >500% at Lv1/10 & strictly rising)
    static const float kXuanYuBasic[13]  = { 1.00f, 1.06f, 1.13f, 1.20f, 1.28f, 1.37f, 1.47f, 1.58f, 1.70f, 1.84f, 2.00f, 2.16f, 2.34f };
    static const float kXuanYuRes[13]    = { 1.00f, 1.10f, 1.21f, 1.34f, 1.48f, 1.64f, 1.82f, 2.02f, 2.24f, 2.48f, 2.76f, 3.04f, 3.35f };
    static const float kXuanYuBurst[13]  = { 5.10f, 5.60f, 6.16f, 6.78f, 7.48f, 8.26f, 9.14f, 10.12f, 11.20f, 12.40f, 13.72f, 15.10f, 16.60f };

    static const float kGalahadBasic[13] = { 1.00f, 1.07f, 1.15f, 1.24f, 1.34f, 1.45f, 1.57f, 1.70f, 1.84f, 2.00f, 2.18f, 2.36f, 2.56f };
    static const float kGalahadRes[13]   = { 1.00f, 1.07f, 1.15f, 1.24f, 1.34f, 1.45f, 1.58f, 1.72f, 1.88f, 2.06f, 2.26f, 2.48f, 2.72f };
    static const float kGalahadBurst[13] = { 5.05f, 5.42f, 5.84f, 6.32f, 6.86f, 7.46f, 8.14f, 8.90f, 9.74f, 10.68f, 11.72f, 12.82f, 14.00f };

    static const float kZephyrBasic[13]  = { 1.00f, 1.05f, 1.11f, 1.18f, 1.26f, 1.35f, 1.45f, 1.56f, 1.68f, 1.82f, 1.98f, 2.15f, 2.32f };
    static const float kZephyrRes[13]    = { 1.04f, 1.15f, 1.28f, 1.42f, 1.58f, 1.76f, 1.96f, 2.18f, 2.42f, 2.68f, 2.98f, 3.30f, 3.64f };
    static const float kZephyrBurst[13]  = { 5.25f, 5.78f, 6.38f, 7.05f, 7.80f, 8.64f, 9.58f, 10.62f, 11.78f, 13.06f, 14.48f, 15.96f, 17.56f };

    static const float kLyraBasic[13]    = { 1.06f, 1.16f, 1.28f, 1.41f, 1.56f, 1.72f, 1.90f, 2.10f, 2.32f, 2.56f, 2.84f, 3.12f, 3.42f };
    static const float kLyraRes[13]      = { 1.00f, 1.09f, 1.19f, 1.30f, 1.42f, 1.56f, 1.72f, 1.90f, 2.10f, 2.32f, 2.56f, 2.82f, 3.10f };
    static const float kLyraBurst[13]    = { 5.30f, 5.86f, 6.48f, 7.18f, 7.96f, 8.84f, 9.82f, 10.90f, 12.10f, 13.42f, 14.88f, 16.42f, 18.08f };

    static const float kGrimBasic[13]    = { 1.00f, 1.08f, 1.17f, 1.27f, 1.38f, 1.50f, 1.63f, 1.78f, 1.94f, 2.12f, 2.32f, 2.54f, 2.78f };
    static const float kGrimRes[13]      = { 1.02f, 1.12f, 1.24f, 1.37f, 1.51f, 1.67f, 1.84f, 2.04f, 2.26f, 2.50f, 2.76f, 3.05f, 3.36f };
    static const float kGrimBurst[13]    = { 5.15f, 5.66f, 6.22f, 6.84f, 7.52f, 8.28f, 9.12f, 10.04f, 11.06f, 12.18f, 13.42f, 14.74f, 16.16f };

    static const float kDaveBasic[13]    = { 1.04f, 1.13f, 1.23f, 1.34f, 1.47f, 1.61f, 1.77f, 1.94f, 2.13f, 2.34f, 2.58f, 2.84f, 3.12f };
    static const float kDaveRes[13]      = { 1.02f, 1.13f, 1.25f, 1.38f, 1.53f, 1.70f, 1.88f, 2.09f, 2.32f, 2.58f, 2.86f, 3.16f, 3.48f };
    static const float kDaveBurst[13]    = { 5.60f, 6.22f, 6.90f, 7.68f, 8.56f, 9.54f, 10.64f, 11.86f, 13.22f, 14.72f, 16.38f, 18.14f, 20.06f };

    static const float kNeneBasic[13]    = { 1.02f, 1.11f, 1.21f, 1.32f, 1.44f, 1.57f, 1.72f, 1.88f, 2.06f, 2.26f, 2.48f, 2.72f, 2.98f };
    static const float kNeneRes[13]      = { 1.00f, 1.10f, 1.21f, 1.33f, 1.47f, 1.62f, 1.79f, 1.98f, 2.19f, 2.42f, 2.68f, 2.96f, 3.26f };
    static const float kNeneBurst[13]    = { 5.40f, 5.98f, 6.64f, 7.38f, 8.20f, 9.12f, 10.14f, 11.28f, 12.54f, 13.94f, 15.48f, 17.14f, 18.92f };

    static const float kYumeBasic[13]    = { 0.40f, 0.42f, 0.45f, 0.48f, 0.51f, 0.54f, 0.57f, 0.61f, 0.65f, 0.69f, 0.74f, 0.78f, 0.82f };
    static const float kYumeRes[13]      = { 1.08f, 1.20f, 1.34f, 1.50f, 1.68f, 1.88f, 2.10f, 2.34f, 2.60f, 2.90f, 3.22f, 3.56f, 3.92f };
    static const float kYumeBurst[13]    = { 5.10f, 5.62f, 6.20f, 6.86f, 7.60f, 8.42f, 9.34f, 10.36f, 11.48f, 12.72f, 14.08f, 15.52f, 17.08f };

    static const float kEcoYieldCurve[11]   = { 1.00f, 1.10f, 1.21f, 1.34f, 1.50f, 1.66f, 1.84f, 2.06f, 2.28f, 2.54f, 2.85f };
    static const float kEcoProdCurve[11]    = { 1.00f, 1.08f, 1.17f, 1.27f, 1.40f, 1.53f, 1.68f, 1.85f, 2.03f, 2.22f, 2.45f };
    static const float kEcoMoveCurve[11]    = { 1.00f, 1.05f, 1.11f, 1.17f, 1.25f, 1.33f, 1.41f, 1.50f, 1.60f, 1.70f, 1.82f };
    static const char* kRankLetters[11]     = { "BASE", "CORE-D", "CORE-C", "TRACE-I", "CORE-B", "CORE-B+", "TRACE-II", "CORE-A", "CORE-S", "TRACE-III", "CROWN" };

    const float* cBasic = kNormalCurve;
    const float* cRes   = kResonanceCurve;
    const float* cBurst = kLiberationCurve;
    float critRateMul = 1.0f, critDmgMul = 1.0f, pierceAdd = 0.0f, atkSpdAdd = 0.0f, hasteAdd = 0.0f;
    float skillStepPct = 0.045f, burstStepPct = 0.060f, healStepPct = 0.035f;

    switch (t) {
        case UnitType::HeroEmpressXuanYu:
            cBasic = kXuanYuBasic; cRes = kXuanYuRes; cBurst = kXuanYuBurst;
            healStepPct = 0.055f; hasteAdd = 0.03f; skillStepPct = 0.050f;
            break;
        case UnitType::HeroSirGalahad:
            cBasic = kGalahadBasic; cRes = kGalahadRes; cBurst = kGalahadBurst;
            burstStepPct = 0.048f; healStepPct = 0.042f;
            break;
        case UnitType::HeroLadyZephyr:
            cBasic = kZephyrBasic; cRes = kZephyrRes; cBurst = kZephyrBurst;
            skillStepPct = 0.062f; pierceAdd = 0.04f; hasteAdd = 0.02f;
            break;
        case UnitType::HeroCaptainLyra:
            cBasic = kLyraBasic; cRes = kLyraRes; cBurst = kLyraBurst;
            critRateMul = 1.45f; critDmgMul = 1.25f; atkSpdAdd = 0.06f; pierceAdd = 0.06f;
            break;
        case UnitType::HeroGrimIronbeard:
            cBasic = kGrimBasic; cRes = kGrimRes; cBurst = kGrimBurst;
            skillStepPct = 0.052f; pierceAdd = 0.05f;
            break;
        case UnitType::HeroLordDave:
            cBasic = kDaveBasic; cRes = kDaveRes; cBurst = kDaveBurst;
            burstStepPct = 0.078f; critDmgMul = 1.35f;
            break;
        case UnitType::HeroChronoTraveler:
            cBasic = kNeneBasic; cRes = kNeneRes; cBurst = kNeneBurst;
            critDmgMul = 1.50f; hasteAdd = 0.06f; pierceAdd = 0.05f;
            break;
        case UnitType::HeroYume:
            cBasic = kYumeBasic; cRes = kYumeRes; cBurst = kYumeBurst;
            healStepPct = 0.072f; hasteAdd = 0.05f; skillStepPct = 0.015f; burstStepPct = 0.020f;
            break;
        default:
            if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) {
                if (sp->roleCat == UnitRoleCat::MainDps) {
                    cBasic = kLyraBasic; cRes = kDaveRes; cBurst = kDaveBurst;
                    critRateMul = (sp->isFemale && sp->heightCm <= 150) ? 1.50f : 1.35f;
                    critDmgMul = 1.40f; burstStepPct = 0.074f; pierceAdd = 0.06f;
                } else if (sp->roleCat == UnitRoleCat::SubDps) {
                    cBasic = kLyraBasic; cRes = kLyraRes; cBurst = kLyraBurst;
                    critRateMul = 1.30f; critDmgMul = 1.25f; atkSpdAdd = 0.05f;
                } else if (sp->roleCat == UnitRoleCat::Tank) {
                    cBasic = kGalahadBasic; cRes = kGalahadRes; cBurst = kGalahadBurst;
                    healStepPct = 0.042f; burstStepPct = 0.050f;
                } else if (sp->roleCat == UnitRoleCat::Control) {
                    cBasic = kZephyrBasic; cRes = kZephyrRes; cBurst = kZephyrBurst;
                    skillStepPct = 0.062f; pierceAdd = 0.04f; hasteAdd = 0.03f;
                } else {
                    cBasic = kXuanYuBasic; cRes = kXuanYuRes; cBurst = kXuanYuBurst;
                    healStepPct = 0.060f; hasteAdd = 0.04f; skillStepPct = 0.050f;
                }
            }
            break;
    }

    UnitSkillScaleProfile P{};
    P.level      = avgLv;
    P.levelBasic = lv0;
    P.levelRes   = lv1;
    P.levelBurst = lv2;
    P.totalLevel = totLv;
    P.hasTrace1  = (totLv >= 6);
    P.hasTrace2  = (totLv >= 14);
    P.hasTrace3  = (totLv >= 22);
    P.isCrowned  = (lv0 >= 10 && lv1 >= 10 && lv2 >= 10);
    P.coreRank   = P.isCrowned ? "TRIPLE-CRN" : kRankLetters[std::clamp(avgLv, 0, 10)];

    P.apexAmplify    = P.isCrowned ? 1.15f : 1.00f;
    P.basicMult      = cBasic[lv0] * (lv0 >= 10 ? 1.06f : 1.0f) * P.apexAmplify;
    P.resonanceMult  = cRes[lv1]   * (lv1 >= 10 ? 1.06f : 1.0f) * P.apexAmplify;
    P.liberationMult = cBurst[lv2] * (lv2 >= 10 ? 1.06f : 1.0f) * P.apexAmplify;
    P.ecoYieldMult   = kEcoYieldCurve[std::min(10, lv0)] * P.apexAmplify;
    P.ecoProdMult    = kEcoProdCurve[std::min(10, lv1)]  * P.apexAmplify;
    P.ecoMoveMult    = kEcoMoveCurve[std::min(10, lv2)];

    P.traceCritRate = ((P.hasTrace1 ? 0.05f : 0.0f) + (P.hasTrace3 ? 0.05f : 0.0f)) * critRateMul;
    P.traceCritDmg  = ((P.hasTrace2 ? 0.18f : 0.0f) + (P.isCrowned ? 0.12f : 0.0f)) * critDmgMul;
    P.tracePierce   = (P.hasTrace2 ? 0.08f : 0.0f) + (P.isCrowned ? 0.07f : 0.0f) + (P.hasTrace1 ? pierceAdd : 0.0f);
    P.traceAtkSpd   = (P.hasTrace3 ? (0.12f + atkSpdAdd) : 0.0f);
    P.cooldownHaste = (P.hasTrace1 ? (0.08f + hasteAdd * 0.5f) : 0.0f)
                    + (P.hasTrace2 ? 0.07f : 0.0f)
                    + (P.hasTrace3 ? (0.07f + hasteAdd * 0.5f) : 0.0f)
                    + (P.isCrowned ? 0.06f : 0.0f);
    P.skillDmgBonus  = (float)lv1 * skillStepPct + (P.hasTrace2 ? 0.12f : 0.0f) + (P.isCrowned ? 0.15f : 0.0f);
    P.burstDmgBonus  = (float)lv2 * burstStepPct + (P.hasTrace3 ? 0.15f : 0.0f) + (P.isCrowned ? 0.18f : 0.0f);
    P.healPowerBonus = (float)lv1 * healStepPct + (P.hasTrace1 ? 0.10f : 0.0f);

    UnitRoleInfo role = GetUnitKuroRoleInfo(t);
    switch (role.category) {
        case UnitRoleCat::Economy:
            P.kitNames[0] = "I. Extraction Strike (Ore Yield & Carry Load)";
            P.kitNames[1] = "II. Resonance Production (Mine & Mint Speed)";
            P.kitNames[2] = "III. Liberation Mint Surge (Speed & Burst Gold)";
            P.kitNames[3] = "IV. Breakthrough Traces (Total Lv 6/14/22/30)";
            break;
        case UnitRoleCat::Support:
            P.kitNames[0] = "I. Sacred Conduit (Basic Attack Damage)";
            P.kitNames[1] = "II. Resonance Benediction (Heal & Armor Ward)";
            P.kitNames[2] = "III. Liberation Hymn (Squad DMG & Speed Aura)";
            P.kitNames[3] = "IV. Breakthrough Traces (Total Lv 6/14/22/30)";
            break;
        case UnitRoleCat::Tank:
            P.kitNames[0] = "I. Vanguard Cleave (Frontline Attack)";
            P.kitNames[1] = "II. Resonance Bulwark (Skill & Guard Power)";
            P.kitNames[2] = "III. Liberation Aegis (Burst Finisher Scale)";
            P.kitNames[3] = "IV. Breakthrough Traces (Total Lv 6/14/22/30)";
            break;
        case UnitRoleCat::Control:
            P.kitNames[0] = "I. Arcane Bolt (Elemental Auto Attack)";
            P.kitNames[1] = "II. Resonance Field (Acid / Chill / Slow)";
            P.kitNames[2] = "III. Liberation Domain (Flashbomb / Burst)";
            P.kitNames[3] = "IV. Breakthrough Traces (Total Lv 6/14/22/30)";
            break;
        case UnitRoleCat::SubDps:
            P.kitNames[0] = "I. Rapid Volley (Basic Multi-Strike)";
            P.kitNames[1] = "II. Resonance Barrage (Splash & Skill)";
            P.kitNames[2] = "III. Liberation Nova (AoE Finisher)";
            P.kitNames[3] = "IV. Breakthrough Traces (Total Lv 6/14/22/30)";
            break;
        default: // MainDps
            P.kitNames[0] = "I. Duelist Combo (Basic Attack)";
            P.kitNames[1] = "II. Resonance Thrust (Precision Skill)";
            P.kitNames[2] = "III. Liberation Execute (Burst Strike)";
            P.kitNames[3] = "IV. Breakthrough Traces (Total Lv 6/14/22/30)";
            break;
    }
    return P;
}

inline UnitSkillScaleProfile GetKuroHoyoSkillProfile(UnitType t, int rawUniformLevel) {
    return GetKuroHoyoSkillProfile(t, rawUniformLevel, rawUniformLevel, rawUniformLevel);
}

// Tactical Combat Power & Skill Kit Descriptor
struct GachaFandomKitDesc {
    const char* pathArchetype;
    const char* basicTag;
    const char* skillTag;
    const char* burstTag;
    const char* talentTag;
    float basicAtkPct;
    float skillAtkPct;
    float burstAtkPct;
};

inline GachaFandomKitDesc GetUnitGachaFandomKit(UnitType t, const UnitSkillScaleProfile& spf) {
    GachaFandomKitDesc k{};
    UnitRoleInfo r = GetUnitKuroRoleInfo(t);
    switch (t) {
        case UnitType::HeroEmpressXuanYu:
            k = { "EMPRESS · SUPPORT HARMONY", "Azure Silk Combo (105%)", "Jade Lotus Blessing (8s CD | 390%+Heal)", "Nine-Heavens Sanctuary (22s CD | 840%+Heal)", "Imperial Decree (+45% ATK + Team Heal)", 105.0f, 390.0f, 840.0f };
            break;
        case UnitType::HeroSirGalahad:
            k = { "VANGUARD · PRESERVATION TANK", "Lionheart Cleave (110%)", "Consecrated Slash (8s CD | 340%ATK+220%ARM)", "Immortal Sanctuary (22s CD | 740%ATK+420%ARM)", "Iron Phalanx (+85 ARM & Shield)", 110.0f, 340.0f, 740.0f };
            break;
        case UnitType::HeroLadyZephyr:
            k = { "CRYOMANCER · NIHILITY CC", "Frost Shard Bolt (95%)", "Glacial Burst (8s CD | 470% + 65% Chill)", "Absolute Permafrost (21s CD | 960% + Freeze)", "Frostwind Command (+35% SPD & Slow)", 95.0f, 470.0f, 960.0f };
            break;
        case UnitType::HeroCaptainLyra:
            k = { "SKYBREAKER · HUNT DPS", "Sunlit Spear Thrust (130%)", "Skybreaker Volley (7.5s CD | 520% Pierce)", "Heaven's Judgement (21s CD | 1080% Barrage)", "Gale Advance (+45% SPD & ATK)", 130.0f, 520.0f, 1080.0f };
            break;
        case UnitType::HeroGrimIronbeard:
            k = { "FORGEMASTER · IMPACT STUNNER", "Seismic Hammer (115%)", "Earthshatter Slam (8.5s CD | 410%ATK+260%ARM)", "Volcanic Cataclysm (22s CD | 880%ATK+380%ARM)", "Bastion (+100 ARM & Wall Repair)", 115.0f, 410.0f, 880.0f };
            break;
        case UnitType::HeroChronoTraveler:
            k = { "SOVEREIGN · ANOMALY BURST", "Rift Card Barrage (115%)", "Spatial Rift Collapse (8s CD | 380% AP)", "Paradox Horizon (22s CD | 720% AP)", "Chrono Stasis + 40-70s Bunny Gacha", 115.0f, 380.0f, 720.0f };
            break;
        case UnitType::HeroLordDave:
            k = { "MONARCH · DESTRUCTION CARRY", "Excalibur Strike (125%)", "Excalibur Sunwave (7.5s CD | 495% Burn)", "Citadel Supernova (22s CD | 1150% Ult)", "Monarch Crusade (+45% DMG + Heal)", 125.0f, 495.0f, 1150.0f };
            break;
        case UnitType::HeroYume:
            k = { "BESTIE · SUPPORT HARMONY", "Gentle Petal Tap (42% Tiny DMG)", "Dream Petal Mend (7.5s CD | +Heal/+40% DMG)", "Lullaby Sanctuary (20s CD | +Team Overdrive)", "Bestie Cheer (+65% ATK / +85% Nene)", 42.0f, 55.0f, 65.0f };
            break;
        default:
            if (const OffBannerGeneralSpec* sp = GetOffBannerGeneralSpec(t)) {
                k.pathArchetype = sp->roleTitle;
                k.basicTag      = sp->tag1;
                k.skillTag      = sp->skillNames[0];
                k.burstTag      = sp->skillNames[2];
                k.talentTag     = sp->skillDescs[1];
                k.basicAtkPct   = sp->basicPct * spf.basicMult;
                k.skillAtkPct   = sp->skillPct * spf.resonanceMult * (1.0f + spf.skillDmgBonus);
                k.burstAtkPct   = sp->burstPct * spf.liberationMult * (1.0f + spf.burstDmgBonus);
                return k;
            }
            k.pathArchetype = r.roleTitle;
            k.basicTag   = spf.kitNames[0];
            k.skillTag   = spf.kitNames[1];
            k.burstTag   = spf.kitNames[2];
            k.talentTag  = r.tag1;
            k.basicAtkPct = 100.0f * spf.basicMult;
            k.skillAtkPct = 180.0f * spf.resonanceMult * (1.0f + spf.skillDmgBonus);
            k.burstAtkPct = 320.0f * spf.liberationMult * (1.0f + spf.burstDmgBonus);
            return k;
    }
    k.basicAtkPct *= spf.basicMult;
    k.skillAtkPct *= spf.resonanceMult * (1.0f + spf.skillDmgBonus);
    k.burstAtkPct *= spf.liberationMult * (1.0f + spf.burstDmgBonus);
    return k;
}

inline int ComputeGachaCombatPower(float hp, float atk, float arm, float critRate, float critDmg,
                                   float dmgRedPct, float skillBonus, float burstBonus, int totalSkillLv) {
    double eHp = (double)hp * (1.0 + (double)arm / 420.0) * (1.0 + (double)dmgRedPct);
    double eDps = (double)atk * (1.0 + (double)critRate * (double)critDmg) * (1.0 + 0.45 * (double)skillBonus + 0.55 * (double)burstBonus);
    double score = eHp * 0.14 + eDps * 3.8 + (double)totalSkillLv * 180.0;
    return (int)std::llround(std::min(2000000000.0, score));
}

// =================================================================================================
// DETERMINISTIC STAGE ENVIRONMENT, MAP SIZE, BIOME, LAYOUT, WEATHER & DAY/NIGHT SYSTEM (NO GACHA!)
// =================================================================================================

enum class MapBiomeKind : uint8_t {
    MeadowFrontier = 0,
    AutumnHighlands,
    MistyMarsh,
    SunkenRuins,
    FrostTundra,
    SunscorchedDesert,
    VolcanicAshenWastes,
    BambooSanctum,
    CrimsonBloodmoor,
    CursedCatacombs,
    EmeraldSylvanGlade,
    ObsidianEclipseCitadel
};

enum class MapLayoutKind : uint8_t {
    SingleGrandAvenue = 0,
    TwinFlankRoads,
    SinuousWindingRoad,
    CrossroadsBastion,
    NarrowCanyonPass,
    SplitRiverBasin,
    RuinedColonnade,
    FortressTrenchworks
};

enum class WeatherType : uint8_t {
    Sunny = 0,
    Rain,
    Thunderstorm,
    Snowfall,
    WindGale,
    MistyFog,
    AshHeatwave,
    EclipseHaze
};

enum class TimeOfDayPreset : uint8_t {
    BrightMorning = 0,
    HighNoonSun,
    GoldenSunset,
    CrimsonDusk,
    SilverMoonlitNight,
    EmeraldAuroraNight,
    BloodMoonNight,
    DeterministicDayNightCycle
};

enum class MagicElement : uint8_t {
    None = 0,
    Fire,
    Ice,
    Lightning,
    NatureWood,
    LightSolar,
    Hydro,
    Geo,
    Chrono
};

struct WeatherCombatMods {
    float fireDmgMult = 1.0f;
    float iceDmgMult = 1.0f;
    int   iceFreezeChanceAddPct = 0;
    float iceFreezeDurAdd = 0.0f;
    float lightningDmgMult = 1.0f;
    float natureWoodDmgMult = 1.0f;
    float lightDmgMult = 1.0f;
    float geoDmgMult = 1.0f;
    float chronoDmgMult = 1.0f;
    const char* shortName = "CLEAR";
    const char* effectSummary = "BALANCED ELEMENTS";
    Color4 badgeColor = Color4(0.85f, 0.90f, 1.0f);
};

inline WeatherCombatMods GetWeatherCombatMods(WeatherType w) {
    switch (w) {
        case WeatherType::Sunny:
            return { 1.35f, 1.00f,  0,  0.00f, 1.00f, 1.35f, 1.15f, 1.00f, 1.00f,
                     "SUNNY", "FIRE +35% | WOOD/NATURE +35% | LIGHT +15%", Color4(1.00f, 0.84f, 0.24f) };
        case WeatherType::Rain:
            return { 0.50f, 1.00f, 30,  0.70f, 1.50f, 1.00f, 1.00f, 1.00f, 1.00f,
                     "RAIN", "ICE FREEZE +30% | FIRE -50% | LIGHTNING +50%", Color4(0.38f, 0.78f, 1.00f) };
        case WeatherType::Thunderstorm:
            return { 0.60f, 1.00f, 25,  0.55f, 1.65f, 1.00f, 1.00f, 1.00f, 1.00f,
                     "STORM", "LIGHTNING +65% | ICE FREEZE +25% | FIRE -40%", Color4(0.58f, 0.72f, 1.00f) };
        case WeatherType::Snowfall:
            return { 0.75f, 1.25f, 35,  0.90f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f,
                     "SNOW", "ICE +25% & FREEZE +35% | FIRE -25%", Color4(0.74f, 0.95f, 1.00f) };
        case WeatherType::WindGale:
            return { 1.00f, 1.00f,  0,  0.00f, 1.20f, 1.25f, 1.00f, 1.00f, 1.00f,
                     "GALE", "WOOD/NATURE +25% | LIGHTNING +20%", Color4(0.42f, 0.96f, 0.74f) };
        case WeatherType::MistyFog:
            return { 1.00f, 1.00f, 15,  0.35f, 1.00f, 1.25f, 1.00f, 1.00f, 1.20f,
                     "MIST", "WOOD +25% | CHRONO +20% | ICE FREEZE +15%", Color4(0.62f, 0.86f, 0.88f) };
        case WeatherType::AshHeatwave:
            return { 1.45f, 1.00f, -12, 0.00f, 1.00f, 1.00f, 1.00f, 1.25f, 1.00f,
                     "HEATWAVE", "FIRE +45% | GEO +25% | ICE FREEZE -12%", Color4(1.00f, 0.44f, 0.18f) };
        case WeatherType::EclipseHaze:
            return { 1.00f, 1.00f,  0,  0.00f, 1.20f, 1.00f, 1.30f, 1.00f, 1.30f,
                     "ECLIPSE", "LIGHT +30% | CHRONO +30% | LIGHTNING +20%", Color4(0.86f, 0.42f, 1.00f) };
        default:
            return {};
    }
}

inline MagicElement GetUnitMagicElement(UnitType t) {
    switch (t) {
        // Fire / Pyro
        case UnitType::Pyromancer:
        case UnitType::FlameTemplar:
        case UnitType::StarfireWizard:
        case UnitType::SunburstMage:
        case UnitType::PhoenixPaladin:
        case UnitType::ShopDragonfireArtillery:
        case UnitType::ShopPhoenixSkyLord:
        case UnitType::HeroLordDave:
        case UnitType::HeroOffFem01:
        case UnitType::HeroOffMale06:
        case UnitType::HeroOffMale12:
        case UnitType::ShopUnit14:
        case UnitType::ShopUnit22:
        case UnitType::ShopUnit26:
        case UnitType::ShopUnit34:
        case UnitType::ShopUnit40:
        case UnitType::ShopUnit44:
        case UnitType::UndeadPyrePyromancer:
        case UnitType::UndeadElitePyromancer:
        case UnitType::UndeadEmberSkeleton:
            return MagicElement::Fire;

        // Ice / Frost
        case UnitType::IceMage:
        case UnitType::FrostSentinel:
        case UnitType::UltimateFrostArchon:
        case UnitType::HeroLadyZephyr:
        case UnitType::HeroOffFem02:
        case UnitType::HeroOffMale02:
        case UnitType::HeroOffMale11:
        case UnitType::ShopUnit17:
        case UnitType::ShopUnit32:
        case UnitType::UndeadFrostWight:
        case UnitType::UndeadEliteFrostblade:
            return MagicElement::Ice;

        // Lightning / Storm / Thunder
        case UnitType::TempestMage:
        case UnitType::UltimateTempestSovereign:
        case UnitType::StormArcher:
        case UnitType::ThunderCavalry:
        case UnitType::StormDrummer:
        case UnitType::FemaleStormHuntress:
        case UnitType::ShopStormFalconRider:
        case UnitType::HeroCaptainLyra:
        case UnitType::HeroOffFem03:
        case UnitType::HeroOffMale01:
        case UnitType::HeroOffMale08:
        case UnitType::ShopUnit19:
        case UnitType::ShopUnit29:
        case UnitType::ShopUnit35:
        case UnitType::UndeadEliteStormWraith:
        case UnitType::UndeadEliteTempestKnight:
            return MagicElement::Lightning;

        // Nature / Wood (Moc)
        case UnitType::SentinelWarden:
        case UnitType::FemaleLotusNun:
        case UnitType::JadeMonk:
        case UnitType::OracleHealer:
        case UnitType::PlagueChemist:
        case UnitType::Alchemist:
        case UnitType::ShopVenomAlchemist:
        case UnitType::HeroEmpressXuanYu:
        case UnitType::HeroYume:
        case UnitType::ShopUnit11:
        case UnitType::ShopUnit18:
            return MagicElement::NatureWood;

        // Light / Solar
        case UnitType::SunCleric:
        case UnitType::Paladin:
        case UnitType::SolarKnight:
        case UnitType::LightTemplar:
        case UnitType::UltimatePaladinExarch:
        case UnitType::UltimateSeraphArchangel:
        case UnitType::ShopSacredHierophant:
        case UnitType::ShopCelestialArchangel:
        case UnitType::HeroSirGalahad:
        case UnitType::HeroOffFem04:
        case UnitType::HeroOffMale05:
        case UnitType::HeroOffMale10:
        case UnitType::ShopUnit13:
        case UnitType::ShopUnit21:
        case UnitType::ShopUnit31:
        case UnitType::ShopUnit41:
        case UnitType::ShopUnit45:
        case UnitType::ShopUnit49:
        case UnitType::ShopUnit50:
            return MagicElement::LightSolar;

        // Hydro
        case UnitType::HeroOffFem05:
        case UnitType::HeroOffMale09:
            return MagicElement::Hydro;

        // Geo
        case UnitType::RunicGolem:
        case UnitType::UltimateRunicColossus:
        case UnitType::HeroGrimIronbeard:
        case UnitType::HeroOffMale03:
        case UnitType::HeroOffMale07:
        case UnitType::ShopUnit16:
        case UnitType::ShopUnit28:
            return MagicElement::Geo;

        // Chrono
        case UnitType::ChronoMage:
        case UnitType::ShopChronoArbiter:
        case UnitType::HeroChronoTraveler:
        case UnitType::HeroOffMale04:
        case UnitType::ShopUnit24:
        case UnitType::ShopUnit38:
        case UnitType::ShopUnit48:
            return MagicElement::Chrono;

        default:
            break;
    }

    if (IsSubMaidenUnit(t)) {
        return MagicElement::NatureWood;
    }

    int ti = static_cast<int>(t);
    int stBase = static_cast<int>(UnitType::StageTroop001);
    int stEnd  = static_cast<int>(UnitType::StageTroop128);
    if (ti >= stBase && ti <= stEnd) {
        if (const ExtraTroopSpec* ex = GetExtraTroopSpec(t)) {
            if (ex->isWuVillage) {
                int wIdx = (ti - stBase);
                static const MagicElement kWuElemCycle[5] = {
                    MagicElement::NatureWood, MagicElement::Fire, MagicElement::Lightning,
                    MagicElement::Ice, MagicElement::NatureWood
                };
                return kWuElemCycle[wIdx % 5];
            }
            if (ex->weaponStyle == 3 || ex->healsAllies) {
                static const MagicElement kMageElemCycle[5] = {
                    MagicElement::Fire, MagicElement::Ice, MagicElement::Lightning,
                    MagicElement::NatureWood, MagicElement::LightSolar
                };
                return kMageElemCycle[(ti - stBase) % 5];
            }
        }
    }
    return MagicElement::None;
}

struct StageEnvironmentProfile {
    int profileKey = 1;
    int stageNum = 1;
    bool isDualGate = false;
    MapBiomeKind biome = MapBiomeKind::MeadowFrontier;
    MapLayoutKind layout = MapLayoutKind::SingleGrandAvenue;
    WeatherType weather = WeatherType::Sunny;
    TimeOfDayPreset timePreset = TimeOfDayPreset::BrightMorning;

    float fieldMaxX = FIELD_MAX_X;
    float fieldHalfZ = FIELD_MAX_Z;
    float playerDeployMaxX = PLAYER_DEPLOY_MAX_X;
    float enemySpawnX = ENEMY_SPAWN_X;
    float terrainRoughness = 1.0f;
    float roadCurvature = 0.0f;

    float cycleStartHour = 9.0f;
    float cycleSpeedHoursPerMin = 0.0f;

    Color4 groundPrimary   = Color4(0.17f, 0.30f, 0.12f);
    Color4 groundSecondary = Color4(0.15f, 0.27f, 0.11f);
    Color4 roadColor       = Color4(0.27f, 0.19f, 0.12f);
    Color4 moatWaterColor  = Color4(0.12f, 0.30f, 0.44f, 0.90f);
    Color4 foliagePrimary  = Color4(0.20f, 0.42f, 0.15f);
    Color4 foliageSecondary= Color4(0.16f, 0.35f, 0.18f);
    Color4 rockColor       = Color4(0.32f, 0.33f, 0.36f);
    Color4 accentEmissive  = Color4(0.75f, 0.25f, 0.95f);
    Color4 hudFrameColor   = Color4(0.96f, 0.77f, 0.24f);

    const char* biomeName     = "MEADOW FRONTIER";
    const char* layoutName    = "GRAND AVENUE";
    const char* timeLabel     = "MORNING";
    const char* sizeTierLabel = "STANDARD";
};

struct LightingEnvironmentState {
    Color4 skyZenith;
    Color4 skyHorizon;
    Color4 fogColor;
    float  fogStart = 3000.0f;
    float  fogEnd   = 7000.0f;
    Color4 sunAmbient;
    Color4 sunDiffuse;
    Color4 sunSpecular;
    Vec3   lightDir = Vec3(0.55f, 0.88f, 0.32f);
    Color4 skyFillAmbient;
    Color4 skyFillDiffuse;
    float  torchBoost = 1.0f;
    float  nightFactor = 0.0f;
    float  currentHour = 10.0f;
    bool   isNight = false;
    Color4 sunMoonColor = Color4(1.0f, 0.92f, 0.72f);
};

inline void ApplyBiomePalette(StageEnvironmentProfile& env) {
    switch (env.biome) {
        case MapBiomeKind::MeadowFrontier:
            env.biomeName        = "MEADOW FRONTIER";
            env.groundPrimary    = Color4(0.17f, 0.31f, 0.13f);
            env.groundSecondary  = Color4(0.14f, 0.27f, 0.11f);
            env.roadColor        = Color4(0.28f, 0.20f, 0.13f);
            env.moatWaterColor   = Color4(0.12f, 0.32f, 0.48f, 0.90f);
            env.foliagePrimary   = Color4(0.22f, 0.45f, 0.16f);
            env.foliageSecondary = Color4(0.16f, 0.36f, 0.18f);
            env.rockColor        = Color4(0.30f, 0.32f, 0.35f);
            env.accentEmissive   = Color4(0.45f, 0.85f, 1.00f);
            env.hudFrameColor    = Color4(0.42f, 0.88f, 0.48f);
            break;
        case MapBiomeKind::AutumnHighlands:
            env.biomeName        = "AUTUMN HIGHLANDS";
            env.groundPrimary    = Color4(0.32f, 0.25f, 0.12f);
            env.groundSecondary  = Color4(0.26f, 0.20f, 0.10f);
            env.roadColor        = Color4(0.34f, 0.24f, 0.15f);
            env.moatWaterColor   = Color4(0.14f, 0.28f, 0.38f, 0.90f);
            env.foliagePrimary   = Color4(0.68f, 0.34f, 0.10f);
            env.foliageSecondary = Color4(0.76f, 0.52f, 0.12f);
            env.rockColor        = Color4(0.38f, 0.33f, 0.29f);
            env.accentEmissive   = Color4(1.00f, 0.62f, 0.18f);
            env.hudFrameColor    = Color4(0.96f, 0.62f, 0.22f);
            break;
        case MapBiomeKind::MistyMarsh:
            env.biomeName        = "MISTY MARSH";
            env.groundPrimary    = Color4(0.13f, 0.23f, 0.17f);
            env.groundSecondary  = Color4(0.10f, 0.19f, 0.15f);
            env.roadColor        = Color4(0.20f, 0.19f, 0.16f);
            env.moatWaterColor   = Color4(0.10f, 0.26f, 0.24f, 0.92f);
            env.foliagePrimary   = Color4(0.15f, 0.32f, 0.22f);
            env.foliageSecondary = Color4(0.18f, 0.38f, 0.26f);
            env.rockColor        = Color4(0.24f, 0.28f, 0.26f);
            env.accentEmissive   = Color4(0.36f, 0.96f, 0.72f);
            env.hudFrameColor    = Color4(0.38f, 0.86f, 0.72f);
            break;
        case MapBiomeKind::SunkenRuins:
            env.biomeName        = "SUNKEN RUINS";
            env.groundPrimary    = Color4(0.22f, 0.26f, 0.22f);
            env.groundSecondary  = Color4(0.18f, 0.22f, 0.20f);
            env.roadColor        = Color4(0.33f, 0.34f, 0.32f);
            env.moatWaterColor   = Color4(0.12f, 0.34f, 0.42f, 0.90f);
            env.foliagePrimary   = Color4(0.18f, 0.38f, 0.22f);
            env.foliageSecondary = Color4(0.22f, 0.42f, 0.25f);
            env.rockColor        = Color4(0.42f, 0.44f, 0.42f);
            env.accentEmissive   = Color4(0.42f, 0.90f, 1.00f);
            env.hudFrameColor    = Color4(0.58f, 0.84f, 0.88f);
            break;
        case MapBiomeKind::FrostTundra:
            env.biomeName        = "FROST TUNDRA";
            env.groundPrimary    = Color4(0.58f, 0.66f, 0.74f);
            env.groundSecondary  = Color4(0.48f, 0.58f, 0.68f);
            env.roadColor        = Color4(0.36f, 0.40f, 0.46f);
            env.moatWaterColor   = Color4(0.42f, 0.78f, 0.94f, 0.92f);
            env.foliagePrimary   = Color4(0.68f, 0.82f, 0.90f);
            env.foliageSecondary = Color4(0.20f, 0.40f, 0.48f);
            env.rockColor        = Color4(0.42f, 0.48f, 0.56f);
            env.accentEmissive   = Color4(0.48f, 0.94f, 1.00f);
            env.hudFrameColor    = Color4(0.52f, 0.90f, 1.00f);
            break;
        case MapBiomeKind::SunscorchedDesert:
            env.biomeName        = "SCORCHED DESERT";
            env.groundPrimary    = Color4(0.54f, 0.42f, 0.24f);
            env.groundSecondary  = Color4(0.48f, 0.36f, 0.20f);
            env.roadColor        = Color4(0.42f, 0.31f, 0.18f);
            env.moatWaterColor   = Color4(0.16f, 0.42f, 0.46f, 0.90f);
            env.foliagePrimary   = Color4(0.32f, 0.48f, 0.18f);
            env.foliageSecondary = Color4(0.44f, 0.48f, 0.16f);
            env.rockColor        = Color4(0.50f, 0.36f, 0.22f);
            env.accentEmissive   = Color4(1.00f, 0.78f, 0.25f);
            env.hudFrameColor    = Color4(1.00f, 0.74f, 0.28f);
            break;
        case MapBiomeKind::VolcanicAshenWastes:
            env.biomeName        = "ASHEN VOLCANO";
            env.groundPrimary    = Color4(0.16f, 0.14f, 0.15f);
            env.groundSecondary  = Color4(0.13f, 0.11f, 0.12f);
            env.roadColor        = Color4(0.24f, 0.17f, 0.15f);
            env.moatWaterColor   = Color4(0.88f, 0.26f, 0.06f, 0.95f);
            env.foliagePrimary   = Color4(0.22f, 0.16f, 0.14f);
            env.foliageSecondary = Color4(0.28f, 0.14f, 0.10f);
            env.rockColor        = Color4(0.18f, 0.16f, 0.18f);
            env.accentEmissive   = Color4(1.00f, 0.42f, 0.10f);
            env.hudFrameColor    = Color4(1.00f, 0.44f, 0.18f);
            break;
        case MapBiomeKind::BambooSanctum:
            env.biomeName        = "BAMBOO SANCTUM";
            env.groundPrimary    = Color4(0.15f, 0.32f, 0.18f);
            env.groundSecondary  = Color4(0.12f, 0.28f, 0.15f);
            env.roadColor        = Color4(0.31f, 0.26f, 0.18f);
            env.moatWaterColor   = Color4(0.14f, 0.44f, 0.42f, 0.90f);
            env.foliagePrimary   = Color4(0.18f, 0.62f, 0.30f);
            env.foliageSecondary = Color4(0.24f, 0.70f, 0.36f);
            env.rockColor        = Color4(0.30f, 0.34f, 0.32f);
            env.accentEmissive   = Color4(0.35f, 0.98f, 0.66f);
            env.hudFrameColor    = Color4(0.36f, 0.94f, 0.62f);
            break;
        case MapBiomeKind::CrimsonBloodmoor:
            env.biomeName        = "CRIMSON BLOODMOOR";
            env.groundPrimary    = Color4(0.22f, 0.12f, 0.15f);
            env.groundSecondary  = Color4(0.18f, 0.10f, 0.13f);
            env.roadColor        = Color4(0.26f, 0.17f, 0.18f);
            env.moatWaterColor   = Color4(0.52f, 0.08f, 0.12f, 0.94f);
            env.foliagePrimary   = Color4(0.36f, 0.12f, 0.16f);
            env.foliageSecondary = Color4(0.26f, 0.10f, 0.14f);
            env.rockColor        = Color4(0.24f, 0.18f, 0.20f);
            env.accentEmissive   = Color4(0.98f, 0.22f, 0.32f);
            env.hudFrameColor    = Color4(0.96f, 0.28f, 0.38f);
            break;
        case MapBiomeKind::CursedCatacombs:
            env.biomeName        = "CURSED CATACOMBS";
            env.groundPrimary    = Color4(0.17f, 0.16f, 0.22f);
            env.groundSecondary  = Color4(0.14f, 0.13f, 0.19f);
            env.roadColor        = Color4(0.24f, 0.22f, 0.28f);
            env.moatWaterColor   = Color4(0.16f, 0.20f, 0.36f, 0.92f);
            env.foliagePrimary   = Color4(0.22f, 0.20f, 0.30f);
            env.foliageSecondary = Color4(0.18f, 0.24f, 0.32f);
            env.rockColor        = Color4(0.26f, 0.25f, 0.32f);
            env.accentEmissive   = Color4(0.72f, 0.36f, 1.00f);
            env.hudFrameColor    = Color4(0.74f, 0.46f, 1.00f);
            break;
        case MapBiomeKind::EmeraldSylvanGlade:
            env.biomeName        = "SYLVAN GLADE";
            env.groundPrimary    = Color4(0.14f, 0.34f, 0.20f);
            env.groundSecondary  = Color4(0.12f, 0.29f, 0.17f);
            env.roadColor        = Color4(0.29f, 0.24f, 0.16f);
            env.moatWaterColor   = Color4(0.14f, 0.40f, 0.46f, 0.90f);
            env.foliagePrimary   = Color4(0.22f, 0.54f, 0.26f);
            env.foliageSecondary = Color4(0.88f, 0.48f, 0.68f);
            env.rockColor        = Color4(0.28f, 0.34f, 0.30f);
            env.accentEmissive   = Color4(0.45f, 1.00f, 0.70f);
            env.hudFrameColor    = Color4(0.45f, 0.96f, 0.68f);
            break;
        case MapBiomeKind::ObsidianEclipseCitadel:
            env.biomeName        = "OBSIDIAN CITADEL";
            env.groundPrimary    = Color4(0.13f, 0.12f, 0.17f);
            env.groundSecondary  = Color4(0.10f, 0.09f, 0.14f);
            env.roadColor        = Color4(0.22f, 0.19f, 0.26f);
            env.moatWaterColor   = Color4(0.28f, 0.12f, 0.42f, 0.92f);
            env.foliagePrimary   = Color4(0.26f, 0.16f, 0.34f);
            env.foliageSecondary = Color4(0.42f, 0.20f, 0.44f);
            env.rockColor        = Color4(0.20f, 0.18f, 0.24f);
            env.accentEmissive   = Color4(0.96f, 0.72f, 0.22f);
            env.hudFrameColor    = Color4(0.92f, 0.64f, 0.28f);
            break;
    }
}

inline StageEnvironmentProfile GetStageEnvironmentProfile(int stageNum1Based, bool isEndless = false, int endlessDay = 1,
                                                          bool isSubStage = false, int subIdx = -1,
                                                          bool isFarmDomain = false, FarmDomainType farmDom = FarmDomainType::Gold, int farmTier = 1) {
    StageEnvironmentProfile env{};
    int sNum = std::clamp(stageNum1Based, 1, TOTAL_CAMPAIGN_STAGES);
    env.stageNum = sNum;

    if (isEndless) {
        int d = std::max(1, endlessDay);
        env.profileKey = 1000 + d;
        env.isDualGate = (d >= 6);
        env.biome      = static_cast<MapBiomeKind>((d - 1) % 12);
        env.layout     = static_cast<MapLayoutKind>((d * 3) % 8);
        env.weather    = static_cast<WeatherType>((d * 5) % 8);
        env.timePreset = TimeOfDayPreset::DeterministicDayNightCycle;
        env.fieldMaxX  = env.isDualGate ? (1520.0f + (float)((d * 67) % 380)) : (1280.0f + (float)((d * 59) % 320));
        env.fieldHalfZ = env.isDualGate ? (470.0f + (float)((d * 29) % 110)) : (390.0f + (float)((d * 23) % 88));
    } else if (isFarmDomain) {
        int dm = std::clamp((int)farmDom, 0, 3);
        int tr = std::clamp(farmTier, 1, 10);
        env.profileKey = 3000 + dm * 16 + tr;
        env.isDualGate = (tr >= 5);
        static const MapBiomeKind kFarmBiomes[4] = {
            MapBiomeKind::SunscorchedDesert, MapBiomeKind::EmeraldSylvanGlade,
            MapBiomeKind::VolcanicAshenWastes, MapBiomeKind::ObsidianEclipseCitadel
        };
        env.biome      = static_cast<MapBiomeKind>(((int)kFarmBiomes[dm] + tr - 1) % 12);
        env.layout     = static_cast<MapLayoutKind>((dm * 2 + tr) % 8);
        env.weather    = static_cast<WeatherType>((dm * 3 + tr) % 8);
        env.timePreset = static_cast<TimeOfDayPreset>((dm * 2 + tr) % 8);
        env.fieldMaxX  = 1260.0f + (float)tr * 52.0f + (float)(dm * 45);
        env.fieldHalfZ = env.isDualGate ? (460.0f + (float)((tr * 13) % 115)) : (380.0f + (float)((tr * 11) % 92));
    } else if (isSubStage && subIdx >= 0) {
        int sb = std::clamp(subIdx, 0, 19);
        env.profileKey = 2000 + sb;
        env.isDualGate = true;
        static const MapBiomeKind kWuBiomes[4] = {
            MapBiomeKind::BambooSanctum, MapBiomeKind::EmeraldSylvanGlade,
            MapBiomeKind::MistyMarsh, MapBiomeKind::AutumnHighlands
        };
        env.biome      = kWuBiomes[sb % 4];
        env.layout     = static_cast<MapLayoutKind>((sb * 3 + 1) % 8);
        env.weather    = static_cast<WeatherType>((sb * 5 + 1) % 8);
        env.timePreset = static_cast<TimeOfDayPreset>((sb * 3 + 2) % 8);
        env.fieldMaxX  = 1440.0f + (float)((sb * 47) % 420);
        env.fieldHalfZ = 450.0f + (float)((sb * 23) % 130);
    } else {
        int s0  = sNum - 1;
        int act = s0 / STAGES_PER_ACT; // 0..11
        int sub = s0 % STAGES_PER_ACT; // 0..19
        env.profileKey = sNum;
        env.isDualGate = (sNum >= 21);

        // Unique per-stage dimensions inside every 20-stage Act (every stage feels structurally distinct!)
        static const float kLenOffsets[20] = {
             -240.0f, -110.0f,   40.0f, -180.0f,  150.0f,
              -40.0f,  230.0f, -210.0f,   90.0f,  290.0f,
             -140.0f,   10.0f,  190.0f,  -80.0f,  260.0f,
             -260.0f,  120.0f,  -15.0f,  210.0f,  340.0f
        };
        static const float kHalfZOffsets[20] = {
              -35.0f,  -85.0f,   20.0f, -110.0f,   35.0f,
              -60.0f,   10.0f,  -95.0f,   40.0f,  -20.0f,
              -70.0f,   25.0f, -105.0f,   15.0f,  -45.0f,
               30.0f,  -80.0f,   45.0f,  -55.0f,   50.0f
        };
        int permIdx = (sub + act * 7) % 20;
        float baseLen  = env.isDualGate ? 1680.0f : 1400.0f;
        float baseHalfZ = env.isDualGate ? 535.0f  : 440.0f;
        float actGrowth = std::min(160.0f, (float)act * 14.0f);
        env.fieldMaxX  = std::clamp(baseLen + kLenOffsets[permIdx] + actGrowth,
                                    env.isDualGate ? 1360.0f : 1120.0f,
                                    env.isDualGate ? 2020.0f : 1660.0f);
        env.fieldHalfZ = std::clamp(baseHalfZ + kHalfZOffsets[(sub * 3 + act * 5) % 20],
                                    env.isDualGate ? 435.0f : 352.0f,
                                    env.isDualGate ? 585.0f : 480.0f);

        // Biome selection: adjacent stages never share the same biome
        if (sNum <= 8) {
            static const MapBiomeKind kIntroBiomes[8] = {
                MapBiomeKind::MeadowFrontier,
                MapBiomeKind::MistyMarsh,
                MapBiomeKind::AutumnHighlands,
                MapBiomeKind::SunkenRuins,
                MapBiomeKind::EmeraldSylvanGlade,
                MapBiomeKind::FrostTundra,
                MapBiomeKind::SunscorchedDesert,
                MapBiomeKind::VolcanicAshenWastes
            };
            env.biome = kIntroBiomes[sNum - 1];
        } else if (act == 5 || act == 6) {
            // Acts 6-7 Wu Village arc
            static const MapBiomeKind kWuActBiomes[4] = {
                MapBiomeKind::BambooSanctum, MapBiomeKind::EmeraldSylvanGlade,
                MapBiomeKind::MistyMarsh, MapBiomeKind::AutumnHighlands
            };
            env.biome = kWuActBiomes[(sub + act) % 4];
        } else if (act == 3) {
            // Act 4 Xuan Yu Celestial Sanctum arc
            static const MapBiomeKind kAct4Biomes[4] = {
                MapBiomeKind::BambooSanctum, MapBiomeKind::SunkenRuins,
                MapBiomeKind::EmeraldSylvanGlade, MapBiomeKind::AutumnHighlands
            };
            env.biome = kAct4Biomes[(sub + 2) % 4];
        } else if (act >= 4) {
            // Acts 5 & 8-12 Vampire Dominion / Catacombs / Eclipse arcs
            static const MapBiomeKind kDarkBiomes[6] = {
                MapBiomeKind::CrimsonBloodmoor, MapBiomeKind::CursedCatacombs,
                MapBiomeKind::ObsidianEclipseCitadel, MapBiomeKind::VolcanicAshenWastes,
                MapBiomeKind::FrostTundra, MapBiomeKind::SunkenRuins
            };
            env.biome = kDarkBiomes[(sub + act * 2) % 6];
        } else {
            env.biome = static_cast<MapBiomeKind>((act * 3 + sub * 5) % 12);
        }

        // Layout selection: adjacent stages never repeat (act*3 + sub*3 + ...) % 8 -> step 3 coprime to 8!
        env.layout = static_cast<MapLayoutKind>((sub * 3 + act * 5) % 8);
        if (sNum == 1) env.layout = MapLayoutKind::SingleGrandAvenue;
        else if (sNum == 2) env.layout = MapLayoutKind::SinuousWindingRoad;
        else if (sNum == 3) env.layout = MapLayoutKind::CrossroadsBastion;
        else if (sNum == 4) env.layout = MapLayoutKind::NarrowCanyonPass;

        if (env.layout == MapLayoutKind::NarrowCanyonPass) {
            env.fieldHalfZ = std::max(env.isDualGate ? 430.0f : 348.0f, env.fieldHalfZ - 48.0f);
        }

        // Weather selection: deterministic, adjacent stages never repeat (step 3 coprime to 8!)
        if (sNum <= 8) {
            static const WeatherType kIntroWeather[8] = {
                WeatherType::Sunny,
                WeatherType::Rain,
                WeatherType::WindGale,
                WeatherType::Thunderstorm,
                WeatherType::MistyFog,
                WeatherType::Snowfall,
                WeatherType::AshHeatwave,
                WeatherType::EclipseHaze
            };
            env.weather = kIntroWeather[sNum - 1];
        } else {
            env.weather = static_cast<WeatherType>((sub * 3 + act * 5) % 8);
        }

        // Day/Night selection: deterministic, adjacent stages never repeat (step 5 coprime to 8!), ZERO gacha!
        if (sNum <= 8) {
            static const TimeOfDayPreset kIntroTime[8] = {
                TimeOfDayPreset::BrightMorning,
                TimeOfDayPreset::CrimsonDusk,
                TimeOfDayPreset::GoldenSunset,
                TimeOfDayPreset::SilverMoonlitNight,
                TimeOfDayPreset::DeterministicDayNightCycle,
                TimeOfDayPreset::EmeraldAuroraNight,
                TimeOfDayPreset::HighNoonSun,
                TimeOfDayPreset::BloodMoonNight
            };
            env.timePreset = kIntroTime[sNum - 1];
        } else {
            env.timePreset = static_cast<TimeOfDayPreset>((sub * 5 + act * 3) % 8);
        }
    }

    // Dual-gate maps shouldn't look like a single narrow center road unless themed as canyon/crossroads
    if (env.isDualGate && env.layout == MapLayoutKind::SingleGrandAvenue) {
        env.layout = MapLayoutKind::TwinFlankRoads;
    }

    env.playerDeployMaxX = std::clamp(CASTLE_WALL_X + (env.fieldMaxX - CASTLE_WALL_X) * 0.62f, 520.0f, 1260.0f);
    env.enemySpawnX      = env.fieldMaxX - 60.0f;
    env.terrainRoughness = 0.75f + (float)((env.profileKey * 5) % 9) * 0.16f;
    env.roadCurvature    = (env.layout == MapLayoutKind::SinuousWindingRoad || env.layout == MapLayoutKind::SplitRiverBasin)
                         ? (32.0f + (float)((env.profileKey * 7) % 38)) : 0.0f;

    switch (env.layout) {
        case MapLayoutKind::SingleGrandAvenue:   env.layoutName = "GRAND AVENUE";     break;
        case MapLayoutKind::TwinFlankRoads:      env.layoutName = "TWIN FLANK ROADS"; break;
        case MapLayoutKind::SinuousWindingRoad:  env.layoutName = "WINDING TRAIL";    break;
        case MapLayoutKind::CrossroadsBastion:   env.layoutName = "CROSSROADS PLAZA"; break;
        case MapLayoutKind::NarrowCanyonPass:    env.layoutName = "CANYON GORGE";     break;
        case MapLayoutKind::SplitRiverBasin:     env.layoutName = "RIVER FORD";       break;
        case MapLayoutKind::RuinedColonnade:     env.layoutName = "RUINED COLONNADE"; break;
        case MapLayoutKind::FortressTrenchworks: env.layoutName = "TRENCH BASTION";   break;
    }

    switch (env.timePreset) {
        case TimeOfDayPreset::BrightMorning:
            env.timeLabel = "MORNING";     env.cycleStartHour = 8.5f;  env.cycleSpeedHoursPerMin = 0.0f; break;
        case TimeOfDayPreset::HighNoonSun:
            env.timeLabel = "HIGH NOON";   env.cycleStartHour = 13.0f; env.cycleSpeedHoursPerMin = 0.0f; break;
        case TimeOfDayPreset::GoldenSunset:
            env.timeLabel = "SUNSET";      env.cycleStartHour = 17.5f; env.cycleSpeedHoursPerMin = 0.0f; break;
        case TimeOfDayPreset::CrimsonDusk:
            env.timeLabel = "DUSK";        env.cycleStartHour = 18.8f; env.cycleSpeedHoursPerMin = 0.0f; break;
        case TimeOfDayPreset::SilverMoonlitNight:
            env.timeLabel = "MOONLIGHT";   env.cycleStartHour = 22.5f; env.cycleSpeedHoursPerMin = 0.0f; break;
        case TimeOfDayPreset::EmeraldAuroraNight:
            env.timeLabel = "AURORA NIGHT";env.cycleStartHour = 23.5f; env.cycleSpeedHoursPerMin = 0.0f; break;
        case TimeOfDayPreset::BloodMoonNight:
            env.timeLabel = "BLOOD MOON";  env.cycleStartHour = 1.5f;  env.cycleSpeedHoursPerMin = 0.0f; break;
        case TimeOfDayPreset::DeterministicDayNightCycle:
            env.timeLabel = "DAY->NIGHT";  env.cycleStartHour = 10.0f; env.cycleSpeedHoursPerMin = 5.5f; break;
    }

    float areaScore = (env.fieldMaxX - CASTLE_WALL_X) * (env.fieldHalfZ * 2.0f);
    if (areaScore < 1320000.0f)      env.sizeTierLabel = "COMPACT";
    else if (areaScore < 1680000.0f) env.sizeTierLabel = "MEDIUM";
    else if (areaScore < 2100000.0f) env.sizeTierLabel = "LARGE";
    else                             env.sizeTierLabel = "VAST";

    ApplyBiomePalette(env);
    return env;
}

inline LightingEnvironmentState ComputeStageLighting(const StageEnvironmentProfile& env, float stageTimer, float stageProgress01 = 0.0f) {
    LightingEnvironmentState L{};

    // Deterministic progression: never random/gacha!
    float hour = env.cycleStartHour;
    if (env.timePreset == TimeOfDayPreset::DeterministicDayNightCycle) {
        hour = std::fmod(env.cycleStartHour + stageTimer * (env.cycleSpeedHoursPerMin / 60.0f) + stageProgress01 * 8.0f, 24.0f);
        if (hour < 0.0f) hour += 24.0f;
    }
    L.currentHour = hour;

    // Smooth day-to-night factor (0 = full day, 1 = full night)
    auto smoothstep = [](float a, float b, float x) -> float {
        float t = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
        return t * t * (3.0f - 2.0f * t);
    };
    float nf = 0.0f;
    if (hour >= 17.5f && hour <= 20.5f) nf = smoothstep(17.5f, 20.5f, hour);
    else if (hour > 20.5f || hour < 5.0f) nf = 1.0f;
    else if (hour >= 5.0f && hour <= 7.5f) nf = 1.0f - smoothstep(5.0f, 7.5f, hour);
    L.nightFactor = nf;
    L.isNight = (nf >= 0.55f);

    // Base sky & light colors from time of day
    if (env.timePreset == TimeOfDayPreset::BloodMoonNight || (env.biome == MapBiomeKind::CrimsonBloodmoor && L.isNight)) {
        L.skyZenith     = Color4(0.08f, 0.03f, 0.07f);
        L.skyHorizon    = Color4(0.24f, 0.07f, 0.11f);
        L.sunAmbient    = Color4(0.26f, 0.18f, 0.22f, 1.0f);
        L.sunDiffuse    = Color4(0.68f, 0.42f, 0.48f, 1.0f);
        L.sunSpecular   = Color4(0.62f, 0.36f, 0.44f, 1.0f);
        L.skyFillAmbient= Color4(0.14f, 0.08f, 0.14f, 1.0f);
        L.skyFillDiffuse= Color4(0.38f, 0.22f, 0.34f, 1.0f);
        L.sunMoonColor  = Color4(1.00f, 0.26f, 0.28f);
        L.torchBoost    = 1.60f;
    } else if (env.timePreset == TimeOfDayPreset::EmeraldAuroraNight) {
        L.skyZenith     = Color4(0.04f, 0.09f, 0.14f);
        L.skyHorizon    = Color4(0.10f, 0.24f, 0.26f);
        L.sunAmbient    = Color4(0.24f, 0.28f, 0.32f, 1.0f);
        L.sunDiffuse    = Color4(0.56f, 0.78f, 0.84f, 1.0f);
        L.sunSpecular   = Color4(0.50f, 0.74f, 0.82f, 1.0f);
        L.skyFillAmbient= Color4(0.10f, 0.18f, 0.22f, 1.0f);
        L.skyFillDiffuse= Color4(0.28f, 0.56f, 0.54f, 1.0f);
        L.sunMoonColor  = Color4(0.76f, 0.96f, 1.00f);
        L.torchBoost    = 1.50f;
    } else if (env.timePreset == TimeOfDayPreset::GoldenSunset || (hour >= 16.5f && hour < 18.2f)) {
        L.skyZenith     = Color4(0.18f, 0.22f, 0.44f);
        L.skyHorizon    = Color4(0.82f, 0.46f, 0.24f);
        L.sunAmbient    = Color4(0.36f, 0.28f, 0.24f, 1.0f);
        L.sunDiffuse    = Color4(1.00f, 0.72f, 0.46f, 1.0f);
        L.sunSpecular   = Color4(0.96f, 0.72f, 0.44f, 1.0f);
        L.skyFillAmbient= Color4(0.18f, 0.16f, 0.26f, 1.0f);
        L.skyFillDiffuse= Color4(0.46f, 0.36f, 0.54f, 1.0f);
        L.sunMoonColor  = Color4(1.00f, 0.68f, 0.28f);
        L.torchBoost    = 1.25f;
    } else if (env.timePreset == TimeOfDayPreset::CrimsonDusk || (hour >= 18.2f && hour <= 20.0f)) {
        L.skyZenith     = Color4(0.12f, 0.10f, 0.26f);
        L.skyHorizon    = Color4(0.52f, 0.22f, 0.28f);
        L.sunAmbient    = Color4(0.30f, 0.24f, 0.28f, 1.0f);
        L.sunDiffuse    = Color4(0.84f, 0.56f, 0.54f, 1.0f);
        L.sunSpecular   = Color4(0.75f, 0.50f, 0.52f, 1.0f);
        L.skyFillAmbient= Color4(0.14f, 0.13f, 0.24f, 1.0f);
        L.skyFillDiffuse= Color4(0.38f, 0.30f, 0.50f, 1.0f);
        L.sunMoonColor  = Color4(1.00f, 0.45f, 0.32f);
        L.torchBoost    = 1.40f;
    } else if (L.isNight) {
        // Silver Moonlit Night: cool moonlight, clearly readable tactical contrast (no punishing blackout!)
        L.skyZenith     = Color4(0.05f, 0.08f, 0.17f);
        L.skyHorizon    = Color4(0.12f, 0.18f, 0.30f);
        L.sunAmbient    = Color4(0.25f, 0.27f, 0.34f, 1.0f);
        L.sunDiffuse    = Color4(0.60f, 0.70f, 0.88f, 1.0f);
        L.sunSpecular   = Color4(0.58f, 0.68f, 0.88f, 1.0f);
        L.skyFillAmbient= Color4(0.12f, 0.16f, 0.26f, 1.0f);
        L.skyFillDiffuse= Color4(0.32f, 0.42f, 0.62f, 1.0f);
        L.sunMoonColor  = Color4(0.86f, 0.92f, 1.00f);
        L.torchBoost    = 1.55f;
    } else if (env.timePreset == TimeOfDayPreset::HighNoonSun) {
        L.skyZenith     = Color4(0.16f, 0.42f, 0.76f);
        L.skyHorizon    = Color4(0.52f, 0.72f, 0.90f);
        L.sunAmbient    = Color4(0.38f, 0.37f, 0.35f, 1.0f);
        L.sunDiffuse    = Color4(1.00f, 0.96f, 0.88f, 1.0f);
        L.sunSpecular   = Color4(1.00f, 0.95f, 0.86f, 1.0f);
        L.skyFillAmbient= Color4(0.16f, 0.20f, 0.28f, 1.0f);
        L.skyFillDiffuse= Color4(0.40f, 0.50f, 0.68f, 1.0f);
        L.sunMoonColor  = Color4(1.00f, 0.96f, 0.78f);
        L.torchBoost    = 0.85f;
    } else {
        // Bright Morning (default readable daylight)
        L.skyZenith     = Color4(0.15f, 0.34f, 0.62f);
        L.skyHorizon    = Color4(0.42f, 0.58f, 0.78f);
        L.sunAmbient    = Color4(0.35f, 0.34f, 0.33f, 1.0f);
        L.sunDiffuse    = Color4(0.96f, 0.91f, 0.84f, 1.0f);
        L.sunSpecular   = Color4(0.95f, 0.90f, 0.82f, 1.0f);
        L.skyFillAmbient= Color4(0.15f, 0.19f, 0.27f, 1.0f);
        L.skyFillDiffuse= Color4(0.38f, 0.48f, 0.64f, 1.0f);
        L.sunMoonColor  = Color4(1.00f, 0.92f, 0.68f);
        L.torchBoost    = 1.00f;
    }

    // Weather atmospheric tinting (non-destructive so visibility always stays crisp)
    switch (env.weather) {
        case WeatherType::Rain:
            L.skyZenith  = Color4(L.skyZenith.r * 0.72f, L.skyZenith.g * 0.78f, L.skyZenith.b * 0.88f);
            L.skyHorizon = Color4(L.skyHorizon.r * 0.70f + 0.08f, L.skyHorizon.g * 0.75f + 0.10f, L.skyHorizon.b * 0.85f + 0.14f);
            L.fogStart = 2100.0f; L.fogEnd = 5200.0f;
            break;
        case WeatherType::Thunderstorm:
            L.skyZenith  = Color4(L.skyZenith.r * 0.58f, L.skyZenith.g * 0.62f, L.skyZenith.b * 0.76f);
            L.skyHorizon = Color4(L.skyHorizon.r * 0.58f + 0.07f, L.skyHorizon.g * 0.62f + 0.08f, L.skyHorizon.b * 0.76f + 0.12f);
            L.fogStart = 1900.0f; L.fogEnd = 4800.0f;
            L.torchBoost *= 1.20f;
            break;
        case WeatherType::Snowfall:
            L.skyZenith  = Color4(L.skyZenith.r * 0.65f + 0.16f, L.skyZenith.g * 0.72f + 0.20f, L.skyZenith.b * 0.80f + 0.24f);
            L.skyHorizon = Color4(L.skyHorizon.r * 0.60f + 0.24f, L.skyHorizon.g * 0.65f + 0.28f, L.skyHorizon.b * 0.72f + 0.34f);
            L.fogStart = 1800.0f; L.fogEnd = 4600.0f;
            break;
        case WeatherType::MistyFog:
            L.skyHorizon = Color4(L.skyHorizon.r * 0.62f + 0.18f, L.skyHorizon.g * 0.68f + 0.22f, L.skyHorizon.b * 0.70f + 0.22f);
            L.fogStart = 1450.0f; L.fogEnd = 4200.0f;
            break;
        case WeatherType::AshHeatwave:
            L.skyHorizon = Color4(std::min(1.0f, L.skyHorizon.r * 0.85f + 0.22f), L.skyHorizon.g * 0.68f + 0.08f, L.skyHorizon.b * 0.52f);
            L.fogStart = 2200.0f; L.fogEnd = 5400.0f;
            break;
        case WeatherType::EclipseHaze:
            L.skyZenith  = Color4(L.skyZenith.r * 0.65f + 0.08f, L.skyZenith.g * 0.55f, std::min(1.0f, L.skyZenith.b * 0.85f + 0.14f));
            L.skyHorizon = Color4(L.skyHorizon.r * 0.65f + 0.14f, L.skyHorizon.g * 0.55f + 0.04f, std::min(1.0f, L.skyHorizon.b * 0.80f + 0.18f));
            L.fogStart = 2100.0f; L.fogEnd = 5200.0f;
            L.torchBoost *= 1.15f;
            break;
        default:
            L.fogStart = 3000.0f; L.fogEnd = 7000.0f;
            break;
    }

    L.fogColor = Color4(L.skyHorizon.r, L.skyHorizon.g, L.skyHorizon.b, 1.0f);
    float ang = (hour / 24.0f) * 6.2831853f;
    L.lightDir = Vec3(0.48f * std::cos(ang * 0.5f) + 0.35f, 0.75f + 0.20f * std::abs(std::sin(ang)), 0.34f);
    return L;
}

enum class GeneralVfxKind : uint8_t {
    JadeLotusSanctuary = 0,
    LionheartRadiance,
    GlacialBlizzard,
    OrbitalLanceBarrage,
    VolcanicEarthshatter,
    ExcaliburSupernova,
    ChronoParadoxRift,
    BlossomDreamLullaby,
    ElementalBurst
};

struct GeneralSkillVfx {
    GeneralVfxKind kind = GeneralVfxKind::ElementalBurst;
    GeneralElement element = GeneralElement::Light;
    Vec3 origin;
    Vec3 targetPos;
    float radius = 160.0f;
    int slot = 0;
    float life = 0.0f;
    float maxLife = 1.25f;
    Color4 primaryCol = Color4(1.0f, 0.85f, 0.25f);
    Color4 secondaryCol = Color4(0.45f, 0.92f, 1.0f);
};

struct LightningArcVfx {
    Vec3 from;
    Vec3 to;
    float life = 0.0f;
    float maxLife = 0.28f;
    Color4 color = Color4(0.55f, 0.94f, 1.0f);
};

} // namespace MedievalTD

