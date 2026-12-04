#pragma once

#include "Common.hpp"
#include "Unit.hpp"
#include "Audio.hpp"
#include "Renderer3D.hpp"
#include "UpgradeManager.hpp"
#include "SkinManager.hpp"
#include <vector>
#include <memory>
#include <unordered_map>
#include <random>
#include <string_view>

namespace MedievalTD {

struct ArtilleryShot {
    Vec3 startPos;
    Vec3 targetPos;
    float peakY;
    float progress;
    float duration;
    float damage;
    float aoeRadius;
    bool isDetonated;
};

struct ThrownBarrel {
    Vec3 startPos;
    Vec3 targetPos;
    float peakY;
    float progress;
    float duration;
    float rollAngle;
    float pitchAngle;
    bool isLanded;
    const UpgradeManager* upgrades;
};

struct RampartArrow {
    Vec3 startPos;
    Vec3 targetPos;
    float progress;
    float duration;
    float damage;
    bool isHit;
    int weaponTier = 0; // 0 = Longbow Arrow, 1 = Heavy Crossbow Bolt, 2 = Arcane Magic Rifle Blast
};

enum class ProjectileKind {
    Arrow,       // Longbow, Skeletal bone arrow, Aerial javelin (ballistic parabolic arc)
    MagicBolt,   // Frost shard, Greek fire, Cursed shadow nether orb, Soul skull, Void blast
    Bomb,        // Thrown powder keg / explosive barrel (catapult lob & tumbling)
    Rock         // Trebuchet 200kg rough granite artillery boulder
};

struct ActiveProjectile {
    ProjectileKind kind;
    Vec3 startPos;
    Vec3 targetPos;
    float progress = 0.0f;
    float duration = 1.0f;
    float peakY = 0.0f;
    float damage = 0.0f;
    float aoeRadius = 0.0f;
    bool isFromDefender = true;
    UnitType attackerType = UnitType::Knight;
    Color4 color = Color4(1, 1, 1);
    float armorPierceRatio = 0.0f;
    float bossMultiplier = 1.0f;
    float rollAngle = 0.0f;
    float pitchAngle = 0.0f;
    bool isFinished = false;
};

struct CommandMarker {
    Vec3 pos;
    float life = 0.0f;
    float maxLife = 1.0f;
    bool isAttack = false;
};

struct PendingSiegeLaunch {
    bool isArtillery; // true = stone artillery, false = explosive barrel
    float targetX;
    float targetZ;
    const UpgradeManager* upgrades;
    float timer = 0.0f;
    float loadDuration = 0.75f; // Soldier takes 0.75s to load projectile into the engine
};

struct GroundMeteorWarning {
    Vec3 pos;
    float radius = 38.0f;
    float timer = 0.0f;
    float duration = 1.6f;
    float damage = 140.0f;
    bool isFrost = false;
    Color4 color = Color4(1.0f, 0.25f, 0.15f);
};

struct ToxicHazardZone {
    Vec3 pos;
    float radius = 48.0f;
    float life = 7.0f;
    float tickTimer = 0.0f;
    float dpsDamage = 26.0f;
    bool isFrost = false;
};

struct BarrelShockwave {
    Vec3 pos;
    float maxRadius = BARREL_EXPLOSION_RADIUS;
    float life = 0.0f;
    float maxLife = 0.75f;
    Color4 color = Color4(1.0f, 0.42f, 0.10f, 1.0f);
};

struct CardData {
    UnitType type;
    std::string name;
    std::string shortName;
    CardCategory category;
    const char* iconSymbol;
    int cost;
    float cooldown;
    float currentCd;
    int unlockStage;
    float batchCdTotal = 0.0f;
    bool isBatchCooldown = false;
};

struct OutpostTent {
    Vec3 pos;
    float hp = 2000.0f;
    float maxHp = 2000.0f;
    float spawnTimer = 10.0f;
    float bannerWave = 0.0f;
    bool isDestroyed = false;
};

struct BunnyGiftBox {
    Vec3 pos;
    float age = 0.0f;
    float fuseTimer = 3.2f;
    int rarity = 1; // 0=N Prank, 1=R, 2=SR, 3=SSR Jackpot
};

struct OreMine {
    Vec3 pos;
    float maxOre = 1000.0f;
    float currentOre = 1000.0f;
    int id = 0;
};

class GameManager {
public:
    static constexpr int MAX_FIELD_DEFENDERS = 300;
    SoundSynthesizer audio;
    std::vector<std::unique_ptr<Unit>> defenders;

    int countLivingDefenders() const {
        int cnt = 0;
        for (const auto& d : defenders) {
            if (d && !d->isDead && !d->isDespawned) cnt++;
        }
        return cnt;
    }
    std::vector<std::unique_ptr<Unit>> zombies;
    std::vector<OreMine> oreMines;
    std::vector<BunnyGiftBox> bunnyGiftBoxes;
    std::vector<ArtilleryShot> artilleryShots;
    std::vector<ThrownBarrel> thrownBarrels;
    std::vector<RampartArrow> rampartArrows;
    std::vector<ActiveProjectile> activeProjectiles; // Realistic physics projectiles
    std::vector<CommandMarker> commandMarkers;
    std::vector<BarrelShockwave> barrelShockwaves;
    std::vector<GeneralSkillVfx> generalSkillVfx;
    std::vector<LightningArcVfx> lightningArcVfx;
    std::vector<Particle> particles;
    std::vector<FloatingText> floatingTexts;

    StageEnvironmentProfile activeEnv = GetStageEnvironmentProfile(1);
    float cameraShakeTimer = 0.0f;
    float cameraShakeIntensity = 0.0f;

    // Castle Wall Siege Loading Mechanism
    std::vector<PendingSiegeLaunch> pendingSiegeLaunches;
    bool isWallLoaderActive = false;
    bool isWallLoaderCarryingBarrel = false;
    float wallLoaderAnimTimer = 0.0f;

    int castleWallLevel = 0;
    int wallArcherLevel = 0;
    bool isCastleBreakthrough = false;
    float rampartArcherTimer = 0.0f;
    int   wallArMagAmmo[9] = { 30, 30, 30, 30, 30, 30, 30, 30, 30 };
    float wallArReloadTimer[9] = {};
    float wallArBloomHeat[9] = {};

    // Tactical Post-Dialogue Camera Pan + 3-Beat Intro Sequence ("READY... SET... DEFEND!")
    bool isStageIntro = false;
    float stageIntroTimer = 0.0f;
    int stageIntroBeatStage = 0;
    std::vector<std::unique_ptr<Unit>> introPreviewZombies;

    // Stage 1-5 Mini-Boss: Zombie Queen state
    bool isQueenSpawned = false;
    bool isQueenRetreated = false;
    bool queenFarewellSaid = false;
    float queenEncounterTimer = 0.0f;
    float queenRetreatTimer = 0.0f;
    float queenSummonTimer = 0.0f;
    int queenWalkDirection = -1; // -1 = advance forward, +1 = retreat backward
    Unit* queenUnitPtr = nullptr;

    // Acts VI-XII Defiant Queen's Undead Event: Occasional rogue remnants disobey Empress Xuan Yu & march with Vampires!
    float queenRebelTimer = 18.0f;
    int queenRebelEventsCount = 0;

    // Stage 1-10 & 2-10 Stationary Act Boss: Overlord Malakor / Primordial Lich Lord Vaelgor (5 Phases)
    Unit* bossUnitPtr = nullptr;
    int bossPhase = 1; // 1 to 5
    bool isBossDefeated = false;
    float bossSummonTimer = 0.0f;
    float bossMeteorTimer = 0.0f;
    float queenWaveTimer = 0.0f;

    // Boss Phase Transition, Ground Telegraphs & Hazard Pools
    bool isBossInPhaseTransition = false;
    float bossTransitionTimer = 0.0f;
    float bossTransitionDuration = 7.0f; // Scales tighter on higher difficulties
    int bossPendingPhase = 1;
    float bossSelfHealTimer = 0.0f;
    float bossDisruptTimer = 0.0f;
    bool bossUltimateGuardSpawned = false;
    static constexpr float BOSS_NOVA_RADIUS = 60.0f; // Lethal void/frost blast radius with visible ground telegraph
    std::vector<GroundMeteorWarning> meteorWarnings;
    std::vector<ToxicHazardZone> toxicZones;

    GameDifficulty activeDifficulty = GameDifficulty::Normal;
    int getDifficultyTier() const { return static_cast<int>(activeDifficulty); }
    const DifficultyConfig& getDifficultyConfig() const { return GetDifficultyConfig(activeDifficulty); }
    int scaleGoldEarned(int baseGold) const {
        if (baseGold <= 0) return 0;
        float mult = isFarmDomainMode ? GetFarmGoldMultiplier(activeDifficulty) : getDifficultyConfig().goldMult;
        return std::max(1, (int)std::lround((float)baseGold * mult));
    }
    int getPassiveGoldAmount() const {
        float mult = isFarmDomainMode ? GetFarmGoldMultiplier(activeDifficulty) : getDifficultyConfig().goldMult;
        return std::max(5, (int)std::lround((float)PASSIVE_GOLD_AMOUNT * mult));
    }
    void applyDifficultyToHostile(Unit* u) const {
        if (!u) return;
        const DifficultyConfig& dc = getDifficultyConfig();
        u->maxHp *= dc.hpMult;
        u->damage *= dc.dmgMult;
        if (isFarmDomainMode) {
            if (activeFarmDomain == FarmDomainType::Boss) {
                if (IsRaidBossType(u->type)) {
                    // Raid Boss stats are already calibrated by RaidBossSpec (only dc.hpMult/dc.dmgMult apply)
                } else {
                    double rHp = 1.0 + (double)std::clamp(activeRaidBossIdx, 0, RAID_BOSS_COUNT - 1) * 0.65;
                    double scaledHp = (double)u->maxHp * rHp;
                    u->maxHp = (float)std::min(scaledHp, 1.0e32);
                    u->damage *= (1.0f + (float)std::clamp(activeRaidBossIdx, 0, RAID_BOSS_COUNT - 1) * 0.14f);
                    u->armor += (float)std::clamp(activeRaidBossIdx, 0, RAID_BOSS_COUNT - 1) * 8.0f;
                }
            } else {
                double tierHp = GetFarmEnemyHpScale(activeFarmTier);
                double scaledHp = (double)u->maxHp * tierHp;
                u->maxHp = (float)std::min(scaledHp, 1.0e32);
                u->damage *= GetFarmEnemyDmgScale(activeFarmTier);
                u->armor += (float)std::max(0, activeFarmTier - 1) * 8.0f; // -50% enemy armor curve
            }
        }
        u->currentHp = u->maxHp;
        u->moveSpeed *= dc.moveSpeedMult;
        int tier = getDifficultyTier();
        if (u->isMiniBoss() || u->isBoss()) {
            if (u->abilityCooldown > 0.2f) {
                u->abilityCooldown = std::max(3.2f, u->abilityCooldown * dc.bossIntervalMult);
            }
            u->armor += (float)tier * (u->isBoss() ? 9.0f : 4.0f); // -50% boss armor bonus
            if (tier >= 3 && u->lifestealRatio > 0.0f) {
                u->lifestealRatio = std::min(0.20f, u->lifestealRatio + (tier == 4 ? 0.05f : 0.03f));
            }
        } else if (tier >= 3 && u->lifestealRatio > 0.0f) {
            u->lifestealRatio = std::min(0.15f, u->lifestealRatio + (tier == 4 ? 0.04f : 0.02f));
        }
    }

    bool isActBossStage() const {
        if (isPart1Mode) return false;
        return currentStage == 10 || currentStage == 80 || currentStage == 100 ||
               (currentStage >= 120 && (currentStage % 20) == 0);
    }
    Vec3 getActBossAnchor() const {
        return isAct2() ? Vec3(getFieldMaxX() - 210.0f, 0.0f, 0.0f) : Vec3(getFieldMaxX() - 185.0f, 0.0f, 0.0f);
    }

    float castleMaxHp = CASTLE_MAX_HP;
    float castleHp = CASTLE_MAX_HP;
    float castleArmor = 0.0f;
    int gold = 1000;
    float passiveGoldTimer = 0;
    int currentStage = 1;

    float stageTimer = 0;
    float waveTimer = 0;
    bool isHugeWaveTriggered = false;
    bool isStageWon = false;
    bool isStageLost = false;

    // Tactical Discrete Wave Engine (Act-Scaled Waves: 10 / 20 / 28 / 40 / 20)
    static constexpr float STAGE_PREP_DURATION = 22.0f; // Tactical opening preparation window before Wave 1
    bool isStagePrepPhase = false;
    float stagePrepTimer = 0.0f;
    int currentWave = 1;
    int totalWaves = 10;
    int waveTotalUndead = 0;
    int waveSpawnedUndead = 0;
    int waveKilledUndead = 0;
    bool isWaveBreak = false;
    bool isPreFlagWarning = false;
    float waveBreakTimer = 0.0f;
    float waveElapsedTimer = 0.0f;
    float waveMaxDuration = 22.0f;
    const float WAVE_BREAK_DELAY = 3.5f;
    float waveSpawnSubTimer = 0.0f;
    int stageHeavyArmorQuota = 0;
    int stageHeavyArmorSpawned = 0;
    int waveHeavyPending = 0;
    std::vector<UnitType> act4UndeadDeck;
    size_t act4DeckCursor = 0;
    void refillAct4UndeadDeck() {
        act4UndeadDeck = GetAllFieldUndeadRoster();
        static std::mt19937 rng((unsigned int)(time(nullptr) ^ 0x4A40));
        std::shuffle(act4UndeadDeck.begin(), act4UndeadDeck.end(), rng);
        act4DeckCursor = 0;
    }
    UnitType drawNextAct4Undead() {
        if (act4UndeadDeck.empty() || act4DeckCursor >= act4UndeadDeck.size()) {
            refillAct4UndeadDeck();
        }
        return act4UndeadDeck[act4DeckCursor++];
    }
    static float GetStageCrowdMultiplier(int stageNum1Based) {
        return 1.0f + 0.10f * (float)std::max(0, stageNum1Based - 1);
    }
    static int getStageHeavyArmorQuota(int stage, int diffTier = 0) {
        int act = GetStageAct(stage);
        int base = 0;
        if (act == 2) base = 2;
        else if (act == 3) base = 4;
        else if (act == 4) base = 6;
        else if (act == 5) base = 4;
        else if (act >= 6) base = 5 + (act - 6) * 2;
        if (diffTier >= 1) {
            base += (act == 1) ? ((stage >= 6) ? diffTier : 0) : (diffTier * 2);
        }
        return base;
    }
    void promoteAct2EliteAndSpeed(Unit* u) const {
        if (!u || isEndlessMode || currentStage < 21 || u->isBoss() || u->isMiniBoss()) return;
        u->isElite = true;
        int actNum = GetStageAct(currentStage);
        int tier = getDifficultyTier();
        // Post 1-20 Elite Speed/Armor scaling without inflating enemy maxHp across difficulties
        float spdMult = 1.15f + (float)std::max(0, actNum - 2) * 0.02f;
        u->moveSpeed = std::max(u->moveSpeed * spdMult, 34.0f);
        u->damage *= (1.05f + (float)std::max(0, actNum - 2) * 0.02f);
        u->armor += 15.0f + (float)std::max(0, actNum - 2) * 8.0f;
        if (tier >= 2) {
            u->hasBlastResistance = true;
        }
        if (tier >= 3) {
            u->lifestealRatio = std::max(u->lifestealRatio, 0.04f + (float)(tier - 2) * 0.02f);
        }
        if (!u->isArmoredJuggernaut && u->name.rfind("Elite ", 0) != 0) {
            u->name = "Elite " + u->name;
        }
    }
    std::vector<int> getFlagWaves() const {
        int act = GetStageAct(currentStage);
        if (currentStage == 1) return { totalWaves };
        switch (act) {
            case 1:
                // 1-2..1-4: 1 flag; 1-5..1-20 ("tu 1-10 co 2 co"): 2 flags at midpoint & finale
                if (currentStage >= 5) return { 5, totalWaves };
                return { totalWaves };
            case 2:
                // Act II (20 waves): 4 Flag Milestones
                return { 5, 10, 15, 20 };
            case 3:
                // Act III (28 waves): 5 Flag Milestones
                return { 6, 12, 17, 23, 28 };
            case 4:
                // Act IV (40 Elite waves): 5 Flag Milestones across ALL Undead types
                return { 8, 16, 24, 32, 40 };
            case 5:
                // Act V (20 Airborne Vampire Elite waves): 4 Flag Milestones
                return { 5, 10, 15, 20 };
            default: {
                // Acts VI-XII (24..45 waves): 4 evenly spaced Flag Waves
                int q1 = std::max(1, totalWaves / 4);
                int q2 = std::max(q1 + 1, totalWaves / 2);
                int q3 = std::max(q2 + 1, (totalWaves * 3) / 4);
                return { q1, q2, q3, totalWaves };
            }
        }
    }

    bool hasFlagAtWave(int wave) const {
        for (int fw : getFlagWaves()) {
            if (fw == wave) return true;
        }
        return false;
    }

    float getWaveProgress() const {
        if (totalWaves <= 0) return 0.0f;
        float base = (float)(currentWave - 1) / (float)totalWaves;
        float curr = (waveTotalUndead > 0) ? ((float)waveKilledUndead / (float)waveTotalUndead) : 0.0f;
        return std::clamp(base + curr * (1.0f / (float)totalWaves), 0.0f, 1.0f);
    }

    // Per-Stage Unique Battlefield Dimensions, Biome, Layout, Weather & Deterministic Day/Night
    void refreshStageEnvironment() {
        activeEnv = GetStageEnvironmentProfile(
            currentStage,
            isEndlessMode, endlessDay,
            isSubStageMode, activeSubStageIdx,
            isFarmDomainMode, activeFarmDomain, activeFarmTier
        );
    }

    WeatherCombatMods getActiveWeatherMods() const {
        return GetWeatherCombatMods(activeEnv.weather);
    }

    float getWeatherDamageMultiplier(UnitType attackerType) const {
        WeatherCombatMods mods = getActiveWeatherMods();
        switch (GetUnitMagicElement(attackerType)) {
            case MagicElement::Fire:       return mods.fireDmgMult;
            case MagicElement::Ice:        return mods.iceDmgMult;
            case MagicElement::Lightning:  return mods.lightningDmgMult;
            case MagicElement::NatureWood: return mods.natureWoodDmgMult;
            case MagicElement::LightSolar: return mods.lightDmgMult;
            case MagicElement::Geo:        return mods.geoDmgMult;
            case MagicElement::Chrono:     return mods.chronoDmgMult;
            default:                       return 1.0f;
        }
    }

    int getEffectiveIceFreezeChancePct(int basePct) const {
        WeatherCombatMods mods = getActiveWeatherMods();
        return std::clamp(basePct + mods.iceFreezeChanceAddPct, 8, 92);
    }

    float getEffectiveIceFreezeDuration(float baseDur) const {
        WeatherCombatMods mods = getActiveWeatherMods();
        return std::max(0.8f, baseDur + mods.iceFreezeDurAdd);
    }

    void spawnGeneralSkillVfx(Unit* gen, int slot, const Vec3& targetPos, float radius, const Color4& primaryCol) {
        if (!gen) return;
        GeneralVfxKind kind = GeneralVfxKind::ElementalBurst;
        Color4 secCol(0.95f, 0.92f, 0.55f);
        switch (gen->type) {
            case UnitType::HeroEmpressXuanYu:  kind = GeneralVfxKind::JadeLotusSanctuary;  secCol = Color4(1.00f, 0.86f, 0.34f); break;
            case UnitType::HeroSirGalahad:     kind = GeneralVfxKind::LionheartRadiance;   secCol = Color4(1.00f, 0.96f, 0.65f); break;
            case UnitType::HeroLadyZephyr:     kind = GeneralVfxKind::GlacialBlizzard;     secCol = Color4(0.82f, 0.97f, 1.00f); break;
            case UnitType::HeroCaptainLyra:    kind = GeneralVfxKind::OrbitalLanceBarrage; secCol = Color4(0.95f, 0.98f, 0.55f); break;
            case UnitType::HeroGrimIronbeard:  kind = GeneralVfxKind::VolcanicEarthshatter;secCol = Color4(1.00f, 0.36f, 0.10f); break;
            case UnitType::HeroLordDave:       kind = GeneralVfxKind::ExcaliburSupernova;  secCol = Color4(1.00f, 0.42f, 0.14f); break;
            case UnitType::HeroChronoTraveler: kind = GeneralVfxKind::ChronoParadoxRift;   secCol = Color4(0.35f, 0.96f, 1.00f); break;
            case UnitType::HeroYume:           kind = GeneralVfxKind::BlossomDreamLullaby; secCol = Color4(1.00f, 0.88f, 0.45f); break;
            default: {
                GeneralElement el = GetGeneralElementInfo(gen->type).elem;
                if (el == GeneralElement::Pyro) secCol = Color4(1.00f, 0.78f, 0.22f);
                else if (el == GeneralElement::Frost) secCol = Color4(0.84f, 0.98f, 1.00f);
                else if (el == GeneralElement::Wind) secCol = Color4(0.75f, 1.00f, 0.86f);
                else if (el == GeneralElement::Chrono) secCol = Color4(0.98f, 0.50f, 0.92f);
                else secCol = Color4(1.00f, 0.92f, 0.55f);
                break;
            }
        }
        float lifeDur = (slot == 2) ? 1.55f : ((slot == 1) ? 1.20f : 1.05f);
        GeneralSkillVfx vfx;
        vfx.kind = kind;
        vfx.element = GetGeneralElementInfo(gen->type).elem;
        vfx.origin = gen->pos;
        vfx.targetPos = targetPos;
        vfx.radius = radius;
        vfx.slot = slot;
        vfx.life = 0.0f;
        vfx.maxLife = lifeDur;
        vfx.primaryCol = primaryCol;
        vfx.secondaryCol = secCol;
        generalSkillVfx.push_back(vfx);

        // Layered ground shockwaves for crisp 3D tactical readability
        barrelShockwaves.push_back({ targetPos, radius, 0.0f, (slot == 2) ? 0.68f : 0.48f, primaryCol });
        if (slot == 2) {
            barrelShockwaves.push_back({ targetPos, radius * 0.62f, 0.0f, 0.42f, secCol });
            cameraShakeTimer = 0.36f;
            cameraShakeIntensity = 4.2f;
        } else if (slot == 0) {
            cameraShakeTimer = std::max(cameraShakeTimer, 0.14f);
            cameraShakeIntensity = std::max(cameraShakeIntensity, 2.0f);
        }
    }

    bool isAct2() const { return activeEnv.isDualGate; }
    float getFieldMaxX() const { return activeEnv.fieldMaxX; }
    float getFieldMinZ() const { return -activeEnv.fieldHalfZ; }
    float getFieldMaxZ() const { return activeEnv.fieldHalfZ; }
    float getPlayerDeployMaxX() const { return activeEnv.playerDeployMaxX; }
    float getEnemySpawnX() const { return activeEnv.enemySpawnX; }
    Vec3 getSpawnGate(float destZ) const {
        // Spawn strictly East of the curtain wall face (WALL_EAST_X = -314 -> -296) so Boids separation NEVER pushes troops behind the wall!
        if (isAct2()) {
            return (destZ < 0.0f) ? Vec3(WALL_EAST_X + 18.0f, 0.0f, -165.0f)
                                  : Vec3(WALL_EAST_X + 18.0f, 0.0f,  165.0f);
        }
        return Vec3(WALL_EAST_X + 18.0f, 0.0f, 0.0f);
    }

    // Dedicated East-Bank Ore Gear-Lift Hoppers (Zero bridge/gate traffic for Miners & Caravans!)
    Vec3 getGoldGearDropoffPos(float unitZ) const {
        float hopZ = isAct2() ? (unitZ < 0.0f ? -48.0f : 48.0f)
                              : (unitZ < 0.0f ? -115.0f : 115.0f);
        return Vec3(MOAT_EAST_X + 18.0f, 0.0f, hopZ);
    }

    static float getUnitCollisionRadius(const Unit* u) {
        if (!u) return 8.0f;
        if (u->type == UnitType::ColossusCyclops) return 22.0f;
        if (u->type == UnitType::MountedKnight || u->type == UnitType::GoldCaravan) return 12.5f;
        if (IsSacrificeEliteType(u->type)) return 11.0f;
        if (u->isGeneralUnit()) return 9.0f;
        return 7.8f;
    }

    // Rear City Behind Wall (Halved from 2260x1960 -> 1140x980: X = -340..-1480, Z = +/-490) & 2x Battlefield Bounds
    static constexpr float CITY_MIN_X = -1450.0f;          // Just inside West Perimeter Wall (-1480)
    static constexpr float CITY_MAX_Z = 470.0f;            // Just inside North/South City Walls (+/-490)
    static constexpr float WALL_WEST_X = -364.0f;          // Fortress Curtain Wall West Face
    static constexpr float WALL_EAST_X = -314.0f;          // Fortress Curtain Wall East Face
    static constexpr float GATE_SAFE_HALF_Z = 68.0f;       // Widened 136u clear passage inside Gatehouse Archways
    static constexpr float MOAT_WEST_X = -280.0f;
    static constexpr float MOAT_EAST_X = -170.0f;          // 110u wide River channel & 114u long oak bridges
    static constexpr float MOAT_BRIDGE_SAFE_HALF_Z = 78.0f; // Widened 156u clear passage across oak drawbridges

    bool isPlayableDeployPos(float x, float z, bool allowEnemyZone) const {
        float maxX = allowEnemyZone ? getFieldMaxX() : getPlayerDeployMaxX();
        if (x < WALL_EAST_X + 8.0f || x > maxX) return false;
        return (z >= getFieldMinZ() && z <= getFieldMaxZ());
    }

    float getNearestBridgeZ(float z) const {
        if (isAct2()) {
            return (z < 0.0f) ? -165.0f : 165.0f;
        }
        return 0.0f;
    }

    bool isInGateCorridorZ(float z, float radius = 6.0f) const {
        float safeHalf = std::max(14.0f, GATE_SAFE_HALF_Z - std::min(7.0f, radius * 0.4f));
        if (isAct2()) {
            return std::abs(z - (-165.0f)) <= safeHalf || std::abs(z - 165.0f) <= safeHalf;
        }
        return std::abs(z) <= safeHalf;
    }

    bool isOnDrawbridgeZ(float z, float radius = 6.0f) const {
        float safeHalf = std::max(16.0f, MOAT_BRIDGE_SAFE_HALF_Z - std::min(10.0f, radius * 0.5f));
        if (isAct2()) {
            return std::abs(z - (-165.0f)) <= safeHalf || std::abs(z - 165.0f) <= safeHalf;
        }
        return std::abs(z) <= safeHalf;
    }

    bool isBlockedByTerrain(float x, float z, float radius = 6.0f) const {
        if (isOpenWorldMode) return false;
        // 1. Defensive Castle Moat Water (outside oak drawbridges)
        if (x >= (MOAT_WEST_X - radius * 0.5f) && x <= (MOAT_EAST_X + radius * 0.5f)) {
            if (!isOnDrawbridgeZ(z, radius)) return true;
        }
        // 2. Fortress Curtain Wall Masonry (outside open Gatehouse Archways)
        if (x >= (WALL_WEST_X - radius * 0.5f) && x <= (WALL_EAST_X + radius * 0.5f)) {
            if (!isInGateCorridorZ(z, radius)) return true;
        }
        // 3. Central Citadel Fountain basin (X = -490, Z = 0)
        float dxF = x - (-490.0f);
        float dzF = z;
        float fRad = 16.5f + radius;
        if (dxF * dxF + dzF * dzF < fRad * fRad) return true;
        return false;
    }

    bool isOverWater(float x, float z, float radius = 6.0f) const {
        if (isOpenWorldMode) return false;
        if (x >= (MOAT_WEST_X - radius * 0.5f) && x <= (MOAT_EAST_X + radius * 0.5f)) {
            if (!isOnDrawbridgeZ(z, radius)) return true;
        }
        float dxF = x - (-490.0f);
        float dzF = z;
        float fRad = 16.5f + radius;
        if (dxF * dxF + dzF * dzF < fRad * fRad) return true;
        return false;
    }

    static void pushOutRect(Vec3& pos, float cx, float cz, float halfX, float halfZ, float radius) {
        float hx = halfX + radius;
        float hz = halfZ + radius;
        float dx = pos.x - cx;
        float dz = pos.z - cz;
        if (std::abs(dx) < hx && std::abs(dz) < hz) {
            float ox = hx - std::abs(dx);
            float oz = hz - std::abs(dz);
            if (ox < oz) {
                pos.x = cx + (dx >= 0.0f ? hx : -hx);
            } else {
                pos.z = cz + (dz >= 0.0f ? hz : -hz);
            }
        }
    }

    void snapToDryLand(Vec3& pos, float radius = 7.8f, float preferDirX = 0.0f) const {
        if (isOpenWorldMode) {
            pos.x = std::clamp(pos.x, -880.0f + radius, 880.0f - radius);
            pos.z = std::clamp(pos.z, -880.0f + radius, 880.0f - radius);
            return;
        }
        // 0. Global Map Clamp (Citadel City + Battlefield)
        pos.x = std::clamp(pos.x, CITY_MIN_X + radius * 0.4f, getFieldMaxX() - 14.0f);
        if (pos.x < WALL_EAST_X) {
            pos.z = std::clamp(pos.z, -CITY_MAX_Z + radius * 0.4f, CITY_MAX_Z - radius * 0.4f);
        } else {
            pos.z = std::clamp(pos.z, getFieldMinZ() + 14.0f, getFieldMaxZ() - 14.0f);
        }

        // 1. City Landmark Basins & Structures
        // Fountain (X=-490, Z=0)
        float dxF = pos.x - (-490.0f);
        float dzF = pos.z;
        float fRad = 17.0f + radius;
        float fDistSq = dxF * dxF + dzF * dzF;
        if (fDistSq < fRad * fRad) {
            float d = std::sqrt(std::max(0.0001f, fDistSq));
            pos.x = -490.0f + (dxF / d) * fRad;
            pos.z = (dzF / d) * fRad;
        }
        if (pos.x < WALL_WEST_X + 10.0f) {
            pushOutRect(pos, -615.0f,   0.0f, 32.0f, 28.0f, radius); // Royal Palace Keep
            pushOutRect(pos, -500.0f, -95.0f, 34.0f, 22.0f, radius); // Cathedral
            pushOutRect(pos, -580.0f,  95.0f, 18.0f, 18.0f, radius); // Windmill Plinth
            pushOutRect(pos, -410.0f,  25.0f, 20.0f, 18.0f, radius); // Market Square
        }

        // 2. Fortress Curtain Wall Masonry (passable cleanly via Gatehouse Archway corridors!)
        // Always push non-retreating units EAST onto the battlefield side (WALL_EAST_X + 4.0f) so nobody slips behind the wall!
        float wallWEdge = WALL_WEST_X - radius * 0.5f;
        float wallEEdge = WALL_EAST_X + radius * 0.5f;
        if (pos.x >= wallWEdge && pos.x <= wallEEdge) {
            float bz = getNearestBridgeZ(pos.z);
            float safeGateHalf = std::max(6.0f, GATE_SAFE_HALF_Z - std::min(7.0f, radius * 0.4f));
            if (isInGateCorridorZ(pos.z, radius)) {
                pos.z = std::clamp(pos.z, bz - safeGateHalf, bz + safeGateHalf);
            } else if (pos.x > WALL_WEST_X + 6.0f && pos.x < WALL_EAST_X - 6.0f && std::abs(pos.z - bz) <= safeGateHalf + 14.0f) {
                pos.z = std::clamp(pos.z, bz - safeGateHalf, bz + safeGateHalf);
            } else {
                bool goEast = (preferDirX < -0.25f && pos.x < CASTLE_WALL_X) ? false : true;
                pos.x = goEast ? (wallEEdge + 2.0f) : (wallWEdge - 1.5f);
            }
        }

        // 3. Moat Water Channel (passable ONLY across Oak Drawbridges!)
        float westEdge = MOAT_WEST_X - radius * 0.5f;
        float eastEdge = MOAT_EAST_X + radius * 0.5f;
        if (pos.x >= westEdge && pos.x <= eastEdge) {
            float bz = getNearestBridgeZ(pos.z);
            float safeHalf = std::max(8.0f, MOAT_BRIDGE_SAFE_HALF_Z - std::min(10.0f, radius * 0.5f));
            if (isOnDrawbridgeZ(pos.z, radius)) {
                pos.z = std::clamp(pos.z, bz - safeHalf, bz + safeHalf);
            } else if (pos.x > MOAT_WEST_X + 6.0f && pos.x < MOAT_EAST_X - 6.0f && std::abs(pos.z - bz) <= safeHalf + 18.0f) {
                pos.z = std::clamp(pos.z, bz - safeHalf, bz + safeHalf);
            } else {
                float dWest = std::abs(pos.x - (westEdge - 1.5f));
                float dEast = std::abs(pos.x - (eastEdge + 1.5f));
                bool goEast = (preferDirX > 0.1f) ? true : ((preferDirX < -0.1f) ? false : (dEast <= dWest));
                pos.x = goEast ? (eastEdge + 1.5f) : (westEdge - 1.5f);
            }
        }
    }

    void enforceDryLandPosition(Unit* u, float preferDirX = 0.0f) const {
        if (!u || u->isDead || u->isFlying || u->type == UnitType::ExplosiveBarrel) return;
        // One-way Eastern Wall Guard: normal troops and zombies can never be pushed or stuck behind the Castle Wall!
        if (!u->isCitadelRebel && !u->isGeneralUnit() && u->pos.x < WALL_EAST_X + 6.0f) {
            u->pos.x = WALL_EAST_X + 6.0f;
            preferDirX = 1.0f;
        }
        snapToDryLand(u->pos, getUnitCollisionRadius(u), preferDirX);
    }

    Vec3 getBridgeAwareTarget(const Unit* u, const Vec3& target) const {
        if (!u || u->isFlying) return target;
        float rad = getUnitCollisionRadius(u);

        // 1. Moving East -> Steer cleanly through Castle Gatehouse (-364..-314) & Moat Drawbridge (-267..-223)
        if (target.x > u->pos.x + 1.0f) {
            if (u->pos.x < WALL_EAST_X + 2.0f && target.x > WALL_WEST_X) {
                float bz = getNearestBridgeZ((u->pos.x < WALL_WEST_X) ? target.z : u->pos.z);
                if (u->pos.x < WALL_WEST_X && !isInGateCorridorZ(u->pos.z, rad + 2.0f)) {
                    return Vec3(WALL_WEST_X - 8.0f, 0.0f, bz);
                }
                if (u->pos.x < WALL_EAST_X + 6.0f && target.x > WALL_EAST_X) {
                    return Vec3(WALL_EAST_X + 10.0f, 0.0f, bz);
                }
            }
            if (u->pos.x < MOAT_EAST_X + 2.0f && target.x > MOAT_WEST_X) {
                float bz = getNearestBridgeZ((u->pos.x < MOAT_WEST_X) ? target.z : u->pos.z);
                if (u->pos.x < MOAT_WEST_X && !isOnDrawbridgeZ(u->pos.z, rad + 2.5f)) {
                    return Vec3(MOAT_WEST_X - 8.0f, 0.0f, bz);
                }
                if (u->pos.x < MOAT_EAST_X + 6.0f && target.x > MOAT_EAST_X) {
                    return Vec3(MOAT_EAST_X + 10.0f, 0.0f, bz);
                }
            }
        }

        // 2. Moving West -> Steer cleanly over Moat Drawbridge & through Gatehouse into Citadel City
        if (target.x < u->pos.x - 1.0f) {
            if (u->pos.x > MOAT_WEST_X - 2.0f && target.x < MOAT_EAST_X) {
                float bz = getNearestBridgeZ((u->pos.x > MOAT_EAST_X) ? u->pos.z : target.z);
                if (u->pos.x > MOAT_EAST_X && !isOnDrawbridgeZ(u->pos.z, rad + 2.5f)) {
                    return Vec3(MOAT_EAST_X + 8.0f, 0.0f, bz);
                }
                if (u->pos.x > MOAT_WEST_X - 6.0f && target.x < MOAT_WEST_X) {
                    return Vec3(MOAT_WEST_X - 10.0f, 0.0f, bz);
                }
            }
            if (u->pos.x > WALL_WEST_X - 2.0f && target.x < WALL_EAST_X) {
                float bz = getNearestBridgeZ((u->pos.x > WALL_EAST_X) ? u->pos.z : target.z);
                if (u->pos.x > WALL_EAST_X && !isInGateCorridorZ(u->pos.z, rad + 2.0f)) {
                    return Vec3(WALL_EAST_X + 8.0f, 0.0f, bz);
                }
                if (u->pos.x > WALL_WEST_X - 6.0f && target.x < WALL_WEST_X) {
                    return Vec3(WALL_WEST_X - 10.0f, 0.0f, bz);
                }
            }
        }

        // 3. Inside Citadel City: steer gently around Central Keep / Fountain if directly in path
        if (u->pos.x < WALL_WEST_X - 10.0f && target.x < WALL_WEST_X - 10.0f) {
            float minZSeg = std::min(u->pos.z, target.z);
            float maxZSeg = std::max(u->pos.z, target.z);
            if (minZSeg < 22.0f && maxZSeg > -22.0f && ((u->pos.x < -645.0f && target.x > -585.0f) || (u->pos.x > -585.0f && target.x < -645.0f))) {
                float detourZ = ((u->pos.z + target.z) * 0.5f >= 0.0f) ? 46.0f : -46.0f;
                return Vec3(-615.0f, 0.0f, detourZ);
            }
            if (minZSeg < 18.0f && maxZSeg > -18.0f && ((u->pos.x < -512.0f && target.x > -468.0f) || (u->pos.x > -468.0f && target.x < -512.0f))) {
                float detourZ = ((u->pos.z + target.z) * 0.5f >= 0.0f) ? 32.0f : -32.0f;
                return Vec3(-490.0f, 0.0f, detourZ);
            }
        }
        return target;
    }

    // Investment Fund reward on stage clear
    int stageRewardAmount = 500;
    bool rewardClaimed = false;
    bool isSubStageMode = false;
    int activeSubStageIdx = -1; // 0..19 across Act 6-7 Sub-Stages (6-1S..7-19S)
    bool isPart1Mode = false;
    int activePart1StageIdx = -1;
    bool isThirdPersonBattleMode = false;
    bool isOpenWorldMode = false;
    bool isPart1StoryClear = false;
    Unit* openWorldSlots[5] = {};
    std::string openWorldSlotNames[5];
    int openWorldSlotCount = 0;
    bool isFarmDomainMode = false;
    FarmDomainType activeFarmDomain = FarmDomainType::Gold;
    int activeFarmTier = 1;    // 1..10 Roman I..X (Tier 2..10 nerfed 2.5x)
    int activeFarmRunMult = 1; // 1..10x Reward & Stamina Multiplier
    int activeRaidBossIdx = 0; // 0..11 for 12 Multi-Headed 4-Armed Raid Bosses
    int activeCampaignRunMult = 1; // 1..40x Campaign & Sub-Stage Run Multiplier
    int activeFarmStaminaSpent = 0;
    bool farmStaminaRefunded = false;
    bool farmRaidQuotaRefunded = false;
    int lastRefundedFarmStamina = 0;
    float emperorTetherTimer = 0.0f;
    float emperorCurseTimer = 0.0f;
    float emperorShieldTimer = 0.0f;
    float emperorFlankTimer = 0.0f;
    float neneSuccubusTimer = 0.0f;
    int   neneSkillCursor = 0;
    bool  pendingNenePossessionPersist = false;
    bool  neneWasPossessedAtStageStart = false;
    bool  pendingVladNene520Cutscene = false;

    // Endless Mode & Military Outpost Tents
    std::vector<OutpostTent> outpostTents;
    bool isEndlessMode = false;
    int endlessDay = 1;
    float dayTimer = 0.0f;
    float dayDuration = 75.0f;
    bool isEndlessDayBreak = false;
    float endlessDayBreakTimer = 0.0f;
    static constexpr float ENDLESS_DAY_BREAK_DURATION = 20.0f;
    float endlessWaveTimer = 0.0f;
    int lastMiniBossSpawnedDay = 0;

    float getEndlessStatMultiplier() const {
        return std::pow(1.75f, (float)std::max(0, endlessDay - 1));
    }

    // Unit Cards (Classified with CardCategory, icon symbols, and pagination)
    std::vector<CardData> deck;
    int selectedCardIndex = -1;

    // Simulation speed
    float gameSpeed = 1.0f;
    bool isPaused = false;
    float activeWasdTimer = 0.0f;

    // Smart Auto-Battle Commander AI (persists across Campaign stages when toggled ON)
    bool  isAutoBattle = false;
    bool  isAutoGeneralControl = false; // Independent Auto-Pilot & Skill AI for deployed Generals
    float autoDeployTimer = 0.25f;
    float autoSkillTimer = 0.15f;
    float autoGeneralSkillTimer = 0.25f;
    float autoCommandTimer = 0.45f;
    int   autoLaneCursor = 0;
    int   stage11TutorialMode = 0; // 0=Off, 1=Stage 1-1 New Player Choice Modal, 2=Guided Steps
    int   stage11TutorialStep = 0; // 0..4 guided steps for Stage 1-1 new players
    bool  heroShiftHeld = false;
    float heroSpawnCamTimer = 0.0f;
    float heroSpawnCamDuration = 3.6f;
    Vec3 heroSpawnCamTarget;

    bool hasLivingUnitType(UnitType t) const {
        for (const auto& def : defenders) {
            if (!def->isDead && !def->isDespawned && def->type == t) return true;
        }
        return false;
    }

    UnitType preferredActiveGeneralType = UnitType::HeroChronoTraveler;

    Unit* getActiveGeneral() const {
        Unit* selectedGen = nullptr;
        Unit* preferredGen = nullptr;
        Unit* fallbackGen = nullptr;
        for (auto it = defenders.rbegin(); it != defenders.rend(); ++it) {
            if (!(*it) || (*it)->isDead || (*it)->isDespawned || !(*it)->isGeneralUnit()) continue;
            if ((*it)->isSelected && !selectedGen) selectedGen = it->get();
            if ((*it)->type == preferredActiveGeneralType && !preferredGen) preferredGen = it->get();
            if (!fallbackGen) fallbackGen = it->get();
        }
        if (selectedGen) return selectedGen;
        if (preferredGen) return preferredGen;
        return fallbackGen;
    }

    std::vector<Unit*> getLivingGenerals() const {
        std::vector<Unit*> out;
        for (const auto& def : defenders) {
            if (def && !def->isDead && !def->isDespawned && def->isGeneralUnit()) {
                out.push_back(def.get());
            }
        }
        return out;
    }

    int countLivingGenerals() const {
        int cnt = 0;
        for (const auto& def : defenders) {
            if (def && !def->isDead && !def->isDespawned && def->isGeneralUnit()) {
                cnt++;
            }
        }
        return cnt;
    }

    Unit* selectActiveGeneralBySlot(int slotIdx) {
        auto gens = getLivingGenerals();
        if (gens.empty()) return nullptr;
        int targetIdx = std::clamp(slotIdx, 0, (int)gens.size() - 1);
        for (auto& d : defenders) {
            if (d && d->isGeneralUnit()) d->isSelected = false;
        }
        Unit* target = gens[(size_t)targetIdx];
        target->isSelected = true;
        preferredActiveGeneralType = target->type;
        return target;
    }

    Unit* cycleActiveGeneral(int dir = +1) {
        auto gens = getLivingGenerals();
        if (gens.empty()) return nullptr;
        Unit* cur = getActiveGeneral();
        int curIdx = 0;
        for (size_t i = 0; i < gens.size(); i++) {
            if (gens[i] == cur) { curIdx = (int)i; break; }
        }
        int n = (int)gens.size();
        int nextIdx = ((curIdx + dir) % n + n) % n;
        return selectActiveGeneralBySlot(nextIdx);
    }

    Unit* getOpenWorldSlotUnit(int slotIdx) const {
        if (slotIdx < 0 || slotIdx >= openWorldSlotCount || slotIdx >= 5) return nullptr;
        Unit* cand = openWorldSlots[slotIdx];
        if (!cand) return nullptr;
        for (const auto& def : defenders) {
            if (def.get() == cand) {
                return (!def->isDead && !def->isDespawned) ? cand : nullptr;
            }
        }
        return nullptr;
    }

    Unit* swapActiveGeneralToSlot(int slotIdx) {
        if (slotIdx < 0 || slotIdx >= 5) return nullptr;
        Unit* target = nullptr;
        if (isOpenWorldMode && openWorldSlotCount > 0) {
            target = getOpenWorldSlotUnit(slotIdx);
        } else {
            auto gens = getLivingGenerals();
            if (slotIdx >= (int)gens.size()) return nullptr;
            target = gens[(size_t)slotIdx];
        }
        if (!target) return nullptr;

        Unit* cur = getActiveGeneral();
        if (cur && cur != target) {
            Vec3 oldCurPos = cur->pos;
            float oldCurYaw = cur->rotationY;
            cur->pos = target->pos;
            cur->rotationY = target->rotationY;
            target->pos = oldCurPos;
            target->rotationY = oldCurYaw;
            cur->guardPos = cur->pos;
            cur->deployTargetPos = cur->pos;
            cur->hasCommandOrder = false;
            cur->isDeployingMarch = false;
            target->guardPos = target->pos;
            target->deployTargetPos = target->pos;
            target->hasCommandOrder = false;
            target->isDeployingMarch = false;
            target->focusEnemyTarget = nullptr;
            spawnSparks(target->pos + Vec3(0, 10, 0), Color4(0.38f, 0.96f, 1.0f), 22);
            spawnSparks(cur->pos + Vec3(0, 10, 0), Color4(1.0f, 0.85f, 0.30f), 14);
            barrelShockwaves.push_back({ target->pos, 32.0f, 0.0f, 0.32f, Color4(0.38f, 0.96f, 1.0f, 0.9f) });
        }
        for (auto& d : defenders) {
            if (d && d->isGeneralUnit()) d->isSelected = false;
        }
        target->isSelected = true;
        preferredActiveGeneralType = target->type;
        return target;
    }

    bool triggerOpenWorldBasicAttack() {
        Unit* gen = getActiveGeneral();
        if (!gen || gen->isDead || gen->isDespawned || gen->attackTimer > 0.0f) return false;
        gen->attackTimer = std::max(0.25f, gen->attackSpeed);
        gen->attackSwingTimer = 0.45f;
        gen->idleStillTimer = 0.0f;

        float searchRange = std::max(gen->meleeRange * 1.45f, 95.0f);
        Unit* bestZ = nullptr;
        float bestDistSq = searchRange * searchRange;
        for (auto& z : zombies) {
            if (!z || z->isDead || z->isDespawned) continue;
            float dx = z->pos.x - gen->pos.x;
            float dy = z->pos.y - gen->pos.y;
            float dz = z->pos.z - gen->pos.z;
            float dSq = dx * dx + dy * dy + dz * dz;
            if (dSq <= bestDistSq) {
                bestDistSq = dSq;
                bestZ = z.get();
            }
        }
        float strikeDmg = gen->damage
            * (gen->isBuffedByBanner ? 1.5f : 1.0f)
            * (gen->bonusDamageTimer > 0.0f ? gen->bonusDamageBuff : 1.0f);
        if (gen->gachaCritRate > 0.05f) {
            int critRollBps = std::clamp((int)std::lround(gen->gachaCritRate * 1000.0f), 0, 950);
            if ((rand() % 1000) < critRollBps) {
                strikeDmg *= (1.0f + gen->gachaCritDmg);
            }
        }
        audio.playSwordSlash();
        if (bestZ) {
            Vec3 toZ = bestZ->pos - gen->pos;
            gen->rotationY = -std::atan2(toZ.z, toZ.x) * 57.29578f;
            if (gen->meleeRange > 65.0f || gen->type == UnitType::HeroChronoTraveler ||
                gen->type == UnitType::HeroEmpressXuanYu || gen->type == UnitType::HeroYume ||
                gen->type == UnitType::HeroLadyZephyr || gen->type == UnitType::HeroCaptainLyra) {
                Color4 pCol = GetGeneralElementInfo(gen->type).color;
                launchProjectile(ProjectileKind::MagicBolt, gen->pos + Vec3(0, 14.0f, 0),
                                 bestZ->pos + Vec3(0, 8.0f, 0), strikeDmg, 28.0f, true, gen->type, pCol, 0.65f, 1.35f);
            } else {
                bestZ->takeDamage(strikeDmg);
                addDamageFloatingText(strikeDmg, bestZ->pos, Color4(1.0f, 0.90f, 0.35f));
                spawnSparks(bestZ->pos + Vec3(0, 8, 0), Color4(1.0f, 0.85f, 0.30f), 10);
                for (auto& z : zombies) {
                    if (z && !z->isDead && z.get() != bestZ && Vec3::distance(bestZ->pos, z->pos) <= 44.0f) {
                        z->takeDamage(strikeDmg * 0.60f);
                        addDamageFloatingText(strikeDmg * 0.60f, z->pos, Color4(0.95f, 0.85f, 0.45f));
                    }
                }
            }
        } else {
            float radYaw = -gen->rotationY * 0.0174532925f;
            Vec3 slashPos = gen->pos + Vec3(std::cos(radYaw) * 26.0f, 10.0f, std::sin(radYaw) * 26.0f);
            spawnSparks(slashPos, Color4(0.55f, 0.95f, 1.0f), 8);
        }
        return true;
    }

    bool isGeneralCommandMenuOpen = false;

    bool hasActiveGeneral() const {
        return getActiveGeneral() != nullptr;
    }

    bool hasAnyLivingGeneral() const {
        return getActiveGeneral() != nullptr;
    }

    int countLivingDefendersOfType(UnitType t) const {
        int cnt = 0;
        for (const auto& def : defenders) {
            if (def && !def->isDead && !def->isDespawned && def->type == t) {
                cnt++;
            }
        }
        return cnt;
    }

    int countSacrificeableForUltimate(UnitType ultimateType) const {
        const UltimateTroopSpec* usp = GetUltimateTroopSpec(ultimateType);
        if (!usp) return 0;
        int cnt = 0;
        for (const auto& def : defenders) {
            if (def && !def->isDead && !def->isDespawned && def->type == usp->sacrificeBaseType) {
                cnt++;
            }
        }
        return cnt;
    }

    bool canSummonUltimate(UnitType ultimateType, int summonQty = 1) const {
        const UltimateTroopSpec* usp = GetUltimateTroopSpec(ultimateType);
        if (!usp) return false;
        return countSacrificeableForUltimate(ultimateType) >= usp->sacrificeCount * std::max(1, summonQty);
    }

    struct GeneralSkillInfo {
        const char* name;
        const char* shortDesc;
        float cooldown;
        Color4 color;
    };

    static void getGeneralSkills(UnitType heroType, GeneralSkillInfo outSkills[3]) {
        switch (heroType) {
            case UnitType::HeroEmpressXuanYu:
                outSkills[0] = { "JADE LOTUS BLESSING",  "390% Jade AoE + 1350 Ally Heal & Cleanse", 8.0f,  Color4(0.32f, 0.96f, 0.62f) };
                outSkills[1] = { "IMPERIAL JADE DECREE", "Rally Allies + 2400 Heal + +45% ATK",       13.0f, Color4(0.96f, 0.80f, 0.28f) };
                outSkills[2] = { "NINE-HEAVENS SANCTUARY","840% AoE + 3200 Team Heal & +35% ATK",     22.0f, Color4(0.38f, 0.96f, 0.78f) };
                break;
            case UnitType::HeroSirGalahad:
                outSkills[0] = { "LIONHEART CLEAVE",     "340% ATK + 220% ARM Shockwave + Stun", 8.0f,  Color4(0.98f, 0.78f, 0.25f) };
                outSkills[1] = { "IRON PHALANX ORDER",  "Rally + +105 Armor & 1500 Shield Heal", 13.0f, Color4(0.45f, 0.88f, 1.00f) };
                outSkills[2] = { "IMMORTAL SANCTUARY",   "740% ATK + 420% ARM Nova + Army Shield", 22.0f, Color4(1.00f, 0.92f, 0.45f) };
                break;
            case UnitType::HeroLadyZephyr:
                outSkills[0] = { "GLACIAL SHARD BURST",  "470% Frost AoE + 40% Pierce + 65% Chill", 8.0f,  Color4(0.42f, 0.90f, 1.00f) };
                outSkills[1] = { "FROSTWIND COMMAND",    "Rally + +40% Atk/Move Speed Buff", 12.0f, Color4(0.65f, 0.85f, 1.00f) };
                outSkills[2] = { "ABSOLUTE PERMAFROST",  "960% Blizzard + 3.5s Deep Freeze", 21.0f, Color4(0.30f, 0.72f, 1.00f) };
                break;
            case UnitType::HeroCaptainLyra:
                outSkills[0] = { "SKYBREAKER VOLLEY",    "520% Piercing Lance Rain (45% AP)", 7.5f, Color4(0.35f, 1.00f, 0.62f) };
                outSkills[1] = { "GALE ADVANCE ORDER",   "Army Charge + +48% Move & ATK", 12.0f, Color4(0.96f, 0.82f, 0.30f) };
                outSkills[2] = { "HEAVEN'S JUDGEMENT",   "1080% Orbital Lance Barrage (50% AP)", 21.0f, Color4(0.45f, 0.95f, 1.00f) };
                break;
            case UnitType::HeroGrimIronbeard:
                outSkills[0] = { "EARTHSHATTER SLAM",    "410% ATK + 260% ARM + 2.5s Stun", 8.5f, Color4(1.00f, 0.56f, 0.18f) };
                outSkills[1] = { "FORGEMASTER BASTION",  "Rally + +115 Armor + 420 Wall Repair", 14.0f, Color4(0.95f, 0.78f, 0.25f) };
                outSkills[2] = { "VOLCANIC CATACLYSM",   "880% ATK + 380% ARM Eruption + Burn", 22.0f, Color4(1.00f, 0.28f, 0.20f) };
                break;
            case UnitType::HeroChronoTraveler:
                outSkills[0] = { "SPATIAL RIFT COLLAPSE",  "380% AP Pull 155u -> 1.8s Stun + -35 ARM", 8.0f,  Color4(0.35f, 0.96f, 1.00f) };
                outSkills[1] = { "CHRONO STASIS & REWIND", "2.8s Freeze + Erase Missiles + Ally Buff", 13.5f, Color4(0.76f, 0.45f, 1.00f) };
                outSkills[2] = { "PARADOX HORIZON",        "720% AP Burst + +85u East + 2.6s Stun",    22.0f, Color4(1.00f, 0.48f, 0.88f) };
                break;
            case UnitType::HeroYume:
                outSkills[0] = { "DREAM PETAL MEND",   "Huge 1900+8% Ally Heal + Cleanse + +40% DMG",  7.5f, Color4(1.00f, 0.62f, 0.82f) };
                outSkills[1] = { "BESTIE CHEER",       "+65% Team DMG (+85% Nene!) + +35% SPD + Heal", 12.0f, Color4(1.00f, 0.84f, 0.42f) };
                outSkills[2] = { "LULLABY SANCTUARY",  "Field 4200+18% Team Heal + +95% DMG Overdrive",20.0f, Color4(0.95f, 0.50f, 0.92f) };
                break;
            default:
                if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(heroType)) {
                    Color4 ec = GetGeneralElementInfo(heroType).color;
                    for (int si = 0; si < 3; si++) {
                        outSkills[si] = { osp->skillNames[si], osp->skillDescs[si], osp->skillCds[si], ec };
                    }
                    break;
                }
                // HeroLordDave
                outSkills[0] = { "EXCALIBUR SUNWAVE",    "495% Sunfire Slash + Heavy Burn", 7.5f, Color4(1.00f, 0.85f, 0.22f) };
                outSkills[1] = { "MONARCH CRUSADE",      "Army Rally + +50% DMG + Heal 1500", 12.0f, Color4(0.38f, 0.95f, 0.62f) };
                outSkills[2] = { "CITADEL SUPERNOVA",    "1150% Fieldwide Royal Annihilation", 22.0f, Color4(1.00f, 0.42f, 0.25f) };
                break;
        }
    }

    void clearManualPositionPins(bool generalsOnly = false) {
        for (auto& def : defenders) {
            if (!def || def->isDead) continue;
            if (generalsOnly && !def->isGeneralUnit()) continue;
            def->playerPinnedPos = false;
            def->manualCommandHoldTimer = 0.0f;
        }
    }

    void issueGeneralArmyOrder(bool chargeEast, Unit* casterGen = nullptr, bool isAiAuto = false) {
        Unit* gen = casterGen ? casterGen : getActiveGeneral();
        if (!gen) return;
        int ordered = 0;
        for (size_t i = 0; i < defenders.size(); i++) {
            auto& def = defenders[i];
            if (def->isDead || IsOreHaulerType(def->type) || def->type == UnitType::ExplosiveBarrel || def.get() == gen) continue;
            if (isAiAuto) {
                // During Auto-Battle, let autoCommandSoldiers maintain role-specific Support/Ranged/Tank cohesion
                continue;
            }
            def->hasCommandOrder = true;
            def->aiAutoOrder = false;
            def->aiKeepDistance = false;
            def->isDeployingMarch = false;
            def->focusEnemyTarget = nullptr;
            def->hasPlayerHoldPos = !chargeEast;
            def->playerPinnedPos = !chargeEast;
            def->manualCommandHoldTimer = chargeEast ? 0.0f : 25.0f;
            if (chargeEast) {
                def->commandTargetPos = Vec3(std::min(getFieldMaxX() - 40.0f, def->pos.x + 190.0f), 0.0f, def->pos.z);
                def->guardPos = def->commandTargetPos;
            } else {
                float offsetAngle = (float)ordered * 2.39996f;
                float r = 18.0f + (float)(ordered % 4) * 14.0f;
                Vec3 rallyPt(
                    std::clamp(gen->pos.x - 16.0f + std::cos(offsetAngle) * r, CITY_MIN_X + 12.0f, getFieldMaxX() - 25.0f),
                    0.0f,
                    std::clamp(gen->pos.z + std::sin(offsetAngle) * r, getFieldMinZ() + 16.0f, getFieldMaxZ() - 16.0f)
                );
                if (!def->isFlying) {
                    snapToDryLand(rallyPt, getUnitCollisionRadius(def.get()), (rallyPt.x >= def->pos.x) ? 1.0f : -1.0f);
                }
                def->commandTargetPos = rallyPt;
                def->guardPos = rallyPt;
            }
            ordered++;
        }
        audio.playWarHorn();
        addFloatingText(chargeEast ? "GENERAL ORDER: CHARGE EAST!" : "GENERAL ORDER: RALLY ON ME!",
                        gen->pos + Vec3(0, 36, 0), Color4(0.98f, 0.82f, 0.25f));
    }

    bool activateGeneralSkill(int slot, Unit* targetGen = nullptr, bool isAiAuto = false) {
        Unit* gen = targetGen ? targetGen : getActiveGeneral();
        if (!gen || slot < 0 || slot > 2) return false;
        if (gen->generalSkillCd[slot] > 0.0f) {
            addFloatingText("SKILL ON COOLDOWN (" + std::to_string((int)std::ceil(gen->generalSkillCd[slot])) + "s)",
                            gen->pos + Vec3(0, 28, 0), Color4(1.0f, 0.45f, 0.35f));
            return false;
        }
        GeneralSkillInfo skills[3];
        getGeneralSkills(gen->type, skills);
        const GeneralSkillInfo& sk = skills[slot];
        float effCd = sk.cooldown * std::max(0.50f, 1.0f - gen->gachaCooldownHaste);
        gen->generalSkillMaxCd[slot] = effCd;
        gen->generalSkillCd[slot] = effCd;
        gen->attackSwingTimer = 0.75f;
        gen->skillCastAnimSlot = slot;
        gen->skillCastAnimDuration = 1.05f;
        gen->skillCastAnimTimer = 1.05f;

        float weatherSkillMult = getWeatherDamageMultiplier(gen->type);
        auto rollSkillDmg = [&](float rawMult, bool isBurst, float floorDmg, bool& outCrit) -> float {
            float dmg = std::max(floorDmg, gen->damage * rawMult)
                      * (isBurst ? (gen->skillBurstScale * (1.0f + gen->gachaBurstDmgBonus))
                                 : (gen->skillAbilityScale * (1.0f + gen->gachaSkillDmgBonus)))
                      * weatherSkillMult;
            int critBps = std::clamp((int)std::lround(gen->gachaCritRate * 1000.0f), 0, 950);
            outCrit = ((rand() % 1000) < critBps);
            if (outCrit) dmg *= (1.0f + gen->gachaCritDmg);
            return dmg;
        };
        auto dealSkillHit = [&](Unit* z, float dmg, float pierceRatio, Color4 col, bool isCrit) {
            float savedArm = z->armor;
            float totPierce = std::clamp(std::max(pierceRatio, gen->armorPierceRatio), 0.0f, 0.95f);
            if (totPierce > 0.0f) z->armor *= (1.0f - totPierce);
            z->takeDamage(dmg);
            z->armor = savedArm;
            addDamageFloatingText(dmg, z->pos, isCrit ? Color4(1.0f, 0.90f, 0.22f) : col);
        };

        if (gen->type == UnitType::HeroChronoTraveler) {
            gen->idleStillTimer = 0.0f;
            audio.playChronoVoiceSkill(slot);
            if (slot == 0) {
                // Skill 1: SPATIAL RIFT COLLAPSE — Teleports & compresses 155u foes into vortex + -35 ARM + 1.8s Stun
                audio.playMagic();
                audio.playExplosion();
                Vec3 vortexPos(std::min(getFieldMaxX() - 32.0f, gen->pos.x + 52.0f), 0.0f, gen->pos.z);
                if (!gen->isFlying) snapToDryLand(vortexPos, 12.0f, 1.0f);
                spawnSparks(vortexPos + Vec3(0, 14, 0), sk.color, 55);
                spawnGeneralSkillVfx(gen, 0, vortexPos, 155.0f, sk.color);
                bool anyCrit = false;
                for (auto& z : zombies) {
                    if (z->isDead || z->isDespawned) continue;
                    if (Vec3::distance(gen->pos, z->pos) <= 155.0f) {
                        if (!z->isBoss() && !z->isMiniBoss()) {
                            z->pos.x = std::clamp(vortexPos.x + (float)((rand() % 13) - 6), CASTLE_WALL_X + 26.0f, getFieldMaxX() - 22.0f);
                            z->pos.z = std::clamp(vortexPos.z + (float)((rand() % 13) - 6), getFieldMinZ() + 14.0f, getFieldMaxZ() - 14.0f);
                        } else {
                            z->pos.x = z->pos.x * 0.72f + vortexPos.x * 0.28f;
                        }
                        z->armor = std::max(0.0f, z->armor - 35.0f);
                        z->stunTimer = std::max(z->stunTimer, 1.8f);
                        z->slowTimer = std::max(z->slowTimer, 3.5f);
                        z->slowRatio = std::min(z->slowTimer > 0.0f ? z->slowRatio : 1.0f, 0.50f);
                        bool cr = false;
                        float s1Dmg = rollSkillDmg(3.8f, false, 2200.0f, cr);
                        if (cr) anyCrit = true;
                        dealSkillHit(z.get(), s1Dmg, 0.35f, sk.color, cr);
                        spawnSparks(z->pos + Vec3(0, 10, 0), cr ? Color4(1.0f, 0.88f, 0.22f) : Color4(0.75f, 0.45f, 1.0f), 10);
                    }
                }
                addFloatingText(anyCrit ? "SPATIAL RIFT CRIT!" : "SPATIAL RIFT COLLAPSE!", vortexPos + Vec3(0, 42, 0), sk.color);
            } else if (slot == 1) {
                // Skill 2: CHRONO STASIS & REWIND — 2.8s Time-Stop + Delete Hostile Projectiles/Meteors + Ally Haste/Buff
                audio.playMagic();
                audio.playWarHorn();
                spawnSparks(gen->pos + Vec3(0, 18, 0), sk.color, 65);
                spawnGeneralSkillVfx(gen, 1, gen->pos, 200.0f, sk.color);
                float healSelf = 2400.0f * (1.0f + gen->gachaHealBonus) * gen->skillAbilityScale;
                gen->currentHp = std::min(gen->maxHp, gen->currentHp + healSelf);
                castleHp = std::min(castleMaxHp, castleHp + 350.0f);
                int erasedProj = 0;
                for (auto& proj : activeProjectiles) {
                    if (!proj.isFromDefender && !proj.isFinished) {
                        float curX = proj.startPos.x + (proj.targetPos.x - proj.startPos.x) * proj.progress;
                        float curZ = proj.startPos.z + (proj.targetPos.z - proj.startPos.z) * proj.progress;
                        float dx = curX - gen->pos.x, dz = curZ - gen->pos.z;
                        if (dx * dx + dz * dz <= 205.0f * 205.0f) {
                            proj.isFinished = true;
                            erasedProj++;
                        }
                    }
                }
                for (auto it = meteorWarnings.begin(); it != meteorWarnings.end();) {
                    if (Vec3::distance(gen->pos, it->pos) <= 205.0f) {
                        it = meteorWarnings.erase(it);
                        erasedProj++;
                    } else {
                        ++it;
                    }
                }
                for (auto& z : zombies) {
                    if (z->isDead || z->isDespawned) continue;
                    if (Vec3::distance(gen->pos, z->pos) <= 200.0f) {
                        z->stunTimer = std::max(z->stunTimer, 2.8f);
                        z->slowTimer = std::max(z->slowTimer, 5.0f);
                        z->slowRatio = 0.40f;
                        spawnSparks(z->pos + Vec3(0, 12, 0), sk.color, 8);
                    }
                }
                for (auto& ally : defenders) {
                    if (ally->isDead || ally->isDespawned) continue;
                    if (Vec3::distance(gen->pos, ally->pos) <= 200.0f) {
                        float aHeal = 1350.0f * (1.0f + gen->gachaHealBonus) * gen->skillAbilityScale;
                        ally->currentHp = std::min(ally->maxHp, ally->currentHp + aHeal);
                        ally->attackTimer = std::min(ally->attackTimer, ally->attackSpeed * 0.5f);
                        ally->abilityTimer = std::min(ally->abilityCooldown, ally->abilityTimer + ally->abilityCooldown * 0.5f);
                        ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.35f);
                        ally->bonusDamageTimer = 6.0f;
                        if (!(ally->isGeneralUnit() && ally->maxHp > 5000.0f)) {
                            ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, 60.0f);
                            ally->bonusArmorTimer = 6.0f;
                        }
                        ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.35f);
                        ally->bonusSpeedTimer = 6.0f;
                        spawnSparks(ally->pos + Vec3(0, 12, 0), Color4(0.35f, 0.96f, 1.0f), 10);
                    }
                }
                addFloatingText(erasedProj > 0 ? "CHRONO STASIS & NULLIFY!" : "CHRONO STASIS & REWIND!", gen->pos + Vec3(0, 46, 0), sk.color);
            } else {
                // Skill 3: PARADOX HORIZON — Gacha Crit + Burst + 50% AP + Push East +85u + 2.6s Stun
                audio.playExplosion();
                audio.playMagic();
                audio.playWarHorn();
                spawnSparks(gen->pos + Vec3(18, 22, 0), sk.color, 95);
                spawnGeneralSkillVfx(gen, 2, gen->pos, 250.0f, sk.color);
                bool anyCrit = false;
                for (auto& z : zombies) {
                    if (z->isDead || z->isDespawned) continue;
                    if (Vec3::distance(gen->pos, z->pos) <= 250.0f) {
                        bool cr = false;
                        float s3Dmg = rollSkillDmg(7.2f, true, 4200.0f, cr);
                        if (cr) anyCrit = true;
                        dealSkillHit(z.get(), s3Dmg, 0.50f, sk.color, cr);
                        z->armor = std::max(0.0f, z->armor - 30.0f);
                        z->stunTimer = std::max(z->stunTimer, 2.6f);
                        z->burnTimer = std::max(z->burnTimer, 3.5f);
                        z->slowTimer = std::max(z->slowTimer, 5.0f);
                        z->slowRatio = 0.45f;
                        if (!z->isBoss() && !z->isMiniBoss()) {
                            z->pos.x = std::min(getFieldMaxX() - 22.0f, z->pos.x + 85.0f);
                        }
                        spawnSparks(z->pos + Vec3(0, 14, 0), cr ? Color4(1.0f, 0.88f, 0.22f) : sk.color, 12);
                    }
                }
                addFloatingText(anyCrit ? "PARADOX HORIZON CRIT!" : "PARADOX HORIZON!", gen->pos + Vec3(0, 50, 0), sk.color);
            }
            return true;
        }

        if (gen->type == UnitType::HeroYume) {
            bool neneAlive = false;
            for (const auto& ally : defenders) {
                if (ally && !ally->isDead && !ally->isDespawned && ally->type == UnitType::HeroChronoTraveler) {
                    neneAlive = true;
                    break;
                }
            }
            float woodWMult = getWeatherDamageMultiplier(UnitType::HeroYume);
            float woodHealScale = (woodWMult > 1.0f) ? (1.0f + (woodWMult - 1.0f) * 0.5f) : 1.0f;
            float hMult = (1.0f + gen->gachaHealBonus) * gen->skillAbilityScale * woodHealScale;
            float bMult = (1.0f + gen->gachaHealBonus) * gen->skillBurstScale * woodHealScale;
            float t4DmgBonus = (gen->heroTalentRank >= 4) ? 0.15f : 0.0f;
            float t6UltBonus = (gen->heroTalentRank >= 6) ? 0.35f : 0.0f;
            auto applyAllyHeal = [&](Unit* ally, float rawHeal) {
                float effH = rawHeal * (ally->antiHealTimer > 0.0f ? std::max(0.0f, 1.0f - ally->antiHealRatio) : 1.0f);
                if (effH > 0.5f) {
                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + effH);
                    spawnSparks(ally->pos + Vec3(0, 12, 0), Color4(0.42f, 1.0f, 0.72f), 6);
                }
            };

            if (slot == 0) {
                // Skill 1: DREAM PETAL MEND — Huge AoE Ally Heal + Cleanse + +40% DMG (+48% w/ Nene, +15% T4), Tiny Symbolic Poke
                audio.playMagic();
                spawnSparks(gen->pos + Vec3(0, 16, 0), sk.color, 55);
                spawnGeneralSkillVfx(gen, 0, gen->pos, 220.0f, sk.color);
                for (auto& ally : defenders) {
                    if (!ally || ally->isDead || ally->isDespawned) continue;
                    if (Vec3::distance(gen->pos, ally->pos) <= 220.0f) {
                        applyAllyHeal(ally.get(), (1900.0f + ally->maxHp * 0.08f) * hMult);
                        ally->stunTimer = 0.0f;
                        ally->slowTimer = 0.0f;
                        ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, (neneAlive ? 1.48f : 1.40f) + t4DmgBonus);
                        ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 7.0f);
                    }
                }
                for (auto& z : zombies) {
                    if (z->isDead || z->isDespawned) continue;
                    if (Vec3::distance(gen->pos, z->pos) <= 145.0f) {
                        float pokeDmg = std::max(6.0f, gen->damage * 0.45f);
                        z->takeDamage(pokeDmg);
                        addDamageFloatingText(pokeDmg, z->pos, sk.color);
                    }
                }
                addFloatingText(neneAlive ? "DREAM PETAL MEND (NENE BOND)!" : "DREAM PETAL MEND!", gen->pos + Vec3(0, 42, 0), sk.color);
            } else if (slot == 1) {
                // Skill 2: BESTIE CHEER — Massive +65% Team DMG (+85% for Nene!) + +35% Speed + Team Heal (0 Enemy DMG)
                audio.playMagic();
                audio.playWarHorn();
                spawnSparks(gen->pos + Vec3(0, 18, 0), sk.color, 65);
                spawnGeneralSkillVfx(gen, 1, gen->pos, 260.0f, sk.color);
                gen->currentHp = std::min(gen->maxHp, gen->currentHp + 2200.0f * hMult);
                for (auto& ally : defenders) {
                    if (!ally || ally->isDead || ally->isDespawned) continue;
                    if (Vec3::distance(gen->pos, ally->pos) <= 260.0f) {
                        bool isNene = (ally->type == UnitType::HeroChronoTraveler);
                        applyAllyHeal(ally.get(), (1600.0f + ally->maxHp * 0.06f + (isNene ? 1200.0f : 0.0f)) * hMult);
                        ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, (isNene ? 1.85f : 1.65f) + t4DmgBonus);
                        ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, isNene ? 9.0f : 8.0f);
                        ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.35f);
                        ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 8.0f);
                        if (isNene) {
                            for (int ks = 0; ks < 3; ks++) {
                                ally->generalSkillCd[ks] = std::max(0.0f, ally->generalSkillCd[ks] - 2.0f);
                            }
                        }
                    }
                }
                addFloatingText(neneAlive ? "BESTIE CHEER! NENE +85% DMG!" : "BESTIE CHEER! TEAM +65% DMG!", gen->pos + Vec3(0, 46, 0), sk.color);
            } else {
                // Skill 3: LULLABY SANCTUARY — Huge Field-Wide Heal + Cleanse + +95% DMG Overdrive (+115% Nene, +35% T6), Negligible Enemy DMG
                audio.playMagic();
                audio.playWarHorn();
                spawnSparks(gen->pos + Vec3(0, 22, 0), sk.color, 95);
                spawnGeneralSkillVfx(gen, 2, gen->pos, 340.0f, sk.color);
                castleHp = std::min(castleMaxHp, castleHp + 500.0f);
                for (auto& ally : defenders) {
                    if (!ally || ally->isDead || ally->isDespawned) continue;
                    if (Vec3::distance(gen->pos, ally->pos) <= 340.0f) {
                        bool isNene = (ally->type == UnitType::HeroChronoTraveler);
                        applyAllyHeal(ally.get(), (4200.0f + ally->maxHp * 0.18f) * bMult);
                        ally->stunTimer = 0.0f;
                        ally->slowTimer = 0.0f;
                        ally->burnTimer = 0.0f;
                        ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, (isNene ? 2.15f : 1.95f) + t6UltBonus);
                        ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 9.0f);
                        ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.35f);
                        ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 9.0f);
                        if (isNene && gen->heroTalentRank >= 6) {
                            for (int ks = 0; ks < 3; ks++) {
                                ally->generalSkillCd[ks] = std::max(0.0f, ally->generalSkillCd[ks] - 3.0f);
                            }
                        }
                        spawnSparks(ally->pos + Vec3(0, 14, 0), Color4(1.0f, 0.86f, 0.35f), 8);
                    }
                }
                for (auto& z : zombies) {
                    if (z->isDead || z->isDespawned) continue;
                    if (Vec3::distance(gen->pos, z->pos) <= 220.0f) {
                        float lullabyDmg = std::max(10.0f, gen->damage * 0.60f);
                        z->takeDamage(lullabyDmg);
                        z->slowTimer = std::max(z->slowTimer, 2.0f);
                        z->slowRatio = std::min(z->slowTimer > 0.0f ? z->slowRatio : 1.0f, 0.70f);
                        addDamageFloatingText(lullabyDmg, z->pos, sk.color);
                    }
                }
                addFloatingText("ULTIMATE: LULLABY SANCTUARY! +95% TEAM DMG!", gen->pos + Vec3(0, 50, 0), sk.color);
            }
            return true;
        }

        if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(gen->type)) {
            float hMult = (1.0f + gen->gachaHealBonus) * ((slot == 2) ? gen->skillBurstScale : gen->skillAbilityScale);
            bool anyCrit = false;
            if (slot == 0) {
                audio.playExplosion();
                audio.playMagic();
                spawnSparks(gen->pos + Vec3(12, 14, 0), sk.color, 50);
                float rad = (osp->meleeRange > 100.0f) ? 210.0f : 165.0f;
                spawnGeneralSkillVfx(gen, 0, gen->pos, rad, sk.color);
                float mult = osp->skillPct * 0.01f * 0.85f;
                for (auto& z : zombies) {
                    if (z->isDead || Vec3::distance(gen->pos, z->pos) > rad) continue;
                    bool cr = false;
                    float dmg = rollSkillDmg(mult, false, 0.0f, cr);
                    if (osp->roleCat == UnitRoleCat::Tank) dmg += gen->armor * 2.2f * gen->skillAbilityScale;
                    if (cr) anyCrit = true;
                    dealSkillHit(z.get(), dmg, 0.35f, sk.color, cr);
                    if (osp->element == GeneralElement::Frost) {
                        z->slowTimer = 3.8f; z->slowRatio = 0.60f;
                        if ((rand() % 100) < getEffectiveIceFreezeChancePct(24)) {
                            z->stunTimer = std::max(z->stunTimer, getEffectiveIceFreezeDuration(2.0f));
                        }
                    }
                    else if (osp->element == GeneralElement::Pyro) { z->burnTimer = 4.0f; }
                    else if (osp->roleCat == UnitRoleCat::Tank || osp->roleCat == UnitRoleCat::Control) { z->stunTimer = std::max(z->stunTimer, 2.2f); }
                    if (osp->element == GeneralElement::Wind) {
                        lightningArcVfx.push_back({ gen->pos + Vec3(0, 14, 0), z->pos + Vec3(0, 10, 0), 0.0f, 0.30f, sk.color });
                    }
                    spawnSparks(z->pos + Vec3(0, 10, 0), sk.color, 10);
                }
                if (osp->roleCat == UnitRoleCat::Support) {
                    for (auto& ally : defenders) {
                        if (!ally->isDead && Vec3::distance(gen->pos, ally->pos) <= 220.0f) {
                            ally->currentHp = std::min(ally->maxHp, ally->currentHp + (1650.0f + ally->maxHp * 0.07f) * hMult);
                            ally->stunTimer = 0.0f;
                        }
                    }
                }
                addFloatingText(std::string(sk.name) + (anyCrit ? " CRIT!" : "!"), gen->pos + Vec3(0, 42, 0), sk.color);
            } else if (slot == 1) {
                audio.playWarHorn();
                audio.playMagic();
                spawnSparks(gen->pos + Vec3(0, 16, 0), sk.color, 60);
                spawnGeneralSkillVfx(gen, 1, gen->pos, 230.0f, sk.color);
                for (auto& z : zombies) {
                    if (z->isDead || Vec3::distance(gen->pos, z->pos) > 195.0f) continue;
                    bool cr = false;
                    float dmg = rollSkillDmg(osp->skillPct * 0.01f, false, 0.0f, cr);
                    if (cr) anyCrit = true;
                    dealSkillHit(z.get(), dmg, 0.38f, sk.color, cr);
                    if (osp->roleCat == UnitRoleCat::Control) { z->stunTimer = std::max(z->stunTimer, 2.4f); z->slowTimer = 4.5f; z->slowRatio = 0.65f; }
                }
                for (auto& ally : defenders) {
                    if (!ally->isDead && Vec3::distance(gen->pos, ally->pos) <= 245.0f) {
                        ally->currentHp = std::min(ally->maxHp, ally->currentHp + 1350.0f * hMult);
                        ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, osp->roleCat == UnitRoleCat::Support ? 1.48f : 1.38f);
                        ally->bonusDamageTimer = 7.0f;
                        ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.35f);
                        ally->bonusSpeedTimer = 7.0f;
                        if (osp->roleCat == UnitRoleCat::Tank && !(ally->isGeneralUnit() && ally->maxHp > 5000.0f)) {
                            ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, 120.0f);
                            ally->bonusArmorTimer = 7.0f;
                        }
                    }
                }
                if (osp->roleCat == UnitRoleCat::Tank) castleHp = std::min(castleMaxHp, castleHp + 450.0f);
                addFloatingText(std::string(sk.name) + "!", gen->pos + Vec3(0, 44, 0), sk.color);
            } else {
                audio.playExplosion();
                audio.playWarHorn();
                spawnSparks(gen->pos + Vec3(18, 20, 0), sk.color, 95);
                spawnGeneralSkillVfx(gen, 2, gen->pos, 290.0f, sk.color);
                for (auto& z : zombies) {
                    if (z->isDead || Vec3::distance(gen->pos, z->pos) > 265.0f) continue;
                    bool cr = false;
                    float ultDmg = rollSkillDmg(osp->burstPct * 0.01f, true, 0.0f, cr);
                    if (osp->roleCat == UnitRoleCat::Tank) ultDmg += gen->armor * 3.8f * gen->skillBurstScale;
                    if (cr) anyCrit = true;
                    dealSkillHit(z.get(), ultDmg, 0.48f, sk.color, cr);
                    float stunDur = osp->roleCat == UnitRoleCat::Control ? 3.2f : 2.2f;
                    if (osp->element == GeneralElement::Frost) {
                        z->slowTimer = 5.5f; z->slowRatio = 0.72f;
                        if ((rand() % 100) < getEffectiveIceFreezeChancePct(35)) {
                            stunDur = std::max(stunDur, getEffectiveIceFreezeDuration(2.8f));
                        }
                    }
                    else if (osp->element == GeneralElement::Pyro) { z->burnTimer = 4.5f; }
                    z->stunTimer = std::max(z->stunTimer, stunDur);
                    if (osp->element == GeneralElement::Wind) {
                        lightningArcVfx.push_back({ gen->pos + Vec3(0, 26, 0), z->pos + Vec3(0, 10, 0), 0.0f, 0.36f, sk.color });
                    }
                }
                if (osp->roleCat == UnitRoleCat::Support || osp->roleCat == UnitRoleCat::Tank) {
                    for (auto& ally : defenders) {
                        if (!ally->isDead && Vec3::distance(gen->pos, ally->pos) <= 280.0f) {
                            ally->currentHp = std::min(ally->maxHp, ally->currentHp + (3000.0f + ally->maxHp * 0.12f) * hMult);
                            ally->stunTimer = 0.0f;
                        }
                    }
                }
                addFloatingText(std::string("ULTIMATE: ") + sk.name + (anyCrit ? " CRIT!" : "!"), gen->pos + Vec3(0, 50, 0), sk.color);
            }
            return true;
        }

        if (slot == 0) {
            // Skill 1: Distinct Per-General Scaling, Armor Bonus (Galahad/Grim) & Penetration
            audio.playExplosion();
            audio.playMagic();
            spawnSparks(gen->pos + Vec3(14, 14, 0), sk.color, 55);
            float s1AtkMult = 4.5f;
            float s1ArmMult = 0.0f;
            float s1Pierce  = 0.25f;
            float s1Radius  = 155.0f;
            switch (gen->type) {
                case UnitType::HeroEmpressXuanYu: s1AtkMult = 3.90f; s1Pierce = 0.28f; s1Radius = 175.0f; break;
                case UnitType::HeroSirGalahad:    s1AtkMult = 3.40f; s1ArmMult = 2.20f; s1Pierce = 0.25f; s1Radius = 160.0f; break;
                case UnitType::HeroLadyZephyr:    s1AtkMult = 4.70f; s1Pierce = 0.40f; s1Radius = 175.0f; break;
                case UnitType::HeroCaptainLyra:   s1AtkMult = 5.20f; s1Pierce = 0.45f; s1Radius = 180.0f; break;
                case UnitType::HeroGrimIronbeard: s1AtkMult = 4.10f; s1ArmMult = 2.60f; s1Pierce = 0.35f; s1Radius = 165.0f; break;
                case UnitType::HeroLordDave:      s1AtkMult = 4.95f; s1Pierce = 0.32f; s1Radius = 165.0f; break;
                default: break;
            }
            spawnGeneralSkillVfx(gen, 0, gen->pos, s1Radius, sk.color);
            bool anyCrit = false;
            for (auto& z : zombies) {
                if (z->isDead) continue;
                float d = Vec3::distance(gen->pos, z->pos);
                if (d <= s1Radius) {
                    z->armor = std::max(0.0f, z->armor - (gen->type == UnitType::HeroGrimIronbeard ? 35.0f : 25.0f));
                    bool cr = false;
                    float baseBurst = rollSkillDmg(s1AtkMult, false, 0.0f, cr);
                    if (s1ArmMult > 0.0f) {
                        float armBonus = gen->armor * s1ArmMult * gen->skillAbilityScale * (1.0f + gen->gachaSkillDmgBonus) * weatherSkillMult;
                        if (cr) armBonus *= (1.0f + gen->gachaCritDmg);
                        baseBurst += armBonus;
                    }
                    if (cr) anyCrit = true;
                    dealSkillHit(z.get(), baseBurst, s1Pierce, sk.color, cr);
                    if (gen->type == UnitType::HeroLadyZephyr) {
                        z->slowTimer = 4.2f; z->slowRatio = 0.65f;
                        if ((rand() % 100) < getEffectiveIceFreezeChancePct(28)) {
                            z->stunTimer = std::max(z->stunTimer, getEffectiveIceFreezeDuration(2.2f));
                            addFloatingText(getActiveWeatherMods().iceFreezeChanceAddPct > 0 ? "RAIN FREEZE!" : "FROZEN!", z->pos + Vec3(0, 24, 0), Color4(0.45f, 0.96f, 1.0f));
                        }
                    }
                    else if (gen->type == UnitType::HeroLordDave) { z->burnTimer = 4.5f; }
                    else if (gen->type == UnitType::HeroGrimIronbeard) { z->stunTimer = std::max(z->stunTimer, 2.5f); }
                    else { z->stunTimer = std::max(z->stunTimer, 1.8f); }
                    if (gen->type == UnitType::HeroCaptainLyra) {
                        lightningArcVfx.push_back({ gen->pos + Vec3(0, 68, 0), z->pos + Vec3(0, 10, 0), 0.0f, 0.30f, sk.color });
                    }
                    spawnSparks(z->pos + Vec3(0, 10, 0), cr ? Color4(1.0f, 0.88f, 0.22f) : sk.color, 12);
                }
            }
            if (gen->type == UnitType::HeroEmpressXuanYu) {
                float woodW = getWeatherDamageMultiplier(UnitType::HeroEmpressXuanYu);
                float woodH = (woodW > 1.0f) ? (1.0f + (woodW - 1.0f) * 0.5f) : 1.0f;
                float s1Heal = 1350.0f * (1.0f + gen->gachaHealBonus) * gen->skillAbilityScale * woodH;
                for (auto& ally : defenders) {
                    if (!ally->isDead && Vec3::distance(gen->pos, ally->pos) <= 195.0f) {
                        ally->currentHp = std::min(ally->maxHp, ally->currentHp + s1Heal);
                        ally->stunTimer = 0.0f;
                        ally->slowTimer = 0.0f;
                        spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(0.38f, 1.0f, 0.65f), 8);
                    }
                }
            }
            addFloatingText(std::string(sk.name) + (anyCrit ? " CRIT!" : "!"), gen->pos + Vec3(0, 42, 0), sk.color);
        } else if (slot == 1) {
            // Skill 2: Per-General Tactical Army Rally + Unique Secondary Role Buffs
            audio.playWarHorn();
            audio.playGold();
            spawnSparks(gen->pos + Vec3(0, 16, 0), sk.color, 65);
            spawnGeneralSkillVfx(gen, 1, gen->pos, 245.0f, sk.color);
            float hMult = (1.0f + gen->gachaHealBonus) * gen->skillAbilityScale;
            gen->currentHp = std::min(gen->maxHp, gen->currentHp + 2200.0f * hMult);
            float wallHeal = (gen->type == UnitType::HeroGrimIronbeard) ? 420.0f : 350.0f;
            castleHp = std::min(castleMaxHp, castleHp + wallHeal);
            float allyHealBase = (gen->type == UnitType::HeroEmpressXuanYu) ? 1600.0f : ((gen->type == UnitType::HeroSirGalahad) ? 1500.0f : 1200.0f);
            float dmgBuff = (gen->type == UnitType::HeroLordDave) ? 1.50f : ((gen->type == UnitType::HeroCaptainLyra) ? 1.48f : 1.45f);
            float armBuff = (gen->type == UnitType::HeroGrimIronbeard) ? 115.0f : ((gen->type == UnitType::HeroSirGalahad) ? 105.0f : 85.0f);
            float spdBuff = (gen->type == UnitType::HeroCaptainLyra) ? 1.48f : ((gen->type == UnitType::HeroLadyZephyr) ? 1.40f : 1.35f);
            for (auto& ally : defenders) {
                if (ally->isDead) continue;
                if (Vec3::distance(gen->pos, ally->pos) <= 245.0f) {
                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + allyHealBase * hMult);
                    ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, dmgBuff);
                    ally->bonusDamageTimer = 7.0f;
                    if (!(ally->isGeneralUnit() && ally->maxHp > 5000.0f)) {
                        ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, armBuff);
                        ally->bonusArmorTimer = 7.0f;
                    }
                    ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, spdBuff);
                    ally->bonusSpeedTimer = 7.0f;
                    spawnSparks(ally->pos + Vec3(0, 10, 0), sk.color, 10);
                }
            }
            issueGeneralArmyOrder(gen->type == UnitType::HeroCaptainLyra || gen->type == UnitType::HeroLordDave, gen, isAiAuto);
            addFloatingText(std::string(sk.name) + "!", gen->pos + Vec3(0, 46, 0), sk.color);
        } else {
            // Skill 3: Signature Per-General Ultimate Liberation
            audio.playExplosion();
            audio.playWarHorn();
            spawnSparks(gen->pos + Vec3(20, 22, 0), sk.color, 110);
            float s3AtkMult = 9.0f;
            float s3ArmMult = 0.0f;
            float s3Pierce  = 0.40f;
            switch (gen->type) {
                case UnitType::HeroEmpressXuanYu: s3AtkMult = 8.40f;  s3Pierce = 0.38f; break;
                case UnitType::HeroSirGalahad:    s3AtkMult = 7.40f;  s3ArmMult = 4.20f; s3Pierce = 0.35f; break;
                case UnitType::HeroLadyZephyr:    s3AtkMult = 9.60f;  s3Pierce = 0.45f; break;
                case UnitType::HeroCaptainLyra:   s3AtkMult = 10.80f; s3Pierce = 0.50f; break;
                case UnitType::HeroGrimIronbeard: s3AtkMult = 8.80f;  s3ArmMult = 3.80f; s3Pierce = 0.42f; break;
                case UnitType::HeroLordDave:      s3AtkMult = 11.50f; s3Pierce = 0.48f; break;
                default: break;
            }
            spawnGeneralSkillVfx(gen, 2, gen->pos, 260.0f, sk.color);
            bool anyCrit = false;
            for (auto& z : zombies) {
                if (z->isDead) continue;
                float d = Vec3::distance(gen->pos, z->pos);
                if (d <= 260.0f) {
                    bool cr = false;
                    float ultDmg = rollSkillDmg(s3AtkMult, true, 0.0f, cr);
                    if (s3ArmMult > 0.0f) {
                        float armUlt = gen->armor * s3ArmMult * gen->skillBurstScale * (1.0f + gen->gachaBurstDmgBonus) * weatherSkillMult;
                        if (cr) armUlt *= (1.0f + gen->gachaCritDmg);
                        ultDmg += armUlt;
                    }
                    if (cr) anyCrit = true;
                    dealSkillHit(z.get(), ultDmg, s3Pierce, sk.color, cr);
                    if (gen->type == UnitType::HeroLadyZephyr) { z->stunTimer = std::max(z->stunTimer, getEffectiveIceFreezeDuration(3.5f)); z->slowTimer = 6.0f; z->slowRatio = 0.70f; }
                    else { z->stunTimer = std::max(z->stunTimer, 2.5f); z->burnTimer = std::max(z->burnTimer, 4.0f); }
                    if (gen->type == UnitType::HeroCaptainLyra) {
                        lightningArcVfx.push_back({ z->pos + Vec3(0, 145, 0), z->pos + Vec3(0, 8, 0), 0.0f, 0.42f, sk.color });
                    }
                    if (!z->isBoss() && !z->isMiniBoss()) {
                        z->pos.x = std::min(getFieldMaxX() - 22.0f, z->pos.x + 48.0f);
                    }
                    spawnSparks(z->pos + Vec3(0, 12, 0), cr ? Color4(1.0f, 0.88f, 0.22f) : sk.color, 16);
                }
            }
            float hMult = (1.0f + gen->gachaHealBonus) * gen->skillBurstScale;
            float ultAllyHeal = (gen->type == UnitType::HeroEmpressXuanYu ? 3200.0f : (gen->type == UnitType::HeroSirGalahad ? 2200.0f : 1800.0f)) * hMult;
            float ultAllyRad  = (gen->type == UnitType::HeroEmpressXuanYu) ? 280.0f : 240.0f;
            float ultArmBuff  = (gen->type == UnitType::HeroSirGalahad) ? 145.0f : 110.0f;
            for (auto& ally : defenders) {
                if (!ally->isDead && Vec3::distance(gen->pos, ally->pos) <= ultAllyRad) {
                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + ultAllyHeal);
                    if (gen->type == UnitType::HeroEmpressXuanYu) {
                        ally->stunTimer = 0.0f;
                        ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.35f);
                        ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 6.0f);
                    }
                    if (!(ally->isGeneralUnit() && ally->maxHp > 5000.0f)) {
                        ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, ultArmBuff);
                        ally->bonusArmorTimer = 6.0f;
                    }
                }
            }
            addFloatingText(std::string("ULTIMATE: ") + sk.name + (anyCrit ? " CRIT!" : "!"), gen->pos + Vec3(0, 52, 0), sk.color);
        }
        return true;
    }

    void landHeroFromCardForm(Unit* gen) {
        if (!gen || !gen->isCardFlightForm) return;
        gen->isCardFlightForm = false;
        gen->isCardRushOrder = false;
        gen->pos.y = 0.0f;
        snapToDryLand(gen->pos, getUnitCollisionRadius(gen), 1.0f);
        spawnSparks(gen->pos + Vec3(0, 8, 0), Color4(0.96f, 0.44f, 0.78f), 12);
    }

    bool applyHeroCardSprint(Unit* u, float& moveSpd) {
        if (!u || u->type != UnitType::HeroChronoTraveler) return false;
        bool wantSprint = u->isCardRushOrder || (u == getActiveGeneral() && heroShiftHeld);
        if (!wantSprint) return false;
        u->idleStillTimer = 0.0f;
        if (!u->isCardFlightForm) {
            spawnSparks(u->pos + Vec3(0, 10, 0), Color4(0.38f, 0.96f, 1.0f), 14);
        }
        u->isCardFlightForm = true;
        u->pos.y = 4.8f + std::sin(u->animTime * 6.0f) * 0.65f;
        moveSpd *= 2.85f;
        if ((rand() % 4) == 0) {
            Color4 sp = ((rand() % 2) == 0) ? Color4(0.96f, 0.34f, 0.56f) : Color4(0.42f, 0.96f, 1.0f);
            spawnSparks(u->pos + Vec3(0, 3.0f, 0), sp, 2);
        }
        return true;
    }

    void setActiveGeneralCardFlight(bool shiftHeld, bool wasdMoving = false) {
        heroShiftHeld = shiftHeld;
        Unit* gen = getActiveGeneral();
        if (!gen || gen->type != UnitType::HeroChronoTraveler) return;
        if (gen->heroIntroTimer > 0.0f) {
            if (shiftHeld && wasdMoving && gen->heroIntroTimer < 2.4f) {
                gen->heroIntroTimer = 0.0f;
            } else {
                return;
            }
        }
        bool runningAsCards = (wasdMoving && shiftHeld) || gen->isCardRushOrder || (gen->state == UnitState::Move && shiftHeld);
        if (runningAsCards) {
            gen->idleStillTimer = 0.0f;
            if (!gen->isCardFlightForm) {
                spawnSparks(gen->pos + Vec3(0, 10, 0), Color4(0.38f, 0.96f, 1.0f), 14);
            }
            gen->isCardFlightForm = true;
            gen->pos.y = 4.8f + std::sin(gen->animTime * 6.0f) * 0.65f;
        } else if (gen->isCardFlightForm && !wasdMoving && activeWasdTimer <= 0.0f && !gen->hasCommandOrder) {
            landHeroFromCardForm(gen);
            gen->guardPos = Vec3(gen->pos.x, 0.0f, gen->pos.z);
        }
    }

    void applyManualGeneralDirection(Unit* gen, float dirX, float dirZ, float dt, bool shiftBoost) {
        if (!gen || dt <= 0.0f) return;
        float len = std::sqrt(dirX * dirX + dirZ * dirZ);
        if (len < 1e-5f) return;
        dirX /= len;
        dirZ /= len;

        activeWasdTimer = 0.09f;
        gen->idleStillTimer = 0.0f;
        gen->hasCommandOrder = false;
        gen->isCardRushOrder = false;
        gen->isDeployingMarch = false;
        gen->focusEnemyTarget = nullptr;

        float spd = gen->moveSpeed * (gen->isBuffedByBanner ? 1.25f : 1.0f);
        if (gen->type == UnitType::HeroChronoTraveler && shiftBoost) {
            if (!gen->isCardFlightForm) {
                spawnSparks(gen->pos + Vec3(0, 10, 0), Color4(0.96f, 0.36f, 0.58f), 14);
            }
            gen->isCardFlightForm = true;
            gen->pos.y = 4.8f + std::sin(gen->animTime * 6.0f) * 0.65f;
            spd *= 2.85f;
            if ((rand() % 3) == 0) {
                Color4 sp = ((rand() % 2) == 0) ? Color4(0.96f, 0.34f, 0.56f) : Color4(0.42f, 0.96f, 1.0f);
                spawnSparks(gen->pos + Vec3(0, 3.0f, 0), sp, 2);
            }
        } else {
            if (gen->type == UnitType::HeroChronoTraveler && gen->isCardFlightForm) {
                landHeroFromCardForm(gen);
            }
            if (gen->slowTimer > 0.0f) {
                spd *= (1.0f - gen->slowRatio * 0.5f);
            }
        }
        float rad = getUnitCollisionRadius(gen);
        float nextX = isOpenWorldMode
            ? std::clamp(gen->pos.x + dirX * spd * dt, -880.0f + rad, 880.0f - rad)
            : std::clamp(gen->pos.x + dirX * spd * dt, CITY_MIN_X + rad, getFieldMaxX() - 18.0f);
        float zLimMin = isOpenWorldMode ? (-880.0f + rad) : ((nextX < WALL_EAST_X) ? (-CITY_MAX_Z + rad) : (getFieldMinZ() + 12.0f));
        float zLimMax = isOpenWorldMode ? ( 880.0f - rad) : ((nextX < WALL_EAST_X) ? (CITY_MAX_Z - rad) : (getFieldMaxZ() - 12.0f));
        float nextZ = std::clamp(gen->pos.z + dirZ * spd * dt, zLimMin, zLimMax);
        if (!gen->isFlying && !gen->isCardFlightForm) {
            if (!isBlockedByTerrain(nextX, nextZ, rad)) {
                gen->pos.x = nextX;
                gen->pos.z = nextZ;
            } else if (!isBlockedByTerrain(nextX, gen->pos.z, rad)) {
                gen->pos.x = nextX;
            } else if (!isBlockedByTerrain(gen->pos.x, nextZ, rad)) {
                gen->pos.z = nextZ;
            }
            enforceDryLandPosition(gen, dirX);
        } else {
            gen->pos.x = nextX;
            gen->pos.z = nextZ;
        }
        gen->guardPos = Vec3(gen->pos.x, 0.0f, gen->pos.z);
        gen->hasPlayerHoldPos = true;
        gen->manualCommandHoldTimer = 25.0f;
        gen->state = UnitState::Move;
        gen->rotationY = -std::atan2(dirZ, dirX) * 57.29578f;
    }

    void controlActiveGeneralWASD(bool w, bool a, bool s, bool d, float dt, bool shiftBoost = false) {
        Unit* gen = getActiveGeneral();
        if (!gen || dt <= 0.0f) return;
        if (gen->heroIntroTimer > 0.0f) {
            if (gen->heroIntroTimer < 2.4f) gen->heroIntroTimer = 0.0f;
            else return;
        }
        float dirX = (d ? 1.0f : 0.0f) - (a ? 1.0f : 0.0f);
        float dirZ = (s ? 1.0f : 0.0f) - (w ? 1.0f : 0.0f);
        applyManualGeneralDirection(gen, dirX, dirZ, dt, shiftBoost);
    }

    void controlActiveGeneralThirdPerson(bool w, bool a, bool s, bool d, float camYawRad, float dt, bool shiftBoost = false) {
        Unit* gen = getActiveGeneral();
        if (!gen || dt <= 0.0f) return;
        if (gen->heroIntroTimer > 0.0f) gen->heroIntroTimer = 0.0f;
        float fwdX = std::cos(camYawRad);
        float fwdZ = std::sin(camYawRad);
        float rightX = -fwdZ;
        float rightZ = fwdX;
        float fwdIn = (w ? 1.0f : 0.0f) - (s ? 1.0f : 0.0f);
        float strIn = (d ? 1.0f : 0.0f) - (a ? 1.0f : 0.0f);
        float dirX = fwdX * fwdIn + rightX * strIn;
        float dirZ = fwdZ * fwdIn + rightZ * strIn;
        applyManualGeneralDirection(gen, dirX, dirZ, dt, shiftBoost);
    }

    void init(bool buildBgmImmediately = true) {
        audio.init(buildBgmImmediately);

        deck.clear();
        // Core & Progressive Defender Roster (Per-Unit Strength/Utility Gold Costs via GetUnitBaseGoldCost)
        deck.push_back({ UnitType::Knight, "KNIGHT", "KNIGHT", CardCategory::Melee, "[SWD]", GetUnitBaseGoldCost(UnitType::Knight), 12.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Knight) });
        for (const auto& usp : GetUltimateTroopSpecs()) {
            deck.push_back({ usp.type, usp.cardName, usp.shortName, usp.category, usp.iconTag,
                             usp.goldCost, 25.0f, 0, UpgradeManager::getTroopUnlockStage(usp.type) });
        }
        deck.push_back({ UnitType::Miner, "GOLD MINER", "MINER", CardCategory::Support, "[MNR]", GetUnitBaseGoldCost(UnitType::Miner), 9.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Miner) });
        deck.push_back({ UnitType::GoldCaravan, "GOLD CARAVAN", "CARAVAN", CardCategory::Support, "[CRV]", GetUnitBaseGoldCost(UnitType::GoldCaravan), 12.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::GoldCaravan) });
        deck.push_back({ UnitType::ArcaneAirship, "ARCANE BALLOON", "BALLOON", CardCategory::Support, "[BLN]", GetUnitBaseGoldCost(UnitType::ArcaneAirship), 13.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::ArcaneAirship) });
        deck.push_back({ UnitType::TreasuryMint, "ROYAL MINT", "MINT", CardCategory::Support, "[MNT]", GetUnitBaseGoldCost(UnitType::TreasuryMint), 16.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::TreasuryMint) });
        deck.push_back({ UnitType::HeavyKnight, "HEAVY KNIGHT", "HVY KNT", CardCategory::Melee, "[SHD]", GetUnitBaseGoldCost(UnitType::HeavyKnight), 20.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeavyKnight) });
        deck.push_back({ UnitType::ExplosiveBarrel, "BARREL", "BARREL", CardCategory::Siege, "[BMB]", GetUnitBaseGoldCost(UnitType::ExplosiveBarrel), BARREL_CARD_COOLDOWN, 0, UpgradeManager::getTroopUnlockStage(UnitType::ExplosiveBarrel) });
        deck.push_back({ UnitType::Crossbowman, "ARBALESTIER", "XBOW", CardCategory::Ranged, "[XBW]", GetUnitBaseGoldCost(UnitType::Crossbowman), 11.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Crossbowman) });
        deck.push_back({ UnitType::Priest, "HOLY PRIEST", "PRIEST", CardCategory::Support, "[PRS]", GetUnitBaseGoldCost(UnitType::Priest), 13.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Priest) });
        deck.push_back({ UnitType::IceMage, "FROST MAGE", "FROST", CardCategory::Ranged, "[ICE]", GetUnitBaseGoldCost(UnitType::IceMage), 13.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::IceMage) });
        deck.push_back({ UnitType::Paladin, "PALADIN", "PALADIN", CardCategory::Melee, "[PLD]", GetUnitBaseGoldCost(UnitType::Paladin), 16.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Paladin) });
        deck.push_back({ UnitType::Pyromancer, "PYROMANCER", "PYRO", CardCategory::Ranged, "[FIR]", GetUnitBaseGoldCost(UnitType::Pyromancer), 14.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Pyromancer) });
        deck.push_back({ UnitType::StandardBearer, "ROYAL BANNER", "BANNER", CardCategory::Support, "[BNR]", GetUnitBaseGoldCost(UnitType::StandardBearer), 18.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::StandardBearer) });
        deck.push_back({ UnitType::Halberdier, "HALBERDIER", "HALBRD", CardCategory::Melee, "[HLB]", GetUnitBaseGoldCost(UnitType::Halberdier), 13.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Halberdier) });
        deck.push_back({ UnitType::BattleMedic, "FIELD MEDIC", "MEDIC", CardCategory::Support, "[MED]", GetUnitBaseGoldCost(UnitType::BattleMedic), 12.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::BattleMedic) });
        deck.push_back({ UnitType::Cannonball, "ARTILLERY", "CANNON", CardCategory::Siege, "[CAN]", GetUnitBaseGoldCost(UnitType::Cannonball), 28.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Cannonball) });
        deck.push_back({ UnitType::MountedKnight, "CAVALRY", "CAVALRY", CardCategory::Melee, "[HOR]", GetUnitBaseGoldCost(UnitType::MountedKnight), 17.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::MountedKnight) });
        deck.push_back({ UnitType::Assassin, "ASSASSIN", "ASSASSIN", CardCategory::Melee, "[ASN]", GetUnitBaseGoldCost(UnitType::Assassin), 20.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Assassin) });
        deck.push_back({ UnitType::TempestMage, "TEMPEST MAGE", "TEMPST", CardCategory::Ranged, "[LGT]", GetUnitBaseGoldCost(UnitType::TempestMage), 16.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::TempestMage) });
        deck.push_back({ UnitType::ShieldSmith, "SHIELD SMITH", "SMITH", CardCategory::Support, "[SMT]", GetUnitBaseGoldCost(UnitType::ShieldSmith), 16.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::ShieldSmith) });
        deck.push_back({ UnitType::WarDrummer, "WAR DRUMMER", "DRUM", CardCategory::Support, "[DRM]", GetUnitBaseGoldCost(UnitType::WarDrummer), 15.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::WarDrummer) });
        deck.push_back({ UnitType::Shieldbreaker, "SHIELDBREAKER", "BREAKER", CardCategory::Melee, "[HAM]", GetUnitBaseGoldCost(UnitType::Shieldbreaker), 18.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Shieldbreaker) });
        deck.push_back({ UnitType::AegisKnight, "AEGIS KNIGHT", "AEGIS", CardCategory::Support, "[AGS]", GetUnitBaseGoldCost(UnitType::AegisKnight), 19.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::AegisKnight) });
        deck.push_back({ UnitType::Alchemist, "ALCHEMIST", "ALCHM", CardCategory::Support, "[ALC]", GetUnitBaseGoldCost(UnitType::Alchemist), 15.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Alchemist) });
        deck.push_back({ UnitType::SunCleric, "SUN CLERIC", "SUNCLR", CardCategory::Ranged, "[SUN]", GetUnitBaseGoldCost(UnitType::SunCleric), 17.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::SunCleric) });
        deck.push_back({ UnitType::Bannerman, "BANNER HERALD", "HERALD", CardCategory::Support, "[HRL]", GetUnitBaseGoldCost(UnitType::Bannerman), 14.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Bannerman) });
        deck.push_back({ UnitType::Chaplain, "DIVINE CHAPLAIN", "CHAPLN", CardCategory::Support, "[CHP]", GetUnitBaseGoldCost(UnitType::Chaplain), 18.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Chaplain) });
        deck.push_back({ UnitType::SupplyQuartermaster, "QUARTERMASTER", "SUPPLY", CardCategory::Support, "[SPL]", GetUnitBaseGoldCost(UnitType::SupplyQuartermaster), 16.5f, 0, UpgradeManager::getTroopUnlockStage(UnitType::SupplyQuartermaster) });
        deck.push_back({ UnitType::Ballista, "REPEATER BALLISTA", "BALISTA", CardCategory::Siege, "[BAL]", GetUnitBaseGoldCost(UnitType::Ballista), 25.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Ballista) });
        deck.push_back({ UnitType::ColossusCyclops, "20M CYCLOPS", "CYCLOPS", CardCategory::Siege, "[CYC]", 10000, 600.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::ColossusCyclops) });
        deck.push_back({ UnitType::SupportThrower, "HOLY GRENADIER", "GRNDR", CardCategory::Support, "[GRN]", GetUnitBaseGoldCost(UnitType::SupportThrower), 14.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::SupportThrower) });
        deck.push_back({ UnitType::SentinelWarden, "SENTINEL WARDEN", "WARDEN", CardCategory::Melee, "[WRD]", GetUnitBaseGoldCost(UnitType::SentinelWarden), 22.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::SentinelWarden) });
        deck.push_back({ UnitType::SkyRider, "SKY RIDER", "SKYRDR", CardCategory::Ranged, "[SKY]", GetUnitBaseGoldCost(UnitType::SkyRider), 18.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::SkyRider) });
        deck.push_back({ UnitType::Valkyrie, "WINGED VALKYRIE", "VALKYR", CardCategory::Melee, "[VLK]", GetUnitBaseGoldCost(UnitType::Valkyrie), 22.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::Valkyrie) });

        // 35 Progressive Campaign Roster Troops (Every non-milestone Stage 2-17 .. 4-19)
        for (const auto& sp : GetExtraTroopSpecs()) {
            deck.push_back({ sp.type, sp.cardName, sp.shortName, sp.category, sp.iconTag,
                             sp.cost, sp.cooldown, 0, UpgradeManager::getTroopUnlockStage(sp.type) });
        }

        // Playable Generals (Unlocked strictly via Stages 4-20 to 5-4, All Deployable Together; Empress Xuan Yu = Support)
        deck.push_back({ UnitType::HeroEmpressXuanYu, "XUAN YU (ALLY)", "XUANYU", CardCategory::Support, "[SUP]", GetUnitBaseGoldCost(UnitType::HeroEmpressXuanYu), 28.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroEmpressXuanYu) });
        deck.push_back({ UnitType::HeroSirGalahad, "SIR GALAHAD", "GALAHAD", CardCategory::Hero, "[GEN]", GetUnitBaseGoldCost(UnitType::HeroSirGalahad), 28.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroSirGalahad) });
        deck.push_back({ UnitType::HeroLadyZephyr, "LADY ZEPHYR", "ZEPHYR", CardCategory::Hero, "[GEN]", GetUnitBaseGoldCost(UnitType::HeroLadyZephyr), 28.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroLadyZephyr) });
        deck.push_back({ UnitType::HeroCaptainLyra, "CAPT. LYRA", "LYRA", CardCategory::Hero, "[GEN]", GetUnitBaseGoldCost(UnitType::HeroCaptainLyra), 28.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroCaptainLyra) });
        deck.push_back({ UnitType::HeroGrimIronbeard, "GRIM IRONBEARD", "GRIM", CardCategory::Hero, "[GEN]", GetUnitBaseGoldCost(UnitType::HeroGrimIronbeard), 28.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroGrimIronbeard) });
        deck.push_back({ UnitType::HeroLordDave, "LORD ALDRIC", "ALDRIC", CardCategory::Hero, "[GEN]", GetUnitBaseGoldCost(UnitType::HeroLordDave), 30.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroLordDave) });
        deck.push_back({ UnitType::HeroYume, "YUME (SUPPORT)", "YUME", CardCategory::Support, "[SUP]", GetUnitBaseGoldCost(UnitType::HeroYume), 26.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroYume) });
        deck.push_back({ UnitType::HeroChronoTraveler, "CHRONO TRAVELER", "CHRONO", CardCategory::Hero, "[200M]", GetUnitBaseGoldCost(UnitType::HeroChronoTraveler), 24.0f, 0, UpgradeManager::getTroopUnlockStage(UnitType::HeroChronoTraveler) });
        for (const auto& osp : GetOffBannerGeneralSpecs()) {
            CardCategory gCat = (osp.roleCat == UnitRoleCat::Support) ? CardCategory::Support : CardCategory::Hero;
            deck.push_back({ osp.type, osp.shortName, osp.shortName, gCat, "[5*]", GetUnitBaseGoldCost(osp.type), 26.0f, 0, UpgradeManager::getTroopUnlockStage(osp.type) });
        }

        // Sort deck cleanly: Stage Troops in exact Stage order (with SubMaidens at their host Stages) -> Story Generals & Ultimates -> Shop Troops LAST!
        auto deckOrderKey = [](const CardData& c) -> int {
            if (const ExtraTroopSpec* esp = GetExtraTroopSpec(c.type); esp && esp->shopCoinPrice > 0) {
                return 3000000 + std::min(800000, esp->shopCoinPrice);
            }
            if (IsShopEcoUnit(c.type)) return 3850000 + static_cast<int>(c.type);
            if (c.type == UnitType::ArcaneAirship)      return 3900001;
            if (c.type == UnitType::GoldCaravan)        return 3900002;
            if (c.type == UnitType::TreasuryMint)       return 3900003;
            if (c.type == UnitType::HeroChronoTraveler) return 3950000;
            if (IsSubMaidenUnit(c.type)) {
                int mIdx = static_cast<int>(c.type) - static_cast<int>(UnitType::SubMaiden01);
                return GetSubStageHostStageNum(mIdx) * 100 + 50;
            }
            if (IsGeneralUnitType(c.type)) return 1000000 + c.unlockStage * 10;
            if (GetUltimateTroopSpec(c.type)) return 2000000 + c.unlockStage * 10;
            return c.unlockStage * 100;
        };
        std::stable_sort(deck.begin(), deck.end(), [&](const CardData& a, const CardData& b) {
            int ka = deckOrderKey(a), kb = deckOrderKey(b);
            if (ka != kb) return ka < kb;
            return static_cast<int>(a.type) < static_cast<int>(b.type);
        });
    }

    void startEndlessMode(const UpgradeManager* upgrades = nullptr) {
        if (deck.empty()) init(false);
        isEndlessMode = true;
        endlessDay = 1;
        dayTimer = 0.0f;
        dayDuration = 75.0f;
        isEndlessDayBreak = false;
        endlessDayBreakTimer = 0.0f;
        endlessWaveTimer = 0.0f;
        isStagePrepPhase = false;
        stagePrepTimer = 0.0f;
        lastMiniBossSpawnedDay = 0;
        stageTimer = 0.0f;
        waveTimer = 0.0f;
        currentStage = 1;

        defenders.clear();
        zombies.clear();
        defenders.reserve(128);
        zombies.reserve(160);
        introPreviewZombies.clear();
        isStageIntro = false;
        stageIntroTimer = 0.0f;
        stageIntroBeatStage = 0;
        act4UndeadDeck.clear();
        act4DeckCursor = 0;
        if (GetStageAct(currentStage) == 4) {
            refillAct4UndeadDeck();
        }
        outpostTents.clear();
        bunnyGiftBoxes.clear();
        artilleryShots.clear();
        thrownBarrels.clear();
        rampartArrows.clear();
        activeProjectiles.clear();
        particles.clear();
        activeProjectiles.reserve(64);
        particles.reserve(420);
        floatingTexts.clear();
        commandMarkers.clear();
        barrelShockwaves.clear();
        generalSkillVfx.clear();
        lightningArcVfx.clear();
        cameraShakeTimer = 0.0f;
        cameraShakeIntensity = 0.0f;

        activeDifficulty = upgrades ? upgrades->selectedDifficulty : GameDifficulty::Normal;
        pendingNenePossessionPersist = false;
        neneWasPossessedAtStageStart = false;
        pendingVladNene520Cutscene = false;
        bossDisruptTimer = 0.0f;
        bossUltimateGuardSpawned = false;
        isSubStageMode = false;
        activeSubStageIdx = -1;
        isPart1Mode = false;
        activePart1StageIdx = -1;
        isThirdPersonBattleMode = false;
        isOpenWorldMode = false;
        isPart1StoryClear = false;
        openWorldSlotCount = 0;
        std::memset(openWorldSlots, 0, sizeof(openWorldSlots));
        for (int i = 0; i < 5; i++) openWorldSlotNames[i].clear();
        isFarmDomainMode = false;
        refreshStageEnvironment();
        activeRaidBossIdx = 0;
        activeFarmStaminaSpent = 0;
        farmStaminaRefunded = false;
        farmRaidQuotaRefunded = false;
        lastRefundedFarmStamina = 0;
        emperorTetherTimer = 0.0f;
        emperorCurseTimer = 0.0f;
        emperorShieldTimer = 0.0f;
        emperorFlankTimer = 0.0f;
        neneSuccubusTimer = 0.0f;
        neneSkillCursor = 0;
        isGeneralCommandMenuOpen = false;
        isQueenSpawned = false;
        isQueenRetreated = false;
        queenFarewellSaid = false;
        queenEncounterTimer = 0.0f;
        queenRetreatTimer = 0.0f;
        queenSummonTimer = 0.0f;
        queenWalkDirection = -1;
        queenUnitPtr = nullptr;
        queenRebelTimer = 18.0f;
        queenRebelEventsCount = 0;
        gold = getDifficultyConfig().startingGold;
        castleMaxHp = upgrades ? upgrades->getCastleMaxHp() : CASTLE_MAX_HP;
        castleHp = castleMaxHp;
        castleArmor = upgrades ? upgrades->getCastleArmor() : 0.0f;
        castleWallLevel = upgrades ? upgrades->castleWallLevel : 0;
        wallArcherLevel = upgrades ? upgrades->wallArcherLevel : 0;
        isCastleBreakthrough = upgrades ? upgrades->isCastleBreakthrough : false;
        rampartArcherTimer = 0.0f;
        for (int a = 0; a < 9; ++a) {
            wallArMagAmmo[a] = 30;
            wallArReloadTimer[a] = 0.0f;
            wallArBloomHeat[a] = 0.0f;
        }
        isStageWon = false;
        isStageLost = false;
        isPaused = false;
        stage11TutorialMode = 0;
        stage11TutorialStep = 0;
        selectedCardIndex = -1;
        autoDeployTimer = 0.25f;
        autoSkillTimer = 0.15f;
        autoGeneralSkillTimer = 0.25f;
        autoCommandTimer = 0.45f;
        autoLaneCursor = 0;

        for (auto& card : deck) {
            card.currentCd = 0.0f;
        }

        // Dedicated Ore Mines for Endless Mode (East of Gear-Lift Hoppers)
        oreMines.clear();
        oreMines.push_back({ Vec3(-60.0f, 0.0f, -70.0f), 999999.0f, 999999.0f, 1 });
        oreMines.push_back({ Vec3(-60.0f, 0.0f,  70.0f), 999999.0f, 999999.0f, 2 });

        audio.playWarHorn();
        refreshStageEnvironment();
        WeatherCombatMods ew = getActiveWeatherMods();
        addFloatingText("ENDLESS SURVIVAL: " + std::string(activeEnv.biomeName) + " | " + ew.shortName + " [" + activeEnv.timeLabel + "]",
                        Vec3(CASTLE_WALL_X + 80.0f, 45.0f, 0.0f), ew.badgeColor);
    }

    void startStage(int stageIdx, const UpgradeManager* upgrades = nullptr, int campaignMult = 1) {
        if (deck.empty()) init(false);
        isEndlessMode = false;
        isEndlessDayBreak = false;
        endlessDayBreakTimer = 0.0f;
        activeCampaignRunMult = std::clamp(campaignMult, 1, 40);
        outpostTents.clear();
        bunnyGiftBoxes.clear();
        endlessDay = 1;
        dayTimer = 0.0f;
        currentStage = std::clamp(stageIdx + 1, 1, TOTAL_CAMPAIGN_STAGES);
        stageHeavyArmorQuota = getStageHeavyArmorQuota(currentStage);
        stageHeavyArmorSpawned = 0;
        waveHeavyPending = 0;
        defenders.clear();
        zombies.clear();
        defenders.reserve(128);
        zombies.reserve(160);
        introPreviewZombies.clear();
        isStageIntro = false;
        stageIntroTimer = 0.0f;
        stageIntroBeatStage = 0;
        act4UndeadDeck.clear();
        act4DeckCursor = 0;
        if (GetStageAct(currentStage) == 4) {
            refillAct4UndeadDeck();
        }
        artilleryShots.clear();
        thrownBarrels.clear();
        rampartArrows.clear();
        activeProjectiles.clear();
        particles.clear();
        activeProjectiles.reserve(64);
        particles.reserve(420);
        floatingTexts.clear();
        commandMarkers.clear();
        barrelShockwaves.clear();
        generalSkillVfx.clear();
        lightningArcVfx.clear();
        cameraShakeTimer = 0.0f;
        cameraShakeIntensity = 0.0f;

        // Apply Wall Upgrades & Rampart Archers
        castleMaxHp = upgrades ? upgrades->getCastleMaxHp() : CASTLE_MAX_HP;
        castleHp = castleMaxHp;
        castleArmor = upgrades ? upgrades->getCastleArmor() : 0.0f;
        castleWallLevel = upgrades ? upgrades->castleWallLevel : 0;
        wallArcherLevel = upgrades ? upgrades->wallArcherLevel : 0;
        isCastleBreakthrough = upgrades ? upgrades->isCastleBreakthrough : false;
        rampartArcherTimer = 0.0f;
        for (int a = 0; a < 9; ++a) {
            wallArMagAmmo[a] = 30;
            wallArReloadTimer[a] = 0.0f;
            wallArBloomHeat[a] = 0.0f;
        }

        // Reset Stage 1-5 Mini-Boss Queen State
        isQueenSpawned = false;
        isQueenRetreated = false;
        queenFarewellSaid = false;
        queenEncounterTimer = 0.0f;
        queenRetreatTimer = 0.0f;
        queenSummonTimer = 0.0f;
        queenWalkDirection = -1;
        queenUnitPtr = nullptr;
        queenRebelTimer = 18.0f;
        queenRebelEventsCount = 0;

        // Reset Stage 1-10 / 2-10 Act Boss State
        bossUnitPtr = nullptr;
        bossPhase = 1;
        isBossDefeated = false;
        bossSummonTimer = 0.0f;
        bossMeteorTimer = 0.0f;
        queenWaveTimer = 0.0f;
        isBossInPhaseTransition = false;
        bossTransitionTimer = 0.0f;
        bossSelfHealTimer = 0.0f;
        bossDisruptTimer = 0.0f;
        bossUltimateGuardSpawned = false;
        isSubStageMode = false;
        activeSubStageIdx = -1;
        isPart1Mode = false;
        activePart1StageIdx = -1;
        isThirdPersonBattleMode = false;
        isOpenWorldMode = false;
        isPart1StoryClear = false;
        openWorldSlotCount = 0;
        std::memset(openWorldSlots, 0, sizeof(openWorldSlots));
        for (int i = 0; i < 5; i++) openWorldSlotNames[i].clear();
        isFarmDomainMode = false;
        refreshStageEnvironment();
        activeRaidBossIdx = 0;
        activeFarmStaminaSpent = 0;
        farmStaminaRefunded = false;
        farmRaidQuotaRefunded = false;
        lastRefundedFarmStamina = 0;
        emperorTetherTimer = 0.0f;
        emperorCurseTimer = 0.0f;
        emperorShieldTimer = 0.0f;
        emperorFlankTimer = 0.0f;
        neneSuccubusTimer = 0.0f;
        neneSkillCursor = 0;
        pendingNenePossessionPersist = false;
        neneWasPossessedAtStageStart = upgrades ? upgrades->isNenePossessed : false;
        pendingVladNene520Cutscene = false;
        isGeneralCommandMenuOpen = false;
        meteorWarnings.clear();
        toxicZones.clear();
        pendingSiegeLaunches.clear();
        isWallLoaderActive = false;

        activeDifficulty = upgrades ? upgrades->selectedDifficulty : GameDifficulty::Normal;
        stageHeavyArmorQuota = getStageHeavyArmorQuota(currentStage, getDifficultyTier());
        const DifficultyConfig& dc = getDifficultyConfig();

        // Difficulty-scaled Starting Command Gold: 1,000G on Normal, much leaner on higher tiers
        gold = dc.startingGold;
        activeWasdTimer = 0.0f;
        autoDeployTimer = 0.25f;
        autoSkillTimer = 0.15f;
        autoGeneralSkillTimer = 0.25f;
        autoCommandTimer = 0.45f;
        autoLaneCursor = 0;
        passiveGoldTimer = 0;
        stageTimer = 0;
        waveTimer = 0;
        isStageWon = false;
        isStageLost = false;
        isPaused = false;
        rewardClaimed = false;
        selectedCardIndex = -1;

        if (currentStage == 1 && !isEndlessMode && !isSubStageMode && !isFarmDomainMode) {
            stage11TutorialMode = 1;
            stage11TutorialStep = 0;
            isPaused = true;
        } else {
            stage11TutorialMode = 0;
            stage11TutorialStep = 0;
        }

        // Stage 1-1 has NO war horn! Stage 1-2 is where enemy horn first sounds
        isHugeWaveTriggered = (currentStage == 1);
        stageRewardAmount = (int)std::min<int64_t>(
            MAX_STAGE_COINS_X1,
            std::max<int64_t>(0LL, std::llround((double)CalculateStageInvestmentReward(currentStage) * (double)dc.crRewardMult)));

        // Spawn Ore Mines across the stage-scaled battlefield starting from Stage 1-2+
        oreMines.clear();
        if (currentStage >= 2) {
            float zSpan = std::clamp(activeEnv.fieldHalfZ * 0.34f, 110.0f, 180.0f);
            float xScale = std::clamp((activeEnv.fieldMaxX - CASTLE_WALL_X) / 1820.0f, 0.80f, 1.25f);
            oreMines.push_back({ Vec3(  45.0f * xScale, 0.0f, -zSpan),        1000.0f, 1000.0f, 1 }); // Near North Vein
            oreMines.push_back({ Vec3(  65.0f * xScale, 0.0f, -zSpan * 0.5f), 1000.0f, 1000.0f, 2 }); // Mid North Vein
            oreMines.push_back({ Vec3(  95.0f * xScale, 0.0f,  0.0f),         1000.0f, 1000.0f, 3 }); // Center Vein
            oreMines.push_back({ Vec3(  65.0f * xScale, 0.0f,  zSpan * 0.5f), 1000.0f, 1000.0f, 4 }); // Mid South Vein
            oreMines.push_back({ Vec3(  45.0f * xScale, 0.0f,  zSpan),        1000.0f, 1000.0f, 5 }); // Near South Vein
            if (currentStage >= 3) {
                oreMines.push_back({ Vec3( 250.0f * xScale, 0.0f, -50.0f), 1000.0f, 1000.0f, 6 }); // Mid-Field North Vein
                oreMines.push_back({ Vec3( 420.0f * xScale, 0.0f,  50.0f), 1000.0f, 1000.0f, 7 }); // Forward Deep Vein
            }
        }

        // Spawn Act Finale / Major Bosses (1-10 Malakor, 4-20 Official Empress Xuan Yu, 5-20 Vampire Lord Vladrik, 6-20..12-20 Vampire Sovereigns & Stage 12-20 Supreme Vampire Emperor)
        if (isActBossStage()) {
            UnitType bType = (currentStage == 80) ? UnitType::ZombieQueen
                           : ((currentStage >= 100) ? UnitType::VampireLordBoss : UnitType::OverlordBoss);
            auto boss = std::make_unique<Unit>(bType, getActBossAnchor(), false);
            bossUnitPtr = boss.get();
            bossPhase = 1;
            bossUnitPtr->bossPhase = 1;
            if (bType == UnitType::ZombieQueen) audio.playXuanYuVoiceIntro();
            else if (bType == UnitType::VampireLordBoss) audio.playVladVoiceIntro();
            if (currentStage == 80) {
                bossUnitPtr->name = "Empress Xuan Yu, Celestial Sovereign";
                bossUnitPtr->isMortalEmpress = true;
                bossUnitPtr->bossVariant = 2;
                bossUnitPtr->maxHp = 160000.0f;
                bossUnitPtr->currentHp = 160000.0f;
                bossUnitPtr->damage = 175.0f;
                bossUnitPtr->armor = 65.0f;
                bossUnitPtr->visionRange = 460.0f;
                bossUnitPtr->meleeRange = 250.0f;
                bossUnitPtr->hasBlastResistance = true;
                applyDifficultyToHostile(bossUnitPtr);
                zombies.push_back(std::move(boss));
                addFloatingText("ACT IV FINALE [" + std::string(dc.name) + "]: EMPRESS XUAN YU (" + formatCurrency((int)bossUnitPtr->maxHp) + " HP)!", Vec3(420, 56, 0), dc.color);
            } else if (currentStage == 240) {
                // Stage 12-20 Finale: Supreme Vampire Emperor Vladrik
                bossUnitPtr->name = "Supreme Vampire Emperor Vladrik";
                bossUnitPtr->bossVariant = 4;
                bossUnitPtr->maxHp = 210000.0f * 100.0f; // 21,000,000 HP
                bossUnitPtr->currentHp = bossUnitPtr->maxHp;
                bossUnitPtr->damage = 620.0f;
                bossUnitPtr->armor = 260.0f;
                bossUnitPtr->visionRange = 480.0f;
                bossUnitPtr->meleeRange = 280.0f;
                bossUnitPtr->lifestealRatio = 0.15f;
                bossUnitPtr->hasBlastResistance = true;
                bossUnitPtr->isFlying = true;
                bossUnitPtr->pos.y = 30.0f;
                applyDifficultyToHostile(bossUnitPtr);
                zombies.push_back(std::move(boss));
                addFloatingText("ACT XII SUPREME FINALE [" + std::string(dc.name) + "]: EMPEROR VLADRIK (" + formatCurrency((int)bossUnitPtr->maxHp) + " HP)!", Vec3(380, 58, 0), Color4(1.0f, 0.22f, 0.35f));
            } else if (currentStage > 100 && (currentStage % 20) == 0) {
                int actNum = GetStageAct(currentStage);
                static const char* kActVampNames[6] = {
                    "Blood Archduke Vladrik II",
                    "Nosferatu Patriarch",
                    "Scarlet Necropolis Sovereign",
                    "Eclipse Blood Monarch",
                    "Progenitor Arch-Sovereign",
                    "Abyssal Blood Regent"
                };
                int vIdx = std::clamp(actNum - 6, 0, 5);
                float actBossMult = (float)(actNum - 4) * 2.2f;
                bossUnitPtr->name = kActVampNames[vIdx];
                bossUnitPtr->bossVariant = 3;
                bossUnitPtr->maxHp = 210000.0f * actBossMult;
                bossUnitPtr->currentHp = bossUnitPtr->maxHp;
                bossUnitPtr->damage = 250.0f + (float)(actNum - 5) * 40.0f;
                bossUnitPtr->armor = 120.0f + (float)(actNum - 5) * 16.0f;
                bossUnitPtr->visionRange = 470.0f;
                bossUnitPtr->meleeRange = 270.0f;
                bossUnitPtr->hasBlastResistance = true;
                bossUnitPtr->isFlying = true;
                bossUnitPtr->pos.y = 28.0f;
                applyDifficultyToHostile(bossUnitPtr);
                zombies.push_back(std::move(boss));
                addFloatingText("ACT " + std::to_string(actNum) + " FINALE [" + std::string(dc.name) + "]: " + bossUnitPtr->name + " (" + formatCurrency((int)bossUnitPtr->maxHp) + " HP)!", Vec3(400, 56, 0), dc.color);
            } else if (currentStage == 100) {
                bossUnitPtr->name = "Lord Vladrik, Crimson Vampire Sovereign";
                bossUnitPtr->bossVariant = 3;
                bossUnitPtr->maxHp = 210000.0f;
                bossUnitPtr->currentHp = 210000.0f;
                bossUnitPtr->damage = 220.0f;
                bossUnitPtr->armor = 105.0f;
                bossUnitPtr->visionRange = 460.0f;
                bossUnitPtr->meleeRange = 260.0f;
                bossUnitPtr->isFlying = true;
                bossUnitPtr->pos.y = 28.0f;
                applyDifficultyToHostile(bossUnitPtr);
                zombies.push_back(std::move(boss));
                addFloatingText("ACT V FINALE [" + std::string(dc.name) + "]: LORD VLADRIK (" + formatCurrency((int)bossUnitPtr->maxHp) + " HP)!", Vec3(420, 56, 0), dc.color);
            } else {
                applyDifficultyToHostile(bossUnitPtr);
                zombies.push_back(std::move(boss));
                addFloatingText("BOSS [" + std::string(dc.name) + "]: " + bossUnitPtr->name + " (" + formatCurrency((int)bossUnitPtr->maxHp) + " HP)!", Vec3(300, 52, 0), dc.color);
            }
        }

        for (auto& card : deck) {
            card.currentCd = 0;
        }

        // Tactical Wave Initialization: Begin with 22s Preparation Time before Wave 1 marches!
        totalWaves = GetActTotalWaves(currentStage);
        currentWave = 1;
        waveTotalUndead = 0;
        waveSpawnedUndead = 0;
        waveKilledUndead = 0;
        isWaveBreak = false;
        waveBreakTimer = 0.0f;
        waveSpawnSubTimer = 0.0f;
        isStagePrepPhase = true;
        stagePrepTimer = STAGE_PREP_DURATION;
        isStageIntro = true;
        stageIntroTimer = 0.0f;
        stageIntroBeatStage = 0;
        act4UndeadDeck.clear();
        act4DeckCursor = 0;
        if (GetStageAct(currentStage) == 4) {
            refillAct4UndeadDeck();
        }

        // Populate Tactical East-Graveyard Enemy Scouting Preview for the post-dialogue camera pan
        {
            int actNumPre = GetStageAct(currentStage);
            float basePreviewX = getEnemySpawnX() - 260.0f;
            for (int p = 0; p < 5; p++) {
                float pz = -260.0f + (float)p * 130.0f;
                float px = basePreviewX + (float)(p % 2) * 48.0f + (float)(rand() % 18);
                UnitType pt = UnitType::ZombieStandard;
                if (actNumPre == 5) pt = (p % 2 == 0) ? UnitType::VampireThrall : UnitType::VampireBatStalker;
                else if (actNumPre == 4) pt = drawNextAct4Undead();
                else if (actNumPre >= 2) pt = pickExtraUndeadForStage(currentStage, true);
                else if (currentStage >= 2) pt = (p % 2 == 0) ? UnitType::ZombieArcher : pickExtraUndeadForStage(currentStage, false);
                auto pu = std::make_unique<Unit>(pt, Vec3(px, 0.0f, pz), false);
                pu->rotationY = 180.0f;
                introPreviewZombies.push_back(std::move(pu));
            }
        }

        if (bossUnitPtr) bossUnitPtr->isInvulnerable = true;
        addFloatingText("PREPARE DEFENSES! (" + std::to_string((int)STAGE_PREP_DURATION) + "s BEFORE WAVE 1)",
                        Vec3(CASTLE_WALL_X + 115.0f, 54.0f, 0.0f), Color4(0.35f, 0.92f, 1.0f));

        int actNum = GetStageAct(currentStage);
        if (actNum == 5) {
            addFloatingText("ACT V [" + FormatStageCode(currentStage) + "]: FLYING VAMPIRE ELITES (" + std::to_string(totalWaves) + " WAVES)!", Vec3(CASTLE_WALL_X + 110, 48, 0), Color4(1.0f, 0.22f, 0.30f));
        } else if (actNum == 4) {
            addFloatingText("ACT IV [" + FormatStageCode(currentStage) + "]: XUAN YU SANCTUM (" + std::to_string(totalWaves) + " WAVES)!", Vec3(CASTLE_WALL_X + 110, 48, 0), Color4(1.0f, 0.82f, 0.25f));
        } else if (currentStage == 21) {
            addFloatingText("STAGE 2-1: DUAL GATE ABYSSAL INCURSION (" + std::to_string(totalWaves) + " WAVES)!", Vec3(CASTLE_WALL_X + 110, 48, 0), Color4(1.0f, 0.25f, 0.25f));
        } else {
            addFloatingText("STAGE " + FormatStageCode(currentStage) + " - WAVE 1 OF " + std::to_string(totalWaves) + ": ASSEMBLE!", Vec3(CASTLE_WALL_X + 110, 48, 0), Color4(0.35f, 1.0f, 0.55f));
        }
        WeatherCombatMods wm = getActiveWeatherMods();
        addFloatingText(std::string(activeEnv.biomeName) + " | " + activeEnv.layoutName + " | " + activeEnv.timeLabel +
                        " | " + wm.shortName + ": " + wm.effectSummary,
                        Vec3(CASTLE_WALL_X + 115.0f, 38.0f, 0.0f), wm.badgeColor);
    }

    void startSubStage(int subIdx, const UpgradeManager* upgrades = nullptr, int campaignMult = 1) {
        int sIdx = std::clamp(subIdx, 0, 19);
        int hostStageNum = GetSubStageHostStageNum(sIdx); // 101..139
        startStage(hostStageNum - 1, upgrades, campaignMult);
        stage11TutorialMode = 0;
        stage11TutorialStep = 0;
        isPaused = false;
        isSubStageMode = true;
        activeSubStageIdx = sIdx;
        refreshStageEnvironment();
        totalWaves = 12;
        bool alreadyCleared = upgrades ? upgrades->isSubStageCleared(sIdx) : false;
        int baseVillageCoins = GetSubStageVillageCoinReward(sIdx, !alreadyCleared);
        stageRewardAmount = (int)std::min<int64_t>(
            MAX_STAGE_COINS_X1,
            std::max<int64_t>(0LL, std::llround((double)baseVillageCoins * (double)getDifficultyConfig().crRewardMult)));
        UnitType mType = static_cast<UnitType>(static_cast<int>(UnitType::SubMaiden01) + sIdx);
        const ExtraTroopSpec* mSpec = GetExtraTroopSpec(mType);
        std::string mName = mSpec ? std::string(mSpec->cardName) : "SUPPORT MAIDEN";
        addFloatingText("SUB-STAGE " + FormatStageCode(hostStageNum) + "S: RESCUE " + mName + " (+" + formatCurrency(stageRewardAmount) + " VILLAGE COINS)!",
                        Vec3(CASTLE_WALL_X + 105.0f, 60.0f, 0.0f), Color4(0.45f, 1.0f, 0.72f));
    }

    void startFarmDomain(FarmDomainType domain, int tier1To10, const UpgradeManager* upgrades = nullptr, int runMult = 1, int raidBossIdx = 0) {
        int tier = std::clamp(tier1To10, 1, 10);
        startStage(11, upgrades); // Non-boss Stage 1-12 base arena + 7 Ore Veins
        stage11TutorialMode = 0;
        stage11TutorialStep = 0;
        isPaused = false;
        isSubStageMode = false;
        isEndlessMode = false;
        isFarmDomainMode = true;
        activeFarmDomain = domain;
        activeFarmTier = tier;
        activeRaidBossIdx = std::clamp(raidBossIdx, 0, RAID_BOSS_COUNT - 1);
        refreshStageEnvironment();
        activeFarmRunMult = (domain == FarmDomainType::Boss) ? std::clamp(runMult, 1, 7) : std::clamp(runMult, 1, 10);
        activeFarmStaminaSpent = GetFarmStaminaCost(domain) * activeFarmRunMult;
        farmStaminaRefunded = false;
        farmRaidQuotaRefunded = false;
        lastRefundedFarmStamina = 0;
        bossUnitPtr = nullptr;
        isBossDefeated = false;
        totalWaves = (domain == FarmDomainType::Boss) ? 2 : 4;
        stagePrepTimer = 8.0f;
        refillAct4UndeadDeck();
        const DifficultyConfig& dc = getDifficultyConfig();
        // Farm Domains receive 50x Campaign Starting Gold (Normal = 250,000G, -20%/-35%/-50%/-70% on harder tiers!)
        gold = dc.startingGold * 50;
        if (domain == FarmDomainType::Boss) {
            const RaidBossSpec& rbs = GetRaidBossSpec(activeRaidBossIdx);
            int virtualTier = std::clamp(1 + (activeRaidBossIdx * 9) / 11, 1, 10);
            int64_t rawCoins = (int64_t)std::llround((double)CalculateFarmDomainCoins(domain, virtualTier, dc.crRewardMult, activeFarmRunMult) * (0.65 + rbs.rewardMult * 0.25));
            stageRewardAmount = (int)std::min<int64_t>(2000000000LL, rawCoins);
        } else {
            stageRewardAmount = (int)std::min<int64_t>(2000000000LL, CalculateFarmDomainCoins(domain, tier, dc.crRewardMult, activeFarmRunMult));
        }

        introPreviewZombies.clear();
        float basePreviewX = getEnemySpawnX() - 250.0f;
        if (domain == FarmDomainType::Boss) {
            UnitType rbType = GetRaidBossUnitType(activeRaidBossIdx);
            auto bossPrev = std::make_unique<Unit>(rbType, Vec3(basePreviewX - 25.0f, 0.0f, 0.0f), false);
            bossPrev->rotationY = 180.0f;
            introPreviewZombies.push_back(std::move(bossPrev));
            for (int e = -1; e <= 1; e += 2) {
                auto esc = std::make_unique<Unit>((e < 0) ? UnitType::UndeadDreadBastion : UnitType::VampireBloodBulwark,
                                                  Vec3(basePreviewX + 40.0f, 0.0f, (float)e * 110.0f), false);
                esc->rotationY = 180.0f;
                introPreviewZombies.push_back(std::move(esc));
            }
            const RaidBossSpec& rbs = GetRaidBossSpec(activeRaidBossIdx);
            addFloatingText("RAID [" + std::string(rbs.rankRoman) + " - " + rbs.diffLabel + "]: " + std::string(rbs.name) +
                            " (" + std::to_string(rbs.headCount) + " HEADS / " + std::to_string(rbs.armCount) + " ARMS)!",
                            Vec3(CASTLE_WALL_X + 100.0f, 60.0f, 0.0f), rbs.glowCol);
        } else {
            for (int p = 0; p < 5; p++) {
                float pz = -240.0f + (float)p * 120.0f;
                UnitType pt = (p % 2 == 0) ? UnitType::UndeadDreadBastion : UnitType::VampireBloodBulwark;
                auto pu = std::make_unique<Unit>(pt, Vec3(basePreviewX + (float)(p % 2) * 35.0f, 0.0f, pz), false);
                pu->rotationY = 180.0f;
                introPreviewZombies.push_back(std::move(pu));
            }

            double hpMult = GetFarmEnemyHpScale(tier);
            std::string multTag = (hpMult >= 1000000.0)
                ? (std::to_string((long long)std::llround(hpMult / 1000000.0)) + "Mx")
                : (std::to_string((long long)std::llround(hpMult)) + "x");
            addFloatingText("RESOURCE STAGE: " + std::string(GetFarmDomainName(domain)) + " [TIER " + GetRomanNumeral(tier) + "] x" + std::to_string(activeFarmRunMult) +
                            "  |  GOLD: " + formatCurrency(gold) + "G  |  ENEMY HP: " + multTag + "!",
                            Vec3(CASTLE_WALL_X + 100.0f, 60.0f, 0.0f), Color4(1.0f, 0.86f, 0.28f));
        }
    }

    void startPart1CombatStage(int p1Idx, const UpgradeManager* upgrades = nullptr) {
        int idx = std::clamp(p1Idx, 0, PART1_STAGE_COUNT - 1);
        startStage(11, upgrades, 1); // Non-boss Stage 1-12 base setup
        stage11TutorialMode = 0;
        stage11TutorialStep = 0;
        isPaused = false;
        isSubStageMode = false;
        activeSubStageIdx = -1;
        isEndlessMode = false;
        isFarmDomainMode = false;
        activeRaidBossIdx = 0;
        isPart1Mode = true;
        activePart1StageIdx = idx;
        isThirdPersonBattleMode = true;
        const Part1StageSpec& psp = GetPart1StageSpec(idx);
        isOpenWorldMode = !psp.isBattlefieldStage;
        isPart1StoryClear = false;
        openWorldSlotCount = 0;
        std::memset(openWorldSlots, 0, sizeof(openWorldSlots));
        currentStage = TOTAL_CAMPAIGN_STAGES + 1 + idx;
        refreshStageEnvironment();
        bossUnitPtr = nullptr;
        isBossDefeated = false;
        zombies.clear();
        introPreviewZombies.clear();
        if (isOpenWorldMode) {
            oreMines.clear();
            outpostTents.clear();
            bunnyGiftBoxes.clear();
            pendingSiegeLaunches.clear();
            castleHp = castleMaxHp;
        }

        totalWaves = psp.isBoss ? 8 : 6;
        stagePrepTimer = 3.5f;
        isStageIntro = false;
        heroSpawnCamTimer = 0.0f;
        const DifficultyConfig& dc = getDifficultyConfig();
        gold = std::max(2500, dc.startingGold * 2);
        stageRewardAmount = psp.coinReward;

        // Collect up to 5 Generals from active loadout (or fallback unlocked/starter Generals)
        std::vector<UnitType> spawnGens;
        if (upgrades) {
            for (const auto& card : deck) {
                if (IsGeneralUnitType(card.type) &&
                    upgrades->isGeneralUnlocked(card.type) &&
                    upgrades->isBattleLoadoutBitSet(card.type)) {
                    spawnGens.push_back(card.type);
                    if ((int)spawnGens.size() >= UpgradeManager::MAX_LOADOUT_GENERALS) break;
                }
            }
            if (spawnGens.empty()) {
                for (const auto& card : deck) {
                    if (IsGeneralUnitType(card.type) && upgrades->isGeneralUnlocked(card.type)) {
                        spawnGens.push_back(card.type);
                        if ((int)spawnGens.size() >= UpgradeManager::MAX_LOADOUT_GENERALS) break;
                    }
                }
            }
        }
        if (spawnGens.empty()) {
            spawnGens = { UnitType::HeroEmpressXuanYu, UnitType::HeroSirGalahad, UnitType::HeroChronoTraveler };
        }
        int nG = std::min(5, (int)spawnGens.size());
        for (int gi = 0; gi < nG; gi++) {
            float gx = isOpenWorldMode ? ((gi == 0) ? 0.0f : (-28.0f - (float)((gi - 1) / 2) * 20.0f)) : (68.0f - (float)(gi % 2) * 14.0f);
            float gz = isOpenWorldMode ? ((gi == 0) ? 0.0f : (((gi % 2 == 1) ? -1.0f : 1.0f) * (26.0f + (float)((gi - 1) / 2) * 18.0f))) : (((float)gi - 0.5f * (float)(nG - 1)) * 28.0f);
            auto u = std::make_unique<Unit>(spawnGens[(size_t)gi], Vec3(gx, 0.0f, gz), true, upgrades);
            snapToDryLand(u->pos, getUnitCollisionRadius(u.get()), 1.0f);
            u->isDeployingMarch = false;
            u->deployTargetPos = u->pos;
            u->guardPos = u->pos;
            u->hasPlayerHoldPos = true;
            u->rotationY = 0.0f;
            u->heroIntroTimer = 0.0f;
            u->isSelected = (gi == 0);
            if (gi == 0) preferredActiveGeneralType = u->type;
            if (openWorldSlotCount < 5) {
                openWorldSlotNames[openWorldSlotCount] = u->name;
                openWorldSlots[openWorldSlotCount++] = u.get();
            }
            defenders.push_back(std::move(u));
        }

        if (psp.isBoss) {
            UnitType bType = (idx == 9) ? UnitType::VampireLordBoss : UnitType::OverlordBoss;
            Vec3 bossAnchor = isOpenWorldMode ? Vec3(320.0f, 0.0f, 0.0f) : getActBossAnchor();
            auto boss = std::make_unique<Unit>(bType, bossAnchor, false);
            bossUnitPtr = boss.get();
            bossPhase = 1;
            bossUnitPtr->bossPhase = 1;
            bossUnitPtr->name = (idx == 9) ? "Archon of the First Rift" : "First Astral Rift Warden";
            bossUnitPtr->maxHp = (idx == 9) ? 450000.0f : 240000.0f;
            bossUnitPtr->currentHp = bossUnitPtr->maxHp;
            bossUnitPtr->damage = (idx == 9) ? 280.0f : 195.0f;
            bossUnitPtr->armor = (idx == 9) ? 140.0f : 90.0f;
            bossUnitPtr->visionRange = 460.0f;
            bossUnitPtr->meleeRange = 250.0f;
            bossUnitPtr->hasBlastResistance = true;
            if (idx == 9) { bossUnitPtr->isFlying = true; bossUnitPtr->pos.y = 26.0f; }
            applyDifficultyToHostile(bossUnitPtr);
            bossUnitPtr->isInvulnerable = true;
            zombies.push_back(std::move(boss));
        }

        addFloatingText(isOpenWorldMode
            ? (std::string("PART 1 ") + psp.code + ": OPEN-WORLD COMBAT! [WASD | RMB CAM | Q/E/R SKILLS | 1-5 SWAP]")
            : (std::string("PART 1 ") + psp.code + ": BATTLEFIELD 3RD-PERSON! [WASD | RMB CAM | TAB SWITCH | 1-3]"),
            Vec3(isOpenWorldMode ? 0.0f : 85.0f, 52.0f, 0.0f), Color4(0.38f, 0.96f, 0.92f));
    }

    // Castle Wall Siege Loading Queue: Crew soldier loads barrel/stone before machine fires!
    void queueSiegeLaunch(bool isArtillery, float targetX, float targetZ, const UpgradeManager* upgrades = nullptr) {
        UnitType siegeType = isArtillery ? UnitType::Cannonball : UnitType::ExplosiveBarrel;
        int launchCount = upgrades ? upgrades->getUnitDeployCount(siegeType) : 1;
        if (!isArtillery && launchCount > 1) {
            // Multi-Barrel Crossbow Fan Spread Style: Fan barrels across multiple angles simultaneously!
            Vec3 origin(CASTLE_WALL_X + 16.0f, 0.0f, std::clamp(targetZ * 0.35f, -50.0f, 50.0f));
            float dx = std::max(60.0f, targetX - origin.x);
            float dz = targetZ - origin.z;
            float baseDist = std::hypot(dx, dz);
            float baseAngle = std::atan2(dz, dx);
            float totalSpreadRad = std::min(1.15f, 0.14f * (float)(launchCount - 1)); // Up to ~66 deg fan for 15 barrels
            for (int i = 0; i < launchCount; i++) {
                float t = (launchCount > 1) ? ((float)i / (float)(launchCount - 1) - 0.5f) : 0.0f;
                float ang = baseAngle + t * totalSpreadRad;
                // Alternate radial depth slightly on high counts so 15 barrels blanket a wide cone
                float distScale = 1.0f + ((i % 3 == 1) ? 0.08f : ((i % 3 == 2) ? -0.07f : 0.0f));
                float fx = std::clamp(origin.x + std::cos(ang) * baseDist * distScale, CASTLE_WALL_X + 45.0f, getFieldMaxX() - 20.0f);
                float fz = std::clamp(origin.z + std::sin(ang) * baseDist * distScale, getFieldMinZ() + 18.0f, getFieldMaxZ() - 18.0f);
                PendingSiegeLaunch req;
                req.isArtillery = false;
                req.targetX = fx;
                req.targetZ = fz;
                req.upgrades = upgrades;
                req.timer = 0.0f;
                // Simultaneous Multishot burst right after the 0.75s crew load!
                req.loadDuration = (i == 0) ? 0.75f : 0.03f;
                pendingSiegeLaunches.push_back(req);
            }
        } else {
            for (int i = 0; i < launchCount; i++) {
                float zOff = (launchCount > 1) ? ((float)i - (float)(launchCount - 1) * 0.5f) * 32.0f : 0.0f;
                PendingSiegeLaunch req;
                req.isArtillery = isArtillery;
                req.targetX = targetX;
                req.targetZ = std::clamp(targetZ + zOff, getFieldMinZ() + 18.0f, getFieldMaxZ() - 18.0f);
                req.upgrades = upgrades;
                req.timer = 0.0f;
                req.loadDuration = (i == 0) ? 0.75f : 0.22f;
                pendingSiegeLaunches.push_back(req);
            }
        }

        isWallLoaderActive = true;
        isWallLoaderCarryingBarrel = !isArtillery;
        wallLoaderAnimTimer = 0.0f;

        addFloatingText(isArtillery ? "CREW LOADING ARTILLERY STONE..."
                                    : (launchCount > 1 ? ("MULTISHOT x" + std::to_string(launchCount) + " POWDER KEGS LOADING...") : "CREW LOADING POWDER KEG..."),
                        Vec3(CASTLE_WALL_X + 22, 68, 0), Color4(1.0f, 0.85f, 0.2f));
    }

    void launchThrownBarrel(float x, float z, const UpgradeManager* upgrades = nullptr) {
        ThrownBarrel b;
        b.startPos = Vec3(CASTLE_WALL_X + 16.0f, 58.0f, std::clamp(z * 0.35f, -50.0f, 50.0f));
        b.targetPos = Vec3(x, 0.0f, z);
        float dist = Vec3::distance(b.startPos, b.targetPos);
        // Realistic ballistic lob duration (proportional to distance)
        b.duration = std::clamp(1.0f + dist * 0.0028f, 1.1f, 1.85f);
        b.peakY = 55.0f + dist * 0.20f;
        b.progress = 0.0f;
        b.rollAngle = (float)(rand() % 360);
        b.pitchAngle = 0.0f;
        b.isLanded = false;
        b.upgrades = upgrades;
        thrownBarrels.push_back(b);

        audio.playSwordSlash();
        spawnSparks(b.startPos, Color4(1.0f, 0.7f, 0.2f), 12);
        addFloatingText("BARREL LOBBED!", Vec3(b.startPos.x + 25, b.startPos.y + 12, b.startPos.z), Color4(1.0f, 0.85f, 0.3f));
    }

    void spawnDefender(UnitType type, float x, float z, const UpgradeManager* upgrades = nullptr) {
        if (type == UnitType::ExplosiveBarrel) {
            launchThrownBarrel(x, z, upgrades);
            return;
        }

        Vec3 gatePos = getSpawnGate(z);
        float maxX = (type == UnitType::ColossusCyclops) ? (getFieldMaxX() - 25.0f) : getPlayerDeployMaxX();
        auto clampTarget = [&](float tx, float tz) -> Vec3 {
            // Keep deployed troops strictly East of the Castle Wall so they never try to path behind the wall
            float minDeployX = IsGeneralUnitType(type) ? (CITY_MIN_X + 12.0f) : (WALL_EAST_X + 14.0f);
            float cx = std::clamp(tx, minDeployX, maxX);
            float cz = (cx < WALL_EAST_X)
                ? std::clamp(tz, -CITY_MAX_Z + 10.0f, CITY_MAX_Z - 10.0f)
                : std::clamp(tz, getFieldMinZ() + 12.0f, getFieldMaxZ() - 12.0f);
            return Vec3(cx, 0.0f, cz);
        };

        if (IsGeneralUnitType(type)) {
            if (countLivingDefenders() >= MAX_FIELD_DEFENDERS) {
                addFloatingText("FIELD TROOP LIMIT (" + std::to_string(MAX_FIELD_DEFENDERS) + "/" +
                                std::to_string(MAX_FIELD_DEFENDERS) + ") REACHED!", Vec3(x, 26, z), Color4(1.0f, 0.36f, 0.28f));
                return;
            }
            if (countLivingDefendersOfType(type) >= 1) {
                addFloatingText("THIS GENERAL IS ALREADY ON THE BATTLEFIELD! (DEPLOY OTHER GENERALS!)", Vec3(x, 26, z), Color4(1.0f, 0.42f, 0.28f));
                return;
            }
            for (auto& d : defenders) {
                if (d && d->isGeneralUnit()) d->isSelected = false;
            }
            auto u = std::make_unique<Unit>(type, gatePos, true, upgrades);
            u->isDeployingMarch = false;
            u->deployTargetPos = clampTarget(x, z);
            snapToDryLand(u->deployTargetPos, getUnitCollisionRadius(u.get()), 1.0f);
            u->guardPos = u->deployTargetPos;
            u->hasPlayerHoldPos = true;
            u->pos = u->deployTargetPos;
            u->rotationY = 0.0f;
            u->heroIntroDuration = 3.6f;
            u->heroIntroTimer = 3.6f;
            u->isSelected = true;
            preferredActiveGeneralType = type;
            heroSpawnCamDuration = 3.6f;
            heroSpawnCamTimer = 3.6f;
            heroSpawnCamTarget = u->pos;
            isGeneralCommandMenuOpen = true;
            addFloatingText(u->name + " TAKES FIELD! [1/2/3 SKILLS | WASD MOVE | ALL GENERALS DEPLOYABLE]", u->pos + Vec3(0, 28, 0), Color4(0.35f, 0.95f, 1.0f));
            defenders.push_back(std::move(u));
        } else if (IsWuVillageUnit(type)) {
            if (countLivingDefenders() >= MAX_FIELD_DEFENDERS) {
                addFloatingText("FIELD TROOP LIMIT (" + std::to_string(MAX_FIELD_DEFENDERS) + "/" +
                                std::to_string(MAX_FIELD_DEFENDERS) + ") REACHED!", Vec3(x, 26, z), Color4(1.0f, 0.36f, 0.28f));
                return;
            }
            int activeWu = 0;
            for (const auto& d : defenders) {
                if (d && !d->isDead && !d->isDespawned && d->type == type) activeWu++;
            }
            if (activeWu >= 1) {
                addFloatingText("WU VILLAGE LIMIT: ONLY 1 RESIDENT PER TYPE ALLOWED!", Vec3(x, 26, z), Color4(1.0f, 0.42f, 0.28f));
                return;
            }
            Vec3 wTarget = clampTarget(x, z);
            auto u = std::make_unique<Unit>(type, wTarget, true, upgrades);
            if (!u->isFlying) {
                snapToDryLand(u->pos, getUnitCollisionRadius(u.get()), 1.0f);
            } else {
                u->pos.y = 22.0f;
            }
            u->isDeployingMarch = false;
            u->deployTargetPos = u->pos;
            u->guardPos = u->pos;
            u->hasPlayerHoldPos = true;
            u->rotationY = 0.0f;
            audio.playWarHorn();
            spawnSparks(u->pos + Vec3(0, 14, 0), Color4(1.0f, 0.85f, 0.25f), 28);
            addFloatingText("WU VILLAGE LEGEND: " + u->name + " ENTERS! (MAX 1)", u->pos + Vec3(0, 32, 0), Color4(1.0f, 0.88f, 0.25f));
            defenders.push_back(std::move(u));
            return;
        } else if (type == UnitType::ColossusCyclops) {
            if (countLivingDefenders() >= MAX_FIELD_DEFENDERS) {
                addFloatingText("FIELD TROOP LIMIT (" + std::to_string(MAX_FIELD_DEFENDERS) + "/" +
                                std::to_string(MAX_FIELD_DEFENDERS) + ") REACHED!", Vec3(x, 26, z), Color4(1.0f, 0.36f, 0.28f));
                return;
            }
            // Single-Use 20m Titan Cyclops: spawns directly at target spot, executes 1 cataclysmic strike, knocks allies back, and departs!
            Vec3 dropPos = clampTarget(x, z);
            auto u = std::make_unique<Unit>(type, dropPos, true, upgrades);
            snapToDryLand(u->pos, getUnitCollisionRadius(u.get()), 1.0f);
            u->isDeployingMarch = false;
            u->deployTargetPos = u->pos;
            u->guardPos = u->pos;
            u->hasPlayerHoldPos = false;
            u->rotationY = 0.0f;
            u->visionRange = 999999.0f;
            audio.playWarHorn();
            audio.playExplosion();
            spawnSparks(u->pos + Vec3(0, 14, 0), Color4(1.0f, 0.45f, 0.16f), 45);
            barrelShockwaves.push_back({ u->pos, 110.0f, 0.0f, 0.45f, Color4(1.0f, 0.48f, 0.18f, 0.90f) });
            addFloatingText("20M TITAN CYCLOPS SUMMONED! (1-USE)", u->pos + Vec3(0, 104, 0), Color4(1.0f, 0.78f, 0.22f));
            defenders.push_back(std::move(u));
            return;
        } else if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(type)) {
            // Collect required living soldiers of the SAME base type closest to summon point & sacrifice them (supports x1..x15 Squad Count!)
            int ultQty = upgrades ? upgrades->getUnitDeployCount(type) : 1;
            int totalSacReq = usp->sacrificeCount * ultQty;
            Vec3 ritualPos = clampTarget(x, z);
            std::vector<std::pair<float, Unit*>> candidates;
            candidates.reserve(defenders.size());
            for (auto& d : defenders) {
                if (d && !d->isDead && !d->isDespawned && d->type == usp->sacrificeBaseType) {
                    float dist = Vec3::distance(d->pos, ritualPos);
                    candidates.push_back({ dist, d.get() });
                }
            }
            if ((int)candidates.size() < totalSacReq) {
                addFloatingText("SACRIFICE FAILED: NEED " + std::to_string(totalSacReq) + "x " + usp->sacBaseName + "! (" + std::to_string((int)candidates.size()) + "/" + std::to_string(totalSacReq) + ")",
                                Vec3(x, 28, z), Color4(1.0f, 0.32f, 0.28f));
                return;
            }
            std::sort(candidates.begin(), candidates.end(),
                      [](const auto& a, const auto& b) { return a.first < b.first; });
            for (int s = 0; s < totalSacReq; s++) {
                Unit* sac = candidates[s].second;
                if ((s % 2) == 0) {
                    spawnSparks(sac->pos + Vec3(0, 10, 0), usp->auraCol, 8);
                }
                sac->isDead = true;
                sac->isDespawned = true;
                sac->currentHp = 0.0f;
            }
            defenders.erase(
                std::remove_if(defenders.begin(), defenders.end(),
                               [](const std::unique_ptr<Unit>& u) { return u->isDespawned; }),
                defenders.end());

            int uCols = (ultQty >= 10) ? 5 : ((ultQty >= 5) ? 3 : ((ultQty <= 1) ? 1 : 2));
            for (int i = 0; i < ultQty; i++) {
                int rIdx = i / uCols;
                int cIdx = i % uCols;
                float xOff = (ultQty <= 1) ? 0.0f : (-18.0f * (float)rIdx);
                float zOff = (ultQty <= 1) ? 0.0f : (((float)cIdx - (float)(std::min(ultQty, uCols) - 1) * 0.5f) * 22.0f);
                Vec3 uPos = clampTarget(ritualPos.x + xOff, ritualPos.z + zOff);
                auto u = std::make_unique<Unit>(type, uPos, true, upgrades);
                if (u->isFlying) {
                    u->pos.y = 24.0f;
                } else {
                    snapToDryLand(u->pos, getUnitCollisionRadius(u.get()), 1.0f);
                }
                u->isDeployingMarch = false;
                u->deployTargetPos = u->pos;
                u->guardPos = u->pos;
                u->hasPlayerHoldPos = true;
                u->rotationY = 0.0f;
                spawnSparks(u->pos + Vec3(0, 14, 0), usp->auraCol, 32);
                defenders.push_back(std::move(u));
            }
            audio.playWarHorn();
            addFloatingText(std::to_string(totalSacReq) + "x " + usp->sacBaseName + " SACRIFICED! x" + std::to_string(ultQty) + " " + usp->fullTitle + " SUMMONED!",
                            ritualPos + Vec3(0, 34, 0), usp->auraCol);
            return;
        } else {
            int freeSlots = MAX_FIELD_DEFENDERS - countLivingDefenders();
            if (freeSlots <= 0) {
                addFloatingText("FIELD TROOP LIMIT (" + std::to_string(MAX_FIELD_DEFENDERS) + "/" +
                                std::to_string(MAX_FIELD_DEFENDERS) + ") REACHED!", Vec3(x, 26, z), Color4(1.0f, 0.36f, 0.28f));
                return;
            }
            int deployCount = std::min(freeSlots, upgrades ? upgrades->getUnitDeployCount(type) : ((type == UnitType::Knight) ? 3 : 1));
            int cols = (deployCount >= 10) ? 5 : ((deployCount >= 5) ? 3 : ((deployCount <= 1) ? 1 : 2));
            for (int i = 0; i < deployCount; i++) {
                float xOff = 0.0f;
                float zOff = 0.0f;
                if (deployCount == 3) {
                    xOff = (i == 0) ? 0.0f : -15.0f;
                    zOff = (i == 0) ? 0.0f : ((i == 1) ? -16.0f : 16.0f);
                } else if (deployCount == 2 || deployCount == 4) {
                    int rowIdx = i / 2;
                    int colIdx = i % 2;
                    xOff = -15.0f * (float)rowIdx;
                    zOff = (colIdx == 0 ? -14.0f : 14.0f);
                } else if (deployCount >= 5) {
                    int rowIdx = i / cols;
                    int colIdx = i % cols;
                    xOff = -15.0f * (float)rowIdx;
                    zOff = ((float)colIdx - (float)(cols - 1) * 0.5f) * 16.0f;
                }
                Vec3 tgt = clampTarget(x + xOff, z + zOff);
                float spawnGateZ = gatePos.z + zOff * 0.55f;
                // Stagger multi-unit squad spawns slightly Eastward from the gate exit so rows never push backward into the wall!
                float spawnGateX = std::max(WALL_EAST_X + 12.0f, gatePos.x + std::abs(xOff) * 0.45f);

                auto u = std::make_unique<Unit>(type, Vec3(spawnGateX, 0.0f, spawnGateZ), true, upgrades);
                if (u->isFlying) {
                    u->pos.y = (u->type == UnitType::ArcaneAirship) ? 32.0f : 24.0f;
                    tgt.y = u->pos.y;
                } else {
                    snapToDryLand(tgt, getUnitCollisionRadius(u.get()), 1.0f);
                }
                u->isDeployingMarch = (u->type != UnitType::ArcaneAirship);
                u->deployTargetPos = tgt;
                u->guardPos = tgt;
                Vec3 dir = (u->deployTargetPos - u->pos).normalized();
                u->rotationY = -std::atan2(dir.z, dir.x) * 57.29578f;
                defenders.push_back(std::move(u));
            }
        }
        audio.playSwordSlash();
        spawnSparks(Vec3(x, 5, z), Color4(0.4f, 1.0f, 0.5f), 15);
    }

    void spawnZombie(UnitType type, float laneZ, int wave = -1) {
        // Always spawn inside defender-walkable terrain so enemy archers never camp behind an invisible boundary
        float spawnX = getEnemySpawnX() - (float)(rand() % 18);
        spawnX = std::min(spawnX, getFieldMaxX() - 22.0f);
        if (isOpenWorldMode) {
            Unit* ag = getActiveGeneral();
            Vec3 center = ag ? ag->pos : Vec3(0.0f, 0.0f, 0.0f);
            float ang = ((float)(rand() % 360) / 180.0f) * 3.14159265f;
            float rad = 240.0f + (float)(rand() % 140);
            spawnX = std::clamp(center.x + std::cos(ang) * rad, -820.0f, 820.0f);
            laneZ  = std::clamp(center.z + std::sin(ang) * rad, -820.0f, 820.0f);
        } else {
            if (isAct2()) {
                // Act 2+: Dual Gate Assault! Hostiles attack both North Gate (-165) and South Gate (+165)
                if (std::abs(laneZ) < 42.0f) {
                    laneZ = (rand() % 2 == 0) ? -165.0f + (float)(rand() % 130 - 65)
                                              :  165.0f + (float)(rand() % 130 - 65);
                }
            }
            laneZ = std::clamp(laneZ, getFieldMinZ() + 20.0f, getFieldMaxZ() - 20.0f);
        }
        auto z = std::make_unique<Unit>(type, Vec3(spawnX, 0, laneZ), false);
        if (z->isFlying) {
            z->pos.y = (z->type == UnitType::VampireLordBoss || z->type == UnitType::VladNeneBoss) ? 28.0f
                     : ((z->type == UnitType::VampireBloodMage || z->type == UnitType::VampireNightmare) ? 25.0f : 22.0f);
        }
        z->waveId = (wave >= 0) ? wave : currentWave;
        if (isFarmDomainMode) {
            // Balanced Domain enemy tuning scaled by GetFarmEnemyHpScale / GetFarmEnemyDmgScale
            z->maxHp *= 1.15f;
            z->currentHp = z->maxHp;
            z->armor += 12.0f;
            z->name = std::string("[T") + GetRomanNumeral(activeFarmTier) + "] " + z->name;
        } else if (isEndlessMode) {
            // Endless 1.75x exponential scaling per day survived
            float mult = getEndlessStatMultiplier();
            z->maxHp *= mult;
            z->currentHp = z->maxHp;
            z->damage *= mult;
            z->armor += (float)(endlessDay - 1) * 2.0f;
        } else {
            // Nerfed Progressive Campaign Scaling across 240 stages
            float hpScale = 1.0f + (float)(currentStage - 1) * 0.030f;
            float dmgScale = 0.80f + (float)(currentStage - 1) * 0.022f;
            if (currentStage == 1) {
                // Stage 1-1: Easy warm-up shamblers
                hpScale *= 0.72f;
                dmgScale *= 0.72f;
            } else if (currentStage >= 101) {
                // Acts VI-XII (6-1..12-20): Imperial Progenitor Vampires (nerfed Normal curve)
                int actNum = GetStageAct(currentStage);
                float lateMult = 1.85f + (float)(actNum - 6) * 0.35f;
                hpScale *= lateMult;
                dmgScale *= (1.30f + (float)(actNum - 6) * 0.12f);
                z->armor += 95.0f + (float)(actNum - 6) * 18.0f;
                z->attackSpeed = std::max(0.78f, z->attackSpeed * 0.92f);
                z->name = (actNum == 12 ? "Imperial " : "Elder ") + z->name;
            } else if (currentStage >= 81) {
                // Act V (5-1..5-20): Sovereign Vampires (nerfed Normal curve)
                hpScale *= 1.60f;
                dmgScale *= 1.22f;
                z->armor += 75.0f;
                z->attackSpeed = std::max(0.82f, z->attackSpeed * 0.94f);
                z->name = "Sovereign " + z->name;
            } else if (currentStage >= 61) {
                // Act IV (4-1..4-20): Apex Sanctum Elites (nerfed Normal curve)
                hpScale *= 1.35f;
                dmgScale *= 1.12f;
                z->armor += 50.0f;
                z->attackSpeed = std::max(0.86f, z->attackSpeed * 0.96f);
                z->name = "Apex " + z->name;
            }
            z->maxHp *= hpScale;
            if (currentStage >= 221) {
                float minThousandHp = (currentStage == 240) ? (3000.0f + (float)bossPhase * 700.0f) : 2000.0f;
                z->maxHp = std::max(z->maxHp, minThousandHp);
            } else if (currentStage >= 101) {
                z->maxHp = std::max(z->maxHp, 900.0f + (float)(GetStageAct(currentStage) - 6) * 220.0f);
            }
            z->currentHp = z->maxHp;
            z->damage *= dmgScale;
        }
        applyDifficultyToHostile(z.get());
        promoteAct2EliteAndSpeed(z.get());
        zombies.push_back(std::move(z));
    }

    // Spawn 120 Angry Rebel Citizens from inside the Citadel if greedy extortion (>= 100,000 G) occurs!
    void spawnCitadelTaxRebellion(int chargedGold) {
        const float minZ = getFieldMinZ() + 24.0f;
        const float maxZ = getFieldMaxZ() - 24.0f;
        const int rebelCount = 120;
        for (int i = 0; i < rebelCount; i++) {
            bool spawnInsideGate = (i < 60);
            float rx = spawnInsideGate
                ? (CASTLE_WALL_X - 150.0f + (float)(rand() % 160))
                : (CASTLE_WALL_X + 35.0f + (float)(rand() % 235));
            float rz = minZ + (maxZ - minZ) * ((float)(rand() % 1000) / 999.0f);
            UnitType rt = (i % 3 == 0) ? UnitType::ZombieSprint : ((i % 2 == 0) ? UnitType::UndeadRisenMilitia : UnitType::ZombieStandard);
            auto rzUnit = std::make_unique<Unit>(rt, Vec3(rx, 0.0f, rz), false);
            rzUnit->isCitadelRebel = true;
            rzUnit->name = "Rebel Citizen";
            rzUnit->maxHp = std::max(rzUnit->maxHp, 1250.0f);
            rzUnit->currentHp = rzUnit->maxHp;
            rzUnit->armor = std::max(rzUnit->armor, 85.0f);
            rzUnit->damage = std::max(rzUnit->damage, 195.0f);
            rzUnit->moveSpeed = 52.0f;
            rzUnit->attackSpeed = 0.65f;
            rzUnit->visionRange = 650.0f;
            rzUnit->rotationY = (rx < CASTLE_WALL_X) ? 0.0f : 180.0f;
            zombies.push_back(std::move(rzUnit));
        }
        audio.playWarHorn();
        audio.playExplosion();
        addFloatingText("REBELLION! 120 CITIZENS REVOLTED OVER " + formatCurrency(chargedGold) + "G EXTORTION — CITADEL BESIEGED!",
                        Vec3(CASTLE_WALL_X + 100.0f, 64.0f, 0.0f), Color4(1.0f, 0.18f, 0.16f));
    }

    void spawnCampaignMiniBoss(UnitType miniType, const std::string& miniTitle, int waveId) {
        float laneZ = (float)(rand() % 80 - 40);
        float spawnX = getEnemySpawnX() - 15.0f;
        auto boss = std::make_unique<Unit>(miniType, Vec3(spawnX, 0, laneZ), false);
        boss->waveId = waveId;
        float hpScale = 0.72f + (float)std::max(0, currentStage - 15) * 0.04f;
        float dmgScale = 0.75f + (float)std::max(0, currentStage - 15) * 0.025f;
        boss->maxHp *= hpScale;
        if (currentStage >= 101) {
            int actA = GetStageAct(currentStage);
            int subA = GetStageInAct(currentStage);
            boss->maxHp = std::max(boss->maxHp, 28000.0f + (float)(actA - 6) * 24000.0f + (float)subA * 1600.0f);
            boss->damage = std::max(boss->damage * dmgScale, 240.0f + (float)(actA - 6) * 50.0f);
            boss->armor = std::max(boss->armor + (float)(currentStage - 15) * 0.8f, 85.0f + (float)(actA - 6) * 18.0f);
        } else {
            boss->damage *= dmgScale;
            boss->armor += (float)std::max(0, currentStage - 15) * 0.8f;
        }
        boss->currentHp = boss->maxHp;
        applyDifficultyToHostile(boss.get());
        audio.playWarHorn();
        audio.playExplosion();
        spawnSparks(Vec3(spawnX, 15, laneZ), Color4(1.0f, 0.25f, 0.15f), 65);
        addFloatingText("MINI-BOSS [" + FormatStageCode(currentStage) + "]: " + miniTitle + " ENGAGES!",
                        Vec3(CASTLE_WALL_X + 95.0f, 58.0f, 0.0f), Color4(1.0f, 0.25f, 0.2f));
        zombies.push_back(std::move(boss));
    }

    void startWave(int wave) {
        currentWave = wave;
        waveSpawnedUndead = 0;
        waveKilledUndead = 0;
        isWaveBreak = false;
        isPreFlagWarning = false;
        waveBreakTimer = 0.0f;
        waveElapsedTimer = 0.0f;
        waveSpawnSubTimer = 0.0f;

        if (hasFlagAtWave(wave)) {
            audio.playWarHorn();
        }

        int actNum = GetStageAct(currentStage);
        int subStage = GetStageInAct(currentStage);

        // Scheduled Calamity Mini-Bosses across 1-15..3-20 AND Multi-Mini-Boss Gauntlets every 5 stages in Acts 6-12!
        UnitType scheduledMini = UnitType::MiniBossGraveTitan;
        std::string scheduledName;
        if (!isSubStageMode && !isFarmDomainMode && GetCampaignMiniBossForStage(currentStage, scheduledMini, scheduledName)) {
            if (currentStage <= 60) {
                int triggerWave = (subStage % 10 == 0) ? totalWaves : std::max(1, totalWaves / 2);
                if (wave == triggerWave) {
                    spawnCampaignMiniBoss(scheduledMini, scheduledName, wave);
                }
            } else {
                // Acts VI-XII every 5 stages (6-5..12-20): Multiple staggered Mini-Bosses across Quarter, Mid & Final Waves!
                static const UnitType kLateMiniPool[5] = {
                    UnitType::MiniBossGraveTitan,
                    UnitType::MiniBossAbyssalButcher,
                    UnitType::MiniBossDreadRevenant,
                    UnitType::MiniBossBlightBehemoth,
                    UnitType::MiniBossNetherColossus
                };
                static const char* kLateMiniNames[5] = {
                    "BLOODMOON GRAVE TITAN",
                    "CRIMSON ABYSSAL BUTCHER",
                    "VAMPIRE DREAD REVENANT",
                    "SANGUINE BLIGHT BEHEMOTH",
                    "PROGENITOR NETHER COLOSSUS"
                };
                const auto& bossPool40 = GetAllNonQueenUndeadBossPool();
                int midW = std::max(1, totalWaves / 2);
                int qtrW = std::max(1, totalWaves / 4);
                int baseRot = ((currentStage / 5) % 5);
                auto pickRotBoss = [&](int salt) -> std::pair<UnitType, std::string> {
                    if (!bossPool40.empty() && ((currentStage + salt) % 2 == 0)) {
                        size_t bIdx = (size_t)((currentStage * 3 + salt * 7 + wave) % (int)bossPool40.size());
                        UnitType bt = bossPool40[bIdx];
                        if (const ExtraUndeadSpec* sp = GetExtraUndeadSpec(bt)) {
                            return { bt, std::string(sp->name) };
                        }
                    }
                    int lIdx = (baseRot + salt) % 5;
                    return { kLateMiniPool[lIdx], std::string(kLateMiniNames[lIdx]) };
                };
                if (actNum >= 9 && wave == qtrW) {
                    auto b1 = pickRotBoss(1);
                    spawnCampaignMiniBoss(b1.first, b1.second, wave);
                }
                if (wave == midW) {
                    spawnCampaignMiniBoss(scheduledMini, scheduledName, wave);
                }
                if (wave == totalWaves) {
                    auto b2 = pickRotBoss(2);
                    spawnCampaignMiniBoss(b2.first, b2.second, wave);
                    if (actNum >= 8) {
                        auto b3 = pickRotBoss(3);
                        spawnCampaignMiniBoss(b3.first, b3.second, wave);
                    }
                }
            }
        }
        if (isSubStageMode && (wave == 6 || wave == totalWaves)) {
            UnitType jBoss = (wave == totalWaves) ? UnitType::UndeadWuAncestralGeneral : UnitType::UndeadWuLanternSpecter;
            spawnZombie(jBoss, (float)(rand() % 60 - 30), wave);
            addFloatingText(wave == totalWaves ? "SUB-STAGE BOSS: HANBA JIANGSHI SOVEREIGN!" : "SUB-STAGE MID-GUARD: FEIJIANG SPECTER!",
                            Vec3(CASTLE_WALL_X + 100.0f, 56.0f, 0.0f), Color4(1.0f, 0.72f, 0.25f));
        }

        if (isFarmDomainMode && activeFarmDomain == FarmDomainType::Boss) {
            const RaidBossSpec& rbs = GetRaidBossSpec(activeRaidBossIdx);
            if (wave == totalWaves) {
                UnitType rbType = GetRaidBossUnitType(activeRaidBossIdx);
                auto fb = std::make_unique<Unit>(rbType, Vec3(getEnemySpawnX() - 32.0f, 0.0f, 0.0f), false);
                fb->waveId = wave;
                applyDifficultyToHostile(fb.get());
                bossUnitPtr = fb.get();
                zombies.push_back(std::move(fb));
                audio.playWarHorn();
                addFloatingText("RAID BOSS [" + std::string(rbs.rankRoman) + " - " + rbs.diffLabel + "]: " +
                                std::string(rbs.name) + " (" + std::to_string(rbs.headCount) + "H / 4A) DESCENDS!",
                                Vec3(CASTLE_WALL_X + 105.0f, 56.0f, 0.0f), rbs.glowCol);
            } else if (wave == 1) {
                UnitType guardType = (activeRaidBossIdx >= 6) ? UnitType::MiniBossNetherColossus : UnitType::MiniBossGraveTitan;
                auto vg = std::make_unique<Unit>(guardType, Vec3(getEnemySpawnX() - 28.0f, 0.0f, 0.0f), false);
                vg->waveId = wave;
                vg->maxHp = 8500.0f;
                vg->damage = 140.0f;
                vg->armor = 90.0f;
                vg->name = std::string(rbs.shortName) + " Vanguard";
                applyDifficultyToHostile(vg.get());
                zombies.push_back(std::move(vg));
                audio.playWarHorn();
                addFloatingText("RAID VANGUARD [" + std::string(rbs.rankRoman) + "] WAVE 1 ENGAGES!",
                                Vec3(CASTLE_WALL_X + 105.0f, 56.0f, 0.0f), Color4(1.0f, 0.48f, 0.28f));
            }
        } else if (isFarmDomainMode && (wave == 3 || wave == totalWaves)) {
            const auto& bossPool35 = GetAllNonQueenUndeadBossPool();
            UnitType guardType = UnitType::MiniBossNetherColossus;
            if (!bossPool35.empty()) {
                guardType = bossPool35[(size_t)((activeFarmTier * 5 + wave * 3) % (int)bossPool35.size())];
            } else if (wave == 3) {
                guardType = UnitType::MiniBossGraveTitan;
            }
            auto fb = std::make_unique<Unit>(guardType, Vec3(getEnemySpawnX() - 28.0f, 0.0f, (float)(rand() % 40 - 20)), false);
            fb->waveId = wave;
            fb->maxHp = (wave == totalWaves) ? 14000.0f : 6500.0f;
            fb->damage = (wave == totalWaves) ? 175.0f : 115.0f;
            fb->armor = 100.0f;
            fb->name = std::string(GetFarmDomainName(activeFarmDomain)) + " Guardian " + GetRomanNumeral(activeFarmTier);
            applyDifficultyToHostile(fb.get());
            zombies.push_back(std::move(fb));
            audio.playWarHorn();
            addFloatingText("RESOURCE GUARDIAN [" + std::string(GetRomanNumeral(activeFarmTier)) + "] WAVE " + std::to_string(wave) + " ENGAGES!",
                            Vec3(CASTLE_WALL_X + 105.0f, 56.0f, 0.0f), Color4(1.0f, 0.42f, 0.25f));
        }

        // Act IV (4-1..4-20, 40 Waves): All 5 Calamity Mini-Bosses also rotate onto the 5 Flag Waves (8, 16, 24, 32, 40)!
        if (actNum == 4 && hasFlagAtWave(wave)) {
            static const UnitType kAct4MiniBosses[5] = {
                UnitType::MiniBossGraveTitan,
                UnitType::MiniBossAbyssalButcher,
                UnitType::MiniBossDreadRevenant,
                UnitType::MiniBossBlightBehemoth,
                UnitType::MiniBossNetherColossus
            };
            static const char* kAct4MiniNames[5] = {
                "GRAVE TITAN GOLEM",
                "ABYSSAL JUGGERNAUT BUTCHER",
                "DREAD REVENANT WARLORD",
                "BLIGHT BEHEMOTH ABOMINATION",
                "NETHER VOID COLOSSUS"
            };
            int flagIdx = std::clamp((wave / 8) - 1, 0, 4);
            int rotIdx = (flagIdx + (subStage - 1)) % 5;
            spawnCampaignMiniBoss(kAct4MiniBosses[rotIdx], kAct4MiniNames[rotIdx], wave);
        }

        // Act IV Mid-Boss Projections of Empress Xuan Yu (4-5, 4-10, 4-15)
        if (actNum == 4 && currentStage != 80 && (subStage == 5 || subStage == 10 || subStage == 15) && wave == std::max(1, totalWaves / 2)) {
            auto emp = std::make_unique<Unit>(UnitType::ZombieQueen, Vec3(getEnemySpawnX() - 40.0f, 0.0f, 0.0f), false);
            emp->waveId = wave;
            emp->isMortalEmpress = true;
            emp->name = "Empress Xuan Yu (Astral Manifest)";
            float tier = (float)(subStage / 5);
            emp->maxHp = 9000.0f + tier * 5500.0f;
            emp->currentHp = emp->maxHp;
            emp->damage = 140.0f + tier * 35.0f;
            emp->armor = 65.0f + tier * 15.0f;
            applyDifficultyToHostile(emp.get());
            audio.playWarHorn();
            addFloatingText("EMPRESS XUAN YU ASTRAL MANIFESTATION DESCENDS!", Vec3(CASTLE_WALL_X + 100.0f, 58.0f, 0.0f), Color4(1.0f, 0.85f, 0.25f));
            zombies.push_back(std::move(emp));
        }

        // Post Stage 1-20 (currentStage >= 21) Flag Wave Elite Shock-Vanguard on Hard..Ultimate:
        // Forces the player to earn & stack Difficulty Mastery Buffs (+10% ATK, -15% Cost, +25% HP, +45% Spd)!
        int diffTier = getDifficultyTier();
        if (currentStage >= 21 && hasFlagAtWave(wave) && diffTier >= 1) {
            int shockPairs = std::min(3, diffTier);
            for (int s = 0; s < shockPairs; s++) {
                UnitType shockType = (actNum >= 5)
                    ? ((s % 2 == 0) ? UnitType::VampireNightmare : UnitType::VampireBloodMage)
                    : ((s % 2 == 0) ? UnitType::UndeadHeadlessHorseman : pickExtraUndeadForStage(currentStage, true));
                spawnZombie(shockType, -165.0f + (float)(s * 18 - 18), wave);
                spawnZombie(shockType,  165.0f - (float)(s * 18 - 18), wave);
            }
            if (diffTier >= 3 && wave == totalWaves) {
                static const UnitType kChallMini[5] = {
                    UnitType::MiniBossGraveTitan, UnitType::MiniBossAbyssalButcher,
                    UnitType::MiniBossDreadRevenant, UnitType::MiniBossBlightBehemoth,
                    UnitType::MiniBossNetherColossus
                };
                spawnCampaignMiniBoss(kChallMini[(currentStage + diffTier) % 5], "NIGHTMARE VANGUARD CHAMPION", wave);
            }
            addFloatingText("POST 1-20 [" + std::string(getDifficultyConfig().name) + "] DUAL-GATE SHOCK ASSAULT!",
                            Vec3(CASTLE_WALL_X + 105.0f, 54.0f, 0.0f), getDifficultyConfig().color);
        }

        // Campaign enemy count grows smoothly by +10% per stage from Stage 1 onward,
        // and higher difficulties scale crowd size cleanly via spawnCountMult (with zero HP boost).
        bool isFlag = hasFlagAtWave(wave);
        bool isFinalWave = (wave >= totalWaves);

        if (currentStage == 5 && wave == 5 && !isFarmDomainMode && !isSubStageMode) {
            if (!isQueenSpawned) {
                isQueenSpawned = true;
                auto q = std::make_unique<Unit>(UnitType::ZombieQueen, Vec3(390.0f, 0.0f, 0.0f), false);
                q->waveId = 5;
                applyDifficultyToHostile(q.get());
                queenUnitPtr = q.get();
                zombies.push_back(std::move(q));
                addFloatingText("DAOIST EMPRESS XUAN YU HAS DESCENDED!", Vec3(280, 50, 0), Color4(1.0f, 0.85f, 0.2f));
            }
        }

        // Wave Duration Schedule per Act
        if (currentStage == 1) {
            waveMaxDuration = 16.0f;
        } else if (actNum == 4) {
            waveMaxDuration = isFlag ? 21.0f : 16.0f;
        } else {
            waveMaxDuration = isFlag ? 26.0f : 21.0f;
        }

        const DifficultyConfig& waveDc = getDifficultyConfig();
        if (isFarmDomainMode) {
            int farmBase = 4 + (wave % 2) + (isFinalWave ? 2 : 0);
            waveTotalUndead = std::clamp((int)std::lround((float)farmBase * waveDc.spawnCountMult), 4, 40);
        } else {
            int baseWave = (currentStage == 1)
                ? (2 + std::max(0, wave - 1))
                : (2 + ((wave - 1) % 3) + (isFlag ? 1 : 0) + (isFinalWave ? 1 : 0));
            float stageCrowdMult = GetStageCrowdMultiplier(currentStage);
            waveTotalUndead = std::clamp((int)std::lround((float)baseWave * stageCrowdMult * waveDc.spawnCountMult), 2, 120);
        }

        // Exact deterministic quota for 5,000 HP / 2,000 Armor Juggernauts (3 in Act 2, 10 in Act 3, 25 in Act 4)
        int prevCum = (totalWaves > 0) ? (((wave - 1) * stageHeavyArmorQuota) / totalWaves) : 0;
        int nextCum = (totalWaves > 0) ? ((wave * stageHeavyArmorQuota) / totalWaves) : 0;
        waveHeavyPending = std::max(0, nextCum - prevCum);
        waveTotalUndead = std::max(waveTotalUndead, waveHeavyPending);
    }

    static UnitType pickExtraUndeadForStage(int stageFloor, bool eliteOnly = false) {
        std::vector<UnitType> pool;
        const auto& specs = GetExtraUndeadSpecs();
        pool.reserve(specs.size());
        for (const auto& sp : specs) {
            if (sp.isArmoredJuggernaut || sp.isBossUnit) continue; // Bosses & Juggernauts spawn deterministically
            if (eliteOnly && !sp.isElite) continue;
            if (sp.minStage <= stageFloor) {
                pool.push_back(sp.type);
            }
        }
        if (pool.empty()) {
            for (const auto& sp : specs) {
                if (!sp.isArmoredJuggernaut && !sp.isBossUnit && sp.isElite) pool.push_back(sp.type);
            }
        }
        if (pool.empty()) return UnitType::ZombieStandard;
        return pool[rand() % pool.size()];
    }

    static UnitType pickHypnoUndeadForStage(int stageFloor) {
        std::vector<UnitType> pool;
        const auto& specs = GetExtraUndeadSpecs();
        pool.reserve(55);
        for (const auto& sp : specs) {
            if (IsHypnoUndeadType(sp.type) && sp.minStage <= stageFloor) {
                pool.push_back(sp.type);
            }
        }
        if (pool.empty()) return UnitType::UndeadHypno01;
        return pool[rand() % pool.size()];
    }

    static UnitType pickAct6PlusUndeadForStage(int stageFloor) {
        std::vector<UnitType> pool;
        const auto& specs = GetExtraUndeadSpecs();
        pool.reserve(45);
        for (const auto& sp : specs) {
            if (IsAct6PlusUndeadType(sp.type) && sp.minStage <= stageFloor) {
                pool.push_back(sp.type);
            }
        }
        if (pool.empty()) {
            return UnitType::UndeadAct6_01;
        }
        return pool[rand() % pool.size()];
    }

    static UnitType pickExtraVampireForStage(int stageFloor) {
        std::vector<UnitType> pool;
        const auto& specs = GetExtraVampireSpecs();
        pool.reserve(specs.size());
        for (const auto& vp : specs) {
            if (vp.minStage <= stageFloor) {
                pool.push_back(vp.type);
            }
        }
        if (pool.empty()) return UnitType::VampireThrall;
        return pool[rand() % pool.size()];
    }

    static UnitType pickHypnoVampireForStage(int stageFloor) {
        std::vector<UnitType> pool;
        const auto& specs = GetExtraVampireSpecs();
        pool.reserve(70);
        for (const auto& vp : specs) {
            if (IsHypnoVampireType(vp.type) && vp.minStage <= stageFloor) {
                pool.push_back(vp.type);
            }
        }
        if (pool.empty()) return UnitType::VampireHypno01;
        return pool[rand() % pool.size()];
    }

    int countLivingHostilesOfType(UnitType t) const {
        int cnt = 0;
        for (const auto& z : zombies) {
            if (z && !z->isDead && !z->isDespawned && z->type == t) cnt++;
        }
        return cnt;
    }

    UnitType pickFolkloreJiangshiForStage() const {
        std::vector<UnitType> avail;
        for (int i = 0; i < 9; i++) {
            UnitType jt = static_cast<UnitType>(static_cast<int>(UnitType::UndeadWuWeakestJiangshi) + i);
            if (countLivingHostilesOfType(jt) < GetJiangshiMaxAliveCap(jt)) {
                avail.push_back(jt);
            }
        }
        if (avail.empty()) return pickAct6PlusUndeadForStage(currentStage);
        return avail[rand() % avail.size()];
    }

    static UnitType pickTankierHostileForDifficulty(int actNum, int stageNum, int diffTier) {
        if (actNum >= 5) {
            if (diffTier >= 3 && (rand() % 100) < 45) {
                std::vector<UnitType> heavyVamps;
                for (const auto& vp : GetExtraVampireSpecs()) {
                    if (vp.minStage <= stageNum && (vp.archetype == 3 || vp.archetype == 4 || vp.archetype == 5)) {
                        heavyVamps.push_back(vp.type);
                    }
                }
                if (!heavyVamps.empty()) return heavyVamps[rand() % heavyVamps.size()];
            }
            static const UnitType kTankVamps[4] = {
                UnitType::VampireBloodBulwark,
                UnitType::VampireAbyssResist,
                UnitType::VampireNightmare,
                UnitType::VampireRebornCount
            };
            return kTankVamps[rand() % ((diffTier >= 2) ? 4 : 3)];
        }
        if (actNum >= 2) {
            static const UnitType kTankUndead[6] = {
                UnitType::ZombieTank,
                UnitType::UndeadDreadBastion,
                UnitType::UndeadIroncladColossus,
                UnitType::UndeadArmorWard,
                UnitType::UndeadDamageWard,
                UnitType::UndeadAbyssalBulwark
            };
            int poolN = (diffTier >= 3) ? 6 : ((diffTier >= 2) ? 4 : 3);
            return kTankUndead[rand() % poolN];
        }
        return (stageNum >= 4 && (diffTier >= 2 || (rand() % 100) < 60))
            ? UnitType::ZombieTank
            : UnitType::ZombieMounted;
    }

    void spawnNextWaveZombie() {
        float lane = (float)((rand() % 9) - 4) * 44.0f + (float)(rand() % 20 - 10);
        UnitType t = UnitType::ZombieStandard;
        int actNum = GetStageAct(currentStage);
        int subStage = GetStageInAct(currentStage);

        // Guaranteed Heavy-Armored Juggernaut quota (5,000 HP / 2,000 Armor: 3 in Act 2, 10 in Act 3, 25 in Act 4)
        if (waveHeavyPending > 0) {
            static const UnitType kHeavyJugs[3] = {
                UnitType::UndeadIroncladColossus,
                UnitType::UndeadDreadBastion,
                UnitType::UndeadAbyssalBulwark
            };
            t = kHeavyJugs[stageHeavyArmorSpawned % 3];
            waveHeavyPending--;
            stageHeavyArmorSpawned++;
            spawnZombie(t, lane);
            return;
        }

        if (isFarmDomainMode) {
            // Spawn diverse variants across Acts 4 to 12 (Hypno Undead, Act 5 Vampires, Act 6-7 Jiangshis & Undead, Act 8-12 Specialists & Elites!)
            int virtualStage4To12 = std::clamp(61 + activeFarmTier * 18, 61, 240);
            int roll = rand() % 100;
            if (roll < 16) {
                t = drawNextAct4Undead(); // Act 4 Elite Sanctum Undead
            } else if (roll < 30) {
                t = pickHypnoUndeadForStage(virtualStage4To12); // Act 4-12 Hypnosis Undead
            } else if (roll < 44) {
                t = pickExtraVampireForStage(virtualStage4To12); // Act 5-12 Vampire Elites
            } else if (roll < 56) {
                t = pickHypnoVampireForStage(virtualStage4To12); // Act 5-12 Hypnosis Vampires
            } else if (roll < 68) {
                t = pickFolkloreJiangshiForStage(); // Act 6-7 Wu Village Jiangshis
            } else if (roll < 82) {
                t = pickAct6PlusUndeadForStage(virtualStage4To12); // Act 6-12 Imperial Undead
            } else {
                // 12 Tactical Specialists (Undead + Vampire Healer/Buffer/Armor/Evasion/Resist/Revive)
                static const UnitType kTactSpecs[12] = {
                    UnitType::UndeadHealer, UnitType::UndeadWarBuff, UnitType::UndeadArmorWard,
                    UnitType::UndeadPhantomEvade, UnitType::UndeadDamageWard, UnitType::UndeadRebornWight,
                    UnitType::VampireHealer, UnitType::VampireFrenzyBuff, UnitType::VampireBloodBulwark,
                    UnitType::VampireMistEvade, UnitType::VampireAbyssResist, UnitType::VampireRebornCount
                };
                t = kTactSpecs[rand() % 12];
            }
            spawnZombie(t, lane);
            return;
        }

        int diffTier = getDifficultyTier();
        if (diffTier >= 1) {
            int tankierChance = (diffTier == 1) ? 25 : ((diffTier == 2) ? 45 : ((diffTier == 3) ? 65 : 80));
            if ((rand() % 100) < tankierChance) {
                t = pickTankierHostileForDifficulty(actNum, currentStage, diffTier);
                spawnZombie(t, lane);
                return;
            }
        }

        if (actNum >= 5) {
            // Act V-XII: Vampire Dominion + 70 Hypnosis Vampires + 55 Hypnosis Undead + 45 Act 6+ Undead + 9 Wu Village Jiangshis
            int r = rand() % 100;
            if ((actNum == 6 || actNum == 7) && r < 20) {
                t = pickFolkloreJiangshiForStage();
            } else if (actNum >= 6 && r < 38) {
                t = (rand() % 100 < 62) ? pickAct6PlusUndeadForStage(currentStage) : pickHypnoUndeadForStage(currentStage);
            } else if (r < 52) {
                t = pickHypnoVampireForStage(currentStage);
            } else if (r < 64) {
                t = pickHypnoUndeadForStage(currentStage);
            } else if (actNum >= 6 && r < 70) {
                t = UnitType::UndeadHeadlessHorseman;
            } else if (actNum == 5 && r < 8) {
                t = UnitType::UndeadHeadlessHorseman;
            } else if ((rand() % 100) < 88) {
                t = pickExtraVampireForStage(currentStage);
            } else if (subStage >= 8 || actNum >= 6) {
                if (r < 36) t = UnitType::VampireBloodMage;
                else if (r < 64) t = UnitType::VampireNightmare;
                else if (r < 82) t = UnitType::VampireCrossbow;
                else if (r < 93) t = UnitType::VampireBatStalker;
                else t = UnitType::VampireThrall;
            } else {
                if (r < 26) t = UnitType::VampireBloodMage;
                else if (r < 50) t = UnitType::VampireNightmare;
                else if (r < 72) t = UnitType::VampireCrossbow;
                else if (r < 88) t = UnitType::VampireBatStalker;
                else t = UnitType::VampireThrall;
            }
        } else if (actNum == 4) {
            // Act IV (4-1..4-20): All field Undead types + Hypnosis Undead rotate via shuffled deck!
            t = (rand() % 100 < 22) ? pickHypnoUndeadForStage(currentStage) : drawNextAct4Undead();
        } else if (actNum >= 2) {
            // Act II-III (Stages 2-1 onward): ALL spawning Undead are Elite & High-Speed + early Hypno Undead in Act III+!
            int r = rand() % 100;
            if (r < 8) {
                t = UnitType::UndeadHeadlessHorseman;
            } else if (currentStage >= 50 && r < 24) {
                t = pickHypnoUndeadForStage(currentStage);
            } else if (r < 90) {
                t = pickExtraUndeadForStage(currentStage, true); // Strictly Elite pool
            } else {
                t = UnitType::ZombieSprint; // Promoted to Elite + high speed via promoteAct2EliteAndSpeed
            }
        } else if (currentStage >= 11) {
            // Act 1-11..1-20: Stage 1-10 cleared -> 15 Elite Undead variants join the pool!
            int r = rand() % 100;
            if (r < 72) {
                t = (currentStage >= 12 && r < 10) ? UnitType::UndeadHeadlessHorseman : pickExtraUndeadForStage(currentStage, false);
            } else if (r < 79) t = UnitType::Necromancer;
            else if (r < 86) t = UnitType::ZombieMounted;
            else if (r < 92) t = UnitType::ZombieTank;
            else if (r < 96) t = UnitType::ZombieWarlock;
            else t = UnitType::ZombieSprint;
        } else {
            // Early Act I (1-1 to 1-10)
            if (currentStage >= 2 && (rand() % 100) < 52) {
                t = pickExtraUndeadForStage(currentStage, false);
            } else if (currentStage >= 6) {
                int r = rand() % 100;
                if (r < 20) t = UnitType::Necromancer;
                else if (r < 40) t = UnitType::ZombieMounted;
                else if (r < 65) t = UnitType::ZombieArcher;
                else t = UnitType::ZombieStandard;
            } else if (currentStage >= 4) {
                int r = rand() % 100;
                if (r < 30) t = UnitType::ZombieMounted;
                else if (r < 60) t = UnitType::ZombieArcher;
                else t = UnitType::ZombieStandard;
            } else if (currentStage >= 2) {
                t = (rand() % 100 < 40) ? UnitType::ZombieArcher : UnitType::ZombieStandard;
            } else {
                t = UnitType::ZombieStandard;
            }
        }

        spawnZombie(t, lane);
    }

    void spawnEndlessMiniBoss(int day) {
        int bossIndex = ((day / 5) - 1) % 5;
        static const UnitType kTypes[5] = {
            UnitType::MiniBossGraveTitan,
            UnitType::MiniBossAbyssalButcher,
            UnitType::MiniBossDreadRevenant,
            UnitType::MiniBossBlightBehemoth,
            UnitType::MiniBossNetherColossus
        };
        static const char* kNames[5] = {
            "GRAVE TITAN GOLEM",
            "ABYSSAL JUGGERNAUT BUTCHER",
            "DREAD REVENANT WARLORD",
            "BLIGHT BEHEMOTH ABOMINATION",
            "NETHER VOID COLOSSUS"
        };
        static const char* kDescs[5] = {
            "SEISMIC QUAKE STOMP (FORMATION DISRUPTOR)",
            "BULLDOZER CLEAVE CHARGE (FLANKS SHATTERED)",
            "BLADE TEMPEST & SHIELD BASH (RANKS COLLAPSED)",
            "CAUSTIC SLIME ERUPTION (NOXIOUS REPULSION)",
            "SINGULARITY CATACLYSM (CHAOTIC DISPERSAL)"
        };

        float laneZ = (float)(rand() % 40 - 20);
        float spawnX = getEnemySpawnX() - 10.0f;
        auto boss = std::make_unique<Unit>(kTypes[bossIndex], Vec3(spawnX, 0, laneZ), false);

        // Endless 1.75x^(day-1) exponential scaling + difficulty multipliers
        float mult = getEndlessStatMultiplier();
        boss->maxHp *= mult;
        boss->currentHp = boss->maxHp;
        boss->damage *= mult;
        boss->armor += (float)(day - 1) * 3.0f;
        applyDifficultyToHostile(boss.get());

        audio.playWarHorn();
        audio.playExplosion();
        spawnSparks(Vec3(spawnX, 15, laneZ), Color4(1.0f, 0.2f, 0.1f), 70);
        spawnSparks(Vec3(spawnX, 25, laneZ), Color4(0.85f, 0.15f, 0.95f), 55);

        addFloatingText("DAY " + std::to_string(day) + " CALAMITY: " + std::string(kNames[bossIndex]) + " HAS AWAKENED!", Vec3(CASTLE_WALL_X + 90.0f, 60.0f, 0.0f), Color4(1.0f, 0.2f, 0.2f));
        addFloatingText(kDescs[bossIndex], Vec3(CASTLE_WALL_X + 90.0f, 46.0f, 0.0f), Color4(1.0f, 0.85f, 0.2f));

        zombies.push_back(std::move(boss));
    }

    void launchArtillery(float targetX, float targetZ, const UpgradeManager* upgrades = nullptr) {
        ArtilleryShot shot;
        shot.startPos = Vec3(CASTLE_WALL_X + 15, 55, 0);
        shot.targetPos = Vec3(targetX, 0, targetZ);
        float dist = Vec3::distance(shot.startPos, shot.targetPos);
        // Realistic high-arc trebuchet flight duration
        shot.duration = std::clamp(1.25f + dist * 0.0032f, 1.3f, 2.1f);
        shot.peakY = 75.0f + dist * 0.18f;
        shot.progress = 0;
        // Heavy fortress artillery cannonball impact + wall level scaling
        int wallLv = upgrades ? upgrades->castleWallLevel : castleWallLevel;
        shot.damage = 850.0f + (float)wallLv * 35.0f;
        shot.aoeRadius = 105.0f;
        shot.isDetonated = false;
        artilleryShots.push_back(shot);

        audio.playExplosion();
        spawnSparks(shot.startPos, Color4(1, 0.5f, 0.1f), 20);
    }

    // Launch Realistic Ballistic Arrow, Magic Orb, Bomb, or Rock with Clear Real-World Physics
    void launchProjectile(ProjectileKind kind, const Vec3& from, const Vec3& to, float dmg, float aoe, bool isDefender, UnitType attacker, Color4 col, float armorPierce = 0.0f, float bossMult = 1.0f) {
        ActiveProjectile p;
        p.kind = kind;
        p.startPos = from;
        p.targetPos = to;
        p.progress = 0.0f;
        float dist = Vec3::distance(from, to);
        if (kind == ProjectileKind::Arrow) {
            // Realistic arrow velocity (~50-60 m/s: 0.75s - 1.45s flight time)
            p.duration = std::clamp(dist / 175.0f, 0.75f, 1.45f);
            p.peakY = 12.0f + dist * 0.07f;
        } else if (kind == ProjectileKind::MagicBolt) {
            // Realistic deliberate magic missile velocity
            p.duration = std::clamp(dist / 135.0f, 0.8f, 1.55f);
            p.peakY = 8.0f;
        } else if (kind == ProjectileKind::Bomb) {
            p.duration = std::clamp(1.0f + dist * 0.0028f, 1.1f, 1.85f);
            p.peakY = 55.0f + dist * 0.20f;
        } else if (kind == ProjectileKind::Rock) {
            p.duration = std::clamp(1.25f + dist * 0.0032f, 1.3f, 2.1f);
            p.peakY = 75.0f + dist * 0.18f;
        }
        p.damage = dmg;
        p.aoeRadius = aoe;
        p.isFromDefender = isDefender;
        p.attackerType = attacker;
        p.color = col;
        p.armorPierceRatio = armorPierce;
        p.bossMultiplier = bossMult;
        p.isFinished = false;
        activeProjectiles.push_back(p);
    }

    // Horn horde wave: ONLY on stage 1-2 and above, 3x dense legion swarm
    void triggerBugleHornHorde() {
        if (currentStage < 2) return; // Stage 1-1 never has war horn

        audio.playWarHorn();
        isHugeWaveTriggered = true;

        float lanes[9] = { -200.0f, -150.0f, -100.0f, -50.0f, 0.0f, 50.0f, 100.0f, 150.0f, 200.0f };
        // Tripled undead swarm size (18 to 27 zombies per horn charge across 9 lanes!)
        int baseCount = (currentStage == 2) ? 6 : ((currentStage == 3) ? 7 : 9);
        int count = baseCount * 3;

        for (int i = 0; i < count; i++) {
            float laneZ = std::clamp(lanes[i % 9] + (float)(rand() % 20 - 10), getFieldMinZ() + 20.0f, getFieldMaxZ() - 20.0f);
            float spawnX = getEnemySpawnX() - (float)((i / 3) * 14) - (float)(rand() % 12);
            spawnX = std::min(spawnX, getFieldMaxX() - 22.0f);

            UnitType zType = (GetStageAct(currentStage) == 4)
                ? drawNextAct4Undead()
                : ((currentStage >= 21) ? pickExtraUndeadForStage(currentStage, true) : UnitType::ZombieStandard);
            if (currentStage < 21) {
                if (currentStage >= 11 && (i % 3 == 0)) zType = pickExtraUndeadForStage(currentStage, false);
                else if (currentStage >= 4 && (i % 8 == 5)) zType = UnitType::Necromancer;
                else if (currentStage >= 5 && (i % 5 == 0)) zType = UnitType::ZombieWarlock;
                else if (currentStage >= 4 && (i % 4 == 1)) zType = UnitType::ZombieMounted;
                else if (currentStage >= 3 && (i % 3 == 2)) zType = UnitType::ZombieArcher;
            }

            auto z = std::make_unique<Unit>(zType, Vec3(spawnX, 0, laneZ), false);
            float stageScale = 1.0f + (float)(currentStage - 1) * 0.08f;
            z->maxHp *= stageScale;
            z->currentHp = z->maxHp;
            applyDifficultyToHostile(z.get());
            promoteAct2EliteAndSpeed(z.get());
            zombies.push_back(std::move(z));
        }

        addFloatingText("3X UNDEAD SWARM! WAR HORN SOUNDS!", Vec3(CASTLE_WALL_X + 60, 40, 0), Color4(1, 0.2f, 0.2f));
    }


    void triggerQueenSummonWave() {
        if (!queenUnitPtr || queenUnitPtr->isDead) return;
        queenUnitPtr->attackSwingTimer = 0.8f; // Visual casting mudra pose!
        audio.playExplosion();
        spawnSparks(queenUnitPtr->pos + Vec3(0, 12, 0), Color4(0.95f, 0.15f, 0.25f), 45);
        addFloatingText("RITUAL SUMMON: 3X DAMAGE ELITE MUTANTS!", queenUnitPtr->pos + Vec3(0, 24, 0), Color4(1.0f, 0.25f, 0.25f));

        // Rebalanced Stage 1-5 Elite Cohort:
        // Same high HP as before, but 3x attack damage! Smaller quantity (3 elite champions).
        // Reduced damage taken when eating explosive powder kegs (hasBlastResistance = true).
        // 1. Bulwark Titan (HP 2000, 3x DMG = 300)
        auto titan = std::make_unique<Unit>(UnitType::ZombieTank, queenUnitPtr->pos + Vec3(-35.0f, 0, 0.0f), false);
        titan->damage = 300.0f;
        titan->hasBlastResistance = true;
        applyDifficultyToHostile(titan.get());
        zombies.push_back(std::move(titan));

        // 2. Phantom Sprinter (HP 400, 3x DMG = 270)
        auto sprinter = std::make_unique<Unit>(UnitType::ZombieSprint, queenUnitPtr->pos + Vec3(-22.0f, 0, -35.0f), false);
        sprinter->damage = 270.0f;
        sprinter->hasBlastResistance = true;
        applyDifficultyToHostile(sprinter.get());
        zombies.push_back(std::move(sprinter));

        // 3. Cursed Bone Sniper (HP 500, 3x DMG = 300)
        auto sniper = std::make_unique<Unit>(UnitType::ZombieSniper, queenUnitPtr->pos + Vec3(-15.0f, 0, 35.0f), false);
        sniper->damage = 300.0f;
        sniper->hasBlastResistance = true;
        applyDifficultyToHostile(sniper.get());
        zombies.push_back(std::move(sniper));
    }

    // Stage 1-10 Stationary Mini-Boss & Act Finale 5-Phase Transitions
    void triggerBossPhaseTransition(int newPhase) {
        if (isBossInPhaseTransition) return;
        isBossInPhaseTransition = true;
        int tier = getDifficultyTier();
        static const float kNovaChargeSecs[5] = { 7.0f, 6.2f, 5.4f, 4.5f, 3.6f };
        bossTransitionDuration = kNovaChargeSecs[std::clamp(tier, 0, 4)];
        bossTransitionTimer = bossTransitionDuration;
        bossPendingPhase = newPhase;

        if (bossUnitPtr) {
            bossUnitPtr->isInvulnerable = true;
            audio.playWarHorn();
            audio.playExplosion();
            int bv = bossUnitPtr->bossVariant;
            Color4 sparkCol = (bv == 1) ? Color4(0.3f, 0.9f, 1.0f)
                            : (bv == 2) ? Color4(1.0f, 0.78f, 0.22f)
                            : (bv >= 3) ? Color4(1.0f, 0.14f, 0.22f)
                                        : Color4(0.85f, 0.2f, 1.0f);
            spawnSparks(bossUnitPtr->pos + Vec3(0, 18, 0), sparkCol, 70);
            std::string bTitle = (bv == 1) ? "PRIMORDIAL LICH VAELGOR"
                               : (bv == 2) ? "EMPRESS XUAN YU"
                               : (bv == 4) ? "SUPREME VAMPIRE EMPEROR VLADRIK"
                               : (bv == 3) ? "LORD VLADRIK"
                                           : "OVERLORD MALAKOR";
            int dispSec = (int)std::ceil(bossTransitionDuration);
            addFloatingText(bTitle + " ASCENDING TO PHASE " + std::to_string(newPhase) + "! INVULNERABLE (" + std::to_string(dispSec) + "s)!", bossUnitPtr->pos + Vec3(0, 48, 0), Color4(1.0f, 0.85f, 0.2f));
            std::string warnMsg = (bv == 1) ? "WARNING: GLACIAL CATACLYSM NOVA CHARGING (60u)! RETREAT!"
                                : (bv == 2) ? "WARNING: CELESTIAL TAIJI QI NOVA CHARGING (60u)! RETREAT!"
                                : (bv >= 3) ? "WARNING: CRIMSON BLOOD NOVA CHARGING (60u)! RETREAT!"
                                            : "WARNING: APOCALYPTIC VOID NOVA CHARGING (60u)! RETREAT!";
            addFloatingText(warnMsg, bossUnitPtr->pos + Vec3(0, 32, 0), Color4(1.0f, 0.25f, 0.25f));
        }
    }

    // Supreme Vampire Emperor (Stage 12-20, bossVariant == 4) Signature Powers:
    // 1) Nerfs player defenders' attack damage & attack/move speed
    // 2) Buffs all allied Undead/Vampires with +3,500 HP, multi-thousand HP floor, +30% DMG, +90 Armor, +20% Speed
    // 3) Summons Calamity Bosses & Overlord Projections alongside multi-thousand-HP minions
    void applySupremeEmperorNerfAndBuff() {
        if (!bossUnitPtr || bossUnitPtr->isDead) return;
        int nerfedCount = 0;
        for (auto& def : defenders) {
            if (def->isDead || def->type == UnitType::ExplosiveBarrel) continue;
            def->damage = std::max(18.0f, def->damage * 0.72f);
            def->isBuffedByBanner = false;
            def->slowTimer = std::max(def->slowTimer, 5.0f);
            def->slowRatio = 0.50f;
            def->attackTimer += 0.9f;
            spawnSparks(def->pos + Vec3(0, 10, 0), Color4(0.95f, 0.12f, 0.28f), 10);
            nerfedCount++;
        }
        int buffedCount = 0;
        for (auto& z : zombies) {
            if (z->isDead || z.get() == bossUnitPtr) continue;
            z->maxHp = std::max(z->maxHp, 5500.0f + (float)bossPhase * 1500.0f);
            z->currentHp = std::min(z->maxHp, z->currentHp + 3500.0f);
            z->damage *= 1.30f;
            z->armor = std::min(800.0f, z->armor + 90.0f);
            z->moveSpeed = std::min(55.0f, z->moveSpeed * 1.20f);
            spawnSparks(z->pos + Vec3(0, 12, 0), Color4(1.0f, 0.25f, 0.35f), 12);
            buffedCount++;
        }
        if (nerfedCount > 0) {
            addFloatingText("EMPEROR ECLIPSE NERF! (-28% DMG & -50% SPD TO " + std::to_string(nerfedCount) + " DEFENDERS)",
                            Vec3(CASTLE_WALL_X + 120.0f, 62.0f, -20.0f), Color4(1.0f, 0.22f, 0.38f));
        }
        if (buffedCount > 0) {
            addFloatingText("SUPREME BLOOD PACT BUFF! (+3,500 HP & +30% DMG TO " + std::to_string(buffedCount) + " UNDEAD)",
                            bossUnitPtr->pos + Vec3(-40.0f, 64.0f, 20.0f), Color4(0.95f, 0.15f, 0.25f));
        }
    }

    void summonSupremeEmperorBossCohort() {
        if (!bossUnitPtr || bossUnitPtr->isDead) return;
        const auto& nonQueenPool = GetAllNonQueenUndeadBossPool(); // All 41 Undead Bosses strictly excluding ZombieQueen
        if (nonQueenPool.empty()) return;
        static int s_bossCohortCursor = 0;
        int cohortCount = 2; // Summons rotating wave cohorts from ALL 41 non-Queen Undead Bosses across Stage 12-20 phases
        std::string lastTitle = "UNDEAD BOSS";
        for (int c = 0; c < cohortCount; c++) {
            size_t idx = (size_t)((s_bossCohortCursor + rand() % (int)nonQueenPool.size()) % (int)nonQueenPool.size());
            s_bossCohortCursor = (s_bossCohortCursor + 1) % (int)nonQueenPool.size();
            UnitType bt = nonQueenPool[idx];
            if (bt == UnitType::ZombieQueen) continue; // Defensive guard: never summon Queen
            std::string bName = "NECROPOLIS OVERLORD";
            if (const ExtraUndeadSpec* sp = GetExtraUndeadSpec(bt)) {
                bName = sp->name;
            } else if (bt == UnitType::OverlordBoss) {
                bName = "DREAD OVERLORD MALAKOR";
            } else if (bt == UnitType::MiniBossGraveTitan) {
                bName = "IMPERIAL GRAVE TITAN";
            } else if (bt == UnitType::MiniBossAbyssalButcher) {
                bName = "IMPERIAL ABYSSAL BUTCHER";
            } else if (bt == UnitType::MiniBossDreadRevenant) {
                bName = "IMPERIAL DREAD REVENANT";
            } else if (bt == UnitType::MiniBossBlightBehemoth) {
                bName = "IMPERIAL BLIGHT BEHEMOTH";
            } else if (bt == UnitType::MiniBossNetherColossus) {
                bName = "IMPERIAL NETHER COLOSSUS";
            }
            lastTitle = bName;
            spawnCampaignMiniBoss(bt, bName, currentWave);
            if (!zombies.empty() && zombies.back()) {
                Unit* mb = zombies.back().get();
                mb->maxHp = std::max(mb->maxHp, 38000.0f + (float)bossPhase * 14000.0f);
                mb->currentHp = mb->maxHp;
                mb->damage *= 1.45f;
            }
        }
        addFloatingText("VLADRIK XII SUMMONS UNDEAD BOSS COHORT: " + lastTitle + "!",
                        bossUnitPtr->pos + Vec3(-40.0f, 70.0f, 0.0f), Color4(0.96f, 0.25f, 0.85f));
    }

    void finalizeBossPhaseTransition() {
        if (!bossUnitPtr || bossUnitPtr->isDead) {
            isBossInPhaseTransition = false;
            return;
        }
        isBossInPhaseTransition = false;
        bossPhase = bossPendingPhase;
        bossUnitPtr->bossPhase = bossPhase;
        bossUnitPtr->isInvulnerable = false;
        int bv = bossUnitPtr->bossVariant;
        bool isFrost = (bv == 1);
        int tier = getDifficultyTier();

        audio.playExplosion();
        audio.playWarHorn();
        if (bossUnitPtr->type == UnitType::VampireLordBoss && bossPhase == 3) {
            audio.playVladVoicePhase2();
        }
        Color4 dischargeCol = isFrost ? Color4(0.25f, 0.85f, 1.0f)
                            : (bv == 2 ? Color4(1.0f, 0.78f, 0.22f) : Color4(1.0f, 0.15f, 0.2f));
        spawnSparks(bossUnitPtr->pos + Vec3(0, 14, 0), dischargeCol, 130);
        addFloatingText(isFrost ? "ABSOLUTE ZERO NOVA DISCHARGED!"
                        : (bv == 2 ? "CELESTIAL TAIJI NOVA DISCHARGED!"
                        : (bv == 3 ? "CRIMSON BLOOD NOVA DISCHARGED!" : "LETHAL APOCALYPTIC NOVA DISCHARGED!")),
                        bossUnitPtr->pos + Vec3(0, 45, 0), Color4(1.0f, 0.2f, 0.2f));

        // Shockwave damages all defenders within BOSS_NOVA_RADIUS (60u visible ground ring!)
        int novaKills = 0;
        for (auto& def : defenders) {
            if (def->isDead) continue;
            float dist = Vec3::distance(def->pos, bossUnitPtr->pos);
            if (dist <= BOSS_NOVA_RADIUS) {
                if (def->type == UnitType::Assassin) {
                    def->isShadowDodging = true;
                    def->shadowDodgeTimer = 1.5f;
                    def->pos.x = std::max(CITY_MIN_X + 12.0f, def->pos.x - 38.0f);
                    enforceDryLandPosition(def.get(), -1.0f);
                    spawnSparks(def->pos, Color4(0.2f, 0.95f, 1.0f), 35);
                    addFloatingText("ASSASSIN SHADOW EVASION! DODGED LETHAL NOVA!", def->pos + Vec3(0, 24, 0), Color4(0.25f, 1.0f, 0.9f));
                    def->damage += 75.0f;
                    def->attackSpeed = std::max(1.2f, def->attackSpeed - 0.4f);
                } else {
                    def->takeDamage(999999.0f);
                    novaKills++;
                    spawnSparks(def->pos, Color4(1.0f, 0.2f, 0.2f), 25);
                    addFloatingText("-999,999 [LETHAL OBLITERATION]", def->pos + Vec3(0, 20, 0), Color4(1.0f, 0.15f, 0.15f));
                }
            }
        }
        if (novaKills > 0 && tier >= 4) {
            float drainHeal = bossUnitPtr->maxHp * std::min(0.025f, 0.006f * (float)novaKills);
            bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + drainHeal);
            addFloatingText("ULTIMATE SOUL HARVEST (+" + formatCurrency((int)drainHeal) + " HP)!", bossUnitPtr->pos + Vec3(0, 62, 0), Color4(0.86f, 0.28f, 1.0f));
        }

        // Spawn Phase Minions & Boss combat style transition per Boss Variant
        UnitType eliteA = UnitType::ZombieStandard;
        UnitType eliteB = UnitType::ZombieSniper;
        UnitType tankType = UnitType::ZombieTank;
        UnitType cavType = UnitType::ZombieMounted;
        UnitType casterType = UnitType::Necromancer;
        if (bv >= 3) {
            eliteA = UnitType::VampireThrall;
            eliteB = UnitType::VampireCrossbow;
            tankType = UnitType::VampireNightmare;
            cavType = UnitType::VampireBatStalker;
            casterType = UnitType::VampireBloodMage;
        }
        if (bv == 4) {
            // Stage 12-20 Supreme Vampire Emperor: Summons Calamity Bosses & casts Nerf/Buff on every Phase transition!
            summonSupremeEmperorBossCohort();
            if (bossPhase >= 3) {
                summonSupremeEmperorBossCohort();
            }
            applySupremeEmperorNerfAndBuff();
        }

        if (bossPhase == 2) {
            for (int i = -1; i <= 1; ++i) {
                spawnZombie(isFrost ? UnitType::ZombieWarlock : eliteA, (float)i * 45.0f);
            }
            if (tier >= 2) {
                spawnZombie(tankType, 0.0f);
            }
            bossUnitPtr->attackSpeed = std::max(1.4f, 2.3f - 0.15f * (float)tier);
        } else if (bossPhase == 3) {
            spawnZombie(eliteB, -45.0f);
            spawnZombie(eliteB, 45.0f);
            spawnZombie(tankType, 0.0f);
            if (tier >= 3) {
                spawnZombie(casterType, -65.0f);
                spawnZombie(casterType, 65.0f);
            }
            if (tier >= 4 && !bossUltimateGuardSpawned) {
                bossUltimateGuardSpawned = true;
                UnitType guardType = (bv >= 3) ? UnitType::MiniBossNetherColossus
                                   : (bv == 2 ? UnitType::MiniBossDreadRevenant : UnitType::MiniBossGraveTitan);
                spawnCampaignMiniBoss(guardType, "ULTIMATE SOVEREIGN GUARD", currentWave);
            }
            bossUnitPtr->attackSpeed = std::max(1.25f, 2.0f - 0.14f * (float)tier);
            addFloatingText(bv >= 3 ? "PHASE 3: CRIMSON BLOOD RAIN UNLOCKED!"
                            : (bv == 2 ? "PHASE 3: CELESTIAL TALISMAN METEOR STORM!"
                            : (isFrost ? "PHASE 3: GLACIAL METEOR SHOWER UNLOCKED!" : "PHASE 3: ABYSSAL METEOR BARRAGE UNLOCKED!")),
                            bossUnitPtr->pos + Vec3(0, 52, 0), Color4(1.0f, 0.55f, 0.2f));
        } else if (bossPhase == 4) {
            spawnZombie(cavType, -45.0f);
            spawnZombie(cavType, 45.0f);
            spawnZombie(casterType, 0.0f);
            if (tier >= 3) spawnZombie(tankType, 0.0f);
            bossSelfHealTimer = 0.0f;
            addFloatingText("PHASE 4: SOVEREIGN REGENERATION ACTIVE!", bossUnitPtr->pos + Vec3(0, 52, 0), Color4(0.2f, 1.0f, 0.4f));
        } else if (bossPhase == 5) {
            spawnZombie(tankType, -35.0f);
            spawnZombie(tankType, 35.0f);
            spawnZombie((bv >= 3) ? UnitType::VampireBatStalker : UnitType::ZombieSprint, -55.0f);
            spawnZombie((bv >= 3) ? UnitType::VampireBatStalker : UnitType::ZombieSprint, 55.0f);
            if (tier >= 3) {
                spawnZombie(casterType, -25.0f);
                spawnZombie(casterType, 25.0f);
            }
            bossUnitPtr->attackSpeed = std::max(0.95f, 1.45f - 0.10f * (float)tier);
            addFloatingText("PHASE 5: ENRAGED APOCALYPTIC CATACLYSM!", bossUnitPtr->pos + Vec3(0, 52, 0), Color4(1.0f, 0.2f, 0.2f));
        }
    }

    void spawnBossMeteorBarrage() {
        if (!bossUnitPtr || bossUnitPtr->isDead || isBossInPhaseTransition) return;
        std::vector<Vec3> targets;
        for (const auto& def : defenders) {
            if (!def->isDead && !def->isFlying && def->pos.x > CASTLE_WALL_X + 20.0f) {
                targets.push_back(def->pos);
            }
        }
        if (targets.empty()) return;

        int tier = getDifficultyTier();
        const DifficultyConfig& dc = getDifficultyConfig();
        int bv = bossUnitPtr->bossVariant;
        bool isFrost = (bv == 1);
        int extraMeteors = (tier >= 4) ? 2 : ((tier >= 3) ? 1 : 0);
        int count = std::min((int)targets.size(), std::max(1, 1 + bossPhase - 2) + extraMeteors);
        bossUnitPtr->attackSwingTimer = 0.7f;
        audio.playWarHorn();
        Color4 warnCol = isFrost ? Color4(0.28f, 0.85f, 1.0f)
                       : (bv == 2 ? Color4(1.0f, 0.78f, 0.18f) : Color4(0.95f, 0.14f, 0.22f));
        addFloatingText(bv == 3 ? "CRIMSON BLOOD METEORS! EVADE!"
                        : (bv == 2 ? "CELESTIAL TALISMAN STRIKES! EVADE!"
                        : (isFrost ? "INCOMING GLACIAL SHARDS! DODGE!" : "INCOMING ABYSSAL METEORS! DODGE!")),
                        bossUnitPtr->pos + Vec3(0, 44, 0), warnCol);
        float baseWarnDmg = (bv >= 2) ? 235.0f : (isFrost ? 210.0f : 155.0f);
        for (int i = 0; i < count; ++i) {
            Vec3 pick = targets[rand() % targets.size()];
            GroundMeteorWarning warn;
            warn.pos = Vec3(pick.x + (float)(rand() % 18 - 9), 0.0f, pick.z + (float)(rand() % 18 - 9));
            warn.radius = (isFrost ? 42.0f : 38.0f) + (float)tier * 3.0f;
            warn.timer = 0.0f;
            warn.duration = std::max(0.95f, 1.6f * dc.bossWindupMult);
            warn.damage = baseWarnDmg * (1.0f + 0.55f * (float)tier);
            warn.isFrost = isFrost;
            warn.color = warnCol;
            meteorWarnings.push_back(warn);
        }
    }

    void triggerBossPeriodicSummon() {
        if (!bossUnitPtr || bossUnitPtr->isDead) return;
        int tier = getDifficultyTier();
        int bv = bossUnitPtr->bossVariant;
        int spawnCount = (bv == 4) ? 3 : ((tier >= 2) ? 2 : 1);
        for (int i = 0; i < spawnCount; i++) {
            float laneZ = (float)(rand() % 5 - 2) * 45.0f;
            if (bv >= 3) {
                UnitType vt = (bv == 4 && i == 0) ? UnitType::VampireBloodMage
                            : ((tier >= 3 && i == 1) ? UnitType::VampireNightmare
                            : ((rand() % 2 == 0) ? UnitType::VampireBatStalker : UnitType::VampireThrall));
                spawnZombie(vt, laneZ);
                if (bv == 4 && !zombies.empty() && zombies.back()) {
                    // Supreme Vampire Emperor summons minions with thousands of HP (6,500 - 14,000+ HP)!
                    Unit* sm = zombies.back().get();
                    sm->maxHp = std::max(sm->maxHp, 6500.0f + (float)bossPhase * 1800.0f);
                    sm->currentHp = sm->maxHp;
                    sm->damage *= 1.45f;
                }
            } else if (bv == 2) {
                UnitType et = (tier >= 3 && i == 1) ? UnitType::ZombieTank
                            : ((rand() % 2 == 0) ? UnitType::ZombieMounted : UnitType::ZombieSprint);
                spawnZombie(et, laneZ);
            } else if (bv == 1 && (rand() % 2 == 0)) {
                spawnZombie((tier >= 3 && i == 1) ? UnitType::Necromancer : UnitType::ZombieWarlock, laneZ);
            } else {
                spawnZombie((tier >= 3 && i == 1) ? UnitType::ZombieMounted : UnitType::ZombieStandard, laneZ);
            }
        }
        if (bv == 4) {
            // Supreme Vampire Emperor periodically nerfs defenders, buffs allies, and has a 45% chance to summon a Boss!
            applySupremeEmperorNerfAndBuff();
            if ((rand() % 100) < 45) {
                summonSupremeEmperorBossCohort();
            }
        }
    }

    // Stage 12-20 Supreme Vampire Emperor Nasty Disruption Kit:
    // kind 0: Vampiric Blood Soul Tether (drains 4 defenders 8% MaxHP + 260 dmg, nerfed heal)
    // kind 1: Blood Healing Curse + Skill Seal (-75% Healing Received 7.5s, +1.6s Attack Delay, Strip Banner & Slow 55%)
    // kind 2: Sanguine Mirror Cocoon (4.0s Shield: -45% DMG taken, reflects 35% non-Wu damage, +3k/s regen)
    // kind 3: Bat-Swarm Backline Flank Ambush (4 Bat Stalkers + 2 Blood Mages dropped behind/flanking!)
    void triggerSupremeEmperorSpecialAttack(int kind) {
        if (!bossUnitPtr || bossUnitPtr->isDead || bossUnitPtr->bossVariant != 4) return;
        bossUnitPtr->attackSwingTimer = 0.75f;
        audio.playWarHorn();
        if (kind == 0) {
            std::vector<Unit*> pool;
            for (auto& def : defenders) {
                if (!def->isDead && def->type != UnitType::ExplosiveBarrel) pool.push_back(def.get());
            }
            if (pool.empty()) return;
            std::sort(pool.begin(), pool.end(), [](Unit* a, Unit* b) { return a->maxHp > b->maxHp; });
            int take = std::min(4, (int)pool.size());
            float totalLeeched = 0.0f;
            for (int i = 0; i < take; i++) {
                Unit* u = pool[i];
                float d = 260.0f + u->maxHp * 0.08f;
                float before = u->currentHp;
                u->takeDamage(d);
                float dealt = std::max(0.0f, before - u->currentHp);
                totalLeeched += dealt;
                spawnSparks(u->pos + Vec3(0, 14, 0), Color4(0.98f, 0.10f, 0.22f), 16);
            }
            float empHeal = std::min(bossUnitPtr->maxHp * 0.01f, totalLeeched * 0.85f + 4500.0f);
            bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + empHeal);
            spawnSparks(bossUnitPtr->pos + Vec3(0, 22, 0), Color4(1.0f, 0.16f, 0.28f), 32);
            addFloatingText("BLOOD SOUL TETHER! EMPEROR LEECHED +" + formatCurrency((int)empHeal) + " HP!",
                            bossUnitPtr->pos + Vec3(-40.0f, 58.0f, 0.0f), Color4(1.0f, 0.18f, 0.30f));
        } else if (kind == 1) {
            int cursed = 0;
            for (auto& def : defenders) {
                if (def->isDead || def->type == UnitType::ExplosiveBarrel) continue;
                def->vampHealCurseTimer = std::max(def->vampHealCurseTimer, 7.5f);
                def->attackTimer += 1.6f;
                def->abilityTimer *= 0.20f;
                def->isBuffedByBanner = false;
                def->slowTimer = std::max(def->slowTimer, 5.0f);
                def->slowRatio = std::min(def->slowRatio, 0.45f);
                spawnSparks(def->pos + Vec3(0, 12, 0), Color4(0.85f, 0.12f, 0.65f), 8);
                cursed++;
            }
            if (cursed > 0) {
                addFloatingText("IMPERIAL HEAL-CURSE & SKILL SEAL! (-75% HEAL & SILENCE ON " + std::to_string(cursed) + ")",
                                Vec3(CASTLE_WALL_X + 120.0f, 66.0f, 0.0f), Color4(0.95f, 0.20f, 0.85f));
            }
        } else if (kind == 2) {
            bossUnitPtr->bossMirrorShieldTimer = 4.0f;
            audio.playMagic();
            spawnSparks(bossUnitPtr->pos + Vec3(0, 20, 0), Color4(1.0f, 0.14f, 0.24f), 45);
            addFloatingText("SANGUINE MIRROR COCOON! (-45% DMG + 35% THORN REFLECT 4s!)",
                            bossUnitPtr->pos + Vec3(-30.0f, 62.0f, 0.0f), Color4(1.0f, 0.25f, 0.30f));
        } else {
            float flankX = std::min(getFieldMaxX() - 40.0f, CASTLE_WALL_X + 215.0f);
            for (int f = 0; f < 6; f++) {
                float fz = (f % 2 == 0 ? 1.0f : -1.0f) * (135.0f + (float)(f / 2) * 38.0f);
                UnitType ft = (f < 4) ? UnitType::VampireBatStalker : UnitType::VampireBloodMage;
                auto fu = std::make_unique<Unit>(ft, Vec3(flankX + (float)(f * 10), 0.0f, fz), false);
                fu->maxHp = std::max(fu->maxHp, 7500.0f + (float)bossPhase * 1800.0f);
                fu->currentHp = fu->maxHp;
                fu->damage *= 1.40f;
                applyDifficultyToHostile(fu.get());
                spawnSparks(fu->pos + Vec3(0, 14, 0), Color4(0.95f, 0.12f, 0.24f), 14);
                zombies.push_back(std::move(fu));
            }
            addFloatingText("BAT-SWARM FLANK AMBUSH! BACKLINE INFILTRATED!",
                            Vec3(flankX, 46.0f, 0.0f), Color4(1.0f, 0.22f, 0.34f));
        }
    }

    // Difficulty-Scaled Boss Disruptive Mechanics (Hard+: Backline Curse, VeryHard+: Hazard Seal, Nightmare+: Fear Wave)
    void triggerBossBacklineDisruption(Unit* srcBoss) {
        if (!srcBoss || srcBoss->isDead) return;
        int tier = getDifficultyTier();
        if (tier <= 0) return;

        // Find highest-priority backline or frontline cluster target
        Unit* backTarget = nullptr;
        float minPosX = 99999.0f;
        Unit* frontTarget = nullptr;
        float maxFrontX = -99999.0f;
        for (const auto& def : defenders) {
            if (def->isDead || def->pos.x <= CASTLE_WALL_X + 12.0f) continue;
            if ((def->meleeRange > 60.0f || IsOreHaulerType(def->type) || def->type == UnitType::Paladin || def->type == UnitType::StandardBearer) && def->pos.x < minPosX) {
                minPosX = def->pos.x;
                backTarget = def.get();
            }
            if (!def->isFlying && def->pos.x > maxFrontX) {
                maxFrontX = def->pos.x;
                frontTarget = def.get();
            }
        }
        Unit* curseTarget = backTarget ? backTarget : frontTarget;
        if (!curseTarget) return;

        srcBoss->attackSwingTimer = 0.70f;
        audio.playMagic();

        int bv = srcBoss->bossVariant;
        Color4 sealCol = (bv == 1) ? Color4(0.32f, 0.88f, 1.0f)
                       : (bv == 2 ? Color4(1.0f, 0.76f, 0.22f)
                       : (bv == 3 ? Color4(0.98f, 0.14f, 0.26f) : Color4(0.82f, 0.22f, 1.0f)));

        // Tier >= 1 (HARD): Backline Curse Suppression (piercing snare + attack stagger)
        float curseDmg = (65.0f + (float)tier * 40.0f) * getDifficultyConfig().dmgMult * 0.45f;
        launchProjectile(ProjectileKind::MagicBolt, srcBoss->pos + Vec3(0, 22, 0), curseTarget->pos + Vec3(0, 8, 0),
                         curseDmg, 28.0f, false, srcBoss->type, sealCol);
        curseTarget->slowTimer = std::max(curseTarget->slowTimer, 2.8f + 0.5f * (float)tier);
        curseTarget->slowRatio = 0.55f;
        curseTarget->attackTimer += 1.2f;
        spawnSparks(curseTarget->pos + Vec3(0, 10, 0), sealCol, 20);
        addFloatingText("CURSE SUPPRESSION! [SLOWED]", curseTarget->pos + Vec3(0, 26, 0), sealCol);

        // Tier >= 2 (VERY HARD): Drop lingering Cursed / Blood Seal Hazard beneath active defenders
        if (tier >= 2) {
            Unit* poolAnchor = frontTarget ? frontTarget : curseTarget;
            bool frostPool = (bv == 1);
            float poolDps = 22.0f + (float)tier * 12.0f;
            toxicZones.push_back({ Vec3(poolAnchor->pos.x, 0.0f, poolAnchor->pos.z), 46.0f + (float)tier * 4.0f, 6.5f, 0.0f, poolDps, frostPool });
            addFloatingText(bv == 3 ? "CRIMSON BLOOD SEAL!" : (bv == 2 ? "TALISMAN BINDING SEAL!" : "CURSED MIASMA SEAL!"),
                            poolAnchor->pos + Vec3(0, 30, 0), sealCol);
        }

        // Tier >= 3 (NIGHTMARE): Sovereign Fear Wave breaks frontline cluster unless anchored by a General + raises 2 Raiders
        if (tier >= 3 && frontTarget) {
            audio.playWarHorn();
            int feared = 0;
            for (auto& def : defenders) {
                if (def->isDead || def->isGeneralUnit() || def->isFlying) continue;
                if (Vec3::distance(def->pos, frontTarget->pos) <= 110.0f) {
                    def->pos.x = std::max(CITY_MIN_X + 12.0f, def->pos.x - 36.0f);
                    enforceDryLandPosition(def.get(), -1.0f);
                    def->isBuffedByBanner = false;
                    def->hasCommandOrder = false;
                    def->attackTimer = std::max(def->attackTimer, def->attackSpeed * 0.9f);
                    feared++;
                }
            }
            if (feared > 0) {
                addFloatingText("SOVEREIGN FEAR WAVE! (" + std::to_string(feared) + " ROUTED)", frontTarget->pos + Vec3(0, 38, 0), Color4(1.0f, 0.25f, 0.35f));
            }
            UnitType raider = (bv == 3) ? UnitType::VampireBatStalker : UnitType::ZombieSprint;
            spawnZombie(raider, -45.0f);
            spawnZombie(raider, 45.0f);
        }
    }

    // Proximity Damage Text with 3D Jitter (Safely formats huge 10B Cyclops strikes without 32-bit int overflow!)
    void addDamageFloatingText(float dmg, const Vec3& targetPos, Color4 col = Color4(1.0f, 0.95f, 0.3f)) {
        float rx = (float)(rand() % 16 - 8);
        float rz = (float)(rand() % 16 - 8);
        float ry = 16.0f + (float)(rand() % 8);
        Vec3 spawnPos = targetPos + Vec3(rx, ry, rz);
        std::string txt;
        if (dmg >= 1000000000.0f) {
            char buf[32];
            double b = (double)dmg / 1000000000.0;
            if (std::abs(b - std::round(b)) < 0.05) std::snprintf(buf, sizeof(buf), "-%.0fB", std::round(b));
            else std::snprintf(buf, sizeof(buf), "-%.1fB", b);
            txt = buf;
        } else if (dmg >= 1000000.0f) {
            char buf[32];
            std::snprintf(buf, sizeof(buf), "-%.1fM", (double)dmg / 1000000.0);
            txt = buf;
        } else {
            txt = "-" + std::to_string((long long)std::llround((double)dmg));
        }
        addFloatingText(txt, spawnPos, col);
    }

    // Explosive Powder Keg: 35m AoE (175u), 2,000 Blast Damage to BOTH Enemies & Nearby Allies (Friendly Fire!)
    void detonateExplosiveBarrel(const Vec3& center, Unit* sourceBarrel = nullptr) {
        audio.playExplosion();
        spawnSparks(center, Color4(1.0f, 0.35f, 0.05f), 75);
        spawnSparks(center + Vec3(0.0f, 6.0f, 0.0f), Color4(1.0f, 0.85f, 0.22f), 45);

        // Visual blast debris & fiery perimeter bursts across the full 35m (175u) radius
        for (int rIdx = 0; rIdx < 16; ++rIdx) {
            float ang = ((float)rIdx / 16.0f) * 6.28318f;
            float ringDist = BARREL_EXPLOSION_RADIUS * (0.45f + 0.50f * (float)((rIdx % 2 == 0) ? 1 : 0));
            spawnSparks(center + Vec3(std::cos(ang) * ringDist, 4.0f, std::sin(ang) * ringDist),
                        Color4(1.0f, 0.45f, 0.12f), 8);
        }
        barrelShockwaves.push_back({ center, BARREL_EXPLOSION_RADIUS, 0.0f, 0.78f });
        addFloatingText("35M KEG DETONATION! (2,500 / 10% HP >5K)", center + Vec3(0.0f, 24.0f, 0.0f), Color4(1.0f, 0.42f, 0.10f));

        // 1. Blast all hostile undead within 35m (175u): >= 2,500 dmg OR 10% Max HP if target > 5,000 HP!
        for (auto& targetZ : zombies) {
            if (!targetZ->isDead && Vec3::distance(center, targetZ->pos) <= BARREL_EXPLOSION_RADIUS) {
                float beforeHp = targetZ->currentHp;
                if (targetZ->maxHp > 5000.0f && !(targetZ->type == UnitType::ZombieQueen && !targetZ->isMortalEmpress)) {
                    float hpDrain = std::max(BARREL_EXPLOSION_DAMAGE, targetZ->maxHp * 0.10f);
                    targetZ->currentHp = std::max(0.0f, targetZ->currentHp - hpDrain);
                    if (targetZ->currentHp <= 0.0f) targetZ->isDead = true;
                    addFloatingText("-10% HP KEG!", targetZ->pos + Vec3(0, 24, 0), Color4(1.0f, 0.25f, 0.15f));
                } else {
                    targetZ->takeBlastDamage(BARREL_EXPLOSION_DAMAGE);
                }
                float dealt = std::max(0.0f, beforeHp - targetZ->currentHp);
                spawnSparks(targetZ->pos + Vec3(0, 8, 0), Color4(1.0f, 0.5f, 0.1f), 14);
                if (dealt > 0.5f) {
                    addDamageFloatingText(dealt, targetZ->pos, Color4(1.0f, 0.45f, 0.10f));
                }
            }
        }

        // 2. Friendly Fire: Nearby allied soldiers & heroes within 35m also take blast damage and can die!
        int alliesHit = 0;
        for (auto& ally : defenders) {
            if (ally.get() == sourceBarrel || ally->isDead || ally->isInvulnerable) continue;
            if (Vec3::distance(center, ally->pos) <= BARREL_EXPLOSION_RADIUS) {
                float beforeHp = ally->currentHp;
                ally->takeBlastDamage(BARREL_EXPLOSION_DAMAGE);
                float dealt = std::max(0.0f, beforeHp - ally->currentHp);
                if (dealt > 0.5f) {
                    alliesHit++;
                    spawnSparks(ally->pos + Vec3(0, 8, 0), Color4(1.0f, 0.18f, 0.18f), 12);
                    addDamageFloatingText(dealt, ally->pos, Color4(1.0f, 0.20f, 0.20f));
                }
            }
        }
        if (alliesHit > 0) {
            addFloatingText("FRIENDLY FIRE! (" + std::to_string(alliesHit) + " ALLIES HIT)",
                            center + Vec3(0.0f, 38.0f, 0.0f), Color4(1.0f, 0.18f, 0.22f));
        }
    }

    // Age of Empires RTS Unit Command System: Move / Attack Order with Multi-Unit Formation Offsets
    void issueMoveCommand(float targetX, float targetZ, Unit* focusZombie = nullptr) {
        std::vector<Unit*> selUnits;
        for (auto& def : defenders) {
            if (def->isSelected && !def->isDead && def->type != UnitType::ExplosiveBarrel) {
                selUnits.push_back(def.get());
            }
        }
        if (selUnits.empty()) return;

        // Spawn Tactical Ground Waypoint Marker
        CommandMarker cm;
        cm.pos = Vec3(targetX, 0.1f, targetZ);
        cm.life = 0.0f;
        cm.maxLife = 0.85f;
        cm.isAttack = (focusZombie != nullptr);
        commandMarkers.push_back(cm);

        audio.playSwordSlash();

        int n = (int)selUnits.size();
        for (int i = 0; i < n; i++) {
            Unit* u = selUnits[i];
            float offsetX = 0.0f;
            float offsetZ = 0.0f;
            if (n > 1) {
                int cols = std::max(1, (int)std::ceil(std::sqrt((float)n)));
                int rows = (n + cols - 1) / cols;
                int r = i / cols;
                int c = i % cols;
                float spacing = 22.0f;
                offsetX = ((float)r - (float)(rows - 1) * 0.5f) * spacing;
                offsetZ = ((float)c - (float)(cols - 1) * 0.5f) * spacing;
            }

            float minCmdX = (!u->isCitadelRebel && !u->isGeneralUnit()) ? (WALL_EAST_X + 14.0f) : (CITY_MIN_X + 12.0f);
            float finalX = std::clamp(targetX + offsetX, minCmdX, getFieldMaxX() - 15.0f);
            float zMin = (finalX < WALL_EAST_X) ? (-CITY_MAX_Z + 8.0f) : (getFieldMinZ() + 10.0f);
            float zMax = (finalX < WALL_EAST_X) ? (CITY_MAX_Z - 8.0f) : (getFieldMaxZ() - 10.0f);
            float finalZ = std::clamp(targetZ + offsetZ, zMin, zMax);

            u->hasCommandOrder = true;
            u->aiAutoOrder = false;
            u->aiKeepDistance = false;
            u->commandTargetPos = Vec3(finalX, 0.0f, finalZ);
            if (!u->isFlying) {
                snapToDryLand(u->commandTargetPos, getUnitCollisionRadius(u), (finalX >= u->pos.x) ? 1.0f : -1.0f);
            }
            if (!IsOreHaulerType(u->type)) {
                u->hasPlayerHoldPos = true;
                u->playerPinnedPos = true;
                u->guardPos = u->commandTargetPos;
                u->deployTargetPos = u->commandTargetPos;
                u->lastStuckPos = u->pos;
                u->manualCommandHoldTimer = 25.0f;
            } else {
                u->hasPlayerHoldPos = false;
                u->playerPinnedPos = false;
            }
            u->focusEnemyTarget = focusZombie;
            u->isDeployingMarch = false;
            u->marchStuckTimer = 0.0f;
            u->state = UnitState::Move;

            if (u->type == UnitType::HeroChronoTraveler) {
                u->idleStillTimer = 0.0f;
                u->idleGachaAct = -1;
                u->idleGachaActTimer = 0.0f;
                if (u->heroIntroTimer > 0.0f && u->heroIntroTimer < 2.4f) {
                    u->heroIntroTimer = 0.0f;
                }
                u->isCardRushOrder = true;
                if (!u->isCardFlightForm) {
                    spawnSparks(u->pos + Vec3(0, 10, 0), Color4(0.96f, 0.38f, 0.62f), 16);
                }
                u->isCardFlightForm = true;
                u->pos.y = 4.8f;
            }

            Vec3 toDest = (u->commandTargetPos - u->pos).normalized();
            if (toDest.lengthSq() > 0.001f) {
                u->rotationY = -std::atan2(toDest.z, toDest.x) * 57.29578f;
            }
        }

        std::string orderMsg = focusZombie ? "ATTACK FOCUS ORDER!" : "TACTICAL MARCH ORDER!";
        addFloatingText(orderMsg, Vec3(targetX, 22.0f, targetZ), focusZombie ? Color4(1.0f, 0.35f, 0.35f) : Color4(0.35f, 1.0f, 0.45f));
    }

    // Smooth yaw turn helper so units pivot naturally instead of snapping angles
    static void smoothTurnUnit(Unit* u, float targetDeg, float dt, float turnRateDeg = 540.0f) {
        if (!u || dt <= 0.0f) return;
        float diff = targetDeg - u->rotationY;
        while (diff > 180.0f) diff -= 360.0f;
        while (diff < -180.0f) diff += 360.0f;
        float maxStep = turnRateDeg * dt;
        if (std::abs(diff) <= maxStep) u->rotationY = targetDeg;
        else u->rotationY += (diff > 0.0f ? maxStep : -maxStep);
    }

    // Persistent Spatial Peer Grid for O(1) flanking lookup & Aura Throttle Timer (Covers 2x Map + Rear City!)
    static constexpr float PEER_CELL = 80.0f;
    static constexpr float PEER_ORIGIN_X = -1536.0f;
    static constexpr float PEER_ORIGIN_Z = -960.0f;
    static constexpr int PEER_NX = 56; // X in [-1536, 2944)
    static constexpr int PEER_NZ = 24; // Z in [-960, 960)
    struct PeerNode { Unit* u; float rad; int next; };
    std::vector<PeerNode> peerPoolDef;
    std::vector<PeerNode> peerPoolZom;
    int peerHeadsDef[PEER_NX * PEER_NZ];
    int peerHeadsZom[PEER_NX * PEER_NZ];
    bool hasPeerGridDef = false;
    bool hasPeerGridZom = false;
    float passiveAuraRefreshTimer = 0.0f;
    bool refreshPassiveAurasNow = true;
    std::vector<std::pair<float, Unit*>> wallCandidateCache;

    void rebuildPeerGrid(const std::vector<std::unique_ptr<Unit>>& list, std::vector<PeerNode>& pool, int* heads) {
        std::fill(heads, heads + PEER_NX * PEER_NZ, -1);
        pool.clear();
        if (pool.capacity() < list.size()) pool.reserve(list.size() + 32);
        for (const auto& up : list) {
            Unit* p = up.get();
            if (!p || p->isDead || p->isDespawned) continue;
            int gx = std::clamp((int)((p->pos.x - PEER_ORIGIN_X) / PEER_CELL), 0, PEER_NX - 1);
            int gz = std::clamp((int)((p->pos.z - PEER_ORIGIN_Z) / PEER_CELL), 0, PEER_NZ - 1);
            int cell = gz * PEER_NX + gx;
            int idx = (int)pool.size();
            pool.push_back({ p, getUnitCollisionRadius(p), heads[cell] });
            heads[cell] = idx;
        }
    }

    template <typename Fn>
    void forEachGridZom(const Vec3& center, float radius, Fn&& fn) const {
        if (!hasPeerGridZom) {
            for (const auto& up : zombies) {
                if (up && !up->isDead && !up->isDespawned) fn(up.get());
            }
            return;
        }
        int gx0 = std::clamp((int)((center.x - radius - PEER_ORIGIN_X) / PEER_CELL), 0, PEER_NX - 1);
        int gx1 = std::clamp((int)((center.x + radius - PEER_ORIGIN_X) / PEER_CELL), 0, PEER_NX - 1);
        int gz0 = std::clamp((int)((center.z - radius - PEER_ORIGIN_Z) / PEER_CELL), 0, PEER_NZ - 1);
        int gz1 = std::clamp((int)((center.z + radius - PEER_ORIGIN_Z) / PEER_CELL), 0, PEER_NZ - 1);
        for (int gz = gz0; gz <= gz1; ++gz) {
            int rowBase = gz * PEER_NX;
            for (int gx = gx0; gx <= gx1; ++gx) {
                int idx = peerHeadsZom[rowBase + gx];
                while (idx >= 0) {
                    const PeerNode& pn = peerPoolZom[idx];
                    fn(pn.u);
                    idx = pn.next;
                }
            }
        }
    }

    template <typename Fn>
    void forEachGridDef(const Vec3& center, float radius, Fn&& fn) const {
        if (!hasPeerGridDef) {
            for (const auto& up : defenders) {
                if (up && !up->isDead && !up->isDespawned) fn(up.get());
            }
            return;
        }
        int gx0 = std::clamp((int)((center.x - radius - PEER_ORIGIN_X) / PEER_CELL), 0, PEER_NX - 1);
        int gx1 = std::clamp((int)((center.x + radius - PEER_ORIGIN_X) / PEER_CELL), 0, PEER_NX - 1);
        int gz0 = std::clamp((int)((center.z - radius - PEER_ORIGIN_Z) / PEER_CELL), 0, PEER_NZ - 1);
        int gz1 = std::clamp((int)((center.z + radius - PEER_ORIGIN_Z) / PEER_CELL), 0, PEER_NZ - 1);
        for (int gz = gz0; gz <= gz1; ++gz) {
            int rowBase = gz * PEER_NX;
            for (int gx = gx0; gx <= gx1; ++gx) {
                int idx = peerHeadsDef[rowBase + gx];
                while (idx >= 0) {
                    const PeerNode& pn = peerPoolDef[idx];
                    fn(pn.u);
                    idx = pn.next;
                }
            }
        }
    }

    // Shared obstacle-avoidance, moat-bridge routing & ally-flanking march helper
    void stepUnitTowardsTarget(Unit* u, const Vec3& target, float speed, float dt,
                               const std::vector<std::unique_ptr<Unit>>* peers = nullptr,
                               float minFieldX = -9999.0f) {
        Vec3 navTarget = getBridgeAwareTarget(u, target);
        Vec3 toTarget = navTarget - u->pos;
        toTarget.y = 0.0f;
        float dist = toTarget.length();
        if (dist < 0.001f || speed <= 0.0f || dt <= 0.0f) return;

        Vec3 dir = toTarget / dist;
        // Measure forward progress toward navTarget so sliding sideways along a wall
        // does not endlessly reset marchStuckTimer and leave the unit running in place.
        float prevNavDist = Vec3::distance(
            Vec3(u->lastStuckPos.x, 0.0f, u->lastStuckPos.z),
            Vec3(navTarget.x, 0.0f, navTarget.z));
        float progressTowardTarget = prevNavDist - dist;
        float rawMoved = Vec3::distance(u->pos, u->lastStuckPos);
        if (rawMoved < speed * dt * 0.25f || progressTowardTarget < speed * dt * 0.14f) {
            u->marchStuckTimer += dt;
        } else {
            u->marchStuckTimer = std::max(0.0f, u->marchStuckTimer - dt * 1.8f);
        }
        u->lastStuckPos = u->pos;

        float myRad = getUnitCollisionRadius(u);
        bool inCityNow = (u->pos.x < WALL_EAST_X);
        float minZ = inCityNow ? (-CITY_MAX_Z + 8.0f) : (getFieldMinZ() + 14.0f);
        float maxZ = inCityNow ? (CITY_MAX_Z - 8.0f) : (getFieldMaxZ() - 14.0f);
        float maxX = getFieldMaxX() - 14.0f;

        // 1. Proactive ally flanking: O(1) 3x3 spatial-grid lookup when grid is active
        Vec3 steerVec(0.0f, 0.0f, 0.0f);
        if (peers) {
            auto applyPeerFlank = [&](Unit* p, float pRad) {
                if (!p || p == u || p->isDead || p->isFlying) return;
                Vec3 rel = p->pos - u->pos;
                rel.y = 0.0f;
                float forwardProj = rel.x * dir.x + rel.z * dir.z;
                float blockReach = myRad + pRad + 22.0f;
                if (forwardProj > -2.0f && forwardProj < blockReach) {
                    Vec3 perp(-dir.z, 0.0f, dir.x);
                    float latProj = rel.x * perp.x + rel.z * perp.z;
                    float laneNeed = myRad + pRad + 7.5f;
                    if (std::abs(latProj) < laneNeed) {
                        float awaySign = 0.0f;
                        if (std::abs(latProj) > 1.2f) {
                            awaySign = (latProj > 0.0f) ? -1.0f : 1.0f;
                        } else {
                            uintptr_t h = reinterpret_cast<uintptr_t>(u);
                            awaySign = (((h >> 5) ^ (h >> 8)) & 1) ? 1.0f : -1.0f;
                        }
                        if (u->pos.z > maxZ - 22.0f && perp.z * awaySign > 0.0f) awaySign = -awaySign;
                        if (u->pos.z < minZ + 22.0f && perp.z * awaySign < 0.0f) awaySign = -awaySign;

                        float urgency = (1.0f - std::abs(latProj) / laneNeed) * (1.0f - std::max(0.0f, forwardProj) / blockReach);
                        steerVec += perp * (awaySign * (1.05f + urgency * 1.55f));
                        if (forwardProj < myRad + pRad + 4.0f) {
                            steerVec -= dir * 0.45f;
                        }
                    }
                }
            };

            const bool useDefGrid = (peers == &defenders && hasPeerGridDef);
            const bool useZomGrid = (peers == &zombies && hasPeerGridZom);
            if (useDefGrid || useZomGrid) {
                const auto& pool = useDefGrid ? peerPoolDef : peerPoolZom;
                const int* heads = useDefGrid ? peerHeadsDef : peerHeadsZom;
                int gx = std::clamp((int)((u->pos.x - PEER_ORIGIN_X) / PEER_CELL), 0, PEER_NX - 1);
                int gz = std::clamp((int)((u->pos.z - PEER_ORIGIN_Z) / PEER_CELL), 0, PEER_NZ - 1);
                for (int dz = -1; dz <= 1; dz++) {
                    int nz = gz + dz;
                    if (nz < 0 || nz >= PEER_NZ) continue;
                    for (int dx = -1; dx <= 1; dx++) {
                        int nx = gx + dx;
                        if (nx < 0 || nx >= PEER_NX) continue;
                        int idx = heads[nz * PEER_NX + nx];
                        while (idx >= 0) {
                            const PeerNode& pn = pool[idx];
                            applyPeerFlank(pn.u, pn.rad);
                            idx = pn.next;
                        }
                    }
                }
            } else {
                for (const auto& up : *peers) {
                    if (up && !up->isDead && !up->isFlying) {
                        applyPeerFlank(up.get(), getUnitCollisionRadius(up.get()));
                    }
                }
            }
        }

        // 2. Fallback lateral sidestep if still stalled against units or terrain
        Vec3 moveDir = (dir + steerVec);
        if (u->marchStuckTimer > 0.16f) {
            uintptr_t h = reinterpret_cast<uintptr_t>(u);
            float sideSign = (((h >> 5) ^ (h >> 7)) & 1) ? 1.0f : -1.0f;
            if (u->pos.z > maxZ - 24.0f) sideSign = (dir.x >= 0.0f ? -1.0f : 1.0f);
            if (u->pos.z < minZ + 24.0f) sideSign = (dir.x >= 0.0f ? 1.0f : -1.0f);
            Vec3 perp(-dir.z * sideSign, 0.0f, dir.x * sideSign);
            float dodgeWeight = std::min(1.25f, 0.55f + (u->marchStuckTimer - 0.16f) * 0.9f);
            moveDir = moveDir * (1.0f - std::min(0.65f, dodgeWeight * 0.42f)) + perp * dodgeWeight;
        }

        if (moveDir.length() < 0.01f) moveDir = dir;
        else moveDir = moveDir.normalized();

        u->pos.x += moveDir.x * speed * dt;
        u->pos.z += moveDir.z * speed * dt;
        float defaultMinX = (!u->isCitadelRebel && !u->isGeneralUnit()) ? (WALL_EAST_X + 6.0f) : (CITY_MIN_X + myRad * 0.4f);
        float minMapX = (minFieldX > -9000.0f) ? std::max(minFieldX, defaultMinX) : defaultMinX;
        if (u->pos.x < minMapX) u->pos.x = minMapX;
        if (u->pos.x > maxX) u->pos.x = maxX;
        if (!u->isFlying) {
            if (u->pos.x < WALL_EAST_X) {
                u->pos.z = std::clamp(u->pos.z, -CITY_MAX_Z + 8.0f, CITY_MAX_Z - 8.0f);
            } else {
                u->pos.z = std::clamp(u->pos.z, minZ, maxZ);
            }
            if (!u->isCardFlightForm) {
                enforceDryLandPosition(u, moveDir.x);
            }
        }

        float targetYaw = -std::atan2(moveDir.z, moveDir.x) * 57.29578f;
        smoothTurnUnit(u, targetYaw, dt, 640.0f);
    }

    // Anti-Clumping & Spatial-Hash Boid Separation: O(N) performance even with 200+ active units!
    struct SepEntry {
        Unit* u;
        float radius;
        bool isDef;
        bool isFly;
        bool isBarrel;
        int next;
    };
    std::vector<SepEntry> sepPool;

    void resolveUnitSeparation(float effectiveDt) {
        (void)effectiveDt;
        auto isAnchoredBoss = [](const Unit* u) {
            return u->type == UnitType::OverlordBoss ||
                   u->type == UnitType::VampireLordBoss ||
                   u->type == UnitType::VladNeneBoss ||
                   (u->type == UnitType::ZombieQueen && u->isMortalEmpress);
        };
        auto isLargeHostile = [](const Unit* u) {
            if (u->type == UnitType::ZombieMounted || u->type == UnitType::ZombieTank || u->type == UnitType::VampireNightmare) return true;
            if (const ExtraUndeadSpec* usp = GetExtraUndeadSpec(u->type)) {
                return usp->isMounted || usp->archetype == 1 || usp->archetype == 6;
            }
            return false;
        };

        constexpr float SEP_CELL = 64.0f;
        constexpr float SEP_ORIGIN_X = -1520.0f;
        constexpr float SEP_ORIGIN_Z = -960.0f;
        constexpr int SEP_NX = 70; // X in [-1520, 2960)
        constexpr int SEP_NZ = 30; // Z in [-960, 960)
        int cellHeads[SEP_NX * SEP_NZ];
        std::fill(std::begin(cellHeads), std::end(cellHeads), -1);

        sepPool.clear();
        sepPool.reserve(defenders.size() + zombies.size());

        auto insertUnit = [&](Unit* u, float rad, bool isDef, bool isBarrel) {
            int gx = std::clamp((int)((u->pos.x - SEP_ORIGIN_X) / SEP_CELL), 0, SEP_NX - 1);
            int gz = std::clamp((int)((u->pos.z - SEP_ORIGIN_Z) / SEP_CELL), 0, SEP_NZ - 1);
            int cell = gz * SEP_NX + gx;
            int idx = (int)sepPool.size();
            sepPool.push_back({ u, rad, isDef, u->isFlying, isBarrel, cellHeads[cell] });
            cellHeads[cell] = idx;
        };

        for (auto& def : defenders) {
            if (def->isDead) continue;
            insertUnit(def.get(), getUnitCollisionRadius(def.get()), true, def->type == UnitType::ExplosiveBarrel);
        }
        for (auto& z : zombies) {
            if (z->isDead || isAnchoredBoss(z.get())) continue;
            insertUnit(z.get(), isLargeHostile(z.get()) ? 15.0f : 9.5f, false, false);
        }

        for (int i = 0; i < (int)sepPool.size(); i++) {
            const SepEntry& a = sepPool[i];
            int gx = std::clamp((int)((a.u->pos.x - SEP_ORIGIN_X) / SEP_CELL), 0, SEP_NX - 1);
            int gz = std::clamp((int)((a.u->pos.z - SEP_ORIGIN_Z) / SEP_CELL), 0, SEP_NZ - 1);

            for (int dz = -1; dz <= 1; dz++) {
                int nz = gz + dz;
                if (nz < 0 || nz >= SEP_NZ) continue;
                for (int dx = -1; dx <= 1; dx++) {
                    int nx = gx + dx;
                    if (nx < 0 || nx >= SEP_NX) continue;
                    int j = cellHeads[nz * SEP_NX + nx];
                    while (j >= 0) {
                        if (j > i) {
                            const SepEntry& b = sepPool[j];
                            if (a.isFly == b.isFly && !(a.isDef != b.isDef && (a.isBarrel || b.isBarrel))) {
                                float minDist = (a.isDef != b.isDef) ? 16.0f : (a.radius + b.radius);
                                float ddx = a.u->pos.x - b.u->pos.x;
                                float ddz = a.u->pos.z - b.u->pos.z;
                                float distSq = ddx * ddx + ddz * ddz;
                                if (distSq < minDist * minDist) {
                                    if (distSq > 1e-6f) {
                                        float dist = std::sqrt(distSq);
                                        float factor = ((minDist - dist) * 0.5f) / dist;
                                        float px = ddx * factor;
                                        float pz = ddz * factor;
                                        a.u->pos.x += px; a.u->pos.z += pz;
                                        b.u->pos.x -= px; b.u->pos.z -= pz;
                                    } else {
                                        if (a.isDef) { a.u->pos.x += 4.5f; b.u->pos.x -= 4.5f; }
                                        else { a.u->pos.z += 4.5f; b.u->pos.z -= 4.5f; }
                                    }
                                }
                            }
                        }
                        j = sepPool[j].next;
                    }
                }
            }
        }

        // Hard Boundary Clamping clear of Castle masonry/watchtowers & off-map void
        float fMaxX = getFieldMaxX();
        float fMinZ = getFieldMinZ();
        float fMaxZ = getFieldMaxZ();
        Vec3 bossAnchor = getActBossAnchor();
        for (auto& def : defenders) {
            // Strictly prevent non-General troops from ever getting pushed behind the Castle Wall!
            float minDefX = def->isGeneralUnit() ? (CITY_MIN_X + 6.0f) : (WALL_EAST_X + 6.0f);
            def->pos.x = std::clamp(def->pos.x, minDefX, fMaxX - 14.0f);
            if (!def->isFlying && def->pos.x < WALL_EAST_X) {
                def->pos.z = std::clamp(def->pos.z, -CITY_MAX_Z + 8.0f, CITY_MAX_Z - 8.0f);
            } else {
                def->pos.z = std::clamp(def->pos.z, fMinZ + 14.0f, fMaxZ - 14.0f);
            }
            enforceDryLandPosition(def.get(), 1.0f);
        }
        for (auto& z : zombies) {
            if (z.get() == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) {
                continue; // Let departing Empress ascend cleanly off-field without eastern boundary lock
            }
            if (isActBossStage() && isAnchoredBoss(z.get()) && z.get() == bossUnitPtr) {
                z->pos = bossAnchor; // Strictly stationary at current act's boss altar
                continue;
            }
            // Keep hostiles strictly inside Defender walkable reach so archers can never camp beyond an invisible wall
            z->pos.x = std::clamp(z->pos.x, CASTLE_WALL_X + 20.0f, fMaxX - 20.0f);
            z->pos.z = std::clamp(z->pos.z, fMinZ + 16.0f, fMaxZ - 16.0f);
            enforceDryLandPosition(z.get());
        }
    }

    // Hypnosis Mesmer & Control Application (55 Hypno Undead + 70 Hypno Vampires + Hypno Overlord Bosses)
    void applyHypnosisToDefender(UnitType attackerType, Unit* target) {
        if (!target || target->isDead || !target->isDefender) return;
        if (target->type == UnitType::ExplosiveBarrel) return;
        int hKind = 0;
        float hDur = 0.0f;
        if (const ExtraUndeadSpec* usp = GetExtraUndeadSpec(attackerType)) {
            hKind = usp->hypnoKind;
            hDur = usp->hypnoDuration;
        } else if (const ExtraVampireSpec* evp = GetExtraVampireSpec(attackerType)) {
            hKind = evp->hypnoKind;
            hDur = evp->hypnoDuration;
        }
        if (hKind <= 0 || hDur <= 0.0f) return;

        // Wu Village Legends (Ngô Gia Thôn) resist hypnosis duration significantly
        float dur = IsWuVillageUnit(target->type) ? (hDur * 0.45f) : hDur;
        bool wasHypno = (target->hypnoTimer > 0.0f);
        target->activeHypnoKind = hKind;
        target->hypnoTimer = std::max(target->hypnoTimer, dur);

        switch (hKind) {
            case 1: // Mind-Control Betrayal: turns on nearby allies
                if (!wasHypno) addFloatingText("MIND CONTROL!", target->pos + Vec3(0, 22, 0), Color4(0.92f, 0.22f, 1.0f));
                break;
            case 2: // Sleep Trance: mesmer stun
                target->stunTimer = std::max(target->stunTimer, dur);
                if (!wasHypno) addFloatingText("SLEEP TRANCE!", target->pos + Vec3(0, 22, 0), Color4(0.55f, 0.72f, 1.0f));
                break;
            case 3: // Confusion Reverse-March: forced retreat West toward Castle Wall
                target->hasCommandOrder = false;
                if (!wasHypno) addFloatingText("CONFUSION!", target->pos + Vec3(0, 22, 0), Color4(1.0f, 0.42f, 0.85f));
                break;
            case 4: // Puppeteer Skill-Seal + Slow
                target->abilityTimer = 0.0f;
                target->slowTimer = std::max(target->slowTimer, dur);
                target->slowRatio = 0.45f;
                if (!wasHypno) addFloatingText("SKILL SEALED!", target->pos + Vec3(0, 22, 0), Color4(0.75f, 0.30f, 0.95f));
                break;
            case 5: // Armor-Shatter Trance
                target->armor = std::max(0.0f, target->armor - 18.0f);
                target->slowTimer = std::max(target->slowTimer, dur);
                target->slowRatio = 0.55f;
                if (!wasHypno) addFloatingText("TRANCE SHATTER!", target->pos + Vec3(0, 22, 0), Color4(0.98f, 0.25f, 0.45f));
                break;
            case 6: // Phantasm Nightmare Bleed + Slow
            default:
                target->burnTimer = std::max(target->burnTimer, dur);
                target->slowTimer = std::max(target->slowTimer, dur);
                target->slowRatio = 0.60f;
                if (!wasHypno) addFloatingText("NIGHTMARE HEX!", target->pos + Vec3(0, 22, 0), Color4(0.92f, 0.14f, 0.35f));
                break;
        }
        spawnSparks(target->pos + Vec3(0, 12, 0), Color4(0.88f, 0.22f, 0.98f), 10);
    }

    // Applies per-frame burn/slow/stun/hypnosis status effects to a living unit. Returns effective movement speed scale.
    float applyUnitStatusTick(Unit* u, float dt) {
        if (!u || u->isDead) return 1.0f;
        u->statusVfxTimer += dt;

        // Burning fire DoT (from Pyromancer & flame attacks)
        if (u->burnTimer > 0.0f) {
            u->burnTimer = std::max(0.0f, u->burnTimer - dt);
            u->burnTickTimer += dt;
            while (u->burnTickTimer >= 0.50f && !u->isDead) {
                u->burnTickTimer -= 0.50f;
                float savedArm = u->armor;
                u->armor *= 0.25f;
                float burnTickDmg = 22.0f * getActiveWeatherMods().fireDmgMult;
                u->takeDamage(burnTickDmg);
                u->armor = savedArm;
                addDamageFloatingText(burnTickDmg, u->pos + Vec3(0, 14, 0), Color4(1.0f, 0.48f, 0.10f));
                spawnSparks(u->pos + Vec3(0, 10, 0), Color4(1.0f, 0.45f, 0.06f), 4);
            }
        } else {
            u->burnTickTimer = 0.0f;
        }

        // Chill slow decay
        if (u->slowTimer > 0.0f) {
            u->slowTimer = std::max(0.0f, u->slowTimer - dt);
            if (u->slowTimer <= 0.0f) {
                u->slowRatio = 1.0f;
            }
        }
        if (u->vampHealCurseTimer > 0.0f) {
            u->vampHealCurseTimer = std::max(0.0f, u->vampHealCurseTimer - dt);
        }
        if (u->antiHealTimer > 0.0f) {
            u->antiHealTimer = std::max(0.0f, u->antiHealTimer - dt);
            if (u->antiHealTimer <= 0.0f) u->antiHealRatio = 0.0f;
        }
        if (u->jiangshiMirrorShieldTimer > 0.0f) {
            u->jiangshiMirrorShieldTimer = std::max(0.0f, u->jiangshiMirrorShieldTimer - dt);
        }
        if (u->jiangshiAtkSlowTimer > 0.0f) {
            u->jiangshiAtkSlowTimer = std::max(0.0f, u->jiangshiAtkSlowTimer - dt);
            u->attackTimer += dt * 0.50f; // Heijiang Iron Shackle halves attack speed!
        }
        if (u->corpsePoisonTimer > 0.0f) {
            u->corpsePoisonTimer = std::max(0.0f, u->corpsePoisonTimer - dt);
            u->corpsePoisonTick += dt;
            while (u->corpsePoisonTick >= 0.55f && !u->isDead) {
                u->corpsePoisonTick -= 0.55f;
                float savedArm = u->armor;
                u->armor *= 0.35f;
                u->takeDamage(26.0f);
                u->armor = savedArm;
                spawnSparks(u->pos + Vec3(0, 10, 0), Color4(0.32f, 0.96f, 0.36f), 3);
            }
        } else {
            u->corpsePoisonTick = 0.0f;
        }
        if (u->hypnoTimer > 0.0f) {
            u->hypnoTimer = std::max(0.0f, u->hypnoTimer - dt);
            if (u->activeHypnoKind == 4) {
                u->abilityTimer = 0.0f; // Puppeteer Seal suppresses active cooldown recharge
            }
            if (u->hypnoTimer <= 0.0f || u->isDead) {
                u->hypnoTimer = 0.0f;
                u->activeHypnoKind = 0;
            }
        }
        if (u->bossMirrorShieldTimer > 0.0f) {
            u->bossMirrorShieldTimer = std::max(0.0f, u->bossMirrorShieldTimer - dt);
            if (!u->isDefender && !u->isDead) {
                u->currentHp = std::min(u->maxHp, u->currentHp + 3000.0f * dt);
            }
        }

        // Stun / Solid Ice Freeze: halts action & pauses attack recovery
        if (u->stunTimer > 0.0f) {
            u->stunTimer = std::max(0.0f, u->stunTimer - dt);
            u->attackTimer += dt * 0.90f;
        } else if (u->slowTimer > 0.0f) {
            // Chill also slows attack cadence slightly
            u->attackTimer += dt * 0.25f;
        }

        // Periodic ambient embers / frost / hypnosis sparkles
        if (u->statusVfxTimer >= 0.28f) {
            u->statusVfxTimer = 0.0f;
            if (u->burnTimer > 0.0f) {
                spawnSparks(u->pos + Vec3(0, 11, 0), Color4(1.0f, 0.42f, 0.08f), 2);
            }
            if (u->slowTimer > 0.0f) {
                spawnSparks(u->pos + Vec3(0, 9, 0), Color4(0.52f, 0.94f, 1.0f), 2);
            }
            if (u->hypnoTimer > 0.0f) {
                spawnSparks(u->pos + Vec3(0, 14, 0), Color4(0.88f, 0.22f, 0.96f), 2);
            }
        }

        if (u->stunTimer > 0.0f) return 0.0f;
        if (u->slowTimer > 0.0f) return std::clamp(u->slowRatio, 0.25f, 1.0f);
        return 1.0f;
    }

    struct AutoBattleSituation {
        int   enemyCount = 0;
        int   flyingEnemies = 0;
        int   bossEnemies = 0;
        float westernmostX = 99999.0f;
        Unit* westernmostEnemy = nullptr;
        float bestThreatZ = 0.0f;
        float bestThreatX = 480.0f;
        Vec3  bestClusterPos = Vec3(450.0f, 0.0f, 0.0f);
        int   bestClusterCount = 0;

        int   combatDefenders = 0;
        int   tankCount = 0;
        int   mainDpsCount = 0;
        int   subDpsCount = 0;
        int   controlCount = 0;
        int   supportCount = 0;
        int   vanguardCount = 0;
        int   rangedCount = 0;
        int   healerSupportCount = 0;
        int   oreHaulerCount = 0;
        int   mintStewardCount = 0;
        int   woundedAllies = 0;
        Unit* woundedTargets[4] = {};
        int   woundedTargetCount = 0;
        Unit* woundedGeneral = nullptr;
        Unit* mostEndangeredBackliner = nullptr;
        Unit* backlinerThreat = nullptr;
        float frontlineAllyX = WALL_EAST_X + 75.0f;
        Vec3  allyClusterCenter = Vec3(WALL_EAST_X + 95.0f, 0.0f, 0.0f);
        bool  dangerNearCastle = false;
        Unit* livingGeneral = nullptr;
    };

    static bool isAutoSupportHealerCard(UnitType t) {
        if (t == UnitType::HeroEmpressXuanYu || t == UnitType::HeroYume ||
            t == UnitType::Priest || t == UnitType::BattleMedic || t == UnitType::ShieldSmith ||
            t == UnitType::StandardBearer || t == UnitType::WarDrummer || t == UnitType::AegisKnight ||
            t == UnitType::Alchemist || t == UnitType::SunCleric || t == UnitType::Bannerman ||
            t == UnitType::Chaplain || t == UnitType::SupplyQuartermaster || t == UnitType::SupportThrower ||
            t == UnitType::ShopArcaneBard || t == UnitType::ShopSacredHierophant ||
            t == UnitType::FemaleLotusNun || t == UnitType::FemaleWarDiva) {
            return true;
        }
        return (IsSubMaidenUnit(t) && t != UnitType::SubMaiden20) ||
               (GetUnitKuroRoleInfo(t).category == UnitRoleCat::Support);
    }

    AutoBattleSituation analyzeAutoBattleSituation() const {
        AutoBattleSituation st{};
        st.livingGeneral = getActiveGeneral();

        float laneScore[5] = {};
        float laneMinX[5] = { 99999.0f, 99999.0f, 99999.0f, 99999.0f, 99999.0f };
        std::vector<const Unit*> clusterCand;
        clusterCand.reserve(std::min<size_t>(zombies.size(), 96));

        for (const auto& z : zombies) {
            if (!z || z->isDead || z->isDespawned) continue;
            if (z.get() == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) continue;
            st.enemyCount++;
            if (z->isFlying) st.flyingEnemies++;
            bool isHeavyThreat = z->isBoss() || z->isMiniBoss();
            if (isHeavyThreat) st.bossEnemies++;
            if (z->pos.x < st.westernmostX) {
                st.westernmostX = z->pos.x;
                st.westernmostEnemy = z.get();
            }
            int lane = 2;
            if (z->pos.z < -120.0f) lane = 0;
            else if (z->pos.z < -40.0f) lane = 1;
            else if (z->pos.z <= 40.0f) lane = 2;
            else if (z->pos.z <= 120.0f) lane = 3;
            else lane = 4;

            float proxWeight = std::max(1.0f, 1600.0f / std::max(120.0f, z->pos.x - WALL_EAST_X + 180.0f));
            if (isHeavyThreat) proxWeight *= 2.8f;
            laneScore[lane] += proxWeight;
            laneMinX[lane] = std::min(laneMinX[lane], z->pos.x);

            if (z->pos.x > WALL_EAST_X + 20.0f && z->pos.x < getFieldMaxX() - 10.0f && clusterCand.size() < 96) {
                clusterCand.push_back(z.get());
            }
        }

        static const float kLaneCenterZ[5] = { -165.0f, -80.0f, 0.0f, 80.0f, 165.0f };
        if (st.enemyCount > 0) {
            int bestLane = 2;
            for (int i = 0; i < 5; i++) {
                if (laneScore[i] > laneScore[bestLane]) bestLane = i;
            }
            st.bestThreatZ = std::clamp(kLaneCenterZ[bestLane], getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f);
            st.bestThreatX = (laneMinX[bestLane] < 50000.0f) ? laneMinX[bestLane] : st.westernmostX;
        } else {
            static const float kStagingZ[5] = { -95.0f, -35.0f, 0.0f, 35.0f, 95.0f };
            st.bestThreatZ = kStagingZ[autoLaneCursor % 5];
            st.bestThreatX = WALL_EAST_X + 240.0f;
        }

        if (!clusterCand.empty()) {
            float bestWeighted = -1.0f;
            const float radSq = 82.0f * 82.0f;
            size_t step = (clusterCand.size() > 36) ? 2 : 1;
            for (size_t i = 0; i < clusterCand.size(); i += step) {
                const Unit* c = clusterCand[i];
                int cnt = 0;
                float w = 0.0f;
                for (const Unit* o : clusterCand) {
                    float dx = o->pos.x - c->pos.x;
                    float dz = o->pos.z - c->pos.z;
                    if (dx * dx + dz * dz <= radSq) {
                        cnt++;
                        w += (o->isBoss() || o->isMiniBoss()) ? 3.5f : 1.0f;
                    }
                }
                if (w > bestWeighted) {
                    bestWeighted = w;
                    st.bestClusterCount = cnt;
                    st.bestClusterPos = c->pos;
                }
            }
        }

        float allySumX = 0.0f, allySumZ = 0.0f;
        int allyCenterCnt = 0;
        float maxFrontX = WALL_EAST_X + 55.0f;
        float woundedFrac[4] = { 0.88f, 0.88f, 0.88f, 0.88f };
        float lowestGenFrac = 0.85f;
        float closestBackThreatDist = 76.0f;

        for (const auto& def : defenders) {
            if (!def || def->isDead || def->isDespawned || def->type == UnitType::ExplosiveBarrel) continue;
            if (IsOreHaulerType(def->type)) {
                st.oreHaulerCount++;
                continue;
            }
            if (def->type == UnitType::TreasuryMint || IsShopEcoStewardUnit(def->type) || def->type == UnitType::SubMaiden20) {
                st.mintStewardCount++;
                continue;
            }
            st.combatDefenders++;
            UnitRoleCat rc = GetUnitKuroRoleInfo(def->type).category;
            if (isAutoSupportHealerCard(def->type) || rc == UnitRoleCat::Support) {
                st.supportCount++;
                st.healerSupportCount++;
            } else if (rc == UnitRoleCat::Tank) {
                st.tankCount++;
                st.vanguardCount++;
            } else if (rc == UnitRoleCat::Control) {
                st.controlCount++;
                if (def->meleeRange > 70.0f) st.rangedCount++;
                else st.vanguardCount++;
            } else if (rc == UnitRoleCat::SubDps || def->meleeRange > 70.0f) {
                st.subDpsCount++;
                st.rangedCount++;
            } else {
                st.mainDpsCount++;
                st.vanguardCount++;
            }

            float hpFrac = def->currentHp / std::max(1.0f, def->maxHp);
            if (hpFrac < 0.78f) {
                st.woundedAllies++;
                if (def->isGeneralUnit() && hpFrac < lowestGenFrac) {
                    lowestGenFrac = hpFrac;
                    st.woundedGeneral = def.get();
                }
                // Keep top 4 most-wounded targets so Supports spread out and heal multiple allies/Generals
                int worstSlot = -1;
                for (int wi = 0; wi < 4; wi++) {
                    if (!st.woundedTargets[wi] || hpFrac < woundedFrac[wi]) {
                        if (worstSlot < 0 || woundedFrac[wi] > woundedFrac[worstSlot]) worstSlot = wi;
                    }
                }
                if (worstSlot >= 0) {
                    bool wasNull = (st.woundedTargets[worstSlot] == nullptr);
                    st.woundedTargets[worstSlot] = def.get();
                    woundedFrac[worstSlot] = hpFrac;
                    if (wasNull) st.woundedTargetCount++;
                }
            }

            // Detect endangered Support / Ranged / Control backliner needing immediate Tank/General peel
            bool isFragileBack = (rc == UnitRoleCat::Support || rc == UnitRoleCat::SubDps || rc == UnitRoleCat::Control);
            if (isFragileBack && !zombies.empty()) {
                for (const auto& z : zombies) {
                    if (!z || z->isDead || z->isDespawned) continue;
                    if (z.get() == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) continue;
                    float zd = std::hypot(z->pos.x - def->pos.x, z->pos.z - def->pos.z);
                    if (zd < closestBackThreatDist) {
                        closestBackThreatDist = zd;
                        st.mostEndangeredBackliner = def.get();
                        st.backlinerThreat = z.get();
                    }
                }
            }

            if (!def->isFlying && def->meleeRange <= 70.0f && def->pos.x > maxFrontX) {
                maxFrontX = def->pos.x;
            }
            if (def->pos.x > WALL_EAST_X + 10.0f) {
                allySumX += def->pos.x;
                allySumZ += def->pos.z;
                allyCenterCnt++;
            }
        }
        st.frontlineAllyX = maxFrontX;
        if (allyCenterCnt > 0) {
            st.allyClusterCenter = Vec3(allySumX / (float)allyCenterCnt, 0.0f, allySumZ / (float)allyCenterCnt);
        }
        st.dangerNearCastle = (st.westernmostX < WALL_EAST_X + 165.0f) || (castleHp < castleMaxHp * 0.72f);
        return st;
    }

    void autoPilotAllGenerals(float effectiveDt, const AutoBattleSituation& st) {
        std::vector<Unit*> gens = getLivingGenerals();
        Unit* activeGen = getActiveGeneral();
        for (Unit* gen : gens) {
            if (!gen || gen->isDead || gen->stunTimer > 0.0f) continue;
            // Respect manual player WASD, explicit non-AI move orders & persistent player-pinned position
            if ((gen == activeGen && activeWasdTimer > 0.0f) ||
                (gen->hasCommandOrder && !gen->aiAutoOrder) || gen->playerPinnedPos || gen->manualCommandHoldTimer > 0.0f) continue;

            if (gen->heroIntroTimer > 0.0f) {
                if (gen->heroIntroTimer < 2.6f && (st.dangerNearCastle || st.enemyCount > 0)) {
                    gen->heroIntroTimer = 0.0f;
                } else {
                    continue;
                }
            }

            // 1. Evaluate AoE Hazard Avoidance (Boss Meteor Rings, Phase Nova, Toxic Seals)
            Vec3 dodgeVec(0.0f, 0.0f, 0.0f);
            for (const auto& mw : meteorWarnings) {
                float dx = gen->pos.x - mw.pos.x;
                float dz = gen->pos.z - mw.pos.z;
                float d = std::hypot(dx, dz);
                if (d < mw.radius + 16.0f) {
                    float nx = (d > 0.1f) ? (dx / d) : -1.0f;
                    float nz = (d > 0.1f) ? (dz / d) : ((gen->pos.z >= 0.0f) ? 0.5f : -0.5f);
                    dodgeVec.x += nx * 1.4f;
                    dodgeVec.z += nz * 1.2f;
                }
            }
            if (isBossInPhaseTransition && bossUnitPtr && !bossUnitPtr->isDead) {
                float dBoss = std::hypot(gen->pos.x - bossUnitPtr->pos.x, gen->pos.z - bossUnitPtr->pos.z);
                if (dBoss < 76.0f) {
                    dodgeVec.x -= 1.6f;
                    dodgeVec.z += (gen->pos.z >= bossUnitPtr->pos.z) ? 0.8f : -0.8f;
                }
            }
            for (const auto& tz : toxicZones) {
                float dx = gen->pos.x - tz.pos.x;
                float dz = gen->pos.z - tz.pos.z;
                float d = std::hypot(dx, dz);
                if (d < tz.radius + 10.0f) {
                    dodgeVec.x += (d > 0.1f) ? (dx / d) : -1.0f;
                    dodgeVec.z += (d > 0.1f) ? (dz / d) : 0.4f;
                }
            }

            // 2. Role-Aware Target & Coordination Selection (Protect Backliners, Heal Generals, Focus Bosses)
            UnitRoleCat gRole = GetUnitKuroRoleInfo(gen->type).category;
            bool isSupportGen = (gen->type == UnitType::HeroEmpressXuanYu || gen->type == UnitType::HeroYume || gRole == UnitRoleCat::Support);
            bool isRangedHero = (gen->meleeRange > 70.0f);

            Unit* targetEnemy = nullptr;
            if (st.backlinerThreat && !isSupportGen && (st.dangerNearCastle || st.vanguardCount > 0)) {
                targetEnemy = st.backlinerThreat; // Peel threat attacking fragile Support / Ranged allies!
            } else if (st.dangerNearCastle && st.westernmostEnemy) {
                targetEnemy = st.westernmostEnemy;
            } else if (bossUnitPtr && !bossUnitPtr->isDead && !isBossInPhaseTransition &&
                       std::hypot(bossUnitPtr->pos.x - gen->pos.x, bossUnitPtr->pos.z - gen->pos.z) < 420.0f) {
                targetEnemy = bossUnitPtr;
            } else {
                float bestScore = 1.0e18f;
                for (const auto& z : zombies) {
                    if (!z || z->isDead || z->isDespawned) continue;
                    if (z.get() == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) continue;
                    float d = std::hypot(z->pos.x - gen->pos.x, z->pos.z - gen->pos.z);
                    float castleUrgency = std::max(0.0f, z->pos.x - WALL_EAST_X) * 0.45f;
                    float s = d + castleUrgency - ((z->isBoss() || z->isMiniBoss()) ? 95.0f : 0.0f);
                    if (s < bestScore) {
                        bestScore = s;
                        targetEnemy = z.get();
                    }
                }
            }

            bool lowHpKite = (gen->currentHp < gen->maxHp * 0.28f) && (st.enemyCount > 0);
            Vec3 desiredPos = gen->pos;
            bool wantMove = false;
            bool wantCardDash = false;

            if (dodgeVec.x != 0.0f || dodgeVec.z != 0.0f) {
                float dl = std::hypot(dodgeVec.x, dodgeVec.z);
                desiredPos = Vec3(gen->pos.x + (dodgeVec.x / dl) * 58.0f, 0.0f, gen->pos.z + (dodgeVec.z / dl) * 58.0f);
                wantMove = true;
                wantCardDash = true;
            } else if (lowHpKite) {
                desiredPos = Vec3(std::max(WALL_EAST_X + 42.0f, st.frontlineAllyX - 95.0f), 0.0f, st.allyClusterCenter.z);
                wantMove = (std::hypot(desiredPos.x - gen->pos.x, desiredPos.z - gen->pos.z) > 18.0f);
                wantCardDash = true;
            } else if (isSupportGen) {
                // Empress Xuan Yu Support positioning: follow wounded fellow Generals / Tanks within 185u Sanctuary Aura!
                Unit* anchorUnit = st.woundedGeneral ? st.woundedGeneral : (st.woundedTargetCount > 0 ? st.woundedTargets[0] : nullptr);
                Vec3 anchorPt = anchorUnit ? anchorUnit->pos : st.allyClusterCenter;
                float supMaxX = std::max(WALL_EAST_X + 75.0f, getPlayerDeployMaxX() * 0.44f);
                desiredPos = Vec3(std::clamp(anchorPt.x - 68.0f, WALL_EAST_X + 36.0f, supMaxX), 0.0f, anchorPt.z);
                if (targetEnemy) {
                    float dtZ = std::hypot(targetEnemy->pos.x - gen->pos.x, targetEnemy->pos.z - gen->pos.z);
                    if (dtZ < 64.0f && st.vanguardCount > 0) {
                        desiredPos = Vec3(std::max(WALL_EAST_X + 36.0f, targetEnemy->pos.x - 118.0f), 0.0f, anchorPt.z);
                    }
                }
                if (std::hypot(desiredPos.x - gen->pos.x, desiredPos.z - gen->pos.z) > 26.0f) {
                    wantMove = true;
                }
            } else if (targetEnemy) {
                float distToTarget = std::hypot(targetEnemy->pos.x - gen->pos.x, targetEnemy->pos.z - gen->pos.z);
                float strikeReach = std::max(gen->meleeRange, 28.0f);
                if (isRangedHero) {
                    float idealR = std::clamp(strikeReach * 0.72f, 88.0f, 165.0f);
                    if (distToTarget > strikeReach * 0.90f) {
                        desiredPos = Vec3(std::max(WALL_EAST_X + 42.0f, targetEnemy->pos.x - idealR), 0.0f, targetEnemy->pos.z);
                        wantMove = true;
                        wantCardDash = (distToTarget > 200.0f);
                    } else if (distToTarget < 48.0f && st.vanguardCount > 0) {
                        desiredPos = Vec3(std::max(WALL_EAST_X + 42.0f, targetEnemy->pos.x - idealR), 0.0f, gen->pos.z);
                        wantMove = true;
                    }
                } else {
                    if (distToTarget > strikeReach + 4.0f) {
                        desiredPos = targetEnemy->pos;
                        wantMove = true;
                        wantCardDash = (distToTarget > 175.0f);
                    }
                }
            } else {
                float roleZ = (gRole == UnitRoleCat::Control) ? -45.0f : ((gRole == UnitRoleCat::SubDps) ? 45.0f : 0.0f);
                desiredPos = Vec3(std::clamp(WALL_EAST_X + (isRangedHero ? 110.0f : 155.0f), WALL_EAST_X + 75.0f, getPlayerDeployMaxX() * 0.45f), 0.0f, roleZ);
                if (std::hypot(desiredPos.x - gen->pos.x, desiredPos.z - gen->pos.z) > 26.0f) {
                    wantMove = true;
                    wantCardDash = (std::hypot(desiredPos.x - gen->pos.x, desiredPos.z - gen->pos.z) > 165.0f);
                }
            }

            if (!wantMove) {
                landHeroFromCardForm(gen);
                continue;
            }

            float rad = getUnitCollisionRadius(gen);
            float safeMinZ = std::max(getFieldMinZ() + 48.0f, -120.0f);
            float safeMaxZ = std::min(getFieldMaxZ() - 48.0f,  120.0f);
            float maxAiX   = std::min(getPlayerDeployMaxX() - 24.0f, std::max(st.frontlineAllyX + 55.0f, WALL_EAST_X + 225.0f));
            if (bossUnitPtr && !bossUnitPtr->isDead && bossUnitPtr->pos.x <= getPlayerDeployMaxX() + 140.0f) {
                maxAiX = std::max(maxAiX, getPlayerDeployMaxX() - 12.0f);
            }
            desiredPos.x = std::clamp(desiredPos.x, WALL_EAST_X + 24.0f, maxAiX);
            desiredPos.z = std::clamp(desiredPos.z, safeMinZ, safeMaxZ);
            if (!gen->isFlying && !wantCardDash) {
                snapToDryLand(desiredPos, rad, (desiredPos.x >= gen->pos.x) ? 1.0f : -1.0f);
            }

            float dx = desiredPos.x - gen->pos.x;
            float dz = desiredPos.z - gen->pos.z;
            float d = std::hypot(dx, dz);
            if (d <= 6.0f) {
                landHeroFromCardForm(gen);
                continue;
            }

            float dirX = dx / d;
            float dirZ = dz / d;
            float spd = gen->moveSpeed * (gen->isBuffedByBanner ? 1.25f : 1.0f)
                      * (gen->slowTimer > 0.0f ? std::clamp(gen->slowRatio, 0.35f, 1.0f) : 1.0f);
            if (gen->type == UnitType::HeroChronoTraveler && wantCardDash) {
                if (!gen->isCardFlightForm) {
                    spawnSparks(gen->pos + Vec3(0, 10, 0), Color4(0.38f, 0.96f, 1.0f), 10);
                }
                gen->isCardFlightForm = true;
                gen->pos.y = 4.2f + std::sin(gen->animTime * 6.0f) * 0.45f;
                spd *= 2.85f;
            } else {
                landHeroFromCardForm(gen);
            }

            float step = std::min(d, spd * effectiveDt);
            float nextX = std::clamp(gen->pos.x + dirX * step, WALL_EAST_X + 18.0f, maxAiX);
            float nextZ = std::clamp(gen->pos.z + dirZ * step, safeMinZ, safeMaxZ);
            if (!gen->isFlying && !gen->isCardFlightForm) {
                if (!isBlockedByTerrain(nextX, nextZ, rad)) {
                    gen->pos.x = nextX;
                    gen->pos.z = nextZ;
                } else if (!isBlockedByTerrain(nextX, gen->pos.z, rad)) {
                    gen->pos.x = nextX;
                } else if (!isBlockedByTerrain(gen->pos.x, nextZ, rad)) {
                    gen->pos.z = nextZ;
                }
                enforceDryLandPosition(gen, dirX);
            } else {
                gen->pos.x = nextX;
                gen->pos.z = nextZ;
            }
            gen->guardPos = Vec3(gen->pos.x, 0.0f, gen->pos.z);
            gen->hasPlayerHoldPos = true;
            gen->state = UnitState::Move;
            gen->rotationY = -std::atan2(dirZ, dirX) * 57.29578f;
        }
    }

    void autoCastGeneralSkills(const AutoBattleSituation& st) {
        if (st.enemyCount == 0) return;
        std::vector<Unit*> gens = getLivingGenerals();
        for (Unit* gen : gens) {
            if (!gen || gen->isDead || gen->heroIntroTimer > 0.0f) continue;

            int near160 = 0;
            int mid240 = 0;
            bool bossInReach = false;
            for (const auto& z : zombies) {
                if (!z || z->isDead || z->isDespawned) continue;
                float d = std::hypot(z->pos.x - gen->pos.x, z->pos.z - gen->pos.z);
                if (d <= 160.0f) near160++;
                if (d <= 240.0f) mid240++;
                if ((z->isBoss() || z->isMiniBoss()) && d <= 220.0f && !isBossInPhaseTransition) bossInReach = true;
            }

            int woundedNear = 0;
            for (const auto& def : defenders) {
                if (!def || def->isDead || def->isDespawned || def->type == UnitType::ExplosiveBarrel) continue;
                if (def->currentHp < def->maxHp * 0.78f &&
                    std::hypot(def->pos.x - gen->pos.x, def->pos.z - gen->pos.z) <= 180.0f) {
                    woundedNear++;
                }
            }

            int hostileProj = (int)meteorWarnings.size();
            for (const auto& p : activeProjectiles) {
                if (!p.isFromDefender) hostileProj++;
            }

            if (gen->generalSkillCd[2] <= 0.0f) {
                bool useUlt = (gen->type == UnitType::HeroLordDave && st.enemyCount >= 5) ||
                              (gen->type == UnitType::HeroYume && (woundedNear >= 2 || bossInReach || st.dangerNearCastle || mid240 >= 4)) ||
                              (mid240 >= 4) ||
                              bossInReach ||
                              (st.dangerNearCastle && st.enemyCount >= 3);
                if (useUlt && activateGeneralSkill(2, gen, true)) continue;
            }

            if (gen->generalSkillCd[1] <= 0.0f) {
                bool wantRally = (woundedNear >= 2) ||
                                 (gen->currentHp < gen->maxHp * 0.72f) ||
                                 ((gen->type == UnitType::HeroEmpressXuanYu || gen->type == UnitType::HeroYume) && woundedNear >= 1) ||
                                 (gen->type == UnitType::HeroYume && st.combatDefenders >= 2) ||
                                 (gen->type == UnitType::HeroChronoTraveler && (hostileProj >= 2 || near160 >= 3)) ||
                                 (gen->type == UnitType::HeroGrimIronbeard && castleHp < castleMaxHp * 0.85f) ||
                                 (st.combatDefenders >= 4 && near160 >= 3);
                if (wantRally && activateGeneralSkill(1, gen, true)) continue;
            }

            if (gen->generalSkillCd[0] <= 0.0f) {
                bool useOffense = (near160 >= 2) ||
                                  (near160 >= 1 && (bossInReach || st.dangerNearCastle)) ||
                                  ((gen->type == UnitType::HeroEmpressXuanYu || gen->type == UnitType::HeroYume) && woundedNear >= 1) ||
                                  (gen->type == UnitType::HeroYume && st.combatDefenders >= 3) ||
                                  (gen->type == UnitType::HeroChronoTraveler && mid240 >= 2);
                if (useOffense) activateGeneralSkill(0, gen, true);
            }
        }
    }

    void autoSmartDeploy(const AutoBattleSituation& st, const UpgradeManager* upgrades) {
        int bestIdx = -1;
        float bestScore = 0.0f;
        int bestEffCost = 0;
        Vec3 bestPos(WALL_EAST_X + 80.0f, 0.0f, 0.0f);

        float futurePriorityScore = 0.0f;
        int futurePriorityCost = 0;

        int targetHaulers = (isEndlessMode || isFarmDomainMode) ? 5 : ((currentStage <= 3) ? 3 : 4);
        int targetMints   = (isEndlessMode || isFarmDomainMode) ? 3 : 2;
        bool emergencyWall = (st.dangerNearCastle && st.combatDefenders < 2);

        // Pre-check if an Economy unit should be deployed FIRST before Combat attackers!
        bool ecoUnitPendingSoon = false;
        if (!emergencyWall && (st.oreHaulerCount + st.mintStewardCount < 3)) {
            for (size_t i = 0; i < deck.size(); i++) {
                const auto& c = deck[i];
                bool usable = upgrades ? upgrades->isUnitInBattleLoadout(c.type) : (c.unlockStage <= 1);
                if (!usable) continue;
                bool isH = IsOreHaulerType(c.type) && !oreMines.empty() && st.oreHaulerCount < std::min(2, targetHaulers);
                bool isM = (c.type == UnitType::TreasuryMint || IsShopEcoStewardUnit(c.type) || c.type == UnitType::SubMaiden20) && st.mintStewardCount < 1;
                if (!isH && !isM) continue;
                int eCost = upgrades ? upgrades->getEffectiveCost(c.type, c.cost) : c.cost;
                if (eCost <= gold + 350 && c.currentCd <= 2.4f) {
                    ecoUnitPendingSoon = true;
                    break;
                }
            }
        }

        for (size_t i = 0; i < deck.size(); i++) {
            const auto& card = deck[i];
            bool usable = upgrades ? upgrades->isUnitInBattleLoadout(card.type) : (card.unlockStage <= 1);
            if (!usable) continue;
            if (card.type == UnitType::ColossusCyclops && !isEndlessMode && !isFarmDomainMode && currentStage < 81) continue;
            if (IsGeneralUnitType(card.type) && (countLivingDefendersOfType(card.type) >= 1 || (int)getLivingGenerals().size() >= UpgradeManager::MAX_LOADOUT_GENERALS)) continue;
            if (IsWuVillageUnit(card.type) && countLivingDefendersOfType(card.type) >= 1) continue;

            bool isHauler = IsOreHaulerType(card.type);
            bool isMint = (card.type == UnitType::TreasuryMint || IsShopEcoStewardUnit(card.type) || card.type == UnitType::SubMaiden20);
            if (isHauler && oreMines.empty()) continue;

            if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(card.type)) {
                int uQty = upgrades ? upgrades->getUnitDeployCount(card.type) : 1;
                if (!canSummonUltimate(card.type, uQty)) continue;
            }

            int effCost = upgrades ? upgrades->getEffectiveCost(card.type, card.cost) : card.cost;
            // Avoid accidentally triggering 100k+ Capitalist Tax Rebellion unless gold reserve is ample
            if (effCost >= 100000 && gold < effCost * 2) continue;

            // Hold off non-economy attackers briefly until opening Money-Makers are placed!
            if (ecoUnitPendingSoon && !isHauler && !isMint) continue;

            float tierWeight = 1.0f + (float)static_cast<int>(GetUnitTierRank(card.type)) * 0.45f;
            float stageBias = 1.0f + (float)std::min(90, card.unlockStage) * 0.035f;
            float score = 20.0f * tierWeight * stageBias + std::min(48.0f, std::sqrt((float)std::max(1, effCost)) * 0.75f);
            Vec3 candidatePos(WALL_EAST_X + 70.0f, 0.0f, st.bestThreatZ);

            bool isSiegeStrike = (card.type == UnitType::Cannonball || card.type == UnitType::ExplosiveBarrel || card.type == UnitType::ColossusCyclops);
            bool isUltimate = (GetUltimateTroopSpec(card.type) != nullptr);
            UnitRoleCat cRole = GetUnitKuroRoleInfo(card.type).category;
            bool isHealerSup = isAutoSupportHealerCard(card.type) || (cRole == UnitRoleCat::Support);

            if (isHauler) {
                if (emergencyWall) {
                    score = -900.0f;
                } else if (st.oreHaulerCount < targetHaulers) {
                    score += (st.oreHaulerCount < 2 ? 1050.0f : 650.0f) - (float)st.oreHaulerCount * 45.0f;
                } else {
                    score = -900.0f;
                }
                const auto& mine = oreMines[(size_t)(st.oreHaulerCount % (int)oreMines.size())];
                float hx = std::clamp(mine.pos.x - 16.0f, WALL_EAST_X + 35.0f, getPlayerDeployMaxX() - 35.0f);
                float hz = std::clamp(mine.pos.z + (float)((st.oreHaulerCount % 3) - 1) * 14.0f, getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f);
                candidatePos = Vec3(hx, 0.0f, hz);
            } else if (isMint) {
                if (!emergencyWall && st.mintStewardCount < targetMints) {
                    score += (st.mintStewardCount == 0 ? 960.0f : 620.0f);
                } else {
                    score = -900.0f;
                }
                float mz = (st.mintStewardCount % 2 == 0) ? -120.0f : 120.0f;
                candidatePos = Vec3(WALL_EAST_X + 68.0f, 0.0f, std::clamp(mz, getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f));
            } else if (IsGeneralUnitType(card.type)) {
                score += (st.combatDefenders >= 2 || st.dangerNearCastle) ? 460.0f : 290.0f;
                if (card.type == UnitType::HeroChronoTraveler || card.type == UnitType::HeroEmpressXuanYu ||
                    card.type == UnitType::HeroGrimIronbeard || card.type == UnitType::HeroLordDave ||
                    card.type == UnitType::HeroYume) {
                    score += 85.0f;
                }
                float gx = (card.type == UnitType::HeroEmpressXuanYu || card.type == UnitType::HeroYume ||
                            (IsOffBannerGeneral(card.type) && GetUnitKuroRoleInfo(card.type).category == UnitRoleCat::Support))
                    ? std::clamp(std::min(st.allyClusterCenter.x - 65.0f, st.frontlineAllyX - 95.0f),
                                 WALL_EAST_X + 34.0f, std::max(WALL_EAST_X + 60.0f, getPlayerDeployMaxX() * 0.42f))
                    : std::clamp(st.frontlineAllyX - 35.0f, WALL_EAST_X + 42.0f, getPlayerDeployMaxX() - 25.0f);
                candidatePos = Vec3(gx, 0.0f, st.bestThreatZ);
            } else if (isSiegeStrike) {
                if (st.enemyCount == 0 || (st.bestClusterCount < 3 && st.bossEnemies == 0)) {
                    score = -900.0f;
                } else if (card.type == UnitType::ColossusCyclops && ((st.bossEnemies == 0 && st.enemyCount < 18) || gold < effCost + 1500)) {
                    score = -900.0f;
                } else {
                    score += 250.0f + std::min(160.0f, (float)st.bestClusterCount * 22.0f);
                    if (st.bossEnemies > 0) score += 70.0f;
                }
                candidatePos = Vec3(std::clamp(st.bestClusterPos.x - 8.0f, WALL_EAST_X + 36.0f, getFieldMaxX() - 25.0f),
                                    0.0f,
                                    std::clamp(st.bestClusterPos.z, getFieldMinZ() + 20.0f, getFieldMaxZ() - 20.0f));
            } else if (isUltimate) {
                score += (st.bossEnemies > 0 || st.enemyCount >= 6) ? 380.0f : 190.0f;
                float ux = std::clamp(st.frontlineAllyX + 10.0f, WALL_EAST_X + 60.0f, getPlayerDeployMaxX() - 20.0f);
                candidatePos = Vec3(ux, 0.0f, st.bestThreatZ);
            } else if (isHealerSup) {
                int maxDesiredSup = std::max(2, st.combatDefenders / 3);
                if (st.woundedAllies >= 1 || (st.combatDefenders >= 2 && st.supportCount < maxDesiredSup)) {
                    score += 235.0f;
                } else if (st.supportCount >= maxDesiredSup + 1) {
                    score = -500.0f;
                }
                float sx = std::clamp(st.allyClusterCenter.x - 45.0f, WALL_EAST_X + 46.0f, getPlayerDeployMaxX() - 35.0f);
                candidatePos = Vec3(sx, 0.0f, std::clamp(st.allyClusterCenter.z, getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f));
            } else if (cRole == UnitRoleCat::Control) {
                int maxDesiredCtl = std::max(2, st.combatDefenders / 4);
                if (st.controlCount < maxDesiredCtl || st.enemyCount >= 5 || st.bossEnemies > 0) score += 210.0f;
                if (st.combatDefenders >= 4 && st.tankCount == 0) score -= 110.0f;
                float cx = std::clamp(st.frontlineAllyX - 92.0f, WALL_EAST_X + 42.0f, getPlayerDeployMaxX() - 38.0f);
                float laneJitter = (float)((autoLaneCursor % 3) - 1) * 28.0f;
                candidatePos = Vec3(cx, 0.0f, std::clamp(st.bestThreatZ + laneJitter, getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f));
            } else if (cRole == UnitRoleCat::SubDps || card.category == CardCategory::Ranged) {
                if (st.flyingEnemies > 0) score += 240.0f;
                if (st.subDpsCount < std::max(2, st.combatDefenders / 4)) score += 180.0f;
                if (st.combatDefenders >= 4 && st.tankCount == 0) score -= 130.0f;
                float rx = std::clamp(st.frontlineAllyX - 115.0f, WALL_EAST_X + 42.0f, getPlayerDeployMaxX() - 40.0f);
                float laneJitter = (float)((autoLaneCursor % 3) - 1) * 32.0f;
                candidatePos = Vec3(rx, 0.0f, std::clamp(st.bestThreatZ + laneJitter, getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f));
            } else if (cRole == UnitRoleCat::Tank) {
                if (st.tankCount < std::max(2, st.combatDefenders / 3) || st.dangerNearCastle || st.tankCount <= st.subDpsCount) {
                    score += 225.0f;
                }
                if (st.dangerNearCastle) score += 145.0f;
                float vx = (st.enemyCount > 0)
                    ? std::clamp(std::min(getPlayerDeployMaxX() - 18.0f, st.bestThreatX - 38.0f), WALL_EAST_X + 28.0f, getPlayerDeployMaxX() - 15.0f)
                    : std::clamp(WALL_EAST_X + 148.0f, WALL_EAST_X + 40.0f, getPlayerDeployMaxX() - 25.0f);
                float laneJitter = (float)((autoLaneCursor % 3) - 1) * 26.0f;
                candidatePos = Vec3(vx, 0.0f, std::clamp(st.bestThreatZ + laneJitter, getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f));
            } else {
                // Main DPS Strikers / Cavalry / Assassins
                if (st.mainDpsCount < std::max(2, st.combatDefenders / 3) || st.bossEnemies > 0) score += 205.0f;
                if (st.tankCount == 0 && !st.dangerNearCastle) score -= 60.0f;
                float vx = (st.enemyCount > 0)
                    ? std::clamp(std::min(getPlayerDeployMaxX() - 18.0f, st.bestThreatX - 50.0f), WALL_EAST_X + 28.0f, getPlayerDeployMaxX() - 15.0f)
                    : std::clamp(WALL_EAST_X + 132.0f, WALL_EAST_X + 40.0f, getPlayerDeployMaxX() - 25.0f);
                float laneJitter = (float)((autoLaneCursor % 3) - 1) * 28.0f;
                candidatePos = Vec3(vx, 0.0f, std::clamp(st.bestThreatZ + laneJitter, getFieldMinZ() + 24.0f, getFieldMaxZ() - 24.0f));
            }

            // Population throttle (300 field cap to prevent lag)
            bool isSingleCard = (card.type == UnitType::Cannonball || card.type == UnitType::ExplosiveBarrel ||
                                 card.type == UnitType::ColossusCyclops || IsGeneralUnitType(card.type) ||
                                 IsWuVillageUnit(card.type));
            bool isConsumableOrSacrifice = (card.type == UnitType::Cannonball || card.type == UnitType::ExplosiveBarrel || isUltimate);
            if (!isConsumableOrSacrifice && countLivingDefenders() >= MAX_FIELD_DEFENDERS) {
                continue;
            }
            if (defenders.size() >= 80 && !isSingleCard && !isUltimate && score < 290.0f) {
                score -= 220.0f;
            }
            if (st.enemyCount == 0 && st.combatDefenders >= 20 && !isHauler && !isMint && !IsGeneralUnitType(card.type)) {
                score -= 350.0f;
            }

            if (score <= 0.0f) continue;

            if (card.currentCd <= 0.0f && effCost <= gold) {
                if (score > bestScore) {
                    bestScore = score;
                    bestIdx = (int)i;
                    bestEffCost = effCost;
                    bestPos = candidatePos;
                }
            } else if (card.currentCd <= 2.2f && effCost > gold && effCost <= (int)((float)gold * 1.75f)) {
                if (score > futurePriorityScore) {
                    futurePriorityScore = score;
                    futurePriorityCost = effCost;
                }
            }
        }

        if (bestIdx < 0) return;

        // Briefly save gold for a much stronger priority pick if castle is completely safe
        if (!st.dangerNearCastle && st.combatDefenders >= 4 && gold < 3000 &&
            futurePriorityCost > gold && futurePriorityScore > bestScore * 1.45f) {
            return;
        }

        auto& chosen = deck[bestIdx];
        bool allowEnemyZone = (chosen.type == UnitType::Cannonball || chosen.type == UnitType::ExplosiveBarrel || chosen.type == UnitType::ColossusCyclops);
        bestPos.x = std::clamp(bestPos.x, WALL_EAST_X + 20.0f, allowEnemyZone ? (getFieldMaxX() - 20.0f) : (getPlayerDeployMaxX() - 12.0f));
        bestPos.z = std::clamp(bestPos.z, getFieldMinZ() + 18.0f, getFieldMaxZ() - 18.0f);
        if (!isPlayableDeployPos(bestPos.x, bestPos.z, allowEnemyZone)) return;

        if (chosen.type != UnitType::Cannonball && chosen.type != UnitType::ExplosiveBarrel && isOverWater(bestPos.x, bestPos.z, 8.0f)) {
            const UltimateTroopSpec* uFly = GetUltimateTroopSpec(chosen.type);
            bool cardIsFlying = (chosen.type == UnitType::SkyRider || chosen.type == UnitType::Valkyrie || chosen.type == UnitType::ArcaneAirship || (uFly && uFly->isFlying));
            if (const ExtraTroopSpec* esp = GetExtraTroopSpec(chosen.type)) cardIsFlying = esp->isFlying;
            if (!cardIsFlying) {
                snapToDryLand(bestPos, 8.0f, 1.0f);
            }
        }

        gold = std::max(0, gold - bestEffCost);
        if (chosen.type == UnitType::Cannonball) {
            queueSiegeLaunch(true, bestPos.x, bestPos.z, upgrades);
        } else if (chosen.type == UnitType::ExplosiveBarrel) {
            queueSiegeLaunch(false, bestPos.x, bestPos.z, upgrades);
        } else {
            spawnDefender(chosen.type, bestPos.x, bestPos.z, upgrades);
        }
        chosen.currentCd = chosen.cooldown;
        chosen.isBatchCooldown = false;
        autoLaneCursor++;
    }

    void autoCommandSoldiers(const AutoBattleSituation& st) {
        float safeMinZ = std::max(getFieldMinZ() + 42.0f, -120.0f);
        float safeMaxZ = std::min(getFieldMaxZ() - 42.0f,  120.0f);
        float maxAiX = std::min(getPlayerDeployMaxX() - 22.0f, std::max(st.frontlineAllyX + 75.0f, WALL_EAST_X + 245.0f));
        if (bossUnitPtr && !bossUnitPtr->isDead && bossUnitPtr->pos.x <= getPlayerDeployMaxX() + 100.0f) {
            maxAiX = std::max(maxAiX, getPlayerDeployMaxX() - 12.0f);
        }

        float frontAnchorX = (st.enemyCount > 0 && st.westernmostEnemy)
            ? std::clamp(st.westernmostEnemy->pos.x - 22.0f, WALL_EAST_X + 40.0f, maxAiX)
            : std::clamp(WALL_EAST_X + 145.0f, WALL_EAST_X + 75.0f, getPlayerDeployMaxX() * 0.44f);

        int tankSlot = 0;
        int mainDpsSlot = 0;
        int subDpsSlot = 0;
        int controlSlot = 0;
        int supportSlot = 0;

        for (auto& def : defenders) {
            if (!def || def->isDead || def->isDespawned) continue;
            bool isBacklineHealGen = (def->type == UnitType::HeroEmpressXuanYu || def->type == UnitType::HeroYume ||
                                      (IsOffBannerGeneral(def->type) && GetUnitKuroRoleInfo(def->type).category == UnitRoleCat::Support));
            if (def->isGeneralUnit() && !isBacklineHealGen) continue;
            if (isBacklineHealGen && def.get() == getActiveGeneral() && activeWasdTimer > 0.0f) continue;
            if (IsOreHaulerType(def->type) || def->type == UnitType::TreasuryMint ||
                def->type == UnitType::ExplosiveBarrel || def->type == UnitType::ColossusCyclops) continue;
            if (def->hypnoTimer > 0.0f || def->stunTimer > 0.0f || def->isDeployingMarch) continue;
            // Respect explicit manual selection, non-AI player orders, or persistent player-pinned position
            if (def->isSelected || (def->hasCommandOrder && !def->aiAutoOrder) || def->playerPinnedPos || def->manualCommandHoldTimer > 0.0f) continue;

            UnitRoleCat uRole = GetUnitKuroRoleInfo(def->type).category;
            bool isSupport = (isBacklineHealGen || def->tacticalBuffRole > 0 ||
                              isAutoSupportHealerCard(def->type) || uRole == UnitRoleCat::Support);
            bool isControl = (!isSupport && uRole == UnitRoleCat::Control);
            bool isSubDps  = (!isSupport && !isControl && (uRole == UnitRoleCat::SubDps || def->meleeRange > 70.0f));
            bool isTank    = (!isSupport && !isControl && !isSubDps && uRole == UnitRoleCat::Tank);
            bool isMainDps = (!isSupport && !isControl && !isSubDps && !isTank);

            // Nearest relevant ground/target enemy to this unit
            Unit* nearThreat = nullptr;
            float nearDist = 1.0e9f;
            for (const auto& z : zombies) {
                if (!z || z->isDead || z->isDespawned) continue;
                if (z.get() == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) continue;
                float d = std::hypot(z->pos.x - def->pos.x, z->pos.z - def->pos.z);
                if (d < nearDist) {
                    nearDist = d;
                    nearThreat = z.get();
                }
            }

            // Never pull a melee Tank/MainDps off a target it is already actively swinging at unless peeling backline emergency
            if ((isTank || isMainDps) && def->state == UnitState::Attack && nearThreat &&
                nearDist <= std::max(def->meleeRange + 14.0f, 44.0f) && !(st.backlinerThreat && isTank && (tankSlot % 3 == 0))) {
                if (isTank) tankSlot++; else mainDpsSlot++;
                continue;
            }

            Vec3 desired = def->pos;
            bool wantMove = false;
            bool keepDist = false;

            if (isSupport) {
                // ROLE 5 (SUPPORT): Pair across wounded Allies & Generals, maintaining safe Aura screen behind Tanks
                int sIdx = supportSlot++;
                Unit* pairTarget = (st.woundedTargetCount > 0)
                    ? st.woundedTargets[sIdx % st.woundedTargetCount]
                    : st.woundedGeneral;
                Vec3 anchor = pairTarget ? pairTarget->pos : st.allyClusterCenter;
                float zOff = isBacklineHealGen ? 0.0f : (float)((sIdx % 5) - 2) * 24.0f;
                float rearLead = isBacklineHealGen ? 68.0f : 34.0f;
                float maxSupX = isBacklineHealGen
                    ? std::max(WALL_EAST_X + 68.0f, std::min(frontAnchorX - 85.0f, getPlayerDeployMaxX() * 0.42f))
                    : std::max(WALL_EAST_X + 60.0f, frontAnchorX - 20.0f);
                float targetX = std::clamp(anchor.x - rearLead, WALL_EAST_X + 34.0f, maxSupX);
                keepDist = (pairTarget != nullptr); // Finish marching next to wounded ally before stopping to cast!
                if (nearThreat && nearDist < (isBacklineHealGen ? 72.0f : 56.0f) && st.vanguardCount > 0) {
                    targetX = std::max(WALL_EAST_X + 34.0f, nearThreat->pos.x - (isBacklineHealGen ? 120.0f : 95.0f));
                    keepDist = true;
                }
                desired = Vec3(targetX, 0.0f, anchor.z + zOff);
                wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > (keepDist ? 22.0f : 38.0f));
            } else if (isControl) {
                // ROLE 4 (CROWD CONTROL): Anchor mid-guard behind Tanks to Chill/Stun waves & peel backline divers
                int cIdx = controlSlot++;
                float zOff = (float)((cIdx % 5) - 2) * 26.0f;
                bool isRangedCtrl = (def->meleeRange > 70.0f);
                float idealRange = isRangedCtrl ? std::clamp(def->meleeRange * 0.72f, 80.0f, 165.0f) : 34.0f;
                if (isRangedCtrl && nearThreat && nearDist < 54.0f && st.vanguardCount > 0) {
                    desired = Vec3(std::clamp(nearThreat->pos.x - idealRange, WALL_EAST_X + 36.0f, maxAiX), 0.0f,
                                   nearThreat->pos.z + (cIdx % 2 == 0 ? 30.0f : -30.0f));
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 20.0f);
                    keepDist = true;
                } else if (st.backlinerThreat && (cIdx % 2 == 0)) {
                    desired = Vec3(std::clamp(st.backlinerThreat->pos.x - (isRangedCtrl ? idealRange * 0.8f : 12.0f), WALL_EAST_X + 36.0f, maxAiX),
                                   0.0f, st.backlinerThreat->pos.z);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 26.0f);
                } else if (st.enemyCount > 0 && st.westernmostEnemy && (!isRangedCtrl || nearDist > def->meleeRange * 0.94f)) {
                    desired = Vec3(std::clamp(st.bestClusterPos.x - idealRange, WALL_EAST_X + 42.0f, maxAiX),
                                   0.0f, st.bestClusterPos.z + zOff * 0.6f);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 32.0f);
                } else if (st.enemyCount == 0) {
                    desired = Vec3(std::clamp(frontAnchorX - 62.0f, WALL_EAST_X + 45.0f, maxAiX - 35.0f), 0.0f, zOff);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 34.0f);
                }
            } else if (isSubDps) {
                // ROLE 3 (RANGED / SUB-DPS): Fire safely behind Tanks, kite encroaching zombies, step up into volley range
                int rIdx = subDpsSlot++;
                float zOff = (float)((rIdx % 7) - 3) * 24.0f;
                float idealRange = std::clamp(def->meleeRange * 0.74f, 82.0f, 175.0f);
                if (nearThreat && nearDist < 58.0f && def->meleeRange > 95.0f && st.vanguardCount > 0) {
                    float safeX = std::clamp(nearThreat->pos.x - idealRange, WALL_EAST_X + 36.0f, maxAiX);
                    float safeZ = (std::abs(def->pos.z - nearThreat->pos.z) < 18.0f)
                        ? (nearThreat->pos.z + (rIdx % 2 == 0 ? 32.0f : -32.0f))
                        : def->pos.z;
                    desired = Vec3(safeX, 0.0f, safeZ);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 20.0f);
                    keepDist = true;
                } else if (st.enemyCount > 0 && st.westernmostEnemy && nearDist > def->meleeRange * 0.96f) {
                    float fireX = std::clamp(st.westernmostEnemy->pos.x - idealRange, WALL_EAST_X + 42.0f, maxAiX);
                    desired = Vec3(fireX, 0.0f, st.westernmostEnemy->pos.z + zOff);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 34.0f);
                } else if (st.enemyCount == 0) {
                    float stageX = std::clamp(frontAnchorX - 72.0f, WALL_EAST_X + 45.0f, maxAiX - 40.0f);
                    desired = Vec3(stageX, 0.0f, zOff);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 36.0f);
                }
            } else if (isTank) {
                // ROLE 1 (TANK): Hold frontline shield wall & peel enemies reaching Support/Ranged/Control backliners
                int tIdx = tankSlot++;
                float zOff = (float)((tIdx % 5) - 2) * 24.0f;
                if (st.enemyCount > 0) {
                    Unit* target = nullptr;
                    if (st.backlinerThreat && (tIdx % 3 == 0)) {
                        target = st.backlinerThreat;
                    } else if (st.westernmostEnemy && (st.dangerNearCastle || st.westernmostEnemy->pos.x < def->pos.x - 16.0f)) {
                        target = st.westernmostEnemy;
                    } else if (nearThreat && nearDist > def->visionRange * 0.92f) {
                        target = nearThreat;
                    } else if (def->state == UnitState::Idle && st.westernmostEnemy) {
                        target = st.westernmostEnemy;
                    }
                    if (target) {
                        float wallX = std::clamp(target->pos.x - 10.0f, WALL_EAST_X + 32.0f, maxAiX);
                        desired = Vec3(wallX, 0.0f, target->pos.z + zOff * 0.55f);
                        wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 28.0f);
                    }
                } else {
                    desired = Vec3(frontAnchorX + 12.0f + (float)(tIdx / 5) * 16.0f, 0.0f, zOff);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 34.0f);
                }
            } else {
                // ROLE 2 (MAIN DPS): Fight behind/flank Tank line, dive priority threats/Bosses & assist Castle defense
                int mIdx = mainDpsSlot++;
                float zOff = (float)((mIdx % 7) - 3) * 20.0f;
                if (st.enemyCount > 0) {
                    Unit* target = nullptr;
                    if (st.westernmostEnemy && st.westernmostEnemy->pos.x < def->pos.x - 24.0f &&
                        (st.dangerNearCastle || st.westernmostEnemy->pos.x < st.frontlineAllyX - 18.0f)) {
                        target = st.westernmostEnemy;
                    } else if (st.backlinerThreat && st.tankCount == 0) {
                        target = st.backlinerThreat;
                    } else if (nearThreat && nearDist > def->visionRange * 0.92f) {
                        target = nearThreat;
                    } else if (def->state == UnitState::Idle && st.westernmostEnemy) {
                        target = st.westernmostEnemy;
                    }
                    if (target) {
                        float engageX = std::clamp(target->pos.x - 16.0f, WALL_EAST_X + 34.0f, maxAiX);
                        desired = Vec3(engageX, 0.0f, target->pos.z + zOff * 0.7f);
                        wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 30.0f);
                    }
                } else {
                    desired = Vec3(frontAnchorX - 10.0f + (float)(mIdx / 7) * 18.0f, 0.0f, zOff);
                    wantMove = (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) > 36.0f);
                }
            }

            if (!wantMove) continue;

            desired.x = std::clamp(desired.x, WALL_EAST_X + 26.0f, maxAiX);
            desired.z = std::clamp(desired.z, safeMinZ, safeMaxZ);
            if (!def->isFlying) {
                snapToDryLand(desired, getUnitCollisionRadius(def.get()), (desired.x >= def->pos.x) ? 1.0f : -1.0f);
            }

            if (def->hasCommandOrder && def->aiAutoOrder &&
                std::hypot(desired.x - def->commandTargetPos.x, desired.z - def->commandTargetPos.z) < 40.0f &&
                def->aiKeepDistance == keepDist) {
                continue;
            }
            if (std::hypot(desired.x - def->pos.x, desired.z - def->pos.z) <= 26.0f) continue;

            def->hasCommandOrder = true;
            def->aiAutoOrder = true;
            def->aiKeepDistance = keepDist;
            def->isDeployingMarch = false;
            def->focusEnemyTarget = nullptr;
            def->hasPlayerHoldPos = true;
            def->commandTargetPos = desired;
            def->guardPos = desired;
            def->marchStuckTimer = 0.0f;
        }
    }

    void updateAutoCommander(float effectiveDt, const UpgradeManager* upgrades) {
        if (!isAutoBattle || isPaused || isStageWon || isStageLost || isStageIntro) return;
        AutoBattleSituation st = analyzeAutoBattleSituation();
        autoPilotAllGenerals(effectiveDt, st);
        autoSkillTimer -= effectiveDt;
        if (autoSkillTimer <= 0.0f) {
            autoSkillTimer = 0.25f;
            autoCastGeneralSkills(st);
        }
        autoCommandTimer -= effectiveDt;
        if (autoCommandTimer <= 0.0f) {
            autoCommandTimer = st.dangerNearCastle ? 0.42f : 0.65f;
            autoCommandSoldiers(st);
        }
        autoDeployTimer -= effectiveDt;
        if (autoDeployTimer <= 0.0f) {
            autoDeployTimer = st.dangerNearCastle ? 0.35f : 0.55f;
            autoSmartDeploy(st, upgrades);
        }
    }

    void updateAutoGeneralsOnly(float effectiveDt) {
        if (isAutoBattle || !isAutoGeneralControl || isPaused || isStageWon || isStageLost || isStageIntro) return;
        if (!hasAnyLivingGeneral()) return;
        AutoBattleSituation st = analyzeAutoBattleSituation();
        autoPilotAllGenerals(effectiveDt, st);
        autoGeneralSkillTimer -= effectiveDt;
        if (autoGeneralSkillTimer <= 0.0f) {
            autoGeneralSkillTimer = 0.25f;
            autoCastGeneralSkills(st);
        }
    }

    void update(float dt, const UpgradeManager* activeUpgrades = nullptr) {
        if (isPaused || isStageWon || isStageLost) return;
        if (heroSpawnCamTimer > 0.0f) {
            heroSpawnCamTimer = std::max(0.0f, heroSpawnCamTimer - dt);
        }
        if (cameraShakeTimer > 0.0f) {
            cameraShakeTimer = std::max(0.0f, cameraShakeTimer - dt);
        }

        if (isStageIntro) {
            stageIntroTimer += dt;
            for (auto& pz : introPreviewZombies) {
                pz->animTime += dt * 2.2f;
            }
            if (stageIntroBeatStage == 0 && stageIntroTimer >= 2.75f) {
                stageIntroBeatStage = 1;
                audio.playReadyBeat(0);
            } else if (stageIntroBeatStage == 1 && stageIntroTimer >= 3.35f) {
                stageIntroBeatStage = 2;
                audio.playReadyBeat(1);
            } else if (stageIntroBeatStage == 2 && stageIntroTimer >= 3.95f) {
                stageIntroBeatStage = 3;
                audio.playReadyBeat(2);
                audio.playWarHorn();
            } else if (stageIntroTimer >= 4.65f) {
                isStageIntro = false;
                introPreviewZombies.clear();
            }
            return;
        }

        // Single-tier calibrated sub-stepping (0.5x UI = 1.0x real, 1.0x UI = 2.0x real, 10.0x UI = 10.0x real)
        float totalEff = dt * GetEffectiveSimSpeedMultiplier(gameSpeed);
        int subSteps = std::clamp((int)std::ceil(totalEff / 0.042f), 1, 5);
        float stepDt = totalEff / (float)subSteps;
        for (int s = 0; s < subSteps && !isStageWon && !isStageLost && !isPaused; s++) {
            updateSubStep(stepDt, activeUpgrades);
        }

        // Sync skeletal walk phase strictly to true XZ ground displacement per frame (eliminates foot-sliding / conveyor look)
        float effRate = std::max(0.5f, GetEffectiveSimSpeedMultiplier(gameSpeed));
        float blendStep = std::min(1.0f, std::max(0.016f, dt) * 11.0f);
        for (auto& def : defenders) {
            if (!def || def->isDead || def->isDespawned) continue;
            if (!def->hasLastAnimPos) {
                def->lastAnimPos = def->pos;
                def->hasLastAnimPos = true;
            }
            float movedXZ = std::hypot(def->pos.x - def->lastAnimPos.x, def->pos.z - def->lastAnimPos.z);
            def->lastAnimPos = def->pos;
            bool footStepping = (def->state == UnitState::Move && !def->isCardFlightForm && !def->isFlying &&
                                 def->heroIntroTimer <= 0.0f && movedXZ > 0.002f && movedXZ < 120.0f);
            if (footStepping) {
                // 24.0 world units per full L+R stride matches Nene's ~12u leg span at +-30 deg
                def->walkPhase += movedXZ * (6.2831853f / 24.0f);
                if (def->walkPhase > 6283.185f) def->walkPhase -= 6283.185f;
            }
            float expectedFrameStep = std::max(28.0f, def->moveSpeed) * std::max(0.004f, dt) * effRate;
            float targetBlend = footStepping ? std::clamp(movedXZ / expectedFrameStep, 0.28f, 1.0f) : 0.0f;
            def->walkBlend += (targetBlend - def->walkBlend) * blendStep;
        }
    }

    void updateSubStep(float effectiveDt, const UpgradeManager* activeUpgrades = nullptr) {
        stageTimer += effectiveDt;

        // 1. Passive Gold (Tightened military tribute)
        passiveGoldTimer += effectiveDt;
        if (passiveGoldTimer >= PASSIVE_GOLD_INTERVAL) {
            passiveGoldTimer -= PASSIVE_GOLD_INTERVAL;
            int trib = getPassiveGoldAmount();
            gold += trib;
            audio.playGold();
            addFloatingText("+" + std::to_string(trib) + " GOLD (TRIBUTE)", Vec3(CASTLE_WALL_X + 25, 45, 0), Color4(1, 0.85f, 0.2f));
        }

        // 1B. Castle Wall Siege Loader Crew & Projectile Queue
        if (!pendingSiegeLaunches.empty()) {
            isWallLoaderActive = true;
            wallLoaderAnimTimer += effectiveDt * 3.5f;
            auto& req = pendingSiegeLaunches.front();
            req.timer += effectiveDt;
            if (req.timer >= req.loadDuration) {
                if (req.isArtillery) {
                    launchArtillery(req.targetX, req.targetZ, req.upgrades);
                } else {
                    launchThrownBarrel(req.targetX, req.targetZ, req.upgrades);
                }
                pendingSiegeLaunches.erase(pendingSiegeLaunches.begin());
                if (pendingSiegeLaunches.empty()) isWallLoaderActive = false;
            }
        } else {
            isWallLoaderActive = false;
        }

        // 2. Cooldowns
        for (auto& card : deck) {
            if (card.currentCd > 0) {
                card.currentCd = std::max(0.0f, card.currentCd - effectiveDt);
                if (card.currentCd <= 0.0f) {
                    card.currentCd = 0.0f;
                    card.isBatchCooldown = false;
                }
            }
        }

        // 2B. Smart Auto-Battle Commander AI OR Dedicated Deployed-General Auto-Control AI
        if (isAutoBattle) {
            updateAutoCommander(effectiveDt, activeUpgrades);
        } else if (isAutoGeneralControl) {
            updateAutoGeneralsOnly(effectiveDt);
        }

        // Campaign Tactical Preparation Timer before Wave 1 begins
        if (isEndlessMode) {
            if (isEndlessDayBreak) {
                endlessDayBreakTimer -= effectiveDt;
                if (endlessDayBreakTimer <= 0.0f) {
                    isEndlessDayBreak = false;
                    endlessDayBreakTimer = 0.0f;
                    endlessDay++;
                    refreshStageEnvironment();
                    audio.playWarHorn();
                    WeatherCombatMods ew = getActiveWeatherMods();
                    addFloatingText("DAY " + std::to_string(endlessDay) + ": " + std::string(activeEnv.biomeName) + " | " + ew.shortName + " [" + ew.effectSummary + "]",
                                    Vec3(CASTLE_WALL_X + 80.0f, 45.0f, 0.0f), ew.badgeColor);

                    // Scale active living zombies by 1.75x HP and 1.75x Damage on new day!
                    for (auto& z : zombies) {
                        if (!z->isDead) {
                            z->maxHp *= 1.75f;
                            z->currentHp *= 1.75f;
                            z->damage *= 1.75f;
                            z->armor += 2.0f;
                            spawnSparks(z->pos + Vec3(0, 12, 0), Color4(1.0f, 0.15f, 0.15f), 10);
                        }
                    }

                    // Mini-Boss arrives every 5 days (Day 5, 10, 15, 20, 25...)
                    if (endlessDay % 5 == 0 && lastMiniBossSpawnedDay != endlessDay) {
                        lastMiniBossSpawnedDay = endlessDay;
                        spawnEndlessMiniBoss(endlessDay);
                    }
                }
            } else {
                dayTimer += effectiveDt;
                if (dayTimer >= dayDuration && zombies.empty()) {
                    dayTimer = 0.0f;
                    isEndlessDayBreak = true;
                    endlessDayBreakTimer = ENDLESS_DAY_BREAK_DURATION; // 20s setup break
                    gold += scaleGoldEarned(250 + endlessDay * 45);
                    audio.playGold();
                    audio.playWarHorn();
                    addFloatingText("DAWN SETUP (20s) FOR DAY " + std::to_string(endlessDay + 1) + "! MINERS RESTING!", Vec3(CASTLE_WALL_X + 80.0f, 46.0f, 0.0f), Color4(0.35f, 1.0f, 0.55f));

                    // Surviving defenders recover HP & return to hold formation during 20s dawn setup
                    for (auto& def : defenders) {
                        if (!def->isDead) {
                            float healPct = 0.25f + (float)(rand() % 40) / 100.0f;
                            float healAmt = def->maxHp * healPct;
                            def->currentHp = std::min(def->maxHp, def->currentHp + healAmt);
                            spawnSparks(def->pos + Vec3(0, 8, 0), Color4(0.2f, 1.0f, 0.4f), 12);
                            addFloatingText("+" + std::to_string((int)healAmt) + " HP (DAWN REST)", def->pos + Vec3(0, 16, 0), Color4(0.2f, 1.0f, 0.35f));
                            if (!IsOreHaulerType(def->type)) {
                                def->hasCommandOrder = true;
                                def->aiAutoOrder = false;
                                def->aiKeepDistance = false;
                                def->hasPlayerHoldPos = true;
                                def->commandTargetPos = def->guardPos;
                                def->focusEnemyTarget = nullptr;
                                def->isDeployingMarch = false;
                            }
                        }
                    }
                }

                // Endless wave spawns pause once dayTimer hits dayDuration until remaining zombies are cleared
                if (dayTimer < dayDuration) {
                endlessWaveTimer += effectiveDt;
                const DifficultyConfig& edc = getDifficultyConfig();
                float spawnInterval = std::max(1.2f, (6.5f - (float)endlessDay * 0.3f) * edc.spawnIntervalMult);
                if (endlessWaveTimer >= spawnInterval) {
                    endlessWaveTimer = 0.0f;
                    int baseCount = std::min(7, 2 + endlessDay / 2);
                    int count = std::max(1, (int)std::lround((float)baseCount * edc.spawnCountMult));
                    for (int i = 0; i < count; i++) {
                        float lane = (float)((rand() % 9) - 4) * 48.0f + (float)(rand() % 24 - 12);
                        int r = rand() % 100;
                        if (endlessDay >= 3 && r < 10) {
                            spawnZombie(UnitType::UndeadHeadlessHorseman, lane);
                        } else if (r < 58) {
                            spawnZombie(pickExtraUndeadForStage(2 + endlessDay * 5), lane);
                        } else if (endlessDay >= 4 && r < 70) {
                            spawnZombie(UnitType::ZombieTank, lane);
                        } else if (endlessDay >= 3 && r < 80) {
                            spawnZombie(UnitType::Necromancer, lane);
                        } else if (endlessDay >= 2 && r < 90) {
                            spawnZombie(UnitType::ZombieMounted, lane);
                        } else if (r < 95) {
                            spawnZombie(UnitType::ZombieArcher, lane);
                        } else {
                            spawnZombie(UnitType::ZombieStandard, lane);
                        }
                    }
                }
                }
            }
        } else if (!isEndlessMode && isStagePrepPhase) {
            stagePrepTimer -= effectiveDt;
            if (stagePrepTimer <= 0.0f) {
                isStagePrepPhase = false;
                stagePrepTimer = 0.0f;
                if (bossUnitPtr) bossUnitPtr->isInvulnerable = false;
                audio.playWarHorn();
                addFloatingText("THE UNDEAD ARE APPROACHING! WAVE 1 BEGINS!",
                                Vec3(CASTLE_WALL_X + 120.0f, 52.0f, 0.0f), Color4(1.0f, 0.32f, 0.25f));
                startWave(1);
            }
        } else if (!isEndlessMode) {
            // Original Tactical Wave Spawning + Timed / Kill-Accelerated Wave Pacing
            waveElapsedTimer += effectiveDt;
            int livingWaveHostiles = 0;
            for (const auto& z : zombies) {
                if (!z->isDead && !z->isMiniBoss() && !z->isBoss()) livingWaveHostiles++;
            }
            const int maxLivingCap = (currentStage >= 81) ? 125 : 115; // Keeps huge waves locked at high FPS
            if (waveSpawnedUndead < waveTotalUndead && livingWaveHostiles < maxLivingCap) {
                waveSpawnSubTimer += effectiveDt;
                const DifficultyConfig& wdc = getDifficultyConfig();
                float hordeSpeedup = std::clamp(11.0f / (float)std::max(1, waveTotalUndead), 0.10f, 1.0f);
                float interval = ((currentStage == 21 && currentWave == 1) ? 0.20f : 0.65f) * wdc.spawnIntervalMult * hordeSpeedup;
                if (getDifficultyTier() == 0 && GetStageAct(currentStage) == 1) {
                    interval *= (currentStage <= 5) ? 1.65f : 1.30f; // Smoother Normal Act I early pacing
                }
                if (currentStage >= 81) interval *= 0.62f; // Act V bursts out very densely
                interval = std::max(0.05f, interval);
                if (waveSpawnSubTimer >= interval) {
                    waveSpawnSubTimer = 0.0f;
                    int batch = (waveTotalUndead >= 24) ? std::clamp(waveTotalUndead / 22, 1, 10) : 1;
                    for (int b = 0; b < batch && waveSpawnedUndead < waveTotalUndead && livingWaveHostiles < maxLivingCap; b++) {
                        spawnNextWaveZombie();
                        waveSpawnedUndead++;
                        livingWaveHostiles++;
                    }
                }
            }

            // Acts VI+ Lore Event: Some of Empress Xuan Yu's old Undead disobey orders & storm the wall alongside Vampires!
            if (currentStage >= 101 && queenRebelEventsCount < 4 && (currentWave < totalWaves || waveSpawnedUndead < waveTotalUndead)) {
                queenRebelTimer -= effectiveDt;
                if (queenRebelTimer <= 0.0f) {
                    queenRebelTimer = 18.0f + (float)(rand() % 12);
                    queenRebelEventsCount++;
                    static const UnitType kRebelQueenUndead[8] = {
                        UnitType::Necromancer, UnitType::ZombieSniper,
                        UnitType::UndeadEliteReaper, UnitType::UndeadEliteNecroPriest,
                        UnitType::UndeadEliteShadowAssassin, UnitType::UndeadEliteStormWraith,
                        UnitType::UndeadNetherArchlich, UnitType::UndeadPhantomLancer
                    };
                    int squadSize = 2 + (rand() % 2);
                    for (int k = 0; k < squadSize; k++) {
                        float rebelLane = (float)((rand() % 9) - 4) * 44.0f + (float)(rand() % 24 - 12);
                        UnitType rt = kRebelQueenUndead[rand() % 8];
                        spawnZombie(rt, rebelLane);
                        if (!zombies.empty() && zombies.back()) {
                            auto& rz = zombies.back();
                            rz->name = "Rebel Queen's " + rz->name;
                            rz->damage *= 1.15f;
                            rz->moveSpeed *= 1.12f;
                            spawnSparks(rz->pos + Vec3(0, 14, 0), Color4(0.86f, 0.24f, 0.96f), 14);
                        }
                    }
                    audio.playWarHorn();
                    addFloatingText("ALERT: QUEEN'S ROGUE UNDEAD DEFIED ORDERS & JOINED THE VAMPIRES!",
                                    Vec3(CASTLE_WALL_X + 145.0f, 58.0f, 0.0f), Color4(0.92f, 0.36f, 1.0f));
                    for (const auto& def : defenders) {
                        if (def && !def->isDead && def->type == UnitType::HeroEmpressXuanYu) {
                            addFloatingText("XUAN YU: DEFIANT REMNANTS! STAND DOWN OR PERISH!",
                                            def->pos + Vec3(0, 26, 0), Color4(0.45f, 0.96f, 1.0f));
                            break;
                        }
                    }
                }
            }

            // Strict Wave Clear Gating: MUST defeat all enemies of the current wave before advancing!
            int aliveWaveEnemies = 0;
            for (const auto& z : zombies) {
                if (!z || z->isDead || z->isDespawned) continue;
                if (currentStage == 5 && z.get() == queenUnitPtr && !isQueenRetreated) continue;
                aliveWaveEnemies++;
            }
            bool waveFullyCleared = (waveSpawnedUndead >= waveTotalUndead) && (aliveWaveEnemies == 0);
            if (!isWaveBreak && currentWave < totalWaves && waveFullyCleared) {
                isWaveBreak = true;
                bool nextIsFlag = hasFlagAtWave(currentWave + 1);
                isPreFlagWarning = nextIsFlag;
                if (nextIsFlag) {
                    waveBreakTimer = (totalWaves >= 60) ? 2.5f : 3.5f;
                    audio.playWarHorn();
                    addFloatingText("WAVE CLEARED! A HUGE WAVE IS APPROACHING!",
                                    Vec3(CASTLE_WALL_X + 115.0f, 52.0f, 0.0f), Color4(1.0f, 0.22f, 0.22f));
                } else {
                    waveBreakTimer = (totalWaves >= 60) ? 0.9f : 1.2f;
                }
            }

            if (isWaveBreak && aliveWaveEnemies == 0) {
                waveBreakTimer -= effectiveDt;
                if (waveBreakTimer <= 0.0f) {
                    isWaveBreak = false;
                    isPreFlagWarning = false;
                    if (currentWave < totalWaves) {
                        currentWave++;
                        startWave(currentWave);
                    }
                }
            }

            // Stage 1-5 Daoist Zombie Queen Encounter Logic (Summoned on Wave 5 Flag)
            if (currentStage == 5 && queenUnitPtr && !isQueenRetreated) {
                if (queenUnitPtr->isDead || queenUnitPtr->isDespawned) {
                    isQueenRetreated = true;
                    queenUnitPtr->isDespawned = true;
                    queenUnitPtr = nullptr;
                } else {
                    queenEncounterTimer += effectiveDt;
                    bool otherHostilesAlive = false;
                    for (const auto& z : zombies) {
                        if (z.get() != queenUnitPtr && !z->isDead && !z->isDespawned) {
                            otherHostilesAlive = true;
                            break;
                        }
                    }
                    bool finalWaveCleared = (currentWave >= totalWaves && waveSpawnedUndead >= waveTotalUndead && !otherHostilesAlive);
                    if (queenEncounterTimer < 120.0f && !finalWaveCleared && !queenFarewellSaid) {
                        if (queenWalkDirection < 0) {
                            queenUnitPtr->rotationY = 180.0f;
                            queenUnitPtr->pos.x -= queenUnitPtr->moveSpeed * effectiveDt;
                            if (queenUnitPtr->pos.x <= 420.0f) {
                                queenWalkDirection = 1;
                                triggerQueenSummonWave();
                            }
                        } else {
                            queenUnitPtr->rotationY = 0.0f;
                            queenUnitPtr->pos.x += (queenUnitPtr->moveSpeed * 0.9f) * effectiveDt;
                            if (queenUnitPtr->pos.x >= 590.0f) {
                                queenWalkDirection = -1;
                                triggerQueenSummonWave();
                            }
                        }
                        const DifficultyConfig& dc = getDifficultyConfig();
                        int tier = getDifficultyTier();
                        queenSummonTimer += effectiveDt;
                        if (queenSummonTimer >= 12.0f * dc.bossIntervalMult) {
                            queenSummonTimer = 0.0f;
                            triggerQueenSummonWave();
                        }
                        // Empress signature Crimson Qi Crescent Wave down her lane
                        queenWaveTimer += effectiveDt;
                        if (queenWaveTimer >= 10.0f * dc.bossIntervalMult) {
                            queenWaveTimer = 0.0f;
                            queenUnitPtr->attackSwingTimer = 0.75f;
                            audio.playMagic();
                            spawnSparks(queenUnitPtr->pos + Vec3(-6, 14, 0), Color4(1.0f, 0.2f, 0.35f), 28);
                            addFloatingText("CRIMSON QI CRESCENT WAVE!", queenUnitPtr->pos + Vec3(0, 26, 0), Color4(1.0f, 0.25f, 0.35f));
                            int fanHalf = (tier >= 2) ? 2 : 1;
                            float fanDmg = 95.0f * dc.dmgMult;
                            for (int qz = -fanHalf; qz <= fanHalf; ++qz) {
                                Vec3 aimTarget = Vec3(CASTLE_WALL_X + 20.0f, 8.0f, queenUnitPtr->pos.z + (float)qz * 48.0f);
                                launchProjectile(ProjectileKind::MagicBolt, queenUnitPtr->pos + Vec3(-6, 14, 0), aimTarget, fanDmg, 18.0f, false, UnitType::ZombieQueen, Color4(1.0f, 0.15f, 0.32f));
                            }
                        }
                    } else {
                        queenUnitPtr->isInvulnerable = true;
                        queenUnitPtr->rotationY = 0.0f;
                        queenUnitPtr->pos.x += 95.0f * effectiveDt;
                        queenUnitPtr->pos.y += 14.0f * effectiveDt;
                        if (!queenFarewellSaid) {
                            queenFarewellSaid = true;
                            queenRetreatTimer = 0.0f;
                            int trib = scaleGoldEarned(500);
                            gold += trib;
                            audio.playGold();
                            spawnSparks(queenUnitPtr->pos + Vec3(0, 12, 0), Color4(1.0f, 0.85f, 0.25f), 32);
                            addFloatingText("FAREWELL! WE SHALL MEET AGAIN... (+" + std::to_string(trib) + " CR TRIBUTE!)", queenUnitPtr->pos + Vec3(0, 24, 0), Color4(1.0f, 0.88f, 0.3f));
                        }
                        queenRetreatTimer += effectiveDt;
                        if (queenRetreatTimer >= 1.25f || queenUnitPtr->pos.x >= getFieldMaxX() - 10.0f) {
                            spawnSparks(queenUnitPtr->pos + Vec3(0, 12, 0), Color4(1.0f, 0.85f, 0.25f), 45);
                            isQueenRetreated = true;
                            queenUnitPtr->isDead = true;
                            queenUnitPtr->currentHp = 0.0f;
                            queenUnitPtr->isDespawned = true;
                            queenUnitPtr = nullptr;
                        }
                    }
                }
            }

            // Stage 1-10 Overlord Malakor, Lich Vaelgor, Vampire Lord Vladrik & Phase 6 Possessed Nene Battle Logic
            if (isActBossStage() && bossUnitPtr && !bossUnitPtr->isDead) {
                bossUnitPtr->pos = getActBossAnchor();
                float hpRatio = bossUnitPtr->currentHp / std::max(1.0f, bossUnitPtr->maxHp);
                int calcPhase = (bossUnitPtr->type == UnitType::VladNeneBoss) ? 6 : 1;
                if (bossUnitPtr->type != UnitType::VladNeneBoss) {
                    if (hpRatio <= 0.20f) calcPhase = 5;
                    else if (hpRatio <= 0.40f) calcPhase = 4;
                    else if (hpRatio <= 0.60f) calcPhase = 3;
                    else if (hpRatio <= 0.80f) calcPhase = 2;
                }

                if (calcPhase > bossPhase && !isBossInPhaseTransition) {
                    triggerBossPhaseTransition(calcPhase);
                }

                if (isBossInPhaseTransition) {
                    bossTransitionTimer -= effectiveDt;
                    if (rand() % 3 == 0) {
                        Color4 spCol = (bossUnitPtr->bossVariant == 1) ? Color4(0.3f, 0.85f, 1.0f) : Color4(0.85f, 0.2f, 0.95f);
                        spawnSparks(bossUnitPtr->pos + Vec3((float)(rand() % 24 - 12), 12.0f + (float)(rand() % 20), (float)(rand() % 24 - 12)), spCol, 2);
                    }
                    if (bossTransitionTimer <= 0.0f) {
                        finalizeBossPhaseTransition();
                    }
                }

                int tier = getDifficultyTier();
                const DifficultyConfig& dc = getDifficultyConfig();
                int meteorMinPhase = (tier >= 4) ? 1 : ((tier >= 1) ? 2 : 3);
                if (bossPhase >= meteorMinPhase && !isBossInPhaseTransition) {
                    bossMeteorTimer += effectiveDt;
                    float meteorInterval = ((bossPhase >= 5) ? 6.5f : 8.5f) * dc.bossIntervalMult;
                    if (bossMeteorTimer >= meteorInterval) {
                        bossMeteorTimer = 0.0f;
                        spawnBossMeteorBarrage();
                    }
                }

                int healMinPhase = (tier >= 4) ? 2 : ((tier >= 3) ? 3 : 4);
                if (bossPhase >= healMinPhase && !isBossInPhaseTransition) {
                    static const float kHealInterval[5] = { 30.0f, 26.0f, 22.0f, 18.0f, 15.0f };
                    static const float kHealPct[5]      = { 0.003f, 0.005f, 0.007f, 0.009f, 0.012f };
                    bossSelfHealTimer += effectiveDt;
                    if (bossSelfHealTimer >= kHealInterval[std::clamp(tier, 0, 4)]) {
                        bossSelfHealTimer = 0.0f;
                        float healAmt = bossUnitPtr->maxHp * kHealPct[std::clamp(tier, 0, 4)];
                        bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + healAmt);
                        audio.playGold();
                        spawnSparks(bossUnitPtr->pos + Vec3(0, 16, 0), Color4(0.2f, 1.0f, 0.35f), 35);
                        addFloatingText("+" + formatCurrency((int)healAmt) + " HP [SOVEREIGN REGEN]", bossUnitPtr->pos + Vec3(0, 48, 0), Color4(0.2f, 1.0f, 0.4f));
                    }
                }

                if (tier >= 1 && !isBossInPhaseTransition) {
                    bossDisruptTimer += effectiveDt;
                    if (bossDisruptTimer >= 9.0f * dc.bossIntervalMult) {
                        bossDisruptTimer = 0.0f;
                        triggerBossBacklineDisruption(bossUnitPtr);
                    }
                }

                bossSummonTimer += effectiveDt;
                if (bossSummonTimer >= 14.0f * dc.bossIntervalMult) {
                    bossSummonTimer = 0.0f;
                    triggerBossPeriodicSummon();
                }

                // Stage 12-20 Supreme Vampire Emperor Vladrik: Multi-Mechanic Disruptive Assaults!
                if (bossUnitPtr->bossVariant == 4 && !isBossInPhaseTransition) {
                    emperorTetherTimer += effectiveDt;
                    if (emperorTetherTimer >= 7.5f * dc.bossIntervalMult) {
                        emperorTetherTimer = 0.0f;
                        triggerSupremeEmperorSpecialAttack(0);
                    }
                    emperorCurseTimer += effectiveDt;
                    if (emperorCurseTimer >= 10.5f * dc.bossIntervalMult) {
                        emperorCurseTimer = 0.0f;
                        triggerSupremeEmperorSpecialAttack(1);
                    }
                    emperorShieldTimer += effectiveDt;
                    if (emperorShieldTimer >= 16.5f * dc.bossIntervalMult && hpRatio <= 0.88f) {
                        emperorShieldTimer = 0.0f;
                        triggerSupremeEmperorSpecialAttack(2);
                    }
                    emperorFlankTimer += effectiveDt;
                    if (emperorFlankTimer >= 12.5f * dc.bossIntervalMult) {
                        emperorFlankTimer = 0.0f;
                        triggerSupremeEmperorSpecialAttack(3);
                    }
                }
                // Possessed Succubus Nene (Form II): Oppressive 4-skill rotating disruption kit!
                if (bossUnitPtr->type == UnitType::VladNeneBoss && !isBossInPhaseTransition) {
                    neneSuccubusTimer += effectiveDt;
                    float cycleInt = std::max(4.6f, 6.4f * dc.bossIntervalMult);
                    if (neneSuccubusTimer >= cycleInt) {
                        neneSuccubusTimer = 0.0f;
                        int sk = (neneSkillCursor++) % 4;
                        bossUnitPtr->attackSwingTimer = 0.85f;
                        audio.playWarHorn();
                        if (sk == 0) {
                            // [1] SUCCUBUS CORRUPT CHARM: pulls top 5 heroes forward, seals skills & drains HP to Nene!
                            std::vector<Unit*> cand;
                            for (auto& def : defenders) {
                                if (!def->isDead && def->type != UnitType::ExplosiveBarrel && def->pos.x > CASTLE_WALL_X + 12.0f) {
                                    cand.push_back(def.get());
                                }
                            }
                            std::sort(cand.begin(), cand.end(), [](Unit* a, Unit* b) { return a->maxHp > b->maxHp; });
                            int pullN = std::min(5, (int)cand.size());
                            float siphoned = 0.0f;
                            for (int pi = 0; pi < pullN; ++pi) {
                                Unit* u = cand[pi];
                                u->pos.x = std::min(bossUnitPtr->pos.x - 42.0f, u->pos.x + 32.0f);
                                enforceDryLandPosition(u, -1.0f);
                                u->slowTimer = std::max(u->slowTimer, 4.5f);
                                u->slowRatio = 0.35f;
                                u->attackTimer += 2.2f;
                                u->abilityTimer *= 0.25f;
                                u->isBuffedByBanner = false;
                                float dmg = 180.0f + u->maxHp * 0.09f;
                                float prevHp = u->currentHp;
                                u->takeDamage(dmg);
                                siphoned += std::max(0.0f, prevHp - u->currentHp);
                                spawnSparks(u->pos + Vec3(0, 14, 0), Color4(1.0f, 0.14f, 0.58f), 14);
                            }
                            float neneHeal = std::min(bossUnitPtr->maxHp * 0.015f, siphoned * 0.85f + bossUnitPtr->maxHp * 0.008f);
                            bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + neneHeal);
                            addFloatingText("SUCCUBUS CORRUPT CHARM! PULLED & DRAINED +" + formatCurrency((int)neneHeal) + " HP!",
                                            bossUnitPtr->pos + Vec3(-60.0f, 60.0f, 0.0f), Color4(1.0f, 0.16f, 0.62f));
                        } else if (sk == 1) {
                            // [2] PARADOX HEAL-CURSE & BACKLINE BLOOD METEORS
                            for (auto& def : defenders) {
                                if (def->isDead || def->type == UnitType::ExplosiveBarrel) continue;
                                def->vampHealCurseTimer = std::max(def->vampHealCurseTimer, 8.5f);
                                def->isBuffedByBanner = false;
                            }
                            spawnBossMeteorBarrage();
                            addFloatingText("CORRUPT PARADOX: -75% HEAL CURSE & BACKLINE BLOOD RAIN!",
                                            Vec3(CASTLE_WALL_X + 140.0f, 64.0f, 0.0f), Color4(0.95f, 0.18f, 0.72f));
                        } else if (sk == 2) {
                            // [3] ECLIPSE MIRROR COCOON + REGEN BURST
                            bossUnitPtr->bossMirrorShieldTimer = 4.2f;
                            float reg = bossUnitPtr->maxHp * 0.012f;
                            bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + reg);
                            spawnSparks(bossUnitPtr->pos + Vec3(0, 20, 0), Color4(1.0f, 0.12f, 0.42f), 55);
                            addFloatingText("ECLIPSE COCOON! -45% DMG SHIELD + +" + formatCurrency((int)reg) + " REGEN!",
                                            bossUnitPtr->pos + Vec3(-40.0f, 64.0f, 0.0f), Color4(1.0f, 0.24f, 0.48f));
                        } else {
                            // [4] SHADOW-WING BAT FLANK & BLOOD MAGE AMBUSH
                            float flankX = std::min(getFieldMaxX() - 40.0f, CASTLE_WALL_X + 195.0f);
                            for (int fi = 0; fi < 5; ++fi) {
                                float fz = (fi % 2 == 0 ? 1.0f : -1.0f) * (95.0f + (float)(fi / 2) * 44.0f);
                                UnitType ft = (fi < 3) ? UnitType::VampireBatStalker : UnitType::VampireBloodMage;
                                auto fu = std::make_unique<Unit>(ft, Vec3(flankX + (float)(fi * 10), 0.0f, fz), false);
                                fu->maxHp = std::max(fu->maxHp, 8500.0f + bossUnitPtr->maxHp * 0.012f);
                                fu->currentHp = fu->maxHp;
                                fu->damage *= 1.45f;
                                applyDifficultyToHostile(fu.get());
                                spawnSparks(fu->pos + Vec3(0, 14, 0), Color4(1.0f, 0.12f, 0.45f), 14);
                                zombies.push_back(std::move(fu));
                            }
                            addFloatingText("NIGHT-WING BAT AMBUSH! FLANKERS INCOMING!",
                                            Vec3(flankX, 50.0f, 0.0f), Color4(1.0f, 0.18f, 0.45f));
                        }
                    }
                }
            } else if (isActBossStage() && bossUnitPtr && bossUnitPtr->isDead && !isBossDefeated) {
                // Vampire Lord Vladrik (Stage 5-20..12-20): Can ONLY possess Rabbit-Kin Nene if she is alive on the battlefield
                // (or already held captive from an earlier stage upon reaching Stage 12-20).
                if (bossUnitPtr->type == UnitType::VampireLordBoss && bossPhase < 6) {
                    Unit* neneOnField = nullptr;
                    for (auto& d : defenders) {
                        if (!d->isDead && !d->isDespawned && d->type == UnitType::HeroChronoTraveler) {
                            neneOnField = d.get();
                            break;
                        }
                    }
                    bool canPossessNene = (neneOnField != nullptr) || (currentStage >= 120 && neneWasPossessedAtStageStart);
                    if (canPossessNene && currentStage == 100 && neneOnField != nullptr && !isEndlessMode) {
                        // Stage 5-20 Event Cutscene: Vladrik blasts smoke, hypnotizes Nene, bites shoulder, enters her, slays 3 knights & flies away!
                        spawnSparks(neneOnField->pos + Vec3(0, 14, 0), Color4(0.96f, 0.10f, 0.45f), 95);
                        neneOnField->isDead = true;
                        neneOnField->isDespawned = true;
                        neneOnField->currentHp = 0.0f;
                        bossUnitPtr->isDespawned = true;
                        pendingNenePossessionPersist = true;
                        neneWasPossessedAtStageStart = true;
                        pendingVladNene520Cutscene = true;
                        isBossDefeated = true;
                        meteorWarnings.clear();
                        addFloatingText("VLADRIK POSSESSES NENE & FLIES OFF TO STAGE 12-20!!",
                                        bossUnitPtr->pos + Vec3(-125.0f, 58.0f, 0.0f), Color4(1.0f, 0.18f, 0.58f));
                    } else if (canPossessNene) {
                        if (neneOnField != nullptr) {
                            spawnSparks(neneOnField->pos + Vec3(0, 14, 0), Color4(0.96f, 0.10f, 0.45f), 95);
                            neneOnField->isDead = true;
                            neneOnField->isDespawned = true;
                            neneOnField->currentHp = 0.0f;
                            if (!isEndlessMode) {
                                pendingNenePossessionPersist = true;
                                neneWasPossessedAtStageStart = true;
                            }
                        }
                        bossUnitPtr->isDead = false;
                        bossUnitPtr->isDespawned = false;
                        bossUnitPtr->deathTimer = 0.0f;
                        bossUnitPtr->type = UnitType::VladNeneBoss;
                        bossUnitPtr->name = (currentStage == 240)
                            ? "Supreme Eclipse Succubus Nene XII"
                            : "Eclipse Succubus Nene (Vladrik Possessed)";
                        // Tankier than Form 1 (1.55x Form 1 MaxHP) + tougher Armor, DMG & faster Multi-Volley!
                        bossUnitPtr->maxHp = std::max(bossUnitPtr->maxHp * 1.55f, 480000.0f);
                        bossUnitPtr->currentHp = bossUnitPtr->maxHp;
                        bossUnitPtr->armor = std::max(bossUnitPtr->armor * 1.40f, 240.0f);
                        bossUnitPtr->damage = std::max(bossUnitPtr->damage * 1.35f, 440.0f);
                        bossUnitPtr->attackSpeed = std::max(0.85f, bossUnitPtr->attackSpeed * 0.72f);
                        bossUnitPtr->lifestealRatio = 0.12f;
                        bossUnitPtr->visionRange = 500.0f;
                        bossUnitPtr->meleeRange = 290.0f;
                        bossPhase = 6;
                        bossUnitPtr->bossPhase = 6;
                        neneSuccubusTimer = 1.5f;
                        triggerBossPhaseTransition(6);
                        spawnSparks(bossUnitPtr->pos + Vec3(0, 18, 0), Color4(1.0f, 0.12f, 0.50f), 160);
                        addFloatingText("VLADRIK POSSESSES RABBIT NENE!! RESCUE AT STAGE 12-20! (" + formatCurrency((int)bossUnitPtr->maxHp) + " HP)",
                                        bossUnitPtr->pos + Vec3(-125.0f, 58.0f, 0.0f), Color4(1.0f, 0.18f, 0.58f));
                    } else {
                        isBossDefeated = true;
                        meteorWarnings.clear();
                        addFloatingText("VLADRIK VANQUISHED! (NENE NOT ON FIELD — NO POSSESSION)",
                                        Vec3(bossUnitPtr->pos.x - 105.0f, 52.0f, 0.0f), Color4(0.3f, 1.0f, 0.4f));
                    }
                } else {
                    isBossDefeated = true;
                    meteorWarnings.clear();
                    std::string defeatedMsg = (bossUnitPtr->type == UnitType::VladNeneBoss)
                                            ? ((currentStage == 240)
                                                ? "SUPREME ECLIPSE SUCCUBUS NENE VANQUISHED! NENE RESCUED FROM VLADRIK!"
                                                : "VLADRIK RETREATS WITH POSSESSED NENE! DEFEAT STAGE 12-20 TO RESCUE HER!")
                                            : ((currentStage == 100) ? "VLADRIK VANQUISHED!"
                                            : ((currentStage == 80) ? "DAOIST EMPRESS XUAN YU VANQUISHED!"
                                                                    : "OVERLORD MALAKOR VANQUISHED!"));
                    addFloatingText(defeatedMsg, Vec3(bossUnitPtr->pos.x - 100.0f, 52, 0), Color4(0.3f, 1.0f, 0.4f));
                }
            } else if (!isActBossStage() && getDifficultyTier() >= 1) {
                // Act IV Astral Manifestations (4-5, 4-10, 4-15) also gain difficulty-scaled disruptions
                Unit* astralEmp = nullptr;
                for (auto& z : zombies) {
                    if (!z->isDead && z->type == UnitType::ZombieQueen && z->isMortalEmpress) {
                        astralEmp = z.get();
                        break;
                    }
                }
                if (astralEmp) {
                    bossDisruptTimer += effectiveDt;
                    if (bossDisruptTimer >= 9.5f * getDifficultyConfig().bossIntervalMult) {
                        bossDisruptTimer = 0.0f;
                        triggerBossBacklineDisruption(astralEmp);
                    }
                }
            }
        }

        // Update Telegraphed Meteor / Glacial Impact Warnings
        for (auto it = meteorWarnings.begin(); it != meteorWarnings.end();) {
            it->timer += effectiveDt;
            if (it->timer >= it->duration) {
                audio.playExplosion();
                spawnSparks(it->pos + Vec3(0, 4, 0), it->color, 40);
                int tier = getDifficultyTier();
                for (auto& def : defenders) {
                    if (!def->isDead && !def->isFlying && Vec3::distance(def->pos, it->pos) <= it->radius) {
                        def->takeDamage(it->damage);
                        if (it->isFrost) {
                            def->slowTimer = 2.5f;
                            def->slowRatio = 0.55f;
                        } else if (tier >= 2) {
                            def->burnTimer = std::max(def->burnTimer, 2.5f);
                        }
                        if (def->isDead && tier >= 4 && bossUnitPtr && !bossUnitPtr->isDead) {
                            float drain = bossUnitPtr->maxHp * 0.004f;
                            bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + drain);
                        }
                        addDamageFloatingText(it->damage, def->pos, it->color);
                    }
                }
                if (it->isFrost || tier >= 2) {
                    toxicZones.push_back({ it->pos, it->radius * 0.9f, 5.0f, 0.0f, 18.0f + (float)tier * 8.0f, it->isFrost });
                }
                it = meteorWarnings.erase(it);
            } else {
                ++it;
            }
        }

        // Update Lingering Blight / Glacial Hazard Zones
        for (auto it = toxicZones.begin(); it != toxicZones.end();) {
            it->life -= effectiveDt;
            it->tickTimer += effectiveDt;
            if (it->tickTimer >= 0.75f) {
                it->tickTimer = 0.0f;
                for (auto& def : defenders) {
                    if (!def->isDead && !def->isFlying && Vec3::distance(def->pos, it->pos) <= it->radius) {
                        def->takeDamage(it->dpsDamage);
                        if (it->isFrost) { def->slowTimer = 1.2f; def->slowRatio = 0.65f; }
                        else { def->burnTimer = 1.5f; }
                    }
                }
            }
            if (it->life <= 0.0f) it = toxicZones.erase(it);
            else ++it;
        }

        // Update Gacha Bunny Gift Boxes (bounce then burst into Rarity Rewards!)
        for (size_t i = 0; i < bunnyGiftBoxes.size(); ) {
            bunnyGiftBoxes[i].age += effectiveDt;
            bunnyGiftBoxes[i].fuseTimer -= effectiveDt;
            if (bunnyGiftBoxes[i].fuseTimer <= 0.0f) {
                BunnyGiftBox box = bunnyGiftBoxes[i];
                bunnyGiftBoxes[i] = bunnyGiftBoxes.back();
                bunnyGiftBoxes.pop_back();

                if (box.rarity >= 3) {
                    int g = scaleGoldEarned(2500);
                    gold += g;
                    castleHp = std::min(castleMaxHp, castleHp + 1200.0f);
                    audio.playFanfare();
                    audio.playExplosion();
                    spawnSparks(box.pos + Vec3(0, 10, 0), Color4(1.0f, 0.86f, 0.20f), 55);
                    barrelShockwaves.push_back({ box.pos, 150.0f, 0.0f, 0.65f, Color4(1.0f, 0.86f, 0.22f) });
                    for (auto& ally : defenders) {
                        if (!ally->isDead && Vec3::distance(box.pos, ally->pos) <= 165.0f) {
                            ally->currentHp = std::min(ally->maxHp, ally->currentHp + 3500.0f);
                        }
                    }
                    forEachGridZom(box.pos, 150.0f, [&](Unit* z) {
                        if (!z->isDead && Vec3::distance(box.pos, z->pos) <= 150.0f) {
                            z->takeDamage(5500.0f);
                            z->stunTimer = std::max(z->stunTimer, 2.5f);
                            addDamageFloatingText(5500.0f, z->pos, Color4(1.0f, 0.86f, 0.20f));
                        }
                    });
                    addFloatingText("SSR BUNNY GIFT: +" + std::to_string(g) + "G + JACKPOT NOVA!", box.pos + Vec3(0, 28, 0), Color4(1.0f, 0.90f, 0.22f));
                } else if (box.rarity == 2) {
                    int g = scaleGoldEarned(900);
                    gold += g;
                    audio.playGold();
                    audio.playExplosion();
                    if (Unit* gHero = getActiveGeneral()) {
                        for (int s = 0; s < 3; ++s) gHero->generalSkillCd[s] = std::max(0.0f, gHero->generalSkillCd[s] - 4.5f);
                    }
                    spawnSparks(box.pos + Vec3(0, 10, 0), Color4(0.84f, 0.42f, 1.0f), 40);
                    barrelShockwaves.push_back({ box.pos, 115.0f, 0.0f, 0.55f, Color4(0.84f, 0.42f, 1.0f) });
                    forEachGridZom(box.pos, 115.0f, [&](Unit* z) {
                        if (!z->isDead && Vec3::distance(box.pos, z->pos) <= 115.0f) {
                            z->takeDamage(3200.0f);
                            z->stunTimer = std::max(z->stunTimer, 1.8f);
                            addDamageFloatingText(3200.0f, z->pos, Color4(0.84f, 0.42f, 1.0f));
                        }
                    });
                    addFloatingText("SR GIFT BOX: +" + std::to_string(g) + "G + -4.5s CD!", box.pos + Vec3(0, 26, 0), Color4(0.90f, 0.52f, 1.0f));
                } else if (box.rarity == 1) {
                    int g = scaleGoldEarned(350);
                    gold += g;
                    audio.playGold();
                    spawnSparks(box.pos + Vec3(0, 8, 0), Color4(0.32f, 0.94f, 1.0f), 28);
                    for (auto& ally : defenders) {
                        if (!ally->isDead && Vec3::distance(box.pos, ally->pos) <= 105.0f) {
                            ally->currentHp = std::min(ally->maxHp, ally->currentHp + 1400.0f);
                            ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.35f);
                            ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 4.0f);
                        }
                    }
                    addFloatingText("R GIFT BOX: +" + std::to_string(g) + "G + HEAL!", box.pos + Vec3(0, 24, 0), Color4(0.35f, 0.96f, 1.0f));
                } else {
                    int g = scaleGoldEarned(77);
                    gold += g;
                    audio.playCard();
                    audio.playExplosion();
                    spawnSparks(box.pos + Vec3(0, 8, 0), Color4(1.0f, 0.52f, 0.72f), 24);
                    barrelShockwaves.push_back({ box.pos, 90.0f, 0.0f, 0.45f, Color4(1.0f, 0.52f, 0.72f) });
                    forEachGridZom(box.pos, 90.0f, [&](Unit* z) {
                        if (!z->isDead && Vec3::distance(box.pos, z->pos) <= 90.0f) {
                            z->takeDamage(950.0f);
                            if (!z->isBoss() && !z->isMiniBoss()) z->pos.x = std::min(getFieldMaxX() - 22.0f, z->pos.x + 24.0f);
                            addDamageFloatingText(950.0f, z->pos, Color4(1.0f, 0.58f, 0.76f));
                        }
                    });
                    addFloatingText("N PRANK BOX: BOING! +" + std::to_string(g) + "G!", box.pos + Vec3(0, 24, 0), Color4(1.0f, 0.62f, 0.80f));
                }
            } else {
                ++i;
            }
        }

        // 4. Update Defenders (Free-Roam AI & Weapon Draw/Sheath Stance)
        activeWasdTimer = std::max(0.0f, activeWasdTimer - effectiveDt);
        if (!hasActiveGeneral()) {
            isGeneralCommandMenuOpen = false;
        }
        bool hasLivingUndead = false;
        for (const auto& z : zombies) {
            if (!z->isDead && !z->isDespawned) {
                hasLivingUndead = true;
                z->frameClaimCount = 0;
                z->frameProjectedDmg = 0.0f;
            }
        }
        passiveAuraRefreshTimer += effectiveDt;
        refreshPassiveAurasNow = (passiveAuraRefreshTimer >= 0.25f);
        if (refreshPassiveAurasNow) passiveAuraRefreshTimer = 0.0f;
        rebuildPeerGrid(defenders, peerPoolDef, peerHeadsDef);
        hasPeerGridDef = true;
        rebuildPeerGrid(zombies, peerPoolZom, peerHeadsZom);
        hasPeerGridZom = true;

        for (auto& def : defenders) {
            if (def->isDead) {
                if (!def->hasCountedDeath) {
                    def->hasCountedDeath = true;
                    // Lyujiang (Green Plague) Corpse Infection: slain poisoned defenders rise as Baijiang!
                    if (def->corpsePoisonTimer > 0.0f && def->type != UnitType::ExplosiveBarrel && !def->isFlying &&
                        zombies.size() < 135 &&
                        countLivingHostilesOfType(UnitType::UndeadWuWeakestJiangshi) < GetJiangshiMaxAliveCap(UnitType::UndeadWuWeakestJiangshi) + 4) {
                        Vec3 spawnP(std::clamp(def->pos.x, CASTLE_WALL_X + 24.0f, getFieldMaxX() - 20.0f), 0.0f,
                                    std::clamp(def->pos.z, getFieldMinZ() + 18.0f, getFieldMaxZ() - 18.0f));
                        auto risen = std::make_unique<Unit>(UnitType::UndeadWuWeakestJiangshi, spawnP, false);
                        risen->rotationY = 180.0f;
                        applyDifficultyToHostile(risen.get());
                        zombies.push_back(std::move(risen));
                        audio.playMagic();
                        spawnSparks(spawnP + Vec3(0, 10, 0), Color4(0.38f, 1.0f, 0.44f), 22);
                        addFloatingText("THI DOC! RISEN BAIJIANG!", spawnP + Vec3(0, 26, 0), Color4(0.38f, 1.0f, 0.44f));
                    }
                }
                def->deathTimer += effectiveDt;
                if (def->deathTimer >= 1.5f) def->isDespawned = true;
                continue;
            }
            if (def->type == UnitType::ColossusCyclops && def->cyclopsHasStruck) {
                def->animTime += effectiveDt * 4.0f;
                def->attackSwingTimer = std::max(0.0f, def->attackSwingTimer - effectiveDt);
                def->cyclopsDepartTimer -= effectiveDt;
                def->pos.y += 65.0f * effectiveDt; // Immediately rises & leaves battlefield after its single 10B strike!
                def->state = UnitState::Move;
                if (def->cyclopsDepartTimer <= 0.0f) {
                    spawnSparks(def->pos + Vec3(0, 24, 0), Color4(1.0f, 0.52f, 0.18f), 45);
                    def->isDead = true;
                    def->isDespawned = true;
                }
                continue;
            }

            // Self-Regeneration every 3.0 seconds for all living soldiers (Base 2.5% Max HP + Gear +HP/3S Substats)
            if (def->type != UnitType::ExplosiveBarrel && def->hpRegenPer3s > 0.0f) {
                def->hpRegenTimer += effectiveDt;
                while (def->hpRegenTimer >= 3.0f) {
                    def->hpRegenTimer -= 3.0f;
                    if (def->currentHp < def->maxHp) {
                        float healMult = (def->vampHealCurseTimer > 0.0f) ? 0.25f : 1.0f; // -75% healing under Emperor Blood Curse
                        if (def->antiHealTimer > 0.0f) healMult *= std::max(0.0f, 1.0f - def->antiHealRatio);
                        float healAmt = std::min(def->maxHp - def->currentHp, def->hpRegenPer3s * healMult);
                        def->currentHp = std::min(def->maxHp, def->currentHp + healAmt);
                        if (healAmt >= 1.0f && !Renderer3D::s_crowdLodMode) {
                            spawnSparks(def->pos + Vec3(0, 11, 0), Color4(0.32f, 1.0f, 0.56f), 4);
                        }
                    }
                }
            }

            // Generals retreating inside the Castle Gatehouse recover 3% Max HP per second!
            if (def->isGeneralUnit() && def->pos.x <= CASTLE_WALL_X + 20.0f && def->currentHp < def->maxHp) {
                def->currentHp = std::min(def->maxHp, def->currentHp + def->maxHp * 0.03f * effectiveDt);
                if (rand() % 10 == 0) {
                    spawnSparks(def->pos + Vec3(0, 12, 0), Color4(0.35f, 1.0f, 0.75f), 2);
                }
            }

            def->shouldDrawWeapon = hasLivingUndead;
            float targetWeaponBlend = hasLivingUndead ? 1.0f : 0.0f;
            float drawRate = effectiveDt * 2.8f;
            if (def->weaponDrawBlend < targetWeaponBlend) {
                def->weaponDrawBlend = std::min(1.0f, def->weaponDrawBlend + drawRate);
            } else if (def->weaponDrawBlend > targetWeaponBlend) {
                def->weaponDrawBlend = std::max(0.0f, def->weaponDrawBlend - drawRate);
            }

            def->animTime += effectiveDt * 3.0f;
            def->attackTimer -= effectiveDt;
            (void)applyUnitStatusTick(def.get(), effectiveDt);
            if (def->isDead) continue;
            if (def->underFireTimer > 0.0f) {
                def->underFireTimer = std::max(0.0f, def->underFireTimer - effectiveDt);
            }
            if (def->manualCommandHoldTimer > 0.0f) {
                def->manualCommandHoldTimer = std::max(0.0f, def->manualCommandHoldTimer - effectiveDt);
            }
            if (def->attackSwingTimer > 0.0f) {
                def->attackSwingTimer = std::max(0.0f, def->attackSwingTimer - effectiveDt);
            }
            if (def->skillCastAnimTimer > 0.0f) {
                def->skillCastAnimTimer = std::max(0.0f, def->skillCastAnimTimer - effectiveDt);
                if (def->skillCastAnimTimer <= 0.0f) def->skillCastAnimSlot = -1;
            }
            if (def->heroIntroTimer > 0.0f) {
                float realDtIntro = effectiveDt / std::max(0.25f, gameSpeed);
                def->heroIntroTimer = std::max(0.0f, def->heroIntroTimer - realDtIntro);
                def->idleStillTimer = 0.0f;
                if (def->type == UnitType::HeroChronoTraveler && def->heroIntroDuration > 0.1f) {
                    float p = 1.0f - def->heroIntroTimer / def->heroIntroDuration;
                    if (p >= 0.27f && def->introVoiceStage == 0) {
                        def->introVoiceStage = 1;
                        audio.playChronoVoiceFall();
                    }
                    if (p >= 0.43f && def->introVoiceStage == 1) {
                        def->introVoiceStage = 2;
                        spawnSparks(def->pos + Vec3(4.2f, 1.4f, 0.0f), Color4(0.86f, 0.78f, 0.48f), 14);
                    }
                }
                def->state = UnitState::Idle;
                continue;
            }

            // Wu Village Guardians: ZERO external buffs allowed + Passive #3 (Stun Immunity + 0.8% MaxHP/s Regen) + 5 Active Skills
            if (IsWuVillageUnit(def->type)) {
                def->bonusArmorBuff = 0.0f;  def->bonusArmorTimer = 0.0f;
                def->bonusDamageBuff = 1.0f; def->bonusDamageTimer = 0.0f;
                def->bonusSpeedBuff = 1.0f;  def->bonusSpeedTimer = 0.0f;
                def->isBuffedByBanner = false; def->bannerBuffTimer = 0.0f;
                def->hasAegisProtection = false;
                def->stunTimer = 0.0f;
                def->currentHp = std::min(def->maxHp, def->currentHp + def->maxHp * 0.008f * effectiveDt);

                def->wuSkillCd -= effectiveDt;
                if (def->wuSkillCd <= 0.0f) {
                    WuSkillKit wk = GetWuSkillKit(def->type);
                    float engageReach = std::max(110.0f, def->meleeRange + 45.0f);
                    Unit* skillFocus = nullptr;
                    float bestDSq = engageReach * engageReach;
                    forEachGridZom(def->pos, engageReach, [&](Unit* z) {
                        if (!z->isDead && !z->isDespawned && !(z == queenUnitPtr && (queenFarewellSaid || isQueenRetreated))) {
                            float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                            float dSq = dx * dx + dy * dy + dz * dz;
                            if (dSq <= bestDSq) { bestDSq = dSq; skillFocus = z; }
                        }
                    });
                    if (skillFocus) {
                        int actSlot = def->wuActiveSkillCycle % 5;
                        def->wuActiveSkillCycle = (actSlot + 1) % 5;
                        def->wuSkillCd = 3.1f;
                        def->attackSwingTimer = 0.45f;
                        float sDmg = def->damage * wk.activeDmgMult[actSlot];
                        float sRad = wk.activeRadius[actSlot];
                        Vec3 blastPos = (def->meleeRange > 90.0f && actSlot != 2) ? skillFocus->pos : def->pos;
                        const ExtraTroopSpec* wsp = GetExtraTroopSpec(def->type);
                        Color4 sCol = wsp ? wsp->trimCol : Color4(1.0f, 0.88f, 0.28f);

                        if (actSlot == 2) {
                            float healAmt = def->maxHp * 0.08f;
                            def->currentHp = std::min(def->maxHp, def->currentHp + healAmt);
                            spawnSparks(def->pos + Vec3(0, 12, 0), Color4(0.35f, 1.0f, 0.55f), 16);
                        }
                        float sRadSq = sRad * sRad;
                        forEachGridZom(blastPos, sRad, [&](Unit* z) {
                            if (z->isDead || z->isDespawned) return;
                            float dx = z->pos.x - blastPos.x, dy = z->pos.y - blastPos.y, dz = z->pos.z - blastPos.z;
                            if (dx * dx + dy * dy + dz * dz <= sRadSq) {
                                float finalHit = sDmg;
                                if (actSlot == 3) {
                                    // Skill 4: 85% Armor Pierce + -30 Armor Shred
                                    float prevArm = z->armor;
                                    z->armor = prevArm * 0.15f;
                                    z->takeDamage(finalHit);
                                    z->armor = std::max(0.0f, prevArm - 30.0f);
                                } else {
                                    z->takeDamage(finalHit);
                                }
                                if (actSlot == 1) {
                                    z->stunTimer = std::max(z->stunTimer, 0.70f);
                                    if (!z->isBoss() && !z->isMiniBoss()) z->pos.x = std::min(getFieldMaxX() - 22.0f, z->pos.x + 12.0f);
                                } else if (actSlot == 4) {
                                    z->slowTimer = std::max(z->slowTimer, 3.0f);
                                    z->slowRatio = std::min(z->slowRatio, 0.50f);
                                }
                                addDamageFloatingText(finalHit, z->pos, sCol);
                            }
                        });
                        spawnSparks(blastPos + Vec3(0, 10, 0), sCol, 18);
                        addFloatingText("[" + std::string(wk.rankBadge) + "] " + wk.activeNames[actSlot],
                                        def->pos + Vec3(0, 26, 0), sCol);
                    } else {
                        def->wuSkillCd = 0.45f; // Check soon when enemy approaches
                    }
                }
            } else {
                // Buff duration countdowns (non-Wu Village units only)
                if (def->bonusArmorTimer > 0.0f) {
                    def->bonusArmorTimer -= effectiveDt;
                    if (def->bonusArmorTimer <= 0.0f) def->bonusArmorBuff = 0.0f;
                }
                if (def->bonusDamageTimer > 0.0f) {
                    def->bonusDamageTimer -= effectiveDt;
                    if (def->bonusDamageTimer <= 0.0f) def->bonusDamageBuff = 1.0f;
                }
                if (def->bonusSpeedTimer > 0.0f) {
                    def->bonusSpeedTimer -= effectiveDt;
                    if (def->bonusSpeedTimer <= 0.0f) def->bonusSpeedBuff = 1.0f;
                }
                // Cap buff stacking to prevent runaway powercreep:
                def->bonusDamageBuff = std::clamp(def->bonusDamageBuff, 1.0f, 2.5f);
                def->bonusSpeedBuff = std::clamp(def->bonusSpeedBuff, 1.0f, 2.0f);
                def->bonusArmorBuff = std::clamp(def->bonusArmorBuff, 0.0f, 300.0f);

                // Standard Bearer Banner Buff duration countdown
                if (def->isBuffedByBanner) {
                    def->bannerBuffTimer -= effectiveDt;
                    if (def->bannerBuffTimer <= 0.0f) {
                        def->isBuffedByBanner = false;
                    }
                }
            }

            // Endless Mode Outpost Tent Construction:
            // Defender placed >= 60s with >= 2 nearby comrades builds a military outpost tent!
            def->deploymentTimer += effectiveDt;
            if (isEndlessMode && def->deploymentTimer >= 60.0f && !def->hasBuiltTent) {
                int squadCount = 0;
                for (auto& other : defenders) {
                    if (!other->isDead && other.get() != def.get() && Vec3::distance(def->pos, other->pos) <= 45.0f) {
                        squadCount++;
                    }
                }
                if (squadCount >= 2) {
                    bool tentNearby = false;
                    for (const auto& t : outpostTents) {
                        if (!t.isDestroyed && Vec3::distance(def->pos, t.pos) <= 55.0f) {
                            tentNearby = true;
                            break;
                        }
                    }
                    if (!tentNearby) {
                        OutpostTent tent;
                        tent.pos = def->pos;
                        tent.hp = 2000.0f;
                        tent.maxHp = 2000.0f;
                        tent.spawnTimer = 10.0f;
                        tent.isDestroyed = false;
                        outpostTents.push_back(tent);

                        def->hasBuiltTent = true;
                        for (auto& other : defenders) {
                            if (!other->isDead && Vec3::distance(def->pos, other->pos) <= 45.0f) {
                                other->hasBuiltTent = true;
                            }
                        }

                        audio.playWarHorn();
                        spawnSparks(tent.pos + Vec3(0, 10, 0), Color4(1.0f, 0.85f, 0.2f), 35);
                        addFloatingText("OUTPOST TENT ERECTED!", tent.pos + Vec3(0, 26, 0), Color4(1.0f, 0.9f, 0.25f));
                    }
                }
            }

            // 4-Special A. Paladin Holy Radiance Pulse Ability
            if (def->type == UnitType::Paladin) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    int healedCount = 0;
                    const float palRadSq = 95.0f * 95.0f;
                    forEachGridDef(def->pos, 95.0f, [&](Unit* ally) {
                        if (!ally->isDead && ally->currentHp < ally->maxHp) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= palRadSq) {
                                ally->currentHp = std::min(ally->maxHp, ally->currentHp + 65.0f);
                                spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(1.0f, 0.95f, 0.4f), 10);
                                addDamageFloatingText(65.0f, ally->pos + Vec3(0, 18, 0), Color4(0.3f, 1.0f, 0.4f));
                                healedCount++;
                            }
                        }
                    });
                    forEachGridZom(def->pos, 95.0f, [&](Unit* z) {
                        if (!z->isDead) {
                            float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= palRadSq) {
                                z->takeDamage(55.0f);
                                spawnSparks(z->pos + Vec3(0, 8, 0), Color4(1.0f, 0.9f, 0.2f), 8);
                                addDamageFloatingText(55.0f, z->pos, Color4(1.0f, 0.85f, 0.2f));
                            }
                        }
                    });
                    if (healedCount > 0) {
                        addFloatingText("HOLY RADIANCE!", def->pos + Vec3(0, 24, 0), Color4(1.0f, 0.95f, 0.4f));
                    }
                }
            }

            // 4-Special HEROES & VALKYRIE Passive Auras
            if (def->type == UnitType::HeroEmpressXuanYu) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    def->attackSwingTimer = 0.5f;
                    audio.playMagic();
                    spawnSparks(def->pos + Vec3(0, 12, 0), Color4(0.35f, 0.85f, 1.0f), 26);
                    // Wide 185u Support Sanctuary Aura: heals allies, cleanses stun, & buffs +20% ATK/Speed + +25 Armor!
                    const float xyuHealSq = 185.0f * 185.0f;
                    float rawXyuHeal = (150.0f + def->maxHp * 0.018f) * (1.0f + def->gachaHealBonus) * def->skillAbilityScale;
                    forEachGridDef(def->pos, 185.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= xyuHealSq) {
                                ally->stunTimer = 0.0f;
                                ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.20f);
                                ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 4.5f);
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.18f);
                                ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 4.5f);
                                if (!(ally->isGeneralUnit() && ally->maxHp > 5000.0f)) {
                                    ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, 25.0f);
                                    ally->bonusArmorTimer = std::max(ally->bonusArmorTimer, 4.5f);
                                }
                                if (ally->currentHp < ally->maxHp) {
                                    float effH = rawXyuHeal * (ally->antiHealTimer > 0.0f ? std::max(0.0f, 1.0f - ally->antiHealRatio) : 1.0f);
                                    if (effH >= 1.0f) {
                                        ally->currentHp = std::min(ally->maxHp, ally->currentHp + effH);
                                        spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(0.38f, 1.0f, 0.72f), 5);
                                    }
                                }
                            }
                        }
                    });
                    const float xyuRadSq = 125.0f * 125.0f;
                    int hitCount = 0;
                    forEachGridZom(def->pos, 125.0f, [&](Unit* z) {
                        if (!z->isDead) {
                            float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= xyuRadSq) {
                                z->takeDamage(140.0f);
                                addDamageFloatingText(140.0f, z->pos, Color4(0.35f, 0.85f, 1.0f));
                                if (!z->isBoss() && !z->isMiniBoss()) z->pos.x = std::min(getFieldMaxX() - 22.0f, z->pos.x + 10.0f);
                                hitCount++;
                            }
                        }
                    });
                    if (hitCount > 0) {
                        addFloatingText("SAPPHIRE TAIJI LOTUS!", def->pos + Vec3(0, 30, 0), Color4(0.45f, 0.92f, 1.0f));
                    }
                }
            } else if (def->type == UnitType::HeroYume) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    def->attackSwingTimer = 0.45f;
                    audio.playMagic();
                    spawnSparks(def->pos + Vec3(0, 12, 0), Color4(1.0f, 0.64f, 0.84f), 22);
                    bool neneNear = false;
                    const float yRad = 215.0f;
                    const float yRadSq = yRad * yRad;
                    forEachGridDef(def->pos, yRad, [&](Unit* ally) {
                        if (!ally->isDead && ally->type == UnitType::HeroChronoTraveler) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= yRadSq) neneNear = true;
                        }
                    });
                    float rawYHeal = (220.0f + def->maxHp * 0.026f) * (1.0f + def->gachaHealBonus) * def->skillAbilityScale;
                    int yHealed = 0;
                    forEachGridDef(def->pos, yRad, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= yRadSq) {
                                ally->stunTimer = 0.0f;
                                float auraT4 = (def->heroTalentRank >= 4) ? 0.15f : 0.0f;
                                ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, (neneNear ? 1.50f : 1.35f) + auraT4);
                                ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 4.5f);
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.18f);
                                ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 4.5f);
                                if (ally->currentHp < ally->maxHp) {
                                    float effH = rawYHeal * (ally->antiHealTimer > 0.0f ? std::max(0.0f, 1.0f - ally->antiHealRatio) : 1.0f);
                                    if (effH >= 1.0f) {
                                        ally->currentHp = std::min(ally->maxHp, ally->currentHp + effH);
                                        spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(0.42f, 1.0f, 0.72f), 5);
                                        yHealed++;
                                    }
                                }
                            }
                        }
                    });
                    if (yHealed > 0) {
                        addFloatingText(neneNear ? "DREAM BLOSSOM (NENE BOND)!" : "DREAM BLOSSOM AURA!", def->pos + Vec3(0, 30, 0), Color4(1.0f, 0.68f, 0.86f));
                    }
                }
            } else if (def->type == UnitType::HeroSirGalahad) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= 2.0f) {
                    def->abilityTimer = 0.0f;
                    const float gRadSq = 110.0f * 110.0f;
                    forEachGridDef(def->pos, 110.0f, [&](Unit* ally) {
                        if (!ally->isDead && !(ally->isGeneralUnit() && ally->maxHp > 5000.0f)) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= gRadSq) {
                                ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, 20.0f);
                                ally->bonusArmorTimer = 2.5f;
                            }
                        }
                    });
                }
            } else if (def->type == UnitType::HeroLordDave) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= 2.0f) {
                    def->abilityTimer = 0.0f;
                    const float dRadSq = 125.0f * 125.0f;
                    forEachGridDef(def->pos, 125.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= dRadSq) {
                                ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.25f);
                                ally->bonusDamageTimer = 2.5f;
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.20f);
                                ally->bonusSpeedTimer = 2.5f;
                            }
                        }
                    });
                }
            } else if (def->type == UnitType::HeroChronoTraveler) {
                // Balanced Temporal Rewind 0.6% MaxHP/s self-heal
                def->currentHp = std::min(def->maxHp, def->currentHp + def->maxHp * 0.006f * effectiveDt);
                // 40-70s Bunny Gacha Summon Passive (Gift Boxes, Bunny Soldiers, Bunny Miners)
                def->bunnySummonTimer += effectiveDt / std::max(0.5f, GetEffectiveSimSpeedMultiplier(gameSpeed));
                if (def->bunnySummonTimer >= def->bunnySummonNextCd) {
                    def->bunnySummonTimer = 0.0f;
                    def->bunnySummonNextCd = 40.0f + (float)(rand() % 3001) * 0.01f;

                    int rRoll = rand() % 100;
                    int rarity = (rRoll < 8) ? 3 : ((rRoll < 30) ? 2 : ((rRoll < 70) ? 1 : 0));
                    static const char* kRarityNames[4] = { "N", "R", "SR", "SSR!!" };
                    static const Color4 kRarityCols[4] = {
                        Color4(1.00f, 0.62f, 0.80f), Color4(0.32f, 0.94f, 1.00f),
                        Color4(0.86f, 0.44f, 1.00f), Color4(1.00f, 0.88f, 0.22f)
                    };

                    auto pickNearPos = [&](float offsetDeg) -> Vec3 {
                        float ang = offsetDeg * 0.01745329f;
                        Vec3 p(
                            std::clamp(def->pos.x + std::cos(ang) * 26.0f, CITY_MIN_X + 16.0f, getFieldMaxX() - 28.0f),
                            0.0f,
                            std::clamp(def->pos.z + std::sin(ang) * 24.0f, getFieldMinZ() + 16.0f, getFieldMaxZ() - 16.0f)
                        );
                        snapToDryLand(p, 10.0f, 1.0f);
                        return p;
                    };
                    auto spawnBunnySoldier = [&](int tier, float angDeg) {
                        UnitType st = UnitType::Knight;
                        const char* tag = "Bunny Footman";
                        if (tier >= 3)      { st = (rand() % 2 == 0) ? UnitType::Valkyrie : UnitType::SentinelWarden; tag = "Chrono Bunny Guard"; }
                        else if (tier == 2) { st = (rand() % 2 == 0) ? UnitType::Paladin  : UnitType::Halberdier;     tag = "Royal Bunny Knight"; }
                        else if (tier == 1) { st = (rand() % 2 == 0) ? UnitType::Crossbowman : UnitType::HeavyKnight; tag = "Bunny Ranger"; }
                        Vec3 sp = pickNearPos(angDeg);
                        auto bu = std::make_unique<Unit>(st, sp, true, nullptr);
                        if (bu->isFlying) sp.y = 22.0f;
                        bu->pos = sp;
                        bu->guardPos = sp;
                        bu->isDeployingMarch = false;
                        bu->isBunnyGachaVariant = true;
                        bu->bunnyGachaRarity = tier;
                        float mult = (tier >= 3) ? 2.25f : ((tier == 2) ? 1.65f : ((tier == 1) ? 1.25f : 1.00f));
                        bu->maxHp *= mult;
                        bu->currentHp = bu->maxHp;
                        bu->damage *= (1.0f + 0.35f * (float)tier);
                        bu->moveSpeed *= 1.12f;
                        bu->name = std::string("[") + kRarityNames[tier] + "] " + tag;
                        spawnSparks(sp + Vec3(0, 10, 0), kRarityCols[tier], 20);
                        if (countLivingDefenders() < MAX_FIELD_DEFENDERS) defenders.push_back(std::move(bu));
                    };
                    auto spawnBunnyMiner = [&](int tier, float angDeg) {
                        if (countLivingDefenders() >= MAX_FIELD_DEFENDERS) return;
                        Vec3 sp = pickNearPos(angDeg);
                        auto bm = std::make_unique<Unit>(UnitType::Miner, sp, true, nullptr);
                        bm->isDeployingMarch = false;
                        bm->isBunnyGachaVariant = true;
                        bm->bunnyGachaRarity = tier;
                        static const int kCaps[4] = { 75, 135, 240, 450 };
                        bm->backpackCapacity = kCaps[std::clamp(tier, 0, 3)];
                        bm->minerOreChunk = std::max(25, bm->backpackCapacity / 3);
                        bm->strikeInterval = (tier >= 2) ? 0.65f : 0.85f;
                        bm->moveSpeed *= (1.15f + 0.10f * (float)tier);
                        bm->maxHp *= (1.15f + 0.35f * (float)tier);
                        bm->currentHp = bm->maxHp;
                        bm->name = std::string("[") + kRarityNames[tier] + "] Bunny Miner";
                        spawnSparks(sp + Vec3(0, 10, 0), kRarityCols[tier], 20);
                        defenders.push_back(std::move(bm));
                    };

                    int outcome = rand() % 100;
                    audio.playDice();
                    audio.playChronoVoiceGiggle();
                    spawnSparks(def->pos + Vec3(0, 16, 0), kRarityCols[rarity], 32);
                    if (rarity >= 3) audio.playFanfare();
                    else audio.playMagic();

                    if (outcome < 38) {
                        int nBoxes = (rarity >= 3) ? 2 : 1;
                        for (int bi = 0; bi < nBoxes; ++bi) {
                            Vec3 bp = pickNearPos((float)((bi * 160) + (rand() % 60)));
                            bunnyGiftBoxes.push_back({ bp, 0.0f, 2.8f + 0.5f * (float)bi, rarity });
                            spawnSparks(bp + Vec3(0, 6, 0), kRarityCols[rarity], 16);
                        }
                        addFloatingText(std::string("GACHA [") + kRarityNames[rarity] + "] BUNNY GIFT BOX!!",
                                        def->pos + Vec3(0, 36, 0), kRarityCols[rarity]);
                    } else if (outcome < 72) {
                        int nSold = (rarity >= 3) ? 2 : 1;
                        for (int si = 0; si < nSold; ++si) {
                            spawnBunnySoldier(rarity, (float)((si * 120) - 40));
                        }
                        addFloatingText(std::string("GACHA [") + kRarityNames[rarity] + "] SUMMON BUNNY SOLDIER!",
                                        def->pos + Vec3(0, 36, 0), kRarityCols[rarity]);
                    } else if (outcome < 94) {
                        spawnBunnyMiner(rarity, 180.0f);
                        addFloatingText(std::string("GACHA [") + kRarityNames[rarity] + "] SUMMON BUNNY MINER!",
                                        def->pos + Vec3(0, 36, 0), kRarityCols[rarity]);
                    } else {
                        audio.playFanfare();
                        bunnyGiftBoxes.push_back({ pickNearPos(45.0f), 0.0f, 3.0f, 3 });
                        spawnBunnySoldier(std::max(2, rarity), -35.0f);
                        spawnBunnyMiner(std::max(2, rarity), 150.0f);
                        addFloatingText("TRIPLE RAINBOW BUNNY GACHA JACKPOT!!",
                                        def->pos + Vec3(0, 42, 0), Color4(1.0f, 0.92f, 0.25f));
                    }
                }
                if (refreshPassiveAurasNow) {
                    // Balanced Causal Time-Dilation 135u: 30% Slow (no passive knockback)
                    const float cRadSq = 135.0f * 135.0f;
                    forEachGridZom(def->pos, 135.0f, [&](Unit* z) {
                        if (z->isDead || z->isDespawned) return;
                        float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                        float dSq = dx * dx + dy * dy + dz * dz;
                        if (dSq <= cRadSq) {
                            z->slowTimer = std::max(z->slowTimer, 0.70f);
                            z->slowRatio = std::min(z->slowTimer > 0.0f ? z->slowRatio : 1.0f, 0.70f);
                        }
                    });
                    const float hRadSq = 125.0f * 125.0f;
                    forEachGridDef(def->pos, 125.0f, [&](Unit* ally) {
                        if (!ally->isDead && ally != def.get()) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= hRadSq) {
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.20f);
                                ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 0.55f);
                            }
                        }
                    });
                }
            }

            // General Skill Cooldowns & Battlefield Commander Presence Aura (throttled every 0.25s; 0.5s buff stays 100% active)
            if (def->isGeneralUnit()) {
                for (int s = 0; s < 3; s++) {
                    if (def->generalSkillCd[s] > 0.0f) {
                        def->generalSkillCd[s] = std::max(0.0f, def->generalSkillCd[s] - effectiveDt);
                    }
                }
                if (refreshPassiveAurasNow) {
                    const float genRadSq = 145.0f * 145.0f;
                    forEachGridDef(def->pos, 145.0f, [&](Unit* ally) {
                        if (!ally->isDead && ally != def.get()) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= genRadSq) {
                                ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.25f);
                                ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 0.55f);
                                ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, 25.0f);
                                ally->bonusArmorTimer = std::max(ally->bonusArmorTimer, 0.55f);
                            }
                        }
                    });
                }
            } else if (def->type == UnitType::Valkyrie) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= 4.0f) {
                    def->abilityTimer = 0.0f;
                    if (def->currentHp < def->maxHp) {
                        def->currentHp = std::min(def->maxHp, def->currentHp + 50.0f);
                        spawnSparks(def->pos + Vec3(0, 10, 0), Color4(0.95f, 0.92f, 0.45f), 8);
                    }
                }
            } else if (const UltimateTroopSpec* usp = GetUltimateTroopSpec(def->type)) {
                // Ultimate Sacrifice Champions: Every 10-15s unleash 1 of 2 dual AoE Damage + Friendly-Shockwave + Net Ally Heal skills!
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    def->abilityCooldown = 10.0f + (float)(rand() % 51) * 0.1f; // 10.0s - 15.0s
                    def->attackSwingTimer = 0.55f;

                    bool hasNearbyHostile = false;
                    const float ultScanSq = 95.0f * 95.0f;
                    forEachGridZom(def->pos, 95.0f, [&](Unit* z) {
                        if (hasNearbyHostile || z->isDead || z->isDespawned) return;
                        float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                        if (dx * dx + dy * dy + dz * dz <= ultScanSq) {
                            hasNearbyHostile = true;
                        }
                    });

                    int skillIdx = (def->currentHp < def->maxHp * 0.65f) ? ((rand() % 100 < 65) ? 1 : 0) : (rand() % 2);
                    if (!hasNearbyHostile) skillIdx = 1;

                    auto applyAllyShockwaveHeal = [&](float radius, float healAmt, float recoilDmg, bool applyBuff) {
                        float rSq = radius * radius;
                        forEachGridDef(def->pos, radius, [&](Unit* ally) {
                            if (!ally->isDead && !ally->isDespawned && ally != def.get()) {
                                float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                                if (dx * dx + dy * dy + dz * dz <= rSq) {
                                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + healAmt);
                                    float preHp = ally->currentHp;
                                    ally->takeDamage(recoilDmg);
                                    float taken = std::max(0.0f, preHp - ally->currentHp);
                                    addDamageFloatingText(taken, ally->pos + Vec3(0, 8, 0), Color4(1.0f, 0.42f, 0.22f));
                                    addDamageFloatingText(healAmt, ally->pos + Vec3(0, 19, 0), Color4(0.32f, 1.0f, 0.48f));
                                    if (applyBuff) {
                                        ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, 150.0f);
                                        ally->bonusArmorTimer = std::max(ally->bonusArmorTimer, 6.0f);
                                        ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.35f);
                                        ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 6.0f);
                                    }
                                }
                            }
                        });
                    };

                    if (skillIdx == 0) {
                        audio.playExplosion();
                        spawnSparks(def->pos + Vec3(0, 12, 0), usp->auraCol, 38);
                        def->currentHp = std::min(def->maxHp, def->currentHp + 220.0f);
                        const float s1Sq = 88.0f * 88.0f;
                        forEachGridZom(def->pos, 88.0f, [&](Unit* z) {
                            if (!z->isDead && !z->isDespawned) {
                                float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                                if (dx * dx + dy * dy + dz * dz <= s1Sq) {
                                    z->takeDamage(usp->skill1EnemyDmg);
                                    z->stunTimer = std::max(z->stunTimer, 1.2f);
                                    if (!z->isBoss() && !z->isMiniBoss()) {
                                        z->pos.x = std::min(getFieldMaxX() - 22.0f, z->pos.x + 28.0f);
                                    }
                                    addDamageFloatingText(usp->skill1EnemyDmg, z->pos, usp->auraCol);
                                }
                            }
                        });
                        applyAllyShockwaveHeal(90.0f, usp->skill1AllyHeal, usp->skill1AllyDmg, false);
                        addFloatingText("SKILL I: SOVEREIGN CATACLYSM! (AOE + HEAL)", def->pos + Vec3(0, 32, 0), usp->auraCol);
                    } else {
                        audio.playWarHorn();
                        spawnSparks(def->pos + Vec3(0, 12, 0), Color4(1.0f, 0.95f, 0.48f), 34);
                        def->currentHp = std::min(def->maxHp, def->currentHp + usp->skill2AllyHeal);
                        def->bonusArmorBuff = std::max(def->bonusArmorBuff, 150.0f);
                        def->bonusArmorTimer = 6.0f;
                        def->bonusDamageBuff = std::max(def->bonusDamageBuff, 1.35f);
                        def->bonusDamageTimer = 6.0f;
                        const float s2Sq = 95.0f * 95.0f;
                        forEachGridZom(def->pos, 95.0f, [&](Unit* z) {
                            if (!z->isDead && !z->isDespawned) {
                                float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                                if (dx * dx + dy * dy + dz * dz <= s2Sq) {
                                    z->takeDamage(usp->skill2EnemyDmg);
                                    addDamageFloatingText(usp->skill2EnemyDmg, z->pos, Color4(1.0f, 0.92f, 0.35f));
                                }
                            }
                        });
                        applyAllyShockwaveHeal(95.0f, usp->skill2AllyHeal, usp->skill2AllyDmg, true);
                        addFloatingText("SKILL II: IMPERIAL AEGIS NOVA! (+ARM/+ATK/HEAL)", def->pos + Vec3(0, 32, 0), Color4(0.98f, 0.96f, 0.55f));
                    }
                    def->abilityCastCounter++;
                }
            }

            // 4-Special B. Pyromancer Greek Fire Alchemical Burst
            if (def->type == UnitType::Pyromancer) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    Unit* pyroTarget = nullptr;
                    float minDSq = def->visionRange * def->visionRange;
                    forEachGridZom(def->pos, def->visionRange, [&](Unit* z) {
                        if (!z->isDead) {
                            float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                            float dSq = dx * dx + dy * dy + dz * dz;
                            if (dSq <= minDSq) {
                                minDSq = dSq;
                                pyroTarget = z;
                            }
                        }
                    });
                    if (pyroTarget) {
                        def->abilityTimer = 0.0f;
                        def->attackSwingTimer = 0.45f;
                        Vec3 impactPos = pyroTarget->pos;
                        audio.playExplosion();
                        spawnSparks(impactPos, Color4(1.0f, 0.45f, 0.05f), 24);
                        barrelShockwaves.push_back({ impactPos, 65.0f, 0.0f, 0.50f, Color4(1.0f, 0.42f, 0.08f, 0.92f) });
                        addFloatingText("GREEK FIRE!", impactPos + Vec3(0, 20, 0), Color4(1.0f, 0.5f, 0.1f));
                        const float gfSq = 65.0f * 65.0f;
                        float gfDmg = 75.0f * getWeatherDamageMultiplier(UnitType::Pyromancer);
                        forEachGridZom(impactPos, 65.0f, [&](Unit* z) {
                            if (!z->isDead) {
                                float dx = z->pos.x - impactPos.x, dy = z->pos.y - impactPos.y, dz = z->pos.z - impactPos.z;
                                if (dx * dx + dy * dy + dz * dz <= gfSq) {
                                    z->takeDamage(gfDmg);
                                    z->burnTimer = std::max(z->burnTimer, 5.0f);
                                    addDamageFloatingText(gfDmg, z->pos, Color4(1.0f, 0.4f, 0.1f));
                                }
                            }
                        });
                    }
                }
            }

            // 4-Special C. Standard Bearer Morale Inspiration Aura
            if (def->type == UnitType::StandardBearer) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    const float sbSq = 120.0f * 120.0f;
                    forEachGridDef(def->pos, 120.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= sbSq) {
                                ally->isBuffedByBanner = true;
                                ally->bannerBuffTimer = 1.2f;
                            }
                        }
                    });
                }
            }

            // 4-Support 1. Holy Priest - Continuous Prayer of Healing (Resonance Scaled)
            if (def->type == UnitType::Priest) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    int healed = 0;
                    float healAmt = 45.0f * def->skillAbilityScale * (1.0f + def->gachaHealBonus);
                    const float prSq = 85.0f * 85.0f;
                    forEachGridDef(def->pos, 85.0f, [&](Unit* ally) {
                        if (healed < 3 && !ally->isDead && ally->currentHp < ally->maxHp) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= prSq) {
                                float effHeal = healAmt * (ally->antiHealTimer > 0.0f ? std::max(0.0f, 1.0f - ally->antiHealRatio) : 1.0f);
                                if (effHeal >= 1.0f) {
                                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + effHeal);
                                    spawnSparks(ally->pos + Vec3(0, 8, 0), Color4(0.95f, 0.85f, 0.3f), 8);
                                    addDamageFloatingText(effHeal, ally->pos + Vec3(0, 16, 0), Color4(0.3f, 1.0f, 0.4f));
                                } else {
                                    addFloatingText("ANTI-HEAL!", ally->pos + Vec3(0, 18, 0), Color4(1.0f, 0.35f, 0.22f));
                                }
                                healed++;
                            }
                        }
                    });
                    if (healed > 0) audio.playGold();
                }
            }

            // 4-Support 2. Combat Field Medic - Triage Surgery & Emergency Armor (Resonance Scaled)
            if (def->type == UnitType::BattleMedic) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    Unit* lowestAlly = nullptr;
                    float minHpPct = 0.99f;
                    const float bmSq = 80.0f * 80.0f;
                    forEachGridDef(def->pos, 80.0f, [&](Unit* ally) {
                        if (!ally->isDead && ally->currentHp < ally->maxHp) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= bmSq) {
                                float pct = ally->currentHp / ally->maxHp;
                                if (pct < minHpPct) {
                                    minHpPct = pct;
                                    lowestAlly = ally;
                                }
                            }
                        }
                    });
                    if (lowestAlly) {
                        float healAmt = 110.0f * def->skillAbilityScale * (1.0f + def->gachaHealBonus) * (lowestAlly->antiHealTimer > 0.0f ? std::max(0.0f, 1.0f - lowestAlly->antiHealRatio) : 1.0f);
                        float armBuff = 25.0f * (0.65f + 0.35f * def->skillAbilityScale);
                        if (healAmt >= 1.0f) {
                            lowestAlly->currentHp = std::min(lowestAlly->maxHp, lowestAlly->currentHp + healAmt);
                            addFloatingText("+" + std::to_string((int)std::lround(healAmt)) + " HP [FIELD SURGERY]", lowestAlly->pos + Vec3(0, 20, 0), Color4(0.2f, 1.0f, 0.4f));
                        } else {
                            addFloatingText("ANTI-HEAL!", lowestAlly->pos + Vec3(0, 20, 0), Color4(1.0f, 0.35f, 0.22f));
                        }
                        lowestAlly->bonusArmorBuff = std::max(lowestAlly->bonusArmorBuff, armBuff);
                        lowestAlly->bonusArmorTimer = 5.0f;
                        spawnSparks(lowestAlly->pos + Vec3(0, 10, 0), Color4(0.2f, 0.95f, 0.4f), 15);
                        audio.playGold();
                    }
                }
            }

            // 4-Support 3. Runesmith Enchanter - Runic Armor Buff (Resonance Scaled)
            if (def->type == UnitType::ShieldSmith) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    int count = 0;
                    float armBuff = 35.0f * (0.65f + 0.35f * def->skillAbilityScale);
                    const float ssSq = 70.0f * 70.0f;
                    forEachGridDef(def->pos, 70.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= ssSq) {
                                ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, armBuff);
                                ally->bonusArmorTimer = 6.0f;
                                spawnSparks(ally->pos + Vec3(0, 8, 0), Color4(0.4f, 0.8f, 1.0f), 6);
                                count++;
                            }
                        }
                    });
                    if (count > 0) {
                        addFloatingText("+" + std::to_string((int)std::lround(armBuff)) + " ARMOR RUNIC WARD", def->pos + Vec3(0, 22, 0), Color4(0.4f, 0.85f, 1.0f));
                        audio.playPickaxe();
                    }
                }
            }

            // 4-Support 4. Royal War Drummer - Rhythmic Cadence (+Damage & +Speed, Liberation Scaled)
            if (def->type == UnitType::WarDrummer) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    float dBonus = 0.30f * (0.70f + 0.30f * def->skillBurstScale);
                    float sBonus = 0.25f * (0.75f + 0.25f * def->skillBurstScale);
                    const float wdSq = 80.0f * 80.0f;
                    forEachGridDef(def->pos, 80.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= wdSq) {
                                ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.0f + dBonus);
                                ally->bonusDamageTimer = 5.0f;
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.0f + sBonus);
                                ally->bonusSpeedTimer = 5.0f;
                                spawnSparks(ally->pos + Vec3(0, 12, 0), Color4(1.0f, 0.4f, 0.2f), 4);
                            }
                        }
                    });
                    addFloatingText("WAR CADENCE! +" + std::to_string((int)std::lround(dBonus * 100.0f)) + "% DMG", def->pos + Vec3(0, 24, 0), Color4(1.0f, 0.5f, 0.2f));
                    audio.playWarHorn();
                }
            }

            // 4-Support 5. Aegis Knight - Aegis Sanctuary (50% Mitigation Shield)
            if (def->type == UnitType::AegisKnight) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    Unit* target = nullptr;
                    float minPct = 1.0f;
                    const float akSq = 80.0f * 80.0f;
                    forEachGridDef(def->pos, 80.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= akSq) {
                                float pct = ally->currentHp / ally->maxHp;
                                if (pct < minPct) {
                                    minPct = pct;
                                    target = ally;
                                }
                            }
                        }
                    });
                    if (target) {
                        target->hasAegisProtection = true;
                        target->bonusArmorBuff = 40.0f;
                        target->bonusArmorTimer = 6.0f;
                        target->currentHp = std::min(target->maxHp, target->currentHp + 60.0f);
                        spawnSparks(target->pos + Vec3(0, 10, 0), Color4(0.85f, 0.75f, 1.0f), 15);
                        addFloatingText("AEGIS SANCTUARY (50% MITIGATION)", target->pos + Vec3(0, 22, 0), Color4(0.85f, 0.75f, 1.0f));
                    }
                }
            }

            // 4-Support 6. Grand Alchemist - Rejuvenation & Corrosive Acid Vials
            if (def->type == UnitType::Alchemist) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    Unit* woundedAlly = nullptr;
                    const float alSq = 90.0f * 90.0f;
                    forEachGridDef(def->pos, 90.0f, [&](Unit* ally) {
                        if (!woundedAlly && !ally->isDead && ally->currentHp <= ally->maxHp * 0.75f) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= alSq) {
                                woundedAlly = ally;
                            }
                        }
                    });
                    if (woundedAlly) {
                        Vec3 ip = woundedAlly->pos;
                        audio.playGold();
                        spawnSparks(ip, Color4(0.2f, 1.0f, 0.6f), 20);
                        addFloatingText("REJUVENATION VAPOR!", ip + Vec3(0, 20, 0), Color4(0.2f, 1.0f, 0.5f));
                        const float spSq = 45.0f * 45.0f;
                        forEachGridDef(ip, 45.0f, [&](Unit* ally) {
                            if (!ally->isDead) {
                                float dx = ally->pos.x - ip.x, dy = ally->pos.y - ip.y, dz = ally->pos.z - ip.z;
                                if (dx * dx + dy * dy + dz * dz <= spSq) {
                                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + 75.0f);
                                    addDamageFloatingText(75.0f, ally->pos + Vec3(0, 14, 0), Color4(0.2f, 1.0f, 0.4f));
                                }
                            }
                        });
                    } else {
                        Unit* zTarget = nullptr;
                        float minDSq = def->visionRange * def->visionRange;
                        forEachGridZom(def->pos, def->visionRange, [&](Unit* z) {
                            if (!z->isDead) {
                                float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                                float dSq = dx * dx + dy * dy + dz * dz;
                                if (dSq <= minDSq) { minDSq = dSq; zTarget = z; }
                            }
                        });
                        if (zTarget) {
                            Vec3 ip = zTarget->pos;
                            audio.playExplosion();
                            spawnSparks(ip, Color4(0.8f, 1.0f, 0.1f), 22);
                            addFloatingText("CORROSIVE ACID!", ip + Vec3(0, 20, 0), Color4(0.8f, 1.0f, 0.1f));
                            const float acSq = 45.0f * 45.0f;
                            forEachGridZom(ip, 45.0f, [&](Unit* z) {
                                if (!z->isDead) {
                                    float dx = z->pos.x - ip.x, dy = z->pos.y - ip.y, dz = z->pos.z - ip.z;
                                    if (dx * dx + dy * dy + dz * dz <= acSq) {
                                        float acidDmg = 65.0f * def->skillAbilityScale;
                                        z->takeDamage(acidDmg);
                                        z->slowTimer = 3.5f;
                                        z->slowRatio = 0.6f;
                                        addDamageFloatingText(acidDmg, z->pos, Color4(0.8f, 1.0f, 0.2f));
                                    }
                                }
                            });
                        }
                    }
                }
            }

            // 4-Support 7. March Herald Bannerman - Swift March Morale
            if (def->type == UnitType::Bannerman) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    float mBonus = 0.20f * (0.70f + 0.30f * def->skillBurstScale);
                    const float bmRadSq = 100.0f * 100.0f;
                    forEachGridDef(def->pos, 100.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= bmRadSq) {
                                ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.0f + mBonus);
                                ally->bonusDamageTimer = 2.5f;
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.0f + mBonus);
                                ally->bonusSpeedTimer = 2.5f;
                            }
                        }
                    });
                }
            }

            // 4-Support 8. Divine Chaplain - Cleansing Prayer & Holy Ward
            if (def->type == UnitType::Chaplain) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    int count = 0;
                    float cHeal = 50.0f * def->skillAbilityScale;
                    float cArm  = 25.0f * (0.65f + 0.35f * def->skillAbilityScale);
                    const float chSq = 75.0f * 75.0f;
                    forEachGridDef(def->pos, 75.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= chSq) {
                                ally->slowTimer = 0.0f;
                                ally->burnTimer = 0.0f;
                                ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, cArm);
                                ally->bonusArmorTimer = 5.0f;
                                ally->currentHp = std::min(ally->maxHp, ally->currentHp + cHeal);
                                spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(0.9f, 0.95f, 1.0f), 8);
                                count++;
                            }
                        }
                    });
                    if (count > 0) {
                        addFloatingText("DIVINE CLEANSING & WARD", def->pos + Vec3(0, 24, 0), Color4(0.9f, 0.95f, 1.0f));
                        audio.playWarHorn();
                    }
                }
            }

            // 4-Support 9. Logistics Quartermaster - Field Rations & Gold Supply Crate (+18G / 15s nerfed)
            if (def->type == UnitType::SupplyQuartermaster) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    int crateGold = scaleGoldEarned((int)std::lround(18.0f * def->skillAbilityScale));
                    gold += crateGold;
                    audio.playGold();
                    int count = 0;
                    float qHeal = 75.0f * def->skillAbilityScale;
                    const float qmSq = 65.0f * 65.0f;
                    forEachGridDef(def->pos, 65.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= qmSq) {
                                ally->currentHp = std::min(ally->maxHp, ally->currentHp + qHeal);
                                ally->attackTimer = 0.0f;
                                spawnSparks(ally->pos + Vec3(0, 6, 0), Color4(1.0f, 0.85f, 0.3f), 8);
                                count++;
                            }
                        }
                    });
                    addFloatingText("+" + std::to_string(crateGold) + "G SUPPLY CRATE" + (count > 0 ? " + RATIONS!" : "!"),
                                    def->pos + Vec3(0, 22, 0), Color4(1.0f, 0.88f, 0.25f));
                }
            }

            // 4-Support 11. Royal Mint Steward (+40G/13.5s) & 9 Shop Economy Mint Stewards (nerfed passive gold + 9.0-13.5s CD)
            if (def->type == UnitType::TreasuryMint || IsShopEcoStewardUnit(def->type)) {
                if (refreshPassiveAurasNow) {
                    const float tmSq = 220.0f * 220.0f;
                    forEachGridDef(def->pos, 220.0f, [&](Unit* ally) {
                        if (!ally->isDead && IsOreHaulerType(ally->type)) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= tmSq) {
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.35f);
                                ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 0.65f);
                            }
                        }
                    });
                }
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    def->abilityTimer = 0.0f;
                    float baseMint = (def->type == UnitType::TreasuryMint) ? 40.0f : (float)GetShopEcoGoldValue(def->type);
                    int minted = scaleGoldEarned((int)std::lround(baseMint * def->skillDmgScale));
                    gold += minted;
                    audio.playGold();
                    spawnSparks(def->pos + Vec3(0, 12, 0), Color4(1.0f, 0.88f, 0.22f), 18);
                    addFloatingText("+" + std::to_string(minted) + "G ROYAL MINT!", def->pos + Vec3(0, 24, 0), Color4(1.0f, 0.90f, 0.28f));
                }
            }

            // 4-Support Sub-Stage Maiden 20. Daoist Treasury Alchemist Maiden - Transmutes +135G gold/12.5s + 25% Speed aura
            if (def->type == UnitType::SubMaiden20) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= 12.5f) {
                    def->abilityTimer = 0.0f;
                    int minted = scaleGoldEarned((int)std::lround(135.0f * def->skillDmgScale));
                    gold += minted;
                    audio.playGold();
                    spawnSparks(def->pos + Vec3(0, 14, 0), Color4(1.0f, 0.88f, 0.25f), 18);
                    addFloatingText("+" + std::to_string(minted) + "G DAOIST ALCHEMY MINT!", def->pos + Vec3(0, 26, 0), Color4(1.0f, 0.90f, 0.28f));
                    const float m20Sq = 160.0f * 160.0f;
                    forEachGridDef(def->pos, 160.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= m20Sq) {
                                ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.25f);
                                ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 3.5f);
                            }
                        }
                    });
                }
            }

            // 4-Support Sub-Stage Maidens 01..19: 19 Distinct Act VI-VII Support Maidens (Heals, Wards, Cleanses, Inspires)
            if (IsSubMaidenUnit(def->type) && def->type != UnitType::SubMaiden20) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= 4.0f) {
                    def->abilityTimer = 0.0f;
                    int healedCount = 0;
                    float healPower = 160.0f * def->skillAbilityScale;
                    const float mSq = 150.0f * 150.0f;
                    forEachGridDef(def->pos, 150.0f, [&](Unit* ally) {
                        if (!ally->isDead) {
                            float dx = ally->pos.x - def->pos.x, dy = ally->pos.y - def->pos.y, dz = ally->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= mSq) {
                                if (ally->currentHp < ally->maxHp) {
                                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + healPower);
                                    spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(0.45f, 0.95f, 0.65f), 8);
                                    healedCount++;
                                }
                                ally->stunTimer = 0.0f;
                                ally->slowTimer = 0.0f;
                                ally->bonusArmorBuff = std::max(ally->bonusArmorBuff, 25.0f);
                                ally->bonusArmorTimer = std::max(ally->bonusArmorTimer, 3.5f);
                                ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.20f);
                                ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 3.5f);
                            }
                        }
                    });
                    if (healedCount > 0) {
                        addFloatingText("MAIDEN SANCTUARY WARD!", def->pos + Vec3(0, 24, 0), Color4(0.55f, 0.98f, 0.75f));
                        audio.playWarHorn();
                    }
                }
            }

            // 4-Support 10. Holy Grenadier - Support Flashbomb & Stimulant
            if (def->type == UnitType::SupportThrower) {
                def->abilityTimer += effectiveDt;
                if (def->abilityTimer >= def->abilityCooldown) {
                    Unit* zTarget = nullptr;
                    float minDSq = def->visionRange * def->visionRange;
                    forEachGridZom(def->pos, def->visionRange, [&](Unit* z) {
                        if (!z->isDead) {
                            float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                            float dSq = dx * dx + dy * dy + dz * dz;
                            if (dSq <= minDSq) { minDSq = dSq; zTarget = z; }
                        }
                    });
                    if (zTarget) {
                        def->abilityTimer = 0.0f;
                        Vec3 ip = zTarget->pos;
                        audio.playExplosion();
                        spawnSparks(ip, Color4(0.9f, 0.95f, 0.4f), 25);
                        addFloatingText("HOLY FLASHBOMB!", ip + Vec3(0, 22, 0), Color4(0.95f, 0.95f, 0.4f));
                        const float fbSq = 55.0f * 55.0f;
                        forEachGridZom(ip, 55.0f, [&](Unit* z) {
                            if (!z->isDead) {
                                float dx = z->pos.x - ip.x, dy = z->pos.y - ip.y, dz = z->pos.z - ip.z;
                                if (dx * dx + dy * dy + dz * dz <= fbSq) {
                                    float bombDmg = 60.0f * def->skillBurstScale;
                                    z->takeDamage(bombDmg);
                                    z->stunTimer = 2.0f;
                                    z->slowTimer = 4.0f;
                                    z->slowRatio = 0.4f;
                                    addDamageFloatingText(bombDmg, z->pos, Color4(0.95f, 0.9f, 0.3f));
                                }
                            }
                        });
                        forEachGridDef(ip, 55.0f, [&](Unit* ally) {
                            if (!ally->isDead) {
                                float dx = ally->pos.x - ip.x, dy = ally->pos.y - ip.y, dz = ally->pos.z - ip.z;
                                if (dx * dx + dy * dy + dz * dz <= fbSq) {
                                    ally->bonusSpeedBuff = 1.25f;
                                    ally->bonusSpeedTimer = 4.0f;
                                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + 30.0f);
                                }
                            }
                        });
                    }
                }
            }

            // Explosive Barrel fuse & detonation (must update even if idle)
            if (def->type == UnitType::ExplosiveBarrel) {
                if (!def->isArmed) {
                    def->armTimer += effectiveDt;
                    if (def->armTimer >= 1.5f) def->isArmed = true;
                } else {
                    bool triggered = false;
                    const float trigSq = 20.0f * 20.0f;
                    forEachGridZom(def->pos, 20.0f, [&](Unit* z) {
                        if (!triggered && !z->isDead) {
                            float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= trigSq) {
                                triggered = true;
                                detonateExplosiveBarrel(def->pos, def.get());
                                def->isDead = true;
                            }
                        }
                    });
                }
                continue;
            }

            // Shared Defender Attack Helper (Uniform across focused RTS attacks & auto-combat)
            auto performDefenderStrike = [&](Unit* attacker, Unit* target) {
                if (attacker->attackTimer > 0.0f) return;
                attacker->attackTimer = attacker->attackSpeed;
                attacker->attackSwingTimer = 0.45f;
                audio.playSwordSlash();
                float strikeDmg = attacker->damage
                    * (attacker->isBuffedByBanner ? 1.5f : 1.0f)
                    * (attacker->bonusDamageTimer > 0.0f ? attacker->bonusDamageBuff : 1.0f)
                    * getWeatherDamageMultiplier(attacker->type);
                if (attacker->gachaCritRate > 0.05f && (attacker->isGeneralUnit() || attacker->gachaCritDmg > 0.50f)) {
                    int critRollBps = std::clamp((int)std::lround(attacker->gachaCritRate * 1000.0f), 0, 950);
                    if ((rand() % 1000) < critRollBps) {
                        strikeDmg *= (1.0f + attacker->gachaCritDmg);
                        spawnSparks(target->pos + Vec3(0, 14, 0), Color4(1.0f, 0.85f, 0.18f), 10);
                    }
                }

                if (attacker->type == UnitType::IceMage) {
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 14, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 26.0f, true, UnitType::IceMage, Color4(0.35f, 0.85f, 1.0f));
                } else if (attacker->type == UnitType::Pyromancer) {
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 14, 0), target->pos + Vec3(0, 6, 0), strikeDmg, 35.0f, true, UnitType::Pyromancer, Color4(1.0f, 0.5f, 0.1f));
                } else if (attacker->type == UnitType::SkyRider) {
                    launchProjectile(ProjectileKind::Arrow, attacker->pos + Vec3(0, 2, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 0.0f, true, UnitType::SkyRider, Color4(0.96f, 0.85f, 0.3f));
                } else if (attacker->type == UnitType::Crossbowman) {
                    launchProjectile(ProjectileKind::Arrow, attacker->pos + Vec3(0, 12, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 0.0f, true, UnitType::Crossbowman, Color4(0.75f, 0.88f, 0.98f), 0.65f, 1.0f);
                } else if (attacker->type == UnitType::Ballista) {
                    launchProjectile(ProjectileKind::Arrow, attacker->pos + Vec3(0, 12, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 20.0f, true, UnitType::Ballista, Color4(0.95f, 0.72f, 0.25f), 0.75f, 1.25f);
                } else if (attacker->type == UnitType::HeroCaptainLyra) {
                    launchProjectile(ProjectileKind::Arrow, attacker->pos + Vec3(0, 14, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 0.0f, true, UnitType::HeroCaptainLyra, Color4(0.25f, 1.0f, 0.55f), 0.60f, 1.85f);
                } else if (attacker->type == UnitType::TempestMage || attacker->type == UnitType::HeroLadyZephyr) {
                    Color4 lCol = (attacker->type == UnitType::HeroLadyZephyr) ? Color4(0.72f, 0.55f, 1.0f) : Color4(0.45f, 0.88f, 1.0f);
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 14, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 18.0f, true, attacker->type, lCol);
                    lightningArcVfx.push_back({ attacker->pos + Vec3(0, 14, 0), target->pos + Vec3(0, 8, 0), 0.0f, 0.25f, lCol });
                    int chained = 0;
                    const float chSq = 72.0f * 72.0f;
                    forEachGridZom(target->pos, 72.0f, [&](Unit* z) {
                        if (chained < 2 && !z->isDead && z != target) {
                            float dx = z->pos.x - target->pos.x, dy = z->pos.y - target->pos.y, dz = z->pos.z - target->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= chSq) {
                                float arcDmg = strikeDmg * 0.65f;
                                z->takeDamage(arcDmg);
                                z->stunTimer = std::max(z->stunTimer, 0.9f);
                                lightningArcVfx.push_back({ target->pos + Vec3(0, 10, 0), z->pos + Vec3(0, 10, 0), 0.0f, 0.28f, lCol });
                                addDamageFloatingText(arcDmg, z->pos, lCol);
                                spawnSparks(z->pos + Vec3(0, 8, 0), lCol, 6);
                                chained++;
                            }
                        }
                    });
                } else if (attacker->type == UnitType::TreasuryMint) {
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 14, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 0.0f, true, UnitType::TreasuryMint, Color4(1.0f, 0.86f, 0.24f));
                } else if (attacker->type == UnitType::UltimateFrostArchon || attacker->type == UnitType::UltimateTempestSovereign) {
                    Color4 uCol = (attacker->type == UnitType::UltimateFrostArchon) ? Color4(0.42f, 0.92f, 1.0f) : Color4(0.65f, 0.85f, 1.0f);
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 15, 0), target->pos + Vec3(0, 8, 0), strikeDmg, 36.0f, true, attacker->type, uCol);
                } else if (attacker->type == UnitType::SunCleric) {
                    float mult = target->isVampireFaction() ? 1.80f : 1.0f;
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 14, 0), target->pos + Vec3(0, 8, 0), strikeDmg * mult, 0.0f, true, UnitType::SunCleric, Color4(1.0f, 0.92f, 0.35f));
                    bool healedOne = false;
                    const float scSq = 90.0f * 90.0f;
                    forEachGridDef(attacker->pos, 90.0f, [&](Unit* ally) {
                        if (!healedOne && !ally->isDead && ally->currentHp < ally->maxHp) {
                            float dx = ally->pos.x - attacker->pos.x, dy = ally->pos.y - attacker->pos.y, dz = ally->pos.z - attacker->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= scSq) {
                                ally->currentHp = std::min(ally->maxHp, ally->currentHp + 35.0f);
                                healedOne = true;
                            }
                        }
                    });
                } else if (attacker->type == UnitType::Halberdier) {
                    const ExtraUndeadSpec* tUsp = GetExtraUndeadSpec(target->type);
                    bool isCavOrBoss = (target->type == UnitType::ZombieMounted ||
                                        target->type == UnitType::VampireNightmare ||
                                        (tUsp && (tUsp->isMounted || tUsp->archetype == 6)) ||
                                        target->isMiniBoss() || target->isBoss());
                    float finalDmg = strikeDmg * (isCavOrBoss ? 1.60f : 1.0f);
                    target->takeDamage(finalDmg);
                    spawnSparks(target->pos, Color4(0.85f, 0.92f, 1.0f), 8);
                    addDamageFloatingText(finalDmg, target->pos, isCavOrBoss ? Color4(1.0f, 0.8f, 0.2f) : Color4(1, 1, 0.9f));
                } else if (attacker->type == UnitType::Shieldbreaker) {
                    target->armor = std::max(0.0f, target->armor - 15.0f);
                    target->takeDamage(strikeDmg);
                    if (!target->isBoss() && !target->isMiniBoss()) target->pos.x = std::min(getFieldMaxX() - 22.0f, target->pos.x + 8.0f);
                    spawnSparks(target->pos, Color4(1.0f, 0.65f, 0.25f), 10);
                    addDamageFloatingText(strikeDmg, target->pos, Color4(1.0f, 0.72f, 0.3f));
                } else if (attacker->type == UnitType::HeroChronoTraveler) {
                    // Fan volley of 3 spinning Razor Playing Cards!
                    Vec3 handStart = attacker->pos + Vec3(0, 14.5f, 0);
                    launchProjectile(ProjectileKind::MagicBolt, handStart, target->pos + Vec3(0, 8, 0),
                                     strikeDmg * 0.72f, 32.0f, true, UnitType::HeroChronoTraveler, Color4(0.96f, 0.32f, 0.56f), 0.80f, 1.35f);
                    launchProjectile(ProjectileKind::MagicBolt, handStart + Vec3(0, 0.5f, -1.6f), target->pos + Vec3(0, 8, -13.0f),
                                     strikeDmg * 0.18f, 20.0f, true, UnitType::HeroChronoTraveler, Color4(0.38f, 0.96f, 1.00f), 0.80f, 1.25f);
                    launchProjectile(ProjectileKind::MagicBolt, handStart + Vec3(0, 0.5f,  1.6f), target->pos + Vec3(0, 8,  13.0f),
                                     strikeDmg * 0.18f, 20.0f, true, UnitType::HeroChronoTraveler, Color4(0.98f, 0.82f, 0.24f), 0.80f, 1.25f);
                } else if (attacker->type == UnitType::HeroEmpressXuanYu) {
                    // Backline Support-Healer Taiji Jade MagicBolt (strikes from afar without rushing into melee!)
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 14.0f, 0), target->pos + Vec3(0, 8, 0),
                                     strikeDmg, 34.0f, true, UnitType::HeroEmpressXuanYu, Color4(0.35f, 0.88f, 1.0f), 0.72f, 1.2f);
                } else if (attacker->type == UnitType::HeroYume) {
                    // Extremely weak petal tickle + immediate single-target lowest-HP ally heal
                    launchProjectile(ProjectileKind::MagicBolt, attacker->pos + Vec3(0, 14.0f, 0), target->pos + Vec3(0, 8, 0),
                                     strikeDmg * 0.35f, 16.0f, true, UnitType::HeroYume, Color4(1.0f, 0.62f, 0.84f), 0.72f, 1.15f);
                    Unit* bestAlly = nullptr;
                    float lowestPct = 1.0f;
                    const float yHealSq = 210.0f * 210.0f;
                    forEachGridDef(attacker->pos, 210.0f, [&](Unit* ally) {
                        if (!ally->isDead && ally->currentHp < ally->maxHp) {
                            float dx = ally->pos.x - attacker->pos.x, dy = ally->pos.y - attacker->pos.y, dz = ally->pos.z - attacker->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= yHealSq) {
                                float pct = ally->currentHp / std::max(1.0f, ally->maxHp);
                                if (pct < lowestPct) { lowestPct = pct; bestAlly = ally; }
                            }
                        }
                    });
                    if (bestAlly) {
                        float yHeal = (110.0f + attacker->maxHp * 0.012f) * (1.0f + attacker->gachaHealBonus);
                        float effH = yHeal * (bestAlly->antiHealTimer > 0.0f ? std::max(0.0f, 1.0f - bestAlly->antiHealRatio) : 1.0f);
                        if (effH >= 1.0f) {
                            bestAlly->currentHp = std::min(bestAlly->maxHp, bestAlly->currentHp + effH);
                            bestAlly->bonusDamageBuff = std::max(bestAlly->bonusDamageBuff, 1.25f);
                            bestAlly->bonusDamageTimer = std::max(bestAlly->bonusDamageTimer, 3.5f);
                            spawnSparks(bestAlly->pos + Vec3(0, 10, 0), Color4(0.42f, 1.0f, 0.72f), 5);
                        }
                    }
                } else if (attacker->type == UnitType::Valkyrie || attacker->type == UnitType::HeroSirGalahad || attacker->type == UnitType::HeroGrimIronbeard || attacker->type == UnitType::HeroLordDave) {
                    Color4 hCol = (attacker->type == UnitType::HeroLordDave) ? Color4(1.0f, 0.85f, 0.25f) : Color4(0.95f, 0.92f, 0.75f);
                    target->takeDamage(strikeDmg);
                    addDamageFloatingText(strikeDmg, target->pos, hCol);
                    spawnSparks(target->pos + Vec3(0, 8, 0), hCol, 12);
                    float cleaveRad = (attacker->type == UnitType::Valkyrie) ? 35.0f : 48.0f;
                    float cleaveRadSq = cleaveRad * cleaveRad;
                    forEachGridZom(target->pos, cleaveRad, [&](Unit* z) {
                        if (!z->isDead && z != target) {
                            float dx = z->pos.x - target->pos.x, dy = z->pos.y - target->pos.y, dz = z->pos.z - target->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= cleaveRadSq) {
                                float cdmg = strikeDmg * 0.60f;
                                z->takeDamage(cdmg);
                                if (attacker->type == UnitType::HeroGrimIronbeard) z->stunTimer = std::max(z->stunTimer, 1.2f);
                                if (attacker->type == UnitType::HeroLordDave) z->burnTimer = std::max(z->burnTimer, 2.5f);
                                addDamageFloatingText(cdmg, z->pos, hCol);
                            }
                        }
                    });
                } else if (const OffBannerGeneralSpec* osp = GetOffBannerGeneralSpec(attacker->type)) {
                    Color4 eCol = GetGeneralElementInfo(attacker->type).color;
                    if (osp->weaponKind == 1 || osp->weaponKind == 2) {
                        ProjectileKind pk = (osp->weaponKind == 1) ? ProjectileKind::Arrow : ProjectileKind::MagicBolt;
                        launchProjectile(pk, attacker->pos + Vec3(0, 12.0f, 0), target->pos + Vec3(0, 8, 0),
                                         strikeDmg, 28.0f, osp->weaponKind == 2, attacker->type, eCol, 0.72f, 1.18f);
                        if (osp->roleCat == UnitRoleCat::Support) {
                            forEachGridDef(attacker->pos, 210.0f, [&](Unit* ally) {
                                if (!ally->isDead && ally->currentHp < ally->maxHp) {
                                    ally->currentHp = std::min(ally->maxHp, ally->currentHp + 115.0f * (1.0f + attacker->gachaHealBonus));
                                }
                            });
                        }
                    } else {
                        target->takeDamage(strikeDmg);
                        addDamageFloatingText(strikeDmg, target->pos, eCol);
                        spawnSparks(target->pos + Vec3(0, 8, 0), eCol, 12);
                        forEachGridZom(target->pos, 42.0f, [&](Unit* z) {
                            if (!z->isDead && z != target && Vec3::distance(target->pos, z->pos) <= 42.0f) {
                                z->takeDamage(strikeDmg * 0.52f);
                            }
                        });
                    }
                } else if (const ExtraTroopSpec* exSpec = GetExtraTroopSpec(attacker->type)) {
                    Color4 fxCol = exSpec->trimCol;
                    bool isShopElite = (exSpec->shopCoinPrice > 0);
                    if (exSpec->isWuVillage) {
                        // Wu Village Passive #4: Ngo Gia Qi Pressure (+Boss/Jiangshi bonus, shred Armor, 25% Chill Slow)
                        WuSkillKit wk = GetWuSkillKit(attacker->type);
                        bool isHighVal = target->isBoss() || target->isMiniBoss() ||
                            (target->type >= UnitType::UndeadWuWeakestJiangshi && target->type <= UnitType::UndeadWuAncestralGeneral);
                        if (isHighVal) strikeDmg *= (1.0f + wk.bossBonusPct);
                        target->armor = std::max(0.0f, target->armor - wk.armorShredPerHit);
                        target->slowTimer = std::max(target->slowTimer, 2.2f);
                        target->slowRatio = std::min(target->slowRatio, 0.75f);
                    }
                    bool inflictsBurn = isShopElite && (exSpec->weaponStyle == 3 || exSpec->weaponStyle == 6 ||
                                                        attacker->type == UnitType::ShopCelestialArchangel);
                    bool inflictsStun = isShopElite && (attacker->type == UnitType::ShopFalconMarksman ||
                                                        attacker->type == UnitType::ShopStormFalconRider ||
                                                        attacker->type == UnitType::ShopVoidStarWeaver ||
                                                        attacker->type == UnitType::ShopCelestialArchangel);

                    if (attacker->meleeRange > 65.0f && (!attacker->isFlying || isShopElite)) {
                        ProjectileKind pk = (attacker->type == UnitType::HeavyCatapult) ? ProjectileKind::Rock
                            : ((attacker->type == UnitType::SiegeMortar) ? ProjectileKind::Bomb
                            : ((exSpec->weaponStyle == 3 || exSpec->weaponStyle == 6) ? ProjectileKind::MagicBolt : ProjectileKind::Arrow));
                        float muzzleY = attacker->isFlying ? 19.0f : 13.0f;
                        launchProjectile(pk, attacker->pos + Vec3(0, muzzleY, 0), target->pos + Vec3(0, 8, 0), strikeDmg, attacker->extraSplashRadius, true, attacker->type, fxCol, attacker->armorPierceRatio, 1.18f);
                    } else {
                        target->takeDamage(strikeDmg);
                        addDamageFloatingText(strikeDmg, target->pos, fxCol);
                        spawnSparks(target->pos + Vec3(0, 8, 0), fxCol, 10);
                        if (attacker->extraSplashRadius > 1.0f) {
                            float spRadSq = attacker->extraSplashRadius * attacker->extraSplashRadius;
                            forEachGridZom(target->pos, attacker->extraSplashRadius, [&](Unit* z) {
                                if (!z->isDead && z != target) {
                                    float dx = z->pos.x - target->pos.x, dy = z->pos.y - target->pos.y, dz = z->pos.z - target->pos.z;
                                    if (dx * dx + dy * dy + dz * dz <= spRadSq) {
                                        float sdmg = strikeDmg * 0.65f;
                                        z->takeDamage(sdmg);
                                        if (attacker->extraSlowAmount > 0.0f) {
                                            z->slowTimer = std::max(z->slowTimer, 2.5f);
                                            z->slowRatio = std::max(z->slowRatio, attacker->extraSlowAmount);
                                        }
                                        if (inflictsBurn) z->burnTimer = std::max(z->burnTimer, 3.5f);
                                        if (inflictsStun) z->stunTimer = std::max(z->stunTimer, 0.65f);
                                        addDamageFloatingText(sdmg, z->pos, fxCol);
                                    }
                                }
                            });
                        }
                    }
                    if (attacker->extraSlowAmount > 0.0f) {
                        target->slowTimer = std::max(target->slowTimer, isShopElite ? 3.5f : 2.5f);
                        target->slowRatio = std::max(target->slowRatio, attacker->extraSlowAmount);
                        if (GetUnitMagicElement(attacker->type) == MagicElement::Ice && (rand() % 100) < getEffectiveIceFreezeChancePct(22)) {
                            target->stunTimer = std::max(target->stunTimer, getEffectiveIceFreezeDuration(1.8f));
                            spawnSparks(target->pos + Vec3(0, 10, 0), Color4(0.62f, 0.97f, 1.0f), 10);
                        }
                    }
                    if (inflictsBurn) target->burnTimer = std::max(target->burnTimer, 4.0f);
                    if (inflictsStun) target->stunTimer = std::max(target->stunTimer, 0.85f);
                    if (isShopElite && attacker->extraSplashRadius > 1.0f) {
                        float spRadSq = attacker->extraSplashRadius * attacker->extraSplashRadius;
                        forEachGridZom(target->pos, attacker->extraSplashRadius, [&](Unit* z) {
                            if (!z->isDead) {
                                float dx = z->pos.x - target->pos.x, dy = z->pos.y - target->pos.y, dz = z->pos.z - target->pos.z;
                                if (dx * dx + dy * dy + dz * dz <= spRadSq) {
                                    if (attacker->extraSlowAmount > 0.0f) {
                                        z->slowTimer = std::max(z->slowTimer, 3.0f);
                                        z->slowRatio = std::max(z->slowRatio, attacker->extraSlowAmount);
                                    }
                                    if (inflictsBurn) z->burnTimer = std::max(z->burnTimer, 3.5f);
                                    if (inflictsStun) z->stunTimer = std::max(z->stunTimer, 0.60f);
                                }
                            }
                        });
                    }
                    if (attacker->extraHealsAllies) {
                        float auraRange = isShopElite ? 165.0f : 105.0f;
                        float auraRangeSq = auraRange * auraRange;
                        float healAmt = isShopElite ? (95.0f + (float)exSpec->shopCoinPrice * 0.0005f) : 75.0f;
                        int healedCount = 0;
                        int maxTargets = isShopElite ? 4 : 1;
                        forEachGridDef(attacker->pos, auraRange, [&](Unit* ally) {
                            if (ally->isDead) return;
                            float dx = ally->pos.x - attacker->pos.x, dy = ally->pos.y - attacker->pos.y, dz = ally->pos.z - attacker->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= auraRangeSq) {
                                if (isShopElite && !IsWuVillageUnit(ally->type)) {
                                    ally->isBuffedByBanner = true;
                                    ally->bannerBuffTimer = std::max(ally->bannerBuffTimer, 6.0f);
                                }
                                if (ally->currentHp < ally->maxHp && healedCount < maxTargets) {
                                    float effHeal = healAmt * (ally->antiHealTimer > 0.0f ? std::max(0.0f, 1.0f - ally->antiHealRatio) : 1.0f);
                                    if (effHeal >= 1.0f) {
                                        ally->currentHp = std::min(ally->maxHp, ally->currentHp + effHeal);
                                        spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(0.35f, 1.0f, 0.55f), 6);
                                    }
                                    healedCount++;
                                }
                            }
                        });
                    }
                } else if (attacker->type == UnitType::ColossusCyclops) {
                    // Single-Use 20m Titan Cyclops: 65,000 AoE earthquake shockwave (+35% vs bosses, 75% armor shred, 2.5s stun) + Allied Morale Surge (+40% DMG)
                    if (attacker->cyclopsHasStruck) return;
                    attacker->cyclopsHasStruck = true;
                    attacker->cyclopsDepartTimer = 2.20f;
                    attacker->isInvulnerable = true;
                    attacker->isSelected = false;
                    attacker->hasCommandOrder = false;

                    Vec3 slamCenter = Vec3::lerp(attacker->pos, target->pos, 0.45f);
                    audio.playExplosion();
                    audio.playWarHorn();
                    spawnSparks(slamCenter + Vec3(0, 14, 0), Color4(1.0f, 0.42f, 0.14f), 65);
                    barrelShockwaves.push_back({ slamCenter, 220.0f, 0.0f, 0.78f, Color4(1.0f, 0.32f, 0.16f, 0.98f) });
                    addFloatingText("TITAN SEISMIC SLAM! 65K EARTHQUAKE", attacker->pos + Vec3(0, 108, 0), Color4(1.0f, 0.45f, 0.16f));

                    const float slamSq = 220.0f * 220.0f;
                    const float attSq = 150.0f * 150.0f;
                    forEachGridZom(slamCenter, 270.0f, [&](Unit* z) {
                        if (z->isDead || z->isDespawned) return;
                        float dx1 = z->pos.x - slamCenter.x, dy1 = z->pos.y - slamCenter.y, dz1 = z->pos.z - slamCenter.z;
                        float dx2 = z->pos.x - attacker->pos.x, dy2 = z->pos.y - attacker->pos.y, dz2 = z->pos.z - attacker->pos.z;
                        if (dx1 * dx1 + dy1 * dy1 + dz1 * dz1 <= slamSq || dx2 * dx2 + dy2 * dy2 + dz2 * dz2 <= attSq) {
                            float hitDmg = strikeDmg;
                            if (z->isBoss() || z->isMiniBoss() || z->isElite) hitDmg *= 1.35f;
                            float savedArm = z->armor;
                            z->armor *= 0.25f;
                            z->takeDamage(hitDmg);
                            z->armor = savedArm;
                            z->stunTimer = std::max(z->stunTimer, 2.5f);
                            addDamageFloatingText(hitDmg, z->pos, Color4(1.0f, 0.35f, 0.18f));
                            spawnSparks(z->pos + Vec3(0, 10, 0), Color4(1.0f, 0.55f, 0.18f), 10);
                        }
                    });

                    const float roarSq = 240.0f * 240.0f;
                    forEachGridDef(slamCenter, 240.0f, [&](Unit* ally) {
                        if (!ally || ally == attacker || ally->isDead) return;
                        float dx = ally->pos.x - slamCenter.x, dy = ally->pos.y - slamCenter.y, dz = ally->pos.z - slamCenter.z;
                        if (dx * dx + dy * dy + dz * dz <= roarSq) {
                            ally->bonusDamageBuff = std::max(ally->bonusDamageBuff, 1.40f);
                            ally->bonusDamageTimer = std::max(ally->bonusDamageTimer, 6.0f);
                            ally->bonusSpeedBuff = std::max(ally->bonusSpeedBuff, 1.25f);
                            ally->bonusSpeedTimer = std::max(ally->bonusSpeedTimer, 6.0f);
                            spawnSparks(ally->pos + Vec3(0, 10, 0), Color4(1.0f, 0.78f, 0.28f), 8);
                        }
                    });
                } else {
                    target->takeDamage(strikeDmg);
                    if (!target->isDead && target->bossMirrorShieldTimer > 0.0f && !IsWuVillageUnit(attacker->type)) {
                        attacker->takeDamage(strikeDmg * 0.35f);
                        spawnSparks(attacker->pos + Vec3(0, 12, 0), Color4(1.0f, 0.14f, 0.24f), 8);
                    }
                    spawnSparks(target->pos, attacker->isBuffedByBanner ? Color4(1.0f, 0.85f, 0.2f) : Color4(1, 1, 0.2f), 8);
                    addDamageFloatingText(strikeDmg, target->pos, attacker->isBuffedByBanner ? Color4(1.0f, 0.85f, 0.2f) : Color4(1, 1, 0.9f));
                }
            };

            // 4a-PRE. Strict Age of Empires RTS Command Movement (Runs BEFORE Miner/AI so troops strictly obey!)
            if (def->hasCommandOrder) {
                if (def->focusEnemyTarget) {
                    if (def->focusEnemyTarget->isDead || def->focusEnemyTarget->isDespawned) {
                        def->focusEnemyTarget = nullptr;
                        def->hasCommandOrder = false;
                        def->aiAutoOrder = false;
                        def->aiKeepDistance = false;
                        if (!IsOreHaulerType(def->type)) {
                            def->hasPlayerHoldPos = true;
                            def->guardPos = Vec3(def->pos.x, 0.0f, def->pos.z);
                            if (!def->isFlying) snapToDryLand(def->guardPos, getUnitCollisionRadius(def.get()), 1.0f);
                        }
                    } else {
                        Vec3 toEnemy = (def->focusEnemyTarget->pos - def->pos);
                        toEnemy.y = 0.0f;
                        float dist = toEnemy.length();
                        float aimYaw = -std::atan2(toEnemy.z, toEnemy.x) * 57.29578f;
                        float moveSpd = def->moveSpeed * (def->isBuffedByBanner ? 1.25f : 1.0f)
                              * (def->slowTimer > 0.0f ? std::clamp(def->slowRatio, 0.25f, 1.0f) : 1.0f);
                if (def->stunTimer > 0.0f) {
                    def->state = UnitState::Idle;
                    continue;
                }
                        float reach = std::max(def->meleeRange, 28.0f);
                        if (dist <= reach) {
                            landHeroFromCardForm(def.get());
                            smoothTurnUnit(def.get(), aimYaw, effectiveDt, 680.0f);
                            def->state = UnitState::Attack;
                            performDefenderStrike(def.get(), def->focusEnemyTarget);
                        } else {
                            applyHeroCardSprint(def.get(), moveSpd);
                            def->state = UnitState::Move;
                            stepUnitTowardsTarget(def.get(), def->focusEnemyTarget->pos, moveSpd, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                        }
                        continue;
                    }
                }

                // Pure Move / Reposition Command: NEVER cancel on nearby enemies! March cleanly to destination!
                // (AI intercept/advance orders cancel once an enemy enters strike range, unless kiting away.)
                if (def->hasCommandOrder) {
                    if (def->aiAutoOrder && !def->aiKeepDistance && def->stunTimer <= 0.0f) {
                        float engageReach = std::max(def->meleeRange, 34.0f);
                        float engageReachSq = engageReach * engageReach;
                        bool canHitFly = def->isFlying || def->meleeRange > 65.0f || def->isGeneralUnit();
                        bool enemyInReach = false;
                        forEachGridZom(def->pos, engageReach, [&](Unit* z) {
                            if (enemyInReach || z->isDead || z->isDespawned) return;
                            if (z == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) return;
                            if (z->isFlying && !canHitFly) return;
                            float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= engageReachSq) {
                                enemyInReach = true;
                            }
                        });
                        if (enemyInReach) {
                            def->hasCommandOrder = false;
                            def->aiAutoOrder = false;
                            def->aiKeepDistance = false;
                            def->marchStuckTimer = 0.0f;
                            def->guardPos = Vec3(def->pos.x, 0.0f, def->pos.z);
                        }
                    }
                }
                if (def->hasCommandOrder) {
                    float moveSpd = def->moveSpeed * (def->isBuffedByBanner ? 1.25f : 1.0f)
                              * (def->slowTimer > 0.0f ? std::clamp(def->slowRatio, 0.25f, 1.0f) : 1.0f);
                if (def->stunTimer > 0.0f) {
                    landHeroFromCardForm(def.get());
                    def->state = UnitState::Idle;
                    continue;
                }
                    float distToTarget = Vec3::distance(
                        Vec3(def->pos.x, 0.0f, def->pos.z),
                        Vec3(def->commandTargetPos.x, 0.0f, def->commandTargetPos.z));
                    float arriveRadius = def->aiAutoOrder ? 18.0f : 22.0f;
                    float stuckLimit = def->aiAutoOrder ? 2.6f : 4.5f;
                    if (distToTarget <= arriveRadius || def->marchStuckTimer >= stuckLimit) {
                        bool wasManualOrder = (!def->aiAutoOrder && !IsOreHaulerType(def->type));
                        def->hasCommandOrder = false;
                        def->aiAutoOrder = false;
                        def->aiKeepDistance = false;
                        def->marchStuckTimer = 0.0f;
                        def->guardPos = Vec3(def->pos.x, 0.0f, def->pos.z);
                        landHeroFromCardForm(def.get());
                        def->hasPlayerHoldPos = !IsOreHaulerType(def->type);
                        if (wasManualOrder) {
                            def->playerPinnedPos = true;
                            def->manualCommandHoldTimer = std::max(def->manualCommandHoldTimer, 20.0f);
                        }
                        def->state = UnitState::Idle;
                        smoothTurnUnit(def.get(), 0.0f, effectiveDt, 480.0f);
                    } else {
                        applyHeroCardSprint(def.get(), moveSpd);
                        stepUnitTowardsTarget(def.get(), def->commandTargetPos, moveSpd, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                        def->state = UnitState::Move;
                        continue;
                    }
                }
            }

            // 4a-HYPNO. Active Hypnosis Control Overrides (Mind-Control Betrayal / Sleep Trance / Reverse March)
            if (def->hypnoTimer > 0.0f) {
                if (def->activeHypnoKind == 2 || def->stunTimer > 0.0f) {
                    def->state = UnitState::Idle;
                    continue;
                }
                if (def->activeHypnoKind == 3) {
                    // Confusion Reverse-March: wanders West toward Castle Wall ignoring enemies
                    Vec3 westTarget(CASTLE_WALL_X + 12.0f, def->pos.y, def->pos.z);
                    float confSpd = def->moveSpeed * 0.72f;
                    stepUnitTowardsTarget(def.get(), westTarget, confSpd, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                    smoothTurnUnit(def.get(), 180.0f, effectiveDt, 520.0f);
                    def->state = UnitState::Move;
                    continue;
                }
                if (def->activeHypnoKind == 1) {
                    // Mind-Control Betrayal: seeks & strikes nearest allied defender at 45% DMG
                    Unit* betrayedAlly = nullptr;
                    float bestDSq = 220.0f * 220.0f;
                    forEachGridDef(def->pos, 220.0f, [&](Unit* other) {
                        if (!other || other->isDead || other == def.get()) return;
                        if (other->type == UnitType::ExplosiveBarrel) return;
                        float dx = other->pos.x - def->pos.x, dy = other->pos.y - def->pos.y, dz = other->pos.z - def->pos.z;
                        float dSq = dx * dx + dy * dy + dz * dz;
                        if (dSq < bestDSq) { bestDSq = dSq; betrayedAlly = other; }
                    });
                    float bestD = std::sqrt(bestDSq);
                    if (betrayedAlly) {
                        Vec3 toAlly = betrayedAlly->pos - def->pos;
                        toAlly.y = 0.0f;
                        float aimYaw = -std::atan2(toAlly.z, toAlly.x) * 57.29578f;
                        float reach = std::max(def->meleeRange, 28.0f);
                        if (bestD <= reach) {
                            smoothTurnUnit(def.get(), aimYaw, effectiveDt, 680.0f);
                            def->state = UnitState::Attack;
                            if (def->attackTimer >= def->attackSpeed) {
                                def->attackTimer = 0.0f;
                                def->attackSwingTimer = 0.28f;
                                float betrayDmg = std::max(8.0f, def->damage * 0.45f);
                                betrayedAlly->takeDamage(betrayDmg);
                                spawnSparks(betrayedAlly->pos + Vec3(0, 10, 0), Color4(0.92f, 0.22f, 1.0f), 8);
                                addDamageFloatingText(betrayDmg, betrayedAlly->pos, Color4(0.95f, 0.30f, 1.0f));
                            }
                        } else {
                            stepUnitTowardsTarget(def.get(), betrayedAlly->pos, def->moveSpeed * 0.85f, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                            def->state = UnitState::Move;
                        }
                        continue;
                    }
                }
            }

            // 4a. Special Ore Hauler Economy State Machine (Miner, Gold Caravan via Gear-Lift & Aerial Arcane Balloon)
            if (IsOreHaulerType(def->type)) {
                float haulSpeed = def->moveSpeed * std::max(1.0f, def->bonusSpeedBuff);
                if (def->isFlying) def->pos.y = 32.0f;
                // Rest during the 20-second Endless Dawn Setup Break!
                if (isEndlessMode && isEndlessDayBreak) {
                    def->state = UnitState::Idle;
                    def->attackSwingTimer = 0.0f;
                    continue;
                }
                Vec3 gearHopper = getGoldGearDropoffPos(def->pos.z);
                Vec3 castleDrop = def->isFlying ? Vec3(CASTLE_WALL_X + 18.0f, 32.0f, gearHopper.z) : gearHopper;

                auto distXZ = [](const Vec3& a, const Vec3& b) {
                    float dx = a.x - b.x;
                    float dz = a.z - b.z;
                    return std::sqrt(dx * dx + dz * dz);
                };

                // Find closest Ore Mine (safely East of Gear-Lift Hoppers in all stages!)
                Vec3 targetMinePos = Vec3(-85.0f, 0.0f, def->pos.z);
                if (!oreMines.empty()) {
                    float closestMineDist = 999999.0f;
                    for (const auto& mine : oreMines) {
                        float d = distXZ(def->pos, mine.pos);
                        if (d < closestMineDist) {
                            closestMineDist = d;
                            targetMinePos = mine.pos;
                        }
                    }
                }
                if (def->isFlying) targetMinePos.y = 32.0f;

                auto flyTowardsXZ = [&](const Vec3& target, float spd) {
                    float dx = target.x - def->pos.x;
                    float dz = target.z - def->pos.z;
                    float dist = std::sqrt(dx * dx + dz * dz);
                    if (dist > 0.001f) {
                        float step = std::min(dist, spd * effectiveDt);
                        def->pos.x += (dx / dist) * step;
                        def->pos.z += (dz / dist) * step;
                        def->rotationY = -std::atan2(dz, dx) * 57.29578f;
                    }
                    def->pos.y = 32.0f;
                };

                if (def->minerJobState == MinerJobState::SeekingMine) {
                    float d = distXZ(def->pos, targetMinePos);
                    if (d <= 22.0f) {
                        def->minerJobState = MinerJobState::Mining;
                        def->mineWorkTimer = 0.0f;
                        def->marchStuckTimer = 0.0f;
                        def->rotationY = -std::atan2(targetMinePos.z - def->pos.z, targetMinePos.x - def->pos.x) * 57.29578f;
                        def->state = UnitState::Idle;
                    } else {
                        if (def->isFlying) flyTowardsXZ(targetMinePos, haulSpeed);
                        else stepUnitTowardsTarget(def.get(), targetMinePos, haulSpeed, effectiveDt);
                        def->state = UnitState::Move;
                    }
                } else if (def->minerJobState == MinerJobState::Mining) {
                    def->rotationY = -std::atan2(targetMinePos.z - def->pos.z, targetMinePos.x - def->pos.x) * 57.29578f;
                    def->attackSwingTimer = 0.35f; // Visual pickaxe strike or arcane extraction beam animation
                    def->state = UnitState::Attack;
                    def->mineWorkTimer += effectiveDt;

                    if (def->mineWorkTimer >= def->strikeInterval) {
                        def->mineWorkTimer = 0.0f;
                        if (def->isFlying) {
                            spawnSparks(Vec3(targetMinePos.x, 4.0f, targetMinePos.z), Color4(0.35f, 0.95f, 1.0f), 10);
                        } else {
                            audio.playPickaxe();
                            spawnSparks(targetMinePos + Vec3(0, 5, 0), Color4(1.0f, 0.85f, 0.2f), 8);
                        }
                        int chunk = def->minerOreChunk;
                        int toAdd = std::min(chunk, def->backpackCapacity - def->oreCarried);
                        def->oreCarried += toAdd;
                        addFloatingText("+" + std::to_string(toAdd) + " ORE (" + std::to_string(def->oreCarried) + "/" + std::to_string(def->backpackCapacity) + ")",
                                        def->pos + Vec3(0, def->isFlying ? 14.0f : 18.0f, 0),
                                        def->isFlying ? Color4(0.42f, 0.95f, 1.0f) : Color4(1.0f, 0.85f, 0.2f));

                        if (def->oreCarried >= def->backpackCapacity) {
                            def->minerJobState = MinerJobState::ReturningToCastle;
                            def->marchStuckTimer = 0.0f;
                            addFloatingText(def->isFlying ? "SKY HOLD FULL! RETURNING" : "LOAD FULL! TO GEAR-LIFT",
                                            def->pos + Vec3(0, 22, 0), Color4(1.0f, 0.95f, 0.3f));
                        }
                    }
                } else if (def->minerJobState == MinerJobState::ReturningToCastle) {
                    float d = distXZ(def->pos, castleDrop);
                    bool arrived = def->isFlying ? (d <= 24.0f || def->pos.x <= CASTLE_WALL_X + 26.0f)
                                                 : (d <= 22.0f);
                    if (arrived) {
                        def->minerJobState = MinerJobState::Depositing;
                        def->marchStuckTimer = 0.0f;
                    } else {
                        if (def->isFlying) flyTowardsXZ(castleDrop, haulSpeed);
                        else stepUnitTowardsTarget(def.get(), castleDrop, haulSpeed, effectiveDt);
                        def->state = UnitState::Move;
                    }
                } else if (def->minerJobState == MinerJobState::Depositing) {
                    // Ground haulers empty at East-Bank Gear-Lift Hopper (zero bridge traffic!); Balloon drops into Treasury Vault
                    int depositedGold = scaleGoldEarned(def->oreCarried);
                    gold += depositedGold;
                    audio.playGold();
                    spawnSparks(def->pos + Vec3(0, 8, 0), Color4(1.0f, 0.9f, 0.2f), 20);
                    addFloatingText("+" + std::to_string(depositedGold) + (def->isFlying ? "G SKY VAULT!" : "G GEAR-LIFT!"),
                                    def->pos + Vec3(0, 22, 0), Color4(1.0f, 0.95f, 0.2f));
                    def->oreCarried = 0;
                    def->minerJobState = MinerJobState::SeekingMine;
                }

                // Ore Haulers strictly cannot engage or deal damage to undead
                continue;
            }

            // 4c. If defender is currently marching out from the castle gatehouse to its initial deploy target:
            if (def->isDeployingMarch) {
                float distToTarget = Vec3::distance(def->pos, def->deployTargetPos);
                // Only interrupt deployment for enemies within close combat range or once clearly past the gatehouse plaza
                Unit* aggroEnemy = nullptr;
                float aggroDist = (def->pos.x >= CASTLE_WALL_X + 68.0f)
                    ? std::max(def->meleeRange + 30.0f, 54.0f)
                    : std::max(def->meleeRange + 18.0f, 38.0f);
                float aggroDistSq = aggroDist * aggroDist;
                forEachGridZom(def->pos, aggroDist, [&](Unit* z) {
                    if (z->isDead) return;
                    float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                    float dSq = dx * dx + dy * dy + dz * dz;
                    if (dSq <= aggroDistSq) {
                        aggroDistSq = dSq;
                        aggroEnemy = z;
                    }
                });

                bool reachedDeploy = (distToTarget <= 22.0f);
                bool timedOutOnField = (def->marchStuckTimer >= 3.2f);
                if (reachedDeploy || timedOutOnField || aggroEnemy != nullptr) {
                    def->isDeployingMarch = false;
                    def->marchStuckTimer = 0.0f;
                    def->guardPos = def->pos;
                    def->state = UnitState::Idle;
                } else {
                    stepUnitTowardsTarget(def.get(), def->deployTargetPos, def->moveSpeed, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                    def->state = UnitState::Move;
                    continue; // Keep marching towards target before engaging in regular combat AI
                }
            }

            // Skip AI movement while the player is actively piloting this General with WASD
            if (def->isGeneralUnit() && def.get() == getActiveGeneral() && activeWasdTimer > 0.0f) {
                Unit* closeTarget = nullptr;
                float closeDist = std::max(def->meleeRange, 28.0f);
                float closeDistSq = closeDist * closeDist;
                forEachGridZom(def->pos, closeDist, [&](Unit* z) {
                    if (z->isDead) return;
                    float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                    float dSq = dx * dx + dy * dy + dz * dz;
                    if (dSq <= closeDistSq) {
                        closeDistSq = dSq;
                        closeTarget = z;
                    }
                });
                if (closeTarget && def->attackTimer <= 0.0f) {
                    performDefenderStrike(def.get(), closeTarget);
                }
                continue;
            }

            // Find target within narrowed defender vision range; ranged troops spread shots across crowded hordes (O(1) Spatial Grid)
            Unit* nearestTarget = nullptr;
            float nearestDist = def->visionRange;
            float bestScore = 1.0e18f;
            float visionSq = nearestDist * nearestDist;
            const bool defCanHitFly = def->isFlying || def->meleeRange > 65.0f || def->isGeneralUnit();
            const bool spreadHorde = (def->meleeRange > 65.0f && zombies.size() >= 3);

            forEachGridZom(def->pos, def->visionRange, [&](Unit* z) {
                if (z->isDead || z->isDespawned) return;
                if (z == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) return;
                if (z->isFlying && !defCanHitFly) return;
                float dx = z->pos.x - def->pos.x;
                if (std::abs(dx) > nearestDist) return;
                float dz = z->pos.z - def->pos.z;
                if (std::abs(dz) > nearestDist) return;
                float dy = z->pos.y - def->pos.y;
                float dSq = dx * dx + dy * dy + dz * dz;
                if (dSq <= visionSq) {
                    float score = dSq;
                    if (spreadHorde) {
                        score *= (1.0f + (float)z->frameClaimCount * 1.45f);
                    }
                    if (score < bestScore) {
                        bestScore = score;
                        nearestDist = std::sqrt(dSq);
                        nearestTarget = z;
                    }
                }
            });
            if (nearestTarget) {
                nearestTarget->frameClaimCount++;
            }

            if (nearestTarget) {
                // Smoothly turn to face the enemy target
                Vec3 toEnemy = (nearestTarget->pos - def->pos);
                float aimYaw = -std::atan2(toEnemy.z, toEnemy.x) * 57.29578f;

                float moveSpd = def->moveSpeed * (def->isBuffedByBanner ? 1.25f : 1.0f)
                              * (def->slowTimer > 0.0f ? std::clamp(def->slowRatio, 0.25f, 1.0f) : 1.0f);
                if (def->stunTimer > 0.0f) {
                    def->state = UnitState::Idle;
                    continue;
                }
                bool isSupportBacklineGen = (def->type == UnitType::HeroEmpressXuanYu || def->type == UnitType::HeroYume ||
                                             (IsOffBannerGeneral(def->type) && GetUnitKuroRoleInfo(def->type).category == UnitRoleCat::Support));
                float backlineMaxX = std::max(WALL_EAST_X + 75.0f, getPlayerDeployMaxX() * 0.42f);
                float meleeReach = std::max(def->meleeRange, 28.0f);
                if (isSupportBacklineGen && nearestDist < 66.0f && def->pos.x > WALL_EAST_X + 42.0f && !def->hasPlayerHoldPos) {
                    // Support/Healer General retreats West to safe rear while firing ranged Taiji magic!
                    Vec3 kiteWest(std::max(WALL_EAST_X + 34.0f, def->pos.x - 55.0f), 0.0f, def->pos.z);
                    stepUnitTowardsTarget(def.get(), kiteWest, moveSpd, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                    smoothTurnUnit(def.get(), aimYaw, effectiveDt, 680.0f);
                    def->state = UnitState::Move;
                    if (def->attackTimer <= 0.0f) performDefenderStrike(def.get(), nearestTarget);
                } else if (nearestDist <= meleeReach) {
                    landHeroFromCardForm(def.get());
                    smoothTurnUnit(def.get(), aimYaw, effectiveDt, 680.0f);
                    def->state = UnitState::Attack;
                    performDefenderStrike(def.get(), nearestTarget);
                } else if (isSupportBacklineGen && !def->hasPlayerHoldPos && def->pos.x >= backlineMaxX && nearestTarget->pos.x > def->pos.x) {
                    // Do NOT push support healer too far East past the safe rear ceiling (unless player-positioned)!
                    smoothTurnUnit(def.get(), aimYaw, effectiveDt, 480.0f);
                    def->state = UnitState::Idle;
                } else {
                    // Out of melee reach: flank smoothly around crowded allies toward enemy
                    Vec3 chaseTarget = nearestTarget->pos;
                    if (isSupportBacklineGen && !def->hasPlayerHoldPos) chaseTarget.x = std::min(chaseTarget.x, backlineMaxX);
                    applyHeroCardSprint(def.get(), moveSpd);
                    def->state = UnitState::Move;
                    stepUnitTowardsTarget(def.get(), chaseTarget, moveSpd, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                }
            } else if (def->hasPlayerHoldPos) {
                // Respect player's explicit commanded position instead of abandoning post to chase far down-lane!
                float distGuard = Vec3::distance(
                    Vec3(def->pos.x, 0.0f, def->pos.z),
                    Vec3(def->guardPos.x, 0.0f, def->guardPos.z));
                if (distGuard > 28.0f && def->marchStuckTimer < 2.2f) {
                    float moveSpd = def->moveSpeed * (def->isBuffedByBanner ? 1.25f : 1.0f)
                              * (def->slowTimer > 0.0f ? std::clamp(def->slowRatio, 0.25f, 1.0f) : 1.0f);
                if (def->stunTimer > 0.0f) {
                    landHeroFromCardForm(def.get());
                    def->state = UnitState::Idle;
                    continue;
                }
                    applyHeroCardSprint(def.get(), moveSpd);
                    stepUnitTowardsTarget(def.get(), def->guardPos, moveSpd, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                    def->state = UnitState::Move;
                } else {
                    if (def->marchStuckTimer >= 2.2f) {
                        def->guardPos = Vec3(def->pos.x, 0.0f, def->pos.z);
                        def->marchStuckTimer = 0.0f;
                    }
                    landHeroFromCardForm(def.get());
                    def->state = UnitState::Idle;
                    smoothTurnUnit(def.get(), 0.0f, effectiveDt, 360.0f);
                }
            } else {
                // No enemy inside normal sight range:
                // Only counter-engage nearby shooters when actively taking ranged fire (no full-map powercreep!)
                Unit* alertTarget = nullptr;
                if (def->underFireTimer > 0.0f && !IsOreHaulerType(def->type) && def->type != UnitType::ExplosiveBarrel) {
                    float alertDist = def->visionRange + 150.0f;
                    float alertDistSq = alertDist * alertDist;
                    forEachGridZom(def->pos, alertDist, [&](Unit* z) {
                        if (z->isDead || z->isDespawned) return;
                        if (z == queenUnitPtr && (queenFarewellSaid || isQueenRetreated)) return;
                        if (z->isFlying && !def->isFlying && def->meleeRange <= 65.0f && !def->isGeneralUnit()) return;
                        if (std::abs(z->pos.z - def->pos.z) > 200.0f) return;
                        float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                        float dSq = dx * dx + dy * dy + dz * dz;
                        if (dSq <= alertDistSq) {
                            alertDistSq = dSq;
                            alertTarget = z;
                        }
                    });
                }

                if (alertTarget != nullptr) {
                    def->state = UnitState::Move;
                    float moveSpd = def->moveSpeed * (def->isBuffedByBanner ? 1.25f : 1.0f)
                              * (def->slowTimer > 0.0f ? std::clamp(def->slowRatio, 0.25f, 1.0f) : 1.0f);
                if (def->stunTimer > 0.0f) {
                    landHeroFromCardForm(def.get());
                    def->state = UnitState::Idle;
                    continue;
                }
                    applyHeroCardSprint(def.get(), moveSpd);
                    Vec3 alertMove = alertTarget->pos;
                    if ((def->type == UnitType::HeroEmpressXuanYu || def->type == UnitType::HeroYume) && !def->hasPlayerHoldPos) {
                        alertMove.x = std::min(alertMove.x, std::max(WALL_EAST_X + 75.0f, getPlayerDeployMaxX() * 0.42f));
                    }
                    stepUnitTowardsTarget(def.get(), alertMove, moveSpd, effectiveDt, &defenders, CITY_MIN_X + 8.0f);
                } else {
                    if (isOpenWorldMode && def->isGeneralUnit()) {
                        Unit* leader = getActiveGeneral();
                        if (leader && leader != def.get()) {
                            int slotIdx = 0;
                            for (int si = 0; si < openWorldSlotCount; si++) {
                                if (openWorldSlots[si] == def.get()) { slotIdx = si; break; }
                            }
                            float followAng = (float)slotIdx * 1.45f + 2.2f;
                            float followRad = 58.0f + (float)(slotIdx % 2) * 22.0f;
                            def->guardPos = Vec3(
                                std::clamp(leader->pos.x + std::cos(followAng) * followRad, -860.0f, 860.0f),
                                0.0f,
                                std::clamp(leader->pos.z + std::sin(followAng) * followRad, -860.0f, 860.0f));
                        }
                    }
                    // Hold near assigned guard position instead of rushing across the entire map
                    float distGuard = Vec3::distance(
                        Vec3(def->pos.x, 0.0f, def->pos.z),
                        Vec3(def->guardPos.x, 0.0f, def->guardPos.z));
                    if (distGuard > 30.0f && def->marchStuckTimer < 2.2f && def->type != UnitType::ExplosiveBarrel) {
                        float moveSpd = def->moveSpeed * (def->isBuffedByBanner ? 1.25f : 1.0f)
                              * (def->slowTimer > 0.0f ? std::clamp(def->slowRatio, 0.25f, 1.0f) : 1.0f);
                if (def->stunTimer > 0.0f) {
                    landHeroFromCardForm(def.get());
                    def->state = UnitState::Idle;
                    continue;
                }
                        applyHeroCardSprint(def.get(), moveSpd);
                        stepUnitTowardsTarget(def.get(), def->guardPos, moveSpd, effectiveDt, &defenders, isOpenWorldMode ? -870.0f : (CITY_MIN_X + 8.0f));
                        def->state = UnitState::Move;
                    } else {
                        if (def->marchStuckTimer >= 2.2f) {
                            def->guardPos = Vec3(def->pos.x, 0.0f, def->pos.z);
                            def->marchStuckTimer = 0.0f;
                        }
                        landHeroFromCardForm(def.get());
                        def->state = UnitState::Idle;
                        smoothTurnUnit(def.get(), 0.0f, effectiveDt, 360.0f);
                    }
                }
            }

            if (def->type == UnitType::HeroChronoTraveler && !def->isDead) {
                float realDt = effectiveDt / std::max(0.5f, GetEffectiveSimSpeedMultiplier(gameSpeed));
                def->idleVoiceCd = std::max(0.0f, def->idleVoiceCd - realDt);
                bool activelyIdle = (def->state == UnitState::Idle && !def->isCardFlightForm &&
                                     def->attackSwingTimer <= 0.001f && def->skillCastAnimTimer <= 0.001f &&
                                     def->heroIntroTimer <= 0.001f &&
                                     !(def.get() == getActiveGeneral() && activeWasdTimer > 0.0f));
                if (activelyIdle) {
                    def->idleStillTimer += realDt;
                    if (def->idleStillTimer >= 180.0f) {
                        if (def->idleGachaAct < 0 || def->idleGachaAct >= 4) {
                            def->idleGachaAct = ModelDrawer::rollChronoGachaIdleAct(-1, def->animTime + def->pos.x);
                            def->idleGachaActTimer = 0.0f;
                        } else {
                            def->idleGachaActTimer += realDt;
                            float curDur = ModelDrawer::kChronoActDurs[def->idleGachaAct];
                            if (def->idleGachaActTimer >= curDur) {
                                def->idleGachaAct = ModelDrawer::rollChronoGachaIdleAct(def->idleGachaAct, def->animTime + def->idleStillTimer);
                                def->idleGachaActTimer = 0.0f;
                            }
                        }
                        if (def->idleVoiceCd <= 0.0f) {
                            float cyc = ModelDrawer::kChronoActStarts[def->idleGachaAct] + def->idleGachaActTimer;
                            if (cyc >= 2.0f && cyc <= 2.6f) {
                                audio.playChronoVoiceCarrot();
                                def->idleVoiceCd = 4.2f;
                            } else if (cyc >= 6.8f && cyc <= 7.4f) {
                                audio.playChronoVoiceGiggle();
                                def->idleVoiceCd = 4.5f;
                            } else if (cyc >= 10.6f && cyc <= 11.4f) {
                                audio.playChronoVoiceJuggle();
                                def->idleVoiceCd = 5.0f;
                            } else if (cyc >= 20.6f && cyc <= 21.4f) {
                                audio.playChronoVoiceBalance();
                                def->idleVoiceCd = 5.0f;
                            } else if (cyc >= 33.8f && cyc <= 34.5f) {
                                audio.playChronoVoicePortal();
                                def->idleVoiceCd = 5.0f;
                            }
                        }
                    } else {
                        def->idleGachaAct = -1;
                        def->idleGachaActTimer = 0.0f;
                    }
                } else {
                    def->idleStillTimer = 0.0f;
                    def->idleGachaAct = -1;
                    def->idleGachaActTimer = 0.0f;
                }
            }
        }

        // Helper for Outpost Tent structural damage & 4,000 AoE Blast Detonation on destruction
        auto damageOutpostTent = [&](OutpostTent& tent, float rawDmg) {
            if (tent.isDestroyed) return;
            tent.hp -= rawDmg;
            spawnSparks(tent.pos + Vec3(0, 6, 0), Color4(1.0f, 0.25f, 0.2f), 8);
            addDamageFloatingText(rawDmg, tent.pos + Vec3(0, 16, 0), Color4(1.0f, 0.35f, 0.2f));
            if (tent.hp <= 0.0f) {
                tent.hp = 0.0f;
                tent.isDestroyed = true;
                audio.playExplosion();
                spawnSparks(tent.pos + Vec3(0, 8, 0), Color4(1.0f, 0.45f, 0.05f), 75);
                spawnSparks(tent.pos + Vec3(0, 16, 0), Color4(1.0f, 0.95f, 0.2f), 55);
                addFloatingText("OUTPOST TENT DESTROYED! 4000 BLAST DMG!", tent.pos + Vec3(0, 32, 0), Color4(1.0f, 0.3f, 0.1f));
                const float tentBlastSq = 85.0f * 85.0f;
                forEachGridZom(tent.pos, 85.0f, [&](Unit* targetZ) {
                    if (!targetZ->isDead) {
                        float dx = targetZ->pos.x - tent.pos.x, dy = targetZ->pos.y - tent.pos.y, dz = targetZ->pos.z - tent.pos.z;
                        if (dx * dx + dy * dy + dz * dz <= tentBlastSq) {
                            targetZ->takeBlastDamage(4000.0f);
                            addDamageFloatingText(4000.0f, targetZ->pos, Color4(1.0f, 0.2f, 0.1f));
                        }
                    }
                });
            }
        };

        // 4d. Update Military Outpost Tents (Spawns soldiers every 10s; destroyed via direct hostile targeting)
        for (auto& tent : outpostTents) {
            if (tent.isDestroyed) continue;
            tent.bannerWave += effectiveDt * 3.0f;
            if (!isEndlessDayBreak) {
                tent.spawnTimer -= effectiveDt;
                if (tent.spawnTimer <= 0.0f) {
                    tent.spawnTimer = 10.0f;
                    if (countLivingDefenders() < MAX_FIELD_DEFENDERS) {
                        UnitType rType = (rand() % 3 == 0) ? UnitType::BattleMedic : ((rand() % 2 == 0) ? UnitType::Priest : UnitType::Knight);
                        auto reinforce = std::make_unique<Unit>(rType, tent.pos + Vec3(8.0f, 0, (float)(rand() % 16 - 8)), true);
                        reinforce->guardPos = reinforce->pos;
                        defenders.push_back(std::move(reinforce));
                        audio.playSwordSlash();
                        spawnSparks(tent.pos + Vec3(0, 8, 0), Color4(0.3f, 1.0f, 0.5f), 18);
                        addFloatingText("+REINFORCEMENTS (10s)!", tent.pos + Vec3(0, 22, 0), Color4(0.3f, 1.0f, 0.45f));
                    }
                }
            }
        }

        // 5. Update Zombies
        std::vector<std::unique_ptr<Unit>> spawnedMinions;
        for (auto& z : zombies) {
            if (z->isDead) {
                if (!z->hasCountedDeath) {
                    if (z->revivesLeft > 0) {
                        z->revivesLeft--;
                        z->isDead = false;
                        z->isDespawned = false;
                        z->deathTimer = 0.0f;
                        bool isHanba = (z->type == UnitType::UndeadWuAncestralGeneral);
                        z->currentHp = z->maxHp * (isHanba ? 0.35f : 0.65f);
                        z->moveSpeed *= (isHanba ? 1.40f : 1.0f);
                        z->damage *= (isHanba ? 1.35f : 1.0f);
                        z->bonusSpeedBuff = std::max(z->bonusSpeedBuff, 1.25f);
                        z->bonusSpeedTimer = 4.5f;
                        audio.playMagic();
                        Color4 revCol = isHanba ? Color4(1.0f, 0.42f, 0.12f) : (z->isVampireFaction() ? Color4(1.0f, 0.16f, 0.42f) : Color4(0.32f, 1.0f, 0.68f));
                        spawnSparks(z->pos + Vec3(0, 12, 0), revCol, 30);
                        addFloatingText(isHanba ? "BAT HOA COT! HANBA REBORN!" : (z->isVampireFaction() ? "BLOOD REBIRTH!" : "UNDEAD REBORN!"),
                                        z->pos + Vec3(0, 26, 0), revCol);
                        continue;
                    }
                    z->hasCountedDeath = true;
                    if (const ExtraUndeadSpec* usp = GetExtraUndeadSpec(z->type); usp && usp->explodesOnDeath) {
                        float blastDmg = z->damage * 6.5f;
                        audio.playExplosion();
                        spawnSparks(z->pos + Vec3(0, 10, 0), usp->glowCol, 45);
                        addFloatingText(z->type == UnitType::UndeadWuBroomHusk ? "THI DOC PLAGUE BURST!" : "BLIGHT ERUPTION!", z->pos + Vec3(0, 24, 0), usp->glowCol);
                        const float spSq = usp->splashRadius * usp->splashRadius;
                        forEachGridDef(z->pos, usp->splashRadius, [&](Unit* def) {
                            if (!def->isDead && !def->isFlying) {
                                float dx = def->pos.x - z->pos.x, dy = def->pos.y - z->pos.y, dz = def->pos.z - z->pos.z;
                                if (dx * dx + dy * dy + dz * dz <= spSq) {
                                    def->takeDamage(blastDmg);
                                    def->armor = std::max(0.0f, def->armor - 12.0f);
                                    if (z->type == UnitType::UndeadWuBroomHusk) {
                                        def->corpsePoisonTimer = std::max(def->corpsePoisonTimer, 6.0f);
                                    }
                                    addDamageFloatingText(blastDmg, def->pos, usp->glowCol);
                                }
                            }
                        });
                    }
                    if (!isEndlessMode && z->waveId == currentWave) {
                        waveKilledUndead++;
                    }
                }
                z->deathTimer += effectiveDt;
                float corpseDespawnDur = (zombies.size() > 55) ? 0.65f : 1.35f;
                if (!z->isDespawned && z->deathTimer >= corpseDespawnDur) {
                    z->isDespawned = true;
                    // No bonus gold on undead kill (prevents wave-stalling & endless summon gold farming exploit)
                    if (z->isMiniBoss()) {
                        audio.playWarHorn();
                        addFloatingText("[MINI-BOSS SLAIN!]", z->pos + Vec3(0, 32, 0), Color4(1.0f, 0.95f, 0.2f));
                    }
                }
                continue;
            }

            if (isStagePrepPhase) continue;

            z->animTime += effectiveDt * 3.0f;
            z->attackTimer -= effectiveDt;
            if (z->attackSwingTimer > 0.0f) {
                z->attackSwingTimer = std::max(0.0f, z->attackSwingTimer - effectiveDt);
            }
            float zMoveMult = applyUnitStatusTick(z.get(), effectiveDt);
            if (z->isDead) continue;
            if (z->stunTimer > 0.0f && !z->isBoss()) {
                z->state = UnitState::Idle;
                continue;
            }

            // 9 Canonical East Asian Folklore Jiangshi Distinct Mechanics (Ranks 1..9)
            if (z->type >= UnitType::UndeadWuWeakestJiangshi && z->type <= UnitType::UndeadWuAncestralGeneral && !z->isDead) {
                // Passive Stun Immunity on Tongjia (Bronze Bell) & Hanba (Drought Sovereign)
                if (z->type == UnitType::UndeadWuBoulderJiangshi || z->type == UnitType::UndeadWuAncestralGeneral) {
                    z->stunTimer = 0.0f;
                }
                // Maojiang (Furred Berserker): Rips Forehead Talisman once HP drops <= 50%!
                if (z->type == UnitType::UndeadWuHerbalistZombie && !z->jiangshiEnraged && z->currentHp <= z->maxHp * 0.50f) {
                    z->jiangshiEnraged = true;
                    z->currentHp = std::min(z->maxHp, z->currentHp + z->maxHp * 0.15f);
                    z->moveSpeed *= 1.85f;
                    z->attackSpeed = std::max(0.45f, z->attackSpeed * 0.55f);
                    z->damage *= 1.35f;
                    spawnSparks(z->pos + Vec3(0, 14, 0), Color4(1.0f, 0.24f, 0.20f), 26);
                    addFloatingText("SEAL TORN! MAOJIANG BERSERK!", z->pos + Vec3(0, 28, 0), Color4(1.0f, 0.30f, 0.22f));
                }
                // Jinjia (Golden Marshal): Continuous Golden Corpse Aura (+300 ARM & Stun Immunity to nearby Jiangshis)
                if (z->type == UnitType::UndeadWuStoneMillBrute) {
                    const float jRadSq = 115.0f * 115.0f;
                    forEachGridZom(z->pos, 115.0f, [&](Unit* allyJ) {
                        if (!allyJ->isDead && allyJ->type >= UnitType::UndeadWuWeakestJiangshi && allyJ->type <= UnitType::UndeadWuAncestralGeneral) {
                            float dx = allyJ->pos.x - z->pos.x, dz = allyJ->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= jRadSq) {
                                allyJ->bonusArmorBuff = std::max(allyJ->bonusArmorBuff, 300.0f);
                                allyJ->bonusArmorTimer = 0.8f;
                                allyJ->stunTimer = 0.0f;
                            }
                        }
                    });
                }
                // Hanba (Drought Sovereign): Continuous Scorched-Earth Aura (100% Anti-Heal in 115u)
                if (z->type == UnitType::UndeadWuAncestralGeneral) {
                    const float hRadSq = 115.0f * 115.0f;
                    forEachGridDef(z->pos, 115.0f, [&](Unit* def) {
                        if (!def->isDead) {
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= hRadSq) {
                                def->antiHealTimer = std::max(def->antiHealTimer, 1.2f);
                                def->antiHealRatio = 1.0f;
                            }
                        }
                    });
                }

                z->jiangshiSpecialCd -= effectiveDt;
                if (z->jiangshiSpecialCd <= 0.0f) {
                    if (z->type == UnitType::UndeadWuWeakestJiangshi) {
                        // 1. Baijiang: Hop-Vault OVER frontline melee block onto backline archers/miners!
                        bool frontBlocked = false;
                        Unit* backTarget = nullptr;
                        forEachGridDef(z->pos, 175.0f, [&](Unit* def) {
                            if (def->isDead || def->isFlying) return;
                            float dx = z->pos.x - def->pos.x;
                            if (dx > 0.0f && dx <= 52.0f && std::abs(def->pos.z - z->pos.z) <= 36.0f) frontBlocked = true;
                            if (dx > 65.0f && dx <= 165.0f && (!backTarget || def->pos.x < backTarget->pos.x)) backTarget = def;
                        });
                        if (frontBlocked && backTarget) {
                            z->jiangshiSpecialCd = 3.8f;
                            z->pos.x = std::max(CASTLE_WALL_X + 26.0f, z->pos.x - 90.0f);
                            z->pos.z = std::clamp(backTarget->pos.z, getFieldMinZ() + 18.0f, getFieldMaxZ() - 18.0f);
                            z->attackSwingTimer = 0.55f;
                            spawnSparks(z->pos + Vec3(0, 12, 0), Color4(0.86f, 0.92f, 1.0f), 16);
                            addFloatingText("BAIJIANG VAULT LEAP!", z->pos + Vec3(0, 26, 0), Color4(0.88f, 0.94f, 1.0f));
                        } else {
                            z->jiangshiSpecialCd = 0.9f;
                        }
                    } else if (z->type == UnitType::UndeadWuBroomHusk) {
                        // 2. Lyujiang: Corpse Plague Miasma (infects soldiers -> turn into Baijiang on death!)
                        z->jiangshiSpecialCd = 3.6f;
                        int hitCnt = 0;
                        const float rSq = 82.0f * 82.0f;
                        forEachGridDef(z->pos, 82.0f, [&](Unit* def) {
                            if (def->isDead || def->isFlying) return;
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= rSq) {
                                def->corpsePoisonTimer = std::max(def->corpsePoisonTimer, 6.0f);
                                def->takeDamage(z->damage * 0.85f);
                                hitCnt++;
                            }
                        });
                        if (hitCnt > 0) {
                            z->attackSwingTimer = 0.5f;
                            spawnSparks(z->pos + Vec3(0, 10, 0), Color4(0.38f, 1.0f, 0.44f), 20);
                            addFloatingText("THI DOC CORPSE PLAGUE!", z->pos + Vec3(0, 24, 0), Color4(0.38f, 1.0f, 0.44f));
                        } else z->jiangshiSpecialCd = 0.8f;
                    } else if (z->type == UnitType::UndeadWuIronChainJiangshi) {
                        // 3. Heijiang: Qing Iron Shackles (-50% ATK speed, -60% Move, +1.5s skill delay)
                        z->jiangshiSpecialCd = 4.0f;
                        int hitCnt = 0;
                        const float rSq = 82.0f * 82.0f;
                        forEachGridDef(z->pos, 82.0f, [&](Unit* def) {
                            if (def->isDead || def->isFlying) return;
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= rSq) {
                                def->jiangshiAtkSlowTimer = std::max(def->jiangshiAtkSlowTimer, 3.2f);
                                def->slowTimer = std::max(def->slowTimer, 3.2f);
                                def->slowRatio = std::min(def->slowRatio, 0.40f);
                                def->wuSkillCd += 1.5f;
                                def->takeDamage(z->damage * 0.95f);
                                hitCnt++;
                            }
                        });
                        if (hitCnt > 0) {
                            z->attackSwingTimer = 0.55f;
                            spawnSparks(z->pos + Vec3(0, 10, 0), Color4(0.45f, 0.86f, 1.0f), 20);
                            addFloatingText("IRON SHACKLES! -50% ASPD", z->pos + Vec3(0, 24, 0), Color4(0.45f, 0.86f, 1.0f));
                        } else z->jiangshiSpecialCd = 0.8f;
                    } else if (z->type == UnitType::UndeadWuHerbalistZombie) {
                        // 4. Maojiang: Frenzy Blood-Claw Cleave (-Armor)
                        z->jiangshiSpecialCd = z->jiangshiEnraged ? 2.4f : 4.0f;
                        int hitCnt = 0;
                        const float rSq = 68.0f * 68.0f;
                        forEachGridDef(z->pos, 68.0f, [&](Unit* def) {
                            if (def->isDead || def->isFlying) return;
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= rSq) {
                                float cDmg = z->damage * (z->jiangshiEnraged ? 1.55f : 1.15f);
                                def->takeDamage(cDmg);
                                def->armor = std::max(0.0f, def->armor - 20.0f);
                                addDamageFloatingText(cDmg, def->pos, Color4(1.0f, 0.32f, 0.28f));
                                hitCnt++;
                            }
                        });
                        if (hitCnt > 0) {
                            z->attackSwingTimer = 0.5f;
                            spawnSparks(z->pos + Vec3(0, 12, 0), Color4(1.0f, 0.28f, 0.22f), 18);
                        } else z->jiangshiSpecialCd = 0.8f;
                    } else if (z->type == UnitType::UndeadWuBoulderJiangshi) {
                        // 5. Tongjia: Bronze Bell Shockwave (Knocks back frontline -32u + 1.2s Stun!)
                        z->jiangshiSpecialCd = 4.4f;
                        int hitCnt = 0;
                        const float rSq = 92.0f * 92.0f;
                        forEachGridDef(z->pos, 92.0f, [&](Unit* def) {
                            if (def->isDead || def->isFlying) return;
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= rSq) {
                                float bDmg = z->damage * 1.40f;
                                def->takeDamage(bDmg);
                                def->pos.x = std::max(CASTLE_WALL_X + 20.0f, def->pos.x - 32.0f);
                                def->stunTimer = std::max(def->stunTimer, 1.2f);
                                addDamageFloatingText(bDmg, def->pos, Color4(1.0f, 0.74f, 0.22f));
                                hitCnt++;
                            }
                        });
                        if (hitCnt > 0) {
                            z->attackSwingTimer = 0.6f;
                            audio.playWarHorn();
                            spawnSparks(z->pos + Vec3(0, 14, 0), Color4(1.0f, 0.74f, 0.22f), 26);
                            addFloatingText("BRONZE BELL KNOCKBACK!", z->pos + Vec3(0, 28, 0), Color4(1.0f, 0.78f, 0.24f));
                        } else z->jiangshiSpecialCd = 0.8f;
                    } else if (z->type == UnitType::UndeadWuRogueCultivator) {
                        // 6. Yinjia: Raises 3.5s Bagua Mirror (35% Projectile Reflect!)
                        z->jiangshiSpecialCd = 6.2f;
                        z->jiangshiMirrorShieldTimer = 3.5f;
                        z->attackSwingTimer = 0.55f;
                        spawnSparks(z->pos + Vec3(0, 14, 0), Color4(0.42f, 0.96f, 1.0f), 22);
                        addFloatingText("BAGUA MIRROR SHIELD!", z->pos + Vec3(0, 26, 0), Color4(0.42f, 0.96f, 1.0f));
                    } else if (z->type == UnitType::UndeadWuStoneMillBrute) {
                        // 7. Jinjia: Golden Coffin Marshal summons 2 Baijiang/Lyujiang reinforcements!
                        z->jiangshiSpecialCd = 7.0f;
                        if ((int)(zombies.size() + spawnedMinions.size()) < 130) {
                            z->attackSwingTimer = 0.6f;
                            audio.playWarHorn();
                            spawnSparks(z->pos + Vec3(0, 14, 0), Color4(1.0f, 0.86f, 0.24f), 24);
                            addFloatingText("COFFIN SUMMON! +2 JIANGSHI", z->pos + Vec3(0, 28, 0), Color4(1.0f, 0.86f, 0.24f));
                            for (int side = -1; side <= 1; side += 2) {
                                UnitType jt = (side < 0) ? UnitType::UndeadWuWeakestJiangshi : UnitType::UndeadWuBroomHusk;
                                float sz = std::clamp(z->pos.z + (float)side * 28.0f, getFieldMinZ() + 18.0f, getFieldMaxZ() - 18.0f);
                                float sx = std::clamp(z->pos.x - 18.0f, CASTLE_WALL_X + 24.0f, getFieldMaxX() - 20.0f);
                                auto minion = std::make_unique<Unit>(jt, Vec3(sx, 0.0f, sz), false);
                                minion->rotationY = 180.0f;
                                applyDifficultyToHostile(minion.get());
                                spawnedMinions.push_back(std::move(minion));
                            }
                        }
                    } else if (z->type == UnitType::UndeadWuLanternSpecter) {
                        // 8. Feijiang: Ghost-Blinks -72u toward backline healers & bursts 85% Anti-Heal Ghost Fire!
                        z->jiangshiSpecialCd = 4.6f;
                        if (z->currentHp < z->maxHp * 0.78f && z->pos.x > CASTLE_WALL_X + 95.0f) {
                            z->pos.x = std::max(CASTLE_WALL_X + 36.0f, z->pos.x - 72.0f);
                            addFloatingText("FEIJIANG GHOST BLINK!", z->pos + Vec3(0, 32, 0), Color4(0.38f, 1.0f, 0.88f));
                        }
                        const float rSq = 95.0f * 95.0f;
                        int hitCnt = 0;
                        forEachGridDef(z->pos, 95.0f, [&](Unit* def) {
                            if (def->isDead) return;
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= rSq) {
                                def->antiHealTimer = std::max(def->antiHealTimer, 5.5f);
                                def->antiHealRatio = std::max(def->antiHealRatio, 0.85f);
                                def->takeDamage(z->damage * 1.15f);
                                hitCnt++;
                            }
                        });
                        if (hitCnt > 0) {
                            z->attackSwingTimer = 0.5f;
                            spawnSparks(z->pos + Vec3(0, 18, 0), Color4(0.38f, 1.0f, 0.88f), 20);
                        }
                    } else if (z->type == UnitType::UndeadWuAncestralGeneral) {
                        // 9. Hanba: Scorched Drought Inferno Wave (120u AoE + -40 Armor + Burn + 100% Anti-Heal!)
                        z->jiangshiSpecialCd = 4.2f;
                        const float rSq = 120.0f * 120.0f;
                        int hitCnt = 0;
                        forEachGridDef(z->pos, 120.0f, [&](Unit* def) {
                            if (def->isDead) return;
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dz * dz <= rSq) {
                                float hDmg = z->damage * 1.85f;
                                def->takeDamage(hDmg);
                                def->armor = std::max(0.0f, def->armor - 40.0f);
                                def->burnTimer = std::max(def->burnTimer, 4.0f);
                                def->antiHealTimer = std::max(def->antiHealTimer, 4.0f);
                                def->antiHealRatio = 1.0f;
                                addDamageFloatingText(hDmg, def->pos, Color4(1.0f, 0.42f, 0.12f));
                                if (z->lifestealRatio > 0.0f) {
                                    z->currentHp = std::min(z->maxHp, z->currentHp + hDmg * z->lifestealRatio * 0.30f);
                                }
                                hitCnt++;
                            }
                        });
                        if (hitCnt > 0) {
                            z->attackSwingTimer = 0.6f;
                            audio.playExplosion();
                            spawnSparks(z->pos + Vec3(0, 14, 0), Color4(1.0f, 0.42f, 0.12f), 28);
                            addFloatingText("HANBA DROUGHT INFERNO!", z->pos + Vec3(0, 30, 0), Color4(1.0f, 0.42f, 0.12f));
                        } else z->jiangshiSpecialCd = 0.8f;
                    }
                }
            }

            // Sanguine Blood Countess Aura: Periodically mends nearby Vampires in blood mist!
            if (z->type == UnitType::VampireBloodMage && !z->isDead) {
                z->abilityTimer += effectiveDt;
                if (z->abilityTimer >= z->abilityCooldown) {
                    z->abilityTimer = 0.0f;
                    z->attackSwingTimer = 0.55f;
                    spawnSparks(z->pos + Vec3(0, 12, 0), Color4(1.0f, 0.12f, 0.22f), 22);
                    addFloatingText("BLOOD MEND!", z->pos + Vec3(0, 22, 0), Color4(1.0f, 0.25f, 0.32f));
                    const float bmSq = 125.0f * 125.0f;
                    forEachGridZom(z->pos, 125.0f, [&](Unit* allyV) {
                        if (!allyV->isDead && allyV->isVampireFaction()) {
                            float dx = allyV->pos.x - z->pos.x, dy = allyV->pos.y - z->pos.y, dz = allyV->pos.z - z->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= bmSq) {
                                float healAmt = std::min(allyV->maxHp * 0.04f, 65.0f);
                                allyV->currentHp = std::min(allyV->maxHp, allyV->currentHp + healAmt);
                                spawnSparks(allyV->pos + Vec3(0, 10, 0), Color4(0.95f, 0.15f, 0.25f), 8);
                            }
                        }
                    });
                }
            }

            // Tactical Specialist Undead & Vampire Support Auras (1=Heal, 2=ATK/Spd Buff, 3=Armor Buff)
            if (z->tacticalBuffRole >= 1 && z->tacticalBuffRole <= 3 && !z->isDead) {
                z->abilityTimer += effectiveDt;
                if (z->abilityTimer >= z->abilityCooldown) {
                    z->abilityTimer = 0.0f;
                    z->attackSwingTimer = 0.50f;
                    const float tacSq = 140.0f * 140.0f;
                    bool isVamp = z->isVampireFaction();
                    if (z->tacticalBuffRole == 1) {
                        forEachGridZom(z->pos, 140.0f, [&](Unit* allyZ) {
                            if (!allyZ->isDead) {
                                float dx = allyZ->pos.x - z->pos.x, dz = allyZ->pos.z - z->pos.z;
                                if (dx * dx + dz * dz <= tacSq) {
                                    float h = isVamp ? std::min(allyZ->maxHp * 0.045f, 220.0f) : std::min(allyZ->maxHp * 0.08f, 360.0f);
                                    allyZ->currentHp = std::min(allyZ->maxHp, allyZ->currentHp + h);
                                }
                            }
                        });
                        spawnSparks(z->pos + Vec3(0, 12, 0), isVamp ? Color4(1.0f, 0.25f, 0.58f) : Color4(0.35f, 1.0f, 0.58f), 18);
                        addFloatingText(isVamp ? "BLOOD CHALICE HEAL!" : "SOUL MEND!", z->pos + Vec3(0, 24, 0),
                                        isVamp ? Color4(1.0f, 0.35f, 0.62f) : Color4(0.35f, 1.0f, 0.58f));
                    } else if (z->tacticalBuffRole == 2) {
                        forEachGridZom(z->pos, 140.0f, [&](Unit* allyZ) {
                            if (!allyZ->isDead) {
                                float dx = allyZ->pos.x - z->pos.x, dz = allyZ->pos.z - z->pos.z;
                                if (dx * dx + dz * dz <= tacSq) {
                                    allyZ->bonusDamageBuff = std::max(allyZ->bonusDamageBuff, 1.35f);
                                    allyZ->bonusDamageTimer = std::max(allyZ->bonusDamageTimer, 5.5f);
                                    allyZ->bonusSpeedBuff = std::max(allyZ->bonusSpeedBuff, 1.28f);
                                    allyZ->bonusSpeedTimer = std::max(allyZ->bonusSpeedTimer, 5.5f);
                                }
                            }
                        });
                        spawnSparks(z->pos + Vec3(0, 12, 0), Color4(1.0f, 0.42f, 0.22f), 18);
                        addFloatingText(isVamp ? "CRIMSON FRENZY (+35% ATK)!" : "WAR CHANT (+35% ATK)!", z->pos + Vec3(0, 24, 0), Color4(1.0f, 0.52f, 0.24f));
                    } else if (z->tacticalBuffRole == 3) {
                        forEachGridZom(z->pos, 140.0f, [&](Unit* allyZ) {
                            if (!allyZ->isDead) {
                                float dx = allyZ->pos.x - z->pos.x, dz = allyZ->pos.z - z->pos.z;
                                if (dx * dx + dz * dz <= tacSq) {
                                    allyZ->bonusArmorBuff = std::max(allyZ->bonusArmorBuff, 180.0f);
                                    allyZ->bonusArmorTimer = std::max(allyZ->bonusArmorTimer, 6.0f);
                                }
                            }
                        });
                        spawnSparks(z->pos + Vec3(0, 12, 0), Color4(0.45f, 0.86f, 1.0f), 18);
                        addFloatingText(isVamp ? "BLOOD AEGIS (+180 ARM)!" : "IRON CRYPT (+180 ARM)!", z->pos + Vec3(0, 24, 0), Color4(0.45f, 0.88f, 1.0f));
                    }
                }
            }

            // Necromancer Dark Corpse Raising Ability (Raises 2 Skeleton Footmen every 20.0s, capped to keep field balanced)
            if (z->type == UnitType::Necromancer && !z->isDead) {
                z->abilityTimer += effectiveDt;
                if (z->abilityTimer >= z->abilityCooldown) {
                    z->abilityTimer = 0.0f;
                    if ((int)(zombies.size() + spawnedMinions.size()) < 145) {
                        z->attackSwingTimer = 0.6f;
                        audio.playWarHorn();
                        spawnSparks(z->pos + Vec3(0, 8, 0), Color4(0.2f, 0.95f, 0.4f), 20);
                        addFloatingText("DARK CORPSE SUMMON!", z->pos + Vec3(0, 22, 0), Color4(0.2f, 0.95f, 0.4f));
                        for (int side = -1; side <= 1; side += 2) {
                            float sz = std::clamp(z->pos.z + (float)side * 28.0f, getFieldMinZ() + 18.0f, getFieldMaxZ() - 18.0f);
                            float sx = std::clamp(z->pos.x - 14.0f, CASTLE_WALL_X + 24.0f, getFieldMaxX() - 22.0f);
                            auto minion = std::make_unique<Unit>(UnitType::ZombieStandard, Vec3(sx, 0.0f, sz), false);
                            minion->rotationY = 180.0f;
                            applyDifficultyToHostile(minion.get());
                            if (zombies.size() < 75) promoteAct2EliteAndSpeed(minion.get());
                            spawnSparks(minion->pos, Color4(0.2f, 0.9f, 0.3f), 10);
                            spawnedMinions.push_back(std::move(minion));
                        }
                    }
                }
            }

            // Endless Calamity Mini-Boss Telegraphed Ability Engine
            if (z->isMiniBoss() && !z->isDead) {
                float minXClamp = CASTLE_WALL_X + 15.0f;
                float maxXClamp = getFieldMaxX() - 10.0f;
                float minZClamp = getFieldMinZ() + 20.0f;
                float maxZClamp = getFieldMaxZ() - 20.0f;

                if (z->isBossWindup) {
                    z->bossWindupTimer += effectiveDt;
                    z->state = UnitState::Idle;

                    // Nether Colossus pulls nearby defenders subtly toward singularity core while channeling
                    if (z->type == UnitType::MiniBossNetherColossus) {
                        const float pullSq = 135.0f * 135.0f;
                        forEachGridDef(z->pos, 135.0f, [&](Unit* def) {
                            if (!def->isDead && !def->isFlying) {
                                float dx = z->pos.x - def->pos.x, dy = z->pos.y - def->pos.y, dz = z->pos.z - def->pos.z;
                                if (dx * dx + dy * dy + dz * dz <= pullSq) {
                                    Vec3 pull(dx, 0.0f, dz);
                                    float len = pull.length();
                                    if (len > 14.0f) {
                                        def->pos += (pull / len) * (18.0f * effectiveDt);
                                        def->pos.x = std::clamp(def->pos.x, minXClamp, maxXClamp);
                                        def->pos.z = std::clamp(def->pos.z, minZClamp, maxZClamp);
                                    }
                                }
                            }
                        });
                    }

                    if (z->bossWindupTimer >= z->bossWindupDuration) {
                        z->isBossWindup = false;
                        z->bossWindupTimer = 0.0f;
                        z->abilityTimer = 0.0f;
                        z->attackSwingTimer = 0.72f;

                        int tier = getDifficultyTier();
                        const DifficultyConfig& dc = getDifficultyConfig();
                        int struckCount = 0;
                        auto applyMiniBossDisrupt = [&](Unit* d) {
                            struckCount++;
                            if (tier >= 1) {
                                d->slowTimer = std::max(d->slowTimer, 2.2f);
                                d->slowRatio = 0.65f;
                            }
                            if (tier >= 2) {
                                d->hasCommandOrder = false;
                                d->attackTimer = std::max(d->attackTimer, d->attackSpeed * 0.85f);
                            }
                            if (tier >= 4) {
                                d->burnTimer = std::max(d->burnTimer, 3.0f);
                            }
                        };

                        if (z->type == UnitType::MiniBossGraveTitan) {
                            audio.playExplosion();
                            spawnSparks(z->pos, Color4(0.3f, 1.0f, 0.4f), 45);
                            addFloatingText("SEISMIC STOMP! FORMATION BROKEN!", z->pos + Vec3(0, 34, 0), Color4(1.0f, 0.4f, 0.1f));
                            float hitDmg = 85.0f * dc.dmgMult;
                            const float gtSq = 95.0f * 95.0f;
                            forEachGridDef(z->pos, 95.0f, [&](Unit* def) {
                                if (!def->isDead) {
                                    float dx = def->pos.x - z->pos.x, dy = def->pos.y - z->pos.y, dz = def->pos.z - z->pos.z;
                                    if (dx * dx + dy * dy + dz * dz <= gtSq) {
                                        def->pos.x = std::clamp(def->pos.x - 48.0f, minXClamp, maxXClamp);
                                        def->pos.z = std::clamp(def->pos.z + (float)(rand() % 50 - 25), minZClamp, maxZClamp);
                                        def->stunTimer = 1.8f;
                                        def->isDeployingMarch = false;
                                        def->takeDamage(hitDmg);
                                        applyMiniBossDisrupt(def);
                                        addDamageFloatingText(hitDmg, def->pos, Color4(1.0f, 0.4f, 0.1f));
                                        spawnSparks(def->pos, Color4(1.0f, 0.5f, 0.2f), 12);
                                    }
                                }
                            });
                        } else if (z->type == UnitType::MiniBossAbyssalButcher) {
                            audio.playSwordSlash();
                            audio.playWarHorn();
                            float startX = z->pos.x;
                            z->pos.x = std::max(CASTLE_WALL_X + 25.0f, z->bossChargeTarget.x);
                            spawnSparks(z->pos, Color4(1.0f, 0.1f, 0.1f), 50);
                            addFloatingText("BULLDOZER CHARGE! FRONT LINE SHATTERED!", z->pos + Vec3(0, 34, 0), Color4(1.0f, 0.15f, 0.15f));
                            float hitDmg = 115.0f * dc.dmgMult;
                            float midX = (startX + z->pos.x) * 0.5f;
                            float spanR = std::abs(startX - z->pos.x) * 0.5f + 40.0f;
                            forEachGridDef(Vec3(midX, 0.0f, z->pos.z), spanR, [&](Unit* def) {
                                if (!def->isDead && def->pos.x >= z->pos.x - 25.0f && def->pos.x <= startX + 20.0f && std::abs(def->pos.z - z->pos.z) <= 32.0f) {
                                    float flingZ = (def->pos.z >= z->pos.z) ? 45.0f : -45.0f;
                                    def->pos.z = std::clamp(def->pos.z + flingZ, minZClamp, maxZClamp);
                                    def->stunTimer = 1.6f;
                                    def->isDeployingMarch = false;
                                    def->takeDamage(hitDmg);
                                    applyMiniBossDisrupt(def);
                                    addDamageFloatingText(hitDmg, def->pos, Color4(1.0f, 0.2f, 0.2f));
                                    spawnSparks(def->pos, Color4(1.0f, 0.2f, 0.2f), 15);
                                }
                            });
                        } else if (z->type == UnitType::MiniBossDreadRevenant) {
                            audio.playSwordSlash();
                            spawnSparks(z->pos, Color4(0.2f, 0.8f, 1.0f), 45);
                            addFloatingText("BLADE TEMPEST! RANKS SCATTERED!", z->pos + Vec3(0, 34, 0), Color4(0.2f, 0.85f, 1.0f));
                            float hitDmg = 95.0f * dc.dmgMult;
                            const float drSq = 105.0f * 105.0f;
                            forEachGridDef(z->pos, 105.0f, [&](Unit* def) {
                                if (!def->isDead) {
                                    float dx = def->pos.x - z->pos.x, dy = def->pos.y - z->pos.y, dz = def->pos.z - z->pos.z;
                                    if (dx * dx + dy * dy + dz * dz <= drSq) {
                                        Vec3 diff(dx, 0.0f, dz);
                                        if (diff.length() < 1.0f) diff = Vec3(-1, 0, 0);
                                        def->pos += diff.normalized() * 55.0f;
                                        def->pos.x = std::clamp(def->pos.x, minXClamp, maxXClamp);
                                        def->pos.z = std::clamp(def->pos.z, minZClamp, maxZClamp);
                                        def->stunTimer = 1.5f;
                                        def->attackTimer = def->attackSpeed;
                                        def->isDeployingMarch = false;
                                        def->takeDamage(hitDmg);
                                        applyMiniBossDisrupt(def);
                                        addDamageFloatingText(hitDmg, def->pos, Color4(0.3f, 0.8f, 1.0f));
                                    }
                                }
                            });
                        } else if (z->type == UnitType::MiniBossBlightBehemoth) {
                            audio.playExplosion();
                            spawnSparks(z->pos, Color4(0.35f, 1.0f, 0.2f), 55);
                            addFloatingText("CAUSTIC SLIME ERUPTION! ACID POOL SPAWNED!", z->pos + Vec3(0, 34, 0), Color4(0.4f, 1.0f, 0.2f));
                            toxicZones.push_back({ Vec3(z->pos.x, 0.0f, z->pos.z), 55.0f + (float)tier * 5.0f, 7.0f, 0.0f, 24.0f + (float)tier * 10.0f, false });
                            float hitDmg = 80.0f * dc.dmgMult;
                            const float bbSq = 90.0f * 90.0f;
                            forEachGridDef(z->pos, 90.0f, [&](Unit* def) {
                                if (!def->isDead) {
                                    float dx = def->pos.x - z->pos.x, dy = def->pos.y - z->pos.y, dz = def->pos.z - z->pos.z;
                                    if (dx * dx + dy * dy + dz * dz <= bbSq) {
                                        def->pos.x = std::clamp(def->pos.x - 42.0f, minXClamp, maxXClamp);
                                        def->pos.z = std::clamp(def->pos.z + (float)(rand() % 44 - 22), minZClamp, maxZClamp);
                                        def->slowTimer = 4.0f;
                                        def->slowRatio = 0.4f;
                                        def->burnTimer = 3.5f;
                                        def->isDeployingMarch = false;
                                        def->takeDamage(hitDmg);
                                        applyMiniBossDisrupt(def);
                                        addDamageFloatingText(hitDmg, def->pos, Color4(0.4f, 1.0f, 0.2f));
                                    }
                                }
                            });
                        } else if (z->type == UnitType::MiniBossNetherColossus) {
                            audio.playExplosion();
                            audio.playWarHorn();
                            spawnSparks(z->pos, Color4(0.9f, 0.2f, 1.0f), 65);
                            addFloatingText("VOID SINGULARITY! CHAOTIC DISPERSAL!", z->pos + Vec3(0, 34, 0), Color4(0.9f, 0.25f, 1.0f));
                            float hitDmg = 125.0f * dc.dmgMult;
                            const float ncSq = 120.0f * 120.0f;
                            forEachGridDef(z->pos, 120.0f, [&](Unit* def) {
                                if (!def->isDead) {
                                    float dx = def->pos.x - z->pos.x, dy = def->pos.y - z->pos.y, dz = def->pos.z - z->pos.z;
                                    if (dx * dx + dy * dy + dz * dz <= ncSq) {
                                        float angle = (float)(rand() % 360) * 0.0174533f;
                                        def->pos.x = std::clamp(def->pos.x + std::cos(angle) * 55.0f, minXClamp, maxXClamp);
                                        def->pos.z = std::clamp(def->pos.z + std::sin(angle) * 55.0f, minZClamp, maxZClamp);
                                        def->stunTimer = 2.0f;
                                        def->isDeployingMarch = false;
                                        def->takeDamage(hitDmg);
                                        applyMiniBossDisrupt(def);
                                        addDamageFloatingText(hitDmg, def->pos, Color4(0.9f, 0.2f, 1.0f));
                                        spawnSparks(def->pos, Color4(0.85f, 0.2f, 0.95f), 15);
                                    }
                                }
                            });
                        }

                        // Nightmare+ Mini-Bosses leave cursed aftershock pool & summon flanking raiders
                        if (tier >= 3 && z->type != UnitType::MiniBossBlightBehemoth) {
                            toxicZones.push_back({ Vec3(z->pos.x, 0.0f, z->pos.z), 48.0f, 5.5f, 0.0f, 22.0f + (float)tier * 8.0f, false });
                        }
                        if (tier >= 3) {
                            UnitType addType = (tier >= 4) ? UnitType::ZombieMounted : UnitType::ZombieSprint;
                            for (int side = -1; side <= 1; side += 2) {
                                float sz = std::clamp(z->pos.z + (float)side * 34.0f, minZClamp, maxZClamp);
                                auto guard = std::make_unique<Unit>(addType, Vec3(z->pos.x + 14.0f, 0.0f, sz), false);
                                guard->rotationY = 180.0f;
                                applyDifficultyToHostile(guard.get());
                                spawnedMinions.push_back(std::move(guard));
                            }
                        }
                        if (tier >= 4 && struckCount > 0) {
                            float healAmt = z->maxHp * 0.04f;
                            z->currentHp = std::min(z->maxHp, z->currentHp + healAmt);
                            addFloatingText("+" + formatCurrency((int)healAmt) + " HP [ULTIMATE ABSORB]", z->pos + Vec3(0, 48, 0), Color4(0.86f, 0.28f, 1.0f));
                        }
                    }
                    continue; // Hold movement while channeling telegraphed ability
                } else {
                    z->abilityTimer += effectiveDt;
                    if (z->abilityTimer >= z->abilityCooldown) {
                        bool hasTargetNear = false;
                        const float nearRadSq = 135.0f * 135.0f;
                        forEachGridDef(z->pos, 135.0f, [&](Unit* def) {
                            if (hasTargetNear || def->isDead) return;
                            float dx = def->pos.x - z->pos.x, dy = def->pos.y - z->pos.y, dz = def->pos.z - z->pos.z;
                            if (dx * dx + dy * dy + dz * dz <= nearRadSq) {
                                hasTargetNear = true;
                            }
                        });
                        if (hasTargetNear) {
                            z->isBossWindup = true;
                            z->bossWindupTimer = 0.0f;
                            float baseWindup = (z->type == UnitType::MiniBossAbyssalButcher) ? 1.3f : 1.45f;
                            z->bossWindupDuration = std::max(0.65f, baseWindup * getDifficultyConfig().bossWindupMult);
                            z->bossChargeTarget = Vec3(std::max(CASTLE_WALL_X + 25.0f, z->pos.x - 80.0f), 0.0f, z->pos.z);
                            audio.playWarHorn();
                            std::string warnTxt = (z->type == UnitType::MiniBossAbyssalButcher) ? "WARNING: BULLDOZER CHARGE!" :
                                                  (z->type == UnitType::MiniBossNetherColossus) ? "WARNING: VOID SINGULARITY!" :
                                                  "WARNING: CALAMITY STRIKE CHARGING!";
                            addFloatingText(warnTxt, z->pos + Vec3(0, 36, 0), Color4(1.0f, 0.85f, 0.2f));
                            continue;
                        }
                    }
                }
            }

            // Check if reached Aldric's Castle Wall (disabled in Open-World Mode)
            bool atCastleWall = !isOpenWorldMode && (z->isCitadelRebel
                ? (std::abs(z->pos.x - CASTLE_WALL_X) <= 24.0f)
                : (z->pos.x <= CASTLE_WALL_X + 20.0f));
            if (atCastleWall) {
                z->rotationY = (z->pos.x < CASTLE_WALL_X) ? 0.0f : 180.0f;
                z->state = UnitState::Attack;
                if (z->attackTimer <= 0) {
                    z->attackTimer = z->attackSpeed;
                    z->attackSwingTimer = 0.45f; // Trigger claw/weapon/torch swing against the wall
                    audio.playSwordSlash();
                    float effectiveDmg = CalculateDamageTaken(z->damage, castleArmor);
                    castleHp = std::max(0.0f, castleHp - effectiveDmg);
                    addDamageFloatingText(effectiveDmg, Vec3(CASTLE_WALL_X + (z->pos.x < CASTLE_WALL_X ? -12 : 20), 25, 0), Color4(1, 0.1f, 0.1f));
                    if (castleHp <= 0) isStageLost = true;
                }
                continue;
            }

            // Target search: Barrels have highest magnet priority, else closest Defender or Endless Outpost Tent
            Unit* targetDef = nullptr;
            Unit* magnetBarrel = nullptr;
            OutpostTent* targetTent = nullptr;
            float closestBarrelDistSq = 160.0f * 160.0f;
            float closestDefDist = z->visionRange;
            float closestDefDistSq = closestDefDist * closestDefDist;
            float closestTentDist = std::max(z->visionRange, 210.0f);
            float closestTentDistSq = closestTentDist * closestTentDist;
            float maxScanSpan = std::max(closestDefDist, 160.0f);

            const ExtraUndeadSpec* uspFly = GetExtraUndeadSpec(z->type);
            const ExtraVampireSpec* evpFly = GetExtraVampireSpec(z->type);
            const bool zCanHitFlying = (z->type == UnitType::ZombieArcher ||
                                        z->type == UnitType::ZombieSniper ||
                                        z->type == UnitType::ZombieWarlock ||
                                        z->type == UnitType::Necromancer ||
                                        z->type == UnitType::OverlordBoss ||
                                        z->type == UnitType::VampireCrossbow ||
                                        z->type == UnitType::VampireBloodMage ||
                                        z->type == UnitType::VampireLordBoss ||
                                        z->type == UnitType::VladNeneBoss ||
                                        z->type == UnitType::ZombieQueen ||
                                        (uspFly && uspFly->isRanged) ||
                                        (evpFly && evpFly->isRanged));

            forEachGridDef(z->pos, maxScanSpan, [&](Unit* def) {
                if (def->isDead) return;
                if (def->isFlying && !zCanHitFlying) return;
                float dx = def->pos.x - z->pos.x;
                if (std::abs(dx) > maxScanSpan) return;
                float dz = def->pos.z - z->pos.z;
                if (std::abs(dz) > maxScanSpan) return;
                float dy = z->isFlying ? 0.0f : (def->pos.y - z->pos.y);
                float dSq = dx * dx + dy * dy + dz * dz;

                // Priority 1: Explosive barrels lure undead (within 160 units)
                if (def->type == UnitType::ExplosiveBarrel && dSq <= closestBarrelDistSq) {
                    closestBarrelDistSq = dSq;
                    magnetBarrel = def;
                }

                // Priority 2: Defenders within vision range
                if (dSq <= z->visionRange * z->visionRange) {
                    float effDistSq = (def->type == UnitType::HeavyKnight) ? (dSq * 0.25f) : dSq; // Heavy knight taunts
                    if (def->type == UnitType::HeavyKnight) {
                        if (effDistSq <= closestDefDistSq) {
                            closestDefDistSq = effDistSq;
                            targetDef = def;
                        }
                    } else if ((!targetDef || targetDef->type != UnitType::HeavyKnight) && dSq <= closestDefDistSq) {
                        closestDefDistSq = dSq;
                        targetDef = def;
                    }
                }
            });
            if (targetDef) closestDefDist = std::sqrt(closestDefDistSq);

            // Endless Mode Outpost Tents are destructible fortification targets!
            for (auto& tent : outpostTents) {
                if (tent.isDestroyed) continue;
                float dx = tent.pos.x - z->pos.x;
                if (std::abs(dx) > closestTentDist) continue;
                float dz = tent.pos.z - z->pos.z;
                if (std::abs(dz) > closestTentDist) continue;
                float dy = tent.pos.y - z->pos.y;
                float dSq = dx * dx + dy * dy + dz * dz;
                if (dSq <= closestTentDistSq) {
                    closestTentDistSq = dSq;
                    targetTent = &tent;
                }
            }

            Unit* chosenTarget = magnetBarrel ? magnetBarrel : targetDef;
            OutpostTent* chosenTent = nullptr;
            if (!magnetBarrel && targetTent) {
                // Prioritize tent if no defender is in range or tent is closer than non-taunt defender
                if (!chosenTarget || closestTentDist <= closestDefDist * 1.15f) {
                    chosenTent = targetTent;
                    chosenTarget = nullptr;
                }
            }

            if (chosenTent) {
                Vec3 toTent = (chosenTent->pos - z->pos);
                toTent.y = 0.0f;
                float dist = toTent.length();
                z->rotationY = -std::atan2(toTent.z, toTent.x) * 57.29578f;
                float tentReach = std::max(30.0f, z->meleeRange);
                if (dist <= tentReach) {
                    z->state = UnitState::Attack;
                    if (z->attackTimer <= 0) {
                        z->attackTimer = z->attackSpeed;
                        z->attackSwingTimer = 0.45f;
                        audio.playSwordSlash();
                        damageOutpostTent(*chosenTent, z->damage);
                    }
                } else {
                    z->state = UnitState::Move;
                    if (!z->isFlying) {
                        stepUnitTowardsTarget(z.get(), chosenTent->pos, z->moveSpeed, effectiveDt, nullptr, CASTLE_WALL_X + 18.0f);
                    } else {
                        z->pos += toTent.normalized() * z->moveSpeed * effectiveDt;
                    }
                }
            } else if (chosenTarget) {
                // Focus gaze on target: measure XZ distance for flying downward attackers
                Vec3 toTarget = (chosenTarget->pos - z->pos);
                Vec3 toTargetXZ(toTarget.x, 0.0f, toTarget.z);
                float dist = z->isFlying ? toTargetXZ.length() : toTarget.length();
                z->rotationY = -std::atan2(toTarget.z, toTarget.x) * 57.29578f;

                if (z->isFlying) {
                    float hoverY = (z->type == UnitType::VampireLordBoss || z->type == UnitType::VladNeneBoss) ? 28.0f
                                 : ((z->type == UnitType::VampireBloodMage || z->type == UnitType::VampireNightmare) ? 25.0f : 22.0f);
                    z->pos.y += (hoverY - z->pos.y) * std::min(1.0f, effectiveDt * 6.0f);
                }

                float strikeReach = (z->isFlying && z->isVampireFaction() && z->meleeRange < 60.0f)
                    ? std::max(44.0f, z->meleeRange)
                    : z->meleeRange;

                if (dist <= strikeReach) {
                    // Attack downward (if flying) or in melee/ranged reach
                    z->state = UnitState::Attack;
                    if (z->attackTimer <= 0) {
                        z->attackTimer = z->attackSpeed;
                        z->attackSwingTimer = 0.45f;
                        audio.playSwordSlash();

                        if (z->type == UnitType::ZombieArcher || z->type == UnitType::ZombieSniper) {
                            launchProjectile(ProjectileKind::Arrow, z->pos + Vec3(0, 12, 0), chosenTarget->pos + Vec3(0, 8, 0), z->damage, 0.0f, false, z->type, Color4(0.85f, 0.85f, 0.82f));
                        } else if (z->type == UnitType::VampireCrossbow) {
                            launchProjectile(ProjectileKind::Arrow, z->pos + Vec3(0, 8, 0), chosenTarget->pos + Vec3(0, 8, 0), z->damage, 0.0f, false, UnitType::VampireCrossbow, Color4(0.98f, 0.16f, 0.22f));
                        } else if (z->type == UnitType::ZombieWarlock) {
                            launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 16, 0), chosenTarget->pos + Vec3(0, 8, 0), z->damage, 0.0f, false, UnitType::ZombieWarlock, Color4(0.7f, 0.2f, 0.95f));
                        } else if (z->type == UnitType::Necromancer) {
                            launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 18, 0), chosenTarget->pos + Vec3(0, 8, 0), z->damage, 0.0f, false, UnitType::Necromancer, Color4(0.2f, 0.95f, 0.4f));
                        } else if (z->type == UnitType::VampireBloodMage) {
                            launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 8, 0), chosenTarget->pos + Vec3(0, 8, 0), z->damage, 28.0f, false, UnitType::VampireBloodMage, Color4(1.0f, 0.14f, 0.28f));
                        } else if (z->type == UnitType::OverlordBoss || z->type == UnitType::VampireLordBoss || z->type == UnitType::VladNeneBoss || (z->type == UnitType::ZombieQueen && z->isMortalEmpress)) {
                            int bv = z->bossVariant;
                            bool isLich = (bv == 1);
                            bool isNeneForm = (z->type == UnitType::VladNeneBoss);
                            Color4 boltCol = isNeneForm ? Color4(1.0f, 0.14f, 0.56f)
                                           : ((bv == 3) ? Color4(1.0f, 0.12f, 0.20f)
                                           : ((bv == 2) ? Color4(1.0f, 0.78f, 0.18f)
                                           : (isLich    ? Color4(0.32f, 0.88f, 1.0f) : Color4(0.95f, 0.15f, 0.25f))));
                            Color4 sideCol = isNeneForm ? Color4(0.90f, 0.10f, 0.45f)
                                           : (isLich ? Color4(0.22f, 0.72f, 0.98f) : Color4(0.85f, 0.1f, 0.35f));
                            launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 18, 0), chosenTarget->pos + Vec3(0, 8, 0), z->damage, isNeneForm ? 34.0f : 25.0f, false, z->type, boltCol);
                            if (bossPhase >= 2 || isNeneForm) {
                                launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 18, 5), chosenTarget->pos + Vec3(0, 8, 14), z->damage * (isNeneForm ? 0.80f : 0.70f), isNeneForm ? 18.0f : 0.0f, false, z->type, sideCol);
                            }
                            if (bossPhase >= 3 || isNeneForm) {
                                launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 18, -5), chosenTarget->pos + Vec3(0, 8, -14), z->damage * (isNeneForm ? 0.80f : 0.70f), isNeneForm ? 18.0f : 0.0f, false, z->type, sideCol);
                            }
                            if (isNeneForm) {
                                launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 22, 10), chosenTarget->pos + Vec3(-12, 8, 28), z->damage * 0.65f, 0.0f, false, z->type, boltCol);
                                launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 22, -10), chosenTarget->pos + Vec3(-12, 8, -28), z->damage * 0.65f, 0.0f, false, z->type, boltCol);
                            }
                        } else if (const ExtraUndeadSpec* usp = GetExtraUndeadSpec(z->type); usp && usp->isRanged) {
                            ProjectileKind pk = usp->isMagic ? ProjectileKind::MagicBolt : ProjectileKind::Arrow;
                            launchProjectile(pk, z->pos + Vec3(0, z->isFlying ? 12.0f : 14.0f, 0), chosenTarget->pos + Vec3(0, 8, 0),
                                             z->damage, usp->splashRadius, false, z->type, usp->glowCol);
                        } else if (const ExtraVampireSpec* evp = GetExtraVampireSpec(z->type); evp && evp->isRanged) {
                            ProjectileKind pk = evp->isMagic ? ProjectileKind::MagicBolt : ProjectileKind::Arrow;
                            launchProjectile(pk, z->pos + Vec3(0, 6.0f, 0), chosenTarget->pos + Vec3(0, 8, 0),
                                             z->damage, evp->splashRadius, false, z->type, evp->glowCol);
                            if (z->lifestealRatio > 0.0f) {
                                float drainHeal = std::min(z->maxHp * 0.02f, z->damage * z->lifestealRatio);
                                z->currentHp = std::min(z->maxHp, z->currentHp + drainHeal);
                            }
                            if (evp->armorShred > 0.0f) chosenTarget->armor = std::max(0.0f, chosenTarget->armor - evp->armorShred);
                            if (evp->appliesSlow) { chosenTarget->slowTimer = std::max(chosenTarget->slowTimer, 2.2f); chosenTarget->slowRatio = 0.50f; }
                            if (evp->appliesBurn) chosenTarget->burnTimer = std::max(chosenTarget->burnTimer, 2.8f);
                        } else if (z->isFlying && z->isVampireFaction()) {
                            // Aerial Vampire Downward Swoop Strike onto Ground Units & Low Flyers
                            const ExtraVampireSpec* evp = GetExtraVampireSpec(z->type);
                            Color4 sCol = evp ? evp->glowCol : Color4(0.95f, 0.12f, 0.22f);
                            float swoopSpl = (evp && evp->cleaveRadius > 1.0f) ? evp->cleaveRadius : 16.0f;
                            launchProjectile(ProjectileKind::MagicBolt, z->pos + Vec3(0, 4, 0), chosenTarget->pos + Vec3(0, 8, 0),
                                             z->damage, swoopSpl, false, z->type, sCol);
                            if (z->lifestealRatio > 0.0f) {
                                float drainHeal = std::min(z->maxHp * 0.02f, z->damage * z->lifestealRatio);
                                z->currentHp = std::min(z->maxHp, z->currentHp + drainHeal);
                            }
                            if (evp) {
                                if (evp->armorShred > 0.0f) chosenTarget->armor = std::max(0.0f, chosenTarget->armor - evp->armorShred);
                                if (evp->appliesSlow) { chosenTarget->slowTimer = std::max(chosenTarget->slowTimer, 2.2f); chosenTarget->slowRatio = 0.50f; }
                                if (evp->appliesBurn) chosenTarget->burnTimer = std::max(chosenTarget->burnTimer, 2.8f);
                            }
                            applyHypnosisToDefender(z->type, chosenTarget);
                        } else {
                            if (!chosenTarget->isFlying) {
                                chosenTarget->takeDamage(z->damage);
                                spawnSparks(chosenTarget->pos, z->isVampireFaction() ? Color4(1.0f, 0.12f, 0.2f) : Color4(1, 0.3f, 0.3f), 8);
                                addDamageFloatingText(z->damage, chosenTarget->pos, Color4(1, 0.2f, 0.2f));
                                if (const ExtraUndeadSpec* usp = GetExtraUndeadSpec(z->type)) {
                                    if (z->type == UnitType::UndeadWuBroomHusk) {
                                        chosenTarget->corpsePoisonTimer = std::max(chosenTarget->corpsePoisonTimer, 6.0f);
                                    }
                                    if (usp->appliesSlow) {
                                        chosenTarget->slowTimer = std::max(chosenTarget->slowTimer, 2.5f);
                                        chosenTarget->slowRatio = 0.45f;
                                    }
                                    if (usp->appliesBurn) chosenTarget->burnTimer = std::max(chosenTarget->burnTimer, 3.0f);
                                    if (usp->armorShred > 0.0f) chosenTarget->armor = std::max(0.0f, chosenTarget->armor - usp->armorShred);
                                    if (usp->cleaveRadius > 1.0f) {
                                        spawnSparks(chosenTarget->pos + Vec3(0, 10, 0), usp->glowCol, 14);
                                        const float clSq = usp->cleaveRadius * usp->cleaveRadius;
                                        forEachGridDef(chosenTarget->pos, usp->cleaveRadius, [&](Unit* ally) {
                                            if (!ally->isDead && !ally->isFlying && ally != chosenTarget) {
                                                float dx = ally->pos.x - chosenTarget->pos.x, dy = ally->pos.y - chosenTarget->pos.y, dz = ally->pos.z - chosenTarget->pos.z;
                                                if (dx * dx + dy * dy + dz * dz <= clSq) {
                                                    float clDmg = z->damage * 0.72f;
                                                    ally->takeDamage(clDmg);
                                                    if (usp->appliesBurn) ally->burnTimer = std::max(ally->burnTimer, 2.5f);
                                                    if (usp->armorShred > 0.0f) ally->armor = std::max(0.0f, ally->armor - usp->armorShred);
                                                    addDamageFloatingText(clDmg, ally->pos, usp->glowCol);
                                                }
                                            }
                                        });
                                    }
                                }
                                if (const ExtraVampireSpec* evpM = GetExtraVampireSpec(z->type)) {
                                    if (evpM->armorShred > 0.0f) chosenTarget->armor = std::max(0.0f, chosenTarget->armor - evpM->armorShred);
                                    if (evpM->appliesSlow) { chosenTarget->slowTimer = std::max(chosenTarget->slowTimer, 2.2f); chosenTarget->slowRatio = 0.50f; }
                                    if (evpM->appliesBurn) chosenTarget->burnTimer = std::max(chosenTarget->burnTimer, 2.8f);
                                }
                                applyHypnosisToDefender(z->type, chosenTarget);
                                if (chosenTarget->reflectRatio > 0.0f && !z->isDead) {
                                    float refDmg = z->damage * chosenTarget->reflectRatio;
                                    z->takeDamage(refDmg);
                                    spawnSparks(z->pos + Vec3(0, 8, 0), Color4(0.95f, 0.85f, 0.3f), 6);
                                    addDamageFloatingText(refDmg, z->pos, Color4(0.95f, 0.88f, 0.3f));
                                }
                                if (z->lifestealRatio > 0.0f) {
                                    float drainHeal = std::min(z->maxHp * 0.02f, z->damage * z->lifestealRatio);
                                    z->currentHp = std::min(z->maxHp, z->currentHp + drainHeal);
                                }
                            }
                        }
                    }
                } else {
                    // Out of attack range: approach horizontally (keeping flying Vampires aloft over obstacles!)
                    z->state = UnitState::Move;
                    float zEffectiveSpd = z->moveSpeed * zMoveMult;
                    float minWallX = z->isCitadelRebel ? (CITY_MIN_X + 8.0f) : (CASTLE_WALL_X + 18.0f);
                    if (!z->isFlying) {
                        stepUnitTowardsTarget(z.get(), chosenTarget->pos, zEffectiveSpd, effectiveDt, nullptr, minWallX);
                    } else if (dist > 0.001f) {
                        Vec3 dirXZ = toTargetXZ.normalized();
                        z->pos += dirXZ * zEffectiveSpd * effectiveDt;
                    }
                }
            } else if (isOpenWorldMode) {
                // Open-World Mode: seek closest living defender across the arena
                Unit* globalTarget = nullptr;
                float bestSq = 1.0e18f;
                for (const auto& def : defenders) {
                    if (!def || def->isDead || def->isDespawned) continue;
                    float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                    float dSq = dx * dx + dz * dz;
                    if (dSq < bestSq) { bestSq = dSq; globalTarget = def.get(); }
                }
                if (globalTarget) {
                    z->state = UnitState::Move;
                    float zEffectiveSpd = z->moveSpeed * zMoveMult;
                    Vec3 toT = globalTarget->pos - z->pos;
                    toT.y = 0.0f;
                    z->rotationY = -std::atan2(toT.z, toT.x) * 57.29578f;
                    if (!z->isFlying) {
                        stepUnitTowardsTarget(z.get(), globalTarget->pos, zEffectiveSpd, effectiveDt, nullptr, -870.0f);
                    } else if (toT.length() > 0.001f) {
                        z->pos += toT.normalized() * zEffectiveSpd * effectiveDt;
                    }
                } else {
                    z->state = UnitState::Idle;
                }
            } else {
                // No defender in vision: march forward towards Aldric's Castle Gatehouse across Drawbridges
                z->state = UnitState::Move;
                float zEffectiveSpd = z->moveSpeed * zMoveMult;
                if (!z->isFlying) {
                    Vec3 gateTarget = getSpawnGate(z->pos.z);
                    gateTarget.x = (z->isCitadelRebel && z->pos.x < CASTLE_WALL_X)
                        ? (CASTLE_WALL_X - 12.0f)
                        : (CASTLE_WALL_X + 18.0f);
                    float minWallX = z->isCitadelRebel ? (CITY_MIN_X + 8.0f) : (CASTLE_WALL_X + 18.0f);
                    stepUnitTowardsTarget(z.get(), gateTarget, zEffectiveSpd, effectiveDt, nullptr, minWallX);
                } else {
                    z->rotationY = 180.0f; // Face West towards Castle Wall
                    z->pos.x -= zEffectiveSpd * effectiveDt;
                    float gateEdgeZ = getFieldMaxZ() - 28.0f;
                    if (std::abs(z->pos.z) > gateEdgeZ) {
                        z->pos.z += (z->pos.z > 0.0f ? -1.0f : 1.0f) * zEffectiveSpd * 0.35f * effectiveDt;
                    }
                }
            }
        }

        // Insert newly raised minions from Necromancers
        for (auto& minion : spawnedMinions) {
            zombies.push_back(std::move(minion));
        }

        // Apply Boid Anti-Clumping Separation: Resolves overlapping and ensures units never stack!
        resolveUnitSeparation(effectiveDt);

        // 6. Update Artillery Shots (Heavy Cannonball AoE w/ 70% Armor Pierce + Blast Stun)
        for (auto& shot : artilleryShots) {
            if (shot.isDetonated) continue;

            shot.progress += effectiveDt / shot.duration;
            if (shot.progress >= 1.0f) {
                shot.isDetonated = true;
                audio.playExplosion();
                spawnSparks(shot.targetPos, Color4(1, 0.45f, 0.08f), 55);
                barrelShockwaves.push_back({ shot.targetPos, shot.aoeRadius, 0.0f, 0.58f, Color4(1.0f, 0.52f, 0.12f, 0.95f) });

                for (auto& z : zombies) {
                    if (!z->isDead && Vec3::distance(shot.targetPos, z->pos) <= shot.aoeRadius) {
                        float savedArmor = z->armor;
                        z->armor *= 0.30f; // Heavy iron cannonball ignores 70% armor
                        z->takeDamage(shot.damage);
                        z->armor = savedArmor;
                        z->stunTimer = std::max(z->stunTimer, 0.85f);
                        addDamageFloatingText(shot.damage, z->pos, Color4(1.0f, 0.65f, 0.12f));
                    }
                }
                // Siege Artillery / Catapult Friendly Fire against nearby allies!
                int ffAllies = 0;
                for (auto& def : defenders) {
                    if (!def->isDead && !def->isInvulnerable && Vec3::distance(shot.targetPos, def->pos) <= shot.aoeRadius * 0.85f) {
                        float ffDmg = shot.damage * 0.45f;
                        float prev = def->currentHp;
                        def->takeBlastDamage(ffDmg);
                        float dealt = std::max(0.0f, prev - def->currentHp);
                        if (dealt > 0.5f) {
                            ffAllies++;
                            spawnSparks(def->pos + Vec3(0, 8, 0), Color4(1.0f, 0.22f, 0.22f), 8);
                            addDamageFloatingText(dealt, def->pos, Color4(1.0f, 0.22f, 0.22f));
                        }
                    }
                }
                if (ffAllies > 0) {
                    addFloatingText("CATAPULT FRIENDLY FIRE!", shot.targetPos + Vec3(0, 26, 0), Color4(1.0f, 0.24f, 0.24f));
                }
            }
        }

        // 6b. Update Thrown Explosive Barrels (INSTANT DETONATION UPON LANDING!)
        for (auto& b : thrownBarrels) {
            if (b.isLanded) continue;
            b.progress += effectiveDt / b.duration;
            b.pitchAngle += 360.0f * effectiveDt;
            b.rollAngle += 240.0f * effectiveDt;
            if (b.progress >= 1.0f) {
                b.isLanded = true;
                (void)b.upgrades; // Standardized 2,000 dmg / 35m AoE explosion
                detonateExplosiveBarrel(b.targetPos);
            }
        }

        // 6c. Castle Wall Rampart Garrison (Bow 70m -> Crossbow Multishot 105m -> AR Multishot 110m/150m -> SR Full-Map Tank-First!)
        rampartArcherTimer += effectiveDt;
        // 6c. Castle Wall Rampart Garrison (Bow -> Crossbow -> Chaotic Full-Auto AR Spray + Mag Reload -> Nerfed SR!)
        rampartArcherTimer += effectiveDt;
        float wallFireInterval = UpgradeManager::GetRampartFireInterval(wallArcherLevel);
        int wallTier = UpgradeManager::GetRampartWeaponTier(wallArcherLevel);
        for (int a = 0; a < 9; ++a) {
            if (wallArReloadTimer[a] > 0.0f) {
                wallArReloadTimer[a] = std::max(0.0f, wallArReloadTimer[a] - effectiveDt);
            }
            wallArBloomHeat[a] = std::max(0.0f, wallArBloomHeat[a] - effectiveDt * 0.24f);
        }
        if (!isOpenWorldMode && rampartArcherTimer >= wallFireInterval) {
            rampartArcherTimer = 0.0f;
            float zStep = isAct2() ? 85.0f : 70.0f;
            int arrowsPerArcher = (wallTier == 3 || wallTier == 2)
                ? 1
                : ((wallTier == 1) ? std::min(5, 2 + (castleWallLevel / 4))
                                   : std::min(6, 1 + (castleWallLevel / 2) + ((wallArcherLevel + 1) / 4)));
            float arrowDmg = UpgradeManager::GetRampartArrowDamage(castleWallLevel, wallArcherLevel, isCastleBreakthrough);
            float projSpeed = (wallTier == 3) ? 1050.0f : ((wallTier == 2) ? 680.0f : ((wallTier == 1) ? 380.0f : 220.0f));

            int livingUndeadCount = 0;
            bool hasUndeadNearGate = false;
            for (const auto& z : zombies) {
                if (z->isDead || z->currentHp <= 0.0f || z->isDespawned) continue;
                livingUndeadCount++;
                if (z->pos.x <= CASTLE_WALL_X + 185.0f) {
                    hasUndeadNearGate = true;
                }
            }
            bool arOverdrive = (wallTier == 2 && livingUndeadCount > 50 && hasUndeadNearGate);
            float effectiveRange = UpgradeManager::GetRampartWeaponRange(wallArcherLevel, arOverdrive);
            float rangeSq = effectiveRange * effectiveRange;

            for (auto& z : zombies) {
                if (!z->isDead && !z->isDespawned) {
                    z->frameClaimCount = 0;
                    z->frameProjectedDmg = 0.0f;
                }
            }
            float projHitPierce = (wallTier == 3) ? 0.45f : ((wallTier == 2) ? 0.20f : ((wallTier == 1) ? 0.40f : 0.0f));

            if (wallTier == 3) {
                wallCandidateCache.clear();
                for (auto& z : zombies) {
                    if (z->isDead || z->currentHp <= 0.0f || z->isDespawned) continue;
                    float dx = z->pos.x - (CASTLE_WALL_X + 16.0f);
                    float dz = z->pos.z;
                    if (dx * dx + dz * dz <= rangeSq) {
                        float effHp = z->currentHp / std::max(0.15f, 1.0f - std::min(0.85f, z->armor / 1000.0f));
                        wallCandidateCache.push_back({ effHp, z.get() });
                    }
                }
                if (wallCandidateCache.size() > 1) {
                    size_t kTop = std::min<size_t>(16, wallCandidateCache.size());
                    std::partial_sort(wallCandidateCache.begin(), wallCandidateCache.begin() + kTop, wallCandidateCache.end(),
                                      [](const auto& lhs, const auto& rhs) { return lhs.first > rhs.first; });
                }
            }

            for (int a = 0; a < 9; ++a) {
                if (wallTier == 2 && wallArReloadTimer[a] > 0.0f) continue; // AR Gunner reloading magazine
                float archerZ = (float)(a - 4) * zStep;
                Vec3 archerPos(CASTLE_WALL_X + 16.0f, 60.0f, archerZ);

                if (wallTier != 3) {
                    wallCandidateCache.clear();
                    forEachGridZom(archerPos, effectiveRange, [&](Unit* z) {
                        if (z->isDead || z->currentHp <= 0.0f || z->isDespawned) return;
                        float dx = z->pos.x - archerPos.x;
                        float dz = z->pos.z - archerPos.z;
                        float dSq = dx * dx + dz * dz;
                        if (dSq <= rangeSq) {
                            wallCandidateCache.push_back({ dSq, z });
                        }
                    });
                    if (wallCandidateCache.size() > 1) {
                        size_t kTop = std::min<size_t>(12, wallCandidateCache.size());
                        std::partial_sort(wallCandidateCache.begin(), wallCandidateCache.begin() + kTop, wallCandidateCache.end(),
                                          [](const auto& lhs, const auto& rhs) { return lhs.first < rhs.first; });
                    }
                }

                if (!wallCandidateCache.empty()) {
                    // Primary target for this rampart soldier (center bolt of the Multi-Barrel Fan fan)
                    Unit* primaryTarget = wallCandidateCache[a % wallCandidateCache.size()].second;
                    size_t checkLim = std::min<size_t>(16, wallCandidateCache.size());
                    for (size_t ci = 0; ci < checkLim; ++ci) {
                        Unit* cz = wallCandidateCache[ci].second;
                        float effHp = cz->currentHp / std::max(0.15f, 1.0f - std::min(0.85f, cz->armor * (1.0f - projHitPierce) / 1000.0f));
                        if (cz->frameClaimCount == 0 && cz->frameProjectedDmg < effHp) {
                            primaryTarget = cz;
                            break;
                        }
                    }

                    Vec3 baseDir = primaryTarget->pos - archerPos;
                    float baseHorizDist = std::max(45.0f, std::hypot(baseDir.x, baseDir.z));
                    float baseYawRad = std::atan2(baseDir.z, baseDir.x);
                    // Multi-Barrel Fan Spread Fan:
                    // Center bolt aims directly at primaryTarget; side bolts fan out at distinct angles (+/-10 deg steps)
                    float multishotStepRad = (wallTier == 3) ? 0.09f : ((wallTier >= 1) ? 0.165f : 0.135f);

                    if (wallTier == 2) {
                        // Chaotic Battlefield AR Spray: Mag-dump w/ heavy recoil bloom, wild lateral scatter & missed stray rounds!
                        wallArBloomHeat[a] = std::min(1.0f, wallArBloomHeat[a] + 0.08f);
                        wallArMagAmmo[a]--;
                        if (wallArMagAmmo[a] <= 0) {
                            wallArMagAmmo[a] = 30;
                            wallArReloadTimer[a] = 2.8f;
                            wallArBloomHeat[a] = 0.0f;
                            if (a == 4) {
                                addFloatingText("WALL AR: RELOADING MAGS!", Vec3(CASTLE_WALL_X + 26.0f, 68.0f, 0.0f), Color4(0.45f, 0.90f, 1.0f));
                            }
                        }

                        float maxDegSpread = 6.5f + wallArBloomHeat[a] * 24.0f + (hasUndeadNearGate ? 9.5f : 0.0f) + (livingUndeadCount > 40 ? 6.0f : 0.0f);
                        float yawScatter = (((float)(rand() % 2001) / 1000.0f) - 1.0f) * maxDegSpread * 0.0174533f;
                        float distMult = 0.62f + ((float)(rand() % 640) / 1000.0f); // 0.62x..1.26x erratic undershoot/overshoot
                        float sprayDist = std::clamp(baseHorizDist * distMult, 45.0f, effectiveRange);
                        float aimAngle = baseYawRad + yawScatter;
                        float strayX = std::clamp(archerPos.x + std::cos(aimAngle) * sprayDist, CASTLE_WALL_X + 22.0f, getFieldMaxX() - 16.0f);
                        float strayZ = std::clamp(archerPos.z + std::sin(aimAngle) * sprayDist, getFieldMinZ() + 14.0f, getFieldMaxZ() - 14.0f);
                        float strayY = (float)(rand() % 18); // Wild recoil height dispersion

                        RampartArrow arr;
                        arr.startPos = archerPos + Vec3(0, ((float)(rand() % 7) - 3.0f), ((float)(rand() % 7) - 3.0f));
                        arr.targetPos = Vec3(strayX, strayY, strayZ);
                        arr.progress = 0.0f;
                        float arrowDist = Vec3::distance(arr.startPos, arr.targetPos);
                        arr.duration = std::clamp(arrowDist / projSpeed, 0.14f, 0.85f);
                        arr.damage = arrowDmg;
                        arr.isHit = false;
                        arr.weaponTier = wallTier;
                        rampartArrows.push_back(arr);
                    } else {
                        for (int arrIdx = 0; arrIdx < arrowsPerArcher; ++arrIdx) {
                            float fanSlot = (float)arrIdx - (float)(arrowsPerArcher - 1) * 0.5f;
                            Vec3 aimPos;
                            if (std::abs(fanSlot) < 0.05f) {
                                aimPos = primaryTarget->pos + Vec3(0.0f, 10.0f, 0.0f);
                                primaryTarget->frameClaimCount++;
                                primaryTarget->frameProjectedDmg += arrowDmg;
                            } else {
                                float boltAngle = baseYawRad + fanSlot * multishotStepRad;
                                float fanX = std::clamp(archerPos.x + std::cos(boltAngle) * baseHorizDist, CASTLE_WALL_X + 24.0f, getFieldMaxX() - 18.0f);
                                float fanZ = std::clamp(archerPos.z + std::sin(boltAngle) * baseHorizDist, getFieldMinZ() + 14.0f, getFieldMaxZ() - 14.0f);
                                aimPos = Vec3(fanX, 10.0f, fanZ);
                                // Snap side Multishot bolt onto any enemy standing near that fan ray!
                                for (const auto& cand : wallCandidateCache) {
                                    Unit* cz = cand.second;
                                    if ( std::hypot(cz->pos.x - fanX, cz->pos.z - fanZ) <= 42.0f ) {
                                        aimPos = cz->pos + Vec3(0.0f, 10.0f, 0.0f);
                                        cz->frameClaimCount++;
                                        cz->frameProjectedDmg += arrowDmg;
                                        break;
                                    }
                                }
                            }

                            RampartArrow arr;
                            arr.startPos = archerPos + Vec3(0, 0, fanSlot * 1.8f);
                            arr.targetPos = aimPos;
                            arr.progress = 0.0f;
                            float arrowDist = Vec3::distance(arr.startPos, arr.targetPos);
                            arr.duration = std::clamp(arrowDist / projSpeed, (wallTier >= 2) ? 0.16f : 0.40f, (wallTier == 3) ? 0.85f : 1.25f);
                            arr.damage = arrowDmg;
                            arr.isHit = false;
                            arr.weaponTier = wallTier;
                            rampartArrows.push_back(arr);
                        }
                    }
                    if (wallTier != 2 || (a % 3) == 0) {
                        audio.playSwordSlash();
                    }
                }
            }
        }

        // 6d. Update Rampart Projectiles (Bow / Crossbow 50% Pierce / AR 75% Pierce / SR 640+ DMG 90% Pierce + 68u Nova Splash)
        for (auto& arr : rampartArrows) {
            if (arr.isHit) continue;
            arr.progress += effectiveDt / arr.duration;
            if (arr.progress >= 1.0f) {
                arr.isHit = true;
                float pierce = (arr.weaponTier == 3) ? 0.45f
                             : ((arr.weaponTier == 2) ? 0.20f
                             : ((arr.weaponTier == 1) ? 0.40f : 0.0f));
                auto applyWallDmg = [&](Unit* z, float d, Color4 txtCol) {
                    if (z->jiangshiArrowDeflectRatio > 0.001f && arr.weaponTier <= 2) {
                        d *= (1.0f - z->jiangshiArrowDeflectRatio); // Maojiang Fur deflects 55% arrows/bolts!
                    }
                    float savedArmor = z->armor;
                    if (pierce > 0.0f) z->armor *= (1.0f - pierce);
                    z->takeDamage(d);
                    z->armor = savedArmor;
                    addDamageFloatingText(d, z->pos, txtCol);
                    if (z->jiangshiMirrorShieldTimer > 0.0f && !z->isDead) {
                        Unit* nearDef = nullptr;
                        float bestD = 180.0f * 180.0f;
                        forEachGridDef(z->pos, 180.0f, [&](Unit* def) {
                            if (def->isDead) return;
                            float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                            float dq = dx * dx + dz * dz;
                            if (dq < bestD) { bestD = dq; nearDef = def; }
                        });
                        if (nearDef) {
                            float refD = d * 0.35f;
                            nearDef->takeDamage(refD);
                            addDamageFloatingText(refD, nearDef->pos, Color4(0.42f, 0.96f, 1.0f));
                        }
                    }
                };

                if (arr.weaponTier == 3) {
                    // Nerfed Arcane Sniper (SR): 1 shot per sniper, light 26u graze (no stun/slow!)
                    spawnSparks(arr.targetPos, Color4(0.92f, 0.38f, 1.0f), 14);
                    barrelShockwaves.push_back({ arr.targetPos, 26.0f, 0.0f, 0.36f, Color4(0.82f, 0.34f, 1.0f, 0.85f) });
                    bool directHitDone = false;
                    const float srRadSq = 26.0f * 26.0f;
                    forEachGridZom(arr.targetPos, 28.0f, [&](Unit* z) {
                        if (z->isDead) return;
                        float dx = z->pos.x - arr.targetPos.x, dy = z->pos.y - arr.targetPos.y, dz = z->pos.z - arr.targetPos.z;
                        float dSq = dx * dx + dy * dy + dz * dz;
                        if (dSq <= srRadSq) {
                            if (!directHitDone) {
                                directHitDone = true;
                                applyWallDmg(z, arr.damage, Color4(1.0f, 0.45f, 1.0f));
                            } else {
                                applyWallDmg(z, arr.damage * 0.30f, Color4(0.45f, 0.92f, 1.0f));
                            }
                        }
                    });
                } else if (arr.weaponTier == 2) {
                    // Chaotic AR Stray-Capable Bullet: Tight 15u hit check; missed stray rounds kick up dirt sparks!
                    bool hitAny = false;
                    const float arRadSq = 15.0f * 15.0f;
                    forEachGridZom(arr.targetPos, 18.0f, [&](Unit* z) {
                        if (hitAny || z->isDead) return;
                        float dx = arr.targetPos.x - z->pos.x, dz = arr.targetPos.z - z->pos.z;
                        if (dx * dx + dz * dz <= arRadSq) {
                            applyWallDmg(z, arr.damage, Color4(0.35f, 0.96f, 1.0f));
                            spawnSparks(arr.targetPos, Color4(0.35f, 0.96f, 1.0f), 6);
                            hitAny = true;
                        }
                    });
                    if (!hitAny) {
                        spawnSparks(Vec3(arr.targetPos.x, 1.5f, arr.targetPos.z), Color4(0.66f, 0.54f, 0.38f), 4);
                    }
                } else {
                    Color4 sparkCol = (arr.weaponTier == 1) ? Color4(0.35f, 0.96f, 0.65f) : Color4(0.9f, 0.2f, 0.1f);
                    Color4 txtCol = (arr.weaponTier == 1) ? Color4(0.45f, 1.0f, 0.72f) : Color4(1.0f, 0.9f, 0.35f);
                    bool hitAny = false;
                    const float bowRadSq = 28.0f * 28.0f;
                    forEachGridZom(arr.targetPos, 30.0f, [&](Unit* z) {
                        if (hitAny || z->isDead) return;
                        float dx = z->pos.x - arr.targetPos.x, dy = z->pos.y - arr.targetPos.y, dz = z->pos.z - arr.targetPos.z;
                        if (dx * dx + dy * dy + dz * dz <= bowRadSq) {
                            applyWallDmg(z, arr.damage, txtCol);
                            spawnSparks(arr.targetPos, sparkCol, 8);
                            hitAny = true;
                        }
                    });
                }
            }
        }

        // 6f. Update Active Projectiles (Arrows, Magic Bolts, Bombs, Rocks with real-life physics)
        for (auto& proj : activeProjectiles) {
            if (proj.isFinished) continue;

            proj.progress += effectiveDt / proj.duration;
            float t = std::clamp(proj.progress, 0.0f, 1.0f);
            float curX = proj.startPos.x + (proj.targetPos.x - proj.startPos.x) * t;
            float curZ = proj.startPos.z + (proj.targetPos.z - proj.startPos.z) * t;
            float curY = 0.0f;

            if (proj.kind == ProjectileKind::Arrow) {
                float dist = Vec3::distance(proj.startPos, proj.targetPos);
                float arcH = 12.0f + dist * 0.07f;
                curY = (1.0f - t) * proj.startPos.y + t * proj.targetPos.y + 4.0f * arcH * t * (1.0f - t);
            } else if (proj.kind == ProjectileKind::MagicBolt) {
                float wave = std::sin(t * 6.28318f) * 2.2f;
                curY = (1.0f - t) * proj.startPos.y + t * proj.targetPos.y + wave;
            } else {
                curY = (1.0f - t) * proj.startPos.y + 4.0f * (proj.peakY - proj.startPos.y) * t * (1.0f - t);
            }

            // Spawn dynamic particle trail
            if (rand() % 3 == 0) {
                spawnSparks(Vec3(curX, curY, curZ), proj.color, 1);
            }

            if (proj.progress >= 1.0f) {
                proj.isFinished = true;
                spawnSparks(proj.targetPos, proj.color, 12);
                if (proj.kind == ProjectileKind::Arrow) audio.playSwordSlash();
                else audio.playExplosion();

                if (proj.isFromDefender) {
                    auto applyProjDmg = [&](Unit* z, float baseDmg) {
                        float d = baseDmg * ((proj.bossMultiplier > 1.0f && (z->isMiniBoss() || z->isBoss())) ? proj.bossMultiplier : 1.0f);
                        if (z->jiangshiArrowDeflectRatio > 0.001f && proj.kind == ProjectileKind::Arrow) {
                            d *= (1.0f - z->jiangshiArrowDeflectRatio); // Maojiang Fur deflects 55% arrows!
                        }
                        float savedArmor = z->armor;
                        if (proj.armorPierceRatio > 0.0f) z->armor *= (1.0f - proj.armorPierceRatio);
                        z->takeDamage(d);
                        z->armor = savedArmor;
                        addDamageFloatingText(d, z->pos, proj.color);
                        if (z->jiangshiMirrorShieldTimer > 0.0f && !z->isDead) {
                            Unit* nearDef = nullptr;
                            float bestD = 180.0f * 180.0f;
                            forEachGridDef(z->pos, 180.0f, [&](Unit* def) {
                                if (def->isDead) return;
                                float dx = def->pos.x - z->pos.x, dz = def->pos.z - z->pos.z;
                                float dq = dx * dx + dz * dz;
                                if (dq < bestD) { bestD = dq; nearDef = def; }
                            });
                            if (nearDef) {
                                float refD = d * 0.35f;
                                nearDef->takeDamage(refD);
                                addDamageFloatingText(refD, nearDef->pos, Color4(0.42f, 0.96f, 1.0f));
                            }
                        }
                    };
                    if (proj.aoeRadius > 0.0f) {
                        if (proj.attackerType == UnitType::Pyromancer) {
                            barrelShockwaves.push_back({ proj.targetPos, proj.aoeRadius, 0.0f, 0.42f, Color4(1.0f, 0.42f, 0.08f, 0.85f) });
                        } else if (proj.attackerType == UnitType::IceMage || proj.attackerType == UnitType::UltimateFrostArchon) {
                            barrelShockwaves.push_back({ proj.targetPos, proj.aoeRadius, 0.0f, 0.42f, Color4(0.42f, 0.94f, 1.0f, 0.85f) });
                        }
                        const float aoRadSq = proj.aoeRadius * proj.aoeRadius;
                        forEachGridZom(proj.targetPos, proj.aoeRadius + 48.0f, [&](Unit* z) {
                            if (!z->isDead) {
                                float dx = z->pos.x - proj.targetPos.x, dy = z->pos.y - proj.targetPos.y, dz = z->pos.z - proj.targetPos.z;
                                if (dx * dx + dy * dy + dz * dz <= aoRadSq) {
                                    applyProjDmg(z, proj.damage);
                                    if (proj.attackerType == UnitType::Pyromancer) {
                                        bool freshBurn = (z->burnTimer <= 0.1f);
                                        z->burnTimer = std::max(z->burnTimer, 4.5f);
                                        spawnSparks(z->pos + Vec3(0, 10, 0), Color4(1.0f, 0.45f, 0.06f), 8);
                                        if (freshBurn) addFloatingText("IGNITED!", z->pos + Vec3(0, 18, 0), Color4(1.0f, 0.48f, 0.08f));
                                    } else if (proj.attackerType == UnitType::IceMage || proj.attackerType == UnitType::UltimateFrostArchon ||
                                               proj.attackerType == UnitType::ShopUnit17 || proj.attackerType == UnitType::ShopUnit32 ||
                                               GetUnitMagicElement(proj.attackerType) == MagicElement::Ice) {
                                        z->slowTimer = std::max(z->slowTimer, 4.2f);
                                        z->slowRatio = std::min(z->slowTimer > 0.0f ? z->slowRatio : 1.0f, 0.40f);
                                        if ((rand() % 100) < getEffectiveIceFreezeChancePct(28)) {
                                            z->stunTimer = std::max(z->stunTimer, getEffectiveIceFreezeDuration(2.2f));
                                            spawnSparks(z->pos + Vec3(0, 10, 0), Color4(0.62f, 0.97f, 1.0f), 14);
                                            const char* frzLbl = (activeEnv.weather == WeatherType::Snowfall) ? "DEEP FREEZE!"
                                                               : ((getActiveWeatherMods().iceFreezeChanceAddPct > 0) ? "RAIN FREEZE!" : "FROZEN!");
                                            addFloatingText(frzLbl, z->pos + Vec3(0, 22, 0), Color4(0.45f, 0.96f, 1.0f));
                                        }
                                    } else if (proj.attackerType == UnitType::TempestMage || proj.attackerType == UnitType::HeroLadyZephyr) {
                                        z->stunTimer = std::max(z->stunTimer, 0.8f);
                                        if (proj.attackerType == UnitType::HeroLadyZephyr) {
                                            z->slowTimer = std::max(z->slowTimer, 3.5f);
                                            z->slowRatio = std::min(z->slowTimer > 0.0f ? z->slowRatio : 1.0f, 0.45f);
                                            if ((rand() % 100) < getEffectiveIceFreezeChancePct(28)) {
                                                z->stunTimer = std::max(z->stunTimer, getEffectiveIceFreezeDuration(2.2f));
                                                addFloatingText(getActiveWeatherMods().iceFreezeChanceAddPct > 0 ? "RAIN FREEZE!" : "FROZEN!", z->pos + Vec3(0, 22, 0), Color4(0.45f, 0.96f, 1.0f));
                                            }
                                        }
                                    } else if (proj.attackerType == UnitType::HeroChronoTraveler) {
                                        z->slowTimer = std::max(z->slowTimer, 1.6f);
                                        z->slowRatio = std::min(z->slowTimer > 0.0f ? z->slowRatio : 1.0f, 0.65f);
                                        spawnSparks(z->pos + Vec3(0, 10, 0), Color4(0.35f, 0.96f, 1.0f), 6);
                                    }
                                }
                            }
                        });
                        // Siege Catapult / Siege Mortar Friendly Fire Splash onto nearby Allies!
                        if (proj.kind == ProjectileKind::Rock || proj.attackerType == UnitType::HeavyCatapult || proj.attackerType == UnitType::SiegeMortar) {
                            barrelShockwaves.push_back({ proj.targetPos, proj.aoeRadius, 0.0f, 0.48f, Color4(0.95f, 0.55f, 0.18f, 0.90f) });
                            int ffCat = 0;
                            forEachGridDef(proj.targetPos, proj.aoeRadius + 48.0f, [&](Unit* def) {
                                if (!def->isDead && !def->isInvulnerable && def->type != UnitType::HeavyCatapult &&
                                    def->type != UnitType::SiegeMortar) {
                                    float dx = def->pos.x - proj.targetPos.x, dy = def->pos.y - proj.targetPos.y, dz = def->pos.z - proj.targetPos.z;
                                    if (dx * dx + dy * dy + dz * dz <= aoRadSq) {
                                        float ffDmg = proj.damage * 0.50f;
                                        float prev = def->currentHp;
                                        def->takeBlastDamage(ffDmg);
                                        float dealt = std::max(0.0f, prev - def->currentHp);
                                        if (dealt > 0.5f) {
                                            ffCat++;
                                            spawnSparks(def->pos + Vec3(0, 8, 0), Color4(1.0f, 0.24f, 0.20f), 8);
                                            addDamageFloatingText(dealt, def->pos, Color4(1.0f, 0.24f, 0.20f));
                                        }
                                    }
                                }
                            });
                            if (ffCat > 0) {
                                addFloatingText("CATAPULT FRIENDLY FIRE!", proj.targetPos + Vec3(0, 26, 0), Color4(1.0f, 0.24f, 0.20f));
                            }
                        }
                    } else {
                        Unit* bestZ = nullptr;
                        float bestDSq = 35.0f * 35.0f;
                        forEachGridZom(proj.targetPos, 85.0f, [&](Unit* z) {
                            if (z->isDead) return;
                            float dx = z->pos.x - proj.targetPos.x, dy = z->pos.y - proj.targetPos.y, dz = z->pos.z - proj.targetPos.z;
                            float dSq = dx * dx + dy * dy + dz * dz;
                            if (dSq < bestDSq) {
                                bestDSq = dSq;
                                bestZ = z;
                            }
                        });
                        if (bestZ) {
                            applyProjDmg(bestZ, proj.damage);
                            if (proj.attackerType == UnitType::IceMage || proj.attackerType == UnitType::HeroLadyZephyr ||
                                GetUnitMagicElement(proj.attackerType) == MagicElement::Ice) {
                                bestZ->slowTimer = std::max(bestZ->slowTimer, 4.2f);
                                bestZ->slowRatio = 0.40f;
                                if ((rand() % 100) < getEffectiveIceFreezeChancePct(28)) {
                                    bestZ->stunTimer = std::max(bestZ->stunTimer, getEffectiveIceFreezeDuration(2.2f));
                                    spawnSparks(bestZ->pos + Vec3(0, 10, 0), Color4(0.62f, 0.97f, 1.0f), 14);
                                    const char* frzLbl = (activeEnv.weather == WeatherType::Snowfall) ? "DEEP FREEZE!"
                                                       : ((getActiveWeatherMods().iceFreezeChanceAddPct > 0) ? "RAIN FREEZE!" : "FROZEN!");
                                    addFloatingText(frzLbl, bestZ->pos + Vec3(0, 22, 0), Color4(0.45f, 0.96f, 1.0f));
                                }
                            } else if (proj.attackerType == UnitType::HeroChronoTraveler) {
                                bestZ->stunTimer = std::max(bestZ->stunTimer, 0.35f);
                                bestZ->slowTimer = std::max(bestZ->slowTimer, 2.5f);
                                bestZ->slowRatio = 0.50f;
                            }
                        }
                    }
                } else {
                    // Projectile fired by undead
                    if (!isOpenWorldMode && proj.targetPos.x <= CASTLE_WALL_X + 25.0f) {
                        // Impact against Castle Wall
                        float effDmg = CalculateDamageTaken(proj.damage, castleArmor);
                        castleHp = std::max(0.0f, castleHp - effDmg);
                        addDamageFloatingText(effDmg, Vec3(CASTLE_WALL_X + 20, 25, proj.targetPos.z), Color4(1, 0.1f, 0.1f));
                        if (castleHp <= 0) isStageLost = true;
                    } else {
                        Unit* bestDef = nullptr;
                        float bestDSq = 35.0f * 35.0f;
                        forEachGridDef(proj.targetPos, 85.0f, [&](Unit* def) {
                            if (def->isDead) return;
                            float dx = def->pos.x - proj.targetPos.x, dy = def->pos.y - proj.targetPos.y, dz = def->pos.z - proj.targetPos.z;
                            float dSq = dx * dx + dy * dy + dz * dz;
                            if (dSq < bestDSq) {
                                bestDSq = dSq;
                                bestDef = def;
                            }
                        });
                        if (bestDef) {
                            if (bestDef->isFlying) {
                                const ExtraUndeadSpec* usp = GetExtraUndeadSpec(proj.attackerType);
                                const ExtraVampireSpec* evpFly = GetExtraVampireSpec(proj.attackerType);
                                bool canHitFlying = (proj.attackerType == UnitType::ZombieArcher ||
                                                     proj.attackerType == UnitType::ZombieSniper ||
                                                     proj.attackerType == UnitType::ZombieWarlock ||
                                                     proj.attackerType == UnitType::Necromancer ||
                                                     proj.attackerType == UnitType::OverlordBoss ||
                                                     proj.attackerType == UnitType::VampireCrossbow ||
                                                     proj.attackerType == UnitType::VampireBloodMage ||
                                                     proj.attackerType == UnitType::VampireLordBoss ||
                                                     proj.attackerType == UnitType::VladNeneBoss ||
                                                     proj.attackerType == UnitType::ZombieQueen ||
                                                     (usp && usp->isRanged) ||
                                                     (evpFly && evpFly->isRanged));
                                if (canHitFlying) {
                                    bestDef->takeDamage(proj.damage);
                                    addDamageFloatingText(proj.damage, bestDef->pos, proj.color);
                                    applyHypnosisToDefender(proj.attackerType, bestDef);
                                }
                            } else {
                                bool wasAlive = !bestDef->isDead;
                                bestDef->takeDamage(proj.damage);
                                addDamageFloatingText(proj.damage, bestDef->pos, proj.color);
                                if (const ExtraUndeadSpec* usp = GetExtraUndeadSpec(proj.attackerType)) {
                                    if (proj.attackerType == UnitType::UndeadWuRogueCultivator) {
                                        bestDef->stunTimer = std::max(bestDef->stunTimer, 1.6f); // Yinjia Fulu Talisman Stun!
                                        addFloatingText("FULU SEAL!", bestDef->pos + Vec3(0, 22, 0), Color4(1.0f, 0.88f, 0.28f));
                                    } else if (proj.attackerType == UnitType::UndeadWuLanternSpecter) {
                                        bestDef->antiHealTimer = std::max(bestDef->antiHealTimer, 5.5f);
                                        bestDef->antiHealRatio = std::max(bestDef->antiHealRatio, 0.85f);
                                    }
                                    if (usp->appliesSlow) {
                                        bestDef->slowTimer = std::max(bestDef->slowTimer, 2.5f);
                                        bestDef->slowRatio = 0.45f;
                                    }
                                    if (usp->appliesBurn) bestDef->burnTimer = std::max(bestDef->burnTimer, 3.0f);
                                    if (usp->armorShred > 0.0f) bestDef->armor = std::max(0.0f, bestDef->armor - usp->armorShred);
                                    if (proj.aoeRadius > 1.0f) {
                                        const float aoSq = proj.aoeRadius * proj.aoeRadius;
                                        forEachGridDef(bestDef->pos, proj.aoeRadius + 48.0f, [&](Unit* def) {
                                            if (!def->isDead && !def->isFlying && def != bestDef) {
                                                float dx = def->pos.x - bestDef->pos.x, dy = def->pos.y - bestDef->pos.y, dz = def->pos.z - bestDef->pos.z;
                                                if (dx * dx + dy * dy + dz * dz <= aoSq) {
                                                    float sdmg = proj.damage * 0.65f;
                                                    def->takeDamage(sdmg);
                                                    if (usp->appliesSlow) { def->slowTimer = std::max(def->slowTimer, 2.0f); def->slowRatio = 0.45f; }
                                                    if (usp->appliesBurn) def->burnTimer = std::max(def->burnTimer, 2.5f);
                                                    if (usp->armorShred > 0.0f) def->armor = std::max(0.0f, def->armor - usp->armorShred);
                                                    applyHypnosisToDefender(proj.attackerType, def);
                                                    addDamageFloatingText(sdmg, def->pos, proj.color);
                                                }
                                            }
                                        });
                                    }
                                }
                                if (const ExtraVampireSpec* evpProj = GetExtraVampireSpec(proj.attackerType)) {
                                    if (evpProj->appliesSlow) { bestDef->slowTimer = std::max(bestDef->slowTimer, 2.2f); bestDef->slowRatio = 0.50f; }
                                    if (evpProj->appliesBurn) bestDef->burnTimer = std::max(bestDef->burnTimer, 2.8f);
                                    if (evpProj->armorShred > 0.0f) bestDef->armor = std::max(0.0f, bestDef->armor - evpProj->armorShred);
                                    if (proj.aoeRadius > 1.0f) {
                                        const float aoSq = proj.aoeRadius * proj.aoeRadius;
                                        forEachGridDef(bestDef->pos, proj.aoeRadius + 48.0f, [&](Unit* def) {
                                            if (!def->isDead && !def->isFlying && def != bestDef) {
                                                float dx = def->pos.x - bestDef->pos.x, dy = def->pos.y - bestDef->pos.y, dz = def->pos.z - bestDef->pos.z;
                                                if (dx * dx + dy * dy + dz * dz <= aoSq) {
                                                    float sdmg = proj.damage * 0.65f;
                                                    def->takeDamage(sdmg);
                                                    applyHypnosisToDefender(proj.attackerType, def);
                                                    addDamageFloatingText(sdmg, def->pos, proj.color);
                                                }
                                            }
                                        });
                                    }
                                }
                                applyHypnosisToDefender(proj.attackerType, bestDef);
                                int tier = getDifficultyTier();
                                if ((proj.attackerType == UnitType::OverlordBoss && proj.color.b > 0.85f) ||
                                    (tier >= 1 && (proj.attackerType == UnitType::ZombieQueen || proj.attackerType == UnitType::OverlordBoss || proj.attackerType == UnitType::VampireLordBoss || proj.attackerType == UnitType::VladNeneBoss))) {
                                    bestDef->slowTimer = std::max(bestDef->slowTimer, proj.attackerType == UnitType::VladNeneBoss ? 3.2f : 2.0f);
                                    bestDef->slowRatio = (proj.attackerType == UnitType::VladNeneBoss) ? 0.50f : 0.65f;
                                }
                                if ((proj.attackerType == UnitType::VampireLordBoss || proj.attackerType == UnitType::VladNeneBoss) && bossUnitPtr && !bossUnitPtr->isDead) {
                                    float drainMult = (proj.attackerType == UnitType::VladNeneBoss) ? 0.12f : (tier >= 3 ? 0.12f : 0.08f);
                                    float drain = std::min(bossUnitPtr->maxHp * 0.005f, proj.damage * drainMult);
                                    bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + drain);
                                    if (proj.attackerType == UnitType::VladNeneBoss) {
                                        bestDef->vampHealCurseTimer = std::max(bestDef->vampHealCurseTimer, 3.5f);
                                    }
                                }
                                if (wasAlive && bestDef->isDead && tier >= 4 && bossUnitPtr && !bossUnitPtr->isDead) {
                                    float heal = bossUnitPtr->maxHp * 0.005f;
                                    bossUnitPtr->currentHp = std::min(bossUnitPtr->maxHp, bossUnitPtr->currentHp + heal);
                                }
                            }
                        } else {
                            // Check if projectile struck an active Outpost Tent in Endless Mode
                            for (auto& tent : outpostTents) {
                                if (!tent.isDestroyed && Vec3::distance(proj.targetPos, tent.pos) <= 32.0f) {
                                    damageOutpostTent(tent, proj.damage);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        // 6e. Update RTS Waypoint Command Markers, Shockwaves, Particles & Floating Texts (O(N) swap-and-pop!)
        for (size_t i = 0; i < commandMarkers.size(); ) {
            commandMarkers[i].life += effectiveDt;
            if (commandMarkers[i].life >= commandMarkers[i].maxLife) {
                commandMarkers[i] = commandMarkers.back();
                commandMarkers.pop_back();
            } else {
                ++i;
            }
        }
        for (size_t i = 0; i < barrelShockwaves.size(); ) {
            barrelShockwaves[i].life += effectiveDt;
            if (barrelShockwaves[i].life >= barrelShockwaves[i].maxLife) {
                barrelShockwaves[i] = barrelShockwaves.back();
                barrelShockwaves.pop_back();
            } else {
                ++i;
            }
        }
        for (size_t i = 0; i < generalSkillVfx.size(); ) {
            generalSkillVfx[i].life += effectiveDt;
            if (generalSkillVfx[i].life >= generalSkillVfx[i].maxLife) {
                generalSkillVfx[i] = generalSkillVfx.back();
                generalSkillVfx.pop_back();
            } else {
                ++i;
            }
        }
        for (size_t i = 0; i < lightningArcVfx.size(); ) {
            lightningArcVfx[i].life += effectiveDt;
            if (lightningArcVfx[i].life >= lightningArcVfx[i].maxLife) {
                lightningArcVfx[i] = lightningArcVfx.back();
                lightningArcVfx.pop_back();
            } else {
                ++i;
            }
        }

        // 7. Update Particles (O(N) swap-and-pop)
        for (size_t i = 0; i < particles.size(); ) {
            particles[i].life += effectiveDt;
            particles[i].pos += particles[i].vel * effectiveDt;
            particles[i].vel.y -= 50.0f * effectiveDt; // Gravity
            if (particles[i].life >= particles[i].maxLife) {
                particles[i] = particles.back();
                particles.pop_back();
            } else {
                ++i;
            }
        }

        // 8. Update Floating Texts (O(N) swap-and-pop)
        for (size_t i = 0; i < floatingTexts.size(); ) {
            floatingTexts[i].life += effectiveDt;
            floatingTexts[i].worldPos.y += 12.0f * effectiveDt; // Float up
            if (floatingTexts[i].life >= floatingTexts[i].maxLife) {
                floatingTexts[i] = floatingTexts.back();
                floatingTexts.pop_back();
            } else {
                ++i;
            }
        }

        // 9. Win & Loss conditions:
        if (isOpenWorldMode) {
            castleHp = castleMaxHp;
            if (!isStagePrepPhase && !isStageWon && countLivingGenerals() == 0) {
                isStageLost = true;
            }
        }
        if (isEndlessMode || isStagePrepPhase) {
            // Endless Survival Mode continues day by day; Stage Prep awaits Wave 1
        } else if (currentStage == 5) {
            if (currentWave >= totalWaves && waveSpawnedUndead >= waveTotalUndead && isQueenRetreated && zombies.empty()) {
                isStageWon = true;
            }
        } else if (isActBossStage()) {
            if (currentWave >= totalWaves && isBossDefeated && zombies.empty()) {
                isStageWon = true;
            }
        } else {
            if (currentWave >= totalWaves && waveSpawnedUndead >= waveTotalUndead && zombies.empty()) {
                isStageWon = true;
            }
        }

        // Clean up despawned units and finished projectiles
        defenders.erase(std::remove_if(defenders.begin(), defenders.end(), [](const std::unique_ptr<Unit>& u){ return u->isDespawned; }), defenders.end());
        zombies.erase(std::remove_if(zombies.begin(), zombies.end(), [](const std::unique_ptr<Unit>& u){ return u->isDespawned; }), zombies.end());
        thrownBarrels.erase(std::remove_if(thrownBarrels.begin(), thrownBarrels.end(), [](const ThrownBarrel& b){ return b.isLanded; }), thrownBarrels.end());
        rampartArrows.erase(std::remove_if(rampartArrows.begin(), rampartArrows.end(), [](const RampartArrow& a){ return a.isHit; }), rampartArrows.end());
        activeProjectiles.erase(std::remove_if(activeProjectiles.begin(), activeProjectiles.end(), [](const ActiveProjectile& p){ return p.isFinished; }), activeProjectiles.end());
    }

    float getStageProgress() const {
        if (isEndlessMode) {
            if (isEndlessDayBreak) {
                return 1.0f - std::clamp(endlessDayBreakTimer / ENDLESS_DAY_BREAK_DURATION, 0.0f, 1.0f);
            }
            return std::clamp(dayTimer / dayDuration, 0.0f, 1.0f);
        }
        if (isStageWon) return 1.0f;
        if (isStagePrepPhase) return 0.0f;
        return getWaveProgress();
    }

    std::string getStageStatusText() const {
        if (isFarmDomainMode) {
            if (activeFarmDomain == FarmDomainType::Boss) {
                const RaidBossSpec& rbs = GetRaidBossSpec(activeRaidBossIdx);
                return "RAID [" + std::string(rbs.rankRoman) + " - " + rbs.diffLabel + "]: " + rbs.shortName + " - WAVE " +
                       std::to_string(std::max(1, currentWave)) + "/" + std::to_string(std::max(1, totalWaves));
            }
            return "RESOURCE STAGE: " + std::string(GetFarmDomainName(activeFarmDomain)) + " [" + GetRomanNumeral(activeFarmTier) + "] - WAVE " +
                   std::to_string(std::max(1, currentWave)) + "/" + std::to_string(std::max(1, totalWaves));
        } else if (isEndlessMode) {
            if (isEndlessDayBreak) {
                int breakSec = std::max(0, (int)std::ceil(endlessDayBreakTimer));
                return "DAWN SETUP BREAK (" + std::to_string(breakSec) + "s) - FORM LINES | MINERS RESTING!";
            }
            int leftSec = std::max(0, (int)std::ceil(dayDuration - dayTimer));
            float mult = getEndlessStatMultiplier();
            char multBuf[24];
            snprintf(multBuf, sizeof(multBuf), "%.2fx", mult);
            if (endlessDay % 5 == 0) {
                return "DAY " + std::to_string(endlessDay) + " [CALAMITY BOSS! " + std::string(multBuf) + " STATS] - BREAK IN " + std::to_string(leftSec) + "s";
            }
            int daysUntilBoss = 5 - (endlessDay % 5);
            return "DAY " + std::to_string(endlessDay) + " [HORDE: " + std::string(multBuf) + " HP/DMG] - BOSS IN " + std::to_string(daysUntilBoss) + "D (" + std::to_string(leftSec) + "s)";
        }
        if (isStageWon) return "STAGE VICTORY!";
        if (isStageLost) return isOpenWorldMode ? "DEFEAT - SQUAD FALLEN" : "DEFEAT - WALL BREACHED";
        if (isStagePrepPhase) return "PREPARE DEFENSES!";
        if (isPreFlagWarning) return "A HUGE WAVE IS APPROACHING!";
        return "";
    }

    void spawnSparks(const Vec3& pos, Color4 col, int count) {
        constexpr size_t MAX_PARTICLES = 420;
        if (particles.size() >= MAX_PARTICLES) return;
        int room = (int)(MAX_PARTICLES - particles.size());
        int n = std::min(count, room);
        for (int i = 0; i < n; i++) {
            Particle p;
            p.pos = pos;
            p.color = col;
            float angle = (float)(rand() % 360) / 180.0f * 3.14159f;
            float spd = 20.0f + (float)(rand() % 40);
            p.vel = Vec3(std::cos(angle) * spd, 15.0f + (float)(rand() % 25), std::sin(angle) * spd);
            p.size = 1.0f;
            p.life = 0;
            p.maxLife = 0.4f + (float)(rand() % 30) / 100.0f;
            particles.push_back(p);
        }
    }

    void addFloatingText(std::string_view txt, const Vec3& wPos, Color4 col) {
        if (floatingTexts.size() >= 40) {
            floatingTexts.erase(floatingTexts.begin());
        }
        FloatingText ft;
        ft.text.assign(txt);
        ft.worldPos = wPos;
        ft.color = col;
        ft.life = 0;
        ft.maxLife = 1.2f;
        floatingTexts.push_back(ft);
    }

    struct SerializedBattleHeader {
        uint32_t magic;
        int64_t savedUnixTime;
        bool isEndlessMode;
        int currentStage;
        int difficultyTier;
        int gold;
        float castleMaxHp;
        float castleHp;
        float castleArmor;
        int castleWallLevel;
        int wallArcherLevel;
        bool isCastleBreakthrough;
        float passiveGoldTimer;
        float stageTimer;
        float waveTimer;
        int currentWave;
        int totalWaves;
        int waveTotalUndead;
        int waveSpawnedUndead;
        int waveKilledUndead;
        bool isWaveBreak;
        bool isPreFlagWarning;
        float waveBreakTimer;
        float waveElapsedTimer;
        float waveMaxDuration;
        float waveSpawnSubTimer;
        bool isStagePrepPhase;
        float stagePrepTimer;
        int stageHeavyArmorQuota;
        int stageHeavyArmorSpawned;
        int waveHeavyPending;
        bool isHugeWaveTriggered;
        int stageRewardAmount;
        int endlessDay;
        float dayTimer;
        float dayDuration;
        bool isEndlessDayBreak;
        float endlessDayBreakTimer;
        float endlessWaveTimer;
        int lastMiniBossSpawnedDay;
        int bossPhase;
        bool isBossDefeated;
        float bossSummonTimer;
        float bossMeteorTimer;
        float queenWaveTimer;
        bool isQueenSpawned;
        bool isQueenRetreated;
        bool queenFarewellSaid;
        float queenEncounterTimer;
        float queenRetreatTimer;
        float queenSummonTimer;
        bool isBossInPhaseTransition;
        float bossTransitionTimer;
        float bossTransitionDuration;
        int bossPendingPhase;
        float bossSelfHealTimer;
        float bossDisruptTimer;
        bool bossUltimateGuardSpawned;
        float activeWasdTimer;
        uint32_t numDeckCds;
        uint32_t numMines;
        uint32_t numTents;
        uint32_t numUnits;
    };

    struct SerializedUnitRecord {
        int typeInt;
        bool isDefender;
        Vec3 pos;
        Vec3 targetPos;
        Vec3 guardPos;
        float rotationY;
        float maxHp;
        float currentHp;
        float armor;
        float damage;
        float attackSpeed;
        float visionRange;
        float meleeRange;
        float moveSpeed;
        int stateInt;
        float attackTimer;
        float initialCombatWindup;
        int waveId;
        bool hasCountedDeath;
        bool hasCommandOrder;
        bool hasPlayerHoldPos;
        bool playerPinnedPos;
        Vec3 commandTargetPos;
        bool isDeployingMarch;
        Vec3 deployTargetPos;
        float miningTimer;
        int minerJobStateInt;
        int oreCarried;
        float mineWorkTimer;
        float generalSkillCd[3];
        bool isMounted;
        float mountHp;
        float riderHp;
        float slowTimer;
        float slowRatio;
        float burnTimer;
        float burnTickTimer;
        float stunTimer;
        float abilityCooldown;
        float abilityTimer;
        int abilityCastCounter;
        bool isBuffedByBanner;
        float bannerBuffTimer;
        int bossPhase;
        int bossVariant;
        bool isFlying;
        bool isInvulnerable;
        bool isMortalEmpress;
        bool isElite;
        bool isArmoredJuggernaut;
        bool hasBuiltTent;
        bool cyclopsHasStruck;
        float cyclopsDepartTimer;
    };

    static inline std::string s_battleSaveFilename = "medieval_battle_autosave.dat";

    static void setBattleSaveFilename(const std::string& fname) {
        s_battleSaveFilename = fname.empty() ? std::string("medieval_battle_autosave.dat") : fname;
    }

    static std::string resolveBattleSavePath(const char* path) {
        if (!path || !path[0]) return GetExeFilePath(s_battleSaveFilename.c_str());
        std::string s(path);
        if (s.find('\\') != std::string::npos || s.find('/') != std::string::npos || s.find(':') != std::string::npos) return s;
        return GetExeFilePath(path);
    }

    static void clearBattleSnapshot(const char* path = nullptr) {
        std::remove(resolveBattleSavePath(path).c_str());
    }

    static bool peekBattleSnapshot(bool& outEndless, int& outStage, int& outWaveOrDay, int& outGold, int64_t& outTs, const char* path = nullptr) {
        FILE* f = fopen(resolveBattleSavePath(path).c_str(), "rb");
        if (!f) return false;
        SerializedBattleHeader hdr{};
        bool ok = (fread(&hdr, sizeof(SerializedBattleHeader), 1, f) == 1 && hdr.magic == 0x48565542);
        fclose(f);
        if (!ok) return false;
        outEndless = hdr.isEndlessMode;
        outStage = hdr.currentStage;
        outWaveOrDay = hdr.isEndlessMode ? hdr.endlessDay : hdr.currentWave;
        outGold = hdr.gold;
        outTs = hdr.savedUnixTime;
        return true;
    }

    bool buildBattleSnapshotBytes(std::vector<uint8_t>& out) const {
        if (isStageWon || isStageLost) return false;
        out.clear();

        std::vector<SerializedUnitRecord> unitRecs;
        unitRecs.reserve(defenders.size() + zombies.size());
        auto packUnit = [&](const Unit* u) {
            if (!u || u->isDead || u->isDespawned) return;
            SerializedUnitRecord r{};
            r.typeInt = static_cast<int>(u->type);
            r.isDefender = u->isDefender;
            r.pos = u->pos;
            r.targetPos = u->targetPos;
            r.guardPos = u->guardPos;
            r.rotationY = u->rotationY;
            r.maxHp = u->maxHp;
            r.currentHp = u->currentHp;
            r.armor = u->armor;
            r.damage = u->damage;
            r.attackSpeed = u->attackSpeed;
            r.visionRange = u->visionRange;
            r.meleeRange = u->meleeRange;
            r.moveSpeed = u->moveSpeed;
            r.stateInt = static_cast<int>(u->state);
            r.attackTimer = u->attackTimer;
            r.initialCombatWindup = u->initialCombatWindup;
            r.waveId = u->waveId;
            r.hasCountedDeath = u->hasCountedDeath;
            r.hasCommandOrder = u->hasCommandOrder;
            r.hasPlayerHoldPos = u->hasPlayerHoldPos;
            r.playerPinnedPos = u->playerPinnedPos;
            r.commandTargetPos = u->commandTargetPos;
            r.isDeployingMarch = u->isDeployingMarch;
            r.deployTargetPos = u->deployTargetPos;
            r.miningTimer = u->miningTimer;
            r.minerJobStateInt = static_cast<int>(u->minerJobState);
            r.oreCarried = u->oreCarried;
            r.mineWorkTimer = u->mineWorkTimer;
            for (int k = 0; k < 3; k++) r.generalSkillCd[k] = u->generalSkillCd[k];
            r.isMounted = u->isMounted;
            r.mountHp = u->mountHp;
            r.riderHp = u->riderHp;
            r.slowTimer = u->slowTimer;
            r.slowRatio = u->slowRatio;
            r.burnTimer = u->burnTimer;
            r.burnTickTimer = u->burnTickTimer;
            r.stunTimer = u->stunTimer;
            r.abilityCooldown = u->abilityCooldown;
            r.abilityTimer = u->abilityTimer;
            r.abilityCastCounter = u->abilityCastCounter;
            r.isBuffedByBanner = u->isBuffedByBanner;
            r.bannerBuffTimer = u->bannerBuffTimer;
            r.bossPhase = u->bossPhase;
            r.bossVariant = u->bossVariant;
            r.isFlying = u->isFlying;
            r.isInvulnerable = u->isInvulnerable;
            r.isMortalEmpress = u->isMortalEmpress;
            r.isElite = u->isElite;
            r.isArmoredJuggernaut = u->isArmoredJuggernaut;
            r.hasBuiltTent = u->hasBuiltTent;
            r.cyclopsHasStruck = u->cyclopsHasStruck;
            r.cyclopsDepartTimer = u->cyclopsDepartTimer;
            unitRecs.push_back(r);
        };
        for (const auto& d : defenders) packUnit(d.get());
        for (const auto& z : zombies) packUnit(z.get());

        SerializedBattleHeader hdr{};
        hdr.magic = 0x48565542; // "HVUB"
        hdr.savedUnixTime = static_cast<int64_t>(std::time(nullptr));
        hdr.isEndlessMode = isEndlessMode;
        hdr.currentStage = currentStage;
        hdr.difficultyTier = static_cast<int>(activeDifficulty);
        hdr.gold = gold;
        hdr.castleMaxHp = castleMaxHp;
        hdr.castleHp = castleHp;
        hdr.castleArmor = castleArmor;
        hdr.castleWallLevel = castleWallLevel;
        hdr.wallArcherLevel = wallArcherLevel;
        hdr.isCastleBreakthrough = isCastleBreakthrough;
        hdr.passiveGoldTimer = passiveGoldTimer;
        hdr.stageTimer = stageTimer;
        hdr.waveTimer = waveTimer;
        hdr.currentWave = currentWave;
        hdr.totalWaves = totalWaves;
        hdr.waveTotalUndead = waveTotalUndead;
        hdr.waveSpawnedUndead = waveSpawnedUndead;
        hdr.waveKilledUndead = waveKilledUndead;
        hdr.isWaveBreak = isWaveBreak;
        hdr.isPreFlagWarning = isPreFlagWarning;
        hdr.waveBreakTimer = waveBreakTimer;
        hdr.waveElapsedTimer = waveElapsedTimer;
        hdr.waveMaxDuration = waveMaxDuration;
        hdr.waveSpawnSubTimer = waveSpawnSubTimer;
        hdr.isStagePrepPhase = isStagePrepPhase;
        hdr.stagePrepTimer = stagePrepTimer;
        hdr.stageHeavyArmorQuota = stageHeavyArmorQuota;
        hdr.stageHeavyArmorSpawned = stageHeavyArmorSpawned;
        hdr.waveHeavyPending = waveHeavyPending;
        hdr.isHugeWaveTriggered = isHugeWaveTriggered;
        hdr.stageRewardAmount = stageRewardAmount;
        hdr.endlessDay = endlessDay;
        hdr.dayTimer = dayTimer;
        hdr.dayDuration = dayDuration;
        hdr.isEndlessDayBreak = isEndlessDayBreak;
        hdr.endlessDayBreakTimer = endlessDayBreakTimer;
        hdr.endlessWaveTimer = endlessWaveTimer;
        hdr.lastMiniBossSpawnedDay = lastMiniBossSpawnedDay;
        hdr.bossPhase = bossPhase;
        hdr.isBossDefeated = isBossDefeated;
        hdr.bossSummonTimer = bossSummonTimer;
        hdr.bossMeteorTimer = bossMeteorTimer;
        hdr.queenWaveTimer = queenWaveTimer;
        hdr.isQueenSpawned = isQueenSpawned;
        hdr.isQueenRetreated = isQueenRetreated;
        hdr.queenFarewellSaid = queenFarewellSaid;
        hdr.queenEncounterTimer = queenEncounterTimer;
        hdr.queenRetreatTimer = queenRetreatTimer;
        hdr.queenSummonTimer = queenSummonTimer;
        hdr.isBossInPhaseTransition = isBossInPhaseTransition;
        hdr.bossTransitionTimer = bossTransitionTimer;
        hdr.bossTransitionDuration = bossTransitionDuration;
        hdr.bossPendingPhase = bossPendingPhase;
        hdr.bossSelfHealTimer = bossSelfHealTimer;
        hdr.bossDisruptTimer = bossDisruptTimer;
        hdr.bossUltimateGuardSpawned = bossUltimateGuardSpawned;
        hdr.activeWasdTimer = activeWasdTimer;
        hdr.numDeckCds = static_cast<uint32_t>(deck.size());
        hdr.numMines = static_cast<uint32_t>(oreMines.size());
        hdr.numTents = static_cast<uint32_t>(outpostTents.size());
        hdr.numUnits = static_cast<uint32_t>(unitRecs.size());

        out.reserve(sizeof(SerializedBattleHeader) + deck.size() * (sizeof(int) + sizeof(float))
                  + oreMines.size() * sizeof(OreMine) + outpostTents.size() * sizeof(OutpostTent)
                  + unitRecs.size() * sizeof(SerializedUnitRecord));
        AppendPodBytes(out, &hdr);
        for (const auto& c : deck) {
            int cType = static_cast<int>(c.type);
            AppendPodBytes(out, &cType);
            AppendPodBytes(out, &c.currentCd);
        }
        if (!oreMines.empty()) AppendPodBytes(out, oreMines.data(), oreMines.size());
        if (!outpostTents.empty()) AppendPodBytes(out, outpostTents.data(), outpostTents.size());
        if (!unitRecs.empty()) AppendPodBytes(out, unitRecs.data(), unitRecs.size());
        return true;
    }

    bool saveBattleSnapshot(const char* path = nullptr) const {
        std::vector<uint8_t> buf;
        if (!buildBattleSnapshotBytes(buf)) return false;
        std::string resolved = resolveBattleSavePath(path);
        return AtomicWriteFileBytes(resolved.c_str(), buf.data(), buf.size());
    }

    bool loadBattleSnapshot(const UpgradeManager* upgrades, const char* path = nullptr) {
        std::string resolved = resolveBattleSavePath(path);
        FILE* f = fopen(resolved.c_str(), "rb");
        if (!f) return false;
        SerializedBattleHeader hdr{};
        if (fread(&hdr, sizeof(SerializedBattleHeader), 1, f) != 1 || hdr.magic != 0x48565542) {
            fclose(f);
            return false;
        }

        // Initialize baseline stage geometry safely, then restore exact runtime state
        if (hdr.isEndlessMode) startEndlessMode(upgrades);
        else startStage(std::max(0, hdr.currentStage - 1), upgrades);

        defenders.clear();
        zombies.clear();
        introPreviewZombies.clear();
        isStageIntro = false;
        stageIntroTimer = 0.0f;
        bossUnitPtr = nullptr;
        queenUnitPtr = nullptr;

        isEndlessMode = hdr.isEndlessMode;
        currentStage = hdr.currentStage;
        activeDifficulty = static_cast<GameDifficulty>(std::clamp(hdr.difficultyTier, 0, 4));
        gold = hdr.gold;
        castleMaxHp = hdr.castleMaxHp;
        castleHp = hdr.castleHp;
        castleArmor = hdr.castleArmor;
        castleWallLevel = hdr.castleWallLevel;
        wallArcherLevel = hdr.wallArcherLevel;
        isCastleBreakthrough = hdr.isCastleBreakthrough;
        passiveGoldTimer = hdr.passiveGoldTimer;
        stageTimer = hdr.stageTimer;
        waveTimer = hdr.waveTimer;
        currentWave = hdr.currentWave;
        totalWaves = hdr.totalWaves;
        waveTotalUndead = hdr.waveTotalUndead;
        waveSpawnedUndead = hdr.waveSpawnedUndead;
        waveKilledUndead = hdr.waveKilledUndead;
        isWaveBreak = hdr.isWaveBreak;
        isPreFlagWarning = hdr.isPreFlagWarning;
        waveBreakTimer = hdr.waveBreakTimer;
        waveElapsedTimer = hdr.waveElapsedTimer;
        waveMaxDuration = hdr.waveMaxDuration;
        waveSpawnSubTimer = hdr.waveSpawnSubTimer;
        isStagePrepPhase = hdr.isStagePrepPhase;
        stagePrepTimer = hdr.stagePrepTimer;
        stageHeavyArmorQuota = hdr.stageHeavyArmorQuota;
        stageHeavyArmorSpawned = hdr.stageHeavyArmorSpawned;
        waveHeavyPending = hdr.waveHeavyPending;
        isHugeWaveTriggered = hdr.isHugeWaveTriggered;
        stageRewardAmount = hdr.stageRewardAmount;
        endlessDay = hdr.endlessDay;
        dayTimer = hdr.dayTimer;
        dayDuration = hdr.dayDuration;
        isEndlessDayBreak = hdr.isEndlessDayBreak;
        endlessDayBreakTimer = hdr.endlessDayBreakTimer;
        endlessWaveTimer = hdr.endlessWaveTimer;
        lastMiniBossSpawnedDay = hdr.lastMiniBossSpawnedDay;
        bossPhase = hdr.bossPhase;
        isBossDefeated = hdr.isBossDefeated;
        bossSummonTimer = hdr.bossSummonTimer;
        bossMeteorTimer = hdr.bossMeteorTimer;
        queenWaveTimer = hdr.queenWaveTimer;
        isQueenSpawned = hdr.isQueenSpawned;
        isQueenRetreated = hdr.isQueenRetreated;
        queenFarewellSaid = hdr.queenFarewellSaid;
        queenEncounterTimer = hdr.queenEncounterTimer;
        queenRetreatTimer = hdr.queenRetreatTimer;
        queenSummonTimer = hdr.queenSummonTimer;
        isBossInPhaseTransition = hdr.isBossInPhaseTransition;
        bossTransitionTimer = hdr.bossTransitionTimer;
        bossTransitionDuration = hdr.bossTransitionDuration;
        bossPendingPhase = hdr.bossPendingPhase;
        bossSelfHealTimer = hdr.bossSelfHealTimer;
        bossDisruptTimer = hdr.bossDisruptTimer;
        bossUltimateGuardSpawned = hdr.bossUltimateGuardSpawned;
        activeWasdTimer = hdr.activeWasdTimer;

        for (uint32_t i = 0; i < hdr.numDeckCds; i++) {
            int cType = 0;
            float cd = 0.0f;
            if (fread(&cType, sizeof(int), 1, f) != 1 || fread(&cd, sizeof(float), 1, f) != 1) break;
            for (auto& c : deck) {
                if (static_cast<int>(c.type) == cType) { c.currentCd = cd; break; }
            }
        }
        oreMines.clear();
        for (uint32_t i = 0; i < hdr.numMines; i++) {
            OreMine m{};
            if (fread(&m, sizeof(OreMine), 1, f) != 1) break;
            oreMines.push_back(m);
        }
        outpostTents.clear();
        bunnyGiftBoxes.clear();
        for (uint32_t i = 0; i < hdr.numTents; i++) {
            OutpostTent t{};
            if (fread(&t, sizeof(OutpostTent), 1, f) != 1) break;
            outpostTents.push_back(t);
        }
        for (uint32_t i = 0; i < hdr.numUnits; i++) {
            SerializedUnitRecord r{};
            if (fread(&r, sizeof(SerializedUnitRecord), 1, f) != 1) break;
            auto u = std::make_unique<Unit>(static_cast<UnitType>(r.typeInt), r.pos, r.isDefender, upgrades);
            u->targetPos = r.targetPos;
            u->guardPos = r.guardPos;
            u->rotationY = r.rotationY;
            u->maxHp = r.maxHp;
            u->currentHp = r.currentHp;
            u->armor = r.armor;
            u->damage = r.damage;
            u->attackSpeed = r.attackSpeed;
            u->visionRange = r.visionRange;
            u->meleeRange = r.meleeRange;
            u->moveSpeed = r.moveSpeed;
            u->state = static_cast<UnitState>(r.stateInt);
            u->attackTimer = r.attackTimer;
            u->initialCombatWindup = r.initialCombatWindup;
            u->waveId = r.waveId;
            u->hasCountedDeath = r.hasCountedDeath;
            u->hasCommandOrder = r.hasCommandOrder;
            u->hasPlayerHoldPos = r.hasPlayerHoldPos;
            u->playerPinnedPos = r.playerPinnedPos;
            u->commandTargetPos = r.commandTargetPos;
            u->isDeployingMarch = r.isDeployingMarch;
            u->deployTargetPos = r.deployTargetPos;
            u->miningTimer = r.miningTimer;
            u->minerJobState = static_cast<MinerJobState>(r.minerJobStateInt);
            u->oreCarried = r.oreCarried;
            u->mineWorkTimer = r.mineWorkTimer;
            for (int k = 0; k < 3; k++) u->generalSkillCd[k] = r.generalSkillCd[k];
            u->isMounted = r.isMounted;
            u->mountHp = r.mountHp;
            u->riderHp = r.riderHp;
            u->slowTimer = r.slowTimer;
            u->slowRatio = r.slowRatio;
            u->burnTimer = r.burnTimer;
            u->burnTickTimer = r.burnTickTimer;
            u->stunTimer = r.stunTimer;
            u->abilityCooldown = r.abilityCooldown;
            u->abilityTimer = r.abilityTimer;
            u->abilityCastCounter = r.abilityCastCounter;
            u->isBuffedByBanner = r.isBuffedByBanner;
            u->bannerBuffTimer = r.bannerBuffTimer;
            u->bossPhase = r.bossPhase;
            u->bossVariant = r.bossVariant;
            u->isFlying = r.isFlying;
            u->isInvulnerable = r.isInvulnerable;
            u->isMortalEmpress = r.isMortalEmpress;
            u->isElite = r.isElite;
            u->isArmoredJuggernaut = r.isArmoredJuggernaut;
            u->hasBuiltTent = r.hasBuiltTent;
            u->cyclopsHasStruck = r.cyclopsHasStruck;
            u->cyclopsDepartTimer = r.cyclopsDepartTimer;
            Unit* rawPtr = u.get();
            if (r.isDefender) {
                defenders.push_back(std::move(u));
            } else {
                if (rawPtr->isBoss() || (isActBossStage() && rawPtr->type == UnitType::ZombieQueen && rawPtr->isMortalEmpress)) {
                    bossUnitPtr = rawPtr;
                }
                if (rawPtr->type == UnitType::ZombieQueen && !rawPtr->isMortalEmpress) queenUnitPtr = rawPtr;
                zombies.push_back(std::move(u));
            }
        }
        fclose(f);
        refreshStageEnvironment();
        addFloatingText("RESUMED SAVED BATTLE CHECKPOINT!", Vec3(CASTLE_WALL_X + 95.0f, 52.0f, 0.0f), Color4(0.4f, 0.96f, 1.0f));
        return true;
    }
};

} // namespace MedievalTD
