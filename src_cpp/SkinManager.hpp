#pragma once

#include "Common.hpp"
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>
#include <array>

namespace MedievalTD {

enum class SkinCategory {
    Weapon = 0,
    Armor = 1,
    CastleWall = 2,
    FlyingSquadron = 3,
    SupportTroops = 4
};

// 6 Core Weapon Categories covering every soldier's arsenal (20 skins each = 120 weapon skins!)
enum class WeaponGroup {
    Sword = 0,    // Broadswords, Twin Daggers, Runeblades (Knights, Assassins, Aegis, Generals...)
    Hammer = 1,   // Warhammers, Greataxes, Picks (Heavy Knights, Paladins, Miners, Berserkers...)
    Polearm = 2,  // Lances, Spears, Halberds (Cavalry, Sky Riders, Halberdiers, Dragoons...)
    Bow = 3,      // Recurve Bows, Arbalests, Fusils (Rampart Archers, Crossbowmen, Snipers...)
    Staff = 4,    // Staves, Censers, Relics (Frost Mages, Pyromancers, Clerics, Starfire...)
    Shield = 5,   // Heater Shields, Crusader Shields, Tower Pavises (Frontline Tanks & Shieldbearers...)
    Count = 6
};

enum class SkinVfxStyle {
    Clean = 0,
    SolarFire = 1,
    GlacialFrost = 2,
    ShadowVoid = 3,
    StormLightning = 4,
    HolyRadiant = 5,
    BloodDragon = 6,
    EmeraldNature = 7,
    AstralPrism = 8
};

enum class ItemRarity {
    Common,
    Rare,
    Epic,
    Legendary,
    Mythic
};

inline const char* GetWeaponGroupName(WeaponGroup wg) {
    switch (wg) {
        case WeaponGroup::Sword:   return "SWORD & BLADE";
        case WeaponGroup::Hammer:  return "HAMMER & AXE";
        case WeaponGroup::Polearm: return "SPEAR & LANCE";
        case WeaponGroup::Bow:     return "BOW & XBOW";
        case WeaponGroup::Staff:   return "STAFF & ORB";
        case WeaponGroup::Shield:  return "SHIELD & AEGIS";
        default:                   return "WEAPON";
    }
}

inline const char* GetVfxStyleName(SkinVfxStyle vfx) {
    switch (vfx) {
        case SkinVfxStyle::Clean:          return "TEMPERED GLEAM";
        case SkinVfxStyle::SolarFire:      return "SOLAR EMBER FLAME";
        case SkinVfxStyle::GlacialFrost:   return "GLACIAL FROST SHARDS";
        case SkinVfxStyle::ShadowVoid:     return "ABYSSAL VOID RIFT";
        case SkinVfxStyle::StormLightning: return "TEMPEST ARC LIGHTNING";
        case SkinVfxStyle::HolyRadiant:    return "SERAPHIC HALO RADIANCE";
        case SkinVfxStyle::BloodDragon:    return "CRIMSON WYRMFIRE";
        case SkinVfxStyle::EmeraldNature:  return "SYLVAN JADE SPIRAL";
        case SkinVfxStyle::AstralPrism:    return "ASTRAL PRISM CONSTELLATION";
        default:                           return "TEMPERED GLEAM";
    }
}

struct SkinItem {
    int id;
    SkinCategory category;
    WeaponGroup weaponGroup;
    int variantIndex;          // 0..19 within a WeaponGroup (drives unique sculpted geometry)
    ItemRarity rarity;
    SkinVfxStyle vfxStyle;
    float glowIntensity;       // 0.0 (Common) .. 1.25 (Mythic)
    std::string name;
    std::string description;
    int cost;
    bool isOwned;
    bool isEquipped;
    Color4 primaryColor;
    Color4 secondaryColor;
    Color4 accentColor;
    int milestoneStage = 0;    // 0 = regular stock; 5,10..100 = added to Shop & Codex on clearing x-5/10/15/20

    std::string getRarityString() const {
        switch (rarity) {
            case ItemRarity::Common: return "COMMON";
            case ItemRarity::Rare: return "RARE";
            case ItemRarity::Epic: return "EPIC";
            case ItemRarity::Legendary: return "LEGENDARY";
            case ItemRarity::Mythic: return "MYTHIC";
            default: return "COMMON";
        }
    }

    Color4 getRarityColor() const {
        switch (rarity) {
            case ItemRarity::Common: return Color4(0.75f, 0.78f, 0.82f);
            case ItemRarity::Rare: return Color4(0.25f, 0.65f, 1.0f);
            case ItemRarity::Epic: return Color4(0.75f, 0.35f, 1.0f);
            case ItemRarity::Legendary: return Color4(1.0f, 0.65f, 0.15f);
            case ItemRarity::Mythic: return Color4(1.0f, 0.25f, 0.45f);
            default: return Color4(1.0f, 1.0f, 1.0f);
        }
    }
};

class SkinManager {
public:
    static constexpr int WEAPON_SKINS_PER_GROUP = 28;
    std::vector<SkinItem> skins;

    SkinManager() {
        init();
    }

    void init() {
        skins.clear();
        int nextId = 1;

        struct WeaponSeed {
            const char* name;
            const char* desc;
            ItemRarity rarity;
            int cost;
            Color4 prim;
            Color4 sec;
            Color4 acc;
            SkinVfxStyle vfx;
            float glow;
        };

        skins.reserve(213);
        auto addWeaponGroup = [&](WeaponGroup wg, const WeaponSeed (&defs)[20]) {
            for (int i = 0; i < 20; i++) {
                const auto& d = defs[i];
                bool isBase = (i == 0);
                skins.push_back({
                    nextId++, SkinCategory::Weapon, wg, i, d.rarity, d.vfx, d.glow,
                    d.name, d.desc, d.cost, isBase, isBase, d.prim, d.sec, d.acc, 0
                });
            }
        };
        static const WeaponSeed kGrpSword[20] = {
            { "Standard Garrison Steel",    "Tempered fortress broadsword with brushed steel fuller.",            ItemRarity::Common,    0,    Color4(0.84f,0.87f,0.92f), Color4(0.96f,0.77f,0.24f), Color4(0.55f,0.58f,0.65f), SkinVfxStyle::Clean,          0.00f },
            { "Silveredge Royal Blade",     "Mirror-honed silver sword issued to Citadel Honor Guards.",         ItemRarity::Common,    140,  Color4(0.94f,0.96f,1.00f), Color4(0.82f,0.85f,0.90f), Color4(0.45f,0.72f,0.98f), SkinVfxStyle::Clean,          0.18f },
            { "Copperflame Knight Sabre",   "Burnished bronze-gold sabre forged for border skirmishes.",         ItemRarity::Common,    180,  Color4(0.88f,0.58f,0.26f), Color4(0.45f,0.26f,0.14f), Color4(1.00f,0.74f,0.28f), SkinVfxStyle::SolarFire,      0.22f },
            { "Emerald Woodland Falchion",  "Curved ranger falchion etched with sylvan leaf filigree.",           ItemRarity::Rare,      280,  Color4(0.28f,0.78f,0.42f), Color4(0.78f,0.64f,0.24f), Color4(0.42f,1.00f,0.62f), SkinVfxStyle::EmeraldNature,  0.38f },
            { "Sapphire Tide Cutlass",      "Wave-forged naval blade gleaming with deep cobalt sheen.",          ItemRarity::Rare,      320,  Color4(0.24f,0.60f,0.96f), Color4(0.88f,0.92f,0.98f), Color4(0.45f,0.92f,1.00f), SkinVfxStyle::StormLightning, 0.40f },
            { "Sunforged Flame Blade",      "Blazes with radiant solar sparks along a gilded fuller.",           ItemRarity::Rare,      400,  Color4(1.00f,0.65f,0.12f), Color4(0.78f,0.22f,0.06f), Color4(1.00f,0.92f,0.32f), SkinVfxStyle::SolarFire,      0.48f },
            { "Crimson Rose Rapier",        "Noble duelist blade inlaid with ruby roses and ember trails.",      ItemRarity::Rare,      440,  Color4(0.92f,0.22f,0.30f), Color4(0.98f,0.82f,0.30f), Color4(1.00f,0.45f,0.52f), SkinVfxStyle::BloodDragon,    0.45f },
            { "Obsidian Stealth Twinblade", "Matte volcanic glass edge veined with violet runes.",               ItemRarity::Rare,      480,  Color4(0.18f,0.16f,0.24f), Color4(0.55f,0.28f,0.88f), Color4(0.82f,0.52f,1.00f), SkinVfxStyle::ShadowVoid,     0.48f },
            { "Void Shadow Edge",           "Forged from dark nether matter that drinks battlefield light.",     ItemRarity::Epic,      650,  Color4(0.22f,0.14f,0.34f), Color4(0.72f,0.30f,0.98f), Color4(0.88f,0.52f,1.00f), SkinVfxStyle::ShadowVoid,     0.68f },
            { "Glacial Frost Cleaver",      "Mountain ice edge surrounded by orbiting frost crystal shards.",    ItemRarity::Epic,      720,  Color4(0.48f,0.88f,1.00f), Color4(0.20f,0.52f,0.84f), Color4(0.88f,1.00f,1.00f), SkinVfxStyle::GlacialFrost,   0.70f },
            { "Stormcaller Lightning Edge", "Crackling blue-white thunder arcs dance along the fuller.",         ItemRarity::Epic,      780,  Color4(0.32f,0.66f,0.98f), Color4(0.98f,0.86f,0.30f), Color4(0.68f,0.98f,1.00f), SkinVfxStyle::StormLightning, 0.72f },
            { "Jade Emperor Dao",           "Spirit-jade curved blade radiating Daoist harmony rings.",         ItemRarity::Epic,      840,  Color4(0.22f,0.84f,0.66f), Color4(0.98f,0.84f,0.30f), Color4(0.55f,1.00f,0.85f), SkinVfxStyle::EmeraldNature,  0.74f },
            { "Venomfang Viper Sabre",      "Serrated alchemical sabre dripping luminous emerald toxin.",         ItemRarity::Epic,      900,  Color4(0.34f,0.88f,0.24f), Color4(0.16f,0.24f,0.18f), Color4(0.68f,1.00f,0.28f), SkinVfxStyle::EmeraldNature,  0.75f },
            { "Blood Dragon Scytheblade",   "Bathed in ancient wyrmfire with spiraling crimson helix sparks.",   ItemRarity::Legendary, 1250, Color4(0.95f,0.16f,0.16f), Color4(0.45f,0.08f,0.08f), Color4(1.00f,0.42f,0.22f), SkinVfxStyle::BloodDragon,    0.92f },
            { "Excalibur Lightbringer",     "Royal golden-ivory greatsword crowned with dual angelic halos.",    ItemRarity::Legendary, 1450, Color4(0.96f,0.98f,1.00f), Color4(0.98f,0.84f,0.26f), Color4(0.38f,0.88f,1.00f), SkinVfxStyle::HolyRadiant,    0.95f },
            { "Phoenix Ash Greatsword",     "Reborn in sacred flame with blazing winged crossguard.",            ItemRarity::Legendary, 1600, Color4(1.00f,0.46f,0.12f), Color4(0.98f,0.86f,0.28f), Color4(1.00f,0.92f,0.48f), SkinVfxStyle::SolarFire,      0.98f },
            { "Astral Nebula Katana",       "Starforged curved edge veiled in swirling galactic stardust.",      ItemRarity::Legendary, 1750, Color4(0.36f,0.28f,0.88f), Color4(0.88f,0.62f,1.00f), Color4(0.48f,0.94f,1.00f), SkinVfxStyle::AstralPrism,    1.00f },
            { "Abyssal Soulreaver",         "Crowned with twin rift rings that tear undead shadows apart.",      ItemRarity::Mythic,    2100, Color4(0.28f,0.08f,0.38f), Color4(0.95f,0.22f,0.48f), Color4(0.86f,0.45f,1.00f), SkinVfxStyle::ShadowVoid,     1.18f },
            { "Chronos Starlight Claymore", "Time-spun crystal edge suspended within counter-rotating rings.",   ItemRarity::Mythic,    2300, Color4(0.55f,0.88f,1.00f), Color4(0.98f,0.84f,0.34f), Color4(0.85f,0.96f,1.00f), SkinVfxStyle::AstralPrism,    1.20f },
            { "Celestial God Sovereign",    "Peak heavenly blade shimmering with prismatic constellation rays.", ItemRarity::Mythic,    2600, Color4(1.00f,0.96f,0.84f), Color4(0.98f,0.80f,0.26f), Color4(0.42f,1.00f,0.88f), SkinVfxStyle::AstralPrism,    1.28f }
        
        };
        addWeaponGroup(WeaponGroup::Sword, kGrpSword);
        static const WeaponSeed kGrpHammer[20] = {
            { "Garrison Flanged Warhammer", "Forged iron warhammer and pick with oak-leather haft.",             ItemRarity::Common,    0,    Color4(0.72f,0.75f,0.80f), Color4(0.42f,0.26f,0.14f), Color4(0.92f,0.74f,0.24f), SkinVfxStyle::Clean,          0.00f },
            { "Brassbound Ironbreaker",     "Heavy riveted bastion hammer trimmed with polished Citadel brass.", ItemRarity::Common,    150,  Color4(0.62f,0.65f,0.72f), Color4(0.92f,0.72f,0.24f), Color4(0.98f,0.84f,0.34f), SkinVfxStyle::Clean,          0.18f },
            { "Quarryman Mithril Pickaxe",  "Gleaming blue-silver ore pick balanced for rapid gold mining.",     ItemRarity::Common,    190,  Color4(0.68f,0.82f,0.94f), Color4(0.46f,0.30f,0.16f), Color4(0.42f,0.88f,1.00f), SkinVfxStyle::GlacialFrost,   0.25f },
            { "Molten Forge Maul",          "White-hot crucible hammer glowing from eternal smithy embers.",     ItemRarity::Rare,      290,  Color4(0.32f,0.22f,0.20f), Color4(1.00f,0.48f,0.12f), Color4(1.00f,0.86f,0.25f), SkinVfxStyle::SolarFire,      0.40f },
            { "Frostbite Glacier Axe",      "Double-bitted ice cleaver encrusted with eternal rime spikes.",    ItemRarity::Rare,      330,  Color4(0.45f,0.86f,1.00f), Color4(0.24f,0.48f,0.78f), Color4(0.88f,1.00f,1.00f), SkinVfxStyle::GlacialFrost,   0.42f },
            { "Forestoak Battlecleaver",    "Elven-rune greataxe entwined with living emerald ironwood.",        ItemRarity::Rare,      380,  Color4(0.24f,0.68f,0.34f), Color4(0.48f,0.30f,0.14f), Color4(0.45f,0.98f,0.55f), SkinVfxStyle::EmeraldNature,  0.42f },
            { "Thunderclap Stormhammer",    "Charged copper coils snap with blue lightning on every swing.",     ItemRarity::Rare,      430,  Color4(0.30f,0.56f,0.92f), Color4(0.92f,0.74f,0.28f), Color4(0.65f,0.96f,1.00f), SkinVfxStyle::StormLightning, 0.46f },
            { "Obsidian Crag Crusher",      "Monolithic black basalt maul humming with dark amethyst power.",   ItemRarity::Rare,      490,  Color4(0.18f,0.16f,0.22f), Color4(0.62f,0.26f,0.88f), Color4(0.84f,0.48f,1.00f), SkinVfxStyle::ShadowVoid,     0.48f },
            { "Runic Sanctum Mjolnir",      "Arc-inscribed royal warhammer orbiting with crackling storm rings.",ItemRarity::Epic,      660,  Color4(0.58f,0.78f,0.98f), Color4(0.98f,0.84f,0.30f), Color4(0.50f,0.96f,1.00f), SkinVfxStyle::StormLightning, 0.70f },
            { "Crimson Executioner Axe",    "Twin-horned battleaxe drenched in glowing blood-rune fire.",       ItemRarity::Epic,      740,  Color4(0.82f,0.14f,0.16f), Color4(0.26f,0.12f,0.14f), Color4(1.00f,0.38f,0.22f), SkinVfxStyle::BloodDragon,    0.72f },
            { "Amethyst Voidsplitter",      "Floating shadow-crystal anvil tethered by gravity rings.",         ItemRarity::Epic,      810,  Color4(0.28f,0.14f,0.42f), Color4(0.75f,0.34f,0.98f), Color4(0.92f,0.62f,1.00f), SkinVfxStyle::ShadowVoid,     0.74f },
            { "Emerald Earthshaker",        "Living jade-quartz seismic maul blooming with verdant sparks.",     ItemRarity::Epic,      860,  Color4(0.18f,0.72f,0.44f), Color4(0.84f,0.68f,0.24f), Color4(0.45f,1.00f,0.68f), SkinVfxStyle::EmeraldNature,  0.74f },
            { "Golden Sovereign Sledge",    "Pure 24k aurum palace warhammer gleaming with sanctum radiance.",   ItemRarity::Epic,      920,  Color4(1.00f,0.84f,0.24f), Color4(0.68f,0.16f,0.18f), Color4(1.00f,0.96f,0.58f), SkinVfxStyle::HolyRadiant,    0.78f },
            { "Hellfire Doomhammer",        "Infernal spiked Titan maul erupting with rising fire embers.",     ItemRarity::Legendary, 1280, Color4(0.96f,0.30f,0.08f), Color4(0.24f,0.10f,0.08f), Color4(1.00f,0.82f,0.20f), SkinVfxStyle::SolarFire,      0.94f },
            { "Dragonbone Titan Maul",      "Carved from elder wyrm skulls wreathed in scarlet flame.",          ItemRarity::Legendary, 1460, Color4(0.90f,0.84f,0.72f), Color4(0.85f,0.16f,0.16f), Color4(1.00f,0.48f,0.18f), SkinVfxStyle::BloodDragon,    0.96f },
            { "Starsteel Astral Greataxe",  "Meteoric cobalt axe encircled by rotating celestial gyro-rings.", ItemRarity::Legendary, 1620, Color4(0.38f,0.52f,0.98f), Color4(0.96f,0.82f,0.32f), Color4(0.62f,0.96f,1.00f), SkinVfxStyle::AstralPrism,    0.98f },
            { "Phoenix Sunburst Greataxe",  "Solar-winged battleaxe scattering blazing golden sparks.",          ItemRarity::Legendary, 1780, Color4(1.00f,0.58f,0.16f), Color4(0.98f,0.88f,0.34f), Color4(1.00f,0.96f,0.64f), SkinVfxStyle::SolarFire,      1.02f },
            { "Abyssal Gravity Pulverizer", "Singularity maul compressing void shards around a dark core.",     ItemRarity::Mythic,    2120, Color4(0.18f,0.10f,0.30f), Color4(0.88f,0.24f,0.52f), Color4(0.80f,0.48f,1.00f), SkinVfxStyle::ShadowVoid,     1.18f },
            { "Seraphic Judgment Gavel",    "Heaven-blessed marble and diamond hammer radiating twin halos.",    ItemRarity::Mythic,    2340, Color4(0.96f,0.97f,1.00f), Color4(1.00f,0.84f,0.26f), Color4(0.45f,0.94f,1.00f), SkinVfxStyle::HolyRadiant,    1.22f },
            { "Eternal Ragnarok Breaker",   "Mythic prism worldbreaker crowned with rotating cosmic runes.",    ItemRarity::Mythic,    2600, Color4(0.96f,0.88f,0.68f), Color4(0.45f,0.88f,1.00f), Color4(1.00f,0.65f,0.95f), SkinVfxStyle::AstralPrism,    1.28f }
        
        };
        addWeaponGroup(WeaponGroup::Hammer, kGrpHammer);
        static const WeaponSeed kGrpPolearm[20] = {
            { "Garrison Ashwood Lance",     "Tournament ash lance tipped with tempered Citadel steel.",          ItemRarity::Common,    0,    Color4(0.82f,0.85f,0.90f), Color4(0.46f,0.28f,0.14f), Color4(0.18f,0.38f,0.72f), SkinVfxStyle::Clean,          0.00f },
            { "Silver Crest Pike",          "Gleaming silver pike flying an azure royal silk pennant.",          ItemRarity::Common,    150,  Color4(0.92f,0.95f,0.99f), Color4(0.24f,0.48f,0.88f), Color4(0.96f,0.80f,0.28f), SkinVfxStyle::Clean,          0.18f },
            { "Bronze Winged Halberd",      "Sun-bronze poleaxe balanced for sweeping cavalry strikes.",         ItemRarity::Common,    190,  Color4(0.86f,0.64f,0.28f), Color4(0.36f,0.22f,0.12f), Color4(0.98f,0.82f,0.32f), SkinVfxStyle::SolarFire,      0.22f },
            { "Azure Skywind Spear",        "Featherweight sky-steel spear trailing cool breeze rings.",        ItemRarity::Rare,      300,  Color4(0.42f,0.84f,1.00f), Color4(0.90f,0.94f,0.98f), Color4(0.68f,0.96f,1.00f), SkinVfxStyle::StormLightning, 0.40f },
            { "Embertip Dragon Pike",       "Cinder-forged lance head spitting blazing golden sparks.",           ItemRarity::Rare,      350,  Color4(0.98f,0.52f,0.14f), Color4(0.32f,0.14f,0.10f), Color4(1.00f,0.86f,0.26f), SkinVfxStyle::SolarFire,      0.44f },
            { "Emerald Ranger Partisan",    "Heartwood partisan crowned with glowing forest crystals.",          ItemRarity::Rare,      400,  Color4(0.26f,0.76f,0.42f), Color4(0.55f,0.38f,0.18f), Color4(0.48f,1.00f,0.64f), SkinVfxStyle::EmeraldNature,  0.44f },
            { "Arctic Icicle Harpoon",      "Sculpted eternal-ice lance surrounded by floating rime shards.",    ItemRarity::Rare,      450,  Color4(0.52f,0.92f,1.00f), Color4(0.20f,0.45f,0.78f), Color4(0.90f,1.00f,1.00f), SkinVfxStyle::GlacialFrost,   0.48f },
            { "Midnight Raven Glaive",      "Shadow-feathered crescent glaive etched with dusk runes.",          ItemRarity::Rare,      500,  Color4(0.20f,0.18f,0.28f), Color4(0.60f,0.30f,0.92f), Color4(0.84f,0.55f,1.00f), SkinVfxStyle::ShadowVoid,     0.50f },
            { "Stormforge Lightning Lance", "High-voltage spire crackling with living thunder arcs.",           ItemRarity::Epic,      670,  Color4(0.34f,0.72f,1.00f), Color4(0.98f,0.84f,0.28f), Color4(0.75f,0.98f,1.00f), SkinVfxStyle::StormLightning, 0.72f },
            { "Imperial Ruby Trident",      "Three-tined royal sea-king trident burning with crimson gems.",     ItemRarity::Epic,      750,  Color4(0.94f,0.22f,0.28f), Color4(0.98f,0.82f,0.24f), Color4(1.00f,0.52f,0.42f), SkinVfxStyle::BloodDragon,    0.74f },
            { "Voidpiercer Rift Spear",     "Black-amethyst lance distorting space inside dark aura rings.",     ItemRarity::Epic,      820,  Color4(0.26f,0.12f,0.42f), Color4(0.76f,0.32f,1.00f), Color4(0.92f,0.60f,1.00f), SkinVfxStyle::ShadowVoid,     0.76f },
            { "Golden Sunbeam Naginata",    "Curved temple blade blazing with holy sunlight motes.",             ItemRarity::Epic,      880,  Color4(1.00f,0.86f,0.26f), Color4(0.95f,0.96f,1.00f), Color4(1.00f,0.95f,0.62f), SkinVfxStyle::HolyRadiant,    0.78f },
            { "Jade Crescent Guandao",      "Celestial eastern crescent blade trailed by jade spirit wisps.",    ItemRarity::Epic,      940,  Color4(0.20f,0.84f,0.68f), Color4(0.98f,0.84f,0.32f), Color4(0.55f,1.00f,0.85f), SkinVfxStyle::EmeraldNature,  0.78f },
            { "Dragonspine Crimson Halberd","Serrated draconic poleaxe spiraling in scarlet flame ribbons.",     ItemRarity::Legendary, 1300, Color4(0.94f,0.18f,0.16f), Color4(0.98f,0.78f,0.22f), Color4(1.00f,0.45f,0.22f), SkinVfxStyle::BloodDragon,    0.94f },
            { "Valkyrie Heavenward Lance",  "Winged angelic spire encircled by pure golden halos.",             ItemRarity::Legendary, 1480, Color4(0.96f,0.98f,1.00f), Color4(0.98f,0.84f,0.28f), Color4(0.45f,0.92f,1.00f), SkinVfxStyle::HolyRadiant,    0.96f },
            { "Phoenix Feather Spear",      "Flame-plumed war spear shedding radiant ember feathers.",           ItemRarity::Legendary, 1640, Color4(1.00f,0.44f,0.12f), Color4(1.00f,0.88f,0.30f), Color4(1.00f,0.95f,0.62f), SkinVfxStyle::SolarFire,      0.98f },
            { "Astral Comet Javelin",       "Starforged comet lance trailed by iridescent orbital rings.",       ItemRarity::Legendary, 1800, Color4(0.42f,0.58f,1.00f), Color4(0.88f,0.70f,1.00f), Color4(0.52f,0.98f,1.00f), SkinVfxStyle::AstralPrism,    1.02f },
            { "Abyssal Nightmare Impale",   "Dread vampire lance crowned with floating crimson rift halos.",     ItemRarity::Mythic,    2140, Color4(0.24f,0.08f,0.28f), Color4(0.96f,0.18f,0.36f), Color4(0.98f,0.48f,0.88f), SkinVfxStyle::BloodDragon,    1.18f },
            { "Chronos Horizon Longinus",   "Twin-helix sacred spear bending time with crystal clock rings.",    ItemRarity::Mythic,    2360, Color4(0.62f,0.92f,1.00f), Color4(0.98f,0.84f,0.32f), Color4(0.92f,0.98f,1.00f), SkinVfxStyle::AstralPrism,    1.22f },
            { "Celestial Aether Gungnir",   "Mythic skyfather spear beaming rainbow constellation light.",       ItemRarity::Mythic,    2600, Color4(1.00f,0.96f,0.86f), Color4(0.98f,0.82f,0.26f), Color4(0.48f,1.00f,0.92f), SkinVfxStyle::AstralPrism,    1.28f }
        
        };
        addWeaponGroup(WeaponGroup::Polearm, kGrpPolearm);
        static const WeaponSeed kGrpBow[20] = {
            { "Garrison Yew Recurve",       "Seasoned English yew warbow with reinforced horn nocks.",         ItemRarity::Common,    0,    Color4(0.48f,0.30f,0.15f), Color4(0.82f,0.84f,0.88f), Color4(0.94f,0.78f,0.28f), SkinVfxStyle::Clean,          0.00f },
            { "Steelstring Oak Arbalest",   "Heavy steel-prod repeating crossbow built for fortress walls.",     ItemRarity::Common,    150,  Color4(0.68f,0.72f,0.78f), Color4(0.42f,0.26f,0.14f), Color4(0.96f,0.78f,0.24f), SkinVfxStyle::Clean,          0.18f },
            { "Brasslock Royal Carbine",    "Gilded repeating windlass frame with sapphire sight crystal.",      ItemRarity::Common,    190,  Color4(0.88f,0.72f,0.28f), Color4(0.32f,0.20f,0.12f), Color4(0.42f,0.88f,1.00f), SkinVfxStyle::StormLightning, 0.24f },
            { "Elven Whisperwind Longbow",  "Emerald-veined reflex bow humming with woodland magic.",            ItemRarity::Rare,      290,  Color4(0.24f,0.72f,0.38f), Color4(0.85f,0.72f,0.28f), Color4(0.48f,1.00f,0.62f), SkinVfxStyle::EmeraldNature,  0.40f },
            { "Sunblaze Firebolt Bow",      "Amber flame limbs that ignite every nocked war-arrow.",             ItemRarity::Rare,      340,  Color4(0.98f,0.54f,0.14f), Color4(0.55f,0.18f,0.08f), Color4(1.00f,0.90f,0.30f), SkinVfxStyle::SolarFire,      0.44f },
            { "Frosted Glacier Recurve",    "Crystalline blue limbs shedding chilled frost motes.",              ItemRarity::Rare,      390,  Color4(0.48f,0.88f,1.00f), Color4(0.22f,0.48f,0.78f), Color4(0.88f,1.00f,1.00f), SkinVfxStyle::GlacialFrost,   0.46f },
            { "Crimson Bloodhunter Bow",    "Vampire-bane silvered recurve trimmed with ruby fletching.",        ItemRarity::Rare,      440,  Color4(0.86f,0.18f,0.24f), Color4(0.22f,0.14f,0.16f), Color4(1.00f,0.48f,0.42f), SkinVfxStyle::BloodDragon,    0.46f },
            { "Shadowbark Sniper Xbow",     "Obsidian nightstalker bow strung with glowing violet sinew.",       ItemRarity::Rare,      490,  Color4(0.20f,0.16f,0.28f), Color4(0.62f,0.28f,0.92f), Color4(0.85f,0.54f,1.00f), SkinVfxStyle::ShadowVoid,     0.48f },
            { "Tempest Voltstorm Bow",      "Storm-charged limbs firing arcing blue lightning bolts.",           ItemRarity::Epic,      660,  Color4(0.32f,0.68f,1.00f), Color4(0.96f,0.84f,0.28f), Color4(0.72f,0.98f,1.00f), SkinVfxStyle::StormLightning, 0.72f },
            { "Jade Phoenix Repeating Bow", "Daoist spirit-jade recurve framed by swirling azure-green aura.",    ItemRarity::Epic,      740,  Color4(0.22f,0.84f,0.68f), Color4(0.98f,0.84f,0.30f), Color4(0.58f,1.00f,0.86f), SkinVfxStyle::EmeraldNature,  0.74f },
            { "Runic Aether Fusil",         "Arcane crystal-core repeating carbine with levitating sights.",     ItemRarity::Epic,      820,  Color4(0.38f,0.54f,0.92f), Color4(0.96f,0.78f,0.26f), Color4(0.52f,0.96f,1.00f), SkinVfxStyle::StormLightning, 0.76f },
            { "Venomfang Jungle Arbalest",  "Viper-horned crossbow dripping radiant emerald alchemical venom.",   ItemRarity::Epic,      880,  Color4(0.30f,0.86f,0.28f), Color4(0.18f,0.24f,0.16f), Color4(0.68f,1.00f,0.32f), SkinVfxStyle::EmeraldNature,  0.76f },
            { "Gilded Eagle Greatbow",      "Imperial golden wings form the upper and lower bow limbs.",        ItemRarity::Epic,      940,  Color4(1.00f,0.84f,0.24f), Color4(0.92f,0.94f,0.98f), Color4(1.00f,0.96f,0.56f), SkinVfxStyle::HolyRadiant,    0.78f },
            { "Starfall Astral Starbow",    "Drawn string forms a blazing comet-constellation arc.",             ItemRarity::Legendary, 1280, Color4(0.45f,0.62f,1.00f), Color4(0.96f,0.84f,0.34f), Color4(0.62f,0.96f,1.00f), SkinVfxStyle::AstralPrism,    0.95f },
            { "Dragonbreath Siege Arbalest","Twin wyrm-jaw limbs spewing burning crimson ember trails.",         ItemRarity::Legendary, 1460, Color4(0.94f,0.20f,0.16f), Color4(0.32f,0.10f,0.10f), Color4(1.00f,0.52f,0.20f), SkinVfxStyle::BloodDragon,    0.96f },
            { "Abyssal Voidstalker Bow",    "Nether-rift warbow firing shadowy void-crystal arrows.",            ItemRarity::Legendary, 1620, Color4(0.24f,0.12f,0.38f), Color4(0.82f,0.32f,1.00f), Color4(0.92f,0.58f,1.00f), SkinVfxStyle::ShadowVoid,     0.98f },
            { "Holy Radiance Seraphbow",    "Twin ivory angel wings crowned with halo rings.",                   ItemRarity::Legendary, 1780, Color4(0.96f,0.98f,1.00f), Color4(1.00f,0.84f,0.26f), Color4(0.48f,0.94f,1.00f), SkinVfxStyle::HolyRadiant,    1.02f },
            { "Eclipse Twinblade Longbow",  "Dark-moon & solar-flare dual crescent limbs in endless eclipse.",   ItemRarity::Mythic,    2120, Color4(0.28f,0.12f,0.34f), Color4(1.00f,0.68f,0.18f), Color4(0.92f,0.48f,1.00f), SkinVfxStyle::BloodDragon,    1.18f },
            { "Chronos Constellation Bow",  "Clockwork astral rings orbiting a crystalline bow riser.",          ItemRarity::Mythic,    2340, Color4(0.58f,0.90f,1.00f), Color4(0.98f,0.84f,0.32f), Color4(0.88f,0.98f,1.00f), SkinVfxStyle::AstralPrism,    1.22f },
            { "Celestial Sovereign Artemis","Divine moon-and-sun prismatic greatbow of starlight radiance.",     ItemRarity::Mythic,    2600, Color4(1.00f,0.96f,0.84f), Color4(0.98f,0.82f,0.28f), Color4(0.46f,1.00f,0.92f), SkinVfxStyle::AstralPrism,    1.28f }
        
        };
        addWeaponGroup(WeaponGroup::Bow, kGrpBow);
        static const WeaponSeed kGrpStaff[20] = {
            { "Novice Oak Focus Staff",     "Carved hardwood focus mounting a clear arcane quartz.",            ItemRarity::Common,    0,    Color4(0.48f,0.88f,1.00f), Color4(0.40f,0.25f,0.12f), Color4(0.92f,0.76f,0.28f), SkinVfxStyle::GlacialFrost,   0.18f },
            { "Silver Cleric Crozier",      "Polished shepherd crozier topped by a radiant sanctuary orb.",      ItemRarity::Common,    140,  Color4(0.92f,0.95f,0.99f), Color4(0.98f,0.84f,0.28f), Color4(1.00f,0.96f,0.58f), SkinVfxStyle::HolyRadiant,    0.24f },
            { "Alchemist Brass Wand",       "Brass-banded condenser cradle holding glowing emerald elixir.",     ItemRarity::Common,    180,  Color4(0.32f,0.92f,0.52f), Color4(0.88f,0.72f,0.26f), Color4(0.65f,1.00f,0.68f), SkinVfxStyle::EmeraldNature,  0.26f },
            { "Glacial Spire Cryostaff",    "Triple-crystal ice spire orbited by chilled frost satellites.",     ItemRarity::Rare,      300,  Color4(0.45f,0.90f,1.00f), Color4(0.20f,0.48f,0.85f), Color4(0.90f,1.00f,1.00f), SkinVfxStyle::GlacialFrost,   0.46f },
            { "Pyre Ember Censer",          "Ornate bronze brazier staff dancing with solar fire flames.",       ItemRarity::Rare,      350,  Color4(1.00f,0.52f,0.12f), Color4(0.42f,0.18f,0.10f), Color4(1.00f,0.90f,0.28f), SkinVfxStyle::SolarFire,      0.48f },
            { "Verdant Druid Bough",        "Living twisted elderwood topped by a blooming jade lotus.",         ItemRarity::Rare,      400,  Color4(0.28f,0.82f,0.46f), Color4(0.44f,0.28f,0.14f), Color4(0.55f,1.00f,0.68f), SkinVfxStyle::EmeraldNature,  0.46f },
            { "Sapphire Tidal Scepter",     "Deep-ocean pearl cradled in wave-carved cobalt prongs.",            ItemRarity::Rare,      440,  Color4(0.28f,0.66f,1.00f), Color4(0.92f,0.95f,1.00f), Color4(0.55f,0.96f,1.00f), SkinVfxStyle::StormLightning, 0.48f },
            { "Duskwood Bat Totem",         "Nocturnal twilight rod crowned by a pulsing amethyst crystal.",     ItemRarity::Rare,      490,  Color4(0.62f,0.28f,0.94f), Color4(0.20f,0.16f,0.26f), Color4(0.86f,0.56f,1.00f), SkinVfxStyle::ShadowVoid,     0.50f },
            { "Tempest Stormcaller Rod",    "Copper-winged lightning spire shooting blue storm arcs.",           ItemRarity::Epic,      660,  Color4(0.42f,0.86f,1.00f), Color4(0.98f,0.82f,0.26f), Color4(0.80f,1.00f,1.00f), SkinVfxStyle::StormLightning, 0.74f },
            { "Chrono Hourglass Astrolabe", "Twin brass gyro-rings orbiting an astral time crystal.",            ItemRarity::Epic,      740,  Color4(0.58f,0.74f,1.00f), Color4(0.98f,0.84f,0.28f), Color4(0.75f,0.96f,1.00f), SkinVfxStyle::AstralPrism,    0.78f },
            { "Amethyst Void Conduit",      "Fractured obsidian prongs suspending a swirling void core.",       ItemRarity::Epic,      820,  Color4(0.76f,0.32f,1.00f), Color4(0.22f,0.12f,0.34f), Color4(0.94f,0.62f,1.00f), SkinVfxStyle::ShadowVoid,     0.78f },
            { "Jade Lotus Daoist Staff",    "Taiji-crowned spirit staff emitting tranquil jade rings.",          ItemRarity::Epic,      880,  Color4(0.26f,0.92f,0.72f), Color4(0.98f,0.86f,0.30f), Color4(0.62f,1.00f,0.88f), SkinVfxStyle::EmeraldNature,  0.80f },
            { "Plague Alchemy Bellstaff",   "Twin swinging reagent vials pulsing with emerald bio-luminescence.", ItemRarity::Epic,      920,  Color4(0.36f,0.94f,0.34f), Color4(0.28f,0.22f,0.16f), Color4(0.78f,1.00f,0.36f), SkinVfxStyle::EmeraldNature,  0.76f },
            { "Sunburst Zenith Obelisk",    "Blazing solar crown radiating warm golden flare halos.",            ItemRarity::Legendary, 1280, Color4(1.00f,0.74f,0.18f), Color4(0.98f,0.88f,0.32f), Color4(1.00f,0.98f,0.65f), SkinVfxStyle::SolarFire,      0.96f },
            { "Archangel Luminous Rod",     "Ivory-and-gold twin wing crozier haloed in heavenly light.",       ItemRarity::Legendary, 1480, Color4(0.98f,0.98f,1.00f), Color4(1.00f,0.84f,0.26f), Color4(0.48f,0.94f,1.00f), SkinVfxStyle::HolyRadiant,    0.98f },
            { "Crimson Bloodmoon Scepter",  "Floating ruby moon cradled by golden dragon horns.",                ItemRarity::Legendary, 1640, Color4(0.96f,0.16f,0.22f), Color4(0.98f,0.78f,0.24f), Color4(1.00f,0.44f,0.26f), SkinVfxStyle::BloodDragon,    1.00f },
            { "Starfire Meteor Caduceus",   "Spiral gold serpents circling a white-hot starfire nucleus.",      ItemRarity::Legendary, 1800, Color4(1.00f,0.62f,0.24f), Color4(0.48f,0.30f,0.88f), Color4(1.00f,0.94f,0.52f), SkinVfxStyle::AstralPrism,    1.04f },
            { "Abyssal Singularity Staff",  "Dark event-horizon orb ringed by purple antimatter shards.",       ItemRarity::Mythic,    2140, Color4(0.26f,0.10f,0.40f), Color4(0.95f,0.24f,0.55f), Color4(0.86f,0.52f,1.00f), SkinVfxStyle::ShadowVoid,     1.20f },
            { "Astral Eternity Orrery",     "Rotating golden planetary rings orbiting a cosmic crystal sun.",    ItemRarity::Mythic,    2360, Color4(0.55f,0.90f,1.00f), Color4(1.00f,0.84f,0.28f), Color4(0.92f,0.98f,1.00f), SkinVfxStyle::AstralPrism,    1.24f },
            { "Celestial Genesis Trinity",  "Three orbiting prism crystals suspended above a diamond sceptre.",  ItemRarity::Mythic,    2600, Color4(1.00f,0.97f,0.88f), Color4(0.98f,0.82f,0.26f), Color4(0.45f,1.00f,0.92f), SkinVfxStyle::AstralPrism,    1.30f }
        
        };
        addWeaponGroup(WeaponGroup::Staff, kGrpStaff);
        static const WeaponSeed kGrpShield[20] = {
            { "Garrison Steel Heater",      "Standard curved steel heater shield with royal navy field.",       ItemRarity::Common,    0,    Color4(0.14f,0.34f,0.68f), Color4(0.82f,0.85f,0.90f), Color4(0.96f,0.80f,0.24f), SkinVfxStyle::Clean,          0.00f },
            { "Royal Navy Lion Shield",     "Gilded Citadel emblem riveted onto reinforced marine plate.",       ItemRarity::Common,    140,  Color4(0.12f,0.28f,0.58f), Color4(0.98f,0.84f,0.26f), Color4(0.92f,0.95f,0.98f), SkinVfxStyle::Clean,          0.18f },
            { "Ironclad Studded Buckler",   "Heavy riveted siege bulwark brushed with gunmetal steel.",          ItemRarity::Common,    180,  Color4(0.36f,0.39f,0.44f), Color4(0.75f,0.78f,0.84f), Color4(0.92f,0.72f,0.24f), SkinVfxStyle::Clean,          0.18f },
            { "Oakheart Ranger Kite",       "Living ironwood kite shield glowing with emerald forest runes.",    ItemRarity::Rare,      290,  Color4(0.20f,0.48f,0.24f), Color4(0.55f,0.38f,0.18f), Color4(0.45f,1.00f,0.62f), SkinVfxStyle::EmeraldNature,  0.38f },
            { "Frostwall Glacier Pavise",   "Chilled sapphire barrier rimmed with crystalline frost spikes.",   ItemRarity::Rare,      340,  Color4(0.32f,0.72f,0.96f), Color4(0.86f,0.96f,1.00f), Color4(0.58f,0.96f,1.00f), SkinVfxStyle::GlacialFrost,   0.44f },
            { "Suncrest Amber Bulwark",     "Flame-etched solar shield blazing with golden crest rays.",         ItemRarity::Rare,      400,  Color4(0.88f,0.34f,0.10f), Color4(0.98f,0.82f,0.24f), Color4(1.00f,0.92f,0.42f), SkinVfxStyle::SolarFire,      0.46f },
            { "Crimson Rose Aegis",         "Scarlet knight bulwark embossed with an ember-lit rose.",           ItemRarity::Rare,      440,  Color4(0.74f,0.14f,0.20f), Color4(0.96f,0.82f,0.28f), Color4(1.00f,0.45f,0.42f), SkinVfxStyle::BloodDragon,    0.46f },
            { "Obsidian Shadow Mirror",     "Volcanic mirror shield shimmering with violet nether runes.",       ItemRarity::Rare,      490,  Color4(0.16f,0.15f,0.22f), Color4(0.58f,0.28f,0.88f), Color4(0.82f,0.52f,1.00f), SkinVfxStyle::ShadowVoid,     0.48f },
            { "Runic Cyan Sanctuary Wall",  "Projected cyan ward barrier encircling an engraved tower shield.",  ItemRarity::Epic,      660,  Color4(0.18f,0.56f,0.84f), Color4(0.88f,0.94f,0.99f), Color4(0.38f,0.96f,1.00f), SkinVfxStyle::StormLightning, 0.72f },
            { "Emerald Dragonscale Ward",   "Layered green wyrm scales pulsing with serene jade vitality.",      ItemRarity::Epic,      740,  Color4(0.14f,0.56f,0.36f), Color4(0.96f,0.82f,0.26f), Color4(0.48f,1.00f,0.72f), SkinVfxStyle::EmeraldNature,  0.74f },
            { "Tempest Stormplate Shield",  "Conductive silver-blue bulwark arcing with thunder rings.",         ItemRarity::Epic,      820,  Color4(0.24f,0.48f,0.86f), Color4(0.96f,0.84f,0.30f), Color4(0.66f,0.98f,1.00f), SkinVfxStyle::StormLightning, 0.76f },
            { "Amethyst Void Bastion",      "Dark rift plates suspended inside glowing violet ward halos.",      ItemRarity::Epic,      880,  Color4(0.24f,0.12f,0.38f), Color4(0.74f,0.32f,0.98f), Color4(0.90f,0.58f,1.00f), SkinVfxStyle::ShadowVoid,     0.76f },
            { "Golden Lionheart Pavise",    "24k aurum royal tower shield crowned with a radiant sunburst.",     ItemRarity::Epic,      940,  Color4(0.98f,0.80f,0.20f), Color4(0.68f,0.14f,0.16f), Color4(1.00f,0.96f,0.58f), SkinVfxStyle::HolyRadiant,    0.80f },
            { "Dragonfire Magma Carapace",  "Cracked obsidian-and-lava dragon shield radiating rising sparks.",  ItemRarity::Legendary, 1280, Color4(0.30f,0.10f,0.08f), Color4(0.96f,0.36f,0.10f), Color4(1.00f,0.82f,0.24f), SkinVfxStyle::BloodDragon,    0.94f },
            { "Archangel Wings Greatshield","Twin carved angel wings framing a glowing sapphire cross.",         ItemRarity::Legendary, 1480, Color4(0.95f,0.97f,1.00f), Color4(1.00f,0.84f,0.26f), Color4(0.45f,0.92f,1.00f), SkinVfxStyle::HolyRadiant,    0.98f },
            { "Phoenix Dawn Mirror-Ward",   "Sun-forged shield encircled by blazing golden phoenix feathers.",   ItemRarity::Legendary, 1640, Color4(0.98f,0.46f,0.14f), Color4(1.00f,0.88f,0.30f), Color4(1.00f,0.96f,0.62f), SkinVfxStyle::SolarFire,      1.00f },
            { "Starlight Nebula Barrier",   "Translucent starfield crystal plate spun with galactic rings.",     ItemRarity::Legendary, 1800, Color4(0.32f,0.42f,0.94f), Color4(0.96f,0.84f,0.34f), Color4(0.58f,0.96f,1.00f), SkinVfxStyle::AstralPrism,    1.04f },
            { "Abyssal Dreadnought Gate",   "Fortress-sized netherite gate humming with crimson rift power.",    ItemRarity::Mythic,    2140, Color4(0.18f,0.10f,0.26f), Color4(0.94f,0.18f,0.38f), Color4(0.86f,0.46f,1.00f), SkinVfxStyle::ShadowVoid,     1.18f },
            { "Chronos Astral Forcefield",  "Golden clockwork bezel projecting rotating hard-light hexagons.",   ItemRarity::Mythic,    2360, Color4(0.48f,0.88f,1.00f), Color4(1.00f,0.84f,0.28f), Color4(0.90f,0.98f,1.00f), SkinVfxStyle::AstralPrism,    1.22f },
            { "Celestial Godhead Aegis",    "Supreme diamond-marble bastion shining with prismatic angel halos.",ItemRarity::Mythic,    2600, Color4(1.00f,0.97f,0.88f), Color4(0.98f,0.82f,0.26f), Color4(0.48f,1.00f,0.92f), SkinVfxStyle::AstralPrism,    1.28f }
        
        };
        addWeaponGroup(WeaponGroup::Shield, kGrpShield);

        struct StaticSkinSeed {
            SkinCategory cat;
            WeaponGroup wg;
            int varIdx;
            ItemRarity rarity;
            SkinVfxStyle vfx;
            float glow;
            const char* name;
            const char* desc;
            int cost;
            bool isOwned;
            bool isEquipped;
            Color4 prim;
            Color4 sec;
            Color4 acc;
        };
        static const StaticSkinSeed kStaticSkins[] = {
            { SkinCategory::Armor, WeaponGroup::Sword, 0, ItemRarity::Common,    SkinVfxStyle::Clean,       0.00f, "Standard Garrison Plate",    "Regulation steel plate with royal navy tabard.",                         0,    true,  true,  Color4(0.75f, 0.78f, 0.82f), Color4(0.12f, 0.30f, 0.62f), Color4(0.96f, 0.77f, 0.24f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 1, ItemRarity::Rare,      SkinVfxStyle::ShadowVoid,  0.45f, "Obsidian Shadow Cuirass",    "Matte-black stealth armor edged with glowing amethyst runes.",           500,  false, false, Color4(0.15f, 0.16f, 0.19f), Color4(0.28f, 0.14f, 0.35f), Color4(0.65f, 0.40f, 0.95f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 2, ItemRarity::Epic,      SkinVfxStyle::HolyRadiant, 0.72f, "Golden Sovereign Regalia",   "Heavy breastplate overlaid with 24k aurum filigree & halo trim.",        900,  false, false, Color4(1.00f, 0.82f, 0.22f), Color4(0.60f, 0.12f, 0.15f), Color4(1.00f, 0.95f, 0.50f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 3, ItemRarity::Legendary, SkinVfxStyle::BloodDragon, 0.92f, "Dragonscale Crimson Carapace","Interlocking wyrm scales wreathed in rising flame embers.",             1350, false, false, Color4(0.85f, 0.15f, 0.15f), Color4(0.28f, 0.06f, 0.06f), Color4(1.00f, 0.55f, 0.15f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 4, ItemRarity::Legendary, SkinVfxStyle::ShadowVoid,  0.96f, "Nether Dreadplate Harness",  "Forged in abyssal depths with orbiting shadow rift runes.",              1750, false, false, Color4(0.20f, 0.22f, 0.25f), Color4(0.55f, 0.15f, 0.75f), Color4(0.85f, 0.35f, 1.00f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 5, ItemRarity::Mythic,    SkinVfxStyle::AstralPrism, 1.18f, "Paladin of Light Harness",   "Gleaming ivory & silver sanctified by radiant celestial halos.",         2200, false, false, Color4(0.95f, 0.96f, 0.98f), Color4(0.18f, 0.55f, 0.85f), Color4(1.00f, 0.90f, 0.35f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 0, ItemRarity::Common,    SkinVfxStyle::Clean,         0.00f, "Aldric's Granite Bastion",  "Weathered mountain granite blocks and red cedar timber roofs.", 0,    true,  true,  Color4(0.52f, 0.53f, 0.56f), Color4(0.38f, 0.39f, 0.42f), Color4(0.85f, 0.15f, 0.15f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 1, ItemRarity::Rare,      SkinVfxStyle::ShadowVoid,    0.45f, "Obsidian Nether Citadel",   "Monolithic volcanic stones lined with dark amethyst banners.",  800,  false, false, Color4(0.18f, 0.17f, 0.22f), Color4(0.12f, 0.11f, 0.15f), Color4(0.65f, 0.20f, 0.85f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 2, ItemRarity::Epic,      SkinVfxStyle::HolyRadiant,   0.72f, "Imperial Gilded Fortress",  "Gold-embossed ramparts and royal heraldry fit for the King.",   1500, false, false, Color4(0.85f, 0.74f, 0.45f), Color4(0.68f, 0.55f, 0.25f), Color4(1.00f, 0.88f, 0.25f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 3, ItemRarity::Legendary, SkinVfxStyle::SolarFire,     0.92f, "Dragonfire Scorched Keep",  "Basalt bastions scorched by wyrm breath with glowing embers.",  1900, false, false, Color4(0.38f, 0.15f, 0.12f), Color4(0.24f, 0.08f, 0.06f), Color4(1.00f, 0.40f, 0.12f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 4, ItemRarity::Legendary, SkinVfxStyle::EmeraldNature, 0.94f, "Emerald Forest Stronghold", "Living ironwood battlements reinforced by elven quartz.",       2400, false, false, Color4(0.18f, 0.35f, 0.20f), Color4(0.12f, 0.24f, 0.14f), Color4(0.35f, 0.95f, 0.45f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 5, ItemRarity::Mythic,    SkinVfxStyle::AstralPrism,   1.18f, "Celestial Marble Citadel",  "Pure white Carrara marble with sapphire spires & astral runes.",3000, false, false, Color4(0.94f, 0.95f, 0.98f), Color4(0.78f, 0.82f, 0.88f), Color4(0.25f, 0.65f, 1.00f) },
            { SkinCategory::FlyingSquadron, WeaponGroup::Polearm, 0, ItemRarity::Rare,      SkinVfxStyle::StormLightning, 0.45f, "Sky Griffin Rider",   "Royal aerial cavalry soaring high above the battlefield. Attacks from above with aerial javelins. Immune to ground melee strikes!", 550,  false, false, Color4(0.85f, 0.75f, 0.45f), Color4(0.25f, 0.55f, 0.95f), Color4(0.96f, 0.85f, 0.30f) },
            { SkinCategory::FlyingSquadron, WeaponGroup::Polearm, 1, ItemRarity::Epic,      SkinVfxStyle::HolyRadiant,    0.72f, "Celestial Valkyrie",  "Mythic winged warrior descending from the heavens with radiant spears. Immune to ground melee strikes!",                           1100, false, false, Color4(0.95f, 0.95f, 0.98f), Color4(0.96f, 0.77f, 0.24f), Color4(0.40f, 0.80f, 1.00f) },
            { SkinCategory::FlyingSquadron, WeaponGroup::Polearm, 2, ItemRarity::Legendary, SkinVfxStyle::SolarFire,      0.92f, "Dragonhawk Raider",   "Fierce predator of the clouds raining fiery arrows from high altitude. Soars above the chaos!",                                   1800, false, false, Color4(0.95f, 0.35f, 0.15f), Color4(0.45f, 0.10f, 0.05f), Color4(1.00f, 0.80f, 0.20f) },
            { SkinCategory::SupportTroops, WeaponGroup::Staff, 0, ItemRarity::Common, SkinVfxStyle::HolyRadiant,    0.30f, "Holy Light Priest",    "Channels radiant golden rays into the most injured ally, restoring +65 HP every 1.8s.",                 220, false, false, Color4(0.95f, 0.95f, 0.98f), Color4(0.96f, 0.77f, 0.24f), Color4(1.00f, 0.90f, 0.40f) },
            { SkinCategory::SupportTroops, WeaponGroup::Staff, 1, ItemRarity::Common, SkinVfxStyle::EmeraldNature,  0.30f, "Combat Field Medic",   "Lobs restorative elixir flasks into friendly clusters, unleashing +140 HP AoE mending splash.",         240, false, false, Color4(0.92f, 0.92f, 0.94f), Color4(0.95f, 0.15f, 0.15f), Color4(0.20f, 0.95f, 0.40f) },
            { SkinCategory::SupportTroops, WeaponGroup::Hammer,2, ItemRarity::Rare,   SkinVfxStyle::StormLightning, 0.45f, "Runesmith Enchanter",  "Strikes his runic hammer, granting allies +40 Armor for 8s and repairing +60 HP to the Castle!",        320, false, false, Color4(0.38f, 0.24f, 0.14f), Color4(0.40f, 0.50f, 0.60f), Color4(0.20f, 0.90f, 1.00f) },
            { SkinCategory::SupportTroops, WeaponGroup::Staff, 3, ItemRarity::Rare,   SkinVfxStyle::SolarFire,      0.45f, "Royal War Drummer",    "Beats parade war drums in rhythm: grants nearby allies +45% Attack Damage & +35% Attack Speed!",       340, false, false, Color4(0.85f, 0.18f, 0.18f), Color4(0.96f, 0.77f, 0.24f), Color4(1.00f, 0.50f, 0.20f) },
            { SkinCategory::SupportTroops, WeaponGroup::Shield,4, ItemRarity::Epic,   SkinVfxStyle::HolyRadiant,    0.70f, "Aegis Guardian",       "Projects an impenetrable Sanctuary Dome mitigating 50% of ALL incoming damage to allies.",               480, false, false, Color4(0.85f, 0.88f, 0.92f), Color4(0.25f, 0.85f, 1.00f), Color4(0.96f, 0.77f, 0.24f) },
            { SkinCategory::SupportTroops, WeaponGroup::Staff, 5, ItemRarity::Rare,   SkinVfxStyle::EmeraldNature,  0.45f, "Grand Alchemist",      "Tosses Rejuvenation Vapor (+85 HP & cleanse) on allies, or corrosive acid vials melting armor.",       350, false, false, Color4(0.12f, 0.35f, 0.22f), Color4(0.20f, 0.85f, 0.40f), Color4(0.90f, 0.90f, 0.20f) },
            { SkinCategory::SupportTroops, WeaponGroup::Polearm,6,ItemRarity::Common, SkinVfxStyle::StormLightning, 0.30f, "March Herald",         "Raises the kingdom banner high, bestowing +50% Movement Speed and fear immunity.",                     200, false, false, Color4(0.20f, 0.35f, 0.85f), Color4(0.96f, 0.77f, 0.24f), Color4(1.00f, 1.00f, 1.00f) },
            { SkinCategory::SupportTroops, WeaponGroup::Staff, 7, ItemRarity::Epic,   SkinVfxStyle::ShadowVoid,     0.70f, "Exorcist Chaplain",    "Holy presence repels undead back with smite damage and blesses allies with +Holy Damage.",            420, false, false, Color4(0.15f, 0.12f, 0.22f), Color4(0.65f, 0.20f, 0.85f), Color4(1.00f, 0.85f, 0.30f) },
            { SkinCategory::SupportTroops, WeaponGroup::Hammer,8, ItemRarity::Rare,   SkinVfxStyle::SolarFire,      0.40f, "Quartermaster Mule",   "Hauls supply crates onto the field, dropping +150 HP ration packs and +20 CR gold satchels.",          360, false, false, Color4(0.35f, 0.24f, 0.16f), Color4(0.85f, 0.72f, 0.35f), Color4(1.00f, 0.85f, 0.20f) },
            { SkinCategory::SupportTroops, WeaponGroup::Staff, 9, ItemRarity::Rare,   SkinVfxStyle::GlacialFrost,   0.45f, "Holy Grenadier",       "Lobs Holy Water ampoules healing friendly lines for 120 HP and stunning undead for 2.5s!",             380, false, false, Color4(0.24f, 0.38f, 0.45f), Color4(0.40f, 0.85f, 1.00f), Color4(1.00f, 0.85f, 0.20f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 20, ItemRarity::Common,    SkinVfxStyle::Clean,          0.16f, "Ironcrest Guard Estoc",      "Narrow armor-piercing estoc forged for wall sentinels.",         130, false, false, Color4(0.76f,0.80f,0.86f), Color4(0.32f,0.28f,0.24f), Color4(0.88f,0.74f,0.28f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 21, ItemRarity::Common,    SkinVfxStyle::Clean,          0.20f, "Brassguard Knight Broadsword","Stout brass-hilted broadsword carried by royal squires.",        165, false, false, Color4(0.84f,0.86f,0.92f), Color4(0.88f,0.68f,0.22f), Color4(0.95f,0.80f,0.34f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 22, ItemRarity::Rare,      SkinVfxStyle::EmeraldNature,  0.42f, "Sylvan Thornbacksword",      "Leaf-veined mossblade glowing with quiet druidic sap.",          310, false, false, Color4(0.22f,0.72f,0.38f), Color4(0.48f,0.34f,0.18f), Color4(0.55f,1.00f,0.65f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 23, ItemRarity::Rare,      SkinVfxStyle::GlacialFrost,   0.46f, "Rimefrost Knight Claymore",  "Sub-zero mountain steel edged with sharp icicle barbs.",         390, false, false, Color4(0.55f,0.90f,1.00f), Color4(0.24f,0.44f,0.76f), Color4(0.92f,1.00f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 24, ItemRarity::Epic,      SkinVfxStyle::SolarFire,      0.74f, "Sunsteel Crucible Sabre",    "Incandescent ember steel singing like a temple bell.",           760, false, false, Color4(1.00f,0.60f,0.14f), Color4(0.42f,0.16f,0.10f), Color4(1.00f,0.90f,0.32f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 25, ItemRarity::Epic,      SkinVfxStyle::ShadowVoid,     0.78f, "Duskmoon Vampire Epee",      "Slender amethyst duelist blade drinking twilight rays.",         860, false, false, Color4(0.28f,0.14f,0.38f), Color4(0.88f,0.28f,0.52f), Color4(0.95f,0.60f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 26, ItemRarity::Legendary, SkinVfxStyle::HolyRadiant,    0.98f, "Seraphim Halo Claymore",     "Holy white-gold warblade circled by rotating prayer seals.",    1550, false, false, Color4(0.98f,0.96f,0.92f), Color4(1.00f,0.84f,0.26f), Color4(0.52f,0.94f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Sword, 27, ItemRarity::Mythic,    SkinVfxStyle::AstralPrism,    1.26f, "Prismatic Genesis Greatsword","Prism-faceted godblade casting shifting aurora ribbons.",       2500, false, false, Color4(0.96f,0.92f,1.00f), Color4(1.00f,0.82f,0.34f), Color4(0.42f,1.00f,0.88f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 20, ItemRarity::Common,    SkinVfxStyle::Clean,          0.16f, "Stonemason Iron Cleaver",   "Broad wedge axe built by Citadel fortification crews.",         140, false, false, Color4(0.66f,0.70f,0.76f), Color4(0.40f,0.25f,0.12f), Color4(0.88f,0.72f,0.24f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 21, ItemRarity::Common,    SkinVfxStyle::Clean,          0.20f, "Copperhead Gatebreaker",    "Heavy spiked siege maul clad in riveted bronze plates.",        175, false, false, Color4(0.78f,0.52f,0.24f), Color4(0.32f,0.22f,0.16f), Color4(0.96f,0.78f,0.30f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 22, ItemRarity::Rare,      SkinVfxStyle::StormLightning, 0.44f, "Cobalt Dynamo Maul",        "Charged azure coils snap with static sparks on swing.",         340, false, false, Color4(0.28f,0.62f,0.98f), Color4(0.86f,0.90f,0.96f), Color4(0.58f,0.96f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 23, ItemRarity::Rare,      SkinVfxStyle::BloodDragon,    0.48f, "Crimson Butcher Labrys",    "Twin crescent heads lacquered in dried wyrmscale crimson.",     420, false, false, Color4(0.86f,0.18f,0.20f), Color4(0.26f,0.14f,0.14f), Color4(1.00f,0.44f,0.26f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 24, ItemRarity::Epic,      SkinVfxStyle::GlacialFrost,   0.74f, "Permafrost Mammoth Crush",  "Titanic glacier block bound in rune-carved platinum straps.",   780, false, false, Color4(0.46f,0.88f,1.00f), Color4(0.88f,0.96f,1.00f), Color4(0.65f,0.98f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 25, ItemRarity::Epic,      SkinVfxStyle::SolarFire,      0.78f, "Vulcan Crucible Pickaxe",   "White-hot volcanic core dripping molten gold droplets.",        890, false, false, Color4(0.30f,0.14f,0.10f), Color4(1.00f,0.50f,0.12f), Color4(1.00f,0.88f,0.28f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 26, ItemRarity::Legendary, SkinVfxStyle::AstralPrism,    0.98f, "Meteorite Planet Smasher",  "Orbiting star-iron shards circling a cracked asteroid head.",   1580, false, false, Color4(0.38f,0.46f,0.94f), Color4(0.98f,0.82f,0.30f), Color4(0.58f,0.96f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Hammer, 27, ItemRarity::Mythic,    SkinVfxStyle::BloodDragon,    1.24f, "Primordial Titan Worldaxe", "Cataclysmic nether-wyrm greataxe trailing bloodfire halos.",    2480, false, false, Color4(0.24f,0.08f,0.14f), Color4(0.98f,0.20f,0.28f), Color4(1.00f,0.72f,0.24f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 20, ItemRarity::Common,    SkinVfxStyle::Clean,          0.16f, "Outpost Watchman Billhook",  "Hooks and shears cavalry armor along northern palisades.",      140, false, false, Color4(0.76f,0.80f,0.85f), Color4(0.44f,0.28f,0.14f), Color4(0.24f,0.48f,0.82f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 21, ItemRarity::Common,    SkinVfxStyle::Clean,          0.20f, "Vanguard Bronze Glaive",     "Weighted parade glaive etched with garrison honors.",           175, false, false, Color4(0.88f,0.68f,0.28f), Color4(0.38f,0.22f,0.12f), Color4(0.98f,0.84f,0.34f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 22, ItemRarity::Rare,      SkinVfxStyle::SolarFire,      0.44f, "Firebrand Jousting Lance",   "Spiraling copper-flame pennon blazing down cavalry lanes.",     350, false, false, Color4(0.98f,0.52f,0.14f), Color4(0.82f,0.22f,0.10f), Color4(1.00f,0.88f,0.30f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 23, ItemRarity::Rare,      SkinVfxStyle::EmeraldNature,  0.46f, "Thornwood Warden Trident",   "Living briar-trident sprouting luminescent jade leaves.",       420, false, false, Color4(0.22f,0.76f,0.44f), Color4(0.50f,0.34f,0.16f), Color4(0.52f,1.00f,0.68f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 24, ItemRarity::Epic,      SkinVfxStyle::GlacialFrost,   0.74f, "Boreal Blizzard Halberd",    "Floating crystal crescent blade rimmed in frozen rime.",        790, false, false, Color4(0.48f,0.90f,1.00f), Color4(0.20f,0.48f,0.84f), Color4(0.92f,1.00f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 25, ItemRarity::Epic,      SkinVfxStyle::HolyRadiant,    0.78f, "Templar Sunlance",           "Sanctified alabaster lance shining with cathedral light.",      890, false, false, Color4(0.96f,0.96f,1.00f), Color4(0.98f,0.82f,0.24f), Color4(1.00f,0.94f,0.58f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 26, ItemRarity::Legendary, SkinVfxStyle::ShadowVoid,     0.98f, "Eclipse Reaver Scythe",      "Moon-curved shadow polearm surrounded by dark gravity rings.",  1600, false, false, Color4(0.22f,0.10f,0.36f), Color4(0.84f,0.26f,0.96f), Color4(0.96f,0.52f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Polearm, 27, ItemRarity::Mythic,    SkinVfxStyle::StormLightning, 1.24f, "Tempest God Thunderpike",    "Sky-splitting lightning lance framed by orbiting thunder halos.",2500, false, false, Color4(0.36f,0.82f,1.00f), Color4(1.00f,0.86f,0.28f), Color4(0.86f,1.00f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 20, ItemRarity::Common,    SkinVfxStyle::Clean,          0.16f, "Scout Elmwood Shortbow",      "Nimble laminated elm bow built for quick rampart volleys.",     135, false, false, Color4(0.56f,0.36f,0.18f), Color4(0.78f,0.82f,0.88f), Color4(0.92f,0.76f,0.28f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 21, ItemRarity::Common,    SkinVfxStyle::Clean,          0.20f, "Bastion Steel Windlass",      "Heavy cranked wall crossbow painted in Citadel slate-blue.",    175, false, false, Color4(0.38f,0.50f,0.68f), Color4(0.78f,0.82f,0.88f), Color4(0.98f,0.82f,0.28f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 22, ItemRarity::Rare,      SkinVfxStyle::StormLightning, 0.44f, "Galewind Zephyr Recurve",     "Silvered wind-limbs humming with fast aero-streamlined draw.",  340, false, false, Color4(0.45f,0.88f,1.00f), Color4(0.90f,0.94f,0.98f), Color4(0.70f,1.00f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 23, ItemRarity::Rare,      SkinVfxStyle::BloodDragon,    0.48f, "Vampirebane Silver Xbow",     "Blessed silver rail engraved with crimson ward insignias.",     420, false, false, Color4(0.92f,0.95f,1.00f), Color4(0.84f,0.16f,0.22f), Color4(1.00f,0.48f,0.36f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 24, ItemRarity::Epic,      SkinVfxStyle::SolarFire,      0.74f, "Phoenix Ember Greatbow",      "Cinder-carved riser firing blazing twin flame arrows.",         780, false, false, Color4(1.00f,0.48f,0.12f), Color4(0.98f,0.82f,0.24f), Color4(1.00f,0.94f,0.48f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 25, ItemRarity::Epic,      SkinVfxStyle::ShadowVoid,     0.78f, "Nightveil Assassin Marksman", "Compact matte-black repeater trailed by twilight shadow arcs.", 880, false, false, Color4(0.18f,0.14f,0.28f), Color4(0.68f,0.28f,0.96f), Color4(0.90f,0.58f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 26, ItemRarity::Legendary, SkinVfxStyle::EmeraldNature,  0.96f, "Yggdrasil Worldroot Bow",     "Antler-shaped living goldwood firing glowing jade beams.",      1560, false, false, Color4(0.24f,0.82f,0.48f), Color4(0.98f,0.84f,0.28f), Color4(0.62f,1.00f,0.74f) },
            { SkinCategory::Weapon, WeaponGroup::Bow, 27, ItemRarity::Mythic,    SkinVfxStyle::HolyRadiant,    1.24f, "Apollo Solar Chariot Bow",    "Sun-halo twin wings projecting pure golden hardlight string.",  2480, false, false, Color4(1.00f,0.95f,0.82f), Color4(1.00f,0.80f,0.22f), Color4(0.48f,0.94f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 20, ItemRarity::Common,    SkinVfxStyle::Clean,          0.18f, "Chapel Lantern Censer",      "Swinging brass censer casting warm candlelit sanctuary glow.",  135, false, false, Color4(0.92f,0.74f,0.26f), Color4(0.45f,0.28f,0.14f), Color4(1.00f,0.88f,0.44f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 21, ItemRarity::Common,    SkinVfxStyle::GlacialFrost,   0.24f, "Winterborne Quartz Wand",    "Clear alpine crystal wand frosted with pale blue rime.",        175, false, false, Color4(0.58f,0.90f,1.00f), Color4(0.36f,0.48f,0.68f), Color4(0.90f,0.98f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 22, ItemRarity::Rare,      SkinVfxStyle::SolarFire,      0.46f, "Emberheart Flare Rod",       "Ignited fire-opal jewel framed inside wrought iron flames.",    350, false, false, Color4(1.00f,0.46f,0.14f), Color4(0.34f,0.16f,0.12f), Color4(1.00f,0.88f,0.28f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 23, ItemRarity::Rare,      SkinVfxStyle::BloodDragon,    0.48f, "Ruby Chalice Scepter",       "Crimson chalice staff crowned by floating ruby teardrops.",      430, false, false, Color4(0.92f,0.16f,0.24f), Color4(0.96f,0.78f,0.24f), Color4(1.00f,0.48f,0.48f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 24, ItemRarity::Epic,      SkinVfxStyle::HolyRadiant,    0.76f, "Cathedral Bell Crozier",     "Toll-blessed gold crozier resonating with angelic wave rings.", 800, false, false, Color4(0.98f,0.96f,0.92f), Color4(0.98f,0.82f,0.24f), Color4(0.45f,0.92f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 25, ItemRarity::Epic,      SkinVfxStyle::AstralPrism,    0.80f, "Nebula Compass Astrolabe",   "Celestial star-compass spinning indigo and silver meridians.",  900, false, false, Color4(0.38f,0.46f,0.96f), Color4(0.92f,0.94f,0.99f), Color4(0.68f,0.92f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 26, ItemRarity::Legendary, SkinVfxStyle::GlacialFrost,   0.98f, "Absolute Zero Borealis Rod", "Aurora-crowned eternal crystal spire radiating frost halos.",  1590, false, false, Color4(0.48f,0.94f,1.00f), Color4(0.28f,0.68f,0.92f), Color4(0.88f,1.00f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Staff, 27, ItemRarity::Mythic,    SkinVfxStyle::SolarFire,      1.26f, "Primordial Phoenix Totem",   "Blazing immortal firebird silhouette encircling a sun nucleus.",2500, false, false, Color4(1.00f,0.52f,0.12f), Color4(1.00f,0.88f,0.28f), Color4(1.00f,0.98f,0.68f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 20, ItemRarity::Common,    SkinVfxStyle::Clean,          0.16f, "Oakplank Siege Targ",        "Steel-rimmed seasoned oak buckler built for bridge defense.",   135, false, false, Color4(0.48f,0.32f,0.16f), Color4(0.76f,0.80f,0.86f), Color4(0.92f,0.74f,0.24f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 21, ItemRarity::Common,    SkinVfxStyle::Clean,          0.20f, "Brasscrest Parade Kite",     "Polished brass-trimmed knight shield bearing Citadel lions.",  175, false, false, Color4(0.20f,0.42f,0.72f), Color4(0.96f,0.80f,0.24f), Color4(0.95f,0.97f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 22, ItemRarity::Rare,      SkinVfxStyle::SolarFire,      0.44f, "Flameforge Ember Buckler",   "Forged bronze core venting steady golden cinder sparks.",       350, false, false, Color4(0.92f,0.42f,0.12f), Color4(0.28f,0.14f,0.12f), Color4(1.00f,0.86f,0.28f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 23, ItemRarity::Rare,      SkinVfxStyle::ShadowVoid,     0.48f, "Duskstone Rune Aegis",       "Faceted slate barrier inlaid with luminescent violet sigils.",  430, false, false, Color4(0.20f,0.18f,0.28f), Color4(0.62f,0.28f,0.92f), Color4(0.86f,0.56f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 24, ItemRarity::Epic,      SkinVfxStyle::GlacialFrost,   0.76f, "Crystal Glaciate Bastion",   "Faceted diamond ice shield refracting arctic frost rays.",     800, false, false, Color4(0.46f,0.88f,1.00f), Color4(0.88f,0.96f,1.00f), Color4(0.74f,1.00f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 25, ItemRarity::Epic,      SkinVfxStyle::BloodDragon,    0.78f, "Wyrmjaw Crimson Pavise",     "Horned crimson scale wall roaring with furnace heat.",          900, false, false, Color4(0.86f,0.16f,0.18f), Color4(0.96f,0.74f,0.22f), Color4(1.00f,0.42f,0.22f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 26, ItemRarity::Legendary, SkinVfxStyle::StormLightning, 0.98f, "Tesla Arc Barrier Gate",     "Double-coil azure force shield crackling with lightning arcs.", 1600, false, false, Color4(0.32f,0.76f,1.00f), Color4(0.96f,0.84f,0.28f), Color4(0.80f,1.00f,1.00f) },
            { SkinCategory::Weapon, WeaponGroup::Shield, 27, ItemRarity::Mythic,    SkinVfxStyle::HolyRadiant,    1.26f, "Eternal Seraphim Sanctuary", "Radiant pearl-and-gold fortress gate crowned by angel halos.",  2520, false, false, Color4(0.98f,0.98f,1.00f), Color4(1.00f,0.84f,0.24f), Color4(0.48f,0.96f,1.00f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 6,  ItemRarity::Common,    SkinVfxStyle::Clean,          0.18f, "Bronze Bastion Hauberk",     "Layered bronze scale cuirass worn by royal gatekeepers.",       200, false, false, Color4(0.78f,0.56f,0.28f), Color4(0.28f,0.22f,0.16f), Color4(0.96f,0.80f,0.32f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 7,  ItemRarity::Common,    SkinVfxStyle::Clean,          0.22f, "Azure Vanguard Harness",     "Cobalt-enameled steel pauldrons with silver heraldic sash.",    260, false, false, Color4(0.22f,0.44f,0.78f), Color4(0.88f,0.92f,0.98f), Color4(0.45f,0.84f,1.00f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 8,  ItemRarity::Rare,      SkinVfxStyle::EmeraldNature,  0.44f, "Verdant Warden Brigandine",  "Forest-green ironwood lamellae glowing with druidic runes.",    460, false, false, Color4(0.20f,0.62f,0.36f), Color4(0.46f,0.30f,0.14f), Color4(0.48f,1.00f,0.62f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 9,  ItemRarity::Rare,      SkinVfxStyle::GlacialFrost,   0.48f, "Glacial Frostguard Plate",   "Rime-frosted silver breastplate ringed with floating ice.",     560, false, false, Color4(0.48f,0.86f,1.00f), Color4(0.22f,0.44f,0.76f), Color4(0.88f,1.00f,1.00f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 10, ItemRarity::Epic,      SkinVfxStyle::StormLightning, 0.72f, "Tempest Arc-Knight Mail",    "Conductive thunderplate arcing blue bolts off shoulder ridges.", 980, false, false, Color4(0.28f,0.62f,0.98f), Color4(0.96f,0.82f,0.26f), Color4(0.68f,0.98f,1.00f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 11, ItemRarity::Epic,      SkinVfxStyle::SolarFire,      0.76f, "Sunfire Phoenix Brigandine", "Blazing amber-gold cuirass trailed by rising flame plumes.",    1120, false, false, Color4(0.98f,0.50f,0.14f), Color4(0.48f,0.16f,0.08f), Color4(1.00f,0.90f,0.36f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 12, ItemRarity::Legendary, SkinVfxStyle::EmeraldNature,  0.94f, "Jade Emperor Imperial Robes","Ornamental jade-and-gold laminar plate with Daoist sash.",     1650, false, false, Color4(0.18f,0.80f,0.64f), Color4(0.98f,0.84f,0.28f), Color4(0.58f,1.00f,0.84f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 13, ItemRarity::Legendary, SkinVfxStyle::AstralPrism,    0.98f, "Astral Starguard Regalia",   "Midnight starfield plate trimmed in glowing celestial gold.",   1880, false, false, Color4(0.26f,0.32f,0.84f), Color4(0.98f,0.84f,0.32f), Color4(0.56f,0.96f,1.00f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 14, ItemRarity::Mythic,    SkinVfxStyle::BloodDragon,    1.22f, "Bloodmoon Overlord Carapace","Twin-horned crimson & obsidian warplate of apex champions.",    2350, false, false, Color4(0.22f,0.08f,0.14f), Color4(0.96f,0.18f,0.28f), Color4(1.00f,0.62f,0.24f) },
            { SkinCategory::Armor, WeaponGroup::Sword, 15, ItemRarity::Mythic,    SkinVfxStyle::AstralPrism,    1.28f, "Celestial Aurora Mantle",    "Mythic white-gold seraphic harness veiled in rainbow aurora.",  2650, false, false, Color4(1.00f,0.96f,0.88f), Color4(0.42f,0.88f,1.00f), Color4(1.00f,0.68f,0.95f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 6,  ItemRarity::Common,    SkinVfxStyle::Clean,          0.16f, "Limestone River Keep",       "Clean pale limestone battlements with royal cobalt pennants.",  320, false, false, Color4(0.76f,0.74f,0.68f), Color4(0.56f,0.54f,0.50f), Color4(0.22f,0.52f,0.92f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 7,  ItemRarity::Common,    SkinVfxStyle::Clean,          0.20f, "Redbrick Border Fortress",   "Kiln-fired crimson brick ramparts built along eastern dunes.",  450, false, false, Color4(0.62f,0.28f,0.22f), Color4(0.42f,0.20f,0.16f), Color4(0.96f,0.76f,0.24f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 8,  ItemRarity::Rare,      SkinVfxStyle::GlacialFrost,   0.46f, "Glacial Iceberg Stronghold", "Carved sapphire froststone walls gleaming under winter skies.", 920, false, false, Color4(0.46f,0.82f,0.96f), Color4(0.28f,0.52f,0.78f), Color4(0.88f,1.00f,1.00f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 9,  ItemRarity::Rare,      SkinVfxStyle::Clean,          0.48f, "Desert Sandstone Citadel",   "Sun-baked golden sandstone towers topped with brass domes.",    1080, false, false, Color4(0.86f,0.72f,0.44f), Color4(0.68f,0.52f,0.28f), Color4(1.00f,0.86f,0.28f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 10, ItemRarity::Epic,      SkinVfxStyle::StormLightning, 0.72f, "Stormspire Cobalt Bastion",  "Steel-plated cobalt keeps humming with lightning rod spires.",   1620, false, false, Color4(0.22f,0.42f,0.74f), Color4(0.14f,0.28f,0.52f), Color4(0.55f,0.95f,1.00f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 11, ItemRarity::Epic,      SkinVfxStyle::BloodDragon,    0.76f, "Crimson Onyx Bloodkeep",     "Polished black onyx gatehouse draped in scarlet silk banners.", 1780, false, false, Color4(0.20f,0.14f,0.18f), Color4(0.45f,0.10f,0.14f), Color4(0.98f,0.26f,0.32f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 12, ItemRarity::Legendary, SkinVfxStyle::EmeraldNature,  0.94f, "Jade Palace Imperial Wall",  "Ornate jade-tile roofs & vermilion gates of Eastern Royalty.",  2280, false, false, Color4(0.16f,0.56f,0.44f), Color4(0.74f,0.18f,0.18f), Color4(0.98f,0.84f,0.28f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 13, ItemRarity::Legendary, SkinVfxStyle::AstralPrism,    0.98f, "Starlight Crystal Keep",     "Translucent indigo quartz ramparts glowing with starlight.",    2580, false, false, Color4(0.30f,0.38f,0.78f), Color4(0.20f,0.24f,0.56f), Color4(0.64f,0.96f,1.00f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 14, ItemRarity::Mythic,    SkinVfxStyle::ShadowVoid,     1.20f, "Nether Singularity Bastion", "Obsidian-and-gold citadel floating over amethyst rift runes.",  3100, false, false, Color4(0.16f,0.10f,0.26f), Color4(0.10f,0.06f,0.18f), Color4(0.90f,0.46f,1.00f) },
            { SkinCategory::CastleWall, WeaponGroup::Sword, 15, ItemRarity::Mythic,    SkinVfxStyle::HolyRadiant,    1.28f, "Astral Eternity Pantheon",   "Divine ivory-and-aurum skytemple crowning the royal moat.",     3500, false, false, Color4(0.98f,0.96f,0.90f), Color4(0.92f,0.82f,0.52f), Color4(0.45f,0.98f,0.94f) },
        };
        for (const auto& s : kStaticSkins) {
            skins.push_back({ nextId++, s.cat, s.wg, s.varIdx, s.rarity, s.vfx, s.glow, s.name, s.desc, s.cost, s.isOwned, s.isEquipped, s.prim, s.sec, s.acc, 0 });
        }

        assignMilestoneCatalog();
    }

    void assignMilestoneCatalog() {
        static const char* kMilestoneItemNames[20] = {
            "Copperflame Knight Sabre",     // 1-5  (5)
            "Obsidian Shadow Cuirass",      // 1-10 (10)
            "Sky Griffin Rider",            // 1-15 (15)
            "Obsidian Nether Citadel",      // 1-20 (20)
            "Runic Sanctum Mjolnir",        // 2-5  (25)
            "Golden Sovereign Regalia",     // 2-10 (30)
            "Celestial Valkyrie",           // 2-15 (35)
            "Imperial Gilded Fortress",     // 2-20 (40)
            "Stormforge Lightning Lance",   // 3-5  (45)
            "Tempest Voltstorm Bow",        // 3-10 (50)
            "Dragonscale Crimson Carapace", // 3-15 (55)
            "Dragonfire Scorched Keep",     // 3-20 (60)
            "Jade Lotus Daoist Staff",      // 4-5  (65)
            "Excalibur Lightbringer",       // 4-10 (70)
            "Dragonhawk Raider",            // 4-15 (75)
            "Emerald Forest Stronghold",    // 4-20 (80)
            "Archangel Wings Greatshield",  // 5-5  (85)
            "Nether Dreadplate Harness",    // 5-10 (90)
            "Paladin of Light Harness",     // 5-15 (95)
            "Celestial God Sovereign"       // 5-20 (100)
        };
        for (int m = 0; m < 20; m++) {
            for (auto& s : skins) {
                if (s.name == kMilestoneItemNames[m]) {
                    s.milestoneStage = (m + 1) * 5;
                    break;
                }
            }
        }
    }

    bool isMilestoneStocked(const SkinItem& item, int maxUnlockedStage) const {
        if (item.milestoneStage <= 0) return true;
        if (item.isOwned) return true;
        if (item.milestoneStage < 100) return maxUnlockedStage >= item.milestoneStage;
        return false; // Stage 5-20 unlocks directly when cleared
    }

    std::vector<size_t> getMilestoneOrderedIndices() const {
        std::vector<size_t> res;
        for (size_t i = 0; i < skins.size(); i++) {
            if (skins[i].milestoneStage > 0) res.push_back(i);
        }
        std::sort(res.begin(), res.end(), [&](size_t a, size_t b) {
            return skins[a].milestoneStage < skins[b].milestoneStage;
        });
        return res;
    }

    int countUnlockedMilestones(int maxUnlockedStage) const {
        int cnt = 0;
        for (const auto& s : skins) {
            if (s.milestoneStage > 0 && isMilestoneStocked(s, maxUnlockedStage)) cnt++;
        }
        return cnt;
    }

    bool isFlyingUnitUnlocked() const {
        for (const auto& s : skins) {
            if (s.category == SkinCategory::FlyingSquadron && s.isOwned) return true;
        }
        return false;
    }

    // Stage-unlock troops are no longer unlocked via Boutique Shop purchases (Cosmetics only)
    bool isShopUnitPurchased(UnitType) const {
        return false;
    }

    int getResaleValue(int cost) const {
        return std::max(1, static_cast<int>(cost * 0.70f));
    }

    bool equipSkin(int skinId) {
        SkinCategory targetCat = SkinCategory::Weapon;
        WeaponGroup targetGroup = WeaponGroup::Sword;
        bool found = false;
        for (const auto& s : skins) {
            if (s.id == skinId && s.isOwned) {
                targetCat = s.category;
                targetGroup = s.weaponGroup;
                found = true;
                break;
            }
        }
        if (!found) return false;

        for (auto& s : skins) {
            if (targetCat == SkinCategory::Weapon) {
                if (s.category == SkinCategory::Weapon && s.weaponGroup == targetGroup) {
                    s.isEquipped = (s.id == skinId);
                }
            } else if (s.category == targetCat) {
                s.isEquipped = (s.id == skinId);
            }
        }
        return true;
    }

    bool buySkin(int skinId, int64_t& treasury, int maxUnlockedStage = 999) {
        for (auto& s : skins) {
            if (s.id == skinId && !s.isOwned) {
                if (!isMilestoneStocked(s, maxUnlockedStage)) return false;
                if (treasury < s.cost) return false;
                treasury -= s.cost;
                s.isOwned = true;
                equipSkin(skinId);
                return true;
            }
        }
        return false;
    }

    bool sellSkin(int skinId, int64_t& treasury) {
        for (auto& s : skins) {
            if (s.id == skinId && s.isOwned && s.cost > 0) {
                int refund = getResaleValue(s.cost);
                treasury += refund;
                s.isOwned = false;
                s.isEquipped = false;
                SkinCategory cat = s.category;
                WeaponGroup wg = s.weaponGroup;

                for (auto& baseSkin : skins) {
                    if (cat == SkinCategory::Weapon) {
                        if (baseSkin.category == SkinCategory::Weapon && baseSkin.weaponGroup == wg && baseSkin.cost == 0) {
                            baseSkin.isEquipped = true;
                            break;
                        }
                    } else if (baseSkin.category == cat && baseSkin.cost == 0) {
                        baseSkin.isEquipped = true;
                        break;
                    }
                }
                return true;
            }
        }
        return false;
    }

    const SkinItem* getEquippedWeapon(WeaponGroup wg) const {
        for (const auto& s : skins) {
            if (s.category == SkinCategory::Weapon && s.weaponGroup == wg && s.isEquipped) {
                return &s;
            }
        }
        return nullptr;
    }

    const SkinItem* getEquipped(SkinCategory cat) const {
        if (cat == SkinCategory::Weapon) {
            return getEquippedWeapon(WeaponGroup::Sword);
        }
        for (const auto& s : skins) {
            if (s.category == cat && s.isEquipped) {
                return &s;
            }
        }
        return nullptr;
    }

    int countOwnedInWeaponGroup(WeaponGroup wg) const {
        int c = 0;
        for (const auto& s : skins) {
            if (s.category == SkinCategory::Weapon && s.weaponGroup == wg && s.isOwned) c++;
        }
        return c;
    }

    int calculateSkinPortfolioValue() const {
        int val = 0;
        for (const auto& s : skins) {
            if (s.isOwned && s.cost > 0) {
                val += getResaleValue(s.cost);
            }
        }
        return val;
    }

    const SkinItem* previewMilestoneShopItem(int milestoneIdx) const {
        if (milestoneIdx < 0) return nullptr;
        int targetStage = (milestoneIdx + 1) * 5;
        for (const auto& s : skins) {
            if (s.milestoneStage == targetStage) return &s;
        }
        std::vector<const SkinItem*> pool;
        for (const auto& s : skins) {
            if (s.cost > 0) pool.push_back(&s);
        }
        if (pool.empty()) return nullptr;
        return pool[milestoneIdx % (int)pool.size()];
    }

    bool unlockMilestoneShopItem(int milestoneIdx, std::string& outName, std::string& outRarity, int& outRebateGold) {
        outRebateGold = 0;
        if (milestoneIdx < 0) return false;
        int targetStage = (milestoneIdx + 1) * 5;
        int matchIdx = -1;
        for (size_t i = 0; i < skins.size(); i++) {
            if (skins[i].milestoneStage == targetStage) {
                matchIdx = (int)i;
                break;
            }
        }
        if (matchIdx < 0) {
            std::vector<size_t> poolIndices;
            for (size_t i = 0; i < skins.size(); i++) {
                if (skins[i].cost > 0) poolIndices.push_back(i);
            }
            if (poolIndices.empty()) return false;
            matchIdx = (int)poolIndices[milestoneIdx % (int)poolIndices.size()];
        }
        auto& item = skins[matchIdx];
        outName = item.name;
        outRarity = item.getRarityString();
        if (!item.isOwned) {
            item.isOwned = true;
            equipSkin(item.id);
            return true;
        }
        outRebateGold = std::max(100, item.cost / 2);
        return false;
    }

    // Legacy 32-bit compatibility (used only for loading old save versions <= MTD9)
    uint32_t getOwnedMask() const {
        uint32_t mask = 0;
        for (size_t i = 0; i < skins.size() && i < 32; i++) {
            if (skins[i].isOwned) mask |= (1u << i);
        }
        return mask;
    }

    uint32_t getEquippedMask() const {
        uint32_t mask = 0;
        for (size_t i = 0; i < skins.size() && i < 32; i++) {
            if (skins[i].isEquipped) mask |= (1u << i);
        }
        return mask;
    }

    void applyMasks(uint32_t ownedMask, uint32_t equippedMask) {
        for (size_t i = 0; i < skins.size() && i < 32; i++) {
            if (skins[i].cost == 0) {
                skins[i].isOwned = true;
            } else {
                skins[i].isOwned = ((ownedMask & (1u << i)) != 0);
            }
            skins[i].isEquipped = skins[i].isOwned && ((equippedMask & (1u << i)) != 0);
        }
        ensureAllSlotsEquipped();
    }

    static bool isCosmeticCategory(SkinCategory cat) {
        return cat == SkinCategory::Weapon || cat == SkinCategory::Armor || cat == SkinCategory::CastleWall;
    }

    int countTotalCosmeticSkins() const {
        int c = 0;
        for (const auto& s : skins) {
            if (isCosmeticCategory(s.category)) c++;
        }
        return c;
    }

    int countOwnedCosmeticSkins() const {
        int c = 0;
        for (const auto& s : skins) {
            if (isCosmeticCategory(s.category) && s.isOwned) c++;
        }
        return c;
    }

    static int64_t getCurrentHourBucket() {
        return static_cast<int64_t>(std::time(nullptr)) / 3600;
    }

    static int getSecondsUntilNextHour() {
        int64_t now = static_cast<int64_t>(std::time(nullptr));
        return std::max(1, 3600 - static_cast<int>(now % 3600));
    }

    // Weighted probabilities out of 10,000 bps (rarer tiers are steeply harder!):
    // Common: 62.00%, Rare: 25.00%, Epic: 10.00%, Legendary: 2.50%, Mythic: 0.50%
    static const int* getSkinGachaRarityBps() {
        static const int kRates[5] = { 6200, 2500, 1000, 250, 50 };
        return kRates;
    }

    // Deterministically rotates 5 Spotlight Skins every real clock hour (one per rarity tier: Mythic..Common)
    std::vector<int> getHourlyFeaturedSkinIndices(int64_t hourBucket) const {
        std::vector<int> out;
        static const ItemRarity kOrder[5] = {
            ItemRarity::Mythic, ItemRarity::Legendary, ItemRarity::Epic, ItemRarity::Rare, ItemRarity::Common
        };
        uint64_t seed = static_cast<uint64_t>(hourBucket) * 0x9E3779B97F4A7C15ULL + 0xBF58476D1CE4E5B9ULL;
        for (int t = 0; t < 5; t++) {
            std::vector<int> pool;
            for (size_t i = 0; i < skins.size(); i++) {
                if (isCosmeticCategory(skins[i].category) && skins[i].cost > 0 && skins[i].rarity == kOrder[t]) {
                    pool.push_back((int)i);
                }
            }
            if (!pool.empty()) {
                seed ^= (seed >> 30);
                seed *= 0xBF58476D1CE4E5B9ULL;
                seed ^= (seed >> 27);
                seed *= 0x94D049BB133111EBULL;
                seed ^= (seed >> 31);
                out.push_back(pool[static_cast<size_t>(seed % pool.size())]);
            }
        }
        return out;
    }

    int rollSingleCosmeticSkinIndex(int64_t hourBucket) const {
        const int* rates = getSkinGachaRarityBps();
        int r = rand() % 10000;
        int acc = 0;
        ItemRarity targetRar = ItemRarity::Common;
        for (int i = 0; i < 5; i++) {
            acc += rates[i];
            if (r < acc) {
                targetRar = static_cast<ItemRarity>(i);
                break;
            }
        }

        // 35% chance to hit THIS hour's Spotlight skin matching targetRar (rate-up!)
        auto featured = getHourlyFeaturedSkinIndices(hourBucket);
        for (int fi : featured) {
            if (fi >= 0 && fi < (int)skins.size() && skins[fi].rarity == targetRar) {
                if ((rand() % 100) < 35) return fi;
                break;
            }
        }

        std::vector<int> pool;
        for (size_t i = 0; i < skins.size(); i++) {
            if (isCosmeticCategory(skins[i].category) && skins[i].cost > 0 && skins[i].rarity == targetRar) {
                pool.push_back((int)i);
            }
        }
        if (pool.empty()) {
            for (size_t i = 0; i < skins.size(); i++) {
                if (isCosmeticCategory(skins[i].category) && skins[i].cost > 0) pool.push_back((int)i);
            }
        }
        if (pool.empty()) return 0;
        return pool[rand() % (int)pool.size()];
    }

    // Full 256-bit save/load payload (3x64 bits for indices 0..191 + 64-bit extra mask for 192..255)
    uint64_t getExtraOwnedMask64() const {
        uint64_t m = 0ULL;
        for (size_t i = 192; i < skins.size() && i < 256; i++) {
            if (skins[i].isOwned) {
                m |= (1ULL << (i - 192));
            }
        }
        return m;
    }

    void applyExtraOwnedMask64(uint64_t extraMask, const int inEqWeapon[6], const int inEqCat[4]) {
        for (size_t i = 192; i < skins.size() && i < 256; i++) {
            bool bit = ((extraMask & (1ULL << (i - 192))) != 0ULL);
            skins[i].isOwned = (skins[i].cost == 0) ? true : bit;
        }
        for (int g = 0; g < 6; g++) {
            if (inEqWeapon[g] > 0) equipSkin(inEqWeapon[g]);
        }
        for (int c = 0; c < 4; c++) {
            if (inEqCat[c] > 0) equipSkin(inEqCat[c]);
        }
        ensureAllSlotsEquipped();
    }

    void getSavePayload(uint64_t outOwned[3], int outEqWeapon[6], int outEqCat[4]) const {
        outOwned[0] = outOwned[1] = outOwned[2] = 0ULL;
        for (size_t i = 0; i < skins.size() && i < 192; i++) {
            if (skins[i].isOwned) {
                outOwned[i / 64] |= (1ULL << (i % 64));
            }
        }
        for (int g = 0; g < 6; g++) {
            const SkinItem* eq = getEquippedWeapon(static_cast<WeaponGroup>(g));
            outEqWeapon[g] = eq ? eq->id : -1;
        }
        for (int c = 1; c <= 4; c++) {
            const SkinItem* eq = getEquipped(static_cast<SkinCategory>(c));
            outEqCat[c - 1] = eq ? eq->id : -1;
        }
    }

    void applySavePayload(const uint64_t inOwned[3], const int inEqWeapon[6], const int inEqCat[4]) {
        for (size_t i = 0; i < skins.size() && i < 192; i++) {
            bool bit = ((inOwned[i / 64] & (1ULL << (i % 64))) != 0ULL);
            skins[i].isOwned = (skins[i].cost == 0) ? true : bit;
            skins[i].isEquipped = false;
        }
        for (size_t i = 192; i < skins.size(); i++) {
            skins[i].isOwned = (skins[i].cost == 0);
            skins[i].isEquipped = false;
        }
        for (int g = 0; g < 6; g++) {
            if (inEqWeapon[g] > 0) equipSkin(inEqWeapon[g]);
        }
        for (int c = 0; c < 4; c++) {
            if (inEqCat[c] > 0) equipSkin(inEqCat[c]);
        }
        ensureAllSlotsEquipped();
    }

private:
    void ensureAllSlotsEquipped() {
        for (int g = 0; g < 6; g++) {
            WeaponGroup wg = static_cast<WeaponGroup>(g);
            if (!getEquippedWeapon(wg)) {
                for (auto& s : skins) {
                    if (s.category == SkinCategory::Weapon && s.weaponGroup == wg && s.isOwned) {
                        s.isEquipped = true;
                        break;
                    }
                }
            }
        }
        for (int cat = 1; cat <= 4; cat++) {
            SkinCategory c = static_cast<SkinCategory>(cat);
            if (!getEquipped(c)) {
                for (auto& s : skins) {
                    if (s.category == c && s.isOwned) {
                        s.isEquipped = true;
                        break;
                    }
                }
            }
        }
    }
};

extern SkinManager g_skins;

} // namespace MedievalTD
