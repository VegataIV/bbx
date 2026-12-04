# HvU (Human vs Undead): 3D Medieval Tower Defense // Official Patch Notes

> **Latest Release:** Beta 0.10.0 *(Consolidated 10-Milestone Edition: 5-Tier Gacha Pity, Tier A–SSS Rebalance, Wu Clan SS/SSS, 20 Sub-Stage Maidens, 10-Player LAN Co-op & Engine Optimization)*
> **Language:** 100% English UI Localization · **Engine:** Standalone Win32 API & Hardware-Accelerated OpenGL 3D (`HvU.exe`)

---

## Consolidated 10-Version Release Index

| Milestone Version | Consolidated Builds | Release Highlight | Key Architectural & Gameplay Pillars |
| :--- | :--- | :--- | :--- |
| **[Beta 0.10.0](#beta-0100--5-tier-gacha-pity-tier-asss-rebalance-20-sub-stage-maidens-10-player-co-op--engine-optimization)** | `0.0.23` – `0.0.24` + Engine Suite | **5-Tier Pity, A–SSS Balance & 10-Player Co-op** | 5 Chest Levels (`Novice..Sovereign`), RPG Tiers (`Common..Celestial`), 75-Roll Hard Pity (`MTDO`), A–SSS Anti-Powercreep Clamping, Wu Clan `SS/SSS` Elevation, 20 Act 6–7 Maidens, Cyclops Rework, `MTDP` (`640` Slots), `LoadingScreen`, 10-Player Co-op (`CoopManager`), `10.0x` Speed, `s_unitBoxDL` + Frustum Culling, GDI+ Avatars & Japanese Orchestral OST |
| **[Beta 0.9.0](#beta-090--unified-tier-list-dsss-3-skill-workstation-weighted-gacha-stats--royal-check-in)** | `0.0.21` – `0.0.22` | **Tier Spectrum, 3-Skill Workstation & Check-In** | Centralized `D–SSS` Tier Board, PvZ Shop Grid (`21` Eco Units, 5-Deal Discounts, `MTDL`), Standalone 2-Tab `SOLDIER GEAR`, Weapon Class Locks, 3-Skill Workstation (`Kuro/HoYo` curves + Breakthrough Traces), Universal 3s HP Regen, `pow(u, 2.15)` Gacha RNG, 3-Mode OpenGL Cursor, `hvu_settings.cfg`, Royal Mailbox & 7-Day Sign-In (`1M Coins/day`, `MTDM`) |
| **[Beta 0.8.0](#beta-080--30-firearm-gunsmith-arsenal-wu-clan-village-ngô-gia-thôn--folklore-bestiary)** | `0.0.19` – `0.0.20` | **30-Gun Armory, Wu Clan & Folklore Bestiary** | 300m FPS Watchtower (`30` Firearms `AR/BR/SR`, `30` Attachments, `8` Scopes), `40` Shop Troops & `128` Act 5–12 Troops (`384` Cap), `32` Wu Clan Legends (Acts 6–7, 9-Skill Kits, Zero External Buffs, Peasant Tax Rebellion `>=100K G`), `9` Folklore Jiangshis, `45` Act 6+ Undead, `80` Vampires, `10` Dual-Female Stages & Hold-LMB Batch Summon |
| **[Beta 0.7.0](#beta-070--grand-dual-bridge-warzone-9-troop-squads-lifelike-cutscenes--silver-coin-economy)** | `0.0.17` – `0.0.18` | **Dual Bridges, 9-Troop Squads & Silver Economy** | `1300x760` / `1520x880` Dual-Bridge Maps, `10` Ultimate Sacrifice Champions, `4`-Tier Economy, `1–9` Squad Stepper, PvZ Scouting Pan + 3-Beat Intro, `15s` Auto-Save (`MTDG`) & Battle Resume, Lifelike Cutscene Gaze/Lip-Sync, Silver Coins (`COINS`), Casino 5x Luck & Play #4+ House Cheat, Castle Gear-Lift, Rampart Bow->Crossbow->AR->SR (`Lv 0–20`) & 20m Cyclops |
| **[Beta 0.6.0](#beta-060--playable-wasd-generals-5-difficulty-tiers--illuminated-codex-liber-royalis)** | `0.0.15` – `0.0.16` | **WASD Generals, 5 Difficulties & Open Codex** | Playable WASD Generals (Defected Ivory-Sapphire Empress Xuan Yu + Heroes), `x-5/10/15/20` Store Milestones, Legacy Tier 1–40 Removal, `5` Difficulty Tiers (`Normal..Ultimate`) + Mastery Medals, `30` New Undead + Headless Horseman, No-Water-Walk Pathing, `120` Weapon Skins + `9` VFX Auras (`MTDA`) & 6-Chapter `Liber Royalis` Codex |
| **[Beta 0.5.0](#beta-050--audio-settings-100-stage-grand-campaign-acts-iv--vampire-dominion)** | `0.0.13` – `0.0.14` | **Settings, 100-Stage Campaign & Vampires** | Live Master/BGM/SFX Sliders & 5 Resolutions, Forward-Facing Shields & `GL_QUAD_STRIP` Empress Silk Hair, 5-Act `100`-Stage Campaign (`1-1..5-20`), Act IV Mortal Empress Boss (`4-20`), Act V Lifesteal Vampire Faction (`Lord Vladrik`), Destructible Endless Tents, `1.75^day` Endless Scaling & Strict RTS Obedience |
| **[Beta 0.4.0](#beta-040--stage-2-1-dual-gates-3d-skeletal-biomechanics--illuminated-story)** | `0.0.10` – `0.0.12` | **Dual Gates, Accounts, .glb/.vrm Anime, 2x Map, Nene & VladNeneBoss** | March De-Stuck Engine (`0.7s`), Act 2 Dual Gates, **`Beta 0.0.11` Royal Accounts & Save Protection**, **Anti-Powercreep Economy Nerf, 125 Hypnosis Troops, 40+ Bosses Cohort**, **Global `.glb` Anime Base Meshes & Anti-Repetition Wardrobe**, **2x Expanded Battlefield & Rear Metropolis (`40` Townspeople), Pre/Post Dialogues**, **`11`-Slot LBS VRM Pipeline (BlendShapes, Cloth Wind & Leg-Capsule Anti-Clip)**, **Chrono Sovereign Nene (`Rabbit-Kin`, 200M Coins, Bunny Gacha & `12` Voice WAVs)**, **Form II `VladNeneBoss` (On-Field Possession, Shop Vanish & Stage `12-20` Rescue, `MTDS`)**, & **High-Contrast Race-Accurate Codex** |
| **[Beta 0.3.0](#beta-030--realms-expansion-pvz-wave-engine--authentic-era-soundtrack)** | `0.0.7` – `0.0.9` | **Urban Citadel, PvZ Waves & Medieval OST** | `50+` Building Behind-Wall Metropolis, ASCII Sanitization & Map Progression (`MTD3`), Support Contracts & Minigame Unlocks, Realm 2-X Transition, 10-Wave PvZ Pacing (`70%` threshold & Dual Flags) & Original Medieval PCM Soundtrack (*The King's Hearth* / *March of the Iron Crusaders*) |
| **[Beta 0.2.0](#beta-020--aerial-supremacy-endless-survival--the-5-calamity-mini-bosses)** | `0.0.4` – `0.0.6` | **Sky Squadron, Endless Survival & Calamities** | `1.0x–10.0x` Zoom & AoE Map Dragging, Overlord Malakor 5-Phase Trial, High-Altitude Flying Units (`SkyRider`), Physical Projectile Ballistics, Endless Mode + Military Outpost Tents (`4,000` AoE), `10` Support Specialists, Bottom Deck Tabs & `5` Calamity Mini-Bosses every 5 Days |
| **[Beta 0.1.0](#beta-010--citadel-foundations-grand-battlefield-rts--royal-casino-suite)** | `0.0.1` – `0.0.3` | **3D Citadel Engine, RTS Command & Casino** | Initial OpenGL 3D Citadel, Castle Artillery & Passive Gold Tribute (`0.0.1`), 6-Game Royal Casino Suite & Borderless Fullscreen (`0.0.2`), Marquee RTS Box-Select & Right-Click Orders, Boid Anti-Clumping, 3D Warhorse Overhaul, Level 10 Sunfire Bastion, Tier 1–40 Austerity Economics & Liar's Den Texas Hold'em Poker (`0.0.3`) |

---

## Beta 0.10.0 — 5-Tier Gacha Pity, Tier A–SSS Rebalance, 20 Sub-Stage Maidens, 10-Player Co-op & Engine Optimization

> *Consolidates historical releases **Beta 0.0.23**, **Beta 0.0.24**, and the **Multiplayer / Engine Modernization Suite**.*

### 1. Expanded 5-Tier Gacha Chests, RPG Naming & 75-Roll Hard Pity (`GearSystem.hpp`, `SkinShop.hpp`, `UpgradeManager.hpp`)
- **5 Chest Tiers Spanning Rolling 7-Tier Windows:**
  - **Level 1 (`Novice Chest`, `500 Coins`):** Spans `Tier 0..6` (`Common` → `Legendary`); Pos 4–7 aggregate rate = **`5.00%`**.
  - **Level 2 (`Apprentice Chest`, `2,000 Coins`):** Spans `Tier 1..7` (`Uncommon` → `Mythic`); Pos 4–7 aggregate rate = **`8.00%`**.
  - **Level 3 (`Veteran Chest`, `8,000 Coins`):** Spans `Tier 2..8` (`Refined` → `Ancient`); Pos 4–7 aggregate rate = **`12.00%`**.
  - **Level 4 (`Warlord Chest`, `25,000 Coins`):** Spans `Tier 3..9` (`Rare` → `Divine`); Pos 4–7 aggregate rate = **`15.00%`**.
  - **Level 5 (`Sovereign Chest`, `75,000 Coins`):** Spans `Tier 4..10` (`Elite` → `Celestial`); Pos 4–7 aggregate rate = **`20.00%`**.
  - Adaptive layout (`GachaLayout`): renders all 5 chests simultaneously on wide viewports (`>= 1150px`) and 3 chests with `<` / `>` pagination arrows on compact screens (`< 1150px`).
- **Universal RPG Tier Nomenclature:** Standardized 11 rarity grades across Gear & Boutique UI: `COMMON (COM)`, `UNCOMMON (UNC)`, `REFINED (REF)`, `RARE (RAR*)`, `ELITE (ELT*)`, `EPIC (EPC*)`, `LEGENDARY (LGD*)`, `MYTHIC (MYT*)`, `ANCIENT (ANC*)`, `DIVINE (DIV*)`, `CELESTIAL (CLS*)` (maintaining backward enum aliases `Black..Rainbow`).
- **75-Roll Per-Chest Pity Counter (`MTDO` — `0x4D54444F`):** Independent `gachaPityCounter[5]` persisted in save storage; reaching roll `75` guarantees a Position 4–7 drop with exact weight split **Pos 4 (`40.0%`)**, **Pos 5 (`35.0%`)**, **Pos 6 (`15.0%`)**, **Pos 7 (`10.0%` = `5% base + 5% jackpot`)**. Any natural Pos 4–7 drop resets that chest's counter to `0`; live UI shows `PITY: X / 75` with amber/gold highlight at `70+`.

### 2. Tier A–SSS Rebalance, Wu Clan `SS`/`SSS` Elevation & 20 Sub-Stage Maidens (`Common.hpp`, `GameManager.hpp`, `Unit.hpp`, `UpgradeManager.hpp`)
- **Cross-Faction Anti-Powercreep & Buff Caps:** Flattened Tier `A` through `SSS` curves for both Humanity and Undead/Vampires (`ShopCelestialArchangel`, `ShopVoidStarWeaver`, `StageTroop100+` moderated from ~`1,080` ATK to ~`580–640` ATK with ~`4,800–5,100 HP`). Hard-clamped stacked combat buffs in `GameManager.hpp`: **`bonusDamageBuff <= 2.5x (+150%)`**, **`bonusSpeedBuff <= 2.0x (+100%)`**, and **`bonusArmorBuff <= 300.0`**.
- **Wu Clan Village (`Ngô Gia Thôn`) 100% Stat Preservation & Promotion:** All 32 Wu Clan legends (`kWuRoster[32]`, Acts 6–7) keep **100% of their original base stats** untouched with zero nerfs, while promoting all 32 members into **Tier `SS`** (`WuElderBao`–`WuWitchQian`, first 16) and **Tier `SSS`** (`WuDaoistHao`–`WuGrandAncestor`, last 16) across `GetWuSkillKit`, `GetUnitTierRank`, and `GetUnitTierRankForPhase`.
- **20 Act 6–7 Sub-Stage Maidens (`SubMaiden01`–`SubMaiden20`):** Unlocked across 20 sub-stages (`6-1S..6-19S` & `7-1S..7-19S`); **100% female (`isFemale = true`)** wielding `GearWeaponKind::Staff`:
  - **19 Combat Support Maidens (`SubMaiden01`–`SubMaiden19`):** Active healing (`+160 HP`), crowd-control cleanse (stuns/slows), and sanctuary aura (`+25 Armor` & `+20% ATK`).
  - **1 Dedicated Economy Maiden (`SubMaiden20` — Daoist Treasury Alchemist Maiden):** Transmutes **`+320G Gold / 5.0s`** and projects a **`+25% Speed & Resource Aura`**.
- **Colossus Cyclops Rework & `MTDP` (`640` Slots):** Eliminated the 10-billion instant-kill exploit and ally stun/knockback; reworked into a balanced **`65,000` AoE earthquake strike** (`+35%` vs Bosses/Mini-Bosses, `75%` armor shred, `2.5s` enemy stun) plus an **Inspiring War Roar** (`+40% ATK / +25% Move Speed` to allies for `6.0s`) at `85,000 HP` / `700 Armor` (**Tier `S+`**). Expanded `UNIT_SLOT_CAP` from `512` to **`640`** slots under binary save header **`MTDP` (`0x4D544450`)** (`purchasedTroopsMask[10]`, `unitDiffMasteryMask[4][10]`).

### 3. 10-Player LAN Co-op Rooms, Loading Pipeline, x10 Speed & Engine Optimization (`CoopManager.hpp`, `AvatarLoader.hpp`, `Renderer3D.hpp`, `Audio.hpp`, `main.cpp`)
- **Startup Loading Screen (`GameScreen::LoadingScreen`):** Smooth `0% → 100%` boot sequence stepping through config/save loading, Japanese orchestral OST synthesis, OpenGL Display List compilation, unit/Codex indexing, and Winsock/Discord initialization (`DiscordPresenceClient` via named pipe `\\.\pipe\discord-ipc-0`).
- **10-Player Wi-Fi/LAN Co-op Rooms (`CoopManager.hpp`):** Non-blocking Winsock2 TCP server (`ports 27450–27459`) + UDP LAN discovery beacons (`port 27460`, magic `0x48565542` `"HVUB"`, packet magic `0x48565543` `"HVUC"`), supporting **1 Host + up to 9 Guests** (`MAX_COOP_PLAYERS = 10`) with strict 6-character Room Codes, Host stage/difficulty/speed authority, synchronized team `gold` pool, and real-time `CoopNetUnit` batch replication.
- **`0.5x–10.0x` Sub-Stepped Battle Engine & Graphics Optimization:** Raised battle speed ceiling to **`10.0x`** backed by fixed `dt` sub-stepping inside `GameManager::update`; cached `Renderer3D::drawBox` into compiled OpenGL Display List `s_unitBoxDL` with `glEnable(GL_NORMALIZE)` and view-box frustum culling; integrated `AvatarLoader` via Windows GDI+ (`assets/avatars/*.jpg`) for instant crisp portraits on 48 core/hero units.
- **Siege Friendly Fire, Powder Keg Buff & Japanese Orchestral OST:** Added `45–50%` AoE friendly splash to Siege Artillery shots; boosted Explosive Barrels (`BARREL_EXPLOSION_DAMAGE = 2,500`, draining at least **`10%` of target `maxHp`** for enemies `> 5,000 HP`); upgraded `medieval_menu_jp.wav` (48 bars Miyako-bushi) & `medieval_battle_jp.wav` (48 bars Hirajoshi Taiko/Shamisen), debounced `SfxId::Hover`, and `SfxId::UiClick`.

---

## Beta 0.9.0 — Unified Tier List (`D–SSS`), 3-Skill Workstation, Weighted Gacha Stats & Royal Check-In

> *Consolidates historical releases **Beta 0.0.21** and **Beta 0.0.22**.*

### 1. Centralized 9-Tier Spectrum (`D → SSS`) & Store Separation (`Common.hpp`, `TomeOfLore.hpp`, `UpgradeMenu.hpp`, `SkinShop.hpp`)
- **Unified `D`–`SSS` Faction Ranking:** Classified every playable Human defender, Undead variant, and Vampire bloodline across 9 grades (`D`, `C`, `B`, `A`, `A+`, `S`, `S+`, `SS`, `SSS`), viewable in a full-screen Tier List board (`84x98px` tiles with `74x74px` baked 3D portraits), featuring **`OVERALL META | EARLY-GAME | MID-GAME | ENDGAME`** phase filtering and Kuro Role chips (`TNK | DPS | SUB | SUP | CTL | ECO`).
- **Boutique vs. Citadel Exchange Split & PvZ Shop Grid:** Royal Skin Boutique focuses exclusively on **200 Cosmetics** + Hourly Rotating Skin Gacha (`1` Free Pull/hour + 5 spotlight skins); Royal Citadel Exchange houses Walls/Generals, `2. ELITE TROOPS (74)` in a responsive 5–9 column PvZ visual card grid (adding **21 Shop Economy Units**: `12` Ore Haulers + `9` Mint Stewards, expanding capacity to `512`), Squad/Cost, Ultimate Vault, and Gear Chests.
- **Random 5-Unit Daily/Hourly Sale Rotation (`MTDL`):** Deterministically discounts 5 Shop units by `5%–30%` with `5 ON SALE!` filtering and `[REROLL 5 DEALS]`.
- **Stage `2-15` Minigame Gate & AAA Main Menu:** Locked Royal Minigames until clearing Stage `2-15` (`maxUnlockedStage >= 35`); rebuilt Main Menu into a glass-obsidian left Command Dock leaving the 3D Citadel panorama open on the right; enlarged PvZ Battle Deck cards (`128x88px` with `50x50px` portraits).

### 2. Standalone Soldier Gear, 3-Skill Workstation, Weighted Stat RNG & Universal 3s Regen (`GearSystem.hpp`, `SkinShop.hpp`, `UpgradeManager.hpp`, `Unit.hpp`)
- **2-Tab Standalone `SOLDIER GEAR` & `2/4` Set Resonance:** Separated `1. BASIC STATS & GEAR` (Genshin/ZZZ-style 3D Ring Loadout + `42` distinct set meshes + `NTE` Tetris tags + `14`-stat `[VIEW MORE STATS]` modal) from `2. SOLDIER SKILLS`. Enforced 5 strict `GearWeaponKind` locks (`SWORD`, `SPEAR`, `BOW`, `STAFF`, `PICKAXE`) and balanced `2pc`/`4pc` set bonuses (`1.00x–3.20x` scaling curve with anti-overmeta clamps).
- **3-Skill Kuro/HoYoverse Workstation & `66px` Hitbox Fix:** Fixed `[UPGRADE SKILL]` coordinate drift via shared `computeEquipLayout` rect and expanded each soldier to **3 independent skill slots (`Lv 0..10`)**: `[I] Basic / Yield` (`x1.00 → x2.38`), `[II] Resonance / Prod` (`x1.00 → x2.82`), and `[III] Liberation Burst / Speed` (`x1.00 → x3.18`) plus Breakthrough Traces (`Lv.6/14/22/30` Triple-Crown `x1.15`). Removed non-English stat tags cleanly.
- **Weighted Good/Bad Gacha RNG & Universal 3s Health Regen:** Replaced uniform main/substat rolls with weighted sampling (common `HpFlat`/`ArmorFlat`/`DmgFlat`/`HpRegen` vs. chase `DmgPct`/`CritPct`/`CritDmgPct`/`AtkSpdPct`) and quality skew `pow(u, 2.15)` in `GearSystem.hpp`; added universal `3.0s` passive HP regeneration tick (`hpRegenTimer`) across field soldiers and gear substats.

### 3. Custom 3-Mode OpenGL Cursor, Persistent Config, Mailbox & 7-Day Check-In (`main.cpp`, `MainMenu.hpp`, `UpgradeManager.hpp`)
- **3-Mode Custom OpenGL Cursor:** Intercepted `WM_SETCURSOR` (`HTCLIENT`) + `TRACKMOUSEEVENT` (`WM_MOUSELEAVE`) to draw a custom Gold Heraldic Spearhead Pointer (Menus), Emerald Command Sword (Deploy), and Crimson Crosshair (FPS Minigames).
- **Persistent Audio/Display Config (`hvu_settings.cfg` + `MTDM`):** Automatically persists and restores `masterVol`, `bgmVol`, `sfxVol`, `muted`, `displayModeIdx`, and `selectedDifficulty` across restarts.
- **Royal Mailbox & 7-Day Sign-In (`MTDM` — `0x4D54444D`):** Added 5 claimable Royal Mails and a 7-Day Daily Check-In granting **`1,000,000 Coins/day`** (plus `[TEST: UNLOCK NEXT DAY]` QA button).

---

## Beta 0.8.0 — 30-Firearm Gunsmith Arsenal, Wu Clan Village (`Ngô Gia Thôn`) & Folklore Bestiary

> *Consolidates historical releases **Beta 0.0.19** and **Beta 0.0.20**.*

### 1. 300m Watchtower Tactical FPS Minigame & 30-Weapon Gunsmith (`Minigame.hpp`, `Models.hpp`, `main.cpp`)
- **30 Real-World Firearms (`AR` / `BR-DMR` / `SR`):** Implemented `10` Assault Rifles (`M4A1 SOPMOD II`, `AK-47`, `HK416D`, `SCAR-L`, `AUG A3`, `FAMAS F1`, `F2000`, `SIG MCX`, `AS Val`, etc.), `8` Battle/DMR Rifles (`SCAR-H`, `Mk14 EBR`, `M110 SASS`, `HK G3A3`, `FAL`, `SVD`, `VSS`, `XM7`), and `12` Bolt/Anti-Materiel Sniper Rifles (`Kar98k`, `M24`, `Remington 700`, `AWP`, `AWM`, `CheyTac M200`, `TAC-50`, `Barrett M82A1` `.50 BMG` Splash, `M98B`).
- **30 Attachments (`5 Slots × 6`), 8 Optics & 3D Turntable Showcase:** Customizable Muzzle, Underbarrel, Barrel, Stock/Chassis, and Rail/Trigger/Ammo slots (`M993 AP` `+1 pierce`) plus `8` Scopes (`1.0x Iron` to `16.0x Range-X`), paired with 2D vector weapon silhouettes and live rotating 3D gun assembly.
- **Tactical FPS Controls:** `[RMB]` true mouselook & Scope ADS, spring-damper recoil climb, `[SHIFT]` breath steady, `[WASD]` movement along the `Y=148` watchtower to collect rear parachute ammo drops, and configurable mag sizes (`3–120` rounds).

### 2. Act 5–12 Army Expansion (`384` Slots), Anti-Farm & Wu Clan Village (`Common.hpp`, `GameManager.hpp`, `Unit.hpp`)
- **Massive Troop Expansion & Economy Anti-Farm:** Added **40 Shop Units (`ShopUnit11`–`ShopUnit50`)** + **128 Campaign Stage Troops (`StageTroop001`–`StageTroop128`)** (`UNIT_SLOT_CAP = 384`), 48 Act 5–12 Milestone Minigames, expanded behind-wall Citadel guilds/belfry, and zeroed `ENEMY_KILL_BOUNTY = 0` to eliminate zombie kill farming.
- **Wu Clan Village (`Ngô Gia Thôn`, Acts 6–7, `StageTroop017`–`StageTroop048`):** Added **32 Wu Clan Legends** (max 1 active on field, **Strict Zero-Buff Rule** blocking Mastery discounts & ally auras) with **9 Skills each** (5 rotating active skills + 4 innate passives). Fairly priced at **`20,000 G` – `88,000 G`**, while deploying any unit costing **`>= 100,000 G`** triggers **`spawnCitadelTaxRebellion()`** spawning **120 Angry Rebel Citizens** attacking both defenders and the Castle Wall.

### 3. East Asian Folklore Jiangshis, 80 Vampires, Dual-Female Stages & Batch Deploy (`Common.hpp`, `GameManager.hpp`, `TomeOfLore.hpp`)
- **9 Folklore Jiangshi Ranks & 45 Act 6+ Undead:** Implemented `Baijiang`, `Lyujiang`, `Heijiang`, `Maojiang`, `Tongjia`, `Yinjia`, `Jinjia`, `Feijiang`, and `Max 1 Hanba Drought Sovereign` (`6,800 → 38,000 HP`) plus `45` Act 6+ Undead variants (`UndeadAct6_01..45`).
- **80 Vampire Dominion Variants & Defiant Undead:** Expanded Vampires to 8 Bloodlines × 10 classes (`VampireExt01`–`VampireExt80`, totaling `85` Vampires), plus Act 6+ events where rebel squads of Xuan Yu's former Undead march with the Vampires; raised Normal starting Gold to `2,500 G` and converted Tier 3 Wall AR to chaotic high-spread mag-dumps & Tier 4 SR to `4.80s` single-shot `144m` rifles.
- **10 Dual-Female Act 3–5 Stages, Hold-LMB Drag Summon & Organized Codex:** Stages `3-1..5-14` award pairs of female defenders (`FemaleFlameMaiden`–`FemaleDawnValkyrie`); holding LMB spawns units every `0.105s` with a dedicated Batch Cooldown; Codex separates sorted Soldiers (`1-1`→`12-19`) from Shop Troops with pagination buttons and fixed match Coins.

---

## Beta 0.7.0 — Grand Dual-Bridge Warzone, 9-Troop Squads, Lifelike Cutscenes & Silver Coin Economy

> *Consolidates historical releases **Beta 0.0.17** and **Beta 0.0.18**.*

### 1. Grand Expanded Battlefield, Castles Gear-Lift & 1–9 Squads (`Common.hpp`, `GameManager.hpp`, `Models.hpp`, `UpgradeMenu.hpp`)
- **Macro Battlefield & Wide Bridges:** Expanded Act I arena to `1300x720` (`X = -340..960`, `Z = ±360`) and Act II+ to `1520x880` (`X = -340..1180`, `Z = ±440`) with `110u` Gatehouse arches (`48u` safe half-width) and `114x136u` Drawbridges (`60u` safe half-width); raised elevated camera (`740Y / 510Z`, `1.0x–7.5x` zoom, `zFar = 4000`, fog `1750–3200`).
- **Castle Gold Gear-Lift Hopper & 4-Tier Economy:** Added twin rotating cogwheel ore-bucket lifts (`drawCastleGoldGearLift`) at the East bank (`X = -152`) so `Miner` and `GoldCaravan` (`180G` haul) unload before the moat without bridge congestion, alongside `TreasuryMint` (`+95G/6s` + `+35%` hauler haste) and `ArcaneAirship` (`Y=32` aerial mining beam).
- **10 Milestone Ultimates (`x-10`/`x-20`) & 1–9 Squad Sizing:** Added 10 sacrifice Ultimate Champions (`AscendedKnight`..`UltimateSeraphArchangel`) unlocked at milestone stages plus dedicated `ULTIMATE` HUD/Codex/Vault pages; added `[-] xN [+]` HUD squad stepper (`1–9`, expanding up to `15` multishot) synced with `UpgradeMenu` Tab 3 (`MTDB`).
- **20m Colossus Cyclops, Tier 0–20 Wall Weapons & Anti-Overkill:** Introduced the `100u` `ColossusCyclops` (`Stage 5-1+`); wired Wall Garrison (`Lv 0–20`) across Longbowmen (`70m`), Heavy Crossbowmen (`105m`, `50%` pierce), Arcane AR (`0.16s` burst), and Arcane SR (`Lv 16–20`); implemented per-volley target dispersion (`frameClaimCount` / `frameProjectedDmg`) to stop 9x wasted overkill; added Frost freeze (`28%` `2.2s` ice lock) & Pyromancer `44 DPS` burn.

### 2. Lifelike Cutscene Animation, Silver Coins, Auto-Save 15s & Casino Limits (`StoryDialogue.hpp`, `Renderer3D.hpp`, `Casino.hpp`, `UpgradeManager.hpp`)
- **Lifelike Semi-Circle Conversation Cutscenes:** Speakers arrange in a face-to-face arc with `headYaw` leading torso yaw (`Head-Leads-Body`), `Renderer3D::s_faceAnim` (syllable lip-sync, independent blinking, iris eye glances, brow expression), and `ModelDrawer::s_dlgPose` (contrapposto sway, double-nods, sheathed weapons).
- **15s Auto-Save (`MTDG`) & Battle Resume:** Tracks `totalPlayTimeSec` + `lastSavedUnixTime`, auto-saves every `15s`, and writes mid-battle state snapshots (`medieval_battle_autosave.dat`) for **`RESUME SAVED BATTLE`** on Main Menu.
- **Silver Coin Economy (`COINS`) & Casino Fairness Cap:** Replaced `CR` with everyday `COINS` (`500` starting), locked progression troops strictly behind campaign clears, refined the playable General roster to 5 Heroes (`4-20`→`5-4`), and capped Casino luck to the first `3` plays (`5,000 COINS` max bet) with active house rigging from Play #4 onward (`Slots`, `Blackjack`, `Roulette`, `Craps`, `Crash`, `Liar's Poker`).
- **PvZ Intro Pan, Spatial Hash Grid `O(N)` & Clean Exit Audio:** Added east-to-west PvZ scouting pan + 3-beat `READY-SET-DEFEND!` chimes (`ReadyBeat0/1/2`) and `22s` prep timer; replaced `O(N²)` separation with a `58x26` 2D spatial hash grid + batched `GL_QUADS` particles; fixed Stage `1-5` Empress retreat clearance & added click-free `stopAllSfx()` screen transitions.

---

## Beta 0.6.0 — Playable WASD Generals, 5 Difficulty Tiers & Illuminated Codex (`Liber Royalis`)

> *Consolidates historical releases **Beta 0.0.15** and **Beta 0.0.16**.*

### 1. Playable Act V WASD Generals, 8 Specialists & Anti-Powercreep (`Common.hpp`, `Models.hpp`, `GameManager.hpp`)
- **Direct WASD General Control:** Clearing `4-20`/`5-1` recruits defeated **Empress Xuan Yu** in Ivory-Sapphire Kingdom robes alongside **Sir Galahad**, **Lady Zephyr**, **Captain Lyra**, (**Grim Ironbeard**), and **High Commander Dave**. Players steer the active General (`~50,000 HP`, max 1 on field) with `W/A/S/D`, trigger 3 active abilities (`[1][2][3]`), and retreat inside Castle Walls for `3% Max HP/s` Sanctuary heal.
- **8 Specialists & Legacy Tier 1–40 Removal:** Introduced **Royal Arbalestier**, **Citadel Halberdier**, **Tempest Mage**, **Iron Shieldbreaker**, **Dawn Sun Cleric**, **Repeater Ballista**, **Sentinel Warden**, and **Winged Valkyrie**; stripped all legacy exponential Tier `1–40` weapon/armor/rank stat scaling (`MTD6`) so counters and positioning govern outcomes.

### 2. 5 Difficulty Tiers, Mastery Medals, 30 New Undead & `Liber Royalis` Codex (`TomeOfLore.hpp`, `SkinManager.hpp`, `StoryDialogue.hpp`)
- **5 Scaled Difficulty Tiers + Permanent Unit Mastery:** Implemented `Normal`, `Hard` (`1.2x HP / 1.8x DMG`), `Very Hard` (`1.5x HP / 2.7x DMG`), `Nightmare` (`2.1x HP / 4.0x DMG`), and `Ultimate` (`2.5x HP / 6.0x DMG / 2.85x Horde`). Clearing stages at higher tiers awards permanent per-unit Mastery buffs (`+10% ATK`, `-15% Cost`, `+25% HP`, `+45% Attack Spd`) & Miner `+20% Gather Spd`.
- **30 New Undead, Headless Horseman & Act 2+ Heavy Juggernauts:** Added `30` undead archetypes (`UndeadRisenMilitia`–`UndeadHeadlessHorseman` with Hellfire burn), `15` Stage `1-11+` Elites, and `3` `5,000 HP / 2,000 Armor` Juggernauts spawning deterministically in Acts 2–4; fixed eastern invisible-wall spawn bounds (`getEnemySpawnX()`).
- **Widescreen 2.39:1 Cutscenes, No-Water-Walk Physics & Full-Map Citadel:** Overhauled `StoryDialogue.hpp` with crane/over-shoulder shots, Taiji Jade Rift / Blood Moon sets; enforced dry-land + drawbridge routing (`snapToDryLand`, `getBridgeAwareTarget`) and open gatehouse archways (`CITY_MIN_X = -892`) so armies never touch moat water.
- **120 Weapon Skins, 9 VFX Auras & 6-Chapter `Liber Royalis` Codex (`MTDA`):** Added `20` sculpted 3D skins per each of 6 Weapon Groups (`120` skins total) with hardware emissive auras (`drawSkinVfxAura`), interactive `0.5x–5.0x` battle speed slider, and an illuminated 2-page open book Codex with 6 chapters + `x-5/20` milestone shop sync.

---

## Beta 0.5.0 — Audio/Display Settings, 100-Stage Grand Campaign (Acts I–V) & Vampire Dominion

> *Consolidates historical releases **Beta 0.0.13** and **Beta 0.0.14**.*

### 1. Live Audio/Display Settings, Gear Orientation & Empress Silk Hair Rebuild (`Audio.hpp`, `MainMenu.hpp`, `Models.hpp`)
- **Settings Modal & Quick Mute:** Independent `0–100%` sliders for **Master**, **BGM**, and **SFX** backed by live MCI volume scaling & non-destructive PCM buffer rebuilds, plus 5 window presets (`Fullscreen`, `1920x1080`, `1600x900`, `1280x720`, `1024x600`).
- **Shield Facing & Empress Sculptural Anime Overhaul:** Fixed inverted left-arm shield rotations across 10 units and rebuilt double-sided `drawCurvedHeaterShield` + recurve bone bows; rebuilt Empress Xuan Yu with continuous dual-layer `GL_QUAD_STRIP` silky blonde hair canopy, contoured torso (`drawXuanYuLoftedBody`), true 3D shoulder-wrapping X-halter straps, open golden Daoist fan crown, and animated **Prayer Mudra ↔ Taiji Mandala**. Added mouse-wheel `0.50x–3.20x` zoom in Bestiary.

### 2. 100-Stage Grand Campaign (5 Acts), Vampire Faction & RTS Obedience (`Common.hpp`, `GameManager.hpp`, `Unit.hpp`)
- **5-Act Campaign & Mortal Empress Climax (`4-20`):** Expanded Campaign from 20 to **100 Stages (`1-1`–`5-20`)** with Calamity Mini-Bosses on milestone nodes (`1-15..3-20`) and a **5-phase `250,000 HP` battle against Empress Xuan Yu at Stage `4-20`** (`isMortalEmpress = true`).
- **Act V Vampire Dominion (`5-1`–`5-20`):** Added the 3rd faction with **Lifesteal** combat: `VampireThrall` (`20%`), `VampireBatStalker` (`25%`), `VampireCrossbow`, `VampireNightmare`, `VampireBloodMage` (`BLOOD MEND!`), and Stage `5-20` Boss **Lord Vladrik the Eternal** (`60,000 HP`, `30%` Lifesteal, 5 Phases).
- **Endless `1.75x` Scaling, Destructible Tents & Strict RTS Commands:** Endless Outpost Tents can be targeted & destroyed (`4,000` blast); hostile HP/DMG compound by `std::pow(1.75f, day - 1)` separated by `20s` Dawn Setup Breaks; box-selected units strictly honor `hasCommandOrder` & `hasPlayerHoldPos` without wandering down-lane.

---

## Beta 0.4.0 — Stage 2-1 Dual Gates, 3D Skeletal Biomechanics & Illuminated Story

> *Consolidates historical releases **Beta 0.0.10**, **Beta 0.0.11**, and **Beta 0.0.12**.*

### 1. March De-Stuck Engine, Act 2 Expansion & Dual Fortress Gates (`GameManager.hpp`, `Models.hpp`)
- **Autonomous De-Stuck & Vision AI:** Added `0.7s` displacement-based stagnation detector (`marchStuckTimer`), raised group arrival tolerance (`4u → 22u`), `65u` proximity combat aggro break, widened squad spacing (`16u → 26u`), and autonomous corridor advance.
- **Stage 2-1 Dual Gatehouses:** Enlarged Act 2 battlefield (`880x680` baseline) with **North Gatehouse (`Z = -120`)** and **South Gatehouse (`Z = +120`)**, dual bronze artillery cannons, central woodland divider, and smart rally-nearest gate spawning.

### 2. Hierarchical 3D Skeletal Kinematics, 5-Light PBR & Stage 2-10 Boss Vaelgor (`Models.hpp`, `Renderer3D.hpp`, `Unit.hpp`)
- **Anatomical Joint Hierarchies & Equine Gallop:** Replaced center-pivoted blocks with proximal joint chains (`hip -> knee -> ankle`, `shoulder -> elbow -> wrist`), `computeBipedalPose` 3-phase strike envelopes, grounded idle stances, and asymmetric 4-beat equine gallop kinematics (`computeEquineGallopPose`) with backward-folding carpus and forward hocks. Fixed `+X` facing on all models.
- **5-Light Atmospheric Shading & Telegraphed Bosses:** Added sky-fill (`GL_LIGHT3`) and ground-rim (`GL_LIGHT4`) lights plus sculpted `drawLoftedTorso` & `drawHumanFace`/`drawUndeadFace`; added Stage `2-10` Boss **Primordial Lich Lord Vaelgor** (`30,000 HP`, frost bolts & glacial pools), `60u` Phase Nova ground warnings (`drawGroundTelegraphCircle`), meteor circles, and `1.3–1.45s` Mini-Boss lane/circle telegraphs.

### 3. Hip Scabbard Draw/Sheath, Bestiary Locks & 3D Council Story (`Unit.hpp`, `TomeOfLore.hpp`, `StoryDialogue.hpp`)
- **Combat-Driven Weapon Scabbards:** Added `drawHipScabbard` and `weaponDrawBlend` so Knights, Heavy Knights, Cavalry, Assassins, Paladins, and Aegis Knights keep steel sheathed when clear and draw smoothly the instant undead appear.
- **Full-Body Codex Framing, `[LOCK]` Dossiers & 3D Story:** Implemented per-unit Bestiary framing + `[CLASSIFIED]` unlock clues, upgraded Patch Notes cards with `UIRenderer::wrapTextLines`, and replaced 2D dialogue placeholders with 3D speaking characters on the Citadel Council dais.

### 4. Royal Citadel Accounts, Password Persistence & Safe Logout (`Beta 0.0.11`, `AccountManager.hpp`, `UpgradeManager.hpp`)
- **Account Registration & Password Authentication (`GameScreen::AccountAuth`):** Players without an account must register a Username + Password (minimum 4 chars, salted 128-bit digest saved permanently in `medieval_accounts.dat`). Returning logged-in players automatically stay signed in on launch; clicking **`LOG OUT`** saves progress and exits to login without ever deleting stored accounts or per-account saves (`medieval_save_acc_<user>.dat`).
- **Critical Save-Reset Bugfix (`UpgradeManager::loadGame`):** Corrected `magic >= 0x4D544434` (removing the stale `<= 0x4D54444D` upper cap that broke `MTDN..MTDP` saves) so closing and reopening the game preserves 100% of Coins, Stages, Walls, Gear, Skills, and Pity counters.

### 5. Non-Mining Economy Rebalance, 125 Hypnosis Troops & 40+ Bosses Cohort (`Beta 0.0.11`, `Common.hpp`, `Models.hpp`, `GameManager.hpp`)
- **Passive Non-Mining Gold Nerf:** Reduced idle passive gold minting and lengthened cooldowns to curb economic powercreep: **Supply Quartermaster** (`+18G / 15.0s`), **Treasury Mint** (`+40G / 13.5s`), **Shop Eco Stewards 13–21** (`+35G..680G / 9.0s..13.5s`), and **SubMaiden20** (`+135G / 12.5s`).
- **55 Hypnosis Undead + 70 Hypnosis Vampires with New 3D Models:** Added `UndeadHypno01..55` (8 hypnotic spectral models) and `VampireHypno01..70` (8 novel gothic models: Parasol Lady, Opera Aristocrat, Chandelier Warlock, Moth Siren, Lyre Enchantress, Spiked Coffin Shrine, Twin Silk-Fan Phantom, Gargoyle Mirror) wielding 6 distinct Hypnosis effects (`hypnoKind = 1..6`: Mind-Control Betrayal attacking allies, Sleep Trance, Confusion Reverse-March, Puppeteer Skill-Seal + Slow, Armor-Shatter Trance, Phantasm Bleed).
- **40+ Bosses & Stage 12-20 Vladrik Summons:** Added 35 new Undead Bosses (`BossUndead01..35`), expanding the total boss roster to 43 (`41` non-Queen Undead Bosses in `GetAllNonQueenUndeadBossPool()`). Stage **12-20 Supreme Vampire Emperor Vladrik XII** now summons cohorts across **all Undead Bosses except the Zombie Queen** alongside Acts 6–12 stage rotations.

### 6. Global `.glb` Anime Base Meshes & Anti-Repetition Wardrobe Overhaul (`Beta 0.0.11`, `GlbCharacterLoader.hpp`, `AnimeModels.hpp`, `Models.hpp`, `main.cpp`)
- **Runtime `.glb` Parser & OpenGL Display Lists:** Added zero-dependency `GlbCharacterRegistry` (`GlbCharacterLoader.hpp`) loading `assets/anime_boy_male_model_t-pose_base_basic_free.glb` (`13,200` verts / `22,628` tris) and `assets/anime_girl_model_t-pose_base_free.glb` (`6,521` verts / `12,184` tris) into `10` articulated skeletal parts (`Torso`, `Head`, `ArmLU/LF`, `ArmRU/RF`, `LegLU/LL`, `LegRU/RL`) with watertight `LOD1` simplification for `s_crowdLodMode` (`main.cpp`).
- **Full-Game Character Model Upgrade (Environment Unchanged):** Converted all Allied soldiers, Heroes (`Sir Galahad..Empress Xuan Yu`), Support units, Wu Clan `Ngô Gia Thôn` (`31` humanoids with Hanfu/Xuanjia/Dou Li/Bagua styling), `20` Sub-Maidens, `50` Shop troops, `128` Stage troops, `Cyclops`, `AscendedKnight`, `5` Endless Mini-Bosses, `55` Hypnosis Undead, `9` Jiangshis, `HeadlessHorseman` (`hideHead` headless rider), `35` Overlord Bosses, and `150+` Vampires (`Lord Vladrik`, `80` Bloodline, `70` Hypnosis) onto the anime `.glb` skeletons while keeping `drawCastleWall`, `drawBattlefield`, `drawCityBehindWall`, `drawOreMine`, `drawBarrel`, `drawMilitaryTent`, and mounts/vehicles intact.
- **Anti-Repetition Combinatorial Wardrobe:** `AnimeCharacterComposer::makeDiverseVariant` assigns unique combinations across `16` hairstyles, `14` helmets/crowns/hats/masks, `12` layered torso outfits, `8` pauldrons, `10` back props (angel wings, bat wings, moth wings, capes, Taiji halos), and `5` eye styles, eliminating cloned silhouettes across large armies (`100%` unique visual tuples verified across `ShopUnit11..50`, `StageTroop001..128`, `SubMaiden01..20`, `UndeadHypno01..55`, `VampireHypno01..70`, and `BossUndead01..35`).

### 7. 2x Expanded Acts 1–12 Warzone, 2x Expanded Rear Metropolis (`1160×990u`), 40 `.glb` Townspeople & Pre/Post-Battle Dialogues (`Beta 0.0.11`, `Common.hpp`, `GameManager.hpp`, `Models.hpp`, `StoryDialogue.hpp`, `Renderer3D.hpp`, `main.cpp`)
- **2x Expanded Battlefield Across Acts 1–12 & Anti-Stuck Eastern Gate Collision:** Scaled the playable battlefield cleanly 2x longer and wider across all 12 Acts (`FIELD_MAX_X = 2380.0f` in Act I [`2,720u` span] and `2820.0f` in Acts II–XII [`3,160u` span]; `FIELD_MIN_Z / FIELD_MAX_Z = ±720.0f` in Act I [`1,440u` width] and `±880.0f` in Acts II–XII [`1,760u` width]; `7` Ore Mines; `56x24` peer grid & `70x30` Boids separation grid; `zFar = 8500.0f`, fog `3200–7200`, and `0.50x–7.5x` zoom). Shifted `getSpawnGate()` strictly East of the curtain wall face (`WALL_EAST_X + 18.0f = -296.0f`), widened `GATE_SAFE_HALF_Z = 68.0f` and `MOAT_BRIDGE_SAFE_HALF_Z = 78.0f` (`162u` oak drawbridges), staggered multi-unit squad spawns Eastward, and enforced a one-way eastern wall guard (`pos.x >= WALL_EAST_X + 6.0f`) so deploying soldiers never clip or get wedged behind the Castle Wall.
- **Balanced 2x Royal Metropolis Behind Castle Wall (`X = -340..-1480`, `Z = ±490`) with 40 Articulated `.glb` Townspeople:** Halved the oversized 4x city down to a crisp `1160×990u` walled metropolis (`CITY_MIN_X = -1450.0f`, `CITY_MAX_Z = 470.0f`) with 8 East-West boulevards, 9 North-South cross-avenues, 5 fountains, 120+ half-timbered Tudor townhouses, and 10 perimeter watchtowers. Replaced the 4 primitive-box patrol stick figures in `drawCityBehindWallDynamic()` with **40 full-detail (`LOD0`, `scale = 1.18–1.24x`) articulated `.glb` anime townspeople** (Merchants carrying woven fruit/bread baskets, Royal Nobles in velvet capes, Scholars carrying parchment scrolls, Shrine Maidens carrying warm glowing street lanterns, and Royal Halberdier Sentries) strolling clearly along the avenues and plazas behind the wall.
- **Extended 8–10 Scene Pre-Battle Council Dialogues & Mandatory 6-Scene Post-Battle Victory Debriefings (`StoryDialogue.hpp`, `main.cpp`):** Expanded all pre-battle story scripts across Stages `1-1..12-20` and Sub-Stages `6-1S..7-19S` into 8–10 scene tactical and narrative conversations. Added mandatory **Post-Battle Victory Dialogues** (`isPostBattle = true`) triggered automatically when `g_game.isStageWon` becomes true: commanders, allies, rescued Wu Village Maidens, and defeated bosses hold a 6-scene victory debriefing before transitioning to `GameScreen::StageClear` to award Coins, Mastery, and stage progression.

### 8. `11`-Slot VRM Skinning & Cloth Physics, Chrono Sovereign Nene (`Rabbit-Kin`), `VladNeneBoss` Form II & Stage `12-20` Rescue (`Beta 0.0.11`, Nov 22–24, 2026)
- **Full `11`-Slot LBS `.vrm` Character Pipeline, Expressions, Live Hair & Anti-Clip Physics (`GlbCharacterLoader.hpp`, `Models.hpp`, `StoryDialogue.hpp`):**
  - Expanded `GlbCharacterLoader.hpp` (`1,909` lines) with Linear Blend Skinning (`VrmBodyVertex`), `VrmExpr` BlendShape morphs (`Blink`, `Angry`, `Relaxed`, `Happy`, `Sad`, `Surprised`, `Aa`, `Oh`), and **`11` textured VRM hero/boss models**: `KarakuriNene.vrm` / `AvatarSample_E.vrm`, `EmpressXuanYu.vrm`, `EmpressXuanYuAllied.vrm` (Redeemed attire + dual front/back gold anklets), `VladForm1.vrm`, `VladForm2.vrm`, `VladNene.vrm`, `SirGalahad.vrm`, `LadyZephyr.vrm`, `CaptainLyra.vrm` (redesigned angel wings + chest angel crest tattoo), `GrimIronbeard.vrm`, `LordDave.vrm` (plus `Ex01.vrm` showcase/upgrade base).
  - Replaced static hair display lists across all `.vrm` generals with live per-vertex animated hair (`hairOutPos` / `hairStrandW`), gentle `clothWind` wave animation on coats/skirts, **Character-Space Sphere/Envelope Hair Collision** (`neckC`, `shL_W`, `shR_W`, `torsoC`), and **Real-Time Leg-Capsule Anti-Clipping (`pushBehindLegSeg`)** that dynamically pushes long back trains behind moving thighs, calves, and boots. Added distinct idle breathing & stance animations for `EmpressXuanYu`, `LadyZephyr`, `CaptainLyra`, and `VladNeneBoss` to eliminate stiff T-pose idles.
- **Chrono Sovereign E (`HeroChronoTraveler`, Race: `RABBIT-KIN`) & Bunny Gacha Passive (`Common.hpp`, `Unit.hpp`, `GameManager.hpp`, `Audio.hpp`, `NeneChronicleLore.hpp`):**
  - Added exclusive Shop General **`HeroChronoTraveler`** (`200,000,000 COINS`, `1,200 G` deploy, `UNIT_SLOT_CAP = 704`, `10%` phase evade, `0.6% MaxHP/s` temporal heal, `SHIFT` Flying Card transform `drawFlyingChronoCard`).
  - Equipped with 3 WASD abilities: **`[1] Spatial Rift Collapse`** (`8.0s CD`, pulls `155u` enemies -> `2,200 DMG`, `-35 Armor`, `1.8s Stun`), **`[2] Chrono Stasis & Rewind`** (`13.5s CD`, `2.8s` freeze + erases enemy projectiles/meteors + ally buff), and **`[3] Paradox Horizon`** (`22.0s CD`, `4,200 AP DMG`, `+85u` East knockback, `2.6s Stun`), plus a **`40–70s` Bunny Gacha Summon** rolling `N/R/SR/SSR` `BunnyGiftBox` bursts (`+77G` to `5,500 DMG / +2,500G`), `Bunny Soldier`, and `Bunny Miner` variants (`drawBunnyGachaAccessory`).
  - Integrated **`12` WAV voice lines** (`assets/voices/nene_fall.wav`, `nene_carrot.wav`, `nene_giggle.wav`, `nene_juggle.wav`, `nene_balance.wav`, `nene_portal.wav`, `nene_skill1..3.wav`, `xuanyu_intro.wav`, `vlad_intro.wav`, `vlad_phase2.wav`), an `180s` interactive Codex idle showcase (`CARROT / JUGGLE / BALANCE / PORTAL`), and the **`10,188`-word** `NeneChronicleLore.hpp` Kyoto-Zero backstory.
- **New Phase 6 Boss Form II `VladNeneBoss`, On-Field Possession Rule, Shop Disappearance & Stage `12-20` Rescue (`Common.hpp`, `GameManager.hpp`, `UpgradeManager.hpp`, `UpgradeMenu.hpp`, `main.cpp`):**
  - Added `UnitType::VladNeneBoss` (**Eclipse Succubus Nene**, `Tier SSS`, indexed as new final Codex boss slot): `1.55x` Form I MaxHP (`>= 480,000 HP`), `+40% Armor`, `+35% DMG`, `45% Lifesteal`, and a 4-skill rotation (`Succubus Corrupt Charm` siphon, `Paradox Heal-Curse & Blood Meteors`, `Eclipse Mirror Cocoon`, and `Shadow-Wing Bat Flank`). Custom `VladNene.vrm` features crimson slit eyes, left-cheek corrupt seal, downward fangs, exposed midriff with Succubus crest tattoo, articulated bat wings, waist-length cape, billowing long back train, and mid-thigh laced boots.
  - Enforced strict **On-Field Possession & Stage `12-20` Rescue Loop (`MTDS` — `0x4D544453`)**: On Stages `5-20..11-20`, Vladrik can **only** transform into `VladNeneBoss` if an allied `HeroChronoTraveler` is alive on the battlefield—consuming her unit and setting `isNenePossessed = true`. While possessed, Nene vanishes completely from the Citadel Shop (`getFilteredShopTroops`) and deployment roster until players defeat **Supreme Emperor Vladrik XII (`Supreme Eclipse Succubus Nene XII`) at Stage `12-20`**, triggering her permanent rescue and restoration.
- **High-Contrast Codex Overhaul, Accurate Ally Races & Release Compiler Optimization (`TomeOfLore.hpp`, `Common.hpp`, `build.bat`):**
  - Replaced glaring parchment stat panels with a calm dark-slate high-contrast stat card (`Color4(0.12f, 0.15f, 0.21f)`), added smooth scrollbar drag support for long chronicles, and implemented `GetUnitRaceLabel()` cleanly distinguishing `RABBIT-KIN`, `JIANGSHI`, `ANGEL`, `DWARF`, and `CYCLOPS` allies.
  - Upgraded `build.bat` release linker/compiler flags (`-O2 -s -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -Wl,--gc-sections,-O2,--as-needed,--strip-all -lgdiplus`).

---

## Beta 0.3.0 — Realms Expansion, PvZ Wave Engine & Authentic Era Soundtrack

> *Consolidates historical releases **Beta 0.0.7**, **Beta 0.0.8**, and **Beta 0.0.9**.*

### 1. Metropolitan Citadel Behind Walls, Campaign Map Progression & ASCII Safety (`CampaignMap.hpp`, `Models.hpp`, `UI.hpp`)
- **Urban Citadel Metropolis:** Expanded behind-wall city (`620x560` spanning `X = -340..-920`) with `50+` Tudor houses across 3 districts, Palace Keep, Cathedral, Windmill, Market, Fountain gardens, and 9 perimeter watchtowers.
- **Progressive Territory Map (`MTD3`) & Text Sanitizer:** Added golden radiant frontier stage beacons, locked stage iron discs, mathematically centered headers, and `UIRenderer::sanitizeAscii` stripping multi-byte UTF-8 glyph corruption.

### 2. Support Contracts, Realm 2-X & 10-Wave PvZ Pacing Engine (`UpgradeManager.hpp`, `UpgradeMenu.hpp`, `GameManager.hpp`)
- **Armory Support Contracts & Minigame Unlocks:** Added purchasable Support Contracts (`Priest 450`, `ShieldSmith 600`, `AegisKnight 850`, `Chaplain 1100`) plus Minigame unlocks (**Alchemist** via Kegs, **War Drummer** via Sniper Drill) and `[SHOP]` / `[MINI 1]` / `[MINI 2]` deck locks.
- **10-Wave Discrete PvZ Engine & Realm 2-X Transition:** Transitioned continuous spawns into 10 discrete waves with `70%` kill clear triggers, `5.0s` wave breaks, PvZ progress bar (`1`–`2` Flag Waves, Stage `2-1` opening swarm), and explicit `[PROCEED TO REALM 2-X]` campaign progression.

### 3. Original Medieval Soundtrack & Pure Atmospheric Immersion (`Audio.hpp`, `GameManager.hpp`)
- **Authentic Era WAV OST & Procedural Synthesis:** Purged all external PvZ music files (`mp3`) and cartoon banners; integrated original 16-bit PCM compositions *The King's Hearth* (Menu, D Dorian Lute/Recorder/Organ) and *March of the Iron Crusaders* (Battle, D minor Crusader Drums/Cello/War Horns) with built-in synthesis fallback and heraldic `playWarHorn` bugle wave cues.

---

## Beta 0.2.0 — Aerial Supremacy, Endless Survival & The 5 Calamity Mini-Bosses

> *Consolidates historical releases **Beta 0.0.4**, **Beta 0.0.5**, and **Beta 0.0.6**.*

### 1. 10x Tactical Zoom, Aerial Squadron, Ballistics & Overlord Boss (`main.cpp`, `GameManager.hpp`, `Unit.hpp`)
- **RTS Camera Suite (`1.0x–10.0x`):** Implemented cursor-targeted scroll zooming, MMB/RMB drag panning, edge-scrolling, keyboard pan, `RESET [C]` shortcut, and boundary clamping.
- **Overlord Malakor & High-Altitude Flying Units:** Added Stage `1-10` Boss 5-phase immunity transitions, Phase 4 `1% / 25s` heal, lethal `999,999` Apocalyptic Nova (survivable only via Assassin `isShadowDodging`), plus flying Boutique troops (`Y = 24.0`, melee-immune, vulnerable only to archers & mages).
- **Physical Projectile Ballistics:** Tuned real arrow (`175 u/s`) & magic bolt (`135 u/s`) speeds with velocity-tangent pitch orientation.

### 2. Endless Survival Mode, Military Outpost Tents, 10 Support Specialists & Bottom Deck (`GameManager.hpp`, `Unit.hpp`)
- **Day-Night Endless Mode & Destructible/Trigger Outposts:** Added Endless Day progression with `25–65%` dawn heals, renewable mineral veins, and **Military Outpost Tents** (erected after `60s` survival with `2+` allies, spawning reinforcements every `10s` and detonating for `4,000` AoE damage on destruction).
- **10 Support Units & Bottom Card Dock:** Introduced `Priest`, `BattleMedic`, `ShieldSmith`, `WarDrummer`, `AegisKnight`, `Alchemist`, `Bannerman`, `Chaplain`, `SupplyQuartermaster`, and `SupportThrower`; moved the unit bar to the bottom center with 5 category filter tabs (`ALL`, `MELEE`, `RANGED`, `SUPPORT`, `SIEGE`) & `[PREV]/[NEXT]` pagination.

### 3. Daily Undead Scaling & 5 Calamity Mini-Bosses (`GameManager.hpp`, `Unit.hpp`)
- **Continuous Daily Progression:** Every dawn grants surviving and newly spawned undead `+100 HP`, `+10 DMG`, and `+2.5 Armor` tracked on the top HUD banner.
- **5 Formation-Breaker Mini-Bosses (Every 5 Days):** Implemented `GraveTitan` (Day 5, Seismic Quake Stomp), `AbyssalButcher` (Day 10, Cleave Charge), `DreadRevenant` (Day 15, Blade Tempest), `BlightBehemoth` (Day 20, Caustic Slime Eruption), and `NetherColossus` (Day 25, Singularity Gravity Pull & 360° Detonation), rewarding `+300` bounty on defeat.

---

## Beta 0.1.0 — Citadel Foundations, Grand Battlefield RTS & Royal Casino Suite

> *Consolidates historical releases **Beta 0.0.1**, **Beta 0.0.2**, and **Beta 0.0.3 (Milestones A, B, C)**.*

### 1. Core 3D Citadel Engine, Artillery & Tribute Economy (`main.cpp`, `Renderer3D.hpp`, `Models.hpp`)
- **3D Battlefield Architecture & Borderless Fullscreen:** Established the native Win32/OpenGL 3D battlefield with fog, directional lighting, contact shadows, castle battlements, passive gold tribute (`25 G / 5s` -> tightened `15 G / 6s` with `Miner` ore hauling), fortress artillery mortars, and instant-detonating thrown powder kegs (`1,800` AoE).
- **5 Rampart Archers, Sunfire Bastion & Strict 1-Unit Progression:** Deployed `5` initial wall archers scaling up to `25` simultaneous arrows; added **Level 10 Sunfire Bastion Breakthrough** (`+6,000 HP`, `+160 Armor`, piercing light arrows) and `1-1..1-5` staged troop unlocks (`Knight`, `Miner`, `HeavyKnight`, `Barrel`, `Cannon`), alongside Stage `1-5` Empress Xuan Yu's `50%`-mark arrival.

### 2. Royal Casino Suite, Economic Discipline & Relative Save Ledger (`Casino.hpp`, `UpgradeManager.hpp`)
- **6 Casino Games & Regulated Yields:** Built Royal 3D Slots, Blackjack 21, European Roulette, Craps, Trebuchet Crash, and **The Liar's Den: 10-Round Rigged Texas Hold'em Poker** (`50,000` jackpot); normalized Bank dividends from `5%` down to `1.5%` (`+45` cap), `50%` gear resale, `8%` per-stage undead HP escalation, and portable local save ledger `medieval_save.dat`.
- **Legacy Gear Bracket Foundation & Warhorse Sculpt:** Introduced the original Tier `1–40` gear progression framework (later superseded in `Beta 0.6.0`), overhauled horizontal anatomical Warhorse & Necrotic Steed models, and implemented smooth scrollable Patch Notes.

### 3. Age of Empires RTS Selection, Boid Physics & Full English Localization (`GameManager.hpp`, `UI.hpp`)
- **Isometric View, Marquee Box Select & Right-Click Orders:** Elevated camera panorama (`Eye: -90, 460, 440`) overlooking the Citadel behind walls; added LMB green marquee box selection, rotating compass decals, right-click spaced squad move orders, and focus-attack targeting.
- **Boid Anti-Clumping, Attack Tempo & `gluProject` Damage Text:** Implemented unit-to-unit mutual collision separation eliminating overlap freezing, rhythmic melee swing intervals (`1.8s` Knight / `2.4s` Heavy Knight), floating world-projected `gluProject` damage numbers, and 100% English localization across all menus and HUDs.
