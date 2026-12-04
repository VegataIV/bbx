# Dave's Fortress: 3D Medieval Tower Defense (Pure C++ Edition)

A high-performance, standalone 3D Medieval Lane RTS / Tower Defense game written **100% in Pure C++17 with native Win32 API and OpenGL** — **Zero C#, Zero .NET, Zero external heavy game engines**.

---

## ⚡ Quick Start

### 1. Launch Game
Double-click `run.bat` or run:
```cmd
MedievalTowerDefense.exe
```
This launches the native 64-bit standalone executable at 1280x720 resolution with 60 FPS hardware-accelerated OpenGL 3D rendering and procedural audio.

### 2. Recompile (Pure C++ / MinGW-w64 G++)
Double-click `build.bat` or run:
```cmd
g++ -O3 -mwindows -std=c++17 main.cpp -o MedievalTowerDefense.exe -lopengl32 -lglu32 -lgdi32 -luser32 -lkernel32 -lwinmm
```
*(Uses native Windows OpenGL and Multimedia subsystems. No third-party SDKs required)*

---

## 🏰 Pure C++ Architecture
- **Win32 Message Loop & WGL**: `main.cpp`
- **3D OpenGL Renderer**: `src_cpp/Renderer3D.hpp`
- **Procedural 3D Models & Dynamic Reskinning**: `src_cpp/Models.hpp`
- **Cosmetic Skin Manager**: `src_cpp/SkinManager.hpp`
- **Cosmetic Skin Boutique (Shop)**: `src_cpp/SkinShop.hpp`
- **Royal High-Roller Casino & Betting**: `src_cpp/Casino.hpp`
- **Capitalist Armory & Exchange**: `src_cpp/UpgradeManager.hpp` / `src_cpp/UpgradeMenu.hpp`
- **Dedicated Main Menu**: `src_cpp/MainMenu.hpp`
- **Interactive 3D Tome of Lore (Bestiary)**: `src_cpp/TomeOfLore.hpp`
- **Procedural Synthesizer Audio**: `src_cpp/Audio.hpp`
- **Unit Logic & AI**: `src_cpp/Unit.hpp`
- **Game Engine & Wave Simulation**: `src_cpp/GameManager.hpp`
- **HUD & UI**: `src_cpp/UI.hpp`

## 🏰 Core Mechanics & Formulas

### 1. Economy & Castle Engine
- **Dave's Castle Wall**: Fortified stone rampart with 5,000 HP, defensive battlements, watchtowers, and artillery cannon.
- **Passive Income**: Generates **+25 Gold every 5.0 seconds** automatically.
- **Active Bounty**: Every defeated enemy drops **15 Gold** instantly into the player's bank upon death.

### 2. Damage & Armor Mitigation Formula
Defensive units feature an Armor rating with proportional mitigation:
$$\text{Damage Reduction (\%)} = \left(\frac{\text{Armor}}{20}\right) \times 2\% = \frac{\text{Armor}}{1000}$$
$$\text{Damage Taken} = \text{Raw Damage} \times \left(1 - \frac{\text{Armor}}{1000}\right)$$
- **Example 1**: 100 Armor $\rightarrow 10\%$ damage reduction (e.g. Standard Knight).
- **Example 2**: 500 Armor $\rightarrow 50\%$ damage reduction (e.g. Heavy Knight).

### 3. Dynamic NavMesh & Free-Roam AI
- Units are **not constrained** to fixed horizontal 2D lanes.
- Once deployed onto the dirt field, friendly units continuously scan for enemies within their detection vision range (e.g. 75 units = $30 \times 2.5$).
- Dynamic steering and collision avoidance allow units to steer across the dirt field to intercept targets.
- Melee engagement occurs within **20 pixels equivalent** ($\le 0.5$ world units).

---

## 🛡️ Defender Units (Player Roster)

| Unit | Role | HP | Armor | Damage | Range / Behavior |
|---|---|---|---|---|---|
| **Standard Knight (x3)** | Frontline Platoon | 500 each | 100 (10% red.) | 40 | Summons 3-man squad in arrowhead formation; Melee: 20px |
| **Heavy Knight** | Colossal Bulwark | 10,000 | 500 (50% red.) | 75 | Melee: 20px, pulls enemy aggro |
| **Gold Miner** | Economy Hauler | 350 | 50 (5% red.) | 0 (Non-combat) | Excavates 3D Ore Veins (Stage 1-2+), hauls full 50-ore sack to Castle Gatehouse to convert into treasury gold |
| **Castle Artillery** | Ballistic Spell | - | - | 1800 | Parabolic arc, 85-unit AoE devastation |
| **Explosive Barrel** | Contact Trap | 200 | 0 | 1800 | 1.5s arm time, triggers at 20px, 75-unit AoE |
| **Frost Mage** | Cryomancer | 320 | 40 (4% red.) | 35 | Range: 220 units, inflicts 50% slow for 4.0s |
| **Shadow Assassin** | Lethal Ambusher | 450 | 80 (8% red.) | 650 | Shadow-steps behind targets for instant execution |
| **Mounted Cavalry** | Rapid Vanguard | 850 | 150 (15% red.) | $2 \times 50$ | High mobility (46 speed), rapid double-strike |

---

## 🧟 Enemy Units (Undead Horde)

All enemy baseline durability is doubled ($2\times$) compared to vanilla:
- **Melee Bite Damage**: 50 per strike within 20 pixels equivalent.
- **Death Dissolve**: Plays death animation followed by a dissolve despawn and **+15 Gold** reward.

| Enemy | Features |
|---|---|
| **Standard Zombie** | 400 HP ($2\times$ vanilla), 50 bite damage within 20 pixels. |
| **Bugle Horn Horde** | Replaces Flag Zombie from Stage 1-2+. Plays war-horn audio and spawns a rush of **20 Standard Zombies**. |
| **Archer Zombie** | 450 HP, 250 range ($100 \times 2.5$), fires piercing bone arrows. |
| **Mounted Zombie Knight** | Two-phase dual HP: **Mount 250 HP** (fast gallop) $\rightarrow$ on death dismounts **Rider 600 HP** (foot broadsword). |
| **Wizard Zombie** | 700 HP, 375 range ($150 \times 2.5$), 60 damage. Cycles through 5 Wu Xing elements: <br>• **Fire**: Burn over time & AoE burst <br>• **Water**: Chill & freeze crowd control <br>• **Earth**: Stun & knockback <br>• **Wood**: Life drain & poison <br>• **Metal**: Armor-penetrating rupture |

---

## 📂 Technical Architecture

```
./
├── MedievalTowerDefense.exe       # Standalone Windows 64-bit desktop game
├── DesktopLauncher.cs             # Native Windows executable host
├── index.html                     # 3D viewport and medieval HUD
├── Scripts/                       # C# Enterprise Architecture (Unity / Godot / .NET)
│   ├── MedievalTD.dll             # Pre-compiled x64 library assembly
│   ├── Core/
│   │   ├── GameManager.cs         # Master loop, wave spawning, PvZ progression
│   │   └── EconomyManager.cs      # +25G/5s castle tick, +15G kill rewards
│   ├── Combat/
│   │   ├── HealthSystem.cs        # Exact Armor formula: Raw * (1 - Armor/1000)
│   │   └── NavMeshCombatController.cs # Dynamic 3D pathfinding & flocking
│   ├── Spells/
│   │   └── SpellElementalController.cs # Wu Xing 5-element magic & artillery arcs
│   └── Units/
│       ├── UnitBase.cs            # State machine (Idle, Move, Attack, Die)
│       ├── DefenderUnits.cs       # 7 Defender unit implementations
│       └── EnemyUnits.cs          # 4 Zombie unit implementations
└── src/                           # Three.js 3D WebGL renderer & audio system
    ├── config/UnitData.js         # Balancing parameters & level timelines
    ├── core/                      # JS game orchestrators
    ├── entities/                  # 3D unit entities & AI state machines
    ├── rendering/                 # Procedural 3D models, scene, particles
    └── ui/                        # Medieval HUD & unlock modals
```

---

## 📜 Patch Notes & Changelog

### Version Beta 0.0.3 *(formerly Beta 1.0.0; Latest Build: Beta 0.0.15)*
See [CHANGELOG.md](CHANGELOG.md) for the complete Beta 0.0.1 through Beta 0.0.15 release history.
- **Capitalist Weapons Exchange & Asset Liquidation**: Two-way market trading allows players to sell/liquidate owned gear for 70% instant cash buyback (`SELL: +X CR`), enabling dynamic capital management.
- **Military Asset Portfolio & Total Net Worth**: Tracks Liquid Cash on hand alongside Total Net Worth across all owned items and castle infrastructure.
- **Royal Bank Compound Dividends**: Earn 5% compound interest on banked treasury reserves upon every stage victory.
- **Royal Currency Economy**: Authentic Royal Gold Crowns (`CR`) currency with comma formatting and automatic banking of mined ore and field spoils into the Royal Vault.
- **Royal Armory Forge**: 40-tier equipment catalog and unit enhancements forged with Royal Crowns.
- **Continuous Background Music (BGM)**: Native Windows MCI continuous streaming (`winmm.dll`) for menu and combat themes with global mute toggle (`M`).
- **Strict Opponent Facing AI**: Defenders face East ($0^\circ$) and zombies face West ($180^\circ$) without perpendicular drift.
- **3D Gold Ore Mine Nodes**: Strategic aurum veins with glowing quartz crystals spawn across the battlefield from Stage 1-2+.
- **Gold Miner Hauling Cycle**: 4-phase non-combatant miner cycle (Seek -> Mine -> Haul -> Deposit at Castle Gatehouse) dealing 0 combat damage.
- **100% English Localization**: Complete standardization of HUD, dialog, and codex entries into English.
- **3-Man Footmen Platoon Summon**: Standard Knights deploy 3 royal soldiers in arrowhead formation.


