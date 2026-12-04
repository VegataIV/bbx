#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "Models.hpp"
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

namespace MedievalTD {

enum class DialogueAction {
    Idle = 0,
    SaluteSword,
    RaiseCommand,
    StrikeHammer,
    CastArcane,
    CastQiAura,
    ThreatenBoss
};

struct DialogueLine {
    int speakerId;      // 0=Aldric, 1=Galahad, 2=Grim, 3=Zephyr, 4=XuanYu(Enemy), 5=Malakor, 6=Vaelgor, 7=Lyra, 8=Vladrik, 9=XuanYu(Ally)
    std::string speakerName;
    std::string speakerRole;
    std::string line1;
    std::string line2;
    DialogueAction action = DialogueAction::Idle;
};

class StoryDialogueView {
public:
    int currentStage = 1;
    bool isPostBattle = false;
    bool isSubStageDialogue = false;
    int subStageIdx = -1;
    bool isArchiveReplay = false;
    bool isPart1StoryNode = false;
    int part1StageIdx = -1;
    size_t currentLineIdx = 0;
    std::string chapterHeader;
    std::string objectiveSummary;
    std::vector<DialogueLine> script;
    std::vector<int> presentCharacters;
    float animTimer = 0.0f;
    float lineTimer = 0.0f;
    bool autoAdvanceMovie = true;
    std::vector<float> speakerFocus; // 0..1 smooth engage-forward blend per slot
    std::vector<float> charYaw;      // Smoothly interpolated torso facing angle per slot
    std::vector<float> charHeadYaw;  // Smoothly interpolated neck look-at yaw (head leads body!)
    std::vector<float> charHeadPitch;// Nodding / chin emphasis pitch
    std::vector<float> charHeadRoll; // Natural human conversational head tilt
    std::vector<float> charGesture;  // 0..1 conversational hand-talk blend
    std::vector<float> charPosX;     // Animated world X position (walks in from wings!)
    std::vector<float> charPosZ;     // Animated world Z position (curved semi-circle huddle!)
    float camEyeX = -24.0f, camEyeY = 23.0f, camEyeZ = 54.0f;
    float camTargetX = 0.0f, camTargetY = 9.0f, camTargetZ = 0.0f;
    float camShake = 0.0f;

    void startDialogue(int stageNum, bool postBattle = false, bool subStageMode = false, int subIdx = -1, bool archiveReplay = false) {
        currentStage = stageNum;
        isPostBattle = postBattle;
        isSubStageDialogue = subStageMode;
        subStageIdx = subIdx;
        isArchiveReplay = archiveReplay;
        isPart1StoryNode = false;
        part1StageIdx = -1;
        currentLineIdx = 0;
        animTimer = 0.0f;
        lineTimer = 0.0f;
        camEyeX = -26.0f; camEyeY = 24.0f; camEyeZ = 56.0f;
        camTargetX = 0.0f; camTargetY = 8.5f; camTargetZ = 0.0f;
        camShake = 0.0f;
        script.clear();
        presentCharacters.clear();
        speakerFocus.clear();
        charYaw.clear();
        charHeadYaw.clear();
        charHeadPitch.clear();
        charHeadRoll.clear();
        charGesture.clear();
        charPosX.clear();
        charPosZ.clear();

        if (stageNum == 1) {
            chapterHeader = "ACT I · STAGE 1-1: THE STIRRING MOUNDS";
            objectiveSummary = "OBJECTIVE: Hold the Eastern Gate for 10 Waves with Knights. Clear 1-1 to unlock Miners!";
            presentCharacters = { 0, 1 };
            script = {
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Captain Galahad! Watchtower bells are ringing across the eastern frontier.",
                  "What did our perimeter scouts uncover beyond the mist line?", DialogueAction::RaiseCommand },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Ancient burial barrows have split open, my Lord! Risen spearmen and husks",
                  "are forming 10 vanguard waves along the eastern dirt approach!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Every veteran of our garrison stands ready. Station armored Knights ahead of the",
                  "Eastern Gate! Clear this perimeter and our delvers will claim the gold mines.", DialogueAction::RaiseCommand },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Steel is drawn and kite shields are locked! Knights of Aldric's Citadel—march!",
                  "", DialogueAction::SaluteSword }
            };
        } else if (stageNum == 2) {
            chapterHeader = "ACT I · STAGE 1-2: SUNSTONE VEINS & WAR HORNS";
            objectiveSummary = "OBJECTIVE: Guard Grim's Miners at the Gold Mines. Clear 1-2 to unlock Heavy Knights!";
            presentCharacters = { 0, 1, 2 };
            script = {
                { 2, "GRIM IRONBEARD", "Master Delver",
                  "Aye, Lord Aldric! Our Sunstone veins in the courtyard are open at last!",
                  "Send Miners out first so gold keeps flowing straight into our war chest!", DialogueAction::StrikeHammer },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Be careful out there, Grim—scouts heard bronze dread-horns in the fog!",
                  "Hornbearers are whipping agile ghouls into a faster rush today!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Form Knights ahead of the ore veins to shield Grim's crew. Hold all 10 waves",
                  "and we will forge tower plate for our Heavy Knight division!", DialogueAction::RaiseCommand }
            };
        } else if (stageNum == 3) {
            chapterHeader = "ACT I · STAGE 1-3: THUNDER ON THE BRIDGE";
            objectiveSummary = "OBJECTIVE: Brace Heavy Knights against Skeletal Cavalry. Clear 1-3 for Explosive Barrels!";
            presentCharacters = { 0, 1, 2 };
            script = {
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Heavy Knights have joined the line just in time, Commander! Undead cavalry",
                  "lancers are thundering down the causeway with Bone Archers backing them up!", DialogueAction::SaluteSword },
                { 2, "GRIM IRONBEARD", "Master Delver",
                  "Those boney steeds hit like battering rams! Tower shields can blunt their charge",
                  "while my sappers finish rigging black-powder Barrels back in the smithy!", DialogueAction::StrikeHammer },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Anchor the road with Heavy Knights and rotate fresh Knights onto the flanks!",
                  "Hold the bridgehead until those powder kegs are battle-ready!", DialogueAction::RaiseCommand }
            };
        } else if (stageNum == 4) {
            chapterHeader = "ACT I · STAGE 1-4: ARCANE DUSK";
            objectiveSummary = "OBJECTIVE: Blast Necromancers with Explosive Barrels. Clear 1-4 to unlock Ice Mage!";
            presentCharacters = { 0, 2, 3 };
            script = {
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "Commander Aldric, a foul violet fog gathers down-lane! Nether Necromancers",
                  "and Warlocks are weaving curses to raise fallen skeletons back to battle!", DialogueAction::CastArcane },
                { 2, "GRIM IRONBEARD", "Master Delver",
                  "Leave the crowd-clearing to my newly finished Explosive Barrels! Drop a keg",
                  "near our frontline and watch bone-casters fly apart in splinters!", DialogueAction::StrikeHammer },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Combine Heavy Knights and Grim's Barrels to punch straight into their casters.",
                  "Win tonight, Lady Zephyr, and your Cryomancers join our ramparts next!", DialogueAction::RaiseCommand }
            };
        } else if (stageNum == 5) {
            chapterHeader = "ACT I · STAGE 1-5: THE JADE RIFT";
            objectiveSummary = "BOSS EVENT: Survive Empress Xuan Yu's 2-Minute Portal! Reward: Citadel Shop Relic.";
            presentCharacters = { 0, 1, 3, 4 };
            script = {
                { 4, "EMPRESS XUAN YU", "Daoist Sovereign",
                  "Mortals of this stone fortress... beneath your keep slumber the ancient Sunstone",
                  "veins of my Celestial Dynasty. Yield them, or endure my Jade Rift!", DialogueAction::CastQiAura },
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "My Ice Mages are in position, my Lord—yet look at her golden talismans!",
                  "Immortal Qi deflects our bolts cleanly while her rift pours forth Titans!", DialogueAction::CastArcane },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Wait—that portal is burning unstable astral power! If we freeze her vanguard",
                  "with Ice Mages and endure for two minutes, the rift itself will collapse!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Hold firm for 120 seconds! Heavy Knights up front, Ice Mages chilling the lane,",
                  "and Barrels ready if Bulwark Titans press the gate!", DialogueAction::RaiseCommand }
            };
        } else if (stageNum >= 6 && stageNum <= 9) {
            chapterHeader = "ACT I · STAGE 1-" + std::to_string(stageNum) + ": MARCH TOWARD THE NETHERWELL";
            presentCharacters = { 0, 1, 2, 3 };
            if (stageNum == 6) {
                objectiveSummary = "OBJECTIVE: Freeze Bulwark Titans & advance. Clear 1-6 to unlock Pyromancer!";
                script = {
                    { 2, "GRIM IRONBEARD", "Master Delver",
                      "The Jade Rift snapped shut, aye—but Empress Xuan Yu left armored Bulwark",
                      "Titans and cursed riders trampling our eastern highway!", DialogueAction::StrikeHammer },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "My Ice Mages will lock their limbs in rime frost while Heavy Knights and",
                      "Explosive Barrels shatter their bone plates!", DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Drive them off the bridgehead! Clear this sector to equip our Pyromancer corps!",
                      "", DialogueAction::RaiseCommand }
                };
            } else if (stageNum == 7) {
                objectiveSummary = "OBJECTIVE: Scorch Ghoul Sprinters with Pyromancers. Clear 1-7 to unlock Paladin!";
                script = {
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Lightning-fast Ghoul Sprinters are weaving around our flanks! Ordinary footmen",
                      "barely raise their swords before those beasts slip past!", DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Cross-cast Frost slow with our newly deployed Pyromancers' fireballs! Blazing",
                      "AoE flames turn sprinter packs into ash!", DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Anchor the center with Barrels and Knights! Victory today unlocks our Holy Paladins!",
                      "", DialogueAction::RaiseCommand }
                };
            } else if (stageNum == 8) {
                objectiveSummary = "OBJECTIVE: Charge Bone Sniper nests. Clear 1-8 to unlock Standard Bearer!";
                script = {
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Our Holy Paladins have taken their vows, my Lord—just as Bone Snipers set up",
                      "siege bows across the sunken ridge!", DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Have Paladins lead the push to soak sniper volleys while Pyromancers and Ice",
                      "Mages bombard the enemy backline!", DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Break those sniper nests! Next we raise the Standard Bearers' battle banners!",
                      "", DialogueAction::RaiseCommand }
                };
            } else {
                objectiveSummary = "OBJECTIVE: Punch through Dread Guard ranks. Clear 1-9 to unlock Cannonball!";
                script = {
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Our Standard Bearers' war horns boost speed and strength across the entire",
                      "vanguard—and ahead rises Overlord Malakor's obsidian altar!", DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "I sense an even older chill lurking past Malakor's throne... stay sharp and keep",
                      "Miners and Standard Bearers protected at every turn!", DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Advance under the Citadel Banner! Clear 1-9 to unlimber our Cannonball artillery!",
                      "", DialogueAction::RaiseCommand }
                };
            }
        } else if (stageNum == 10) {
            chapterHeader = "ACT I MID-FINALE · STAGE 1-10: CITADEL ECLIPSE";
            objectiveSummary = "ACT BOSS: Shatter Overlord Malakor's 5 Netherwell Phases! Reward: Shop Relic.";
            presentCharacters = { 0, 1, 3, 5 };
            script = {
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Overlord Malakor! Your cursed tide breaks against Aldric's Citadel today!",
                  "Paladins, Pyromancers, Standard Bearers, and Cannonball crews stand ready!", DialogueAction::RaiseCommand },
                { 5, "OVERLORD MALAKOR", "Abyssal Arch-Lich",
                  "Insolent mortals! My phylactery binds FIVE Netherwell phases! Wound me once,",
                  "and fresh undead legions rise from ash to drown your stone gate!", DialogueAction::ThreatenBoss },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "He anchors himself before his altar! Shield the artillery with Paladins and",
                  "Standard Bearers while mages punish every phase shift!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "FOR ALDRIC'S CITADEL! SHATTER THE OVERLORD!", "", DialogueAction::RaiseCommand }
            };
        } else if (stageNum >= 11 && stageNum <= 20) {
            int sub = stageNum;
            UnitType miniType = UnitType::MiniBossGraveTitan;
            std::string miniTitle;
            if (GetCampaignMiniBossForStage(stageNum, miniType, miniTitle)) {
                chapterHeader = "ACT I MILESTONE · STAGE 1-" + std::to_string(sub) + ": " + miniTitle;
                objectiveSummary = "CALAMITY MINI-BOSS: Defeat " + miniTitle + "! Reward: Citadel Shop Relic.";
                presentCharacters = { 0, 1, 2, 3 };
                script = {
                    { 2, "GRIM IRONBEARD", "Master Delver",
                      "Ground tremor warning! Calamity Mini-Boss " + miniTitle + " is lumbering",
                      "straight down the eastern road toward our ramparts!", DialogueAction::StrikeHammer },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Watch the ground strike telegraphs! Let Paladins and Heavy Knights hold steel",
                      "while Frost bolts slow the colossus and Mounted Knights flank the rear!", DialogueAction::SaluteSword },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      (sub == 20) ? "Topple this Titan, and we breach into the Twin Gatehouses of Act II!"
                                  : "Stay disciplined, keep your Miners safe, and crush " + miniTitle + "!", "", DialogueAction::RaiseCommand }
                };
            } else {
                StageRewardInfo rw = GetStageRewardInfo(stageNum);
                bool hasTroopReward = (rw.kind == StageRewardKind::Troop || rw.kind == StageRewardKind::VanguardSquad);
                chapterHeader = "ACT I FRONTIER · STAGE 1-" + std::to_string(sub) + ": IRON MARCH";
                objectiveSummary = hasTroopReward
                    ? ("OBJECTIVE: Sweep the Borderland! Clear 1-" + std::to_string(sub) + " to unlock " + rw.title + ".")
                    : "OBJECTIVE: Sweep elite Undead regiments along the Borderland highway.";
                presentCharacters = { 0, 1, 2, 3 };
                script = {
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Though Malakor fell, wild Calamity warbands—and even rumors of a Dread",
                      "Headless Horseman—prowl these frontier ridges in denser packs!", DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Balance Sunstone mining early with Frost slows and AoE fire before wave",
                      "numbers surge in the middle phase!", DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      hasTroopReward
                          ? ("Clear this ridge to commission our new " + rw.title + " division!")
                          : "Keep formations tight—every league claimed strengthens the Alliance!",
                      "", DialogueAction::RaiseCommand }
                };
            }
        } else if (stageNum >= 21 && stageNum <= 60) {
            int actNum = GetStageAct(stageNum);
            int sub = GetStageInAct(stageNum);
            int totalWaves = GetActTotalWaves(actNum);
            const auto& rw = GetStageRewardInfo(stageNum);
            UnitType miniType = UnitType::MiniBossGraveTitan;
            std::string miniTitle;

            if (stageNum == 21) {
                chapterHeader = "ACT II · STAGE 2-1: THE TWIN GATEHOUSES";
                objectiveSummary = "DUAL-LANE SIEGE (" + std::to_string(totalWaves) + " Waves): Defend North & South Gates!";
                presentCharacters = { 0, 1, 2, 3 };
                script = {
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Scouts just spotted a SECOND canyon road converging onto our South Gate!",
                      "Act II escalates to 20 waves across both fortified gates at once!", DialogueAction::SaluteSword },
                    { 2, "GRIM IRONBEARD", "Master Delver",
                      "Double the gates means double the steel needed! Keep both courtyard mines busy",
                      "and watch both lanes—even Headless Horsemen may gallop down an unguarded road!", DialogueAction::StrikeHammer },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Our winged Sky Rider vanguard is still five ridges away from full training—hold",
                      "with Paladins, Assassins, and Bannermen until 2-6 commissions aerial support!", DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Guard North and South Gates together! Act II begins now!", "", DialogueAction::RaiseCommand }
                };
            } else if (stageNum == 41) {
                chapterHeader = "ACT III · STAGE 3-1: ASHEN HORIZON";
                objectiveSummary = "ACT III (" + std::to_string(totalWaves) + " Waves): Endure relentless dual-gate hordes!";
                presentCharacters = { 0, 1, 3, 7 };
                script = {
                    { 7, "CAPTAIN LYRA", "Sky Rider Vanguard",
                      "Aerial recon reporting in, Lord Aldric! Past the second abyssal bastion, undead",
                      "armies surge across 28 relentless waves—nearly half again larger per wave!", DialogueAction::RaiseCommand },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Thirty cursed Undead breeds now march in mixed columns: shield-breakers,",
                      "plague-weavers, bone juggernauts, and armored Headless Horsemen!", DialogueAction::CastArcane },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "No wall breaks while our Sky Riders sweep the skies and Paladins lock the lane!",
                      "", DialogueAction::SaluteSword },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Hold steady through all 28 waves! Push deep into Act III!", "", DialogueAction::RaiseCommand }
                };
            } else if (GetCampaignMiniBossForStage(stageNum, miniType, miniTitle)) {
                chapterHeader = "ACT " + std::string(actNum == 2 ? "II" : "III") + " MILESTONE · STAGE " + FormatStageCode(stageNum) + ": " + miniTitle;
                objectiveSummary = "CALAMITY MINI-BOSS (" + std::to_string(totalWaves) + " Waves): Slay " + miniTitle + "! Reward: Shop Relic.";
                presentCharacters = (stageNum >= 26) ? std::vector<int>{ 0, 1, 3, 7 } : std::vector<int>{ 0, 1, 2, 3 };
                script = {
                    { (stageNum >= 26) ? 7 : 1,
                      (stageNum >= 26) ? "CAPTAIN LYRA" : "SIR GALAHAD",
                      (stageNum >= 26) ? "Sky Rider Vanguard" : "Knight Captain",
                      "Calamity warning across both approaches! " + miniTitle + " is spearheading",
                      "a massive siege column straight at our Twin Gates!",
                      (stageNum >= 26) ? DialogueAction::RaiseCommand : DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Watch the red ground impact telegraphs! Stagger its charge with Frost slows,",
                      "Sacred Paladins, and concentrated siege fire across both lanes!", DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      (stageNum == 60) ? "Bring down this Supreme Colossus, and the Jade seal into Act IV breaks open!"
                                       : "Hold North and South together! Claim the Relic from " + miniTitle + "!",
                      "", DialogueAction::RaiseCommand }
                };
            } else {
                bool hasTroopReward = (rw.kind == StageRewardKind::Troop || rw.kind == StageRewardKind::VanguardSquad);
                chapterHeader = "ACT " + std::string(actNum == 2 ? "II" : "III") + " · STAGE " + FormatStageCode(stageNum) + ": ABYSSAL CAMPAIGN";
                objectiveSummary = hasTroopReward
                    ? ("ACT " + std::string(actNum == 2 ? "II" : "III") + " (" + std::to_string(totalWaves) + " Waves): Clear to unlock " + rw.title + "!")
                    : ("ACT " + std::string(actNum == 2 ? "II" : "III") + " (" + std::to_string(totalWaves) + " Waves): Defend Twin Gates.");
                presentCharacters = (stageNum >= 26) ? std::vector<int>{ 0, 1, 3, 7 } : std::vector<int>{ 0, 1, 3 };
                script = {
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Twin Gate formations are holding, Commander—yet every stage drives larger",
                      "armored packs, Necromancers, and Headless Horsemen against our flanks!", DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      (stageNum == 26)
                          ? "At last—our Sky Rider squadron launches after this battle! Punish ground"
                            " columns so air support joins the roster!"
                          : "Keep Miners protected, build multi-type synergies, and prepare for the next",
                      (stageNum == 26) ? "" : ("milestone at Wave " + std::to_string(totalWaves) + "!"), DialogueAction::CastArcane },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      hasTroopReward
                          ? ("Rally the Citadel! Clear " + FormatStageCode(stageNum) + " to unlock " + rw.title + "!")
                          : "Advance the Kingdom Alliance across both approaches!",
                      "", DialogueAction::RaiseCommand }
                };
                (void)sub;
            }
        } else if (stageNum >= 61 && stageNum <= 79) {
            int sub = GetStageInAct(stageNum);
            StageRewardInfo rw = GetStageRewardInfo(stageNum);
            bool hasTroopReward = (rw.kind == StageRewardKind::Troop || rw.kind == StageRewardKind::VanguardSquad);
            bool isRelicBoss = (sub == 5 || sub == 10 || sub == 15);
            static const char* kPastSubHeaders[19] = {
                "PAST CH.1 · THE PEACH BLOSSOM PRINCESS OF KUNLUN",
                "PAST CH.2 · RIVER OF TEN THOUSAND WISH LANTERNS",
                "PAST CH.3 · OATH OF THE HEALING TALISMAN",
                "PAST CH.4 · CRIMSON RAIN FROM A SUNLESS SKY",
                "PAST CH.5 · THE VAMPIRE ENVOY'S ULTIMATUM",
                "PAST CH.6 · SEVEN NIGHTS AT THE BURNING SOUTHERN GATE",
                "PAST CH.7 · TEARS BEFORE THE RISEN EMPEROR",
                "PAST CH.8 · THE FORBIDDEN JIANGSHI SOVEREIGN SCROLL",
                "PAST CH.9 · TEN THOUSAND TALISMANS WRITTEN IN BLOOD",
                "PAST CH.10 · DRINKING THE YIN-COLD IMMORTAL ELIXIR",
                "PAST CH.11 · MORTAL TEARS FROZEN INTO GREEN JADE",
                "PAST CH.12 · BIRTH OF THE ZOMBIE QUEEN XUAN YU",
                "PAST CH.13 · SEALING TEN MILLION CORPSES IN SLUMBER",
                "PAST CH.14 · VLADRIK'S BLOOD MOON MIRROR CURSE",
                "PAST CH.15 · PUPPET STRINGS OF THE SCARLET NIGHT",
                "PAST CH.16 · THREE CENTURIES OF SILENT SOLITUDE",
                "PAST CH.17 · SECRET PLEA AT THE JADE RIFT (1-5)",
                "PAST CH.18 · SHATTERING THE SANGUINE SOUL PILLARS",
                "PAST CH.19 · LAST PROMISE OF THE MORTAL PRINCESS"
            };
            static const char* kXuanYuPastLine1[19] = {
                "Three hundred years ago, before this cold crown of talismans, I was simply Princess Xuan Yu tending Kunlun's peach blossoms...",
                "On the Lantern Festival night, I wrote a single wish upon silk: that my people would never know the terror of eternal night.",
                "My master taught me Celestial Daoist talismans to mend broken bones and soothe fevered children—never to command corpses.",
                "Then the sky bled crimson. Lord Vladrik's Sanguine Plague rained upon our valleys, and the dead rose with burning scarlet eyes!",
                "Vladrik's envoy stood in my father's court demanding my royal bloodline as his bride, or our entire dynasty would become his thralls.",
                "We refused to kneel! For seven nights I held the burning Southern Gate with my jade sword as my royal guards fell one by one.",
                "Worst of all... Vladrik's plague reanimated my fallen father and brothers, forcing them to march against the very people they loved.",
                "In the sealed imperial vault, I unrolled the Forbidden Jiangshi Scroll: only a Sovereign Undead Queen could override Vladrik's call.",
                "For nine nights I bit my fingertips and inscribed ten thousand golden talismans in my own mortal blood to bind the dead.",
                "Upon the Jade Altar I raised the Yin-Cold Elixir. With one final breath for humanity, I drank the poison that stopped my beating heart.",
                "My warm tears froze into jade beads as my soul tore between life and death—neither living mortal nor mindless corpse.",
                "When I rose from the obsidian coffin as the Zombie Queen, ten million rampaging corpses bowed and halted their march at my decree!",
                "I led every reanimated soldier into this Jade Sanctum and sealed the mountain gates from within so the living world could know peace.",
                "Enraged that I stole his undead legion, Lord Vladrik forged the Blood Moon Mirror to corrupt my imperial talisman crown from afar.",
                "Whenever the Blood Moon rose, his crimson strings seized my body—forcing me to attack trespassers while my trapped soul wept inside!",
                "For three hundred lonely years I sat upon this frozen throne, praying a mortal commander would grow strong enough to break my curse.",
                "When I opened the Jade Rift at Stage 1-5 and tested your knights, I was secretly searching for the one who could slay Vladrik!",
                "You have cut through eighteen memory seals, Commander Aldric! The sanguine chains around my heart are finally cracking!",
                "One final step remains before my throne at 4-20: defeat my cursed shell and free the mortal girl who waited three centuries for dawn!"
            };
            static const char* kXuanYuPastLine2[19] = {
                "Step into my first memory fragment—endure the 40 waves that haunted my youth!",
                "Watch how the peaceful lanterns of my homeland turned into ghost-fires across the river.",
                "Even now, my talismans remember the warmth of the life they once protected.",
                "Feel the terror of that first night when every village bell rang in despair!",
                "Defeat my Astral Memory Projection at 4-5 to witness how I defied the Vampire Sovereign!",
                "Hold your shield wall just as I held the Southern Gate three centuries ago!",
                "Do not falter—mercy to the cursed undead is to grant them eternal rest!",
                "No living human could command the plague, so I chose to sacrifice my own mortality.",
                "Every talisman floating in this sanctum carries a drop of my mortal lifeblood!",
                "Break my second Memory Projection at 4-10 where my mortal heart beat its last!",
                "Even when my blood turned to ice, my oath to humanity never wavered!",
                "I became the monster in the dark so that children could walk in the sunlight!",
                "This entire sanctum is not a fortress of conquest—it is a prison I built for the dead!",
                "Vladrik could not break my seal, so he chained my mind to his Blood Moon Mirror!",
                "Shatter my third Memory Projection at 4-15 and sever Vladrik's puppet strings!",
                "Three centuries of silence... yet today your banners bring the scent of spring!",
                "Every trial I gave your army was to temper your steel for the Vampire War ahead!",
                "Destroy the remaining Sanguine Pillars across these 40 elite waves!",
                "Prepare for Stage 4-20, Lord Aldric—break my crown and awaken me as your Dawn General!"
            };
            int pIdx = std::clamp(sub - 1, 0, 18);
            chapterHeader = "ACT IV · STAGE 4-" + std::to_string(sub) + ": " + std::string(kPastSubHeaders[pIdx]);
            objectiveSummary = isRelicBoss
                ? ("XUAN YU PAST CH." + std::to_string(sub) + "/20 (40 Waves): Memory Projection Boss + Shop Relic!")
                : ("XUAN YU PAST CH." + std::to_string(sub) + "/20 (40 Waves): Uncover the Zombie Queen's Past & Unlock " + (hasTroopReward ? rw.title : std::string("Mastery")) + "!");
            presentCharacters = { 0, 1, 3, 4 };
            script = {
                { 4, "EMPRESS XUAN YU", "Memory of the Zombie Queen (Sub-Stage 4-" + std::to_string(sub) + ")",
                  kXuanYuPastLine1[pIdx],
                  kXuanYuPastLine2[pIdx],
                  DialogueAction::CastQiAura },
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "By the stars... these Jade Sanctum sub-stages are fragments of Xuan Yu's own memory!",
                  "She wasn't our enemy—she sacrificed her mortal life 300 years ago to seal Vladrik's undead plague!",
                  DialogueAction::CastArcane },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "And Lord Vladrik's Blood Moon Mirror has been puppeteering her crown against her will!",
                  "Hold firm across all 40 waves—we must reach 4-20 and free Empress Xuan Yu from her 300-year curse!",
                  DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  isRelicBoss ? "Break the Blood Moon Mirror's projection and free another piece of Xuan Yu's soul!"
                              : "We hear your memory, Princess Xuan Yu! Forward to 4-20—we will liberate you!",
                  "", DialogueAction::RaiseCommand }
            };
        } else if (stageNum == 80) {
            chapterHeader = "ACT IV GRAND FINALE · STAGE 4-20: PAST CH.20 - LIBERATION OF EMPRESS XUAN YU";
            objectiveSummary = "FINAL PAST CHAPTER: Duel Cursed Empress Xuan Yu (250,000 HP, 5 Phases) to free her soul!";
            presentCharacters = { 0, 1, 3, 4 };
            script = {
                { 4, "EMPRESS XUAN YU", "Cursed Zombie Queen (Final Memory Seal)",
                  "You now know my entire past, Commander Aldric! Vladrik's Blood Moon Mirror forces",
                  "my FIVE Celestial Taiji Phases upon you—shatter my cursed crown and set me free!", DialogueAction::CastQiAura },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Three hundred years she bore the curse alone to protect humanity! Knights of",
                  "the Citadel—strike the Blood Mirror's chains without hesitation!", DialogueAction::SaluteSword },
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "Once we break her 250,000 HP cursed shell, Princess Xuan Yu will awaken as our",
                  "First Dawn General [W/A/S/D] to march against Lord Vladrik!", DialogueAction::CastArcane },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Your 300-year vigil ends tonight, Xuan Yu! Break the Blood Moon curse—CHARGE!", "", DialogueAction::RaiseCommand }
            };
        } else if (stageNum >= 81 && stageNum <= 99) {
            int sub = GetStageInAct(stageNum);
            bool isRelicBoss = (sub == 5 || sub == 10 || sub == 15);
            chapterHeader = "ACT V · STAGE 5-" + std::to_string(sub) + ": DAWN ALLIANCE & VAMPIRE DOMINION";
            objectiveSummary = (sub == 1)
                ? "ACT V (20 Airborne Elite Waves): Xuan Yu unlocked! Clear 5-1 for Sir Galahad (W/A/S/D)!"
                : ((sub <= 4)
                    ? ("ACT V (20 Airborne Elite Waves): Clear 5-" + std::to_string(sub) + " to unlock the next General (4-20 to 5-4)!")
                    : "ACT V (20 Airborne Elite Waves): Winged Vampires strike downward! Deploy 1 General (W/A/S/D + 1-2-3)!");
            presentCharacters = (sub == 1) ? std::vector<int>{ 0, 9, 1, 8 }
                              : (sub == 2) ? std::vector<int>{ 0, 3, 9, 8 }
                              : (sub == 3) ? std::vector<int>{ 0, 7, 9, 8 }
                                           : std::vector<int>{ 0, 9, 7, 8 };
            if (sub == 1) {
                script = {
                    { 9, "EMPRESS XUAN YU", "Reborn Dawn General (New Kingdom Silk)",
                      "You defeated me with honor at 4-20, Lord Aldric! I join your Citadel NOW in Azure",
                      "Kingdom silk—press [W/A/S/D] to pilot me and fight beside Sir Galahad!", DialogueAction::CastQiAura },
                    { 1, "SIR GALAHAD", "Paladin General Candidate",
                      "Stand firm! Clear Stage 5-1 and I step onto the field as General #2 of our",
                      "5-General Alliance (4-20 through 5-4)!", DialogueAction::SaluteSword },
                    { 8, "LORD VLADRIK", "Crimson Vampire Sovereign",
                      "Ha! The mortal seal is broken! Rise, winged Blood Thralls, Arbalests & Dread",
                      "Cavaliers—rain crimson terror down from the skies across 20 elite waves!", DialogueAction::ThreatenBoss },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Only ONE General may lead the field at a time (~50,000 HP)! Pilot Xuan Yu",
                      "cleanly ([A] heals behind the gate) and strike skyward against the Vampires!", DialogueAction::RaiseCommand }
                };
            } else if (sub >= 2 && sub <= 4) {
                int allySpeaker = (sub == 2) ? 3 : (sub == 3) ? 7 : 0;
                std::string allyName = (sub == 2) ? "LADY ZEPHYR" : (sub == 3) ? "CAPTAIN LYRA" : "LORD ALDRIC";
                std::string allyRole = (sub == 2) ? "Frost General Candidate [5-2]" : (sub == 3) ? "Sky General Candidate [5-3]" : "Supreme General Candidate [5-4]";
                std::string unlockDesc = (sub == 2) ? "Lady Zephyr as Playable General #3" : (sub == 3) ? "Captain Lyra as Playable General #4" : "High Commander Aldric as Playable General #5";
                script = {
                    { 8, "LORD VLADRIK", "Crimson Vampire Sovereign",
                      "My flying Vampires swoop from above the battlements! No stone gate endures forever!",
                      "", DialogueAction::ThreatenBoss },
                    { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                      "Deploy one General onto the field—move with [W/A/S/D], press [A] inside our",
                      "gate to recover HP, or click the General / [1][2][3] to unleash active Skills!", DialogueAction::CastQiAura },
                    { allySpeaker, allyName, allyRole,
                      "Hold through these 20 airborne elite waves and unlock " + unlockDesc + "!",
                      "Don't forget [RALLY ARMY] and [CHARGE EAST] on the General HUD!",
                      (allySpeaker == 3 ? DialogueAction::CastArcane : DialogueAction::RaiseCommand) }
                };
            } else {
                script = {
                    { 8, "LORD VLADRIK", "Crimson Vampire Sovereign",
                      isRelicBoss
                          ? "My Crimson Lieutenants descend tonight! Let blood rain flood your courtyard!"
                          : "Six times the tide, night after night! Even your strongest General cannot stand alone!",
                      "", DialogueAction::ThreatenBoss },
                    { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                      "Keep your active General weaving forward and back with [W/A/S/D] while our",
                      "troops anchor both lanes! Time Skills [1][2][3] cleanly against dense packs!", DialogueAction::CastQiAura },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      isRelicBoss ? "Eliminate Vladrik's Calamity Vanguard and claim the Citadel Shop Relic!"
                                  : "Combined arms and General command! Drive the Vampire legion toward 5-20!", "", DialogueAction::RaiseCommand }
                };
            }
        } else if (stageNum == 100) {
            chapterHeader = "ACT V GRAND FINALE · STAGE 5-20: ECLIPSE OF THE BLOOD MOON";
            objectiveSummary = "ACT V BOSS: Vanquish Lord Vladrik's Avatar (320,000 HP, 5 Sanguine Phases)!";
            presentCharacters = { 0, 9, 1, 8 };
            script = {
                { 8, "LORD VLADRIK", "Crimson Vampire Sovereign",
                  "I slumbered beneath fallen dynasties while Liches and Empresses played war!",
                  "Tonight the Blood Moon crowns Aldric's Citadel—kneel before 320,000 HP of night!", DialogueAction::ThreatenBoss },
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  "Careful, Lord Aldric! Even if we shatter his 320,000 HP vessel here at 5-20, his",
                  "true Progenitor Empire spans Acts 6 through 12—where his real form holds 150x this HP!", DialogueAction::CastQiAura },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "One hundred battles fought shoulder to shoulder! Let us crush his Act V Avatar",
                  "first and march into the Blood Moon Citadel of Act VI!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "FOR HUMANITY AND DAWN! STRIKE DOWN VLADRIK'S AVATAR AND OPEN ACT VI!", "", DialogueAction::RaiseCommand }
            };
        } else if (stageNum >= 101 && stageNum <= 239) {
            int act = GetStageAct(stageNum);
            int sub = GetStageInAct(stageNum);
            bool isActBoss = (sub == 20);
            chapterHeader = "ACT " + std::to_string(act) + " · STAGE " + std::to_string(act) + "-" + std::to_string(sub) + ": CRUSADE TOWARD THE SUPREME VAMPIRE EMPEROR";
            objectiveSummary = isActBoss
                ? ("ACT " + std::to_string(act) + " BOSS: Defeat the Vampire Sovereign across 5 Blood Phases to unlock Act " + std::to_string(act + 1) + "!")
                : ("ACT " + std::to_string(act) + " WAR MARCH: Multi-thousand HP Vampire & Undead legions guard the road to Stage 12-20!");
            presentCharacters = { 0, 9, 1, 8 };
            script = {
                { 8, "SUPREME EMPEROR VLADRIK", "Voice from the Twelfth Sanctum (Stage 12-20)",
                  isActBoss
                      ? ("You dare challenge my Act " + std::to_string(act) + " Regent? At Stage 12-20 I await with 48,000,000 HP—150 times my 5-20 vessel!")
                      : ("Welcome to Act " + std::to_string(act) + ", mortals! Every minion here drinks from my Progenitor chalice and rises with thousands of HP!"),
                  "My curse shall nerf your defenders while my blood aura buffs every undead on the field!", DialogueAction::ThreatenBoss },
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  "The deeper we march from Act 6 to Act 12, the denser the Progenitor blood-mist grows!",
                  "Combine our 10 Boutique Elite Support & High-Altitude units with Ultimate Heroes!", DialogueAction::CastQiAura },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Enemy vanguard HP is reaching into the thousands! Keep Archangels, Grand Hierophants,",
                  "and Dragon Empyreans buffing our frontline!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  isActBoss ? ("Crush the Act " + std::to_string(act) + " Sovereign and break open Act " + std::to_string(act + 1) + "!")
                            : ("Hold the line through Stage " + std::to_string(act) + "-" + std::to_string(sub) + "! Onward to Stage 12-20!"),
                  "", DialogueAction::RaiseCommand }
            };
        } else {
            chapterHeader = "ACT XII ULTIMATE FINALE · STAGE 12-20: SUPREME VAMPIRE EMPEROR VLADRIK";
            objectiveSummary = "ULTIMATE FINAL BOSS: Supreme Vampire Emperor (48,000,000 HP [150x 5-20], Summons Bosses & Thousand-HP Legions, Nerfs Defenders & Buffs Undead)!";
            presentCharacters = { 0, 9, 1, 8 };
            script = {
                { 8, "EMPEROR VLADRIK OMEGA", "Supreme Vampire Emperor (48,000,000 HP - 150x 5-20)",
                  "BEHOLD MY TRUE PROGENITOR FORM AT STAGE 12-20! My 48,000,000 HP is 150 TIMES my",
                  "5-20 avatar! I summon Calamity Bosses and multi-thousand-HP legions, nerf your army, and buff all Undead!", DialogueAction::ThreatenBoss },
                { 9, "EMPRESS XUAN YU", "Liberated Dawn General",
                  "Three hundred years of sorrow end here! Watch for his Supreme Eclipse Nerf (-28% DMG",
                  "& -50% SPD to our troops) and his Blood Pact Buff (+3,500 HP & +30% DMG to all Undead)!", DialogueAction::CastQiAura },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "He even summons Grave Titans, Abyssal Butchers, and Nether Colossi every phase!",
                  "Unleash every Shop Elite, Ultimate Champion, and General Skill we possess!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "240 STAGES OF WAR LEAD TO THIS MOMENT! ANNIHILATE HIS 48,000,000 HP AND SAVE THE WORLD!", "", DialogueAction::RaiseCommand }
            };
        }

        // Sub-Stage Pre-Battle Briefing (Acts 6-7 Rescue Maidens: 6-1S..7-19S)
        if (!isPostBattle && isSubStageDialogue && subStageIdx >= 0) {
            int sIdx = std::clamp(subStageIdx, 0, 19);
            int hostStg = GetSubStageHostStageNum(sIdx);
            UnitType mType = static_cast<UnitType>(static_cast<int>(UnitType::SubMaiden01) + sIdx);
            const ExtraTroopSpec* mSpec = GetExtraTroopSpec(mType);
            std::string mName = mSpec ? std::string(mSpec->unitName) : "Wu Village Support Maiden";
            chapterHeader = "WU VILLAGE SUB-STAGE · STAGE " + FormatStageCode(hostStg) + "S: RESCUE " + mName;
            objectiveSummary = "SUB-STAGE EXPEDITION (12 Waves): Repel the Jiangshi & Vampire encirclement to recruit " + mName + "!";
            presentCharacters = { 0, 9, 1, 3 };
            script = {
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  "Commander Aldric, a distress flare just rose from an outer shrine of Ngo Gia Thon!",
                  mName + " is holding a sanctuary barrier against a 12-wave Jiangshi and Vampire siege!", DialogueAction::CastQiAura },
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "Our 2x expanded frontier battlefield gives us wide flanking avenues, yet the enemy has",
                  "stationed Feijiang Specters at Wave 6 and a Hanba Drought Sovereign at Wave 12!", DialogueAction::CastArcane },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "And look behind our expanded Castle Wall—hundreds of townspeople and Wu Village refugees",
                  "are watching from the royal boulevards. We cannot let a single Undead breach the gate!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Establish our ore economy across the close and mid-field mines immediately!",
                  "How are the gate causeways holding with the new vanguard formations, Galahad?", DialogueAction::RaiseCommand },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "The widened 162-unit drawbridges and eastern gate plaza let our squads deploy cleanly",
                  "onto the field without a single soldier ever getting wedged behind the curtain wall!", DialogueAction::SaluteSword },
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  (sIdx == 19)
                      ? "This final Sub-Stage Maiden is an Imperial Treasury Alchemist who transmutes gold on the field!"
                      : "Once rescued, " + mName + " will join our roster with active healing, cleanse, and sanctuary auras!",
                  "Let us break their ritual circle before her spiritual barrier falters!", DialogueAction::CastQiAura },
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "Watch for Hypnosis Undead weaving through the middle waves—deploy Wu Clan legends or",
                  "long-range mages to shatter their trance before our frontline turns on itself!", DialogueAction::CastArcane },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "All divisions, march out across the grand causeway! Secure Sub-Stage " + FormatStageCode(hostStg) + "S",
                  "and bring " + mName + " home to the Citadel Alliance!", DialogueAction::RaiseCommand }
            };
        }

        // Expand all Pre-Battle Dialogues to a rich 8-10 scene tactical & narrative council conversation!
        if (!isPostBattle && !isSubStageDialogue) {
            int actNum = GetStageAct(stageNum);
            int subNum = GetStageInAct(stageNum);
            StageRewardInfo rw = GetStageRewardInfo(stageNum);
            bool hasGrim = false, hasZephyr = false, hasLyra = false, hasAllyXuan = false, hasGalahad = false;
            for (int cid : presentCharacters) {
                if (cid == 1) hasGalahad = true;
                if (cid == 2) hasGrim = true;
                if (cid == 3) hasZephyr = true;
                if (cid == 7) hasLyra = true;
                if (cid == 9) hasAllyXuan = true;
            }
            if (!hasGalahad && presentCharacters.size() < 4) {
                presentCharacters.push_back(1);
                hasGalahad = true;
            }
            if (stageNum >= 4 && !hasZephyr && !hasGrim && presentCharacters.size() < 4) {
                presentCharacters.push_back(3);
                hasZephyr = true;
            }

            std::vector<DialogueLine> extraPre;
            if (actNum == 1) {
                extraPre.push_back({
                    1, "SIR GALAHAD", "Knight Captain",
                    "My Lord, our engineers have expanded the Royal City behind the Castle Wall twofold and",
                    "surveyed the 2x deeper eastern battlefield! The townspeople are walking the inner plazas in peace.",
                    DialogueAction::SaluteSword
                });
                extraPre.push_back({
                    0, "LORD ALDRIC", "Fortress Commander",
                    "Good! With the widened gatehouse causeway and 2x deeper warzone, our squads can march straight",
                    "out of the gate in wide formations without ever crowding or clipping back behind the wall.",
                    DialogueAction::RaiseCommand
                });
                if (hasGrim) {
                    extraPre.push_back({
                        2, "GRIM IRONBEARD", "Master Delver",
                        "Aye! And look at those gleaming Sunstone veins stretching from the moat all the way to the",
                        "mid-field ridges! Protect my Miners and Gold Caravans, and our war chest will never run dry!",
                        DialogueAction::StrikeHammer
                    });
                } else if (hasZephyr) {
                    extraPre.push_back({
                        3, "LADY ZEPHYR", "Arch-Cryomancer",
                        "With double the tactical depth east of the river moat, our ranged mages and archers can",
                        "layer frost and fire kill-zones long before the undead vanguard reaches the drawbridge!",
                        DialogueAction::CastArcane
                    });
                }
                extraPre.push_back({
                    1, "SIR GALAHAD", "Knight Captain",
                    "The citizens behind the wall paused by the market stalls and cathedral square to cheer our",
                    "column as we mustered. Every shield we raise at Stage " + FormatStageCode(stageNum) + " protects their homes!",
                    DialogueAction::SaluteSword
                });
                extraPre.push_back({
                    0, "LORD ALDRIC", "Fortress Commander",
                    "Hold the eastern approaches, rotate wounded vanguard squads, and claim victory at Stage " + FormatStageCode(stageNum) + "!",
                    "When the last undead falls, we reconvene at the council dais to review our spoils!",
                    DialogueAction::RaiseCommand
                });
            } else if (actNum == 2 || actNum == 3) {
                extraPre.push_back({
                    1, "SIR GALAHAD", "Knight Captain",
                    "Both the North Gatehouse and South Gatehouse causeways are clear, Commander! Across this 2x",
                    "expanded dual-lane battlefield, enemy columns will have to cross wide tracts of open killing ground!",
                    DialogueAction::SaluteSword
                });
                extraPre.push_back({
                    hasLyra ? 7 : 3,
                    hasLyra ? "CAPTAIN LYRA" : "LADY ZEPHYR",
                    hasLyra ? "Sky Rider Vanguard" : "Arch-Cryomancer",
                    "Look back inside our expanded Royal Citadel—merchants, scholars, and nobles are strolling along",
                    "the eight grand avenues behind the wall, trusting our dual-gate garrison to hold the abyss at bay!",
                    hasLyra ? DialogueAction::RaiseCommand : DialogueAction::CastArcane
                });
                extraPre.push_back({
                    0, "LORD ALDRIC", "Fortress Commander",
                    "Never let an elite pack or Headless Horseman slip past our mid-field line! Keep both East-Bank",
                    "Gear-Lift Hoppers running at full tilt while our frontline anchors both drawbridges!",
                    DialogueAction::RaiseCommand
                });
                extraPre.push_back({
                    3, "LADY ZEPHYR", "Arch-Cryomancer",
                    (actNum == 3)
                        ? "Beware: from Stage 3-10 onward, the first Hypnosis Undeadchanters weave mind-control hexes into the mist!"
                        : "Notice the Armored Juggernauts mixed into their flag waves—use armor-shredding specialists and siege kegs!",
                    "Keep our Priests and Field Medics staggered behind the shield wall!",
                    DialogueAction::CastArcane
                });
                extraPre.push_back({
                    0, "LORD ALDRIC", "Fortress Commander",
                    "Sound the twin gate war horns! Secure Stage " + FormatStageCode(stageNum) + " (" + rw.title + ")",
                    "and report back here for our post-battle council debriefing!",
                    DialogueAction::RaiseCommand
                });
            } else if (actNum == 4) {
                extraPre.push_back({
                    1, "SIR GALAHAD", "Knight Captain",
                    "Even within this 2x expanded Jade Sanctum memory realm, the vision of our thriving Royal City",
                    "behind the fortress wall reminds us why Princess Xuan Yu endured three hundred years of solitude!",
                    DialogueAction::SaluteSword
                });
                extraPre.push_back({
                    3, "LADY ZEPHYR", "Arch-Cryomancer",
                    "All forty waves draw from the entire Undead bestiary plus spectral Hypnosis Chanters!",
                    "We must use the full depth of this 2x warzone to intercept Calamity Mini-Bosses on every flag wave!",
                    DialogueAction::CastArcane
                });
                extraPre.push_back({
                    4, "EMPRESS XUAN YU", "Memory of the Zombie Queen",
                    "Every league you advance across this sanctum loosens Vladrik's Blood Moon chains upon my crown...",
                    "Show me that humanity's steel and compassion can endure to the final wave!",
                    DialogueAction::CastQiAura
                });
                extraPre.push_back({
                    0, "LORD ALDRIC", "Fortress Commander",
                    "You heard her memory! Hold the expanded sanctum lanes through all 40 waves at Stage " + FormatStageCode(stageNum) + ",",
                    "and we shall speak again at the victory council when this memory seal is broken!",
                    DialogueAction::RaiseCommand
                });
            } else {
                // Acts V - XII (Stages 5-1 to 12-20)
                extraPre.push_back({
                    9, "EMPRESS XUAN YU", "Allied Dawn General",
                    "Behind our widened Castle Wall, the townspeople of the Royal Metropolis and Ngo Gia Thon walk",
                    "shoulder to shoulder along the lantern-lit boulevards. Their faith fuels my Sapphire Taiji Lotus!",
                    DialogueAction::CastQiAura
                });
                extraPre.push_back({
                    1, "SIR GALAHAD", "Knight Captain",
                    "With our 2x expanded battlefield and widened eastern gate exits, even our largest x9 and x15 squads",
                    "stream out onto the highway in flawless order without ever jamming at the gatehouse arch!",
                    DialogueAction::SaluteSword
                });
                extraPre.push_back({
                    0, "LORD ALDRIC", "Fortress Commander",
                    (actNum >= 6 && actNum <= 7)
                        ? "Remember: Wu Clan Legends (Tier SS & SSS) resist 55% of Hypnosis duration and unleash 9-skill martial kits!"
                        : "Deploy one playable General with [W/A/S/D] and time Skills [1][2][3] whenever Vampire elites dive!",
                    "Keep our Sun Clerics, Sub-Stage Maidens, and Ultimate Champions covering the frontline!",
                    DialogueAction::RaiseCommand
                });
                extraPre.push_back({
                    8, (stageNum == 240) ? "EMPEROR VLADRIK OMEGA" : "LORD VLADRIK",
                    "Crimson Vampire Sovereign",
                    "Boast while you can, mortals! My 70 Hypnosis Vampires and 55 Hypnosis Undead will turn your own",
                    "knights against each other across your precious two-league battlefield!",
                    DialogueAction::ThreatenBoss
                });
                extraPre.push_back({
                    0, "LORD ALDRIC", "Fortress Commander",
                    "Your hypnosis tricks break against our discipline, Vladrik! Vanguard—advance into Stage " + FormatStageCode(stageNum) + "!",
                    "When the battlefield is cleansed, we gather here for our victory council!",
                    DialogueAction::RaiseCommand
                });
            }

            // Insert extraPre right before the final rallying line so the pre-battle conversation flows naturally (8-9 lines total!)
            if (!script.empty()) {
                DialogueLine lastLine = script.back();
                script.pop_back();
                for (const auto& el : extraPre) script.push_back(el);
                script.push_back(lastLine);
            } else {
                script = extraPre;
            }
        }

        // =========================================================================
        // MANDATORY POST-BATTLE VICTORY DIALOGUE (Plays after winning any Stage / Sub-Stage before StageClear!)
        // =========================================================================
        if (isPostBattle) {
            script.clear();
            presentCharacters.clear();
            int actNum = GetStageAct(stageNum);
            int subNum = GetStageInAct(stageNum);
            StageRewardInfo rw = GetStageRewardInfo(stageNum);

            if (isSubStageDialogue && subStageIdx >= 0) {
                int sIdx = std::clamp(subStageIdx, 0, 19);
                int hostStg = GetSubStageHostStageNum(sIdx);
                UnitType mType = static_cast<UnitType>(static_cast<int>(UnitType::SubMaiden01) + sIdx);
                const ExtraTroopSpec* mSpec = GetExtraTroopSpec(mType);
                std::string mName = mSpec ? std::string(mSpec->unitName) : "Wu Village Support Maiden";
                chapterHeader = "VICTORY DEBRIEFING · SUB-STAGE " + FormatStageCode(hostStg) + "S CLEARED!";
                objectiveSummary = "POST-BATTLE COUNCIL: " + mName + " rescued & Ngo Gia Thon sanctuary secured!";
                presentCharacters = { 0, 9, 1, 3 };
                script = {
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "The final Hanba Jiangshi has crumbled to ash! Sub-Stage " + FormatStageCode(hostStg) + "S is secure,",
                      "and the outer shrine of Ngo Gia Thon stands unharmed!", DialogueAction::RaiseCommand },
                    { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                      mName + " steps out from the sanctuary circle and bows in gratitude to our vanguard!",
                      "Her spiritual staff is already resonating with our Citadel banner.", DialogueAction::CastQiAura },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      (sIdx == 19)
                          ? "With her Daoist Treasury alchemy (+135G periodic transmutation & +25% speed aura), our late-game economy is stronger than ever!"
                          : "Her active healing pulse, crowd-control cleanse, and sanctuary armor aura will save countless lives against the Vampire legions!",
                      "Even the hypnosis curses dissipated the moment her bell chimed!", DialogueAction::CastArcane },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Look back toward our expanded Royal City behind the Castle Wall—the townspeople and merchants",
                      "have gathered along the grand boulevard with lanterns to welcome " + mName + " into the keep!", DialogueAction::SaluteSword },
                    { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                      "Every maiden we rescue strengthens the bond between Ngo Gia Thon and Aldric's Citadel.",
                      "Vladrik's lieutenants never expected humanity and the Wu Clan to unite so completely!", DialogueAction::CastQiAura },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Escort " + mName + " to the Royal Citadel barracks and distribute the Village Coin bounty!",
                      "Let us sign the victory ledger and prepare our next campaign march!", DialogueAction::RaiseCommand }
                };
            } else if (stageNum == 5) {
                chapterHeader = "VICTORY DEBRIEFING · STAGE 1-5: THE JADE RIFT SUBSIDES";
                objectiveSummary = "POST-BATTLE COUNCIL: Empress Xuan Yu withdraws through the closing Jade Rift!";
                presentCharacters = { 0, 1, 3, 4 };
                script = {
                    { 4, "EMPRESS XUAN YU", "Daoist Sovereign",
                      "Impressive, mortals... For two full minutes your shield wall and frost mages held back my",
                      "Jade Rift without yielding a single stone of your gatehouse!", DialogueAction::CastQiAura },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Wait—she is halting her undead cohort and tossing a chest of royal tribute onto the causeway!",
                      "Why test our defenses only to withdraw when the portal closes?", DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Did you see her eyes beneath that golden talisman crown? There was sorrow, not malice—almost",
                      "as if an unseen crimson mirror were forcing her hand from afar!", DialogueAction::CastArcane },
                    { 4, "EMPRESS XUAN YU", "Daoist Sovereign",
                      "Grow stronger, Commander Aldric. Slay the Lich Lords blocking the eastern highway, and come",
                      "find the truth waiting within my Jade Sanctum at Act IV... Farewell for now!", DialogueAction::CastQiAura },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Behind our expanded Castle Wall, the townspeople are cheering from the market square and",
                      "cathedral steps! Not a single monster set foot inside their streets!", DialogueAction::SaluteSword },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "We will remember her words. For now, collect the Gold Caravan charter and Shop Relic,",
                      "tend to our wounded knights, and prepare to march toward Stage 1-6!", DialogueAction::RaiseCommand }
                };
            } else if (stageNum == 80) {
                chapterHeader = "VICTORY DEBRIEFING · STAGE 4-20: LIBERATION OF EMPRESS XUAN YU";
                objectiveSummary = "POST-BATTLE COUNCIL: The 300-Year Blood Moon Curse is shattered! Xuan Yu joins as Dawn General #1!";
                presentCharacters = { 0, 9, 1, 3 };
                script = {
                    { 9, "EMPRESS XUAN YU", "Liberated Dawn General",
                      "The crimson chains of Vladrik's Blood Moon Mirror have finally shattered... After three hundred",
                      "years in the cold dark, I can feel the warmth of the sun upon my face again!", DialogueAction::CastQiAura },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Welcome back to the living world, Princess Xuan Yu. We walked through all twenty chapters of",
                      "your memory sanctum—we know everything you sacrificed to seal the undead plague for humanity.", DialogueAction::RaiseCommand },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Your golden mourning talismans have transformed into Ivory and Sapphire Kingdom silk!",
                      "And your Celestial Taiji Qi now mends our soldiers instead of binding corpses!", DialogueAction::CastArcane },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Hark! The bells of our expanded Royal Cathedral behind the Castle Wall are ringing in celebration!",
                      "Every citizen along the grand avenues is saluting the Dawn Empress who saved their ancestors!", DialogueAction::SaluteSword },
                    { 9, "EMPRESS XUAN YU", "Liberated Dawn General",
                      "Yet my liberation will awaken Lord Vladrik's fury. Even now, his flying Vampire Dominion rises",
                      "across Act V—and his true Progenitor Empire stretches all the way to the Twelfth Sanctum at 12-20!", DialogueAction::CastQiAura },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Then we face him together! Stand beside me as our First Playable General [W/A/S/D], Xuan Yu.",
                      "Let us record this historic victory and march into Act V!", DialogueAction::RaiseCommand }
                };
            } else if (stageNum == 240) {
                chapterHeader = "ULTIMATE VICTORY DEBRIEFING · STAGE 12-20: DAWN OVER THE TWELFTH SANCTUM";
                objectiveSummary = "GRAND FINALE COUNCIL: Supreme Vampire Emperor Vladrik (48,000,000 HP) is vanquished forever!";
                presentCharacters = { 0, 9, 1, 3 };
                script = {
                    { 8, "EMPEROR VLADRIK OMEGA", "Fallen Vampire Progenitor",
                      "Impossible... My forty-eight million lifeblood reserves... my forty-one summoned Undead Overlords...",
                      "shattered by mortal steel, Ngo Gia martial arts, and a liberated Zombie Queen?!", DialogueAction::ThreatenBoss },
                    { 9, "EMPRESS XUAN YU", "Liberated Dawn General",
                      "Your eternal night is over, Vladrik! The last drop of your Sanguine Plague evaporates beneath",
                      "the Nine-Heavens Lotus, and the ten million souls you enslaved are finally at peace!", DialogueAction::CastQiAura },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Across all five leagues of our expanded battlefield, the crimson eclipse is breaking!",
                      "Golden sunlight is pouring over the Twin Gatehouses and the castle moat!", DialogueAction::SaluteSword },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "And look behind the Castle Wall! From the East Gate Plaza to the far Western Barbican,",
                      "every citizen, scholar, merchant, and guard in the Royal Metropolis is celebrating in the streets!", DialogueAction::CastArcane },
                    { 9, "EMPRESS XUAN YU", "Liberated Dawn General",
                      "Three centuries ago I wished upon a festival lantern that humanity would never fear the night.",
                      "Today, Commander Aldric, you and your army have fulfilled that promise across all 240 stages!", DialogueAction::CastQiAura },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "To every Knight, Miner, Mage, Sky Rider, Maiden, Wu Clan Legend, and General of Aldric's Citadel:",
                      "Peace belongs to humanity once more! Come—let us enter the Grand Hall and claim our eternal crown!", DialogueAction::RaiseCommand }
                };
            } else if ((stageNum % 20) == 0 || stageNum == 10) {
                chapterHeader = "VICTORY DEBRIEFING · STAGE " + FormatStageCode(stageNum) + ": ACT BOSS VANQUISHED!";
                objectiveSummary = "POST-BATTLE COUNCIL: Milestone Boss defeated & frontier secured for the Kingdom Alliance!";
                presentCharacters = (stageNum >= 81) ? std::vector<int>{ 0, 9, 1, 3 } : std::vector<int>{ 0, 1, 2, 3 };
                script = {
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "All five phases of the Sovereign Boss have collapsed! The battlefield east of our moat is clear,",
                      "and our widened Fortress Wall stands unbroken at Stage " + FormatStageCode(stageNum) + "!", DialogueAction::RaiseCommand },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Our vanguard squads held the 2x expanded highway with iron discipline! Not a single soldier",
                      "faltered at the gatehouse causeway even when the Phase 5 cataclysm struck!", DialogueAction::SaluteSword },
                    { (stageNum >= 81) ? 9 : 2,
                      (stageNum >= 81) ? "EMPRESS XUAN YU" : "GRIM IRONBEARD",
                      (stageNum >= 81) ? "Allied Dawn General" : "Master Delver",
                      (stageNum >= 81)
                          ? "The Vampire Regent's blood seal has shattered, opening the road into Act " + std::to_string(actNum + 1) + "!"
                          : "And my delvers hauled a mountain of Sunstone ore back up the East-Bank Gear-Lift while you hammered the boss!",
                      "The citizens walking behind our Castle Wall can sleep without fear tonight!",
                      (stageNum >= 81) ? DialogueAction::CastQiAura : DialogueAction::StrikeHammer },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "Our mages recovered a rare Relic and unlocked new archives in the Royal Codex!",
                      "Every milestone victory tempers our army for the deeper darkness ahead.", DialogueAction::CastArcane },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Hark—the townspeople in the expanded rear city plazas are cheering our returning banners",
                      "as the wounded are tended by the cathedral fountain!", DialogueAction::SaluteSword },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Well fought, commanders! Let us finalize the Stage " + FormatStageCode(stageNum) + " victory ledger,",
                      "distribute the Royal Treasury Coins, and advance our banners!", DialogueAction::RaiseCommand }
                };
            } else {
                // Standard Campaign Stage Post-Battle Debriefing (Stages 1-1..12-19)
                bool hasUnlock = (rw.kind == StageRewardKind::Troop || rw.kind == StageRewardKind::General || rw.kind == StageRewardKind::ShopItem);
                chapterHeader = "VICTORY DEBRIEFING · STAGE " + FormatStageCode(stageNum) + " SECURED!";
                objectiveSummary = hasUnlock
                    ? ("POST-BATTLE COUNCIL: Battlefield cleared! Unlocked " + rw.title + " for the Citadel!")
                    : ("POST-BATTLE COUNCIL: All waves repelled at Stage " + FormatStageCode(stageNum) + " & rear city protected!");
                presentCharacters = (stageNum >= 81) ? std::vector<int>{ 0, 9, 1, 3 }
                                  : (stageNum >= 26) ? std::vector<int>{ 0, 1, 3, 7 }
                                                     : std::vector<int>{ 0, 1, 2, 3 };
                script = {
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "The last enemy wave at Stage " + FormatStageCode(stageNum) + " has been driven from the 2x battlefield!",
                      "Sound the all-clear horn from the watchtowers!", DialogueAction::RaiseCommand },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "Casualties are light and our formations held cleanly across the wide eastern highway.",
                      "The expanded gatehouse causeway let every reinforcement squad deploy without a single jam!", DialogueAction::SaluteSword },
                    { (stageNum >= 81) ? 9 : ((stageNum >= 26) ? 7 : 2),
                      (stageNum >= 81) ? "EMPRESS XUAN YU" : ((stageNum >= 26) ? "CAPTAIN LYRA" : "GRIM IRONBEARD"),
                      (stageNum >= 81) ? "Allied Dawn General" : ((stageNum >= 26) ? "Sky Rider Vanguard" : "Master Delver"),
                      (stageNum >= 81)
                          ? "Even their Hypnosis chanters and blood-mist vanguard could not break our combined lines!"
                          : ((stageNum >= 26)
                              ? "From the skies above the Castle Wall, I can see the townspeople walking peacefully along the expanded city avenues!"
                              : "Aye! The Ore Mines out on the field yielded a fine haul, and the townsfolk behind the wall are toasting our name!"),
                      hasUnlock ? ("Better still—" + rw.title + " is now ready to join our command deck!") : "Our front line grows more seasoned with every battle!",
                      (stageNum >= 81) ? DialogueAction::CastQiAura : ((stageNum >= 26) ? DialogueAction::RaiseCommand : DialogueAction::StrikeHammer) },
                    { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                      "I have logged the enemy wave patterns from Stage " + FormatStageCode(stageNum) + " into our tactical archives.",
                      "Each victory brings us one step closer to purging the necrotic curse from the realm.", DialogueAction::CastArcane },
                    { 1, "SIR GALAHAD", "Knight Captain",
                      "The Royal Mint stewards and quartermasters are ready at the council table with the battle spoils.",
                      "Our soldiers stand ready for your next order, Commander!", DialogueAction::SaluteSword },
                    { 0, "LORD ALDRIC", "Fortress Commander",
                      "Excellent work, everyone! Let us open the Stage " + FormatStageCode(stageNum) + " Victory Ledger,",
                      "claim our Coins and rewards, and prepare for Stage " + FormatStageCode(std::min(TOTAL_CAMPAIGN_STAGES, stageNum + 1)) + "!", DialogueAction::RaiseCommand }
                };
            }
        }

        initCharacterStageAnim();
    }

    static void populateDialogueDetails(int stageNum, bool postBattle, bool subStageMode, int subIdx,
                                        std::string& outHeader, std::string& outObjective,
                                        std::vector<int>& outCast, std::vector<DialogueLine>& outLines) {
        StoryDialogueView tmp;
        tmp.startDialogue(stageNum, postBattle, subStageMode, subIdx, true);
        outHeader = std::move(tmp.chapterHeader);
        outObjective = std::move(tmp.objectiveSummary);
        outCast = std::move(tmp.presentCharacters);
        outLines = std::move(tmp.script);
    }

    static void populateDialogueScript(int stageNum, bool postBattle, bool subStageMode, int subIdx,
                                       std::string& outHeader, std::vector<DialogueLine>& outLines) {
        std::string dummyObj;
        std::vector<int> dummyCast;
        populateDialogueDetails(stageNum, postBattle, subStageMode, subIdx, outHeader, dummyObj, dummyCast, outLines);
    }

    void startPart1Dialogue(int p1Idx, bool pureStoryNode, bool archiveReplay = false) {
        int idx = std::clamp(p1Idx, 0, PART1_STAGE_COUNT - 1);
        const Part1StageSpec& psp = GetPart1StageSpec(idx);
        currentStage = TOTAL_CAMPAIGN_STAGES + 1 + idx;
        isPostBattle = false;
        isSubStageDialogue = false;
        subStageIdx = -1;
        isArchiveReplay = archiveReplay;
        isPart1StoryNode = pureStoryNode;
        part1StageIdx = idx;
        currentLineIdx = 0;
        animTimer = 0.0f;
        lineTimer = 0.0f;
        camEyeX = -26.0f; camEyeY = 24.0f; camEyeZ = 56.0f;
        camTargetX = 0.0f; camTargetY = 8.5f; camTargetZ = 0.0f;
        camShake = 0.0f;
        script.clear();
        presentCharacters.clear();

        chapterHeader = std::string("PART 1 · ACT 1 · ") + psp.code + " · " + psp.name +
                        (pureStoryNode ? " [STORY CHAPTER]" : " [3RD-PERSON COMBAT BRIEFING]");
        objectiveSummary = pureStoryNode
            ? "STORY CHRONICLE: Witness the aftermath of Stage 12-20 and the opening of the 12-Part Saga!"
            : "3RD-PERSON COMBAT: WASD to move behind hero, Right-Drag to orbit camera, TAB or Pills to switch hero, [1-3] Skills!";

        if (idx == 0) {
            presentCharacters = { 0, 9, 1, 7 };
            script = {
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Stage 12-20 is behind us... Supreme Vampire Emperor Vladrik has finally fallen.",
                  "The 12 Prologue Acts of our Dawn Crusade are complete—yet look up at the dawn sky!", DialogueAction::RaiseCommand },
                { 9, "EMPRESS XUAN YU", "Liberated Dawn General",
                  "That tear across the horizon is no Blood Moon! When Vladrik's throne shattered,",
                  "it broke the ancient seal binding the Outer Realms. Part 1 of our true trial begins now!", DialogueAction::CastQiAura },
                { 7, "CAPTAIN LYRA", "Valkyrie Sky-Marshal",
                  "From across the shattered clouds, portals are opening toward lands untouched by Vladrik.",
                  "My valkyrie wings can feel ten massive Rift Pillars humming beyond the eastern ridge.", DialogueAction::SaluteSword },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Then our Part 0 fortress wars were only the prelude! On the field ahead,",
                  "we will take the vanguard personally—and lead each assault shoulder-to-shoulder!", DialogueAction::SaluteSword },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Gather every champion of the Order! Forward to Stage 1-2: the Astral Breach Causeway!",
                  "", DialogueAction::RaiseCommand }
            };
        } else if (idx == 2) {
            presentCharacters = { 9, 7, 3, 1 };
            script = {
                { 7, "CAPTAIN LYRA", "Valkyrie Sky-Marshal",
                  "The vanguard rift has cleared, yet strange frost winds and fox-fire trails are drifting",
                  "out of the shattered sky! Other realms are colliding with ours!", DialogueAction::SaluteSword },
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "Elves, Fox-Kin, Dwarves, Automatons, even Seraphs and Dragon-Kin—these echoes",
                  "are pulling champions and forgotten curses alike into the First Rift.", DialogueAction::CastArcane },
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  "If those realms destabilize, ten Sovereign Wardens will turn the horizon to ash.",
                  "Our Generals must fight right at the frontlines along the Crimson Causeway!", DialogueAction::CastQiAura },
                { 1, "SIR GALAHAD", "Knight Captain",
                  "And every time we shift command between heroes on the battlefield, our sight stays locked",
                  "right behind whoever leads the charge! Ready steel for Stage 1-4!", DialogueAction::SaluteSword }
            };
        } else if (idx == 5) {
            presentCharacters = { 0, 9, 2, 7 };
            script = {
                { 2, "GRIM IRONBEARD", "Master Delver",
                  "Ha! That First Rift Warden hit like a falling mountain, yet our vanguard held fast!",
                  "Wait till ye see the Obsidian Bridge ahead—pure shadow stone forged before Aldric's Citadel!", DialogueAction::StrikeHammer },
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  "Five stages into Part 1, and every race rallying to our banner grows stronger together.",
                  "Beyond Obsidian Bridge lies the Outer Spire where the Archon guards the seal.", DialogueAction::CastQiAura },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  "Swear the Oath of the New Order! Keep your Generals moving behind the frontline shield,",
                  "and break the Obsidian Bridge at Stage 1-7!", DialogueAction::RaiseCommand }
            };
        } else if (idx == 7) {
            presentCharacters = { 9, 7, 3, 0 };
            script = {
                { 3, "LADY ZEPHYR", "Arch-Cryomancer",
                  "Look up through the dust, Commander—the Astral Spire rises above the breached bridge!",
                  "Beyond its summit lie Parts 2 through 11 of our chronicles—sealed behind the Archon.", DialogueAction::CastArcane },
                { 7, "CAPTAIN LYRA", "Valkyrie Sky-Marshal",
                  "Even though Parts 2 to 11 are still uncharted horizon beyond this storm,",
                  "clearing this Spire will cement our foothold across the shattered realms!", DialogueAction::SaluteSword },
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  "Two battles remain in Act 1: storm the Citadel Courtyard at 1-9, then face the Archon at 1-10!",
                  "", DialogueAction::CastQiAura }
            };
        } else {
            presentCharacters = { 0, 9, 1, 7 };
            script = {
                { 1, "SIR GALAHAD", "Knight Captain",
                  "Breach alert at " + std::string(psp.code) + " — " + std::string(psp.name) + "!",
                  std::string(psp.enemyIntel), DialogueAction::SaluteSword },
                { 9, "EMPRESS XUAN YU", "Allied Dawn General",
                  "Engage 3rd-Person vanguard formation! Switch seamlessly between Generals [TAB / HUD]",
                  "and unleash Skills [1-3] directly behind our hero!", DialogueAction::CastQiAura },
                { 0, "LORD ALDRIC", "Fortress Commander",
                  (idx == 9)
                      ? "Act 1 Finale! Bring down the Astral Rift Archon and prepare for Act 2 & Parts 2-11!"
                      : "Hold nothing back! Victory here opens the next node on the Part 1 Chronicle!",
                  "", DialogueAction::RaiseCommand }
            };
        }
        initCharacterStageAnim();
    }

    static void populatePart1DialogueDetails(int p1Idx, bool pureStoryNode,
                                             std::string& outHeader, std::string& outObjective,
                                             std::vector<int>& outCast, std::vector<DialogueLine>& outLines) {
        StoryDialogueView tmp;
        tmp.startPart1Dialogue(p1Idx, pureStoryNode, true);
        outHeader = std::move(tmp.chapterHeader);
        outObjective = std::move(tmp.objectiveSummary);
        outCast = std::move(tmp.presentCharacters);
        outLines = std::move(tmp.script);
    }

    void initCharacterStageAnim() {
        size_t count = presentCharacters.size();
        speakerFocus.assign(count, 0.0f);
        charYaw.assign(count, -90.0f);
        charHeadYaw.assign(count, 0.0f);
        charHeadPitch.assign(count, 0.0f);
        charHeadRoll.assign(count, 0.0f);
        charGesture.assign(count, 0.0f);
        charPosX.assign(count, 0.0f);
        charPosZ.assign(count, 0.0f);
        float spread = (count == 2) ? 20.0f : (count == 3 ? 27.0f : 32.0f);
        for (size_t i = 0; i < count; i++) {
            int cid = presentCharacters[i];
            float t = (count <= 1) ? 0.5f : ((float)i / (float)(count - 1));
            float destX = (t - 0.5f) * spread;
            float archCurve = std::abs(t - 0.5f) * 8.5f;
            charPosX[i] = destX + (destX < 0.0f ? -14.0f : 14.0f);
            charPosZ[i] = -4.2f + archCurve;
            charYaw[i] = (t < 0.5f) ? -32.0f : -148.0f;
            if (!script.empty() && cid == script[0].speakerId) speakerFocus[i] = 1.0f;
        }
    }

    int getFullLineLength() const {
        if (script.empty()) return 0;
        const auto& l = script[currentLineIdx];
        return (int)(l.line1.size() + l.line2.size());
    }

    static float smoothStep01(float x) {
        x = std::clamp(x, 0.0f, 1.0f);
        return x * x * (3.0f - 2.0f * x);
    }

    static const char* actionLabel(DialogueAction a) {
        switch (a) {
            case DialogueAction::SaluteSword:  return "ACTION: HEROIC BLADE SALUTE";
            case DialogueAction::RaiseCommand: return "ACTION: RALLYING ORDER";
            case DialogueAction::StrikeHammer: return "ACTION: DELVER SLAM";
            case DialogueAction::CastArcane:   return "ACTION: ARCANE INVOCATION";
            case DialogueAction::CastQiAura:   return "ACTION: CELESTIAL QI AURA";
            case DialogueAction::ThreatenBoss: return "ACTION: SOVEREIGN INTIMIDATION";
            default:                           return "ACTION: BRIEFING POISE";
        }
    }

    void update(float dt) {
        animTimer += dt;
        lineTimer += dt;
        if (camShake > 0.0f) camShake = std::max(0.0f, camShake - dt * 2.2f);
        if (script.empty()) return;

        const auto& curLine = script[currentLineIdx];
        int curSpeaker = curLine.speakerId;
        size_t count = presentCharacters.size();
        float spread = (count == 2) ? 20.0f : (count == 3 ? 27.0f : 32.0f);

        // Impact Camera Shake triggers subtly only on heavy martial cues
        if (curLine.action == DialogueAction::StrikeHammer && lineTimer >= 0.46f && lineTimer - dt < 0.46f) {
            camShake = 0.55f;
        } else if (curLine.action == DialogueAction::ThreatenBoss && lineTimer >= 0.25f && lineTimer - dt < 0.25f) {
            camShake = 0.35f;
        }

        // Auto-Advance Movie Mode: paced cleanly for natural speech reading + listener reaction beat
        if (autoAdvanceMovie && currentLineIdx + 1 < script.size()) {
            float revealDuration = (float)getFullLineLength() / 68.0f;
            if (lineTimer >= revealDuration + 2.35f) {
                currentLineIdx++;
                lineTimer = 0.0f;
                return;
            }
        }

        // Find active speaker slot & primary addressed listener slot (who is being spoken to!)
        int speakerSlot = 0;
        for (size_t i = 0; i < count; i++) {
            if (presentCharacters[i] == curSpeaker) { speakerSlot = (int)i; break; }
        }
        int addressedId = -1;
        if (currentLineIdx + 1 < script.size() && script[currentLineIdx + 1].speakerId != curSpeaker) {
            addressedId = script[currentLineIdx + 1].speakerId;
        } else if (currentLineIdx > 0 && script[currentLineIdx - 1].speakerId != curSpeaker) {
            addressedId = script[currentLineIdx - 1].speakerId;
        }
        int partnerSlot = (speakerSlot == 0 && count > 1) ? 1 : 0;
        for (size_t i = 0; i < count; i++) {
            if (presentCharacters[i] == addressedId) { partnerSlot = (int)i; break; }
        }

        float speakerDestX = (count <= 1) ? 0.0f : (((float)speakerSlot / (float)(count - 1)) - 0.5f) * spread;
        float partnerDestX = (count <= 1) ? 0.0f : (((float)partnerSlot / (float)(count - 1)) - 0.5f) * spread;
        bool speakerIsEnemy = (curSpeaker == 4 || curSpeaker == 5 || curSpeaker == 6 || curSpeaker == 8);

        // Two-Person Conversational Over-The-Shoulder / Social Shot Framing
        float targetEyeX = 0.0f, targetEyeY = 14.5f, targetEyeZ = 40.0f;
        float targetLookX = speakerDestX * 0.55f + partnerDestX * 0.20f, targetLookY = 9.4f, targetLookZ = 1.5f;

        if (animTimer < 1.15f) {
            // Opening Establishing Shot: natural group arrival onto the council semi-circle
            targetEyeX = -4.0f + animTimer * 3.5f;
            targetEyeY = 17.5f - animTimer * 2.0f;
            targetEyeZ = 44.0f - animTimer * 3.0f;
            targetLookX = 0.0f;
            targetLookY = 9.0f;
            targetLookZ = -1.0f;
        } else if (currentLineIdx + 1 == script.size() && script.size() >= 3) {
            // Closing Resolve Two-Shot framing speaker & fellow defenders together
            float orbit = std::min(1.0f, lineTimer / 3.2f);
            targetEyeX = (speakerDestX * 0.65f + partnerDestX * 0.35f) + (speakerDestX < 0.0f ? 9.5f : -9.5f) - orbit * 1.8f;
            targetEyeY = 12.2f - orbit * 0.8f;
            targetEyeZ = 31.0f - orbit * 2.2f;
            targetLookX = speakerDestX * 0.68f + partnerDestX * 0.22f;
            targetLookY = 9.8f;
            targetLookZ = 1.8f;
        } else if (speakerIsEnemy) {
            // Villain confrontation shot: frames looming adversary while keeping listener shoulder cue visible
            targetEyeX = speakerDestX * 0.40f + partnerDestX * 0.25f - 6.5f;
            targetEyeY = 11.4f;
            targetEyeZ = 33.5f;
            targetLookX = speakerDestX * 0.72f + partnerDestX * 0.16f;
            targetLookY = 10.6f;
            targetLookZ = 1.8f;
        } else {
            // Conversational Over-the-Shoulder Shot: gently favors speaker while keeping addressed listener in periphery
            float camBiasSide = (partnerDestX >= speakerDestX) ? 1.0f : -1.0f;
            targetEyeX = speakerDestX * 0.45f + partnerDestX * 0.45f + camBiasSide * 6.5f;
            targetEyeY = 13.4f;
            targetEyeZ = 34.5f;
            targetLookX = speakerDestX * 0.68f + partnerDestX * 0.22f;
            targetLookY = 9.5f;
            targetLookZ = 1.4f;
        }

        float camLerp = std::min(1.0f, dt * 2.9f);
        camEyeX    += (targetEyeX    - camEyeX)    * camLerp;
        camEyeY    += (targetEyeY    - camEyeY)    * camLerp;
        camEyeZ    += (targetEyeZ    - camEyeZ)    * camLerp;
        camTargetX += (targetLookX - camTargetX) * camLerp;
        camTargetY += (targetLookY - camTargetY) * camLerp;
        camTargetZ += (targetLookZ - camTargetZ) * camLerp;

        auto normDeg = [](float a) {
            while (a > 180.0f) a -= 360.0f;
            while (a < -180.0f) a += 360.0f;
            return a;
        };

        int fullLen = getFullLineLength();
        int revealed = (int)(lineTimer * 68.0f);
        bool isActivelySpeaking = (revealed < fullLen);

        bool lineHasQuestion = (curLine.line1.find('?') != std::string::npos || curLine.line2.find('?') != std::string::npos);

        float rate = std::min(1.0f, dt * 5.2f);
        for (size_t i = 0; i < count; i++) {
            int cid = presentCharacters[i];
            bool isSpk = (cid == curSpeaker);
            float targetFocus = isSpk ? 1.0f : 0.0f;
            speakerFocus[i] += (targetFocus - speakerFocus[i]) * rate;

            float t = (count <= 1) ? 0.5f : ((float)i / (float)(count - 1));
            float destX = (t - 0.5f) * spread;
            float archCurve = std::abs(t - 0.5f) * 8.5f;
            float destZ = -4.2f + archCurve + speakerFocus[i] * 2.2f;

            float moveRateX = std::min(1.0f, dt * 4.0f);
            float moveRateZ = std::min(1.0f, dt * 4.8f);
            if (i < charPosX.size()) charPosX[i] += (destX - charPosX[i]) * moveRateX;
            if (i < charPosZ.size()) charPosZ[i] += (destZ - charPosZ[i]) * moveRateZ;

            // Choose gaze target in the conversation circle:
            // Listener looks straight at active speaker; Speaker looks at addressed partner (with brief glance to bystanders if 3+ people!)
            int gazeIdx = isSpk ? partnerSlot : speakerSlot;
            if (isSpk && count >= 3 && std::fmod(lineTimer, 3.6f) > 2.3f) {
                for (size_t k = 0; k < count; k++) {
                    if ((int)k != speakerSlot && (int)k != partnerSlot) { gazeIdx = (int)k; break; }
                }
            }
            float gx = (gazeIdx < (int)charPosX.size()) ? charPosX[gazeIdx] : 0.0f;
            float gz = (gazeIdx < (int)charPosZ.size()) ? charPosZ[gazeIdx] : 0.0f;
            float dx = gx - charPosX[i];
            float dz = gz - charPosZ[i];
            float exactLookYaw = (std::abs(dx) > 0.1f || std::abs(dz) > 0.1f)
                ? (std::atan2(-dz, dx) * 57.29578f)
                : ((t < 0.5f) ? -35.0f : -145.0f);

            // Human Shoulder/Torso faces 60% toward partner + 40% angled softly open (-90 deg) toward audience
            float audienceOpenYaw = (t < 0.5f) ? -55.0f : -125.0f;
            float dBetween = normDeg(exactLookYaw - audienceOpenYaw);
            float targetBodyYaw = normDeg(audienceOpenYaw + dBetween * 0.58f);
            if (animTimer < 0.78f) {
                targetBodyYaw = (destX < 0.0f) ? 0.0f : 180.0f; // walk-in stride angle
            }

            if (i < charYaw.size()) {
                float diffBody = normDeg(targetBodyYaw - charYaw[i]);
                charYaw[i] = normDeg(charYaw[i] + diffBody * std::min(1.0f, dt * 3.4f)); // Torso turns gently & naturally
            }

            // Head-Leads-Body Tracking: Neck turns faster & precisely toward conversation partner!
            float desiredRelHeadYaw = (animTimer < 0.78f)
                ? 0.0f
                : std::clamp(normDeg(exactLookYaw - charYaw[i]), -42.0f, 42.0f);
            if (i < charHeadYaw.size()) {
                charHeadYaw[i] += (desiredRelHeadYaw - charHeadYaw[i]) * std::min(1.0f, dt * 8.8f);
            }

            // Natural Head Pitch (Speaking emphasis vs Active Listening Nods) + Human Head Tilt (Roll)
            float targetHeadPitch = 0.0f;
            float targetHeadRoll  = 0.0f;
            if (isSpk) {
                targetHeadPitch = isActivelySpeaking
                    ? (std::sin(lineTimer * 3.6f) * 3.2f + (lineHasQuestion ? -3.5f : 0.0f))
                    : 0.5f;
                targetHeadRoll = lineHasQuestion
                    ? (4.8f * smoothStep01(lineTimer * 1.4f))
                    : (std::sin(lineTimer * 1.4f + (float)i) * 3.2f);
            } else {
                // Active listener: gentle affirmative nod pulses every ~2.4s + thoughtful inquisitive head tilt
                float listenCycle = std::fmod(animTimer + (float)i * 1.15f, 2.7f);
                float nodDip = (listenCycle > 1.75f && listenCycle < 2.25f)
                    ? (std::sin(((listenCycle - 1.75f) / 0.50f) * 3.14159f) * 7.5f)
                    : 0.0f;
                targetHeadPitch = nodDip + std::sin(animTimer * 1.1f + (float)i) * 1.4f;
                targetHeadRoll  = std::sin(animTimer * 0.75f + (float)i * 1.9f) * 4.5f;
            }
            if (i < charHeadPitch.size()) charHeadPitch[i] += (targetHeadPitch - charHeadPitch[i]) * std::min(1.0f, dt * 7.5f);
            if (i < charHeadRoll.size())  charHeadRoll[i]  += (targetHeadRoll  - charHeadRoll[i])  * std::min(1.0f, dt * 5.0f);

            // Smooth Conversational Hand-Talk Blend
            float targetGest = (isSpk && isActivelySpeaking) ? (0.55f + 0.45f * std::abs(std::sin(lineTimer * 3.2f))) : 0.0f;
            if (i < charGesture.size()) charGesture[i] += (targetGest - charGesture[i]) * std::min(1.0f, dt * 6.5f);
        }
    }

    bool stepBack() {
        if (currentLineIdx > 0) {
            currentLineIdx--;
            lineTimer = 99.0f;
            autoAdvanceMovie = false; // Pause auto-play when player rewinds
        }
        return false;
    }

    bool advanceDialogue() {
        int fullLen = getFullLineLength();
        int revealed = (int)(lineTimer * 68.0f);
        if (revealed < fullLen) {
            lineTimer = (float)fullLen / 68.0f + 0.1f;
            return false;
        }
        if (currentLineIdx + 1 < script.size()) {
            currentLineIdx++;
            lineTimer = 0.0f;
            return false;
        }
        return true;
    }

    bool handleClick(int mx, int my, int screenW, int screenH) {
        float boxX = 50.0f;
        float boxW = (float)screenW - 100.0f;
        float boxY = (float)screenH - 180.0f;

        float skipW = 165.0f, skipH = 28.0f;
        float skipX = boxX + boxW - skipW - 14.0f;
        float skipY = boxY + 10.0f;
        if (mx >= skipX && mx <= skipX + skipW && my >= skipY && my <= skipY + skipH) {
            return true;
        }

        float prevW = 86.0f;
        float prevX = skipX - prevW - 8.0f;
        if (mx >= prevX && mx <= prevX + prevW && my >= skipY && my <= skipY + skipH) {
            return stepBack();
        }

        float autoW = 128.0f;
        float autoX = prevX - autoW - 8.0f;
        if (mx >= autoX && mx <= autoX + autoW && my >= skipY && my <= skipY + skipH) {
            autoAdvanceMovie = !autoAdvanceMovie;
            return false;
        }

        return advanceDialogue();
    }

    bool handleKeyDown(int vk) {
        if (vk == VK_SPACE || vk == VK_RETURN || vk == VK_RIGHT) {
            return advanceDialogue();
        }
        if (vk == VK_LEFT || vk == VK_BACK) {
            return stepBack();
        }
        if (vk == 'A' || vk == 'a') {
            autoAdvanceMovie = !autoAdvanceMovie;
            return false;
        }
        if (vk == VK_ESCAPE || vk == 'S' || vk == 's') {
            return true;
        }
        return false;
    }

    void render(int screenW, int screenH, float globalTime) {
        if (script.empty()) return;
        const auto& curLine = script[currentLineIdx];
        int actNum = GetStageAct(currentStage);

        // Cinema 16:9 / 2.39:1 Letterbox Stage framing
        int topBarH = 54;
        int boxH = 186;
        int stageH = std::max(160, screenH - boxH - topBarH);

        // =========================================================================
        // 1. 3D CINEMA STAGE (ACT-THEMED FILM SETS, WALK-INS, PARTICLES & DYNAMIC SHOTS)
        // =========================================================================
        glViewport(0, boxH, screenW, stageH);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        float aspect = (float)screenW / (float)stageH;
        float zNear = 1.5f, zFar = 260.0f;
        float fH = std::tan(34.0f / 360.0f * 3.14159f) * zNear;
        float fW = fH * aspect;
        glFrustum(-fW, fW, -fH, fH, zNear, zFar);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_LIGHTING);
        glEnable(GL_NORMALIZE);
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);
        glDisable(GL_LIGHT4);
        glShadeModel(GL_SMOOTH);

        // Subtle handheld cinema breathing + dramatic impact shake
        float breathX = std::sin(globalTime * 0.85f) * 0.35f;
        float breathY = std::cos(globalTime * 1.15f) * 0.22f;
        float shakeX = (camShake > 0.01f) ? (std::sin(globalTime * 55.0f) * camShake * 1.35f) : 0.0f;
        float shakeY = (camShake > 0.01f) ? (std::cos(globalTime * 68.0f) * camShake * 0.95f) : 0.0f;

        gluLookAtCustom(
            camEyeX + breathX + shakeX, camEyeY + breathY + shakeY, camEyeZ,
            camTargetX + shakeX * 0.4f, camTargetY + shakeY * 0.4f, camTargetZ,
            0.0f, 1.0f, 0.0f
        );

        // Act-Specific Theatrical Key & Rim Lighting
        glEnable(GL_LIGHT0);
        Color4 keyDiff = (actNum == 5) ? Color4(0.86f, 0.56f, 0.58f)
                       : (actNum == 4) ? Color4(0.68f, 0.88f, 0.84f)
                       : (actNum >= 2) ? Color4(0.66f, 0.74f, 0.92f)
                                       : Color4(0.84f, 0.78f, 0.68f);
        float amb0[] = { 0.24f, 0.24f, 0.28f, 1.0f };
        float dif0[] = { keyDiff.r, keyDiff.g, keyDiff.b, 1.0f };
        float spec0[] = { 0.32f, 0.30f, 0.28f, 1.0f };
        float pos0[] = { 12.0f, 38.0f, 32.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, amb0);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, dif0);
        glLightfv(GL_LIGHT0, GL_SPECULAR, spec0);
        glLightfv(GL_LIGHT0, GL_POSITION, pos0);

        glEnable(GL_LIGHT1);
        Color4 rimCol = (actNum == 5) ? Color4(0.65f, 0.14f, 0.22f)
                      : (actNum == 4) ? Color4(0.20f, 0.68f, 0.58f)
                                      : Color4(0.32f, 0.42f, 0.72f);
        float amb1[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        float dif1[] = { rimCol.r, rimCol.g, rimCol.b, 1.0f };
        float pos1[] = { -22.0f, 22.0f, -24.0f, 1.0f };
        glLightfv(GL_LIGHT1, GL_AMBIENT, amb1);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, dif1);
        glLightfv(GL_LIGHT1, GL_POSITION, pos1);

        // Render Act-Themed 3D Movie Environment + Drifting Atmospheric Motes
        drawCutsceneSet(actNum, globalTime);
        drawAtmosphereParticles(actNum, globalTime);

        // Precompute Speech Lip-Sync Envelope & Mood for Active Speaker
        std::string fullText = curLine.line1 + " " + curLine.line2;
        int fullChars = (int)fullText.size();
        int curCharIdx = (int)(lineTimer * 68.0f);
        bool isActivelyTalking = (curCharIdx < fullChars && !fullText.empty());
        float activeMouthOpen = 0.0f;
        if (isActivelyTalking) {
            char ch = fullText[std::clamp(curCharIdx, 0, fullChars - 1)];
            bool isPauseChar = (ch == ' ' || ch == ',' || ch == '.' || ch == '!' || ch == '?' || ch == '-');
            if (isPauseChar) {
                activeMouthOpen = 0.05f;
            } else {
                float syll = 0.50f + 0.34f * std::sin(lineTimer * 24.0f) + 0.16f * std::cos(lineTimer * 39.0f);
                activeMouthOpen = std::clamp(syll, 0.14f, 0.92f);
            }
        }
        bool isQLine = (curLine.line1.find('?') != std::string::npos || curLine.line2.find('?') != std::string::npos);
        bool isExclLine = (curLine.line1.find('!') != std::string::npos || curLine.line2.find('!') != std::string::npos);

        // Render Cast with Lifelike Conversation Kinematics, Eye-Contact, Blinking, Lip-Sync & Natural Gestures
        size_t count = presentCharacters.size();
        float spread = (count == 2) ? 20.0f : (count == 3 ? 27.0f : 32.0f);
        for (size_t i = 0; i < count; i++) {
            int charId = presentCharacters[i];
            bool isSpeaking = (charId == curLine.speakerId);
            float focus = (i < speakerFocus.size()) ? speakerFocus[i] : (isSpeaking ? 1.0f : 0.0f);

            float t = (count <= 1) ? 0.5f : ((float)i / (float)(count - 1));
            float destX = (t - 0.5f) * spread;
            float archCurve = std::abs(t - 0.5f) * 8.5f;
            float destZ = -4.2f + archCurve + focus * 2.2f;
            float curX = (i < charPosX.size()) ? charPosX[i] : destX;
            float curZ = (i < charPosZ.size()) ? charPosZ[i] : destZ;

            bool isWalking = (std::abs(destX - curX) > 0.35f || std::abs(destZ - curZ) > 0.35f);

            bool isEnemy = (charId == 4 || charId == 5 || charId == 6 || charId == 8);
            float yaw = (i < charYaw.size()) ? charYaw[i] : (isEnemy ? -145.0f : -45.0f);
            float relHeadYaw = (i < charHeadYaw.size()) ? charHeadYaw[i] : 0.0f;
            float relHeadPitch = (i < charHeadPitch.size()) ? charHeadPitch[i] : 0.0f;
            float relHeadRoll = (i < charHeadRoll.size()) ? charHeadRoll[i] : 0.0f;
            float gest = (i < charGesture.size()) ? charGesture[i] : 0.0f;

            float listenCycle = globalTime * 1.15f + (float)i * 1.65f;
            float breathYaw = isSpeaking
                ? std::sin(lineTimer * 1.35f) * 2.8f
                : std::sin(listenCycle * 0.65f) * 1.6f;

            // Subtle Floor Highlight Ring beneath Active Speaker
            if (focus > 0.08f) {
                float pulse = 1.0f + 0.06f * std::sin(globalTime * 4.0f);
                Color4 ringCol = isEnemy
                    ? Color4(0.95f * focus, 0.22f, 0.28f, 0.72f)
                    : Color4(0.98f * focus, 0.80f * focus, 0.25f, 0.72f);
                glPushMatrix();
                glTranslatef(curX, 0.16f, curZ);
                Renderer3D::drawCylinder(4.8f * pulse, 5.1f * pulse, 0.26f, 24, ringCol);
                glPopMatrix();
            }

            float swing = 0.0f;
            // Sheathe weapons during normal dialogue so characters converse naturally with open hands!
            bool drawWeaponCue = isSpeaking && (curLine.action == DialogueAction::SaluteSword || curLine.action == DialogueAction::StrikeHammer || curLine.action == DialogueAction::ThreatenBoss);
            float drawBlend = drawWeaponCue ? smoothStep01(lineTimer * 2.2f) : 0.0f;
            float castAura = 0.0f;
            float hopY = 0.0f;
            float pitchLean = 0.0f;
            float scalePulse = 1.0f;

            // Expressive Conversation Gestures & Natural Posture
            float convR = 0.0f, convL = 0.0f, elbR = 0.0f, elbL = 0.0f;
            if (!isWalking) {
                if (isSpeaking) {
                    // Conversational open-hand cadence synchronized with talking syllables
                    float waveR = std::sin(lineTimer * 3.8f);
                    float waveL = std::sin(lineTimer * 2.9f + 1.1f);
                    convR = gest * (18.0f + 14.0f * waveR);
                    convL = gest * (14.0f + 11.0f * waveL);
                    elbR  = gest * (28.0f + 14.0f * std::cos(lineTimer * 4.2f));
                    elbL  = gest * (24.0f + 12.0f * std::cos(lineTimer * 3.3f));
                    pitchLean = -2.0f * gest; // Lean slightly forward toward listener while talking

                    float p1 = std::min(1.0f, lineTimer / 1.25f);
                    switch (curLine.action) {
                        case DialogueAction::SaluteSword:
                            if (p1 < 0.75f) swing = smoothStep01(p1 / 0.75f) * 0.55f;
                            else swing = 0.55f * (1.0f - smoothStep01((p1 - 0.75f) / 0.25f));
                            drawBlend = 1.0f;
                            break;
                        case DialogueAction::RaiseCommand:
                            convR += gest * 16.0f;
                            convL += gest * 12.0f;
                            break;
                        case DialogueAction::StrikeHammer: {
                            float cycle = std::min(1.0f, lineTimer / 1.05f);
                            swing = (lineTimer <= 1.05f) ? (cycle * 0.85f) : 0.0f;
                            if (cycle > 0.35f && cycle < 0.70f) hopY = std::sin(((cycle - 0.35f) / 0.35f) * 3.14159f) * 0.65f;
                            pitchLean += (cycle < 0.38f) ? (-4.5f * (cycle / 0.38f)) : (6.0f * std::sin(((cycle - 0.38f) / 0.62f) * 3.14159f));
                            break;
                        }
                        case DialogueAction::CastArcane:
                            convL += 22.0f * gest;
                            hopY = smoothStep01(lineTimer / 0.6f) * 0.35f * std::sin(globalTime * 2.2f);
                            break;
                        case DialogueAction::CastQiAura:
                            castAura = 0.65f + 0.20f * std::sin(globalTime * 2.8f);
                            hopY = smoothStep01(lineTimer / 0.65f) * (0.65f + 0.28f * std::sin(globalTime * 2.2f));
                            break;
                        case DialogueAction::ThreatenBoss:
                            scalePulse = 1.0f + 0.06f * smoothStep01(lineTimer / 0.60f);
                            pitchLean = 4.5f * std::sin(std::min(1.0f, lineTimer / 1.1f) * 3.14159f);
                            convR += 20.0f;
                            break;
                        default:
                            break;
                    }
                } else {
                    // Relaxed listening posture: folded/resting elbows & gentle sympathetic lean
                    convR = 4.0f + std::sin(listenCycle) * 2.5f;
                    convL = 6.0f + std::cos(listenCycle * 0.9f) * 2.5f;
                    elbR  = 16.0f;
                    elbL  = 20.0f;
                    // Subtle attentive recoil on boss threats/hammer slams
                    if ((curLine.action == DialogueAction::ThreatenBoss || curLine.action == DialogueAction::StrikeHammer) && lineTimer < 1.1f) {
                        pitchLean = 2.8f * std::sin(lineTimer * 2.85f);
                    }
                }
            }

            // Natural Asynchronous Blink Schedule per character
            float blinkPeriod = 3.15f + (float)(i % 4) * 0.78f;
            float bPhase = std::fmod(globalTime + (float)i * 1.37f, blinkPeriod);
            float eyeBlinkVal = (bPhase < 0.16f) ? std::sin((bPhase / 0.16f) * 3.14159f) : 0.0f;

            // Populate Facial & Body Conversation States cleanly before drawing character
            Renderer3D::s_faceAnim.active = true;
            Renderer3D::s_faceAnim.mouthOpen = (isSpeaking && !isWalking) ? activeMouthOpen : 0.0f;
            Renderer3D::s_faceAnim.eyeBlink = eyeBlinkVal;
            Renderer3D::s_faceAnim.browMood = isSpeaking ? (isQLine ? 0.78f : (isEnemy ? -0.65f : (isExclLine ? 0.45f : 0.15f))) : (isEnemy ? -0.35f : 0.12f);
            Renderer3D::s_faceAnim.eyeLookYaw = std::clamp(relHeadYaw / 95.0f, -0.32f, 0.32f);
            Renderer3D::s_faceAnim.eyeLookPitch = std::clamp(-relHeadPitch / 45.0f, -0.15f, 0.15f);
            Renderer3D::s_faceAnim.smileAmount = (!isEnemy && isSpeaking && !isExclLine) ? 0.45f : (!isEnemy ? 0.25f : 0.0f);

            ModelDrawer::s_dlgPose.active = !isWalking;
            ModelDrawer::s_dlgPose.weightShift = std::sin(globalTime * 0.95f + (float)i * 1.8f);
            ModelDrawer::s_dlgPose.torsoLeanBias = pitchLean;
            ModelDrawer::s_dlgPose.torsoTwistBias = relHeadYaw * 0.22f;
            ModelDrawer::s_dlgPose.headYaw = relHeadYaw;
            ModelDrawer::s_dlgPose.headPitch = relHeadPitch;
            ModelDrawer::s_dlgPose.headRoll = relHeadRoll;
            ModelDrawer::s_dlgPose.talkGesture = gest;
            ModelDrawer::s_dlgPose.rightArmPitch = convR;
            ModelDrawer::s_dlgPose.leftArmPitch = convL;
            ModelDrawer::s_dlgPose.elbowFlexR = elbR;
            ModelDrawer::s_dlgPose.elbowFlexL = elbL;

            float sc = (0.85f + 0.10f * focus) * scalePulse;
            if (charId == 5 || charId == 6 || charId == 8) sc *= 0.72f;
            if (charId == 7) sc *= 0.72f;

            float localAnimTime = isWalking ? (globalTime * 1.35f + (float)i) : (isSpeaking ? globalTime : (globalTime * 0.72f + (float)i * 1.1f));

            glPushMatrix();
            glTranslatef(curX, hopY, curZ);
            glRotatef(yaw + breathYaw, 0.0f, 1.0f, 0.0f);
            glRotatef(pitchLean, 0.0f, 0.0f, 1.0f);
            glScalef(sc, sc, sc);
            drawCharacter3D(charId, localAnimTime, swing, isSpeaking, isWalking, drawBlend, castAura);
            glPopMatrix();

            ModelDrawer::s_dlgPose.active = false;
            Renderer3D::s_faceAnim.active = false;
        }

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glViewport(0, 0, screenW, screenH);

        // =========================================================================
        // 2. WIDESCREEN LETTERBOX MOVIE BARS & SUBTITLE DIALOGUE HUD
        // =========================================================================
        Renderer3D::setup2DProjection(screenW, screenH);

        // Top Cinema Letterbox Bar + Chapter Strip
        UIRenderer::drawRect(0.0f, 0.0f, (float)screenW, (float)topBarH, Color4(0.02f, 0.02f, 0.04f, 0.98f), false);
        UIRenderer::drawRect(0.0f, (float)topBarH - 2.0f, (float)screenW, 2.0f, Color4(0.96f, 0.77f, 0.24f, 0.45f), false);
        UIRenderer::drawString(chapterHeader, 28.0f, 9.0f, 13.5f, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawString(objectiveSummary, 28.0f, 30.0f, 11.0f, Color4(0.76f, 0.86f, 0.98f));
        UIRenderer::drawString("SCENE " + std::to_string(currentLineIdx + 1) + " / " + std::to_string(script.size()),
                               (float)screenW - 140.0f, 17.0f, 12.0f, Color4(0.88f, 0.90f, 0.96f));

        // Bottom Cinema Letterbox Backing
        UIRenderer::drawRect(0.0f, (float)(screenH - boxH), (float)screenW, (float)boxH, Color4(0.02f, 0.02f, 0.04f, 0.98f), false);
        UIRenderer::drawRect(0.0f, (float)(screenH - boxH), (float)screenW, 2.0f, Color4(0.96f, 0.77f, 0.24f, 0.40f), false);

        // Translucent Cinema Subtitle / Dialogue Panel
        float boxX = 50.0f;
        float boxW = (float)screenW - 100.0f;
        float boxY = (float)screenH - 180.0f;
        float boxH2 = 164.0f;

        bool speakerIsEnemy = (curLine.speakerId == 4 || curLine.speakerId == 5 || curLine.speakerId == 6 || curLine.speakerId == 8);
        Color4 accentCol = speakerIsEnemy
            ? Color4(0.95f, 0.30f, 0.35f)
            : Color4(0.96f, 0.77f, 0.24f);

        UIRenderer::drawRect(boxX, boxY, boxW, boxH2, Color4(0.05f, 0.07f, 0.11f, 0.95f), true, accentCol);
        UIRenderer::drawRect(boxX + 4.0f, boxY + 4.0f, boxW - 8.0f, boxH2 - 8.0f, Color4(0, 0, 0, 0), true, Color4(accentCol.r, accentCol.g, accentCol.b, 0.30f));

        // Speaker Plate + Action Cue Pill
        UIRenderer::drawRect(boxX + 18.0f, boxY - 20.0f, 400.0f, 32.0f, Color4(0.11f, 0.14f, 0.21f, 0.98f), true, accentCol);
        UIRenderer::drawString(curLine.speakerName, boxX + 32.0f, boxY - 14.0f, 14.0f, accentCol);
        UIRenderer::drawString("(" + curLine.speakerRole + ")", boxX + 205.0f, boxY - 12.0f, 10.5f, Color4(0.75f, 0.82f, 0.90f));

        UIRenderer::drawRect(boxX + 430.0f, boxY - 18.0f, 236.0f, 26.0f, Color4(0.09f, 0.12f, 0.19f, 0.94f), true, Color4(accentCol.r, accentCol.g, accentCol.b, 0.72f));
        UIRenderer::drawString(actionLabel(curLine.action), boxX + 442.0f, boxY - 10.0f, 9.6f, Color4(0.86f, 0.94f, 1.0f));

        // Cinema Top-Right Controls: [AUTO MOVIE: ON], [< PREV], [SKIP MOVIE [ESC]]
        float skipW = 165.0f, skipH = 28.0f;
        float skipX = boxX + boxW - skipW - 14.0f;
        float skipY = boxY + 10.0f;
        UIRenderer::drawRect(skipX, skipY, skipW, skipH, Color4(0.16f, 0.20f, 0.28f, 0.92f), true, Color4(0.55f, 0.62f, 0.75f));
        UIRenderer::drawString(isArchiveReplay ? "TO ARCHIVE [ESC]" : (isPostBattle ? "FINISH STAGE [ESC]" : "SKIP MOVIE [ESC]"),
                               skipX + 16.0f, skipY + 7.0f, 10.5f, Color4(0.92f, 0.94f, 0.98f));

        float prevW = 86.0f;
        float prevX = skipX - prevW - 8.0f;
        bool canPrev = (currentLineIdx > 0);
        UIRenderer::drawRect(prevX, skipY, prevW, skipH,
                             canPrev ? Color4(0.16f, 0.20f, 0.28f, 0.92f) : Color4(0.08f, 0.10f, 0.14f, 0.65f),
                             true, canPrev ? Color4(0.55f, 0.62f, 0.75f) : Color4(0.28f, 0.30f, 0.36f));
        UIRenderer::drawString("< PREV", prevX + 16.0f, skipY + 7.0f, 10.5f, canPrev ? Color4(0.92f, 0.94f, 0.98f) : Color4(0.45f, 0.48f, 0.55f));

        float autoW = 128.0f;
        float autoX = prevX - autoW - 8.0f;
        Color4 autoBg = autoAdvanceMovie ? Color4(0.12f, 0.34f, 0.22f, 0.92f) : Color4(0.16f, 0.18f, 0.24f, 0.85f);
        Color4 autoBd = autoAdvanceMovie ? Color4(0.40f, 0.95f, 0.55f) : Color4(0.50f, 0.55f, 0.64f);
        UIRenderer::drawRect(autoX, skipY, autoW, skipH, autoBg, true, autoBd);
        UIRenderer::drawString(autoAdvanceMovie ? "MOVIE AUTO: ON" : "MOVIE AUTO: OFF", autoX + 10.0f, skipY + 7.0f, 9.8f, autoBd);

        // Progressive Typewriter Subtitle Text
        int charsToShow = (int)(lineTimer * 68.0f);
        int len1 = (int)curLine.line1.size();
        std::string vis1 = curLine.line1.substr(0, std::min(len1, std::max(0, charsToShow)));
        int remChars = std::max(0, charsToShow - len1);
        std::string vis2 = curLine.line2.substr(0, std::min((int)curLine.line2.size(), remChars));

        UIRenderer::drawString(vis1, boxX + 28.0f, boxY + 42.0f, 14.5f, Color4(0.96f, 0.97f, 1.0f));
        if (!vis2.empty()) {
            UIRenderer::drawString(vis2, boxX + 28.0f, boxY + 72.0f, 14.5f, Color4(0.96f, 0.97f, 1.0f));
        }

        // Bottom Film Timeline Bar + Prompt
        float barW = boxW - 440.0f;
        if (barW > 80.0f) {
            float barX = boxX + 28.0f;
            float barY = boxY + boxH2 - 22.0f;
            float scenePct = (float)(currentLineIdx + 1) / (float)std::max((size_t)1, script.size());
            UIRenderer::drawRect(barX, barY, barW, 5.0f, Color4(0.14f, 0.17f, 0.24f, 0.9f), false);
            UIRenderer::drawRect(barX, barY, barW * scenePct, 5.0f, accentCol, false);
        }

        bool finishedTyping = (charsToShow >= getFullLineLength());
        std::string prompt = !finishedTyping
            ? "[ CLICK / SPACE TO REVEAL ]"
            : ((currentLineIdx + 1 < script.size())
                ? (autoAdvanceMovie ? "[ AUTO-PLAYING NEXT SHOT... ]" : "[ CLICK / SPACE FOR NEXT SHOT >> ]")
                : (isArchiveReplay ? "[ CLICK OR PRESS SPACE / ESC TO ARCHIVE ]"
                                   : (isPostBattle ? "[ CLICK OR PRESS SPACE TO COMPLETE STAGE! ]" : "[ CLICK OR PRESS SPACE TO DEPLOY TO BATTLE! ]")));
        Color4 promptCol = !finishedTyping ? Color4(0.65f, 0.72f, 0.82f) : Color4(0.42f, 0.96f, 0.56f);
        UIRenderer::drawString(prompt, boxX + boxW - 390.0f, boxY + boxH2 - 28.0f, 11.2f, promptCol);
    }

private:
    static void drawCutsceneSet(int actNum, float globalTime) {
        // Act-themed Movie Floor Dais
        Color4 daisTop = (actNum == 5) ? Color4(0.32f, 0.08f, 0.14f)
                       : (actNum == 4) ? Color4(0.14f, 0.58f, 0.46f)
                       : (actNum >= 2) ? Color4(0.24f, 0.34f, 0.52f)
                                       : Color4(0.86f, 0.68f, 0.24f);
        Color4 daisBody = (actNum == 5) ? Color4(0.14f, 0.10f, 0.14f)
                        : (actNum == 4) ? Color4(0.12f, 0.20f, 0.20f)
                                        : Color4(0.18f, 0.20f, 0.25f);

        glPushMatrix();
        glTranslatef(0.0f, -1.2f, 0.0f);
        Renderer3D::drawCylinder(38.0f, 40.0f, 2.4f, 36, daisBody);
        glTranslatef(0.0f, 1.2f, 0.0f);
        Renderer3D::drawCylinder(38.5f, 38.5f, 0.4f, 36, daisTop);
        glPopMatrix();

        // Act IV Rotating Celestial Jade Array Ring on Sanctum Floor
        if (actNum == 4) {
            glPushMatrix();
            glTranslatef(0.0f, 0.22f, 0.0f);
            glRotatef(globalTime * 18.0f, 0, 1, 0);
            for (int k = 0; k < 8; k++) {
                float a = (float)k * 0.7854f;
                glPushMatrix();
                glTranslatef(std::cos(a) * 19.0f, 0.0f, std::sin(a) * 19.0f);
                glRotatef(-a * 57.2958f, 0, 1, 0);
                Renderer3D::drawBox(3.5f, 0.25f, 1.2f, Color4(0.32f, 0.94f, 0.74f, 0.85f));
                glPopMatrix();
            }
            glPopMatrix();
        }

        // Act V Giant Rising Crimson Blood Moon behind Cathedral Arches
        if (actNum == 5) {
            glPushMatrix();
            glTranslatef(0.0f, 23.0f, -44.0f);
            Renderer3D::drawDome(14.5f, 10, 16, Color4(0.76f, 0.08f, 0.14f));
            glPopMatrix();
        }

        // Distant Stone Backdrop Arches / Battlements
        glPushMatrix();
        glTranslatef(0.0f, 6.0f, -28.0f);
        Renderer3D::drawBox(115.0f, 14.0f, 5.0f, daisBody);
        for (int b = -5; b <= 5; b++) {
            glPushMatrix();
            glTranslatef((float)b * 10.0f, 8.5f, 0.0f);
            Renderer3D::drawBox(4.8f, 3.8f, 5.2f, Color4(0.20f, 0.22f, 0.28f));
            glPopMatrix();
        }
        glPopMatrix();

        // 4 Towering Flanking Movie Set Pillars / Braziers / Obelisks
        for (float px : { -28.0f, -15.0f, 15.0f, 28.0f }) {
            float pz = (std::abs(px) > 20.0f) ? -14.0f : -21.0f;
            glPushMatrix();
            glTranslatef(px, 0.0f, pz);
            if (actNum == 4) {
                // Floating Jade Sanctuary Obelisks
                float bob = 4.5f + std::sin(globalTime * 2.2f + px * 0.2f) * 1.4f;
                glTranslatef(0.0f, bob + 8.0f, 0.0f);
                Renderer3D::drawBox(2.8f, 14.0f, 2.8f, Color4(0.18f, 0.56f, 0.48f));
                glTranslatef(0.0f, 8.5f, 0.0f);
                Renderer3D::drawCone(2.0f, 3.5f, 4, Color4(0.95f, 0.82f, 0.30f));
            } else {
                // Gothic Stone Pillars topped with Flickering Torch Braziers & Waving Banners
                glTranslatef(0.0f, 9.0f, 0.0f);
                Renderer3D::drawCylinder(2.6f, 2.2f, 18.0f, 8, Color4(0.22f, 0.24f, 0.29f));
                glTranslatef(0.0f, 9.5f, 0.0f);
                Renderer3D::drawCylinder(1.6f, 2.8f, 2.2f, 8, Color4(0.18f, 0.19f, 0.22f));
                float pulse = 1.0f + 0.22f * std::sin(globalTime * 12.0f + px);
                Color4 flame = (actNum == 5) ? Color4(0.96f, 0.16f, 0.22f)
                             : (actNum >= 2) ? Color4(0.35f, 0.65f, 1.0f)
                                             : Color4(1.0f, 0.52f, 0.08f);
                glTranslatef(0.0f, 1.8f, 0.0f);
                Renderer3D::drawDome(2.3f * pulse, 5, 8, flame);

                // Hanging Banner off inner side of pillars
                float bSign = (px < 0.0f) ? 1.0f : -1.0f;
                glPushMatrix();
                glTranslatef(bSign * 3.0f, -6.0f, 1.2f);
                glRotatef(std::sin(globalTime * 3.8f + px) * 9.0f, 0, 1, 0);
                Renderer3D::drawBox(3.8f, 9.5f, 0.4f, daisTop);
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    static void drawAtmosphereParticles(int actNum, float globalTime) {
        Color4 moteCol = (actNum == 5) ? Color4(0.95f, 0.20f, 0.28f)
                       : (actNum == 4) ? Color4(0.38f, 0.96f, 0.78f)
                       : (actNum >= 2) ? Color4(0.55f, 0.78f, 1.0f)
                                       : Color4(1.0f, 0.68f, 0.22f);
        for (int i = 0; i < 24; i++) {
            float seed = (float)i * 1.73f;
            float px = std::sin(seed * 3.1f) * 32.0f + std::sin(globalTime * 0.9f + seed) * 2.2f;
            float py = std::fmod(globalTime * 3.6f + seed * 4.5f, 24.0f);
            float pz = -20.0f + std::fmod(seed * 7.3f, 28.0f);
            glPushMatrix();
            glTranslatef(px, py, pz);
            Renderer3D::drawBox(0.32f, 0.32f, 0.32f, moteCol);
            glPopMatrix();
        }
    }

    static void drawCharacter3D(int charId, float animTime, float swing, bool isSpeaking, bool isWalking, float drawBlend, float castAura) {
        switch (charId) {
            case 0: // LORD ALDRIC: Royal Commander
                ModelDrawer::drawPaladin(animTime, swing, isWalking, drawBlend);
                glPushMatrix();
                glTranslatef(0.0f, 16.5f, 0.0f);
                Renderer3D::drawCylinder(1.65f, 1.45f, 0.9f, 8, Color4(1.0f, 0.84f, 0.18f));
                glPopMatrix();
                break;
            case 1: // SIR GALAHAD: Knight Captain
                ModelDrawer::drawKnight(animTime, swing, isWalking, drawBlend);
                break;
            case 2: // GRIM IRONBEARD: Master Delver
                ModelDrawer::drawMiner(animTime, swing, 30, 50, isWalking);
                break;
            case 3: // LADY ZEPHYR: Arch-Cryomancer
                ModelDrawer::drawHeroGeneral(UnitType::HeroLadyZephyr, animTime, swing, isWalking);
                break;
            case 4: // DAOIST EMPRESS XUAN YU (Hostile Nether Silk)
                ModelDrawer::drawZombieQueen(animTime, castAura, swing, isWalking, false);
                break;
            case 9: // ALLIED EMPRESS XUAN YU (Sapphire Kingdom Silk)
                ModelDrawer::drawZombieQueen(animTime, castAura, swing, isWalking, true);
                break;
            case 5: // OVERLORD MALAKOR
                ModelDrawer::drawOverlordBoss(animTime, swing, isSpeaking ? 2 : 1, false);
                break;
            case 6: // PRIMORDIAL LICH LORD VAELGOR
                ModelDrawer::drawOverlordBoss(animTime, swing, isSpeaking ? 3 : 2, true);
                break;
            case 7: // CAPTAIN LYRA (Sky Rider Vanguard)
                ModelDrawer::drawHeroGeneral(UnitType::HeroCaptainLyra, animTime, swing, isWalking);
                break;
            case 8: // LORD VLADRIK (Crimson Vampire Sovereign)
                ModelDrawer::drawVampireLordBoss(animTime, swing, 3, isSpeaking);
                break;
            default:
                ModelDrawer::drawKnight(animTime, swing, isWalking, drawBlend);
                break;
        }
    }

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
