#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "Renderer3D.hpp"
#include "UpgradeManager.hpp"
#include "StoryDialogue.hpp"
#include "AvatarLoader.hpp"
#include "NeneChronicleLore.hpp"
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdio>

namespace MedievalTD {

class StoryArchiveView {
public:
    enum class Action {
        None,
        BackToMainMenu,
        ReplayPart0Dialogue,
        ReplayPart1Dialogue,
        ReplayStage11Cutscene,
        ReplayVladCutscene
    };

    enum class SectionTab {
        Timeline = 0,
        StoryLogs = 1,
        CinemaGallery = 2,
        LoreLibrary = 3
    };

    enum class LogSagaMode {
        Part0 = 0,
        SubStages = 1,
        Part1 = 2
    };

    enum class Part0QuickFilter {
        AllCleared = 0,
        KeyStoryAndBoss = 1,
        Cutscenes = 2
    };

    enum class MediaFilter {
        All = 0,
        Cinematics = 1,
        StoryReels = 2,
        Panoramas = 3
    };

    enum class LoreCat {
        WorldDossiers = 0,
        NeneBook = 1,
        CastVoices = 2
    };

    struct Rect {
        float x = 0.0f, y = 0.0f, w = 0.0f, h = 0.0f;
        bool contains(int mx, int my) const {
            return (float)mx >= x && (float)mx <= x + w && (float)my >= y && (float)my <= y + h;
        }
    };

    // Replay targets read by main.cpp when launching 3D dialogues
    int targetStage = 1;
    bool targetPostBattle = false;
    int targetSubStageIdx = -1;
    int targetPart1Idx = -1;
    bool targetPart1PureStory = false;

private:
    bool hasOpenedOnce = false;
    SectionTab activeTab = SectionTab::Timeline;

    // Audio queues consumed by main.cpp
    int pendingVoiceId = 0; // 1=XuanYuIntro, 2=VladIntro, 3=VladPhase2, 4=Carrot, 5=Giggle, 6=Juggle, 7=Balance, 8=Portal
    bool pendingClickSfx = false;

    int hoverX = -1;
    int hoverY = -1;

    // -------------------------------------------------------------------------
    // TAB 0: TIMELINE STATE
    // -------------------------------------------------------------------------
    int selectedTimelineIdx = 0;
    float timelineScrollX = 0.0f;
    float timelineMaxScrollX = 0.0f;
    bool isDraggingTimeline = false;
    int dragStartX = 0;
    int dragLastX = 0;
    float dragMovedPx = 0.0f;
    int timelinePressNodeIdx = -1;

    // -------------------------------------------------------------------------
    // TAB 1: STORY LOGS STATE
    // -------------------------------------------------------------------------
    LogSagaMode logSagaMode = LogSagaMode::Part0;
    Part0QuickFilter part0Filter = Part0QuickFilter::AllCleared;
    int logActFilter = -1; // -1 = ALL, 0..11 = Act I..XII
    int selectedLogStage = 1;
    int selectedLogSubIdx = -1;
    int selectedLogPart1Idx = 0;
    bool logViewingPost = false;

    float logListScrollY = 0.0f;
    float logListMaxScrollY = 0.0f;
    float transcriptScrollY = 0.0f;
    float transcriptMaxScrollY = 0.0f;

    bool isDraggingLogList = false;
    bool isDraggingTranscript = false;
    int dragLastY = 0;

    // Dialogue script & wrapping cache
    mutable int cachedKeyMode = -1;
    mutable int cachedKeyStage = -1;
    mutable int cachedKeySub = -2;
    mutable int cachedKeyP1 = -1;
    mutable bool cachedKeyPost = false;
    mutable float cachedWrapWidth = -1.0f;
    mutable float cachedScale = -1.0f;
    mutable std::string cachedHeader;
    mutable std::string cachedObjective;
    mutable std::vector<int> cachedCast;
    mutable std::vector<DialogueLine> cachedLines;

    struct WrappedDialogueCard {
        float y = 0.0f;
        float h = 0.0f;
        std::vector<std::string> wrappedLines;
        Rect voiceBtn{};
        int voiceId = 0;
    };
    mutable std::vector<WrappedDialogueCard> cachedCards;
    mutable float cachedCardsTotalH = 0.0f;

    // -------------------------------------------------------------------------
    // TAB 2: CINEMA & GALLERY STATE
    // -------------------------------------------------------------------------
    MediaFilter mediaFilter = MediaFilter::All;
    float galleryScrollY = 0.0f;
    float galleryMaxScrollY = 0.0f;
    bool isDraggingGallery = false;
    int lightboxArtIdx = -1; // 0..5 when open, -1 closed

    // -------------------------------------------------------------------------
    // TAB 3: CHRONICLES & LORE STATE
    // -------------------------------------------------------------------------
    LoreCat loreCat = LoreCat::WorldDossiers;
    int selectedDossierIdx = 0;
    int selectedNeneChapIdx = 0;
    int selectedCastIdx = 0;
    float loreListScrollY = 0.0f;
    float loreListMaxScrollY = 0.0f;
    float loreBodyScrollY = 0.0f;
    float loreBodyMaxScrollY = 0.0f;
    bool isDraggingLoreList = false;
    bool isDraggingLoreBody = false;

    struct NeneChapter {
        std::string title;
        std::string body;
    };
    mutable bool neneParsed = false;
    mutable std::vector<NeneChapter> neneChapters;

    mutable float cachedLoreBodyW = -1.0f;
    mutable float cachedLoreScale = -1.0f;
    mutable int cachedLoreCatInt = -1;
    mutable int cachedLoreItemIdx = -1;
    mutable std::vector<std::string> cachedLoreWrapped;
    mutable float cachedLoreContentH = 0.0f;

    // -------------------------------------------------------------------------
    // DATA MODELS
    // -------------------------------------------------------------------------
    struct TimelineNode {
        int kind = 0;          // 0=Part0Stage, 1=WuSubBranch, 2=Part1Stage, 3=HorizonTeaser
        int stageNum = 1;      // Part 0 stage number (1..240)
        int actNum = 1;        // 1..12
        int part1Idx = -1;     // 0..9 for Part 1
        bool isBoss = false;
        bool isBranch = false;
        bool hasCutscene = false;
        const char* code = "";
        const char* title = "";
        const char* era = "";
        const char* synopsis = "";
        const char* coverPath = "";
    };

    struct LogEntry {
        int stageNum = 1;
        int subStageIdx = -1;
        int part1Idx = -1;
        bool isPart1Story = false;
        bool hasCutscene = false;
        bool isBoss = false;
        std::string code;
        std::string tag;
    };

    struct MediaCard {
        int kind = 0; // 0=Cinematic, 1=StoryReel, 2=Panorama
        int id = 0;   // Cinematic(0=1-1, 1=5-20), StoryReel(0..5), Panorama(0..5)
        const char* badge = "";
        const char* title = "";
        const char* subtitle = "";
        const char* coverPath = "";
        int stageNum = 1;
        bool postBattle = false;
        int part1Idx = -1;
        bool part1PureStory = false;
    };

    struct WorldDossier {
        const char* code;
        const char* title;
        const char* era;
        const char* unlockHint;
        int reqStage; // 0 = always unlocked
        const char* coverPath;
        const char* body;
    };

    struct CastMember {
        int speakerId; // -1 for Nene
        UnitType unitType;
        const char* name;
        const char* title;
        const char* faction;
        const char* arcs;
        const char* bio;
        int voiceCount;
        int voiceIds[5];
        const char* voiceLabels[5];
    };

    static const std::vector<TimelineNode>& getTimelineNodes() {
        static const std::vector<TimelineNode> kNodes = {
            { 0, 1,   1, -1, false, false, true,  "1-1",   "THE STIRRING MOUNDS",        "PART 0 / ACT I",   "Watchtower bells ring across the eastern frontier as ancient barrows split open and the Dawn Crusade begins.", "assets/cutscene/world_015_panorama.jpg" },
            { 0, 5,   1, -1, true,  false, false, "1-5",   "THE JADE RIFT",              "PART 0 / ACT I",   "A portal of emerald mist tears open before the gatehouse, revealing Empress Xuan Yu under a hidden crimson hex.", "assets/avatars/zombie_queen.jpg" },
            { 0, 10,  1, -1, true,  false, false, "1-10",  "CITADEL ECLIPSE",            "PART 0 / ACT I",   "Overlord Malakor leads the first major siege against Aldric's Citadel under darkening storm skies.", "assets/avatars/hero_galahad.jpg" },
            { 0, 20,  1, -1, true,  false, false, "1-20",  "MORTAL FRONTIER FINALE",     "PART 0 / ACT I",   "The Abyssal Butcher falls at the outer perimeter, opening the road into the Shadow Realm.", "assets/avatars/heavy_knight.jpg" },
            { 0, 21,  2, -1, false, false, false, "2-1",   "THE TWIN GATEHOUSES",        "PART 0 / ACT II",  "Twin approaches challenge the garrison as Winged Valkyries and Grim's Forge Gear-Lifts join the defense.", "assets/avatars/hero_lyra.jpg" },
            { 0, 40,  2, -1, true,  false, false, "2-20",  "AWAKENED GRAVE TITAN",       "PART 0 / ACT II",  "An ancient colossus of grave-stone and marrow rises from the eastern ridge before falling to Citadel artillery.", "assets/avatars/cannonball.jpg" },
            { 0, 41,  3, -1, false, false, false, "3-1",   "ASHEN HORIZON",              "PART 0 / ACT III", "Crossing scorched ashlands toward the Nether Colossus while storm archmages reinforce the outer ramparts.", "assets/avatars/tempest_mage.jpg" },
            { 0, 60,  3, -1, true,  false, false, "3-20",  "SUPREME NETHER COLOSSUS",    "The Abyssal Gauntlet breaks as the Supreme Colossus shatters, unveiling the path to Xuan Yu's Memory Sanctum.", "assets/avatars/ascended_knight.jpg" },
            { 0, 61,  4, -1, false, false, false, "4-1",   "MEMORY SANCTUM ENTRY",       "PART 0 / ACT IV",  "Aldric's vanguard steps into twenty chapters of living memory chronicling Empress Xuan Yu's three-century sacrifice.", "assets/avatars/zombie_queen.jpg" },
            { 0, 80,  4, -1, true,  false, false, "4-20",  "LIBERATION OF XUAN YU",      "PART 0 / ACT IV",  "Vladrik's Blood Moon Mirror shatters! Empress Xuan Yu sheds her curse and joins the Citadel as Dawn General #1.", "assets/avatars/hero_xuanyu.jpg" },
            { 0, 81,  5, -1, false, false, false, "5-1",   "THE DAWN ALLIANCE",          "PART 0 / ACT V",   "Humanity and the liberated Dawn General march into Vampire Dominion, fielding playable Generals in direct command.", "assets/avatars/hero_dave.jpg" },
            { 0, 100, 5, -1, true,  false, true,  "5-20",  "ECLIPSE OF THE BLOOD MOON",  "PART 0 / ACT V",   "Lord Vladrik's 320,000 HP avatar descends as Chrono Traveler Nene tears through time to shatter his eclipse ritual.", "assets/avatars/hero_xuanyu.jpg" },
            { 0, 101, 6, -1, false, false, false, "6-1",   "BLOOD MOON CITADEL",         "PART 0 / ACT VI",  "The crusade enters the six-league Vampire inner realms where hypnosis curses test the Citadel's discipline.", "assets/avatars/hero_zephyr.jpg" },
            { 1, 101, 6, -1, false, true,  false, "6-1S..7-19S", "WU VILLAGE RESCUE",    "SIDE CHRONICLE",   "Twenty sanctuary shrines across Ngo Gia Thon hold Wu Clan Maidens besieged by Hanba Jiangshi hordes.", "assets/avatars/sun_cleric.jpg" },
            { 0, 140, 7, -1, true,  false, false, "7-20",  "NOSFERATU CATACOMBS",        "PART 0 / ACT VII", "Clearing the Catacombs seals the alliance with Ngo Gia Thon and prepares the push into the Progenitor Halls.", "assets/avatars/ultimate_heavy_bulwark.jpg" },
            { 0, 200, 10,-1, true,  false, false, "10-20", "IMMORTAL PROGENITOR HALLS",  "PART 0 / ACT X",   "Ancient Blood Regents fall in sequence as Ultimate Champions and Boutique Elites carry the banner toward the Twelfth Sanctum.", "assets/avatars/ultimate_cavalry_marshal.jpg" },
            { 0, 240, 12,-1, true,  false, false, "12-20", "SUPREME EMPEROR VLADRIK",    "PART 0 / FINALE",  "48,000,000 HP Progenitor Finale! Humanity and the Wu Clan extinguish the Sanguine Plague across all 240 stages.", "assets/avatars/hero_dave.jpg" },
            { 2, 0,   1, 0,  false, false, false, "P1 1-1","ASHES OF THE ECLIPSE",       "PART 1 / STORY",   "Vladrik's fall breaks an ancient celestial seal, tearing open the Astral Horizon above Aldric's Citadel.", "assets/cutscene/world_015_panorama.jpg" },
            { 2, 0,   1, 1,  false, false, false, "P1 1-2","VANGUARD OF THE RIFT",       "PART 1 / COMBAT",  "Generals deploy onto the Astral Breach Causeway in direct behind-the-back 3rd-person vanguard combat.", "assets/avatars/hero_galahad.jpg" },
            { 2, 0,   1, 2,  false, false, false, "P1 1-3","ECHOES OF THE REALMS",       "PART 1 / STORY",   "Strange frost winds and fox-fire drift from colliding outer realms as envoys warn of ten Rift Seal Wardens.", "assets/avatars/hero_zephyr.jpg" },
            { 2, 0,   1, 3,  false, false, false, "P1 1-4","CRIMSON CAUSEWAY",           "PART 1 / COMBAT",  "Cutting through Dread Vampire Knights and Rift Hulks along the scarlet approach.", "assets/avatars/hero_xuanyu.jpg" },
            { 2, 0,   1, 4,  true,  false, false, "P1 1-5","RIFT WARDEN DUEL",           "PART 1 / BOSS",    "Mid-Boss clash at the First Astral Gate against the Abyssal Rift Warden.", "assets/avatars/hero_lyra.jpg" },
            { 2, 0,   1, 5,  false, false, false, "P1 1-6","OATH OF THE NEW ORDER",      "PART 1 / STORY",   "Aldric, Grim, and Xuan Yu swear the Oath of the New Order in the Sanctum Hall of Pillars.", "assets/avatars/miner.jpg" },
            { 2, 0,   1, 6,  false, false, false, "P1 1-7","OBSIDIAN BRIDGE BREACH",     "PART 1 / COMBAT",  "Storming the Span of Broken Stars under fortress covering fire against Rift Golems and Banshees.", "assets/avatars/hero_dave.jpg" },
            { 2, 0,   1, 7,  false, false, false, "P1 1-8","BEFORE THE ASTRAL SPIRE",    "PART 1 / STORY",   "Beneath the Astral Spire, allies decipher the ancient seal binding Parts 2 through 11.", "assets/avatars/hero_yume.jpg" },
            { 2, 0,   1, 8,  false, false, false, "P1 1-9","CITADEL OF SHATTERED STARS", "PART 1 / COMBAT",  "Breaching the outer spire garrison guarded by Progenitor Vampires and Bone Dragons.", "assets/avatars/hero_galahad.jpg" },
            { 2, 0,   1, 9,  true,  false, false, "P1 1-10","ARCHON OF THE FIRST RIFT",  "PART 1 / BOSS",    "Act 1 Finale atop the Astral Spire against the Rift Archon guarding the horizon to Parts 2-11.", "assets/avatars/hero_xuanyu.jpg" },
            { 3, 0,   2, -1, false, false, false, "P2-11", "UNCHARTED REALMS",           "FUTURE HORIZON",   "Frostbound Sanctum, Sunken Siren Abyss, Forge of the Rock Kings, Chrono Clockwork Vault, and eight more realms await.", "assets/cutscene/ancient_greece.jpg" }
        };
        return kNodes;
    }

    static const std::vector<MediaCard>& getMediaCards() {
        static const std::vector<MediaCard> kCards = {
            // 3D Cinematics (kind = 0)
            { 0, 0, "3D CINEMATIC", "ORIGIN WORLD PROLOGUE", "Stage 1-1 Opening Cutscene: Ancient Eras & Dawn Awakening", "assets/cutscene/world_015_panorama.jpg", 1, false, -1, false },
            { 0, 1, "3D CINEMATIC", "BLOOD MOON ECLIPSE: VLADRIK VS NENE", "Stage 5-20 Finale Cutscene: Chrono Rift Intervention", "assets/avatars/hero_xuanyu.jpg", 100, false, -1, false },

            // Key Story Spotlight Reels (kind = 1)
            { 1, 0, "KEY STORY REEL", "STAGE 1-5: THE JADE RIFT", "First clash with Daoist Sovereign Empress Xuan Yu", "assets/avatars/zombie_queen.jpg", 5, false, -1, false },
            { 1, 1, "KEY STORY REEL", "STAGE 1-10: CITADEL ECLIPSE", "Overlord Malakor's siege upon the Eastern Gate", "assets/avatars/hero_galahad.jpg", 10, false, -1, false },
            { 1, 2, "KEY STORY REEL", "STAGE 4-20: LIBERATION OF XUAN YU", "Shattering the 300-year Blood Moon Mirror", "assets/avatars/hero_xuanyu.jpg", 80, true, -1, false },
            { 1, 3, "KEY STORY REEL", "STAGE 12-20: TWELFTH SANCTUM DAWN", "Final victory over Supreme Emperor Vladrik", "assets/avatars/hero_dave.jpg", 240, true, -1, false },
            { 1, 4, "PART 1 CHAPTER", "PART 1 (1-1): ASHES OF THE ECLIPSE", "Astral tears open across the post-Vladrik sky", "assets/avatars/hero_lyra.jpg", 0, false, 0, true },
            { 1, 5, "PART 1 FINALE",  "PART 1 (1-10): ARCHON OF THE RIFT", "Summit battle at the Astral Spire", "assets/avatars/hero_zephyr.jpg", 0, false, 9, false },

            // Origin World Panoramas (kind = 2)
            { 2, 0, "WORLD PANORAMA", "WORLD 015: THE SHATTERED CITADEL", "High vista of Aldric's realm before the First Necrotic Eclipse.", "assets/cutscene/world_015_panorama.jpg", 0, false, -1, false },
            { 2, 1, "ERA ARCHIVE 001A", "HEIAN LANTERN SANCTUM", "Moonlit timber shrines where early spirit-seals were woven before the Great Collapse.", "assets/cutscene/heian_japan.jpg", 1, false, -1, false },
            { 2, 2, "ERA ARCHIVE 002B", "JADE DYNASTY RAMPARTS", "Mountain mist citadels echoing the ancestral roots of Empress Xuan Yu and the Wu Clan.", "assets/cutscene/ancient_china.jpg", 1, false, -1, false },
            { 2, 3, "ERA ARCHIVE 003C", "MARBLE COLONNADE OF DAWN", "Sun-bleached acropolis arches echoed in the Citadel's high watchtowers.", "assets/cutscene/ancient_greece.jpg", 1, false, -1, false },
            { 2, 4, "ERA ARCHIVE 004D", "ZIGGURAT OF BRONZE GATES", "Ancient terraced strongholds whose ward-stones inspired Grim's runic bastions.", "assets/cutscene/mesopotamia.jpg", 1, false, -1, false },
            { 2, 5, "ERA ARCHIVE 005E", "OBELISKS OF SUNSTONE", "Desert monoliths guarding buried Sunstone veins long before the Blood Moon rose.", "assets/cutscene/ancient_egypt.jpg", 1, false, -1, false }
        };
        return kCards;
    }

    static const std::vector<WorldDossier>& getWorldDossiers() {
        static const std::vector<WorldDossier> kDossiers = {
            {
                "DOSSIER 01", "ALDRIC'S CITADEL & THE DAWN CRUSADE", "ERA: PROLOGUE - ACT I",
                "Unlocked from Start", 0, "assets/avatars/hero_dave.jpg",
                "Built atop deep Sunstone strata along the eastern pass, Aldric's Citadel serves as humanity's last unbroken bastion.\n\n"
                "Behind its twin stone gatehouses stretches the Royal Metropolis: market squares, cathedral spires, guild foundries, and lantern-lit avenues housing thousands of citizens. Every campaign battle takes place east of the drawbridge moat so no necrotic blade touches the streets behind the wall.\n\n"
                "Led by Fortress Commander Lord Aldric, Knight Captain Sir Galahad, Master Delver Grim Ironbeard, and Arch-Cryomancer Lady Zephyr, the Order pairs disciplined shieldwalls with runic siege engines and Sunstone economy."
            },
            {
                "DOSSIER 02", "THE JADE SANCTUM & 300-YEAR CURSE", "ERA: ACT I (1-5) - ACT IV (4-20)",
                "Clear Stage 1-5 to Unlock", 5, "assets/avatars/zombie_queen.jpg",
                "Three centuries before the Dawn Crusade, Princess Xuan Yu bound herself to an ancient Jade Seal to contain a spreading plague of undeath.\n\n"
                "Instead of freeing her, Lord Vladrik twisted the seal through a Blood Moon Mirror, forcing Xuan Yu to guard twenty layered chambers of her own shattered memories. When she appeared through the Jade Rift at Stage 1-5, her test was a quiet plea: forge an army strong enough to break Vladrik's mirror.\n\n"
                "After walking through all twenty memory chapters in Act IV, Aldric's vanguard shattered the crimson chains at Stage 4-20, restoring Xuan Yu as Allied Dawn General #1."
            },
            {
                "DOSSIER 03", "THE BLOOD MOON VAMPIRE DOMINION", "ERA: ACT V (5-1) - ACT XII (12-20)",
                "Clear Stage 4-20 to Unlock", 80, "assets/avatars/hero_xuanyu.jpg",
                "Beyond the shattered Memory Sanctum lies the Vampire Dominion: eight escalating realms stretching from the Blood Moon Citadel through the Nosferatu Catacombs to the Twelfth Sanctum.\n\n"
                "Emperor Vladrik's Progenitor Chalice infuses undead hordes with multi-thousand lifeblood reserves, aerial Vampire Countesses, and Hypnosis Chanters capable of turning careless defenders against their brothers.\n\n"
                "At Stage 5-20, Vladrik's eclipse ritual forced a temporal tear that brought Chrono Traveler Nene from nine centuries in the future--fracturing his shield and opening the long crusade toward Stage 12-20."
            },
            {
                "DOSSIER 04", "NGO GIA THON: THE WU CLAN SANCTUARY", "ERA: ACT VI - ACT VII SUB-CHRONICLES",
                "Clear Stage 5-20 to Unlock", 100, "assets/avatars/sun_cleric.jpg",
                "Hidden beyond eastern bamboo ridges lies Ngo Gia Thon, ancestral sanctuary of the Wu Clan martial lineage and Daoist alchemists.\n\n"
                "During Acts VI and VII, Vladrik's lieutenants deployed Hanba Drought Sovereigns and Feijiang Specters to encircle twenty outer shrines where Wu Clan Support Maidens maintained protective spirit barriers.\n\n"
                "Rescuing each Maiden across Sub-Stages 6-1S through 7-19S cements an unbreakable pact between humanity and the Wu Clan, uniting martial arts, hypnosis resistance, and sanctuary healing under one banner."
            },
            {
                "DOSSIER 05", "SHATTERED HORIZON: THE 12-PART SAGA", "ERA: PART 1 - PART 11",
                "Clear Stage 12-20 to Unlock", 240, "assets/avatars/hero_lyra.jpg",
                "When Supreme Emperor Vladrik's 48,000,000 HP Progenitor form collapsed at Stage 12-20, the shockwave fractured an older celestial lock binding eleven Outer Realms.\n\n"
                "In Part 1 (Shattered Horizon), Generals no longer command solely from behind castle walls--they step onto the Astral Breach Causeway in direct third-person vanguard combat, switching instantaneously as rival realms collide.\n\n"
                "Beyond the Astral Spire stand ten more realms--from the Frostbound Sanctum and Sunken Siren Abyss to the Chrono Clockwork Vault and Eternal Dawn Finale."
            }
        };
        return kDossiers;
    }

    static const std::vector<CastMember>& getCastDirectory() {
        static const std::vector<CastMember> kCast = {
            { 0, UnitType::HeroLordDave, "LORD ALDRIC", "FORTRESS COMMANDER", "CITADEL ALLIANCE",
              "Part 0 (Acts I-XII) & Part 1 Vanguard",
              "Supreme tactical commander of Aldric's Citadel. Keeps both the rear Metropolis safe and the eastern causeway unified across 240 campaign battles and the Astral Horizon.",
              0, {0,0,0,0,0}, {"","","","",""} },
            { 1, UnitType::HeroSirGalahad, "SIR GALAHAD", "KNIGHT CAPTAIN", "CITADEL ALLIANCE",
              "Part 0 (Stage 1-1 onward) & Part 1",
              "Vanguard blade of the Golden Lion order. First to hold the Eastern Gate against the Stirring Mounds and lead heavy shieldwall charges across twin-gate highways.",
              0, {0,0,0,0,0}, {"","","","",""} },
            { 2, UnitType::Miner, "GRIM IRONBEARD", "MASTER DELVER & FORGEMASTER", "IRON CRAGS GUILD",
              "Part 0 (Acts I-V) & Part 1 (1-6)",
              "Chief engineer of Sunstone mining convoys, black-powder demolition kegs, and the East-Bank Gear-Lift foundry.",
              0, {0,0,0,0,0}, {"","","","",""} },
            { 3, UnitType::HeroLadyZephyr, "LADY ZEPHYR", "ARCH-CRYOMANCER", "BOREAL SPIRE",
              "Part 0 (Stage 1-4 onward) & Part 1",
              "Master of glacial wards and tactical archive logging. First to sense the sorrow beneath Xuan Yu's Jade Rift crown.",
              0, {0,0,0,0,0}, {"","","","",""} },
            { 7, UnitType::HeroCaptainLyra, "CAPTAIN LYRA", "VALKYRIE SKY-MARSHAL", "CITADEL SKY CORPS",
              "Part 0 (Act II onward) & Part 1",
              "Commander of the airborne Valkyrie wing. Scouts high-altitude anomalies and detects the ten Rift Pillars rising beyond Stage 12-20.",
              0, {0,0,0,0,0}, {"","","","",""} },
            { 9, UnitType::HeroEmpressXuanYu, "EMPRESS XUAN YU", "LIBERATED DAWN GENERAL", "DAWN ALLIANCE",
              "Part 0 (Act V - Act XII) & Part 1",
              "Freed from Vladrik's 300-year Blood Moon Mirror at Stage 4-20. Wields the Sapphire Taiji Lotus to heal allies and purge necrotic curses.",
              1, {1,0,0,0,0}, {"DAWN INTRO VOICE","","","",""} },
            { 4, UnitType::ZombieQueen, "EMPRESS XUAN YU (CURSED)", "DAOIST SOVEREIGN OF THE JADE RIFT", "JADE SANCTUM",
              "Part 0 (Stage 1-5 & Act IV Memories)",
              "Before her liberation, Xuan Yu appeared bound in golden mourning talismans--testing Aldric's garrison to ensure they could break Vladrik's mirror.",
              1, {1,0,0,0,0}, {"SANCTUM ECHO VOICE","","","",""} },
            { 5, UnitType::OverlordBoss, "OVERLORD MALAKOR", "NECROTIC ARCH-LICH", "UNDEAD LEGIONS",
              "Part 0 (Act I Mid-Finale 1-10)",
              "Architect of the early bone-legions and Netherwell curses who marshaled the first siege against Aldric's eastern gatehouse.",
              0, {0,0,0,0,0}, {"","","","",""} },
            { 8, UnitType::VampireLordBoss, "EMPEROR VLADRIK", "SUPREME VAMPIRE PROGENITOR", "BLOOD MOON DOMINION",
              "Part 0 (Act V 5-20 through Act XII 12-20)",
              "Architect of the Blood Moon Eclipse and Sanguine Plague. Commands 70 Hypnosis Vampires and confronts the Alliance at Stage 12-20 with 48,000,000 HP.",
              2, {2,3,0,0,0}, {"VLADRIK INTRO","PHASE 2 ROAR","","",""} },
            { -1, UnitType::HeroChronoTraveler, "KARAKURI NENE", "ANCHORBORN CHRONO TRAVELER", "STARLIGHT CHRONO GUILD",
              "Stage 5-20 Cutscene & Chronicle Book",
              "Fifteen-year-old horologist from Kyoto-Zero who leaped nine centuries backward through a pocket gate--appearing amid Stage 5-20's eclipse to shatter Vladrik's ritual.",
              5, {4,5,6,7,8}, {"CARROT","GIGGLE","JUGGLE","BALANCE","PORTAL"} }
        };
        return kCast;
    }

    // -------------------------------------------------------------------------
    // PROGRESS & UNLOCK HELPERS
    // -------------------------------------------------------------------------
    static bool isKeyStoryStage(int s) {
        if (s <= 10 || s == 20 || s == 21 || s == 40 || s == 41 || s == 60) return true;
        if (s >= 61 && s <= 81) return true; // Act IV Memories + 5-1
        if (s == 100 || s == 101 || s == 120 || s == 121 || s == 140 ||
            s == 160 || s == 180 || s == 200 || s == 220 || s == 240) return true;
        return false;
    }

    static bool isTimelineNodeCleared(const TimelineNode& n, const UpgradeManager& u) {
        if (n.kind == 0) return u.isMainStageCleared(n.stageNum);
        if (n.kind == 1) return u.getSubStageClearCount() > 0;
        if (n.kind == 2) return u.isPart1StageCleared(n.part1Idx);
        return false;
    }

    static bool isTimelineNodeNext(const TimelineNode& n, const UpgradeManager& u) {
        int maxClr = u.getMaxClearedMainStage();
        if (n.kind == 0) {
            if (u.isMainStageCleared(n.stageNum)) return false;
            return (maxClr + 1 >= n.stageNum) || (n.actNum == 1 && maxClr == 0 && n.stageNum == 1);
        }
        if (n.kind == 1) {
            return u.getSubStageClearCount() == 0 && maxClr >= 100;
        }
        if (n.kind == 2) {
            return u.isPart1Unlocked() && !u.isPart1StageCleared(n.part1Idx) && (n.part1Idx <= u.part1MaxUnlocked);
        }
        return false;
    }

    static bool isMediaCardUnlocked(const MediaCard& c, const UpgradeManager& u) {
        int maxClr = u.getMaxClearedMainStage();
        if (c.kind == 0) {
            if (c.id == 0) return u.seenStage11IntroCutscene || maxClr >= 1;
            return u.seenVladCutscene || maxClr >= 100;
        }
        if (c.kind == 1) {
            if (c.part1Idx >= 0) return u.isPart1StageCleared(c.part1Idx);
            return u.isMainStageCleared(c.stageNum);
        }
        // World Panoramas: World 015 unlocked from start as welcome gallery; historical eras unlock with 1-1 cutscene or clear
        if (c.id == 0) return true;
        return u.seenStage11IntroCutscene || maxClr >= 1;
    }

    static int computeTotalClearedArchiveCount(const UpgradeManager& u, int& outTotalPossible) {
        int p0 = std::clamp(u.getMaxClearedMainStage(), 0, TOTAL_CAMPAIGN_STAGES);
        int wu = u.getSubStageClearCount();
        int p1 = 0;
        for (int i = 0; i < PART1_STAGE_COUNT; ++i) {
            if (u.isPart1StageCleared(i)) p1++;
        }
        outTotalPossible = TOTAL_CAMPAIGN_STAGES + 20 + PART1_STAGE_COUNT; // 270
        return p0 + wu + p1;
    }

    void ensureNeneBookParsed() const {
        if (neneParsed) return;
        neneParsed = true;
        neneChapters.clear();
        const std::string& raw = GetNeneChronicleLore();
        size_t pos = 0;
        while (pos < raw.size()) {
            size_t hdrStart = raw.find("=== ", pos);
            if (hdrStart == std::string::npos) break;
            size_t hdrEnd = raw.find(" ===", hdrStart + 4);
            if (hdrEnd == std::string::npos) break;
            std::string title = raw.substr(hdrStart + 4, hdrEnd - (hdrStart + 4));
            size_t bodyStart = hdrEnd + 4;
            while (bodyStart < raw.size() && (raw[bodyStart] == '\n' || raw[bodyStart] == '\r')) bodyStart++;
            size_t nextHdr = raw.find("=== ", bodyStart);
            std::string body = (nextHdr == std::string::npos)
                ? raw.substr(bodyStart)
                : raw.substr(bodyStart, nextHdr - bodyStart);
            while (!body.empty() && (body.back() == '\n' || body.back() == '\r')) body.pop_back();
            neneChapters.push_back({ std::move(title), std::move(body) });
            pos = (nextHdr == std::string::npos) ? raw.size() : nextHdr;
        }
    }

    std::vector<LogEntry> buildLogEntries(const UpgradeManager& u) const {
        std::vector<LogEntry> out;
        if (logSagaMode == LogSagaMode::Part0) {
            int maxClr = u.getMaxClearedMainStage();
            for (int s = 1; s <= maxClr; ++s) {
                int actIdx = (s - 1) / STAGES_PER_ACT;
                if (logActFilter != -1 && actIdx != logActFilter) continue;
                bool cut = (s == 1 || s == 100);
                bool boss = ((s % 20) == 0 || s == 5 || s == 10);
                if (part0Filter == Part0QuickFilter::KeyStoryAndBoss && !isKeyStoryStage(s)) continue;
                if (part0Filter == Part0QuickFilter::Cutscenes && !cut) continue;

                std::string tag = cut ? "3D CUTSCENE + STORY"
                    : (boss ? "ACT BOSS CHRONICLE"
                    : (s >= 61 && s <= 80 ? "XUAN YU MEMORY" : "CAMPAIGN CHRONICLE"));
                out.push_back({ s, -1, -1, false, cut, boss, "STAGE " + FormatStageCode(s), tag });
            }
        } else if (logSagaMode == LogSagaMode::SubStages) {
            for (int sub = 0; sub < 20; ++sub) {
                if (!u.isSubStageCleared(sub)) continue;
                int host = GetSubStageHostStageNum(sub);
                UnitType mType = static_cast<UnitType>(static_cast<int>(UnitType::SubMaiden01) + sub);
                const ExtraTroopSpec* mSpec = GetExtraTroopSpec(mType);
                std::string mName = mSpec ? std::string(mSpec->unitName) : "Wu Village Maiden";
                out.push_back({ host, sub, -1, false, false, false, "SUB " + FormatStageCode(host) + "S", mName });
            }
        } else {
            for (int i = 0; i < PART1_STAGE_COUNT; ++i) {
                if (!u.isPart1StageCleared(i)) continue;
                const Part1StageSpec& psp = GetPart1StageSpec(i);
                bool pure = (psp.kind == CampaignNodeKind::StoryNode);
                std::string tag = pure ? "STORY CHAPTER" : (psp.isBoss ? "3RD-PERSON BOSS" : "COMBAT BRIEFING");
                out.push_back({ 0, -1, i, pure, false, psp.isBoss, std::string("P1 ") + psp.code, tag });
            }
        }
        return out;
    }

    int findSelectedLogIdx(const std::vector<LogEntry>& entries) const {
        for (int i = 0; i < (int)entries.size(); ++i) {
            if (logSagaMode == LogSagaMode::Part0 && entries[i].stageNum == selectedLogStage) return i;
            if (logSagaMode == LogSagaMode::SubStages && entries[i].subStageIdx == selectedLogSubIdx) return i;
            if (logSagaMode == LogSagaMode::Part1 && entries[i].part1Idx == selectedLogPart1Idx) return i;
        }
        return entries.empty() ? -1 : 0;
    }

    void syncLogSelectionToEntries(const std::vector<LogEntry>& entries) {
        if (entries.empty()) return;
        int idx = findSelectedLogIdx(entries);
        const LogEntry& e = entries[std::max(0, idx)];
        selectedLogStage = e.stageNum;
        selectedLogSubIdx = e.subStageIdx;
        if (e.part1Idx >= 0) selectedLogPart1Idx = e.part1Idx;
    }

    // -------------------------------------------------------------------------
    // DRAWING HELPERS (BOTTOM-UP GDI+ TEXTURE COORDS & CRISP MEDALLIONS)
    // -------------------------------------------------------------------------
    static void drawTextureBottomUp(GLuint texId, float x, float y, float w, float h, float alpha = 1.0f) {
        if (!texId) return;
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindTexture(GL_TEXTURE_2D, texId);
        glColor4f(1.0f, 1.0f, 1.0f, alpha);
        glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 1.0f); glVertex2f(x, y);
        glTexCoord2f(1.0f, 1.0f); glVertex2f(x + w, y);
        glTexCoord2f(1.0f, 0.0f); glVertex2f(x + w, y + h);
        glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y + h);
        glEnd();
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
    }

    static UnitType unitTypeForSpeakerId(int speakerId) {
        switch (speakerId) {
            case 0:  return UnitType::HeroLordDave;
            case 1:  return UnitType::HeroSirGalahad;
            case 2:  return UnitType::Miner;
            case 3:  return UnitType::HeroLadyZephyr;
            case 4:  return UnitType::ZombieQueen;
            case 7:  return UnitType::HeroCaptainLyra;
            case 9:  return UnitType::HeroEmpressXuanYu;
            default: return UnitType::Knight;
        }
    }

    static Color4 speakerAccentColor(int speakerId) {
        switch (speakerId) {
            case 0:  return Color4(0.98f, 0.80f, 0.30f); // Lord Aldric - Royal Gold
            case 1:  return Color4(0.45f, 0.85f, 1.00f); // Sir Galahad - Azure Steel
            case 2:  return Color4(0.95f, 0.65f, 0.25f); // Grim - Amber Forge
            case 3:  return Color4(0.55f, 0.94f, 1.00f); // Zephyr - Frost Cyan
            case 4:  return Color4(0.84f, 0.56f, 1.00f); // Xuan Yu (Cursed) - Jade/Violet
            case 5:  return Color4(0.76f, 0.38f, 0.96f); // Malakor - Nether Violet
            case 6:  return Color4(0.66f, 0.44f, 0.98f); // Vaelgor - Lich Indigo
            case 7:  return Color4(0.58f, 0.98f, 0.82f); // Lyra - Sky Mint
            case 8:  return Color4(1.00f, 0.34f, 0.46f); // Vladrik - Crimson Blood
            case 9:  return Color4(0.42f, 0.96f, 0.78f); // Xuan Yu (Dawn) - Jade Dawn
            default: return Color4(0.96f, 0.72f, 0.94f); // Nene - Chrono Rose
        }
    }

    static void drawSpeakerAvatar(int speakerId, float x, float y, float sz, float scale, bool sealed = false) {
        Color4 col = sealed ? Color4(0.35f, 0.40f, 0.52f) : speakerAccentColor(speakerId);
        UIRenderer::drawRect(x, y, sz, sz, Color4(0.06f, 0.08f, 0.14f, 0.96f), true, col);

        if (sealed) {
            UIRenderer::drawStringCentered("?", x + sz * 0.5f, y + sz * 0.32f, std::max(10.0f, sz * 0.36f), Color4(0.62f, 0.68f, 0.80f));
            return;
        }

        GLuint tex = 0;
        if (speakerId == 0 || speakerId == 1 || speakerId == 2 || speakerId == 3 ||
            speakerId == 4 || speakerId == 7 || speakerId == 9) {
            UnitType ut = unitTypeForSpeakerId(speakerId);
            tex = IsGeneralUnitType(ut)
                ? AvatarLoader::getOrBakeGeneralPortraitTexture(ut, 0, 0, false)
                : AvatarLoader::getOrLoadCustomAvatarTexture(ut);
        }

        if (tex) {
            drawTextureBottomUp(tex, x + 2.0f, y + 2.0f, sz - 4.0f, sz - 4.0f, 1.0f);
            UIRenderer::drawRect(x, y, sz, sz, Color4(0, 0, 0, 0), true, col);
        } else {
            const char* code = "HVU";
            if (speakerId == 5) code = "MK";
            else if (speakerId == 6) code = "VG";
            else if (speakerId == 8) code = "VL";
            else if (speakerId < 0) code = "KN";
            UIRenderer::drawRect(x + 3.0f, y + 3.0f, sz - 6.0f, sz - 6.0f,
                                 Color4(col.r * 0.22f, col.g * 0.22f, col.b * 0.22f, 0.95f), false);
            UIRenderer::drawStringCentered(code, x + sz * 0.5f, y + sz * 0.33f,
                                           std::max(8.5f, sz * 0.30f), col);
        }
    }

    static void beginScissor(float x, float y, float w, float h, int screenH) {
        int sx = std::max(0, (int)std::floor(x));
        int sy = std::max(0, screenH - (int)std::ceil(y + h));
        int sw = std::max(1, (int)std::ceil(w));
        int sh = std::max(1, (int)std::ceil(h));
        glEnable(GL_SCISSOR_TEST);
        glScissor(sx, sy, sw, sh);
    }

    static void drawButton(const Rect& r, const std::string& label, bool active, bool hovered,
                           float fontSize, Color4 activeBg, Color4 activeBorder,
                           Color4 idleBg = Color4(0.08f, 0.11f, 0.18f, 0.96f),
                           Color4 idleBorder = Color4(0.32f, 0.42f, 0.62f, 0.88f)) {
        Color4 bg = active ? activeBg : (hovered ? Color4(idleBg.r + 0.06f, idleBg.g + 0.07f, idleBg.b + 0.10f, 0.98f) : idleBg);
        Color4 bd = active ? activeBorder : (hovered ? Color4(0.75f, 0.85f, 1.0f, 0.95f) : idleBorder);
        UIRenderer::drawRect(r.x, r.y, r.w, r.h, bg, true, bd);
        UIRenderer::drawStringCentered(label, r.x + r.w * 0.5f, r.y + (r.h - fontSize * 1.1f) * 0.5f,
                                       fontSize, active ? Color4(1.0f, 0.96f, 0.84f) : Color4(0.88f, 0.92f, 0.98f));
    }

    // -------------------------------------------------------------------------
    // GEOMETRY COMPUTATION
    // -------------------------------------------------------------------------
    struct TopLayout {
        float scale;
        float topH;
        Rect backBtn;
        Rect tabBtns[4];
        Rect progPill;
        Rect body;
    };

    TopLayout computeTopLayout(int screenW, int screenH) const {
        TopLayout T{};
        T.scale = std::clamp(std::min((float)screenW / 1280.0f, (float)screenH / 720.0f), 0.75f, 1.35f);
        float s = T.scale;
        T.topH = 58.0f * s;
        T.backBtn = { 16.0f * s, 11.0f * s, 132.0f * s, 36.0f * s };

        float rightReserve = 228.0f * s;
        T.progPill = { (float)screenW - rightReserve - 16.0f * s, 10.0f * s, rightReserve, 38.0f * s };

        float tabsLeft = 368.0f * s;
        float tabsRight = T.progPill.x - 16.0f * s;
        float gap = 8.0f * s;
        float availW = std::max(320.0f * s, tabsRight - tabsLeft);
        float tabW = std::min(168.0f * s, (availW - 3.0f * gap) * 0.25f);
        float totalTabsW = tabW * 4.0f + gap * 3.0f;
        float startX = tabsLeft + std::max(0.0f, (availW - totalTabsW) * 0.5f);
        for (int i = 0; i < 4; ++i) {
            T.tabBtns[i] = { startX + (float)i * (tabW + gap), 11.0f * s, tabW, 36.0f * s };
        }
        T.body = { 18.0f * s, T.topH + 12.0f * s, (float)screenW - 36.0f * s, (float)screenH - T.topH - 24.0f * s };
        return T;
    }

    // Tab 0 Geometry
    struct TimelineGeom {
        Rect jumpBtns[4];
        Rect panLeftBtn, panRightBtn;
        Rect mapCanvas;
        float nodeW, nodeH, nodeGap;
        float spineY, branchY;
        Rect drawer;
        Rect drawerCover;
        Rect btnOpenLogs, btnWatchDlg, btnWatchCut;
    };

    TimelineGeom computeTimelineGeom(const TopLayout& T) const {
        TimelineGeom G{};
        float s = T.scale;
        float bx = T.body.x, by = T.body.y, bw = T.body.w, bh = T.body.h;

        float barH = 32.0f * s;
        float jW = 148.0f * s;
        float jGap = 8.0f * s;
        for (int i = 0; i < 4; ++i) {
            G.jumpBtns[i] = { bx + (float)i * (jW + jGap), by, jW, barH };
        }
        G.panRightBtn = { bx + bw - 38.0f * s, by, 38.0f * s, barH };
        G.panLeftBtn  = { G.panRightBtn.x - 44.0f * s, by, 38.0f * s, barH };

        float mapTop = by + barH + 10.0f * s;
        float drawerH = std::clamp(bh * 0.36f, 195.0f * s, 252.0f * s);
        float mapH = std::max(180.0f * s, bh - barH - drawerH - 22.0f * s);
        G.mapCanvas = { bx, mapTop, bw, mapH };

        G.nodeW = 192.0f * s;
        G.nodeH = std::clamp(mapH * 0.38f, 92.0f * s, 120.0f * s);
        G.nodeGap = 34.0f * s;
        G.spineY = mapTop + mapH * 0.14f;
        G.branchY = G.spineY + G.nodeH + 26.0f * s;

        G.drawer = { bx, mapTop + mapH + 12.0f * s, bw, drawerH };
        float covH = drawerH - 24.0f * s;
        G.drawerCover = { G.drawer.x + 14.0f * s, G.drawer.y + 12.0f * s, std::min(240.0f * s, covH * 1.45f), covH };

        float actW = 205.0f * s;
        float actX = G.drawer.x + G.drawer.w - actW - 16.0f * s;
        float actH = 34.0f * s;
        G.btnOpenLogs = { actX, G.drawer.y + 22.0f * s, actW, actH };
        G.btnWatchDlg = { actX, G.drawer.y + 64.0f * s, actW, actH };
        G.btnWatchCut = { actX, G.drawer.y + 106.0f * s, actW, actH };
        return G;
    }

    static std::vector<Rect> computeTimelineNodeRects(const TimelineGeom& G, float scrollX) {
        const auto& nodes = getTimelineNodes();
        std::vector<Rect> rects(nodes.size());
        float curX = G.mapCanvas.x + 28.0f - scrollX;
        float lastSpineX = curX;
        for (size_t i = 0; i < nodes.size(); ++i) {
            if (nodes[i].isBranch) {
                // Position Wu branch card underneath Act VI (previous spine node)
                rects[i] = { lastSpineX, G.branchY, G.nodeW, G.nodeH };
            } else {
                rects[i] = { curX, G.spineY, G.nodeW, G.nodeH };
                lastSpineX = curX;
                curX += G.nodeW + G.nodeGap;
            }
        }
        return rects;
    }

    static float computeTimelineMaxScrollX(const TimelineGeom& G) {
        const auto& nodes = getTimelineNodes();
        int spineCount = 0;
        for (const auto& n : nodes) if (!n.isBranch) spineCount++;
        float totalW = 56.0f + (float)spineCount * G.nodeW + (float)std::max(0, spineCount - 1) * G.nodeGap;
        return std::max(0.0f, totalW - G.mapCanvas.w);
    }

    // Tab 1 Geometry
    struct LogsGeom {
        Rect leftPane;
        Rect sagaBtns[3];
        Rect quickBtns[3];
        Rect actBtns[13]; // 0 = ALL, 1..12 = Act I..XII
        Rect listBox;
        Rect listScrollTrack;
        Rect rightPane;
        Rect hdrBox;
        Rect introBtn, vicBtn, prevBtn, nextBtn, watchDlgBtn, watchCutBtn;
        Rect transcriptBox;
        Rect transcriptScrollTrack;
    };

    LogsGeom computeLogsGeom(const TopLayout& T) const {
        LogsGeom G{};
        float s = T.scale;
        float bx = T.body.x, by = T.body.y, bw = T.body.w, bh = T.body.h;

        float leftW = std::clamp(bw * 0.32f, 300.0f * s, 410.0f * s);
        G.leftPane = { bx, by, leftW, bh };
        G.rightPane = { bx + leftW + 14.0f * s, by, bw - leftW - 14.0f * s, bh };

        // Saga mode pills inside leftPane
        float pad = 12.0f * s;
        float innerW = leftW - pad * 2.0f;
        float sGap = 6.0f * s;
        float sBtnW = (innerW - 2.0f * sGap) / 3.0f;
        for (int i = 0; i < 3; ++i) {
            G.sagaBtns[i] = { G.leftPane.x + pad + (float)i * (sBtnW + sGap), G.leftPane.y + 12.0f * s, sBtnW, 28.0f * s };
        }

        float listTop = G.leftPane.y + 48.0f * s;
        if (logSagaMode == LogSagaMode::Part0) {
            float qBtnW = (innerW - 2.0f * sGap) / 3.0f;
            for (int i = 0; i < 3; ++i) {
                G.quickBtns[i] = { G.leftPane.x + pad + (float)i * (qBtnW + sGap), listTop, qBtnW, 24.0f * s };
            }
            float actY0 = listTop + 30.0f * s;
            float aGap = 4.0f * s;
            // Row 1: ALL + I..VI (7 chips), Row 2: VII..XII (6 chips)
            float aW1 = (innerW - 6.0f * aGap) / 7.0f;
            for (int i = 0; i < 7; ++i) {
                G.actBtns[i] = { G.leftPane.x + pad + (float)i * (aW1 + aGap), actY0, aW1, 22.0f * s };
            }
            float aW2 = (innerW - 5.0f * aGap) / 6.0f;
            for (int i = 0; i < 6; ++i) {
                G.actBtns[7 + i] = { G.leftPane.x + pad + (float)i * (aW2 + aGap), actY0 + 26.0f * s, aW2, 22.0f * s };
            }
            listTop = actY0 + 56.0f * s;
        }

        G.listBox = { G.leftPane.x + pad, listTop, innerW - 10.0f * s, (G.leftPane.y + G.leftPane.h - 12.0f * s) - listTop };
        G.listScrollTrack = { G.listBox.x + G.listBox.w + 4.0f * s, G.listBox.y, 6.0f * s, G.listBox.h };

        // Right Pane: Header Box + Transcript Box
        float rPad = 14.0f * s;
        float rInnerW = G.rightPane.w - rPad * 2.0f;
        float hdrH = 146.0f * s;
        G.hdrBox = { G.rightPane.x + rPad, G.rightPane.y + 12.0f * s, rInnerW, hdrH };

        float btnY = G.hdrBox.y + hdrH - 36.0f * s;
        float btnH = 28.0f * s;
        float smallW = 86.0f * s;
        G.introBtn = { G.hdrBox.x + 12.0f * s, btnY, smallW, btnH };
        G.vicBtn   = { G.introBtn.x + smallW + 6.0f * s, btnY, smallW, btnH };
        G.prevBtn  = { G.vicBtn.x + smallW + 14.0f * s, btnY, 64.0f * s, btnH };
        G.nextBtn  = { G.prevBtn.x + 68.0f * s, btnY, 64.0f * s, btnH };

        float cutW = 152.0f * s;
        float dlgW = 152.0f * s;
        G.watchCutBtn = { G.hdrBox.x + G.hdrBox.w - cutW - 12.0f * s, btnY, cutW, btnH };
        G.watchDlgBtn = { G.watchCutBtn.x - dlgW - 8.0f * s, btnY, dlgW, btnH };

        float trTop = G.hdrBox.y + hdrH + 10.0f * s;
        G.transcriptBox = { G.rightPane.x + rPad, trTop, rInnerW - 12.0f * s, (G.rightPane.y + G.rightPane.h - 12.0f * s) - trTop };
        G.transcriptScrollTrack = { G.transcriptBox.x + G.transcriptBox.w + 5.0f * s, G.transcriptBox.y, 7.0f * s, G.transcriptBox.h };
        return G;
    }

    // Tab 2 Geometry
    struct GalleryGeom {
        Rect filterBtns[4];
        Rect gridBox;
        Rect scrollTrack;
        int cols;
        float cardW, cardH, gap;
    };

    GalleryGeom computeGalleryGeom(const TopLayout& T) const {
        GalleryGeom G{};
        float s = T.scale;
        float bx = T.body.x, by = T.body.y, bw = T.body.w, bh = T.body.h;
        float fW = 148.0f * s, fH = 30.0f * s, fGap = 8.0f * s;
        for (int i = 0; i < 4; ++i) {
            G.filterBtns[i] = { bx + (float)i * (fW + fGap), by, fW, fH };
        }
        G.gridBox = { bx, by + fH + 12.0f * s, bw - 14.0f * s, bh - fH - 12.0f * s };
        G.scrollTrack = { G.gridBox.x + G.gridBox.w + 6.0f * s, G.gridBox.y, 8.0f * s, G.gridBox.h };
        G.cols = (G.gridBox.w >= 960.0f * s) ? 3 : 2;
        G.gap = 14.0f * s;
        G.cardW = (G.gridBox.w - G.gap * (float)(G.cols - 1)) / (float)G.cols;
        G.cardH = std::clamp(G.cardW * 0.72f, 220.0f * s, 305.0f * s);
        return G;
    }

    std::vector<int> getVisibleMediaIndices() const {
        const auto& cards = getMediaCards();
        std::vector<int> out;
        for (int i = 0; i < (int)cards.size(); ++i) {
            if (mediaFilter == MediaFilter::Cinematics && cards[i].kind != 0) continue;
            if (mediaFilter == MediaFilter::StoryReels && cards[i].kind != 1) continue;
            if (mediaFilter == MediaFilter::Panoramas && cards[i].kind != 2) continue;
            out.push_back(i);
        }
        return out;
    }

    // Tab 3 Geometry
    struct LoreGeom {
        Rect leftPane, rightPane;
        Rect catBtns[3];
        Rect listBox, listScrollTrack;
        Rect readerHdr, bodyBox, bodyScrollTrack;
        Rect voiceBtns[5];
    };

    LoreGeom computeLoreGeom(const TopLayout& T) const {
        LoreGeom G{};
        float s = T.scale;
        float bx = T.body.x, by = T.body.y, bw = T.body.w, bh = T.body.h;
        float leftW = std::clamp(bw * 0.33f, 300.0f * s, 420.0f * s);
        G.leftPane = { bx, by, leftW, bh };
        G.rightPane = { bx + leftW + 14.0f * s, by, bw - leftW - 14.0f * s, bh };

        float pad = 12.0f * s;
        float innerW = leftW - pad * 2.0f;
        float cGap = 6.0f * s;
        float cW = (innerW - 2.0f * cGap) / 3.0f;
        for (int i = 0; i < 3; ++i) {
            G.catBtns[i] = { G.leftPane.x + pad + (float)i * (cW + cGap), G.leftPane.y + 12.0f * s, cW, 30.0f * s };
        }
        float listTop = G.leftPane.y + 52.0f * s;
        G.listBox = { G.leftPane.x + pad, listTop, innerW - 10.0f * s, (G.leftPane.y + G.leftPane.h - 12.0f * s) - listTop };
        G.listScrollTrack = { G.listBox.x + G.listBox.w + 4.0f * s, G.listBox.y, 6.0f * s, G.listBox.h };

        float rPad = 16.0f * s;
        float rInnerW = G.rightPane.w - rPad * 2.0f;
        float hdrH = 126.0f * s;
        G.readerHdr = { G.rightPane.x + rPad, G.rightPane.y + 12.0f * s, rInnerW, hdrH };
        float bTop = G.readerHdr.y + hdrH + 12.0f * s;
        G.bodyBox = { G.rightPane.x + rPad, bTop, rInnerW - 12.0f * s, (G.rightPane.y + G.rightPane.h - 12.0f * s) - bTop };
        G.bodyScrollTrack = { G.bodyBox.x + G.bodyBox.w + 5.0f * s, G.bodyBox.y, 7.0f * s, G.bodyBox.h };

        float vW = 104.0f * s, vH = 26.0f * s, vGap = 6.0f * s;
        float vX0 = G.readerHdr.x + 112.0f * s;
        float vY = G.readerHdr.y + hdrH - vH - 10.0f * s;
        for (int i = 0; i < 5; ++i) {
            G.voiceBtns[i] = { vX0 + (float)i * (vW + vGap), vY, vW, vH };
        }
        return G;
    }

    // -------------------------------------------------------------------------
    // CACHE REBUILDERS
    // -------------------------------------------------------------------------
    void ensureTranscriptCache(const LogEntry& entry, float wrapW, float scale) const {
        int m = static_cast<int>(logSagaMode);
        bool sameKey = (cachedKeyMode == m &&
                        cachedKeyStage == entry.stageNum &&
                        cachedKeySub == entry.subStageIdx &&
                        cachedKeyP1 == entry.part1Idx &&
                        cachedKeyPost == logViewingPost);
        if (!sameKey) {
            cachedKeyMode = m;
            cachedKeyStage = entry.stageNum;
            cachedKeySub = entry.subStageIdx;
            cachedKeyP1 = entry.part1Idx;
            cachedKeyPost = logViewingPost;
            cachedWrapWidth = -1.0f;
            if (logSagaMode == LogSagaMode::Part1 && entry.part1Idx >= 0) {
                StoryDialogueView::populatePart1DialogueDetails(entry.part1Idx, entry.isPart1Story,
                                                                cachedHeader, cachedObjective, cachedCast, cachedLines);
            } else {
                StoryDialogueView::populateDialogueDetails(entry.stageNum, logViewingPost,
                                                           (entry.subStageIdx >= 0), entry.subStageIdx,
                                                           cachedHeader, cachedObjective, cachedCast, cachedLines);
            }
        }
        if (std::abs(cachedWrapWidth - wrapW) > 1.0f || std::abs(cachedScale - scale) > 0.01f) {
            cachedWrapWidth = wrapW;
            cachedScale = scale;
            cachedCards.clear();
            float curY = 0.0f;
            float cardGap = 10.0f * scale;
            float textFont = 10.2f * scale;
            float lineH = textFont * 1.44f;
            float textMaxW = std::max(120.0f, wrapW - 86.0f * scale);

            for (size_t i = 0; i < cachedLines.size(); ++i) {
                const auto& dl = cachedLines[i];
                std::string full = dl.line1;
                if (!dl.line2.empty()) full += " " + dl.line2;
                WrappedDialogueCard card;
                card.wrappedLines = UIRenderer::wrapTextLines(full, textMaxW, textFont);
                float bodyH = std::max(lineH, (float)card.wrappedLines.size() * lineH);
                card.h = std::max(72.0f * scale, 46.0f * scale + bodyH + 14.0f * scale);
                card.y = curY;

                if (dl.speakerId == 4 || dl.speakerId == 9) card.voiceId = 1;
                else if (dl.speakerId == 8) card.voiceId = (cachedKeyStage == 240 ? 3 : 2);
                else card.voiceId = 0;

                if (card.voiceId > 0) {
                    card.voiceBtn = { wrapW - 92.0f * scale, curY + 8.0f * scale, 78.0f * scale, 22.0f * scale };
                }
                cachedCards.push_back(std::move(card));
                curY += cachedCards.back().h + cardGap;
            }
            cachedCardsTotalH = curY;
        }
    }

    void ensureLoreBodyCache(int itemIdx, const std::string& rawBody, float wrapW, float scale) const {
        int cInt = static_cast<int>(loreCat);
        if (cachedLoreCatInt == cInt && cachedLoreItemIdx == itemIdx &&
            std::abs(cachedLoreBodyW - wrapW) < 1.0f && std::abs(cachedLoreScale - scale) < 0.01f) {
            return;
        }
        cachedLoreCatInt = cInt;
        cachedLoreItemIdx = itemIdx;
        cachedLoreBodyW = wrapW;
        cachedLoreScale = scale;
        float fontSz = 10.6f * scale;
        cachedLoreWrapped = UIRenderer::wrapTextLines(rawBody, std::max(120.0f, wrapW - 12.0f * scale), fontSz);
        cachedLoreContentH = (float)cachedLoreWrapped.size() * (fontSz * 1.48f) + 20.0f * scale;
    }

    // -------------------------------------------------------------------------
    // SCROLLBAR HELPER
    // -------------------------------------------------------------------------
    static void drawVerticalScrollbar(const Rect& track, float scrollY, float maxScrollY, Color4 thumbCol) {
        if (maxScrollY <= 1.0f) return;
        UIRenderer::drawRect(track.x, track.y, track.w, track.h, Color4(0.10f, 0.13f, 0.20f, 0.88f), false);
        float ratio = track.h / (track.h + maxScrollY);
        float thumbH = std::max(28.0f, track.h * ratio);
        float thumbY = track.y + (scrollY / maxScrollY) * (track.h - thumbH);
        UIRenderer::drawRect(track.x, thumbY, track.w, thumbH, thumbCol, false);
    }

public:
    int consumeVoiceId() {
        int v = pendingVoiceId;
        pendingVoiceId = 0;
        return v;
    }

    bool consumeClickSfx() {
        bool v = pendingClickSfx;
        pendingClickSfx = false;
        return v;
    }

    bool isDraggingAny() const {
        return isDraggingTimeline || isDraggingLogList || isDraggingTranscript ||
               isDraggingGallery || isDraggingLoreList || isDraggingLoreBody;
    }

    void openForSession(const UpgradeManager* upgrades) {
        isDraggingTimeline = isDraggingLogList = isDraggingTranscript = false;
        isDraggingGallery = isDraggingLoreList = isDraggingLoreBody = false;
        lightboxArtIdx = -1;
        cachedKeyMode = -1; // Force refresh so newly cleared stages/lines appear immediately

        if (!upgrades) return;
        int maxClr = upgrades->getMaxClearedMainStage();
        if (!hasOpenedOnce) {
            hasOpenedOnce = true;
            activeTab = SectionTab::Timeline;

            // Point Timeline to latest cleared milestone (or node 0)
            const auto& nodes = getTimelineNodes();
            int bestIdx = 0;
            for (int i = 0; i < (int)nodes.size(); ++i) {
                if (isTimelineNodeCleared(nodes[i], *upgrades)) bestIdx = i;
            }
            selectedTimelineIdx = bestIdx;

            if (maxClr >= 1) {
                selectedLogStage = maxClr;
            } else {
                selectedLogStage = 1;
            }
        } else {
            if (selectedLogStage > std::max(1, maxClr)) {
                selectedLogStage = std::max(1, maxClr);
            }
        }
    }

    // -------------------------------------------------------------------------
    // RENDER
    // -------------------------------------------------------------------------
    void render(int screenW, int screenH, float animTime, const UpgradeManager& upgrades) {
        // Pre-bake speaker General 128x128 front-facing portraits BEFORE drawing backdrop
        static const UnitType kSpeakerGens[5] = {
            UnitType::HeroLordDave, UnitType::HeroSirGalahad, UnitType::HeroLadyZephyr,
            UnitType::HeroCaptainLyra, UnitType::HeroEmpressXuanYu
        };
        int bakedSpk = 0;
        for (int i = 0; i < 5 && bakedSpk < 2; i++) {
            if (AvatarLoader::getOrBakeGeneralPortraitTexture(kSpeakerGens[i], screenW, screenH, false) == 0) {
                if (AvatarLoader::getOrBakeGeneralPortraitTexture(kSpeakerGens[i], screenW, screenH, true) != 0) {
                    bakedSpk++;
                }
            }
        }
        Renderer3D::setup2DProjection(screenW, screenH);
        TopLayout T = computeTopLayout(screenW, screenH);
        float s = T.scale;

        // 1. Deep Obsidian-Celestial Backdrop + Animated Starlight Motes
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.035f, 0.045f, 0.082f, 1.0f));
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH * 0.42f, Color4(0.07f, 0.06f, 0.14f, 0.48f));
        for (int i = 0; i < 24; ++i) {
            float seed = (float)i * 2.137f;
            float px = std::fmod(seed * 241.3f + std::sin(animTime * 0.25f + seed) * 20.0f, (float)screenW);
            float py = std::fmod(seed * 137.9f + animTime * (6.0f + (float)(i % 4) * 3.0f), (float)screenH);
            float sz = (1.5f + (float)(i % 3) * 0.8f) * s;
            float alpha = 0.14f + 0.16f * std::sin(animTime * 1.8f + seed * 2.0f);
            Color4 starCol = (i % 3 == 0) ? Color4(0.98f, 0.82f, 0.36f, alpha) : Color4(0.56f, 0.86f, 1.0f, alpha);
            UIRenderer::drawRect(px, py, sz, sz, starCol);
        }

        // 2. Top Navigation Bar
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, T.topH, Color4(0.045f, 0.055f, 0.105f, 0.98f));
        UIRenderer::drawRect(0.0f, T.topH - 2.0f, (float)screenW, 2.0f, Color4(0.96f, 0.77f, 0.26f, 0.82f));

        drawButton(T.backBtn, "< MAIN MENU", false, T.backBtn.contains(hoverX, hoverY),
                   9.5f * s, Color4(0.24f, 0.18f, 0.08f), Color4(0.98f, 0.82f, 0.34f),
                   Color4(0.09f, 0.13f, 0.21f, 0.96f), Color4(0.45f, 0.58f, 0.82f));

        UIRenderer::drawString("ROYAL CHRONICLE ARCHIVE", T.backBtn.x + T.backBtn.w + 16.0f * s, 12.0f * s,
                               13.5f * s, Color4(0.98f, 0.90f, 0.54f));
        UIRenderer::drawString("SAGA TIMELINE / LOGS / CINEMA / LORE", T.backBtn.x + T.backBtn.w + 16.0f * s, 34.0f * s,
                               7.6f * s, Color4(0.62f, 0.78f, 0.96f));

        static const char* kTabNames[4] = {
            "[1] TIMELINE", "[2] STORY LOGS", "[3] CINEMA & GALLERY", "[4] LORE LIBRARY"
        };
        for (int i = 0; i < 4; ++i) {
            bool act = (static_cast<int>(activeTab) == i);
            bool hov = T.tabBtns[i].contains(hoverX, hoverY);
            drawButton(T.tabBtns[i], kTabNames[i], act, hov, 9.0f * s,
                       Color4(0.22f, 0.16f, 0.36f, 0.98f), Color4(1.0f, 0.84f, 0.36f),
                       Color4(0.08f, 0.11f, 0.18f, 0.95f), Color4(0.32f, 0.42f, 0.62f));
            if (act) {
                UIRenderer::drawRect(T.tabBtns[i].x + 6.0f * s, T.tabBtns[i].y + T.tabBtns[i].h - 3.0f,
                                     T.tabBtns[i].w - 12.0f * s, 3.0f, Color4(1.0f, 0.86f, 0.38f));
            }
        }

        // Completion Telemetry Pill
        int totalPossible = 270;
        int clearedCount = computeTotalClearedArchiveCount(upgrades, totalPossible);
        float pct = (totalPossible > 0) ? ((float)clearedCount / (float)totalPossible) : 0.0f;
        UIRenderer::drawRect(T.progPill.x, T.progPill.y, T.progPill.w, T.progPill.h,
                             Color4(0.07f, 0.10f, 0.18f, 0.96f), true, Color4(0.46f, 0.64f, 0.92f));
        char progBuf[64];
        std::snprintf(progBuf, sizeof(progBuf), "CHRONICLES %d / %d (%d%%)", clearedCount, totalPossible, (int)std::round(pct * 100.0f));
        UIRenderer::drawString(progBuf, T.progPill.x + 10.0f * s, T.progPill.y + 6.0f * s, 8.2f * s, Color4(0.92f, 0.96f, 1.0f));
        UIRenderer::drawMeter(T.progPill.x + 10.0f * s, T.progPill.y + 23.0f * s, T.progPill.w - 20.0f * s, 8.0f * s,
                              pct, Color4(0.36f, 0.92f, 0.72f), Color4(0.04f, 0.06f, 0.11f));

        // 3. Render Active Tab
        if (activeTab == SectionTab::Timeline) {
            renderTimelineTab(screenW, screenH, T, upgrades);
        } else if (activeTab == SectionTab::StoryLogs) {
            renderStoryLogsTab(screenW, screenH, T, upgrades);
        } else if (activeTab == SectionTab::CinemaGallery) {
            renderCinemaGalleryTab(screenW, screenH, T, upgrades);
        } else {
            renderLoreLibraryTab(screenW, screenH, T, upgrades);
        }

        // 4. Full-Screen Panorama Lightbox Overlay (if open)
        if (lightboxArtIdx >= 0) {
            renderLightboxOverlay(screenW, screenH, s);
        }
    }

    // -------------------------------------------------------------------------
    // TAB 0: CHRONICLE TIMELINE
    // -------------------------------------------------------------------------
    void renderTimelineTab(int screenW, int screenH, const TopLayout& T, const UpgradeManager& upgrades) {
        float s = T.scale;
        TimelineGeom G = computeTimelineGeom(T);

        static const char* kJumpLabels[4] = {
            "ACTS I-V", "ACTS VI-XII", "PART 1: RIFT", "PARTS 2-11"
        };
        for (int i = 0; i < 4; ++i) {
            drawButton(G.jumpBtns[i], kJumpLabels[i], false, G.jumpBtns[i].contains(hoverX, hoverY),
                       8.4f * s, Color4(0.22f, 0.28f, 0.44f), Color4(0.96f, 0.80f, 0.34f));
        }
        UIRenderer::drawString("DRAG OR SCROLL HORIZONTALLY TO EXPLORE THE SAGA TIMELINE  |  CLICK A NODE FOR ITS DOSSIER",
                               G.jumpBtns[3].x + G.jumpBtns[3].w + 16.0f * s, G.jumpBtns[0].y + 9.0f * s,
                               8.2f * s, Color4(0.68f, 0.82f, 0.98f));
        drawButton(G.panLeftBtn, "<", false, G.panLeftBtn.contains(hoverX, hoverY), 10.5f * s,
                   Color4(0.20f, 0.28f, 0.44f), Color4(0.84f, 0.92f, 1.0f));
        drawButton(G.panRightBtn, ">", false, G.panRightBtn.contains(hoverX, hoverY), 10.5f * s,
                   Color4(0.20f, 0.28f, 0.44f), Color4(0.84f, 0.92f, 1.0f));

        // Map Canvas
        UIRenderer::drawRect(G.mapCanvas.x, G.mapCanvas.y, G.mapCanvas.w, G.mapCanvas.h,
                             Color4(0.05f, 0.065f, 0.115f, 0.96f), true, Color4(0.32f, 0.40f, 0.64f));

        timelineMaxScrollX = computeTimelineMaxScrollX(G);
        timelineScrollX = std::clamp(timelineScrollX, 0.0f, timelineMaxScrollX);

        const auto& nodes = getTimelineNodes();
        selectedTimelineIdx = std::clamp(selectedTimelineIdx, 0, (int)nodes.size() - 1);
        auto rects = computeTimelineNodeRects(G, timelineScrollX);

        beginScissor(G.mapCanvas.x + 2.0f, G.mapCanvas.y + 2.0f, G.mapCanvas.w - 4.0f, G.mapCanvas.h - 14.0f, screenH);

        // Draw chronological connector lines along spine + Wu branch connector
        int prevSpine = -1;
        for (int i = 0; i < (int)nodes.size(); ++i) {
            const auto& n = nodes[i];
            if (n.isBranch) {
                if (prevSpine >= 0) {
                    const Rect& pr = rects[prevSpine];
                    const Rect& br = rects[i];
                    float px = pr.x + pr.w * 0.5f;
                    float py = pr.y + pr.h;
                    float by2 = br.y;
                    bool branchClr = isTimelineNodeCleared(n, upgrades);
                    Color4 lc = branchClr ? Color4(0.38f, 0.92f, 0.68f, 0.85f) : Color4(0.35f, 0.42f, 0.56f, 0.55f);
                    UIRenderer::drawRect(px - 1.5f, py, 3.0f, by2 - py, lc);
                }
                continue;
            }
            if (prevSpine >= 0) {
                const Rect& a = rects[prevSpine];
                const Rect& b = rects[i];
                float x1 = a.x + a.w;
                float x2 = b.x;
                float cy = a.y + a.h * 0.5f;
                bool clearedLink = isTimelineNodeCleared(nodes[prevSpine], upgrades) && isTimelineNodeCleared(n, upgrades);
                bool riftBridge = (nodes[prevSpine].kind == 0 && n.kind == 2);
                Color4 lc = clearedLink
                    ? (riftBridge ? Color4(0.78f, 0.54f, 1.0f, 0.92f) : Color4(0.96f, 0.78f, 0.30f, 0.88f))
                    : Color4(0.28f, 0.35f, 0.50f, 0.58f);
                UIRenderer::drawRect(x1, cy - 2.0f, std::max(0.0f, x2 - x1), 4.0f, lc);
            }
            prevSpine = i;
        }

        // Draw Node Cards
        for (int i = 0; i < (int)nodes.size(); ++i) {
            const auto& n = nodes[i];
            const Rect& r = rects[i];
            if (r.x + r.w < G.mapCanvas.x - 10.0f || r.x > G.mapCanvas.x + G.mapCanvas.w + 10.0f) continue;

            bool clr = isTimelineNodeCleared(n, upgrades);
            bool nxt = isTimelineNodeNext(n, upgrades);
            bool sel = (i == selectedTimelineIdx);
            bool hov = r.contains(hoverX, hoverY);

            Color4 bg = sel ? Color4(0.18f, 0.14f, 0.34f, 0.99f)
                : (clr ? Color4(0.08f, 0.13f, 0.22f, 0.96f)
                : (nxt ? Color4(0.13f, 0.11f, 0.20f, 0.95f) : Color4(0.06f, 0.08f, 0.13f, 0.90f)));
            Color4 bd = sel ? Color4(1.0f, 0.86f, 0.36f)
                : (clr ? (n.kind == 2 ? Color4(0.42f, 0.90f, 1.0f) : Color4(0.40f, 0.92f, 0.66f))
                : (nxt ? Color4(0.96f, 0.72f, 0.30f) : (hov ? Color4(0.54f, 0.62f, 0.78f) : Color4(0.26f, 0.32f, 0.45f))));

            UIRenderer::drawRect(r.x, r.y, r.w, r.h, bg, true, bd);

            // Top status pill
            Color4 stCol = clr ? Color4(0.42f, 0.98f, 0.70f)
                : (nxt ? Color4(1.0f, 0.80f, 0.34f) : Color4(0.52f, 0.58f, 0.70f));
            const char* stTxt = (n.kind == 3) ? "FUTURE" : (clr ? "CLEARED" : (nxt ? "NEXT" : "SEALED"));
            UIRenderer::drawString(n.code, r.x + 10.0f * s, r.y + 8.0f * s, 9.4f * s,
                                   clr || nxt || sel ? Color4(1.0f, 0.92f, 0.56f) : Color4(0.62f, 0.68f, 0.80f));
            UIRenderer::drawString(stTxt, r.x + r.w - 58.0f * s, r.y + 9.0f * s, 7.6f * s, stCol);

            UIRenderer::drawString(n.era, r.x + 10.0f * s, r.y + 28.0f * s, 7.2f * s,
                                   n.kind == 2 ? Color4(0.56f, 0.92f, 1.0f) : Color4(0.76f, 0.80f, 0.94f));

            std::string shortTitle = n.title;
            if (shortTitle.size() > 22) shortTitle = shortTitle.substr(0, 19) + "...";
            UIRenderer::drawString(shortTitle, r.x + 10.0f * s, r.y + 46.0f * s, 8.6f * s,
                                   clr || nxt ? Color4(0.95f, 0.97f, 1.0f) : Color4(0.55f, 0.60f, 0.72f));

            // Mini badge / progress footer
            if (n.kind == 1) {
                char wuBuf[32];
                std::snprintf(wuBuf, sizeof(wuBuf), "MAIDENS %d / 20", upgrades.getSubStageClearCount());
                UIRenderer::drawString(wuBuf, r.x + 10.0f * s, r.y + r.h - 20.0f * s, 7.4f * s, Color4(0.96f, 0.78f, 0.42f));
            } else if (n.hasCutscene) {
                UIRenderer::drawString("* 3D CUTSCENE *", r.x + 10.0f * s, r.y + r.h - 20.0f * s, 7.4f * s, Color4(1.0f, 0.68f, 0.88f));
            } else if (n.isBoss) {
                UIRenderer::drawString("SOVEREIGN BOSS", r.x + 10.0f * s, r.y + r.h - 20.0f * s, 7.4f * s, Color4(1.0f, 0.56f, 0.56f));
            } else {
                UIRenderer::drawString(n.kind == 2 ? "12-PART CHRONICLE" : "CAMPAIGN NODE",
                                       r.x + 10.0f * s, r.y + r.h - 20.0f * s, 7.2f * s, Color4(0.58f, 0.70f, 0.86f));
            }
        }
        glDisable(GL_SCISSOR_TEST);

        // Horizontal scrollbar indicator
        if (timelineMaxScrollX > 1.0f) {
            float trackY = G.mapCanvas.y + G.mapCanvas.h - 9.0f * s;
            float trackW = G.mapCanvas.w - 24.0f * s;
            float thumbW = std::max(54.0f * s, trackW * (trackW / (trackW + timelineMaxScrollX)));
            float thumbX = G.mapCanvas.x + 12.0f * s + (timelineScrollX / timelineMaxScrollX) * (trackW - thumbW);
            UIRenderer::drawRect(G.mapCanvas.x + 12.0f * s, trackY, trackW, 5.0f * s, Color4(0.12f, 0.15f, 0.24f), false);
            UIRenderer::drawRect(thumbX, trackY, thumbW, 5.0f * s, Color4(0.96f, 0.78f, 0.34f), false);
        }

        // Bottom Selected Milestone Event Dossier
        const TimelineNode& selN = nodes[selectedTimelineIdx];
        bool selClr = isTimelineNodeCleared(selN, upgrades);
        bool selNxt = isTimelineNodeNext(selN, upgrades);

        UIRenderer::drawRect(G.drawer.x, G.drawer.y, G.drawer.w, G.drawer.h,
                             Color4(0.06f, 0.08f, 0.14f, 0.98f), true, Color4(0.58f, 0.50f, 0.84f));

        // Cover art thumbnail
        UIRenderer::drawRect(G.drawerCover.x, G.drawerCover.y, G.drawerCover.w, G.drawerCover.h,
                             Color4(0.04f, 0.05f, 0.09f), true, Color4(0.92f, 0.76f, 0.34f));
        if (selClr || selN.kind == 3 || selN.stageNum == 1) {
            GLuint covTex = AvatarLoader::getOrLoadImageTexture(selN.coverPath);
            if (covTex) {
                drawTextureBottomUp(covTex, G.drawerCover.x + 2.0f, G.drawerCover.y + 2.0f,
                                    G.drawerCover.w - 4.0f, G.drawerCover.h - 4.0f, selClr ? 1.0f : 0.45f);
            }
        } else {
            UIRenderer::drawStringCentered("CHRONICLE SEALED", G.drawerCover.x + G.drawerCover.w * 0.5f,
                                           G.drawerCover.y + G.drawerCover.h * 0.44f, 9.0f * s, Color4(0.62f, 0.68f, 0.82f));
        }

        // Center text & cast row
        float infoX = G.drawerCover.x + G.drawerCover.w + 18.0f * s;
        float infoW = std::max(180.0f, G.btnOpenLogs.x - infoX - 20.0f * s);
        std::string hdr = std::string(selN.code) + "  --  " + selN.title;
        UIRenderer::drawString(hdr, infoX, G.drawer.y + 16.0f * s, 12.2f * s, Color4(1.0f, 0.90f, 0.52f));
        UIRenderer::drawString(selN.era, infoX, G.drawer.y + 40.0f * s, 8.2f * s, Color4(0.56f, 0.90f, 1.0f));
        UIRenderer::drawWrappedString(selN.synopsis, infoX, G.drawer.y + 60.0f * s, infoW, 9.6f * s, Color4(0.90f, 0.93f, 0.98f), 1.42f);

        // Cast portraits row for cleared Part 0 / Part 1 nodes
        if (selClr && (selN.kind == 0 || selN.kind == 2)) {
            std::string dH, dO;
            std::vector<int> dCast;
            std::vector<DialogueLine> dLines;
            if (selN.kind == 0) {
                StoryDialogueView::populateDialogueDetails(selN.stageNum, false, false, -1, dH, dO, dCast, dLines);
            } else {
                const Part1StageSpec& psp = GetPart1StageSpec(selN.part1Idx);
                StoryDialogueView::populatePart1DialogueDetails(selN.part1Idx, psp.kind == CampaignNodeKind::StoryNode, dH, dO, dCast, dLines);
            }
            float avY = G.drawer.y + G.drawer.h - 48.0f * s;
            UIRenderer::drawString("FEATURED CAST:", infoX, avY + 12.0f * s, 8.0f * s, Color4(0.72f, 0.80f, 0.94f));
            float avX = infoX + 106.0f * s;
            for (size_t ci = 0; ci < dCast.size() && ci < 5; ++ci) {
                drawSpeakerAvatar(dCast[ci], avX + (float)ci * 40.0f * s, avY, 34.0f * s, s, false);
            }
        }

        // Right Action Stack
        if (selN.kind == 3) {
            UIRenderer::drawString("FUTURE EXPANSION", G.btnOpenLogs.x, G.btnOpenLogs.y + 8.0f * s, 9.2f * s, Color4(0.72f, 0.80f, 0.98f));
            UIRenderer::drawString("COMING IN UPDATES", G.btnOpenLogs.x, G.btnOpenLogs.y + 28.0f * s, 8.2f * s, Color4(0.56f, 0.68f, 0.86f));
        } else if (selClr) {
            drawButton(G.btnOpenLogs, "OPEN IN STORY LOGS", false, G.btnOpenLogs.contains(hoverX, hoverY),
                       8.8f * s, Color4(0.18f, 0.36f, 0.58f), Color4(0.56f, 0.90f, 1.0f),
                       Color4(0.12f, 0.22f, 0.38f, 0.96f), Color4(0.46f, 0.78f, 1.0f));
            if (selN.kind == 0 || selN.kind == 2) {
                drawButton(G.btnWatchDlg, "WATCH 3D DIALOGUE", false, G.btnWatchDlg.contains(hoverX, hoverY),
                           8.8f * s, Color4(0.28f, 0.20f, 0.52f), Color4(0.84f, 0.66f, 1.0f),
                           Color4(0.20f, 0.15f, 0.40f, 0.96f), Color4(0.72f, 0.56f, 1.0f));
            }
            if (selN.kind == 0 && (selN.stageNum == 1 || selN.stageNum == 100)) {
                drawButton(G.btnWatchCut, "WATCH 3D CUTSCENE", false, G.btnWatchCut.contains(hoverX, hoverY),
                           8.8f * s, Color4(0.48f, 0.18f, 0.34f), Color4(1.0f, 0.76f, 0.42f),
                           Color4(0.36f, 0.14f, 0.26f, 0.96f), Color4(0.96f, 0.66f, 0.42f));
            }
        } else {
            UIRenderer::drawRect(G.btnOpenLogs.x, G.btnOpenLogs.y, G.btnOpenLogs.w, 68.0f * s,
                                 Color4(0.08f, 0.09f, 0.15f, 0.95f), true, Color4(0.40f, 0.44f, 0.58f));
            UIRenderer::drawStringCentered(selNxt ? "NEXT MILESTONE" : "CHRONICLE SEALED",
                                           G.btnOpenLogs.x + G.btnOpenLogs.w * 0.5f, G.btnOpenLogs.y + 14.0f * s,
                                           8.8f * s, selNxt ? Color4(1.0f, 0.84f, 0.36f) : Color4(0.70f, 0.76f, 0.88f));
            std::string req = (selN.kind == 1) ? "Clear 6-1S..7-19S"
                : ((selN.kind == 2) ? ("Clear Part 1 " + std::string(selN.code))
                : ("Clear Stage " + std::string(selN.code)));
            UIRenderer::drawStringCentered(req, G.btnOpenLogs.x + G.btnOpenLogs.w * 0.5f,
                                           G.btnOpenLogs.y + 38.0f * s, 8.0f * s, Color4(0.62f, 0.74f, 0.92f));
        }
    }

    // -------------------------------------------------------------------------
    // TAB 1: STORY LOGS (SPLIT-PANE TRANSCRIPT READER)
    // -------------------------------------------------------------------------
    void renderStoryLogsTab(int screenW, int screenH, const TopLayout& T, const UpgradeManager& upgrades) {
        float s = T.scale;
        LogsGeom G = computeLogsGeom(T);

        // Left & Right Containers
        UIRenderer::drawRect(G.leftPane.x, G.leftPane.y, G.leftPane.w, G.leftPane.h,
                             Color4(0.055f, 0.07f, 0.125f, 0.96f), true, Color4(0.32f, 0.42f, 0.66f));
        UIRenderer::drawRect(G.rightPane.x, G.rightPane.y, G.rightPane.w, G.rightPane.h,
                             Color4(0.055f, 0.07f, 0.125f, 0.96f), true, Color4(0.44f, 0.48f, 0.74f));

        static const char* kSagaLbl[3] = { "PART 0", "WU SUB", "PART 1" };
        for (int i = 0; i < 3; ++i) {
            bool act = (static_cast<int>(logSagaMode) == i);
            drawButton(G.sagaBtns[i], kSagaLbl[i], act, G.sagaBtns[i].contains(hoverX, hoverY),
                       8.4f * s, Color4(0.24f, 0.18f, 0.46f), Color4(1.0f, 0.84f, 0.36f));
        }

        if (logSagaMode == LogSagaMode::Part0) {
            static const char* kQuickLbl[3] = { "ALL CLEARED", "KEY & BOSS", "CUTSCENES" };
            for (int i = 0; i < 3; ++i) {
                bool act = (static_cast<int>(part0Filter) == i);
                drawButton(G.quickBtns[i], kQuickLbl[i], act, G.quickBtns[i].contains(hoverX, hoverY),
                           7.4f * s, Color4(0.16f, 0.34f, 0.52f), Color4(0.56f, 0.90f, 1.0f));
            }
            static const char* kActRom[13] = { "ALL", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII" };
            int maxClr = upgrades.getMaxClearedMainStage();
            for (int i = 0; i < 13; ++i) {
                int actVal = i - 1;
                bool unlocked = (actVal < 0) || (maxClr >= actVal * STAGES_PER_ACT + 1);
                bool act = (logActFilter == actVal);
                Color4 bg = act ? Color4(0.32f, 0.22f, 0.56f)
                    : (unlocked ? Color4(0.09f, 0.12f, 0.20f) : Color4(0.05f, 0.06f, 0.10f));
                Color4 bd = act ? Color4(1.0f, 0.84f, 0.36f)
                    : (unlocked ? Color4(0.34f, 0.46f, 0.68f) : Color4(0.18f, 0.20f, 0.28f));
                UIRenderer::drawRect(G.actBtns[i].x, G.actBtns[i].y, G.actBtns[i].w, G.actBtns[i].h, bg, true, bd);
                UIRenderer::drawStringCentered(kActRom[i], G.actBtns[i].x + G.actBtns[i].w * 0.5f,
                                               G.actBtns[i].y + 5.0f * s, 7.2f * s,
                                               unlocked ? Color4(0.94f, 0.96f, 1.0f) : Color4(0.38f, 0.42f, 0.52f));
            }
        }

        // Left Stage List
        auto entries = buildLogEntries(upgrades);
        syncLogSelectionToEntries(entries);
        int selIdx = findSelectedLogIdx(entries);

        UIRenderer::drawRect(G.listBox.x, G.listBox.y, G.listBox.w, G.listBox.h,
                             Color4(0.035f, 0.045f, 0.085f, 0.96f), true, Color4(0.24f, 0.30f, 0.46f));

        float rowH = 54.0f * s;
        float rowGap = 6.0f * s;
        float totalListH = entries.empty() ? 0.0f : ((float)entries.size() * (rowH + rowGap) + 8.0f * s);
        logListMaxScrollY = std::max(0.0f, totalListH - G.listBox.h);
        logListScrollY = std::clamp(logListScrollY, 0.0f, logListMaxScrollY);

        if (entries.empty()) {
            const char* emptyMsg = (logSagaMode == LogSagaMode::SubStages)
                ? "NO WU SUB-STAGES CLEARED.\nRESCUE MAIDENS IN ACTS 6-7!"
                : (logSagaMode == LogSagaMode::Part1
                    ? "NO PART 1 NODES CLEARED.\nCOMPLETE PART 0 STAGE 12-20 FIRST!"
                    : "NO CLEARED STAGES IN THIS FILTER.\nCLEAR STAGE 1-1 TO BEGIN!");
            UIRenderer::drawWrappedString(emptyMsg, G.listBox.x + 14.0f * s, G.listBox.y + 40.0f * s,
                                          G.listBox.w - 28.0f * s, 8.6f * s, Color4(0.68f, 0.76f, 0.92f), 1.5f);
        } else {
            beginScissor(G.listBox.x + 1.0f, G.listBox.y + 1.0f, G.listBox.w - 2.0f, G.listBox.h - 2.0f, screenH);
            for (int i = 0; i < (int)entries.size(); ++i) {
                const auto& e = entries[i];
                float ry = G.listBox.y + 5.0f * s + (float)i * (rowH + rowGap) - logListScrollY;
                if (ry + rowH < G.listBox.y || ry > G.listBox.y + G.listBox.h) continue;

                bool isSel = (i == selIdx);
                bool hov = (hoverX >= G.listBox.x && hoverX <= G.listBox.x + G.listBox.w &&
                            hoverY >= ry && hoverY <= ry + rowH);
                Color4 bg = isSel ? Color4(0.20f, 0.15f, 0.36f, 0.98f)
                    : (hov ? Color4(0.11f, 0.15f, 0.25f, 0.96f) : Color4(0.075f, 0.10f, 0.17f, 0.95f));
                Color4 bd = isSel ? Color4(1.0f, 0.84f, 0.36f)
                    : (e.hasCutscene ? Color4(0.95f, 0.62f, 0.88f)
                    : (e.isBoss ? Color4(0.92f, 0.44f, 0.48f) : Color4(0.28f, 0.38f, 0.56f)));
                UIRenderer::drawRect(G.listBox.x + 5.0f * s, ry, G.listBox.w - 10.0f * s, rowH, bg, true, bd);

                UIRenderer::drawString(e.code, G.listBox.x + 14.0f * s, ry + 8.0f * s, 9.6f * s,
                                       isSel ? Color4(1.0f, 0.92f, 0.52f) : Color4(0.92f, 0.96f, 1.0f));
                std::string tShort = e.tag;
                if (tShort.size() > 26) tShort = tShort.substr(0, 23) + "...";
                UIRenderer::drawString(tShort, G.listBox.x + 14.0f * s, ry + 29.0f * s, 7.5f * s,
                                       e.hasCutscene ? Color4(1.0f, 0.72f, 0.92f) : Color4(0.62f, 0.82f, 0.98f));

                if (logSagaMode != LogSagaMode::Part1) {
                    bool seenI = upgrades.hasSeenStory(e.stageNum, false, (e.subStageIdx >= 0), e.subStageIdx);
                    bool seenV = upgrades.hasSeenStory(e.stageNum, true, (e.subStageIdx >= 0), e.subStageIdx);
                    std::string iv = std::string(seenI ? "[I]" : "[-]") + (seenV ? "[V]" : "[-]");
                    UIRenderer::drawString(iv, G.listBox.x + G.listBox.w - 52.0f * s, ry + 10.0f * s, 7.2f * s,
                                           Color4(0.52f, 0.94f, 0.72f));
                }
            }
            glDisable(GL_SCISSOR_TEST);
            drawVerticalScrollbar(G.listScrollTrack, logListScrollY, logListMaxScrollY, Color4(0.76f, 0.68f, 1.0f));
        }

        // Right Transcript Reader
        UIRenderer::drawRect(G.hdrBox.x, G.hdrBox.y, G.hdrBox.w, G.hdrBox.h,
                             Color4(0.08f, 0.095f, 0.17f, 0.98f), true, Color4(0.46f, 0.42f, 0.76f));
        UIRenderer::drawRect(G.transcriptBox.x, G.transcriptBox.y, G.transcriptBox.w, G.transcriptBox.h,
                             Color4(0.035f, 0.045f, 0.085f, 0.97f), true, Color4(0.28f, 0.36f, 0.56f));

        if (selIdx < 0 || entries.empty()) {
            UIRenderer::drawStringCentered("SELECT A CLEARED CHRONICLE ON THE LEFT TO READ ITS FULL TRANSCRIPT",
                                           G.transcriptBox.x + G.transcriptBox.w * 0.5f,
                                           G.transcriptBox.y + G.transcriptBox.h * 0.45f,
                                           9.6f * s, Color4(0.68f, 0.76f, 0.92f));
            return;
        }

        const LogEntry& cur = entries[selIdx];
        ensureTranscriptCache(cur, G.transcriptBox.w - 16.0f * s, s);

        // Header Content + Cast Row
        UIRenderer::drawString(cachedHeader, G.hdrBox.x + 12.0f * s, G.hdrBox.y + 10.0f * s,
                               10.8f * s, Color4(1.0f, 0.90f, 0.52f));
        float objMaxW = G.hdrBox.w - 24.0f * s - (float)std::min<size_t>(5, cachedCast.size()) * 42.0f * s;
        UIRenderer::drawWrappedString(cachedObjective, G.hdrBox.x + 12.0f * s, G.hdrBox.y + 34.0f * s,
                                      std::max(180.0f, objMaxW), 8.2f * s, Color4(0.76f, 0.88f, 1.0f), 1.38f);

        float avX0 = G.hdrBox.x + G.hdrBox.w - 12.0f * s - (float)std::min<size_t>(5, cachedCast.size()) * 40.0f * s;
        for (size_t ci = 0; ci < cachedCast.size() && ci < 5; ++ci) {
            drawSpeakerAvatar(cachedCast[ci], avX0 + (float)ci * 40.0f * s, G.hdrBox.y + 34.0f * s, 36.0f * s, s, false);
        }

        // Toolbar Buttons
        if (logSagaMode != LogSagaMode::Part1) {
            drawButton(G.introBtn, "INTRO", !logViewingPost, G.introBtn.contains(hoverX, hoverY),
                       8.0f * s, Color4(0.20f, 0.42f, 0.64f), Color4(0.60f, 0.92f, 1.0f));
            drawButton(G.vicBtn, "VICTORY", logViewingPost, G.vicBtn.contains(hoverX, hoverY),
                       8.0f * s, Color4(0.20f, 0.48f, 0.34f), Color4(0.54f, 1.0f, 0.72f));
        } else {
            UIRenderer::drawRect(G.introBtn.x, G.introBtn.y, G.introBtn.w * 2.0f + 6.0f * s, G.introBtn.h,
                                 Color4(0.16f, 0.14f, 0.34f), true, Color4(0.72f, 0.56f, 1.0f));
            UIRenderer::drawStringCentered(cur.isPart1Story ? "STORY CHAPTER" : "COMBAT BRIEFING",
                                           G.introBtn.x + G.introBtn.w + 3.0f * s, G.introBtn.y + 8.0f * s,
                                           7.8f * s, Color4(0.92f, 0.86f, 1.0f));
        }
        drawButton(G.prevBtn, "< PREV", false, G.prevBtn.contains(hoverX, hoverY), 7.8f * s,
                   Color4(0.18f, 0.24f, 0.36f), Color4(0.76f, 0.86f, 1.0f));
        drawButton(G.nextBtn, "NEXT >", false, G.nextBtn.contains(hoverX, hoverY), 7.8f * s,
                   Color4(0.18f, 0.24f, 0.36f), Color4(0.76f, 0.86f, 1.0f));

        drawButton(G.watchDlgBtn, "WATCH 3D SCENE", false, G.watchDlgBtn.contains(hoverX, hoverY),
                   8.0f * s, Color4(0.26f, 0.18f, 0.52f), Color4(0.84f, 0.66f, 1.0f),
                   Color4(0.20f, 0.14f, 0.40f), Color4(0.72f, 0.56f, 1.0f));

        if (logSagaMode == LogSagaMode::Part0 && (cur.stageNum == 1 || cur.stageNum == 100)) {
            drawButton(G.watchCutBtn, "WATCH CUTSCENE", false, G.watchCutBtn.contains(hoverX, hoverY),
                       8.0f * s, Color4(0.48f, 0.18f, 0.34f), Color4(1.0f, 0.76f, 0.42f),
                       Color4(0.36f, 0.14f, 0.26f), Color4(0.96f, 0.66f, 0.42f));
        }

        // Transcript Cards Scroll Area
        transcriptMaxScrollY = std::max(0.0f, cachedCardsTotalH + 12.0f * s - G.transcriptBox.h);
        transcriptScrollY = std::clamp(transcriptScrollY, 0.0f, transcriptMaxScrollY);

        beginScissor(G.transcriptBox.x + 1.0f, G.transcriptBox.y + 1.0f, G.transcriptBox.w - 2.0f, G.transcriptBox.h - 2.0f, screenH);
        float cardW = G.transcriptBox.w - 16.0f * s;
        float cardX = G.transcriptBox.x + 8.0f * s;
        float textFont = 10.2f * s;
        float lineH = textFont * 1.44f;

        for (size_t i = 0; i < cachedLines.size() && i < cachedCards.size(); ++i) {
            const auto& dl = cachedLines[i];
            const auto& c = cachedCards[i];
            float cy = G.transcriptBox.y + 8.0f * s + c.y - transcriptScrollY;
            if (cy + c.h < G.transcriptBox.y || cy > G.transcriptBox.y + G.transcriptBox.h) continue;

            Color4 acc = speakerAccentColor(dl.speakerId);
            UIRenderer::drawRect(cardX, cy, cardW, c.h, Color4(0.07f, 0.09f, 0.155f, 0.97f), true,
                                 Color4(acc.r * 0.65f, acc.g * 0.65f, acc.b * 0.65f, 0.88f));
            UIRenderer::drawRect(cardX, cy, 4.0f * s, c.h, acc);

            drawSpeakerAvatar(dl.speakerId, cardX + 12.0f * s, cy + 12.0f * s, 46.0f * s, s, false);

            float tx = cardX + 68.0f * s;
            UIRenderer::drawString(dl.speakerName, tx, cy + 10.0f * s, 10.0f * s, acc);
            float nameW = UIRenderer::getStringWidth(dl.speakerName, 10.0f * s);
            UIRenderer::drawString(std::string("  //  ") + dl.speakerRole, tx + nameW, cy + 11.5f * s,
                                   7.8f * s, Color4(0.64f, 0.76f, 0.92f));

            char idxBuf[24];
            std::snprintf(idxBuf, sizeof(idxBuf), "%02d/%02d", (int)i + 1, (int)cachedLines.size());
            float numX = (c.voiceId > 0) ? (cardX + c.voiceBtn.x - 50.0f * s) : (cardX + cardW - 52.0f * s);
            UIRenderer::drawString(idxBuf, numX, cy + 12.0f * s, 7.8f * s, Color4(0.76f, 0.82f, 0.96f));

            if (c.voiceId > 0) {
                Rect vb = { cardX + c.voiceBtn.x, cy + 8.0f * s, c.voiceBtn.w, c.voiceBtn.h };
                drawButton(vb, "[VOICE]", false, vb.contains(hoverX, hoverY), 7.4f * s,
                           Color4(0.24f, 0.36f, 0.56f), Color4(0.64f, 0.96f, 1.0f));
            }

            UIRenderer::drawString(StoryDialogueView::actionLabel(dl.action), tx, cy + 28.0f * s,
                                   6.8f * s, Color4(0.52f, 0.66f, 0.84f));

            float py = cy + 44.0f * s;
            for (const auto& wl : c.wrappedLines) {
                UIRenderer::drawString(wl, tx, py, textFont, Color4(0.94f, 0.96f, 1.0f));
                py += lineH;
            }
        }
        glDisable(GL_SCISSOR_TEST);
        drawVerticalScrollbar(G.transcriptScrollTrack, transcriptScrollY, transcriptMaxScrollY, Color4(0.56f, 0.88f, 1.0f));
    }

    // -------------------------------------------------------------------------
    // TAB 2: CINEMA & GALLERY
    // -------------------------------------------------------------------------
    void renderCinemaGalleryTab(int screenW, int screenH, const TopLayout& T, const UpgradeManager& upgrades) {
        float s = T.scale;
        GalleryGeom G = computeGalleryGeom(T);

        static const char* kFiltLbl[4] = { "ALL MEDIA", "3D CINEMATICS", "KEY STORY REELS", "WORLD PANORAMAS" };
        for (int i = 0; i < 4; ++i) {
            bool act = (static_cast<int>(mediaFilter) == i);
            drawButton(G.filterBtns[i], kFiltLbl[i], act, G.filterBtns[i].contains(hoverX, hoverY),
                       8.2f * s, Color4(0.24f, 0.16f, 0.44f), Color4(1.0f, 0.84f, 0.36f));
        }
        UIRenderer::drawString("CLICK ANY UNLOCKED REEL TO WATCH IN 3D OR OPEN HIGH-RES ART LIGHTBOX",
                               G.filterBtns[3].x + G.filterBtns[3].w + 18.0f * s, G.filterBtns[0].y + 8.0f * s,
                               8.2f * s, Color4(0.68f, 0.82f, 0.98f));

        UIRenderer::drawRect(G.gridBox.x, G.gridBox.y, G.gridBox.w, G.gridBox.h,
                             Color4(0.045f, 0.055f, 0.10f, 0.96f), true, Color4(0.28f, 0.36f, 0.56f));

        auto vis = getVisibleMediaIndices();
        const auto& cards = getMediaCards();
        int rows = std::max(1, ((int)vis.size() + G.cols - 1) / G.cols);
        float totalH = (float)rows * G.cardH + (float)std::max(0, rows - 1) * G.gap + 20.0f * s;
        galleryMaxScrollY = std::max(0.0f, totalH - G.gridBox.h);
        galleryScrollY = std::clamp(galleryScrollY, 0.0f, galleryMaxScrollY);

        beginScissor(G.gridBox.x + 1.0f, G.gridBox.y + 1.0f, G.gridBox.w - 2.0f, G.gridBox.h - 2.0f, screenH);
        for (int vi = 0; vi < (int)vis.size(); ++vi) {
            const MediaCard& mc = cards[vis[vi]];
            int r = vi / G.cols;
            int c = vi % G.cols;
            float cx = G.gridBox.x + 10.0f * s + (float)c * (G.cardW + G.gap);
            float cy = G.gridBox.y + 10.0f * s + (float)r * (G.cardH + G.gap) - galleryScrollY;
            if (cy + G.cardH < G.gridBox.y || cy > G.gridBox.y + G.gridBox.h) continue;

            bool unl = isMediaCardUnlocked(mc, upgrades);
            bool hov = (hoverX >= cx && hoverX <= cx + G.cardW && hoverY >= cy && hoverY <= cy + G.cardH);
            Color4 bd = unl ? (hov ? Color4(1.0f, 0.86f, 0.36f) : Color4(0.46f, 0.62f, 0.92f)) : Color4(0.25f, 0.28f, 0.38f);
            UIRenderer::drawRect(cx, cy, G.cardW, G.cardH, Color4(0.075f, 0.095f, 0.16f, 0.97f), true, bd);

            float imgH = G.cardH * 0.56f;
            UIRenderer::drawRect(cx + 6.0f * s, cy + 6.0f * s, G.cardW - 12.0f * s, imgH, Color4(0.03f, 0.04f, 0.07f));
            GLuint tex = AvatarLoader::getOrLoadImageTexture(mc.coverPath);
            if (tex) {
                drawTextureBottomUp(tex, cx + 6.0f * s, cy + 6.0f * s, G.cardW - 12.0f * s, imgH, unl ? 1.0f : 0.22f);
            }
            if (!unl) {
                UIRenderer::drawRect(cx + 6.0f * s, cy + 6.0f * s, G.cardW - 12.0f * s, imgH, Color4(0.02f, 0.03f, 0.06f, 0.65f));
                UIRenderer::drawStringCentered("LOCKED", cx + G.cardW * 0.5f, cy + imgH * 0.45f, 11.0f * s, Color4(0.82f, 0.86f, 0.96f));
            }

            Color4 badgeCol = (mc.kind == 0) ? Color4(1.0f, 0.64f, 0.86f)
                : ((mc.kind == 1) ? Color4(0.58f, 0.92f, 1.0f) : Color4(0.98f, 0.84f, 0.42f));
            UIRenderer::drawString(mc.badge, cx + 12.0f * s, cy + imgH + 14.0f * s, 7.4f * s, badgeCol);
            UIRenderer::drawString(mc.title, cx + 12.0f * s, cy + imgH + 30.0f * s, 9.2f * s,
                                   unl ? Color4(0.96f, 0.97f, 1.0f) : Color4(0.55f, 0.60f, 0.72f));
            UIRenderer::drawWrappedString(mc.subtitle, cx + 12.0f * s, cy + imgH + 50.0f * s,
                                          G.cardW - 24.0f * s, 7.6f * s, Color4(0.68f, 0.78f, 0.92f), 1.35f);

            const char* actionTxt = unl
                ? (mc.kind == 0 ? "[ PLAY 3D CUTSCENE ]" : (mc.kind == 1 ? "[ WATCH 3D DIALOGUE ]" : "[ OPEN FULL ARTWORK ]"))
                : "CLEAR CAMPAIGN STAGE TO UNLOCK";
            UIRenderer::drawString(actionTxt, cx + 12.0f * s, cy + G.cardH - 22.0f * s, 7.6f * s,
                                   unl ? Color4(0.46f, 0.98f, 0.72f) : Color4(0.58f, 0.62f, 0.74f));
        }
        glDisable(GL_SCISSOR_TEST);
        drawVerticalScrollbar(G.scrollTrack, galleryScrollY, galleryMaxScrollY, Color4(1.0f, 0.78f, 0.42f));
    }

    void renderLightboxOverlay(int screenW, int screenH, float s) const {
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)screenH, Color4(0.01f, 0.015f, 0.03f, 0.92f));
        const auto& cards = getMediaCards();
        int cardIdx = -1;
        for (int i = 0; i < (int)cards.size(); ++i) {
            if (cards[i].kind == 2 && cards[i].id == lightboxArtIdx) { cardIdx = i; break; }
        }
        if (cardIdx < 0) return;
        const MediaCard& mc = cards[cardIdx];

        float boxW = std::min(1020.0f * s, (float)screenW - 80.0f);
        float boxH = std::min(640.0f * s, (float)screenH - 60.0f);
        float bx = ((float)screenW - boxW) * 0.5f;
        float by = ((float)screenH - boxH) * 0.5f;
        UIRenderer::drawRect(bx, by, boxW, boxH, Color4(0.06f, 0.075f, 0.13f, 0.99f), true, Color4(0.98f, 0.82f, 0.36f));

        float imgH = boxH - 104.0f * s;
        GLuint tex = AvatarLoader::getOrLoadImageTexture(mc.coverPath);
        if (tex) {
            drawTextureBottomUp(tex, bx + 16.0f * s, by + 16.0f * s, boxW - 32.0f * s, imgH, 1.0f);
        }

        UIRenderer::drawString(mc.title, bx + 20.0f * s, by + imgH + 26.0f * s, 12.0f * s, Color4(1.0f, 0.90f, 0.52f));
        UIRenderer::drawString(mc.subtitle, bx + 20.0f * s, by + imgH + 52.0f * s, 9.0f * s, Color4(0.84f, 0.90f, 0.98f));

        Rect closeR = { bx + boxW - 126.0f * s, by + boxH - 44.0f * s, 108.0f * s, 30.0f * s };
        Rect prevR  = { closeR.x - 176.0f * s, closeR.y, 80.0f * s, 30.0f * s };
        Rect nextR  = { closeR.x - 88.0f * s,  closeR.y, 80.0f * s, 30.0f * s };
        drawButton(prevR, "< PREV", false, prevR.contains(hoverX, hoverY), 8.5f * s, Color4(0.2f,0.3f,0.5f), Color4(0.8f,0.9f,1));
        drawButton(nextR, "NEXT >", false, nextR.contains(hoverX, hoverY), 8.5f * s, Color4(0.2f,0.3f,0.5f), Color4(0.8f,0.9f,1));
        drawButton(closeR, "CLOSE [ESC]", false, closeR.contains(hoverX, hoverY), 8.5f * s, Color4(0.45f,0.14f,0.16f), Color4(1,0.5f,0.5f),
                   Color4(0.32f, 0.10f, 0.12f), Color4(0.95f, 0.45f, 0.45f));
    }

    // -------------------------------------------------------------------------
    // TAB 3: CHRONICLES & LORE LIBRARY
    // -------------------------------------------------------------------------
    void renderLoreLibraryTab(int screenW, int screenH, const TopLayout& T, const UpgradeManager& upgrades) {
        float s = T.scale;
        LoreGeom G = computeLoreGeom(T);
        ensureNeneBookParsed();

        UIRenderer::drawRect(G.leftPane.x, G.leftPane.y, G.leftPane.w, G.leftPane.h,
                             Color4(0.055f, 0.07f, 0.125f, 0.96f), true, Color4(0.32f, 0.42f, 0.66f));
        UIRenderer::drawRect(G.rightPane.x, G.rightPane.y, G.rightPane.w, G.rightPane.h,
                             Color4(0.055f, 0.07f, 0.125f, 0.96f), true, Color4(0.44f, 0.48f, 0.74f));

        static const char* kCatLbl[3] = { "WORLD DOSSIERS", "NENE CHRONICLE", "CAST & VOICES" };
        for (int i = 0; i < 3; ++i) {
            bool act = (static_cast<int>(loreCat) == i);
            drawButton(G.catBtns[i], kCatLbl[i], act, G.catBtns[i].contains(hoverX, hoverY),
                       7.6f * s, Color4(0.24f, 0.18f, 0.46f), Color4(1.0f, 0.84f, 0.36f));
        }

        UIRenderer::drawRect(G.listBox.x, G.listBox.y, G.listBox.w, G.listBox.h,
                             Color4(0.035f, 0.045f, 0.085f, 0.96f), true, Color4(0.24f, 0.30f, 0.46f));

        int itemCount = 0;
        int selItem = 0;
        if (loreCat == LoreCat::WorldDossiers) {
            itemCount = (int)getWorldDossiers().size();
            selectedDossierIdx = std::clamp(selectedDossierIdx, 0, std::max(0, itemCount - 1));
            selItem = selectedDossierIdx;
        } else if (loreCat == LoreCat::NeneBook) {
            itemCount = (int)neneChapters.size();
            selectedNeneChapIdx = std::clamp(selectedNeneChapIdx, 0, std::max(0, itemCount - 1));
            selItem = selectedNeneChapIdx;
        } else {
            itemCount = (int)getCastDirectory().size();
            selectedCastIdx = std::clamp(selectedCastIdx, 0, std::max(0, itemCount - 1));
            selItem = selectedCastIdx;
        }

        float rowH = 52.0f * s, rowGap = 6.0f * s;
        float totalListH = (float)itemCount * (rowH + rowGap) + 8.0f * s;
        loreListMaxScrollY = std::max(0.0f, totalListH - G.listBox.h);
        loreListScrollY = std::clamp(loreListScrollY, 0.0f, loreListMaxScrollY);

        bool neneFullUnlocked = upgrades.seenVladCutscene || upgrades.getMaxClearedMainStage() >= 100 ||
                                upgrades.isGeneralUnlocked(UnitType::HeroChronoTraveler);

        beginScissor(G.listBox.x + 1.0f, G.listBox.y + 1.0f, G.listBox.w - 2.0f, G.listBox.h - 2.0f, screenH);
        for (int i = 0; i < itemCount; ++i) {
            float ry = G.listBox.y + 5.0f * s + (float)i * (rowH + rowGap) - loreListScrollY;
            if (ry + rowH < G.listBox.y || ry > G.listBox.y + G.listBox.h) continue;
            bool isSel = (i == selItem);
            bool hov = (hoverX >= G.listBox.x && hoverX <= G.listBox.x + G.listBox.w && hoverY >= ry && hoverY <= ry + rowH);

            bool unlocked = true;
            std::string topTxt, subTxt;
            if (loreCat == LoreCat::WorldDossiers) {
                const auto& d = getWorldDossiers()[i];
                unlocked = (d.reqStage <= 0) || upgrades.isMainStageCleared(d.reqStage);
                topTxt = std::string(d.code) + ": " + d.title;
                subTxt = unlocked ? d.era : d.unlockHint;
            } else if (loreCat == LoreCat::NeneBook) {
                unlocked = (i == 0) || neneFullUnlocked;
                topTxt = neneChapters[i].title;
                subTxt = unlocked ? "KARAKURI NENE CHRONICLE" : "UNLOCK AT STAGE 5-20 OR RECRUIT NENE";
            } else {
                const auto& cm = getCastDirectory()[i];
                topTxt = cm.name;
                subTxt = cm.title;
            }
            if (topTxt.size() > 34) topTxt = topTxt.substr(0, 31) + "...";

            UIRenderer::drawRect(G.listBox.x + 5.0f * s, ry, G.listBox.w - 10.0f * s, rowH,
                                 isSel ? Color4(0.20f, 0.15f, 0.36f, 0.98f)
                                       : (hov ? Color4(0.11f, 0.15f, 0.25f) : Color4(0.075f, 0.10f, 0.17f)),
                                 true, isSel ? Color4(1.0f, 0.84f, 0.36f) : Color4(0.28f, 0.38f, 0.56f));
            UIRenderer::drawString(topTxt, G.listBox.x + 14.0f * s, ry + 8.0f * s, 8.6f * s,
                                   unlocked ? (isSel ? Color4(1.0f, 0.92f, 0.52f) : Color4(0.94f, 0.96f, 1.0f)) : Color4(0.54f, 0.58f, 0.70f));
            UIRenderer::drawString(subTxt, G.listBox.x + 14.0f * s, ry + 29.0f * s, 7.2f * s,
                                   unlocked ? Color4(0.58f, 0.84f, 0.98f) : Color4(0.86f, 0.56f, 0.56f));
        }
        glDisable(GL_SCISSOR_TEST);
        drawVerticalScrollbar(G.listScrollTrack, loreListScrollY, loreListMaxScrollY, Color4(0.76f, 0.68f, 1.0f));

        // Right Reader
        UIRenderer::drawRect(G.readerHdr.x, G.readerHdr.y, G.readerHdr.w, G.readerHdr.h,
                             Color4(0.08f, 0.095f, 0.17f, 0.98f), true, Color4(0.46f, 0.42f, 0.76f));
        UIRenderer::drawRect(G.bodyBox.x, G.bodyBox.y, G.bodyBox.w, G.bodyBox.h,
                             Color4(0.035f, 0.045f, 0.085f, 0.97f), true, Color4(0.28f, 0.36f, 0.56f));

        std::string hdrTitle, hdrSub, bodyText;
        bool bodyUnlocked = true;
        int avSpeaker = -1;
        int vCount = 0;
        const int* vIds = nullptr;
        const char* const* vLbls = nullptr;

        if (loreCat == LoreCat::WorldDossiers && itemCount > 0) {
            const auto& d = getWorldDossiers()[selItem];
            bodyUnlocked = (d.reqStage <= 0) || upgrades.isMainStageCleared(d.reqStage);
            hdrTitle = std::string(d.code) + " // " + d.title;
            hdrSub = std::string(d.era) + "  |  " + (bodyUnlocked ? "DECLASSIFIED RECORD" : d.unlockHint);
            bodyText = bodyUnlocked ? std::string(d.body) : ("THIS ARCHIVE DOSSIER IS CURRENTLY SEALED.\n\nREQUIREMENT: " + std::string(d.unlockHint));
            GLuint tex = AvatarLoader::getOrLoadImageTexture(d.coverPath);
            if (tex) drawTextureBottomUp(tex, G.readerHdr.x + 12.0f * s, G.readerHdr.y + 13.0f * s, 96.0f * s, 96.0f * s, bodyUnlocked ? 1.0f : 0.3f);
        } else if (loreCat == LoreCat::NeneBook && itemCount > 0) {
            bodyUnlocked = (selItem == 0) || neneFullUnlocked;
            hdrTitle = neneChapters[selItem].title;
            hdrSub = "CHRONICLE OF KARAKURI NENE (KYOTO-ZERO PRE-REWIND ARCHIVE)";
            bodyText = bodyUnlocked ? neneChapters[selItem].body
                                    : "CHRONICLE CHAPTER SEALED.\n\nCLEAR STAGE 5-20 (OR RECRUIT CHRONO TRAVELER NENE) TO UNLOCK ALL CHAPTERS.";
            drawSpeakerAvatar(-1, G.readerHdr.x + 12.0f * s, G.readerHdr.y + 13.0f * s, 96.0f * s, s, !bodyUnlocked);
            if (bodyUnlocked) {
                static const int kNeneIds[5] = { 4, 5, 6, 7, 8 };
                static const char* kNeneLbls[5] = { "VOICE: CARROT", "VOICE: GIGGLE", "VOICE: JUGGLE", "VOICE: BALANCE", "VOICE: PORTAL" };
                vCount = 5; vIds = kNeneIds; vLbls = kNeneLbls;
            }
        } else if (loreCat == LoreCat::CastVoices && itemCount > 0) {
            const auto& cm = getCastDirectory()[selItem];
            hdrTitle = std::string(cm.name) + " -- " + cm.title;
            hdrSub = std::string("FACTION: ") + cm.faction + "  |  APPEARS: " + cm.arcs;
            bodyText = cm.bio;
            avSpeaker = cm.speakerId;
            drawSpeakerAvatar(avSpeaker, G.readerHdr.x + 12.0f * s, G.readerHdr.y + 13.0f * s, 96.0f * s, s, false);
            vCount = cm.voiceCount;
            vIds = cm.voiceIds;
            vLbls = cm.voiceLabels;
        }

        float hdrTx = G.readerHdr.x + 122.0f * s;
        UIRenderer::drawString(hdrTitle, hdrTx, G.readerHdr.y + 16.0f * s, 11.4f * s, Color4(1.0f, 0.90f, 0.52f));
        UIRenderer::drawString(hdrSub, hdrTx, G.readerHdr.y + 42.0f * s, 8.2f * s, Color4(0.62f, 0.88f, 1.0f));
        for (int vi = 0; vi < vCount && vi < 5; ++vi) {
            drawButton(G.voiceBtns[vi], vLbls[vi], false, G.voiceBtns[vi].contains(hoverX, hoverY),
                       7.2f * s, Color4(0.22f, 0.36f, 0.58f), Color4(0.62f, 0.96f, 1.0f));
        }

        ensureLoreBodyCache(selItem, bodyText, G.bodyBox.w - 24.0f * s, s);
        loreBodyMaxScrollY = std::max(0.0f, cachedLoreContentH - G.bodyBox.h);
        loreBodyScrollY = std::clamp(loreBodyScrollY, 0.0f, loreBodyMaxScrollY);

        beginScissor(G.bodyBox.x + 1.0f, G.bodyBox.y + 1.0f, G.bodyBox.w - 2.0f, G.bodyBox.h - 2.0f, screenH);
        float fontSz = 10.6f * s;
        float lineH = fontSz * 1.48f;
        float curY = G.bodyBox.y + 16.0f * s - loreBodyScrollY;
        for (const auto& line : cachedLoreWrapped) {
            if (curY + lineH >= G.bodyBox.y && curY <= G.bodyBox.y + G.bodyBox.h) {
                UIRenderer::drawString(line, G.bodyBox.x + 16.0f * s, curY, fontSz,
                                       bodyUnlocked ? Color4(0.93f, 0.95f, 0.99f) : Color4(0.96f, 0.68f, 0.68f));
            }
            curY += lineH;
        }
        glDisable(GL_SCISSOR_TEST);
        drawVerticalScrollbar(G.bodyScrollTrack, loreBodyScrollY, loreBodyMaxScrollY, Color4(0.96f, 0.80f, 0.36f));
    }

    // -------------------------------------------------------------------------
    // INPUT HANDLERS
    // -------------------------------------------------------------------------
    Action handleMouseDown(int mx, int my, int screenW, int screenH, const UpgradeManager& upgrades) {
        hoverX = mx; hoverY = my;
        TopLayout T = computeTopLayout(screenW, screenH);
        float s = T.scale;

        // Lightbox captures all clicks first
        if (lightboxArtIdx >= 0) {
            float boxW = std::min(1020.0f * s, (float)screenW - 80.0f);
            float boxH = std::min(640.0f * s, (float)screenH - 60.0f);
            float bx = ((float)screenW - boxW) * 0.5f;
            float by = ((float)screenH - boxH) * 0.5f;
            Rect closeR = { bx + boxW - 126.0f * s, by + boxH - 44.0f * s, 108.0f * s, 30.0f * s };
            Rect prevR  = { closeR.x - 176.0f * s, closeR.y, 80.0f * s, 30.0f * s };
            Rect nextR  = { closeR.x - 88.0f * s,  closeR.y, 80.0f * s, 30.0f * s };
            if (prevR.contains(mx, my)) {
                pendingClickSfx = true;
                for (int step = 1; step <= 6; ++step) {
                    int cand = (lightboxArtIdx + 6 - step) % 6;
                    for (const auto& mc : getMediaCards()) {
                        if (mc.kind == 2 && mc.id == cand && isMediaCardUnlocked(mc, upgrades)) {
                            lightboxArtIdx = cand;
                            return Action::None;
                        }
                    }
                }
            } else if (nextR.contains(mx, my)) {
                pendingClickSfx = true;
                for (int step = 1; step <= 6; ++step) {
                    int cand = (lightboxArtIdx + step) % 6;
                    for (const auto& mc : getMediaCards()) {
                        if (mc.kind == 2 && mc.id == cand && isMediaCardUnlocked(mc, upgrades)) {
                            lightboxArtIdx = cand;
                            return Action::None;
                        }
                    }
                }
            } else if (closeR.contains(mx, my) || mx < bx || mx > bx + boxW || my < by || my > by + boxH) {
                pendingClickSfx = true;
                lightboxArtIdx = -1;
            }
            return Action::None;
        }

        // Top Bar
        if (T.backBtn.contains(mx, my)) {
            return Action::BackToMainMenu;
        }
        for (int i = 0; i < 4; ++i) {
            if (T.tabBtns[i].contains(mx, my)) {
                pendingClickSfx = true;
                activeTab = static_cast<SectionTab>(i);
                return Action::None;
            }
        }

        // Tab-specific click handling
        if (activeTab == SectionTab::Timeline) {
            TimelineGeom G = computeTimelineGeom(T);
            static const int kJumpTargets[4] = { 0, 12, 17, 27 };
            for (int i = 0; i < 4; ++i) {
                if (G.jumpBtns[i].contains(mx, my)) {
                    pendingClickSfx = true;
                    selectedTimelineIdx = kJumpTargets[i];
                    auto rects = computeTimelineNodeRects(G, 0.0f);
                    timelineScrollX = std::clamp(rects[selectedTimelineIdx].x - G.mapCanvas.x - 40.0f * s,
                                                 0.0f, computeTimelineMaxScrollX(G));
                    return Action::None;
                }
            }
            if (G.panLeftBtn.contains(mx, my)) {
                pendingClickSfx = true;
                timelineScrollX = std::clamp(timelineScrollX - 280.0f * s, 0.0f, computeTimelineMaxScrollX(G));
                return Action::None;
            }
            if (G.panRightBtn.contains(mx, my)) {
                pendingClickSfx = true;
                timelineScrollX = std::clamp(timelineScrollX + 280.0f * s, 0.0f, computeTimelineMaxScrollX(G));
                return Action::None;
            }
            if (G.mapCanvas.contains(mx, my)) {
                isDraggingTimeline = true;
                dragStartX = dragLastX = mx;
                dragMovedPx = 0.0f;
                timelinePressNodeIdx = -1;
                auto rects = computeTimelineNodeRects(G, timelineScrollX);
                for (int i = 0; i < (int)rects.size(); ++i) {
                    if (rects[i].contains(mx, my)) { timelinePressNodeIdx = i; break; }
                }
                return Action::None;
            }

            const auto& nodes = getTimelineNodes();
            const TimelineNode& selN = nodes[std::clamp(selectedTimelineIdx, 0, (int)nodes.size() - 1)];
            if (isTimelineNodeCleared(selN, upgrades)) {
                if (G.btnOpenLogs.contains(mx, my)) {
                    pendingClickSfx = true;
                    if (selN.kind == 0) {
                        logSagaMode = LogSagaMode::Part0;
                        part0Filter = Part0QuickFilter::AllCleared;
                        logActFilter = -1;
                        selectedLogStage = selN.stageNum;
                    } else if (selN.kind == 1) {
                        logSagaMode = LogSagaMode::SubStages;
                    } else if (selN.kind == 2) {
                        logSagaMode = LogSagaMode::Part1;
                        selectedLogPart1Idx = selN.part1Idx;
                    }
                    transcriptScrollY = 0.0f;
                    logListScrollY = 0.0f;
                    activeTab = SectionTab::StoryLogs;
                    return Action::None;
                }
                if ((selN.kind == 0 || selN.kind == 2) && G.btnWatchDlg.contains(mx, my)) {
                    if (selN.kind == 0) {
                        targetStage = selN.stageNum;
                        targetPostBattle = false;
                        targetSubStageIdx = -1;
                        return Action::ReplayPart0Dialogue;
                    }
                    const Part1StageSpec& psp = GetPart1StageSpec(selN.part1Idx);
                    targetPart1Idx = selN.part1Idx;
                    targetPart1PureStory = (psp.kind == CampaignNodeKind::StoryNode);
                    return Action::ReplayPart1Dialogue;
                }
                if (selN.kind == 0 && (selN.stageNum == 1 || selN.stageNum == 100) && G.btnWatchCut.contains(mx, my)) {
                    return (selN.stageNum == 1) ? Action::ReplayStage11Cutscene : Action::ReplayVladCutscene;
                }
            }
            return Action::None;
        }

        if (activeTab == SectionTab::StoryLogs) {
            LogsGeom G = computeLogsGeom(T);
            for (int i = 0; i < 3; ++i) {
                if (G.sagaBtns[i].contains(mx, my)) {
                    pendingClickSfx = true;
                    logSagaMode = static_cast<LogSagaMode>(i);
                    logListScrollY = 0.0f;
                    transcriptScrollY = 0.0f;
                    return Action::None;
                }
            }
            if (logSagaMode == LogSagaMode::Part0) {
                for (int i = 0; i < 3; ++i) {
                    if (G.quickBtns[i].contains(mx, my)) {
                        pendingClickSfx = true;
                        part0Filter = static_cast<Part0QuickFilter>(i);
                        logListScrollY = 0.0f;
                        transcriptScrollY = 0.0f;
                        return Action::None;
                    }
                }
                int maxClr = upgrades.getMaxClearedMainStage();
                for (int i = 0; i < 13; ++i) {
                    if (G.actBtns[i].contains(mx, my)) {
                        int actVal = i - 1;
                        if (actVal < 0 || maxClr >= actVal * STAGES_PER_ACT + 1) {
                            pendingClickSfx = true;
                            logActFilter = actVal;
                            logListScrollY = 0.0f;
                            transcriptScrollY = 0.0f;
                        }
                        return Action::None;
                    }
                }
            }

            auto entries = buildLogEntries(upgrades);
            syncLogSelectionToEntries(entries);
            int selIdx = findSelectedLogIdx(entries);

            if (G.listBox.contains(mx, my) && !entries.empty()) {
                float rowH = 54.0f * s, rowGap = 6.0f * s;
                for (int i = 0; i < (int)entries.size(); ++i) {
                    float ry = G.listBox.y + 5.0f * s + (float)i * (rowH + rowGap) - logListScrollY;
                    if (my >= ry && my <= ry + rowH) {
                        pendingClickSfx = true;
                        selectedLogStage = entries[i].stageNum;
                        selectedLogSubIdx = entries[i].subStageIdx;
                        if (entries[i].part1Idx >= 0) selectedLogPart1Idx = entries[i].part1Idx;
                        transcriptScrollY = 0.0f;
                        return Action::None;
                    }
                }
                isDraggingLogList = true;
                dragLastY = my;
                return Action::None;
            }

            if (selIdx >= 0 && selIdx < (int)entries.size()) {
                const LogEntry& cur = entries[selIdx];
                if (logSagaMode != LogSagaMode::Part1) {
                    if (G.introBtn.contains(mx, my)) {
                        pendingClickSfx = true; logViewingPost = false; transcriptScrollY = 0.0f; return Action::None;
                    }
                    if (G.vicBtn.contains(mx, my)) {
                        pendingClickSfx = true; logViewingPost = true; transcriptScrollY = 0.0f; return Action::None;
                    }
                }
                if (G.prevBtn.contains(mx, my) && selIdx > 0) {
                    pendingClickSfx = true;
                    const auto& p = entries[selIdx - 1];
                    selectedLogStage = p.stageNum; selectedLogSubIdx = p.subStageIdx;
                    if (p.part1Idx >= 0) selectedLogPart1Idx = p.part1Idx;
                    transcriptScrollY = 0.0f;
                    return Action::None;
                }
                if (G.nextBtn.contains(mx, my) && selIdx + 1 < (int)entries.size()) {
                    pendingClickSfx = true;
                    const auto& nx = entries[selIdx + 1];
                    selectedLogStage = nx.stageNum; selectedLogSubIdx = nx.subStageIdx;
                    if (nx.part1Idx >= 0) selectedLogPart1Idx = nx.part1Idx;
                    transcriptScrollY = 0.0f;
                    return Action::None;
                }
                if (G.watchDlgBtn.contains(mx, my)) {
                    if (logSagaMode == LogSagaMode::Part1 && cur.part1Idx >= 0) {
                        targetPart1Idx = cur.part1Idx;
                        targetPart1PureStory = cur.isPart1Story;
                        return Action::ReplayPart1Dialogue;
                    }
                    targetStage = cur.stageNum;
                    targetPostBattle = logViewingPost;
                    targetSubStageIdx = cur.subStageIdx;
                    return Action::ReplayPart0Dialogue;
                }
                if (logSagaMode == LogSagaMode::Part0 && (cur.stageNum == 1 || cur.stageNum == 100) && G.watchCutBtn.contains(mx, my)) {
                    return (cur.stageNum == 1) ? Action::ReplayStage11Cutscene : Action::ReplayVladCutscene;
                }

                if (G.transcriptBox.contains(mx, my)) {
                    ensureTranscriptCache(cur, G.transcriptBox.w - 16.0f * s, s);
                    float cardX = G.transcriptBox.x + 8.0f * s;
                    for (const auto& c : cachedCards) {
                        if (c.voiceId > 0) {
                            float cy = G.transcriptBox.y + 8.0f * s + c.y - transcriptScrollY;
                            Rect vb = { cardX + c.voiceBtn.x, cy + 8.0f * s, c.voiceBtn.w, c.voiceBtn.h };
                            if (vb.contains(mx, my)) {
                                pendingVoiceId = c.voiceId;
                                return Action::None;
                            }
                        }
                    }
                    isDraggingTranscript = true;
                    dragLastY = my;
                }
            }
            return Action::None;
        }

        if (activeTab == SectionTab::CinemaGallery) {
            GalleryGeom G = computeGalleryGeom(T);
            for (int i = 0; i < 4; ++i) {
                if (G.filterBtns[i].contains(mx, my)) {
                    pendingClickSfx = true;
                    mediaFilter = static_cast<MediaFilter>(i);
                    galleryScrollY = 0.0f;
                    return Action::None;
                }
            }
            if (G.gridBox.contains(mx, my)) {
                auto vis = getVisibleMediaIndices();
                const auto& cards = getMediaCards();
                for (int vi = 0; vi < (int)vis.size(); ++vi) {
                    const MediaCard& mc = cards[vis[vi]];
                    int r = vi / G.cols;
                    int c = vi % G.cols;
                    float cx = G.gridBox.x + 10.0f * s + (float)c * (G.cardW + G.gap);
                    float cy = G.gridBox.y + 10.0f * s + (float)r * (G.cardH + G.gap) - galleryScrollY;
                    if (mx >= cx && mx <= cx + G.cardW && my >= cy && my <= cy + G.cardH) {
                        if (!isMediaCardUnlocked(mc, upgrades)) return Action::None;
                        if (mc.kind == 0) {
                            return (mc.id == 0) ? Action::ReplayStage11Cutscene : Action::ReplayVladCutscene;
                        }
                        if (mc.kind == 1) {
                            if (mc.part1Idx >= 0) {
                                targetPart1Idx = mc.part1Idx;
                                targetPart1PureStory = mc.part1PureStory;
                                return Action::ReplayPart1Dialogue;
                            }
                            targetStage = mc.stageNum;
                            targetPostBattle = mc.postBattle;
                            targetSubStageIdx = -1;
                            return Action::ReplayPart0Dialogue;
                        }
                        pendingClickSfx = true;
                        lightboxArtIdx = mc.id;
                        return Action::None;
                    }
                }
                isDraggingGallery = true;
                dragLastY = my;
            }
            return Action::None;
        }

        // Tab 3: Lore Library
        LoreGeom G = computeLoreGeom(T);
        ensureNeneBookParsed();
        for (int i = 0; i < 3; ++i) {
            if (G.catBtns[i].contains(mx, my)) {
                pendingClickSfx = true;
                loreCat = static_cast<LoreCat>(i);
                loreListScrollY = 0.0f;
                loreBodyScrollY = 0.0f;
                return Action::None;
            }
        }
        if (G.listBox.contains(mx, my)) {
            int itemCount = (loreCat == LoreCat::WorldDossiers) ? (int)getWorldDossiers().size()
                : ((loreCat == LoreCat::NeneBook) ? (int)neneChapters.size() : (int)getCastDirectory().size());
            float rowH = 52.0f * s, rowGap = 6.0f * s;
            for (int i = 0; i < itemCount; ++i) {
                float ry = G.listBox.y + 5.0f * s + (float)i * (rowH + rowGap) - loreListScrollY;
                if (my >= ry && my <= ry + rowH) {
                    pendingClickSfx = true;
                    if (loreCat == LoreCat::WorldDossiers) selectedDossierIdx = i;
                    else if (loreCat == LoreCat::NeneBook) selectedNeneChapIdx = i;
                    else selectedCastIdx = i;
                    loreBodyScrollY = 0.0f;
                    return Action::None;
                }
            }
            isDraggingLoreList = true;
            dragLastY = my;
            return Action::None;
        }
        if (G.readerHdr.contains(mx, my)) {
            bool neneFullUnlocked = upgrades.seenVladCutscene || upgrades.getMaxClearedMainStage() >= 100 ||
                                    upgrades.isGeneralUnlocked(UnitType::HeroChronoTraveler);
            if (loreCat == LoreCat::NeneBook && (selectedNeneChapIdx == 0 || neneFullUnlocked)) {
                static const int kNeneIds[5] = { 4, 5, 6, 7, 8 };
                for (int vi = 0; vi < 5; ++vi) {
                    if (G.voiceBtns[vi].contains(mx, my)) { pendingVoiceId = kNeneIds[vi]; return Action::None; }
                }
            } else if (loreCat == LoreCat::CastVoices && !getCastDirectory().empty()) {
                const auto& cm = getCastDirectory()[std::clamp(selectedCastIdx, 0, (int)getCastDirectory().size() - 1)];
                for (int vi = 0; vi < cm.voiceCount && vi < 5; ++vi) {
                    if (G.voiceBtns[vi].contains(mx, my)) { pendingVoiceId = cm.voiceIds[vi]; return Action::None; }
                }
            }
        }
        if (G.bodyBox.contains(mx, my)) {
            isDraggingLoreBody = true;
            dragLastY = my;
        }
        return Action::None;
    }

    void handleMouseMove(int mx, int my, int screenW, int screenH, const UpgradeManager& upgrades) {
        hoverX = mx; hoverY = my;
        if (isDraggingTimeline) {
            int dx = mx - dragLastX;
            dragLastX = mx;
            dragMovedPx += std::abs((float)dx);
            timelineScrollX = std::clamp(timelineScrollX - (float)dx, 0.0f, timelineMaxScrollX);
        } else if (isDraggingLogList) {
            int dy = my - dragLastY; dragLastY = my;
            logListScrollY = std::clamp(logListScrollY - (float)dy, 0.0f, logListMaxScrollY);
        } else if (isDraggingTranscript) {
            int dy = my - dragLastY; dragLastY = my;
            transcriptScrollY = std::clamp(transcriptScrollY - (float)dy, 0.0f, transcriptMaxScrollY);
        } else if (isDraggingGallery) {
            int dy = my - dragLastY; dragLastY = my;
            galleryScrollY = std::clamp(galleryScrollY - (float)dy, 0.0f, galleryMaxScrollY);
        } else if (isDraggingLoreList) {
            int dy = my - dragLastY; dragLastY = my;
            loreListScrollY = std::clamp(loreListScrollY - (float)dy, 0.0f, loreListMaxScrollY);
        } else if (isDraggingLoreBody) {
            int dy = my - dragLastY; dragLastY = my;
            loreBodyScrollY = std::clamp(loreBodyScrollY - (float)dy, 0.0f, loreBodyMaxScrollY);
        }
        (void)screenW; (void)screenH; (void)upgrades;
    }

    void handleMouseUp(int screenW, int screenH, const UpgradeManager& upgrades) {
        (void)screenW; (void)screenH; (void)upgrades;
        if (isDraggingTimeline && dragMovedPx <= 6.0f && timelinePressNodeIdx >= 0) {
            selectedTimelineIdx = std::clamp(timelinePressNodeIdx, 0, (int)getTimelineNodes().size() - 1);
            pendingClickSfx = true;
        }
        isDraggingTimeline = false;
        isDraggingLogList = false;
        isDraggingTranscript = false;
        isDraggingGallery = false;
        isDraggingLoreList = false;
        isDraggingLoreBody = false;
        timelinePressNodeIdx = -1;
    }

    void handleMouseWheel(short delta, int screenW, int screenH, const UpgradeManager& upgrades) {
        if (lightboxArtIdx >= 0) return;
        TopLayout T = computeTopLayout(screenW, screenH);
        float step = (delta < 0 ? 54.0f : -54.0f) * T.scale;

        if (activeTab == SectionTab::Timeline) {
            timelineScrollX = std::clamp(timelineScrollX + step * 1.8f, 0.0f, timelineMaxScrollX);
        } else if (activeTab == SectionTab::StoryLogs) {
            LogsGeom G = computeLogsGeom(T);
            if (G.listBox.contains(hoverX, hoverY)) {
                logListScrollY = std::clamp(logListScrollY + step, 0.0f, logListMaxScrollY);
            } else {
                transcriptScrollY = std::clamp(transcriptScrollY + step, 0.0f, transcriptMaxScrollY);
            }
        } else if (activeTab == SectionTab::CinemaGallery) {
            galleryScrollY = std::clamp(galleryScrollY + step, 0.0f, galleryMaxScrollY);
        } else {
            LoreGeom G = computeLoreGeom(T);
            if (G.listBox.contains(hoverX, hoverY)) {
                loreListScrollY = std::clamp(loreListScrollY + step, 0.0f, loreListMaxScrollY);
            } else {
                loreBodyScrollY = std::clamp(loreBodyScrollY + step, 0.0f, loreBodyMaxScrollY);
            }
        }
        (void)upgrades;
    }

    Action handleKeyDown(int vk, const UpgradeManager& upgrades) {
        if (lightboxArtIdx >= 0) {
            if (vk == VK_ESCAPE) {
                pendingClickSfx = true;
                lightboxArtIdx = -1;
            } else if (vk == VK_LEFT || vk == 'A') {
                for (int step = 1; step <= 6; ++step) {
                    int cand = (lightboxArtIdx + 6 - step) % 6;
                    for (const auto& mc : getMediaCards()) {
                        if (mc.kind == 2 && mc.id == cand && isMediaCardUnlocked(mc, upgrades)) {
                            lightboxArtIdx = cand; pendingClickSfx = true; return Action::None;
                        }
                    }
                }
            } else if (vk == VK_RIGHT || vk == 'D') {
                for (int step = 1; step <= 6; ++step) {
                    int cand = (lightboxArtIdx + step) % 6;
                    for (const auto& mc : getMediaCards()) {
                        if (mc.kind == 2 && mc.id == cand && isMediaCardUnlocked(mc, upgrades)) {
                            lightboxArtIdx = cand; pendingClickSfx = true; return Action::None;
                        }
                    }
                }
            }
            return Action::None;
        }

        if (vk == VK_ESCAPE) return Action::BackToMainMenu;
        if (vk == '1') { activeTab = SectionTab::Timeline; pendingClickSfx = true; }
        else if (vk == '2') { activeTab = SectionTab::StoryLogs; pendingClickSfx = true; }
        else if (vk == '3') { activeTab = SectionTab::CinemaGallery; pendingClickSfx = true; }
        else if (vk == '4') { activeTab = SectionTab::LoreLibrary; pendingClickSfx = true; }
        else if (activeTab == SectionTab::Timeline) {
            const auto& nodes = getTimelineNodes();
            if (vk == VK_LEFT && selectedTimelineIdx > 0) {
                selectedTimelineIdx--; pendingClickSfx = true;
            } else if (vk == VK_RIGHT && selectedTimelineIdx + 1 < (int)nodes.size()) {
                selectedTimelineIdx++; pendingClickSfx = true;
            }
        } else if (activeTab == SectionTab::StoryLogs) {
            auto entries = buildLogEntries(upgrades);
            int selIdx = findSelectedLogIdx(entries);
            if (vk == VK_UP && selIdx > 0) {
                selectedLogStage = entries[selIdx - 1].stageNum;
                selectedLogSubIdx = entries[selIdx - 1].subStageIdx;
                if (entries[selIdx - 1].part1Idx >= 0) selectedLogPart1Idx = entries[selIdx - 1].part1Idx;
                transcriptScrollY = 0.0f;
                pendingClickSfx = true;
            } else if (vk == VK_DOWN && selIdx >= 0 && selIdx + 1 < (int)entries.size()) {
                selectedLogStage = entries[selIdx + 1].stageNum;
                selectedLogSubIdx = entries[selIdx + 1].subStageIdx;
                if (entries[selIdx + 1].part1Idx >= 0) selectedLogPart1Idx = entries[selIdx + 1].part1Idx;
                transcriptScrollY = 0.0f;
                pendingClickSfx = true;
            }
        }
        return Action::None;
    }
};

} // namespace MedievalTD
