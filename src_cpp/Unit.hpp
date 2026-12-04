#pragma once

#include "Common.hpp"
#include "Models.hpp"
#include "UpgradeManager.hpp"
#include <vector>

namespace MedievalTD {

enum class MinerJobState {
    SeekingMine,
    Mining,
    ReturningToCastle,
    Depositing
};

struct Particle {
    Vec3 pos;
    Vec3 vel;
    Color4 color;
    float size;
    float life;
    float maxLife;
};

struct FloatingText {
    std::string text;
    Vec3 worldPos;
    Color4 color;
    float life;
    float maxLife;
};

class Unit {
public:
    UnitType type;
    std::string name;
    bool isDefender;

    Vec3 pos;
    Vec3 targetPos;
    float rotationY = 0;

    float maxHp;
    float currentHp;
    float armor;
    float damage;
    float attackSpeed;
    float visionRange;
    float meleeRange;
    float moveSpeed;

    UnitState state = UnitState::Idle;
    float attackTimer = 0;
    float attackSwingTimer = 0.0f; // Counts down when striking close to enemy
    float initialCombatWindup = 0.4f;
    float animTime = 0;
    float walkPhase = 0.0f;
    float walkBlend = 0.0f;
    Vec3 lastAnimPos = Vec3(0, 0, 0);
    bool hasLastAnimPos = false;
    float stateTimer = 0;
    bool isDead = false;
    bool isDespawned = false;
    float deathTimer = 0;
    int waveId = 0; // The wave this unit was spawned in
    bool hasCountedDeath = false; // Prevents double counting in wave threshold

    // Age of Empires RTS Selection & Direct Movement Order
    bool isSelected = false;
    bool hasCommandOrder = false;
    bool hasPlayerHoldPos = false;
    bool playerPinnedPos = false;
    bool aiAutoOrder = false;
    bool aiKeepDistance = false;
    Vec3 commandTargetPos;
    Unit* focusEnemyTarget = nullptr;
    float manualCommandHoldTimer = 0.0f; // Prevents Auto-AI from pulling manually moved troops/generals back to old AI spots

    float getAttackSwing() const {
        if (attackSwingTimer <= 0.0f) return 0.0f;
        return std::clamp(1.0f - (attackSwingTimer / 0.45f), 0.0f, 1.0f);
    }

    // Unit-specific state
    bool isDeployingMarch = false;
    Vec3 deployTargetPos;
    float marchStuckTimer = 0.0f;
    Vec3 lastStuckPos = Vec3(0, 0, 0);
    float miningTimer = 0;
    float miningInterval = 6.5f;
    int minerGoldYield = 25;
    bool isArmed = true;
    float armTimer = 0;

    // Miner Hauling & Economy state
    MinerJobState minerJobState = MinerJobState::SeekingMine;
    int oreCarried = 0;
    int backpackCapacity = 50;
    int minerOreChunk = 10;
    float mineWorkTimer = 0.0f;
    float strikeInterval = 1.0f;
    float extraSplashRadius = 0.0f;
    float gearDmgReducePct = 0.0f;
    float gearHpRegen3s = 0.0f;
    float hpRegenPer3s = 0.0f;
    float hpRegenTimer = 0.0f;
    float skillDmgScale = 1.0f;
    float skillAbilityScale = 1.0f;
    float skillBurstScale = 5.05f;
    float extraSlowAmount = 0.0f;
    bool extraHealsAllies = false;
    float generalSkillCd[3] = { 0.0f, 0.0f, 0.0f };
    float generalSkillMaxCd[3] = { 8.0f, 14.0f, 22.0f };

    // Mounted Zombie Knight Dual-Phase
    bool isMounted = false;
    float mountHp = 0;
    float riderHp = 0;

    // Status effects
    float slowTimer = 0;
    float slowRatio = 1.0f;
    float burnTimer = 0;
    float burnTickTimer = 0;
    float statusVfxTimer = 0;
    float stunTimer = 0;
    float underFireTimer = 0.0f;

    // Special Abilities & Auras
    float abilityCooldown = 0.0f;
    float abilityTimer = 0.0f;
    int abilityCastCounter = 0;
    bool isBuffedByBanner = false;
    float bannerBuffTimer = 0.0f;
    bool hasBlastResistance = false; // Reduced damage taken from explosive powder kegs (70% mitigation)
    int bossPhase = 1;               // 1 to 5 for Overlord / Empress / Vampire Lord Boss
    int bossVariant = 0;             // 0 = Malakor, 1 = Vaelgor, 2 = Empress Xuan Yu, 3 = Lord Vladrik
    bool isFlying = false;           // High altitude aerial unit (only damaged by archers & mages)
    bool isInvulnerable = false;     // True during boss phase transition (immune to all damage)
    bool isMortalEmpress = false;    // True in Act 4 Official Battle so Empress Xuan Yu can be defeated
    float lifestealRatio = 0.0f;     // Vampire faction heals % of damage dealt
    bool isBossWindup = false;       // True while boss/mini-boss channels a telegraphed ground ability
    float bossWindupTimer = 0.0f;
    float bossWindupDuration = 1.5f;
    Vec3 bossChargeTarget;
    bool isShadowDodging = false;    // Assassin evasion state
    float shadowDodgeTimer = 0.0f;
    bool shouldDrawWeapon = false;   // True while ANY living undead exists on the field
    float weaponDrawBlend = 0.0f;    // 0.0 = sheathed in scabbard, 1.0 = drawn in combat hand
    bool isElite = false;            // Elite Undead rank (1-11+ pool & all Act 2+ undead)
    bool isArmoredJuggernaut = false;// Heavy-armored 5,000 HP / 2,000 Armor non-boss Undead
    bool isCitadelRebel = false;     // Angry citizen storming defenders & wall after >=100,000G extortion
    int wuActiveSkillCycle = 0;      // Cycles through 5 Active Skills for Wu Village Legends (plus 4 Passives = 9 Skills)
    float wuSkillCd = 3.0f;          // Cooldown for Wu Village active martial/mystic skills
    float vampHealCurseTimer = 0.0f; // Stage 12-20 Emperor Heal-Reduction Curse (-75% healing received)
    float bossMirrorShieldTimer = 0.0f; // Stage 12-20 Emperor Sanguine Mirror Cocoon Shield
    float hypnoTimer = 0.0f;         // Active Hypnosis mind-altering debuff duration
    int activeHypnoKind = 0;         // 1=Betrayal Attack Allies, 2=Sleep, 3=Reverse March, 4=Puppet Seal, 5=Armor Shatter, 6=Phantasm Bleed

    // Distinct Folklore Jiangshi Mechanics
    float corpsePoisonTimer = 0.0f;  // Lyujiang Thi Doc: turns slain defenders into Baijiang!
    float corpsePoisonTick = 0.0f;
    float antiHealTimer = 0.0f;      // Feijiang (85%) / Hanba (100%) healing suppression
    float antiHealRatio = 0.0f;
    float jiangshiSpecialCd = 2.5f;  // Per-variant active behavior cooldown
    float jiangshiMirrorShieldTimer = 0.0f; // Yinjia Bagua Mirror 35% projectile reflect
    float jiangshiArrowDeflectRatio = 0.0f; // Maojiang thick fur arrow/bolt reduction
    float jiangshiAtkSlowTimer = 0.0f;      // Heijiang Iron Shackle -50% attack speed
    bool  jiangshiEnraged = false;          // Maojiang torn-talisman frenzy below 50% HP

    // Endless Mode & Support Mechanics
    Vec3 guardPos;
    float deploymentTimer = 0.0f;
    bool hasBuiltTent = false;
    float bonusArmorBuff = 0.0f;
    float bonusArmorTimer = 0.0f;
    float bonusDamageBuff = 1.0f;
    float bonusDamageTimer = 0.0f;
    float bonusSpeedBuff = 1.0f;
    float bonusSpeedTimer = 0.0f;
    bool hasAegisProtection = false;
    float armorPierceRatio = 0.0f;
    float reflectRatio = 0.0f;
    bool cyclopsHasStruck = false;   // Single-use 20m Cyclops leaves immediately after 1 cataclysmic hit
    float cyclopsDepartTimer = 0.0f;
    float heroIntroTimer = 0.0f;     // Close-up arrival intro timer when deployed on battlefield
    int heroTalentRank = 0;          // 0..6 Duplicate General Talent Rank (T1..T6)
    float heroIntroDuration = 3.6f;
    int introVoiceStage = 0;         // 0=portal open, 1=fallen voice played
    bool isCardFlightForm = false;   // Running with Shift or Right-Click -> transforms into fast fluttering Playing Cards
    bool isCardRushOrder = false;    // Right-Click move dash order -> sprints in Playing Cards form until arrival
    int skillCastAnimSlot = -1;      // 0/1/2 when casting active General Skill [1]/[2]/[3]
    float skillCastAnimTimer = 0.0f;
    float skillCastAnimDuration = 1.05f;
    float idleStillTimer = 0.0f;     // Real seconds spent standing idle (3m / 180s before gacha AAA jester idle)
    int   idleGachaAct = -1;         // -1 = unrolled; 0..3 = current randomly rolled AAA idle act
    float idleGachaActTimer = 0.0f;  // Elapsed time inside current gacha idle act
    float idleVoiceCd = 0.0f;
    int tacticalBuffRole = 0;        // 0=None, 1=Healer, 2=ATK/Spd Buff, 3=Armor Buff, 4=Evade, 5=DMG Resist, 6=Revive
    float evadeChance = 0.0f;        // Probability [0..0.75] to evade incoming hits
    float dmgResistRatio = 0.0f;     // Flat incoming damage reduction [0..0.75]
    int revivesLeft = 0;             // Number of self-revives remaining upon lethal damage
    bool lastDamageEvaded = false;   // Transient flag for floating "EVADE!" indicator
    float heroCritChance = 0.0f;     // Base + Gear + Trace crit chance for Hero live crits
    float heroCritDmgBonus = 0.0f;   // Extra Crit DMG bonus (e.g., Nene Lv 40/60/100/140/160/200 breakthroughs)
    float gachaSkillDmgBonus = 0.0f; // Bonus % to Active Resonance / Skill [1]
    float gachaBurstDmgBonus = 0.0f; // Bonus % to Ultimate / Liberation [3]
    float gachaHealBonus = 0.0f;     // Outgoing Healing Bonus %
    float gachaCooldownHaste = 0.0f; // Skill Cooldown Haste (CDR)
    float gachaCritRate = 0.10f;     // Unified live Crit Rate (0.05..0.95)
    float gachaCritDmg = 0.50f;      // Unified Crit DMG Bonus (+50% base + gear + traces + milestones)
    int   gachaCombatPower = 0;      // Tactical Combat Power Rating (CP)
    bool isBunnyGachaVariant = false;
    int bunnyGachaRarity = 0;        // 0=N, 1=R, 2=SR, 3=SSR
    float bunnySummonTimer = 0.0f;
    float bunnySummonNextCd = 42.0f;

    // Transient per-step target dispersion counters (eliminates per-frame unordered_map allocations)
    int frameClaimCount = 0;
    float frameProjectedDmg = 0.0f;

    bool isGeneralUnit() const {
        return IsGeneralUnitType(type);
    }

    bool isBoss() const {
        return type == UnitType::OverlordBoss ||
               type == UnitType::ZombieQueen ||
               type == UnitType::VampireLordBoss ||
               type == UnitType::VladNeneBoss ||
               IsExtraBossType(type) ||
               IsRaidBossType(type);
    }

    bool isMiniBoss() const {
        return type == UnitType::MiniBossGraveTitan ||
               type == UnitType::MiniBossAbyssalButcher ||
               type == UnitType::MiniBossDreadRevenant ||
               type == UnitType::MiniBossBlightBehemoth ||
               type == UnitType::MiniBossNetherColossus;
    }

    bool isVampireFaction() const {
        return type == UnitType::VampireThrall ||
               type == UnitType::VampireBatStalker ||
               type == UnitType::VampireCrossbow ||
               type == UnitType::VampireNightmare ||
               type == UnitType::VampireBloodMage ||
               type == UnitType::VampireLordBoss ||
               type == UnitType::VladNeneBoss ||
               IsVampireVariantType(type);
    }

    Unit(UnitType t, const Vec3& spawnPos, bool defender, const UpgradeManager* upgrades = nullptr)
        : type(t), isDefender(defender), pos(spawnPos), guardPos(spawnPos) {
        animTime = (float)(rand() % 100) / 10.0f;
        lastStuckPos = spawnPos;

        switch (type) {
            case UnitType::Knight:
                name = "Standard Knight";
                maxHp = 500.0f;
                armor = 100.0f;      // 10% mitigation
                damage = 45.0f;
                attackSpeed = 1.8f;  // Balanced deliberate melee tempo

                visionRange = KNIGHT_VISION_RANGE; // 115 units narrowed tactical sight
                meleeRange = MELEE_ENGAGEMENT_DISTANCE; // 22 pixels
                moveSpeed = 28.0f;
                rotationY = 0.0f; // Face East towards oncoming undead
                break;

            case UnitType::HeavyKnight:
                name = "Heavy Knight";
                maxHp = 10000.0f;    // 10,000 HP bulwark
                armor = 500.0f;      // 50% mitigation
                damage = 90.0f;
                attackSpeed = 2.4f;  // Heavy deliberate poleaxe strike
                visionRange = 105.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 15.0f;
                rotationY = 0.0f; // Face East towards oncoming undead
                break;

            case UnitType::ColossusCyclops:
                name = "20m Titan Cyclops";
                maxHp = 85000.0f;           // Towering 20-meter bastion titan (balanced 85k HP)
                armor = 700.0f;             // Balanced 70% damage mitigation
                damage = 65000.0f;          // 65,000 AoE earthquake strike (balanced)
                attackSpeed = 1.65f;
                visionRange = 260.0f;
                meleeRange = 100.0f;        // Gargantuan war-club & eye-beam cleave reach
                moveSpeed = 28.0f;
                hasBlastResistance = true;
                rotationY = 0.0f;
                break;

            case UnitType::Miner:
                name = "Gold Miner";
                maxHp = 420.0f;
                armor = 75.0f;
                damage = 0.0f;       // Miner cannot attack or deal damage
                attackSpeed = 1.0f;
                visionRange = 45.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 15.0f;   // Nimbler mining expedition stride
                rotationY = 0.0f;    // Face East towards mines
                oreCarried = 0;
                backpackCapacity = 80;
                minerOreChunk = 20;
                strikeInterval = 0.85f;
                minerJobState = MinerJobState::SeekingMine;
                break;

            case UnitType::GoldCaravan:
                name = "Gold Caravan";
                maxHp = 900.0f;
                armor = 200.0f;
                damage = 0.0f;       // Armored non-combatant ore wagon
                attackSpeed = 1.0f;
                visionRange = 45.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 24.0f;   // Rapid wheeled convoy speed
                rotationY = 0.0f;
                oreCarried = 0;
                backpackCapacity = 180;
                minerOreChunk = 45;
                strikeInterval = 0.85f;
                minerJobState = MinerJobState::SeekingMine;
                break;

            case UnitType::ArcaneAirship:
                name = "Arcane Harvest Balloon";
                maxHp = 750.0f;
                armor = 140.0f;
                damage = 0.0f;       // Aerial non-combatant ore harvester
                attackSpeed = 1.0f;
                visionRange = 75.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 30.0f;   // Rapid flight straight over rivers & troops
                rotationY = 0.0f;
                isFlying = true;
                pos.y = 32.0f;
                oreCarried = 0;
                backpackCapacity = 220;
                minerOreChunk = 55;
                strikeInterval = 0.70f;
                minerJobState = MinerJobState::SeekingMine;
                break;

            case UnitType::TreasuryMint:
                name = "Royal Mint Steward";
                maxHp = 1100.0f;
                armor = 200.0f;
                damage = 55.0f;      // Ranged gilded self-defense bolts
                attackSpeed = 1.75f;
                visionRange = 200.0f;
                meleeRange = 180.0f;
                moveSpeed = 20.0f;
                rotationY = 0.0f;
                abilityCooldown = 13.5f; // Mints +40G every 13.5s + +35% Hauler Haste
                abilityTimer = 0.0f;
                break;

            case UnitType::ExplosiveBarrel:
                name = "Explosive Barrel";
                maxHp = 200.0f;
                armor = 0.0f;
                damage = 1800.0f;
                attackSpeed = 0.1f;
                visionRange = 20.0f;
                meleeRange = 20.0f;
                moveSpeed = 0.0f;
                rotationY = 0.0f;
                isArmed = false;
                break;

            case UnitType::IceMage:
                name = "Frost Mage";
                maxHp = 320.0f;
                armor = 40.0f;
                damage = 40.0f;
                attackSpeed = 2.0f;  // Deliberate ranged spellcast
                visionRange = 165.0f;
                meleeRange = 155.0f; // Narrowed ranged combat reach
                moveSpeed = 20.0f;
                rotationY = 0.0f;    // Face East
                break;

            case UnitType::Assassin:
                name = "Shadow Assassin";
                maxHp = 450.0f;
                armor = 80.0f;
                damage = 650.0f;     // Lethal execution burst
                attackSpeed = 2.8f;  // Methodical assassination cycle
                visionRange = 110.0f;
                meleeRange = 25.0f;
                moveSpeed = 44.0f;
                rotationY = 0.0f;    // Face East
                break;

            case UnitType::MountedKnight:
                name = "Mounted Cavalry Knight";
                maxHp = 850.0f;
                armor = 150.0f;
                damage = 55.0f;
                attackSpeed = 1.9f;  // Rhythmic cavalry lance thrust
                visionRange = 130.0f;
                meleeRange = 24.0f;
                moveSpeed = 46.0f;
                rotationY = 0.0f;    // Face East
                break;

            case UnitType::Paladin:
                name = "Paladin Crusader";
                maxHp = 650.0f;
                armor = 180.0f;      // 18% mitigation
                damage = 55.0f;
                attackSpeed = 1.8f;  // Holy warhammer strike
                visionRange = 115.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE + 4.0f;
                moveSpeed = 24.0f;
                rotationY = 0.0f;    // Face East
                abilityCooldown = 3.5f;
                abilityTimer = 0.0f;
                break;

            case UnitType::Pyromancer:
                name = "Greek Pyromancer";
                maxHp = 400.0f;
                armor = 40.0f;
                damage = 65.0f;
                attackSpeed = 2.2f;  // Greek fire flask throw
                visionRange = 175.0f;
                meleeRange = 160.0f; // Ranged
                moveSpeed = 20.0f;
                rotationY = 0.0f;    // Face East
                abilityCooldown = 3.0f;
                abilityTimer = 0.0f;
                break;

            case UnitType::StandardBearer:
                name = "Royal Standard Bearer";
                maxHp = 520.0f;
                armor = 120.0f;
                damage = 35.0f;
                attackSpeed = 2.0f;
                visionRange = 95.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE + 5.0f;
                moveSpeed = 26.0f;
                rotationY = 0.0f;    // Face East
                abilityCooldown = 0.8f;
                abilityTimer = 0.0f;
                break;

            case UnitType::SkyRider:
                name = "Sky Griffin Rider";
                maxHp = 520.0f;
                armor = 60.0f;
                damage = 50.0f;
                attackSpeed = 1.8f;  // Methodical aerial javelin thrust
                visionRange = 165.0f;
                meleeRange = 140.0f; // High altitude ranged aerial attack
                moveSpeed = 36.0f;   // Swift aerial glide
                rotationY = 0.0f;    // Face East
                isFlying = true;
                pos.y = 24.0f;       // Soars at high altitude in the sky!
                break;

            case UnitType::Priest:
                name = "Holy Light Priest";
                maxHp = 380.0f;
                armor = 50.0f;
                damage = 15.0f;
                attackSpeed = 1.8f;
                visionRange = 100.0f;
                meleeRange = 25.0f;
                moveSpeed = 22.0f;
                rotationY = 0.0f;
                abilityCooldown = 1.8f;
                abilityTimer = 0.0f;
                break;

            case UnitType::BattleMedic:
                name = "Combat Field Medic";
                maxHp = 420.0f;
                armor = 60.0f;
                damage = 20.0f;
                attackSpeed = 2.0f;
                visionRange = 100.0f;
                meleeRange = 25.0f;
                moveSpeed = 24.0f;
                rotationY = 0.0f;
                abilityCooldown = 3.5f;
                abilityTimer = 0.0f;
                break;

            case UnitType::ShieldSmith:
                name = "Runesmith Enchanter";
                maxHp = 700.0f;
                armor = 220.0f;
                damage = 45.0f;
                attackSpeed = 2.2f;
                visionRange = 100.0f;
                meleeRange = 24.0f;
                moveSpeed = 20.0f;
                rotationY = 0.0f;
                abilityCooldown = 4.0f;
                abilityTimer = 0.0f;
                break;

            case UnitType::WarDrummer:
                name = "Royal War Drummer";
                maxHp = 460.0f;
                armor = 80.0f;
                damage = 25.0f;
                attackSpeed = 2.0f;
                visionRange = 95.0f;
                meleeRange = 25.0f;
                moveSpeed = 24.0f;
                rotationY = 0.0f;
                abilityCooldown = 3.0f;
                abilityTimer = 0.0f;
                break;

            case UnitType::AegisKnight:
                name = "Aegis Guardian";
                maxHp = 1200.0f;
                armor = 300.0f;
                damage = 40.0f;
                attackSpeed = 2.4f;
                visionRange = 105.0f;
                meleeRange = 24.0f;
                moveSpeed = 18.0f;
                rotationY = 0.0f;
                abilityCooldown = 2.5f;
                abilityTimer = 0.0f;
                break;

            case UnitType::Alchemist:
                name = "Grand Alchemist";
                maxHp = 390.0f;
                armor = 50.0f;
                damage = 30.0f;
                attackSpeed = 2.2f;
                visionRange = 145.0f;
                meleeRange = 135.0f;
                moveSpeed = 22.0f;
                rotationY = 0.0f;
                abilityCooldown = 3.0f;
                abilityTimer = 0.0f;
                break;

            case UnitType::Bannerman:
                name = "March Herald";
                maxHp = 500.0f;
                armor = 100.0f;
                damage = 30.0f;
                attackSpeed = 2.0f;
                visionRange = 95.0f;
                meleeRange = 26.0f;
                moveSpeed = 30.0f;
                rotationY = 0.0f;
                abilityCooldown = 1.0f;
                abilityTimer = 0.0f;
                break;

            case UnitType::Chaplain:
                name = "Exorcist Chaplain";
                maxHp = 540.0f;
                armor = 110.0f;
                damage = 40.0f;
                attackSpeed = 2.0f;
                visionRange = 105.0f;
                meleeRange = 25.0f;
                moveSpeed = 22.0f;
                rotationY = 0.0f;
                abilityCooldown = 3.2f;
                abilityTimer = 0.0f;
                break;

            case UnitType::SupplyQuartermaster:
                name = "Quartermaster Mule";
                maxHp = 600.0f;
                armor = 100.0f;
                damage = 18.0f;
                attackSpeed = 2.4f;
                visionRange = 95.0f;
                meleeRange = 20.0f;
                moveSpeed = 22.0f;
                rotationY = 0.0f;
                abilityCooldown = 15.0f;
                abilityTimer = 0.0f;
                break;

            case UnitType::SupportThrower:
                name = "Holy Grenadier";
                maxHp = 420.0f;
                armor = 60.0f;
                damage = 35.0f;
                attackSpeed = 2.5f;
                visionRange = 150.0f;
                meleeRange = 140.0f;
                moveSpeed = 24.0f;
                rotationY = 0.0f;
                abilityCooldown = 4.0f;
                abilityTimer = 0.0f;
                break;

            case UnitType::ZombieStandard:
            case UnitType::ZombieHorn:
                name = "Zombie Footman";
                maxHp = 400.0f;
                armor = 0.0f;
                damage = 40.0f;
                attackSpeed = 1.9f;  // Deliberate shambling sword swing
                visionRange = 100.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 18.0f;
                rotationY = 180.0f;  // Face West towards Castle Wall
                break;

            case UnitType::ZombieArcher:
                name = "Archer Zombie";
                maxHp = 450.0f;
                armor = 20.0f;
                damage = 30.0f;
                attackSpeed = 2.6f;  // Drawing and releasing heavy bowstring
                visionRange = 260.0f;
                meleeRange = ARCHER_ATTACK_RANGE;
                moveSpeed = 16.0f;
                rotationY = 180.0f;  // Face West towards Castle Wall
                break;

            case UnitType::ZombieMounted:
                name = "Mounted Zombie Knight";
                isMounted = true;
                mountHp = 250.0f;
                riderHp = 600.0f;
                maxHp = 850.0f;
                armor = 80.0f;
                damage = 55.0f;
                attackSpeed = 2.0f;  // Heavy cursed greatsword slash
                visionRange = 120.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 38.0f;
                rotationY = 180.0f;  // Face West towards Castle Wall
                break;

            case UnitType::ZombieWarlock:
                name = "Wizard Zombie";
                maxHp = 700.0f;
                armor = 40.0f;
                damage = 60.0f;
                attackSpeed = 3.2f;  // Slow necromantic incantation
                visionRange = 380.0f;
                meleeRange = WARLOCK_ATTACK_RANGE;
                moveSpeed = 15.0f;
                rotationY = 180.0f;  // Face West towards Castle Wall
                break;

            case UnitType::ZombieQueen:
                name = "Zombie Empress";
                maxHp = 99999.0f;
                armor = 999.0f;
                damage = 0.0f;
                attackSpeed = 2.5f;
                visionRange = 400.0f;
                meleeRange = 30.0f;
                moveSpeed = 14.0f;
                rotationY = 180.0f;  // Face West
                break;

            case UnitType::ZombieTank:
                name = "Undead Bulwark Titan";
                maxHp = 2000.0f;
                armor = 60.0f;
                damage = 100.0f;
                attackSpeed = 2.4f;  // Massive stone hammer slam
                visionRange = 140.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 12.0f;
                rotationY = 180.0f;
                break;

            case UnitType::ZombieSprint:
                name = "Phantom Ghoul Sprinter";
                maxHp = 400.0f;
                armor = 10.0f;
                damage = 90.0f;
                attackSpeed = 1.5f;  // Rapid claws but not instant machine gun
                visionRange = 160.0f;
                meleeRange = MELEE_ENGAGEMENT_DISTANCE;
                moveSpeed = 46.0f;
                rotationY = 180.0f;
                break;

            case UnitType::ZombieSniper:
                name = "Cursed Bone Sniper";
                maxHp = 500.0f;
                armor = 20.0f;
                damage = 100.0f;
                attackSpeed = 2.8f;  // Long-range bone bolt reload
                visionRange = 360.0f;
                meleeRange = 320.0f;
                moveSpeed = 14.0f;
                rotationY = 180.0f;
                break;

            case UnitType::Necromancer:
                name = "Dark Lich Necromancer";
                maxHp = 600.0f;
                armor = 50.0f;
                damage = 50.0f;
                attackSpeed = 2.8f;  // Dark soulfire bolt
                visionRange = 320.0f;
                meleeRange = 260.0f; // Ranged
                moveSpeed = 14.0f;
                rotationY = 180.0f;
                abilityCooldown = 20.0f; // Raises 2 undead minions every 20.0s (rebalanced)
                abilityTimer = 0.0f;
                break;

            case UnitType::OverlordBoss:
                name = "Overlord Malakor";
                maxHp = 20000.0f;    // 20,000 HP (5 Phases of 4,000 HP each)
                armor = 40.0f;       // 4% mitigation
                damage = 45.0f;      // Balanced, deliberate, easy to overcome
                attackSpeed = 3.2f;  // Periodic shadow bolt
                visionRange = 450.0f;
                meleeRange = 360.0f; // Ranged
                moveSpeed = 0.0f;    // Stationary!
                rotationY = 180.0f;  // Face West towards Castle Wall
                bossPhase = 1;
                break;

            case UnitType::MiniBossGraveTitan:
                name = "Grave Titan Golem";
                maxHp = 7500.0f;
                armor = 75.0f;
                damage = 110.0f;
                attackSpeed = 2.6f;
                visionRange = 280.0f;
                meleeRange = 28.0f;
                moveSpeed = 13.0f;
                rotationY = 180.0f;
                abilityCooldown = 8.0f;
                abilityTimer = 0.0f;
                hasBlastResistance = true;
                break;

            case UnitType::MiniBossAbyssalButcher:
                name = "Abyssal Juggernaut Butcher";
                maxHp = 8800.0f;
                armor = 80.0f;
                damage = 130.0f;
                attackSpeed = 2.2f;
                visionRange = 300.0f;
                meleeRange = 26.0f;
                moveSpeed = 16.0f;
                rotationY = 180.0f;
                abilityCooldown = 8.5f;
                abilityTimer = 0.0f;
                hasBlastResistance = true;
                break;

            case UnitType::MiniBossDreadRevenant:
                name = "Dread Revenant Warlord";
                maxHp = 7000.0f;
                armor = 85.0f;
                damage = 105.0f;
                attackSpeed = 2.0f;
                visionRange = 280.0f;
                meleeRange = 26.0f;
                moveSpeed = 18.0f;
                rotationY = 180.0f;
                abilityCooldown = 7.5f;
                abilityTimer = 0.0f;
                hasBlastResistance = true;
                break;

            case UnitType::MiniBossBlightBehemoth:
                name = "Blight Behemoth";
                maxHp = 9500.0f;
                armor = 70.0f;
                damage = 100.0f;
                attackSpeed = 2.5f;
                visionRange = 280.0f;
                meleeRange = 30.0f;
                moveSpeed = 12.0f;
                rotationY = 180.0f;
                abilityCooldown = 8.0f;
                abilityTimer = 0.0f;
                hasBlastResistance = true;
                break;

            case UnitType::MiniBossNetherColossus:
                name = "Nether Void Colossus";
                maxHp = 11000.0f;
                armor = 90.0f;
                damage = 145.0f;
                attackSpeed = 2.8f;
                visionRange = 320.0f;
                meleeRange = 32.0f;
                moveSpeed = 14.0f;
                rotationY = 180.0f;
                abilityCooldown = 9.0f;
                abilityTimer = 0.0f;
                hasBlastResistance = true;
                break;

            case UnitType::VampireThrall:
                name = "Winged Vampire Thrall";
                maxHp = 480.0f;
                armor = 45.0f;
                damage = 44.0f;
                attackSpeed = 1.45f;
                visionRange = 250.0f;
                meleeRange = 42.0f;
                moveSpeed = 36.0f;
                rotationY = 180.0f;
                lifestealRatio = 0.08f;
                isFlying = true;
                pos.y = 22.0f;
                break;

            case UnitType::VampireBatStalker:
                name = "Nosferatu Bat Stalker";
                maxHp = 560.0f;
                armor = 35.0f;
                damage = 56.0f;
                attackSpeed = 1.35f;
                visionRange = 280.0f;
                meleeRange = 46.0f;
                moveSpeed = 42.0f;
                rotationY = 180.0f;
                lifestealRatio = 0.06f;
                isFlying = true;
                pos.y = 22.0f;
                break;

            case UnitType::VampireCrossbow:
                name = "Aerial Crimson Arbalest";
                maxHp = 450.0f;
                armor = 55.0f;
                damage = 64.0f;
                attackSpeed = 1.95f;
                visionRange = 285.0f;
                meleeRange = 225.0f;
                moveSpeed = 24.0f;
                rotationY = 180.0f;
                lifestealRatio = 0.05f;
                isFlying = true;
                pos.y = 22.0f;
                break;

            case UnitType::VampireNightmare:
                name = "Winged Dread Vampire Knight";
                maxHp = 1520.0f;
                armor = 165.0f;
                damage = 98.0f;
                attackSpeed = 1.75f;
                visionRange = 260.0f;
                meleeRange = 48.0f;
                moveSpeed = 38.0f;
                rotationY = 180.0f;
                lifestealRatio = 0.08f;
                isFlying = true;
                pos.y = 24.0f;
                break;

            case UnitType::VampireBloodMage:
                name = "Sanguine Sky Countess";
                maxHp = 720.0f;
                armor = 65.0f;
                damage = 90.0f;
                attackSpeed = 2.25f;
                visionRange = 280.0f;
                meleeRange = 200.0f;
                moveSpeed = 20.0f;
                rotationY = 180.0f;
                lifestealRatio = 0.10f;
                abilityCooldown = 7.5f;
                isFlying = true;
                pos.y = 25.0f;
                break;

            case UnitType::VampireLordBoss:
                name = "Lord Vladrik, Crimson Sovereign";
                maxHp = 60000.0f;
                armor = 140.0f;
                damage = 245.0f;
                attackSpeed = 2.2f;
                visionRange = 460.0f;
                meleeRange = 260.0f;
                moveSpeed = 0.0f;
                rotationY = 180.0f;
                bossVariant = 3;
                lifestealRatio = 0.10f;
                hasBlastResistance = true;
                isFlying = true;
                pos.y = 28.0f;
                break;

            case UnitType::VladNeneBoss:
                name = "Eclipse Succubus Nene (Vladrik Possessed)";
                maxHp = 480000.0f;
                armor = 240.0f;
                damage = 440.0f;
                attackSpeed = 1.45f;
                visionRange = 500.0f;
                meleeRange = 290.0f;
                moveSpeed = 0.0f;
                rotationY = 180.0f;
                bossVariant = 3;
                bossPhase = 6;
                lifestealRatio = 0.12f;
                hasBlastResistance = true;
                isFlying = true;
                pos.y = 30.0f;
                break;

            // --- 8 SPECIALIZED DEFENDER UNITS ---
            case UnitType::Crossbowman:
                name = "Dusk Crossbowman";
                maxHp = 380.0f; armor = 35.0f; damage = 85.0f; attackSpeed = 1.9f;
                visionRange = 185.0f; meleeRange = 175.0f; moveSpeed = 20.0f;
                armorPierceRatio = 0.80f;
                break;

            case UnitType::Halberdier:
                name = "Royal Halberdier";
                maxHp = 820.0f; armor = 120.0f; damage = 72.0f; attackSpeed = 1.25f;
                visionRange = 110.0f; meleeRange = 42.0f; moveSpeed = 24.0f;
                break;

            case UnitType::TempestMage:
                name = "Tempest Stormweaver";
                maxHp = 360.0f; armor = 25.0f; damage = 68.0f; attackSpeed = 2.0f;
                visionRange = 175.0f; meleeRange = 165.0f; moveSpeed = 18.0f;
                abilityCooldown = 4.5f;
                break;

            case UnitType::Shieldbreaker:
                name = "Siege Hammerer";
                maxHp = 1150.0f; armor = 150.0f; damage = 115.0f; attackSpeed = 1.85f;
                visionRange = 105.0f; meleeRange = 26.0f; moveSpeed = 20.0f;
                break;

            case UnitType::SunCleric:
                name = "Solar Sun-Priest";
                maxHp = 440.0f; armor = 40.0f; damage = 95.0f; attackSpeed = 1.75f;
                visionRange = 175.0f; meleeRange = 165.0f; moveSpeed = 19.0f;
                break;

            case UnitType::Ballista:
                name = "Repeating Ballista";
                maxHp = 1250.0f; armor = 160.0f; damage = 135.0f; attackSpeed = 1.45f;
                visionRange = 215.0f; meleeRange = 200.0f; moveSpeed = 10.0f;
                armorPierceRatio = 0.55f;
                break;

            case UnitType::SentinelWarden:
                name = "Ironwood Sentinel";
                maxHp = 2200.0f; armor = 260.0f; damage = 58.0f; attackSpeed = 1.4f;
                visionRange = 95.0f; meleeRange = 24.0f; moveSpeed = 16.0f;
                reflectRatio = 0.35f;
                break;

            case UnitType::Valkyrie:
                name = "Celestial Valkyrie";
                maxHp = 1100.0f; armor = 90.0f; damage = 130.0f; attackSpeed = 1.3f;
                visionRange = 165.0f; meleeRange = 140.0f; moveSpeed = 38.0f;
                isFlying = true;
                pos.y = 14.0f;
                break;

            // --- 7 PLAYABLE ACT V ALLIED GENERALS (GACHA LV.1: HP 8,000-15,000 | ATK 70-150 | 0 ARMOR) ---
            case UnitType::HeroEmpressXuanYu:
                name = "Empress Xuan Yu (Allied)";
                maxHp = 12500.0f; armor = 0.0f; damage = 115.0f; attackSpeed = 0.80f;
                visionRange = 205.0f; meleeRange = 175.0f; moveSpeed = 64.0f;
                abilityCooldown = 4.0f;
                break;

            case UnitType::HeroSirGalahad:
                name = "General Sir Galahad";
                maxHp = 15000.0f; armor = 0.0f; damage = 88.0f; attackSpeed = 0.85f;
                visionRange = 155.0f; meleeRange = 54.0f; moveSpeed = 58.0f;
                abilityCooldown = 4.0f;
                break;

            case UnitType::HeroLadyZephyr:
                name = "General Lady Zephyr";
                maxHp = 9200.0f; armor = 0.0f; damage = 126.0f; attackSpeed = 0.92f;
                visionRange = 195.0f; meleeRange = 180.0f; moveSpeed = 58.0f;
                abilityCooldown = 3.5f;
                break;

            case UnitType::HeroCaptainLyra:
                name = "General Captain Lyra";
                maxHp = 9800.0f; armor = 0.0f; damage = 104.0f; attackSpeed = 0.72f;
                visionRange = 185.0f; meleeRange = 160.0f; moveSpeed = 72.0f;
                abilityCooldown = 4.0f;
                break;

            case UnitType::HeroGrimIronbeard:
                name = "General Grim Ironbeard";
                maxHp = 14500.0f; armor = 0.0f; damage = 132.0f; attackSpeed = 1.05f;
                visionRange = 155.0f; meleeRange = 58.0f; moveSpeed = 54.0f;
                abilityCooldown = 4.5f;
                break;

            case UnitType::HeroLordDave:
                name = "High Commander Aldric";
                maxHp = 13800.0f; armor = 0.0f; damage = 138.0f; attackSpeed = 0.75f;
                visionRange = 175.0f; meleeRange = 68.0f; moveSpeed = 64.0f;
                abilityCooldown = 3.5f;
                break;

            case UnitType::HeroChronoTraveler:
                name = "Chrono Sovereign E";
                maxHp = 11200.0f; armor = 0.0f; damage = 145.0f; attackSpeed = 0.82f;
                visionRange = 205.0f; meleeRange = 175.0f; moveSpeed = 70.0f;
                armorPierceRatio = 0.35f;
                abilityCooldown = 1.0f;
                bunnySummonTimer = 0.0f;
                bunnySummonNextCd = 40.0f + (float)(rand() % 3001) * 0.01f; // Balanced Gacha pull at 40-70s!
                break;

            case UnitType::HeroYume:
                name = "Yume (Nene's Bestie)";
                maxHp = 11800.0f; armor = 0.0f; damage = 12.0f; attackSpeed = 1.05f;
                visionRange = 220.0f; meleeRange = 195.0f; moveSpeed = 62.0f;
                abilityCooldown = 3.2f;
                break;

            default:
                if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(t)) {
                    name = osp->fullName;
                    maxHp = osp->maxHp;
                    armor = osp->armor;
                    damage = osp->damage;
                    attackSpeed = osp->attackSpeed;
                    visionRange = osp->visionRange;
                    meleeRange = osp->meleeRange;
                    moveSpeed = osp->moveSpeed;
                    abilityCooldown = 6.5f;
                    hasBlastResistance = true;
                    armorPierceRatio = (osp->roleCat == UnitRoleCat::MainDps) ? 0.25f : 0.12f;
                } else if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(t)) {
                    name = usp->fullTitle;
                    maxHp = usp->maxHp;
                    armor = usp->armor; // >= 450.0f -> 45%+ damage reduction
                    damage = usp->damage;
                    attackSpeed = usp->attackSpeed;
                    visionRange = usp->vision;
                    meleeRange = usp->range;
                    moveSpeed = usp->moveSpeed;
                    isFlying = usp->isFlying;
                    if (isFlying) pos.y = 24.0f;
                    rotationY = 0.0f;
                    abilityCooldown = 10.0f + (float)(rand() % 51) * 0.1f; // Casts 1 of 2 skills every 10-15s
                    abilityTimer = 0.0f;
                    hasBlastResistance = true;
                } else if (const ExtraTroopSpec* sp = GetExtraTroopSpec(t)) {
                    name = sp->unitName;
                    maxHp = sp->maxHp;
                    armor = sp->armor;
                    damage = sp->damage;
                    attackSpeed = sp->attackSpeed;
                    if (sp->shopCoinPrice > 0) {
                        visionRange = std::clamp(sp->vision * 0.72f, 165.0f, 260.0f);
                        meleeRange = (sp->range > 60.0f) ? std::min(sp->range, visionRange - 6.0f) : sp->range;
                        hasBlastResistance = true;
                    } else {
                        visionRange = sp->isFlying
                            ? std::clamp(sp->vision * 0.60f, 130.0f, 175.0f)
                            : ((sp->range > 60.0f)
                                ? std::clamp(sp->vision * 0.52f, 135.0f, 200.0f)
                                : std::clamp(sp->vision * 0.70f, 95.0f, 135.0f));
                        meleeRange = (sp->range > 60.0f) ? std::min(sp->range, visionRange - 8.0f) : sp->range;
                    }
                    moveSpeed = sp->moveSpeed;
                    if (IsShopEcoHaulerUnit(t)) {
                        oreCarried = 0;
                        backpackCapacity = GetShopEcoGoldValue(t);
                        minerOreChunk = std::max(28, backpackCapacity / 4);
                        strikeInterval = 0.72f;
                        minerJobState = MinerJobState::SeekingMine;
                        if (sp->isFlying) pos.y = 32.0f;
                    } else if (IsShopEcoStewardUnit(t)) {
                        int stIdx = static_cast<int>(t) - static_cast<int>(UnitType::ShopEco13);
                        abilityCooldown = std::max(9.0f, 13.5f - (float)stIdx * 0.50f);
                        abilityTimer = 0.0f;
                    }
                    armorPierceRatio = sp->armorPierce;
                    extraSplashRadius = sp->splashRadius;
                    extraSlowAmount = sp->slowRatio;
                    extraHealsAllies = sp->healsAllies;
                    isFlying = sp->isFlying;
                    if (isFlying) pos.y = (sp->shopCoinPrice > 0) ? 16.0f : 14.0f;
                    if (sp->isWuVillage) {
                        WuSkillKit wk = GetWuSkillKit(t);
                        reflectRatio = wk.thornsReflect; // Passive 2: Bagua Counter-Thorns
                        hasBlastResistance = true;       // Passive 1: 70% Blast Resist
                        wuSkillCd = 3.0f;
                    }
                } else if (IsRaidBossType(t)) {
                    const RaidBossSpec& rbs = GetRaidBossSpec(GetRaidBossIndex(t));
                    name = rbs.name;
                    maxHp = rbs.baseHp;
                    armor = rbs.baseArmor;
                    damage = rbs.baseDmg;
                    attackSpeed = rbs.attackCooldown;
                    visionRange = 460.0f;
                    meleeRange = rbs.attackRange;
                    moveSpeed = rbs.moveSpeed;
                    extraSplashRadius = rbs.splashRadius;
                    lifestealRatio = rbs.lifestealRatio;
                    hasBlastResistance = true;
                    isElite = true;
                    abilityCooldown = 7.5f;
                    abilityTimer = 2.0f;
                    bossPhase = 1;
                    rotationY = 180.0f;
                } else if (const ExtraUndeadSpec* usp = GetExtraUndeadSpec(t)) {
                    name = usp->name;
                    maxHp = usp->maxHp;
                    armor = usp->armor;
                    damage = usp->damage;
                    attackSpeed = usp->attackSpeed;
                    visionRange = usp->visionRange;
                    meleeRange = usp->attackRange;
                    moveSpeed = usp->moveSpeed;
                    lifestealRatio = usp->lifestealRatio;
                    isFlying = usp->isFlying;
                    hasBlastResistance = usp->hasBlastResistance;
                    isElite = usp->isElite;
                    isArmoredJuggernaut = usp->isArmoredJuggernaut;
                    tacticalBuffRole = usp->tacticalRole;
                    evadeChance = usp->evadeChance;
                    dmgResistRatio = usp->dmgResistRatio;
                    revivesLeft = usp->reviveCount;
                    if (tacticalBuffRole >= 1 && tacticalBuffRole <= 3) {
                        abilityCooldown = 6.5f;
                        abilityTimer = 2.0f;
                    }
                    rotationY = 180.0f;
                    if (isFlying) pos.y = 20.0f;
                    if (t >= UnitType::UndeadWuWeakestJiangshi && t <= UnitType::UndeadWuAncestralGeneral) {
                        if (t == UnitType::UndeadWuWeakestJiangshi) {
                            evadeChance = 0.25f;
                            jiangshiSpecialCd = 3.2f;
                        } else if (t == UnitType::UndeadWuBroomHusk) {
                            jiangshiSpecialCd = 3.0f;
                        } else if (t == UnitType::UndeadWuIronChainJiangshi) {
                            reflectRatio = 0.20f;
                            jiangshiSpecialCd = 3.8f;
                        } else if (t == UnitType::UndeadWuHerbalistZombie) {
                            jiangshiArrowDeflectRatio = 0.55f;
                            jiangshiSpecialCd = 3.5f;
                        } else if (t == UnitType::UndeadWuBoulderJiangshi) {
                            hasBlastResistance = true;
                            dmgResistRatio = 0.35f;
                            jiangshiSpecialCd = 4.2f;
                        } else if (t == UnitType::UndeadWuRogueCultivator) {
                            jiangshiSpecialCd = 4.5f;
                        } else if (t == UnitType::UndeadWuStoneMillBrute) {
                            hasBlastResistance = true;
                            jiangshiSpecialCd = 5.5f;
                        } else if (t == UnitType::UndeadWuLanternSpecter) {
                            evadeChance = 0.20f;
                            jiangshiSpecialCd = 4.0f;
                        } else if (t == UnitType::UndeadWuAncestralGeneral) {
                            hasBlastResistance = true;
                            revivesLeft = 1; // Unrotting Bone 1x Rebirth!
                            jiangshiSpecialCd = 4.2f;
                        }
                    }
                } else if (const ExtraVampireSpec* vsp = GetExtraVampireSpec(t)) {
                    name = vsp->name;
                    maxHp = vsp->maxHp;
                    armor = vsp->armor;
                    damage = vsp->damage;
                    attackSpeed = vsp->attackSpeed;
                    visionRange = vsp->visionRange;
                    meleeRange = vsp->attackRange;
                    moveSpeed = vsp->moveSpeed;
                    lifestealRatio = vsp->lifestealRatio;
                    isFlying = vsp->isFlying;
                    hasBlastResistance = (vsp->archetype == 3 || vsp->archetype == 5);
                    isElite = true;
                    tacticalBuffRole = vsp->tacticalRole;
                    evadeChance = vsp->evadeChance;
                    dmgResistRatio = vsp->dmgResistRatio;
                    revivesLeft = vsp->reviveCount;
                    if (tacticalBuffRole >= 1 && tacticalBuffRole <= 3) {
                        abilityCooldown = 6.5f;
                        abilityTimer = 2.0f;
                    }
                    rotationY = 180.0f;
                    pos.y = (vsp->archetype == 2 || vsp->archetype == 4 || vsp->archetype == 5) ? 25.0f : 22.0f;
                }
                break;
        }

        // Per-Unit Higher Difficulty Mastery Buffs:
        // Hard: +10% ATK (or +10% Miner/Caravan/Airship bag & ore haul), VeryHard: -15% Cost,
        // Nightmare: +25% HP, Ultimate: +45% Atk Spd (or +45% Miner pickaxe speed)
        // + FULL 4/4 OMNI-MASTERY RESONANCE (when all 4 Difficulties Hard/V.Hard/Nightmare/Ultimate are cleared):
        //   Extra +20% ATK, +20% HP, +80 Armor, and -10% extra Cost!
        if (isDefender && upgrades && !IsWuVillageUnit(type)) {
            if (upgrades->hasUnitBuff(type, 0)) { // Hard mastery
                if (IsOreHaulerType(type)) {
                    backpackCapacity = (int)std::lround((float)backpackCapacity * 1.15f);
                    minerOreChunk = (int)std::lround((float)minerOreChunk * 1.15f);
                } else {
                    damage *= 1.10f;
                }
            }
            if (upgrades->hasUnitBuff(type, 2)) { // Nightmare mastery
                maxHp *= 1.25f;
            }
            if (upgrades->hasUnitBuff(type, 3)) { // Ultimate mastery
                if (IsOreHaulerType(type)) {
                    strikeInterval = std::max(0.22f, strikeInterval / 1.45f);
                    moveSpeed *= 1.18f;
                } else {
                    attackSpeed = std::max(0.20f, attackSpeed / 1.45f);
                }
            }
            if (upgrades->hasAllFourMasteryBuffs(type)) {
                // 4/4 Omni-Mastery Crown Bonus: Rewards players who conquer ALL difficulties for this unit!
                maxHp *= 1.20f;
                armor += 80.0f;
                if (IsOreHaulerType(type)) {
                    backpackCapacity = (int)std::lround((float)backpackCapacity * 1.20f);
                } else {
                    damage *= 1.20f;
                }
            }

            bool isGen = isGeneralUnit();
            // Generals keep 6-Slot Gacha Gear + 3-Skill Upgrades; Soldiers use 1 Monthly Training Core!
            EquippedGearTotals gear = isGen ? upgrades->computeEquippedGearBonus(type) : EquippedGearTotals{};
            gearDmgReducePct = std::clamp(gear.dmgReducePct, 0.0f, 0.25f);
            gearHpRegen3s = std::max(0.0f, gear.hpRegenFlat);
            if (isGen && (gear.hpFlat > 0.0f || gear.hpPct > 0.0f || gear.dmgFlat > 0.0f || gear.dmgPct > 0.0f ||
                gear.armorFlat > 0.0f || gear.atkSpdPct > 0.0f || gear.moveSpdPct > 0.0f || gear.critPct > 0.0f || gear.critDmgPct > 0.0f)) {
                maxHp = (maxHp + gear.hpFlat) * (1.0f + gear.hpPct);
                armor += gear.armorFlat;
                if (!IsOreHaulerType(type)) {
                    damage = (damage + gear.dmgFlat) * (1.0f + gear.dmgPct + gear.critPct * (0.50f + gear.critDmgPct));
                    attackSpeed = std::max(0.16f, attackSpeed / (1.0f + gear.atkSpdPct));
                } else {
                    backpackCapacity = (int)std::lround((float)backpackCapacity * (1.0f + gear.dmgPct * 0.5f));
                }
                moveSpeed *= (1.0f + gear.moveSpdPct);
            }

            if (isGen) {
                heroTalentRank = upgrades->getHeroTalentLevel(type);
                int lv0 = upgrades->getUnitSkillLevel(type, 0) + (heroTalentRank >= 3 ? 2 : 0);
                int lv1 = upgrades->getUnitSkillLevel(type, 1) + (heroTalentRank >= 3 ? 2 : 0);
                int lv2 = upgrades->getUnitSkillLevel(type, 2) + (heroTalentRank >= 5 ? 2 : 0);
                UnitSkillScaleProfile spf = GetKuroHoyoSkillProfile(type, lv0, lv1, lv2);
                gachaSkillDmgBonus = spf.skillDmgBonus;
                gachaBurstDmgBonus = spf.burstDmgBonus;
                gachaHealBonus     = spf.healPowerBonus;
                gachaCooldownHaste = spf.cooldownHaste;
                gachaCritRate      = std::clamp(0.08f + gear.critPct + spf.traceCritRate, 0.05f, 0.95f);
                gachaCritDmg       = 0.50f + gear.critDmgPct + spf.traceCritDmg;
                skillBurstScale    = spf.liberationMult;
                if (lv0 > 0 || lv1 > 0 || lv2 > 0) {
                    skillDmgScale     = spf.basicMult;
                    skillAbilityScale = spf.resonanceMult;
                    float traceCritMult = 1.0f + spf.traceCritRate * (0.50f + spf.traceCritDmg);
                    if (type != UnitType::HeroYume) {
                        damage *= spf.basicMult * traceCritMult;
                    }
                    armorPierceRatio = std::min(0.95f, armorPierceRatio + spf.tracePierce);
                    if (spf.traceAtkSpd > 0.0f) {
                        attackSpeed = std::max(0.14f, attackSpeed / (1.0f + spf.traceAtkSpd));
                    }
                    if (abilityCooldown > 0.4f && spf.cooldownHaste > 0.0f) {
                        abilityCooldown = std::max(0.6f, abilityCooldown * (1.0f - spf.cooldownHaste));
                    }
                }
                float hHpMul = 1.0f, hDmgMul = 1.0f, hCritDmgBonus = 0.0f;
                upgrades->getHeroStatScale(type, hHpMul, hDmgMul, hCritDmgBonus);
                maxHp *= hHpMul;
                if (type != UnitType::HeroYume) {
                    damage *= hDmgMul;
                }
                // Apply Duplicate General Talents (T1..T6)
                if (heroTalentRank >= 1) {
                    if (type == UnitType::HeroYume) {
                        maxHp *= 1.18f;
                        gachaHealBonus += 0.25f;
                    } else {
                        maxHp *= 1.12f;
                        damage *= 1.12f;
                        if (type == UnitType::HeroChronoTraveler) hCritDmgBonus += 0.18f;
                    }
                }
                if (heroTalentRank >= 2) {
                    gachaCooldownHaste = std::min(0.45f, gachaCooldownHaste + 0.10f);
                    moveSpeed *= 1.10f;
                    attackSpeed = std::max(0.14f, attackSpeed / 1.10f);
                }
                if (heroTalentRank >= 3) {
                    skillAbilityScale *= 1.18f;
                    skillDmgScale     *= 1.14f;
                }
                if (heroTalentRank >= 4) {
                    gachaHealBonus += 0.20f;
                    gachaSkillDmgBonus += 0.15f;
                }
                if (heroTalentRank >= 5) {
                    skillBurstScale *= 1.22f;
                }
                if (heroTalentRank >= 6) {
                    maxHp *= 1.25f;
                    gachaBurstDmgBonus += 0.25f;
                    if (type == UnitType::HeroYume) gachaHealBonus += 0.35f;
                }
                heroCritDmgBonus = hCritDmgBonus;
                UpgradeManager::HeroEvenBreakthroughBonus evBrk = upgrades->getHeroEvenBreakthroughBonus(type);
                armor += evBrk.armorFlat;
                gachaHealBonus += evBrk.healBonus;
                gachaSkillDmgBonus += evBrk.skillDmgBonus;
                gachaBurstDmgBonus += evBrk.burstDmgBonus;
                gearDmgReducePct = std::clamp(gearDmgReducePct + evBrk.dmgReduce, 0.0f, 0.50f);
                heroCritChance = std::clamp(0.12f + gear.critPct + spf.traceCritRate + evBrk.critRate + (heroTalentRank >= 6 ? 0.15f : 0.0f), 0.05f, 0.95f);
                gachaCritRate = heroCritChance;
                gachaCritDmg = 0.50f + gear.critDmgPct + spf.traceCritDmg + hCritDmgBonus + (type == UnitType::HeroChronoTraveler ? 0.0f : evBrk.critDmg);
                gachaCombatPower = ComputeGachaCombatPower(maxHp, damage, armor, gachaCritRate, gachaCritDmg,
                                                           gearDmgReducePct, gachaSkillDmgBonus, gachaBurstDmgBonus, spf.totalLevel);
            } else {
                UnitSkillScaleProfile baseSpf = GetKuroHoyoSkillProfile(type, 0, 0, 0);
                skillBurstScale = baseSpf.liberationMult;
                gachaCritRate   = 0.08f;
                gachaCritDmg    = 0.50f;
                if (const auto* core = upgrades->getEquippedTrainingCore(type)) {
                    maxHp *= (1.0f + core->hpPct);
                    armor += core->armorFlat;
                    moveSpeed *= (1.0f + core->moveSpdPct);
                    if (!IsOreHaulerType(type)) {
                        damage *= (1.0f + core->atkPct);
                        attackSpeed = std::max(0.16f, attackSpeed / (1.0f + core->atkSpdPct));
                    } else {
                        backpackCapacity = (int)std::lround((float)backpackCapacity * (1.0f + core->atkPct * 0.6f));
                    }
                    gachaCritRate = std::clamp(0.08f + core->critPct, 0.05f, 0.95f);
                }
                gachaCombatPower = ComputeGachaCombatPower(maxHp, damage, armor, gachaCritRate, gachaCritDmg,
                                                           0.0f, 0.0f, 0.0f, 0);
            }
        }
        if (type == UnitType::Miner) {
            damage = 0.0f; // Strictly non-combatant
        }

        // Generals exceeding 5,000 HP rely purely on raw HP for base armor, preserving Even Breakthrough signature Armor
        if (isGeneralUnit() && maxHp > 5000.0f) {
            armor = upgrades ? upgrades->getHeroEvenBreakthroughBonus(type).armorFlat : 0.0f;
        }
        // Global -50% enemy armor nerf so foes feel snappy & not overly bullet-sponge
        if (!isDefender) {
            armor *= 0.50f;
        }

        // Every soldier self-regenerates HP every 3.0s (Base 2.5% Max HP + Equipped Gear +HP/3S Substats)
        if (isDefender && type != UnitType::ExplosiveBarrel) {
            hpRegenPer3s = std::max(8.0f, std::round(maxHp * 0.025f)) + gearHpRegen3s;
        } else {
            hpRegenPer3s = 0.0f;
        }

        currentHp = maxHp;
    }



    void takeDamage(float rawDmg) {
        if (isDead || isInvulnerable) return;

        // Stage 1-5 Zombie Queen has Daoist Golden Body: immune until Act 4 Official Battle!
        if (type == UnitType::ZombieQueen && !isMortalEmpress) {
            return;
        }
        // Future Space-Time General 10% Spatial Phase Evasion (rebalanced from 18%)
        if (type == UnitType::HeroChronoTraveler && (rand() % 100) < 10) {
            return;
        }
        // Tactical Evasion Variants (Mist-Veil Phantom / Night-Mist Shadow Dancer)
        lastDamageEvaded = false;
        if (evadeChance > 0.001f && ((float)(rand() % 1000) / 1000.0f) < evadeChance) {
            lastDamageEvaded = true;
            return;
        }

        if (type == UnitType::ZombieMounted && isMounted) {
            // Mount takes damage first
            if (mountHp > rawDmg) {
                mountHp -= rawDmg;
            } else {
                float remainder = rawDmg - mountHp;
                mountHp = 0;
                isMounted = false;
                moveSpeed = 17.0f; // Slower on foot
                if (remainder > 0) riderHp = std::max(0.0f, riderHp - remainder);
            }
            currentHp = mountHp + riderHp;
            if (currentHp <= 0) isDead = true;
            return;
        }

        float effDmg = rawDmg;
        if (isDefender && IsWuVillageUnit(type)) {
            // Wu Village Passive 1 (Iron Body DR) + ZERO external buffs allowed
            WuSkillKit wk = GetWuSkillKit(type);
            effDmg *= (1.0f - wk.damageReduction);
        } else if (hasAegisProtection) {
            effDmg *= 0.5f; // Aegis Sanctuary 50% damage reduction
        }
        if (isDefender && !IsWuVillageUnit(type) && gearDmgReducePct > 0.0f) {
            effDmg *= (1.0f - gearDmgReducePct);
        }
        if (!isDefender && bossMirrorShieldTimer > 0.0f) {
            effDmg *= 0.55f; // Sanguine Mirror Cocoon absorbs 45% incoming damage
        }
        if (dmgResistRatio > 0.001f) {
            effDmg *= std::max(0.15f, 1.0f - dmgResistRatio);
        }
        float effectiveArmor = (isGeneralUnit() && maxHp > 5000.0f)
            ? 0.0f
            : (armor + ((!isDefender || !IsWuVillageUnit(type)) && bonusArmorTimer > 0.0f ? bonusArmorBuff : 0.0f));
        float effective = CalculateDamageTaken(effDmg, effectiveArmor);
        underFireTimer = 4.0f;
        currentHp = std::max(0.0f, currentHp - effective);
        if (currentHp <= 0) {
            currentHp = 0;
            isDead = true;
        }
    }

    void takeBlastDamage(float rawDmg) {
        if (isDead || isInvulnerable) return;
        if (hasBlastResistance) {
            takeDamage(rawDmg * 0.30f); // 70% explosive damage mitigation
        } else {
            takeDamage(rawDmg);
        }
    }

    void draw() {
        if (isDespawned) return;

        glPushMatrix();
        glTranslatef(pos.x, pos.y, pos.z);
        glRotatef(rotationY, 0, 1, 0);

        // Death dissolve fade
        if (isDead) {
            float fade = std::max(0.0f, 1.0f - deathTimer / 1.5f);
            glScalef(fade, fade, fade);
        }

        float swing = getAttackSwing();
        bool moving = (state == UnitState::Move);

        switch (type) {
            case UnitType::Knight:
                ModelDrawer::drawKnight(animTime, swing, moving, weaponDrawBlend);
                break;
            case UnitType::AscendedKnight:
                ModelDrawer::drawAscendedKnight(animTime, swing, moving, weaponDrawBlend);
                break;
            case UnitType::HeavyKnight:
                ModelDrawer::drawHeavyKnight(animTime, swing, moving, weaponDrawBlend);
                break;
            case UnitType::ColossusCyclops:
                ModelDrawer::drawCyclops(animTime, swing, moving);
                break;
            case UnitType::Miner:
                ModelDrawer::drawMiner(animTime, swing, oreCarried, backpackCapacity, moving);
                break;
            case UnitType::GoldCaravan:
                ModelDrawer::drawGoldCaravan(animTime, swing, oreCarried, backpackCapacity, moving);
                break;
            case UnitType::ArcaneAirship:
                ModelDrawer::drawArcaneBalloon(animTime, swing, oreCarried, backpackCapacity, moving,
                    (minerJobState == MinerJobState::Mining));
                break;
            case UnitType::TreasuryMint:
                ModelDrawer::drawTreasuryMint(animTime, swing, moving);
                break;
            case UnitType::ExplosiveBarrel:
                ModelDrawer::drawBarrel(animTime);
                break;
            case UnitType::IceMage:
                ModelDrawer::drawFrostMage(animTime, swing, moving);
                break;
            case UnitType::Assassin:
                ModelDrawer::drawAssassin(swing, animTime, moving, weaponDrawBlend);
                break;
            case UnitType::MountedKnight:
                ModelDrawer::drawMountedKnight(animTime, swing, moving, weaponDrawBlend);
                break;
            case UnitType::Paladin:
                ModelDrawer::drawPaladin(animTime, swing, moving, weaponDrawBlend);
                break;
            case UnitType::Pyromancer:
                ModelDrawer::drawPyromancer(animTime, swing, moving);
                break;
            case UnitType::StandardBearer:
                ModelDrawer::drawStandardBearer(animTime, swing, moving);
                break;
            case UnitType::SkyRider:
                ModelDrawer::drawSkyRider(animTime, swing, moving);
                break;
            case UnitType::Priest:
                ModelDrawer::drawPriest(animTime, swing, moving);
                break;
            case UnitType::BattleMedic:
                ModelDrawer::drawBattleMedic(animTime, swing, moving);
                break;
            case UnitType::ShieldSmith:
                ModelDrawer::drawShieldSmith(animTime, swing, moving);
                break;
            case UnitType::WarDrummer:
                ModelDrawer::drawWarDrummer(animTime, swing, moving);
                break;
            case UnitType::AegisKnight:
                ModelDrawer::drawAegisKnight(animTime, swing, moving, weaponDrawBlend);
                break;
            case UnitType::Alchemist:
                ModelDrawer::drawAlchemist(animTime, swing, moving);
                break;
            case UnitType::Bannerman:
                ModelDrawer::drawBannerman(animTime, swing, moving);
                break;
            case UnitType::Chaplain:
                ModelDrawer::drawChaplain(animTime, swing, moving);
                break;
            case UnitType::SupplyQuartermaster:
                ModelDrawer::drawSupplyQuartermaster(animTime, swing, moving);
                break;
            case UnitType::SupportThrower:
                ModelDrawer::drawSupportThrower(animTime, swing, moving);
                break;
            case UnitType::ZombieStandard:
            case UnitType::ZombieHorn:
                ModelDrawer::drawZombie(animTime, swing, moving);
                break;
            case UnitType::ZombieArcher:
                ModelDrawer::drawArcherZombie(animTime, swing, moving);
                break;
            case UnitType::ZombieMounted:
                ModelDrawer::drawMountedZombieKnight(isMounted, animTime, swing, moving);
                break;
            case UnitType::ZombieWarlock:
                ModelDrawer::drawWizardZombie(animTime, swing, moving);
                break;
            case UnitType::ZombieQueen:
                ModelDrawer::drawZombieQueen(animTime, swing, swing, moving);
                break;
            case UnitType::ZombieTank:
                ModelDrawer::drawZombieTank(animTime, swing, moving);
                break;
            case UnitType::ZombieSprint:
                ModelDrawer::drawZombieSprint(animTime, swing, moving);
                break;
            case UnitType::ZombieSniper:
                ModelDrawer::drawZombieSniper(animTime, swing, moving);
                break;
            case UnitType::Necromancer:
                ModelDrawer::drawNecromancer(animTime, swing, moving);
                break;
            case UnitType::OverlordBoss:
                ModelDrawer::drawOverlordBoss(animTime, swing, bossPhase, bossVariant == 1);
                break;
            case UnitType::MiniBossGraveTitan:
                ModelDrawer::drawMiniBossGraveTitan(animTime, swing, moving, isBossWindup);
                break;
            case UnitType::MiniBossAbyssalButcher:
                ModelDrawer::drawMiniBossAbyssalButcher(animTime, swing, moving, isBossWindup);
                break;
            case UnitType::MiniBossDreadRevenant:
                ModelDrawer::drawMiniBossDreadRevenant(animTime, swing, moving, isBossWindup);
                break;
            case UnitType::MiniBossBlightBehemoth:
                ModelDrawer::drawMiniBossBlightBehemoth(animTime, swing, moving, isBossWindup);
                break;
            case UnitType::MiniBossNetherColossus:
                ModelDrawer::drawMiniBossNetherColossus(animTime, swing, moving, isBossWindup);
                break;
            case UnitType::VampireThrall:
                ModelDrawer::drawVampireThrall(animTime, swing, moving);
                break;
            case UnitType::VampireBatStalker:
                ModelDrawer::drawVampireBatStalker(animTime, swing, moving);
                break;
            case UnitType::VampireCrossbow:
                ModelDrawer::drawVampireCrossbow(animTime, swing, moving);
                break;
            case UnitType::VampireNightmare:
                ModelDrawer::drawVampireNightmare(animTime, swing, moving);
                break;
            case UnitType::VampireBloodMage:
                ModelDrawer::drawVampireBloodMage(animTime, swing, moving);
                break;
            case UnitType::VampireLordBoss:
                ModelDrawer::drawVampireLordBoss(animTime, swing, bossPhase, isInvulnerable);
                break;
            case UnitType::VladNeneBoss:
                ModelDrawer::drawVampireLordBoss(animTime, swing, 6, isInvulnerable);
                break;
            case UnitType::Crossbowman:
            case UnitType::Halberdier:
            case UnitType::TempestMage:
            case UnitType::Shieldbreaker:
            case UnitType::SunCleric:
            case UnitType::Ballista:
            case UnitType::SentinelWarden:
            case UnitType::Valkyrie:
                ModelDrawer::drawSpecialistDefender(type, animTime, swing, moving);
                break;
            case UnitType::HeroEmpressXuanYu:
            case UnitType::HeroSirGalahad:
            case UnitType::HeroLadyZephyr:
            case UnitType::HeroCaptainLyra:
            case UnitType::HeroGrimIronbeard:
            case UnitType::HeroLordDave:
            case UnitType::HeroYume:
                ModelDrawer::drawHeroGeneral(type, animTime, swing, moving);
                break;
            case UnitType::HeroChronoTraveler: {
                static constexpr float kActStarts[4] = { 0.0f, 9.2f, 18.6f, 28.0f };
                float idleShowcaseClock = (idleStillTimer >= 180.0f && idleGachaAct >= 0 && idleGachaAct < 4)
                    ? (180.0f + kActStarts[idleGachaAct] + idleGachaActTimer)
                    : idleStillTimer;
                ModelDrawer::drawChronoTravelerGeneral(
                    animTime, swing, moving, false,
                    heroIntroTimer, heroIntroDuration,
                    skillCastAnimSlot,
                    (skillCastAnimTimer > 0.0f && skillCastAnimDuration > 0.0f)
                        ? std::clamp(1.0f - (skillCastAnimTimer / skillCastAnimDuration), 0.0f, 1.0f)
                        : 0.0f,
                    isCardFlightForm,
                    idleShowcaseClock,
                    walkPhase,
                    walkBlend);
                break;
            }
            default:
                if (IsOffBannerGeneral(type)) {
                    ModelDrawer::drawHeroGeneral(type, animTime, swing, moving);
                } else if (IsRaidBossType(type)) {
                    ModelDrawer::drawRaidBoss(GetRaidBossIndex(type), animTime, swing, moving, isBossWindup);
                } else if (GetUltimateTroopSpec(type)) {
                    ModelDrawer::drawUltimateChampion(type, animTime, swing, moving, weaponDrawBlend);
                } else if (GetExtraTroopSpec(type)) {
                    ModelDrawer::drawSpecialistDefender(type, animTime, swing, moving);
                } else if (GetExtraUndeadSpec(type)) {
                    ModelDrawer::drawExtraUndeadVariant(type, animTime, swing, moving);
                } else if (GetExtraVampireSpec(type)) {
                    ModelDrawer::drawExtraVampireVariant(type, animTime, swing, moving);
                }
                break;
        }

        if (isGeneralUnit() && !isDead && skillCastAnimTimer > 0.0f && skillCastAnimDuration > 0.01f) {
            float castProg = std::clamp(1.0f - (skillCastAnimTimer / skillCastAnimDuration), 0.0f, 1.0f);
            float castFade = std::sin(castProg * 3.14159f);
            Color4 elemCol = GetGeneralElementInfo(type).color;
            glPushMatrix();
            glDisable(GL_LIGHTING);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glDepthMask(GL_FALSE);
            glTranslatef(0.0f, 0.6f, 0.0f);
            glRotatef(animTime * 150.0f, 0, 1, 0);
            Renderer3D::drawTorus(14.0f + castProg * 8.0f, 0.45f, 6, 20, Color4(elemCol.r, elemCol.g, elemCol.b, 0.85f * castFade));
            glRotatef(-animTime * 270.0f, 0, 1, 0);
            for (int k = 0; k < 4; k++) {
                float a = (float)k * 1.57079f;
                glPushMatrix();
                glTranslatef(std::cos(a) * 12.0f, 2.0f + castProg * 14.0f, std::sin(a) * 12.0f);
                Renderer3D::drawOctahedron(1.2f, Color4(1.0f, 0.94f, 0.65f, 0.85f * castFade));
                glPopMatrix();
            }
            glDepthMask(GL_TRUE);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glEnable(GL_LIGHTING);
            glPopMatrix();
        }

        if (isBunnyGachaVariant && !isDead) {
            ModelDrawer::drawBunnyGachaAccessory(animTime, bunnyGachaRarity, IsOreHaulerType(type));
        }

        // Rebel Citizen visual indicator: Crimson Uprising Bandana & Flaming Torch
        if (isCitadelRebel && !isDead) {
            glPushMatrix();
            glTranslatef(0.0f, 11.8f, 0.0f);
            Renderer3D::drawCylinder(1.68f, 1.68f, 0.45f, 10, Color4(0.96f, 0.14f, 0.12f));
            glPopMatrix();
            glPushMatrix();
            glTranslatef(2.6f, 8.2f, 1.8f);
            Renderer3D::drawCylinder(0.22f, 0.16f, 3.6f, 6, Color4(0.42f, 0.24f, 0.12f));
            glTranslatef(0.0f, 2.1f, 0.0f);
            Renderer3D::setEmissive(Color4(1.0f, 0.48f, 0.10f), 1.0f);
            Renderer3D::drawSphere(0.72f, 8, 8, Color4(1.0f, 0.55f, 0.12f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }

        // Draw Ground Shadow under flying units
        if (isFlying && !isDead) {
            glPushMatrix();
            glTranslatef(0, -pos.y + 0.2f, 0);
            Renderer3D::drawCylinder(8.0f, 8.0f, 0.2f, 16, Color4(0.04f, 0.04f, 0.05f, 0.45f));
            glPopMatrix();
        }

        // Draw Pulsing Invulnerability Barrier Orb (Phase transition or Sanguine Mirror Cocoon)
        if ((isInvulnerable || bossMirrorShieldTimer > 0.0f) && !isDead) {
            glPushMatrix();
            glTranslatef(0, 16.0f, 0);
            float barrierPulse = 1.0f + 0.12f * std::sin(animTime * 6.0f);
            glScalef(barrierPulse, barrierPulse, barrierPulse);
            Renderer3D::setCrystalMaterial(95.0f);
            Color4 barrierCol = (bossMirrorShieldTimer > 0.0f)
                ? Color4(1.00f, 0.14f, 0.24f, 0.58f)
                : ((bossVariant == 1) ? Color4(0.25f, 0.85f, 1.0f, 0.5f) : Color4(0.85f, 0.2f, 0.95f, 0.5f));
            Renderer3D::drawSphere(22.0f, 14, 14, barrierCol);
            Renderer3D::resetMaterial();
            glPopMatrix();
        }

        // Elite Undead / Armored Juggernaut Runic Aura Ring
        if (isElite && !isDead && !isBoss() && !isMiniBoss()) {
            glPushMatrix();
            glTranslatef(0.0f, isFlying ? (-pos.y + 0.35f) : 0.35f, 0.0f);
            float pulse = 1.0f + 0.06f * std::sin(animTime * 4.5f);
            float ringRad = isArmoredJuggernaut ? (6.8f * pulse) : (4.8f * pulse);
            Color4 ringCol = isArmoredJuggernaut ? Color4(0.98f, 0.72f, 0.16f, 0.90f)
                                                 : Color4(0.96f, 0.24f, 0.36f, 0.85f);
            Renderer3D::setEmissive(ringCol, 0.55f);
            Renderer3D::drawTorus(ringRad, isArmoredJuggernaut ? 0.22f : 0.15f, 8, 22, ringCol);
            Renderer3D::clearEmissive();
            glPopMatrix();
        }

        // Elemental Status Effects VFX (Chill Slow Ring, Frozen Ice Prison & Burning Flames)
        if (!isDead) {
            if (hypnoTimer > 0.0f) {
                glPushMatrix();
                glTranslatef(0.0f, 15.8f + (isFlying ? pos.y * 0.1f : 0.0f), 0.0f);
                glRotatef(animTime * 110.0f, 0.0f, 1.0f, 0.0f);
                Color4 hCol = (activeHypnoKind == 1) ? Color4(1.00f, 0.18f, 0.72f)
                            : (activeHypnoKind == 3) ? Color4(0.68f, 0.36f, 1.00f)
                                                     : Color4(0.85f, 0.28f, 1.00f);
                Renderer3D::setEmissive(hCol, 0.92f);
                Renderer3D::drawTorus(2.8f, 0.22f, 6, 14, hCol);
                Renderer3D::drawTorus(1.6f, 0.14f, 6, 12, Color4(1.0f, 0.92f, 0.35f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
            if (slowTimer > 0.0f) {
                glPushMatrix();
                glTranslatef(0.0f, isFlying ? (-pos.y + 0.55f) : 0.55f, 0.0f);
                glRotatef(-animTime * 48.0f, 0.0f, 1.0f, 0.0f);
                Renderer3D::setEmissive(Color4(0.45f, 0.92f, 1.0f), 0.72f);
                Renderer3D::drawTorus(5.2f, 0.20f, 6, 16, Color4(0.45f, 0.94f, 1.0f, 0.85f));
                for (int c = 0; c < 4; c++) {
                    glPushMatrix();
                    glRotatef((float)c * 90.0f, 0.0f, 1.0f, 0.0f);
                    glTranslatef(5.2f, 1.2f + 0.5f * std::sin(animTime * 4.0f + (float)c), 0.0f);
                    Renderer3D::drawOctahedron(0.85f, Color4(0.65f, 0.96f, 1.0f));
                    glPopMatrix();
                }
                Renderer3D::clearEmissive();
                glPopMatrix();

                // Solid Ice Crystal Block Prison when Frozen!
                if (stunTimer > 0.0f) {
                    glPushMatrix();
                    glTranslatef(0.0f, 6.8f, 0.0f);
                    Renderer3D::setCrystalMaterial(95.0f);
                    Renderer3D::setEmissive(Color4(0.48f, 0.92f, 1.0f), 0.45f);
                    Renderer3D::drawBox(7.4f, 13.4f, 7.4f, Color4(0.55f, 0.95f, 1.0f, 0.42f));
                    glRotatef(35.0f, 0.0f, 1.0f, 0.0f);
                    Renderer3D::drawCone(4.4f, 15.0f, 6, Color4(0.68f, 0.97f, 1.0f, 0.36f));
                    Renderer3D::clearEmissive();
                    Renderer3D::resetMaterial();
                    glPopMatrix();
                }
            }

            if (burnTimer > 0.0f) {
                glPushMatrix();
                Renderer3D::setEmissive(Color4(1.0f, 0.42f, 0.06f), 0.90f);
                for (int f = 0; f < 4; f++) {
                    float angle = animTime * 90.0f + (float)f * 90.0f;
                    float rad = 2.6f;
                    float fx = std::cos(angle * 0.0174533f) * rad;
                    float fz = std::sin(angle * 0.0174533f) * rad;
                    float flickerH = 4.5f + 2.2f * std::sin(animTime * 11.0f + (float)f * 1.7f);
                    glPushMatrix();
                    glTranslatef(fx, 4.5f + (float)(f % 2) * 3.0f, fz);
                    Renderer3D::drawCone(1.55f, flickerH, 6, (f % 2 == 0) ? Color4(1.0f, 0.42f, 0.05f, 0.88f) : Color4(1.0f, 0.82f, 0.16f, 0.88f));
                    glPopMatrix();
                }
                glTranslatef(0.0f, 13.5f, 0.0f);
                Renderer3D::drawCone(1.8f, 5.2f + 1.5f * std::sin(animTime * 14.0f), 6, Color4(1.0f, 0.65f, 0.10f, 0.88f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        }

        // Draw Health Bar above unit
        drawHealthBar();

        glPopMatrix();
    }

    void drawHealthBar() {
        if (isDead || maxHp <= 0) return;
        // Under heavy enemy crowds, skip overhead bar draw for full-HP regular mobs to cut per-frame draw calls
        if (Renderer3D::s_crowdLodMode && currentHp >= maxHp * 0.999f &&
            !isSelected && !isGeneralUnit() && !isBoss() && !isMiniBoss() &&
            type != UnitType::ZombieQueen && !(type == UnitType::Miner && oreCarried > 0)) {
            return;
        }

        float barW = 12.0f;
        float barH = 1.4f;
        float barY = (type == UnitType::HeavyKnight || type == UnitType::ZombieMounted || type == UnitType::MountedKnight || type == UnitType::StandardBearer || type == UnitType::Necromancer) ? 28.0f : 22.0f;
        if (type == UnitType::ArcaneAirship) barY = 24.0f;
        if (type == UnitType::ZombieQueen) barY = 26.0f;
        if (isGeneralUnit()) {
            barW = 24.0f;
            barH = 2.0f;
            barY = 30.0f;
        }
        if (isArmoredJuggernaut) {
            barW = 24.0f;
            barH = 2.0f;
            barY = 30.0f;
        }
        if (type == UnitType::ColossusCyclops) {
            barW = 36.0f;
            barH = 2.8f;
            barY = 108.0f; // Clears 20m (100u) horned crown!
        } else if (isElite && !isBoss() && !isMiniBoss()) {
            barW = 15.5f;
            barH = 1.65f;
            barY = std::max(barY, 24.0f);
        }
        if (type == UnitType::OverlordBoss || type == UnitType::VampireLordBoss || isMiniBoss() || IsRaidBossType(type) || (type == UnitType::ZombieQueen && isMortalEmpress)) {
            barW = 34.0f;
            barH = 2.4f;
            barY = (type == UnitType::ZombieQueen) ? 32.0f : (IsRaidBossType(type) ? 54.0f : 46.0f);
        }
        float pct = std::max(0.0f, std::min(1.0f, currentHp / maxHp));

        glPushMatrix();
        glTranslatef(0, barY, 0);
        // Face camera
        glRotatef(-rotationY, 0, 1, 0);

        if (type == UnitType::ZombieQueen && !isMortalEmpress) {
            // Daoist Golden Body Barrier Bar (INVULNERABLE)
            Renderer3D::drawBox(barW * 1.5f, barH * 1.4f, 0.4f, Color4(0.15f, 0.05f, 0.05f, 0.95f));
            glPushMatrix();
            Renderer3D::drawBox(barW * 1.45f, barH * 1.1f, 0.45f, Color4(0.96f, 0.77f, 0.24f, 0.95f));
            glPopMatrix();
            glPopMatrix();
            return;
        }

        // Background dark bar
        Renderer3D::drawBox(barW, barH, 0.4f, Color4(0.1f, 0.1f, 0.1f));

        // Filled colored bar
        Color4 hpColor = isGeneralUnit() ? Color4(0.28f, 0.90f, 1.0f)
                                         : (isDefender ? Color4(0.2f, 0.85f, 0.3f) : Color4(0.9f, 0.2f, 0.2f));
        glPushMatrix();
        glTranslatef(-(barW * (1.0f - pct)) * 0.5f, 0, 0.1f);
        Renderer3D::drawBox(barW * pct, barH, 0.4f, hpColor);
        glPopMatrix();

        // If Miner is carrying ore, draw gold ore bag capacity bar above health bar
        if (type == UnitType::Miner && oreCarried > 0) {
            float bagPct = std::clamp((float)oreCarried / (float)backpackCapacity, 0.0f, 1.0f);
            glTranslatef(0, 2.2f, 0);
            Renderer3D::drawBox(barW, 1.2f, 0.4f, Color4(0.15f, 0.12f, 0.08f));
            glPushMatrix();
            glTranslatef(-(barW * (1.0f - bagPct)) * 0.5f, 0, 0.1f);
            Renderer3D::drawBox(barW * bagPct, 1.2f, 0.4f, Color4(1.0f, 0.85f, 0.2f));
            glPopMatrix();
        }

        glPopMatrix();
    }
};

} // namespace MedievalTD
