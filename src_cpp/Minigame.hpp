#pragma once

#include "Common.hpp"
#include "Renderer3D.hpp"
#include "Models.hpp"
#include "Audio.hpp"
#include "UI.hpp"
#include "UpgradeManager.hpp"
#include "MinigameArcade.hpp"
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

namespace MedievalTD {

// --- MINIGAME STAGE SELECTION VIEW (16 COPYRIGHT-SAFE ARCADE & TACTICAL GAMES WITH UNIQUE AVATARS) ---
class MinigameSelectView {
public:
    int selectedChallenge = 0;
    int hoveredGame = 0;
    int selectedMilestoneSlot = 0; // Kept for CampaignMap compatibility
    ArcadeGameId selectedArcadeGame = ArcadeGameId::SiegeSerpent;
    float animTimer = 0.0f;
    float cardHoverAnim[TOTAL_MINIGAMES]{};
    bool returnToCampaign = false;

    enum class Action {
        None,
        BackToCampaign,
        PlayBarrelRoll,
        PlaySniperDrill,
        PlayArcade
    };

    void update(float dt) {
        animTimer += dt;
        float k = std::clamp(dt * 12.0f, 0.0f, 1.0f);
        for (int i = 0; i < TOTAL_MINIGAMES; ++i) {
            float target = (i == hoveredGame) ? 1.0f : 0.0f;
            cardHoverAnim[i] += (target - cardHoverAnim[i]) * k;
        }
    }

    int getSelectedMilestoneStage() const {
        return (std::clamp(selectedMilestoneSlot, 0, 47) + 1) * 5;
    }

    static void getGridCardRect(int idx, int screenW, int screenH, float& cx, float& cy, float& cw, float& ch) {
        float scale = std::clamp(std::min((float)screenW / 1280.0f, (float)screenH / 720.0f), 0.75f, 1.35f);
        cw = 280.0f * scale;
        ch = 136.0f * scale;
        float gapX = 16.0f * scale;
        float gapY = 10.0f * scale;
        float totalW = 4.0f * cw + 3.0f * gapX;
        float startX = ((float)screenW - totalW) * 0.5f;
        float startY = 76.0f * scale;
        int col = idx % 4;
        int row = idx / 4;
        cx = startX + (float)col * (cw + gapX);
        cy = startY + (float)row * (ch + gapY);
    }

    void handleMouseMove(int mouseX, int mouseY, int screenW, int screenH) {
        for (int i = 0; i < TOTAL_MINIGAMES; ++i) {
            float cx = 0, cy = 0, cw = 0, ch = 0;
            getGridCardRect(i, screenW, screenH, cx, cy, cw, ch);
            if ((float)mouseX >= cx && (float)mouseX <= cx + cw && (float)mouseY >= cy && (float)mouseY <= cy + ch) {
                hoveredGame = i;
                return;
            }
        }
    }

    Action handleClick(int mouseX, int mouseY, int screenW, int screenH) {
        float scale = std::clamp(std::min((float)screenW / 1280.0f, (float)screenH / 720.0f), 0.75f, 1.35f);

        // 1. Back to Campaign / Menu Button (Top Left)
        float backBtnX = 32.0f * scale;
        float backBtnY = 12.0f * scale;
        float backBtnW = 200.0f * scale;
        float backBtnH = 38.0f * scale;
        if ((float)mouseX >= backBtnX && (float)mouseX <= backBtnX + backBtnW &&
            (float)mouseY >= backBtnY && (float)mouseY <= backBtnY + backBtnH) {
            return Action::BackToCampaign;
        }

        // 2. 16-Game 4x4 Avatar Grid Cards
        for (int i = 0; i < TOTAL_MINIGAMES; ++i) {
            float cx = 0, cy = 0, cw = 0, ch = 0;
            getGridCardRect(i, screenW, screenH, cx, cy, cw, ch);
            if ((float)mouseX >= cx && (float)mouseX <= cx + cw &&
                (float)mouseY >= cy && (float)mouseY <= cy + ch) {
                selectedChallenge = i;
                hoveredGame = i;
                if (i == 0) return Action::PlayBarrelRoll;
                if (i == 1) return Action::PlaySniperDrill;
                selectedArcadeGame = static_cast<ArcadeGameId>(i);
                return Action::PlayArcade;
            }
        }

        return Action::None;
    }

    void render(int screenW, int screenH) {
        Renderer3D::setup2DProjection(screenW, screenH);
        float scale = std::clamp(std::min((float)screenW / 1280.0f, (float)screenH / 720.0f), 0.75f, 1.35f);

        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.04f, 0.06f, 0.09f, 1.0f));
        UIRenderer::drawRect(0, 0, (float)screenW, 64.0f * scale, Color4(0.08f, 0.11f, 0.16f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));

        float backBtnX = 32.0f * scale;
        float backBtnY = 12.0f * scale;
        float backBtnW = 200.0f * scale;
        float backBtnH = 38.0f * scale;
        UIRenderer::drawRect(backBtnX, backBtnY, backBtnW, backBtnH, Color4(0.25f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
        UIRenderer::drawStringCentered(returnToCampaign ? "< CAMPAIGN MAP" : "< MAIN MENU",
                                       backBtnX + backBtnW * 0.5f, backBtnY + 11.0f * scale, 11.2f * scale, Color4(1.0f, 0.85f, 0.85f));

        UIRenderer::drawStringCentered("ROYAL MINIGAMES ARCADE (" + std::to_string(TOTAL_MINIGAMES) + " ORIGINAL GAMES)",
                                       (float)screenW * 0.5f + 40.0f * scale, 12.0f * scale, 17.0f * scale, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawStringCentered("CHOOSE ANY MINIGAME BELOW — ENDLESS SURVIVAL ARCADE (PLAY UNTIL DEFEAT!)",
                                       (float)screenW * 0.5f + 40.0f * scale, 38.0f * scale, 10.0f * scale, Color4(0.72f, 0.86f, 0.96f));

        // Render 4x4 Grid of 16 Original Minigames with Smooth Hover Lift & Glow
        for (int i = 0; i < TOTAL_MINIGAMES; ++i) {
            const MinigameMeta& m = getMinigameMeta(i);
            float baseCx = 0, baseCy = 0, cw = 0, ch = 0;
            getGridCardRect(i, screenW, screenH, baseCx, baseCy, cw, ch);
            float hA = cardHoverAnim[i];
            float cx = baseCx;
            float cy = baseCy - 5.0f * hA * scale;
            bool isHover = (hoveredGame == i || selectedChallenge == i);

            // Soft drop shadow beneath card
            UIRenderer::drawRect(baseCx + 3.0f * scale, baseCy + (4.0f + 2.0f * hA) * scale, cw, ch,
                                 Color4(0.01f, 0.01f, 0.02f, 0.50f + 0.20f * hA));

            Color4 cardBg(
                0.08f + 0.05f * hA,
                0.11f + 0.07f * hA,
                0.16f + 0.10f * hA,
                0.96f
            );
            float bdMul = 0.55f + 0.45f * std::max(hA, isHover ? 0.6f : 0.0f);
            Color4 borderCol(m.accent.r * bdMul, m.accent.g * bdMul, m.accent.b * bdMul, 0.90f);
            UIRenderer::drawRect(cx, cy, cw, ch, cardBg, true, borderCol);
            if (hA > 0.05f) {
                UIRenderer::drawRect(cx - 2.0f * scale, cy - 2.0f * scale, cw + 4.0f * scale, ch + 4.0f * scale,
                                     Color4(0, 0, 0, 0), true, Color4(m.accent.r, m.accent.g, m.accent.b, 0.45f * hA));
            }

            // Top index & genre strip inside card
            UIRenderer::drawString("#" + std::to_string(i + 1), cx + 10.0f * scale, cy + 6.0f * scale, 8.8f * scale, Color4(0.78f, 0.84f, 0.90f));
            UIRenderer::drawString(m.genre, cx + cw - 112.0f * scale, cy + 6.0f * scale, 7.6f * scale,
                                   Color4(m.accent.r, m.accent.g, m.accent.b, 0.92f));

            // Unique Illustrated Vector Avatar centered inside the card (expands subtly on hover)
            float avSz = (70.0f + 5.0f * hA) * scale;
            float avX = cx + (cw - avSz) * 0.5f;
            float avY = cy + (20.0f - 2.0f * hA) * scale;
            drawMinigameAvatar(i, avX, avY, avSz, avSz, animTimer);

            // Game Name centered directly underneath the Avatar!
            UIRenderer::drawStringCentered(m.name, cx + cw * 0.5f, cy + 96.0f * scale, (11.2f + 0.5f * hA) * scale,
                                           (hA > 0.4f || isHover) ? Color4(1.0f, 0.95f, 0.45f) : Color4(0.95f, 0.97f, 1.0f));
            UIRenderer::drawStringCentered((hA > 0.4f || isHover) ? "[CLICK TO PLAY]" : "ORIGINAL GAME",
                                           cx + cw * 0.5f, cy + 116.0f * scale, 8.0f * scale,
                                           (hA > 0.4f || isHover) ? Color4(0.42f, 1.0f, 0.58f) : Color4(0.62f, 0.70f, 0.80f));
        }

        // Bottom Controls & Hover Description Footer
        const MinigameMeta& hm = getMinigameMeta(hoveredGame);
        float footY = 662.0f * scale;
        float footH = std::max(40.0f, (float)screenH - footY - 10.0f * scale);
        UIRenderer::drawRect(56.0f * scale, footY, (float)screenW - 112.0f * scale, footH,
                             Color4(0.07f, 0.10f, 0.15f, 0.97f), true, hm.accent);
        UIRenderer::drawString(std::string(hm.name) + " (" + hm.genre + "):  " + hm.controlsHint,
                               74.0f * scale, footY + 14.0f * scale, 10.6f * scale, Color4(0.96f, 0.92f, 0.55f));
    }
};

// --- STAGE 1 MINIGAME: ROLLING POWDER KEGS ---
struct RollingBarrel {
    Vec3 pos;
    int lane;
    float speed = 190.0f; // Units per second
    float rollAngle = 0.0f;
    bool isDetonated = false;
    float fuseAnim = 0.0f;
};

struct MinigameUndead {
    Vec3 pos;
    int lane;
    UnitType type;
    float hp = 400.0f;
    float maxHp = 400.0f;
    float speed = 22.0f;
    bool isDead = false;
    float deathTimer = 0.0f;
};

struct BlastEffect {
    Vec3 pos;
    float life = 0.0f;
    float maxLife = 0.85f;
    float radius = 70.0f;
};

class BarrelRollMinigame {
public:
    int score = 0;
    int barrelsAvailable = 8;
    int maxBarrels = 10;
    float barrelRechargeTimer = 0.0f;
    const float BARREL_RECHARGE_INTERVAL = 2.8f;

    int currentWave = 1;
    float waveTimer = 0.0f;
    bool isWaveClearing = false;
    bool isWon = false;
    bool isGameOver = false;

    int barricadeHp = 5; // 5 breaches allowed
    const int MAX_BARRICADE_HP = 5;

    // 5 Lanes spanning Z coordinates
    const float LANE_Z[5] = { -160.0f, -80.0f, 0.0f, 80.0f, 160.0f };
    const float BARRICADE_X = -280.0f;
    const float SPAWN_X = 540.0f;

    std::vector<RollingBarrel> barrels;
    std::vector<MinigameUndead> undead;
    std::vector<BlastEffect> blasts;
    std::vector<FloatingText> floatingTexts;

    float globalTime = 0.0f;
    float screenShake = 0.0f;
    UpgradeManager* upgrades = nullptr;

    void init(UpgradeManager* up = nullptr) {
        if (up) upgrades = up;
        score = 0;
        barrelsAvailable = 8;
        barrelRechargeTimer = 0.0f;
        currentWave = 1;
        waveTimer = 0.0f;
        isWaveClearing = false;
        isWon = false;
        isGameOver = false;
        barricadeHp = MAX_BARRICADE_HP;
        barrels.clear();
        undead.clear();
        blasts.clear();
        floatingTexts.clear();
        screenShake = 0.0f;
        spawnWave(1);
    }

    void spawnWave(int waveNum) {
        currentWave = waveNum;
        waveTimer = 0.0f;
        isWaveClearing = false;
        undead.clear();

        // Wave design (Endless escalation from Wave 5+)
        if (waveNum == 1) {
            // Wave 1: 10 Standard Zombies across lanes
            for (int i = 0; i < 10; ++i) {
                int lane = i % 5;
                float startX = SPAWN_X + (i / 5) * 85.0f;
                undead.push_back({ Vec3(startX, 0, LANE_Z[lane]), lane, UnitType::ZombieStandard, 400.0f, 400.0f, 20.0f });
            }
        } else if (waveNum == 2) {
            // Wave 2: 15 Zombies including Fast Sprinters
            for (int i = 0; i < 15; ++i) {
                int lane = (i * 2) % 5;
                float startX = SPAWN_X + (i / 5) * 75.0f;
                bool isSprint = (i % 3 == 0);
                undead.push_back({ Vec3(startX, 0, LANE_Z[lane]), lane, isSprint ? UnitType::ZombieSprint : UnitType::ZombieStandard, isSprint ? 300.0f : 400.0f, isSprint ? 300.0f : 400.0f, isSprint ? 42.0f : 20.0f });
            }
        } else if (waveNum == 3) {
            // Wave 3: 20 Zombies including Armored Knights and Bugle Horn
            for (int i = 0; i < 20; ++i) {
                int lane = i % 5;
                float startX = SPAWN_X + (i / 5) * 70.0f;
                UnitType ut = (i % 4 == 0) ? UnitType::ZombieMounted : ((i % 3 == 0) ? UnitType::ZombieHorn : UnitType::ZombieStandard);
                float hp = (ut == UnitType::ZombieMounted) ? 800.0f : 400.0f;
                float spd = (ut == UnitType::ZombieMounted) ? 32.0f : 22.0f;
                undead.push_back({ Vec3(startX, 0, LANE_Z[lane]), lane, ut, hp, hp, spd });
            }
        } else if (waveNum == 4) {
            // Wave 4: 25 Zombies with 3 Massive Bulwark Titans!
            for (int i = 0; i < 25; ++i) {
                int lane = (i * 3) % 5;
                float startX = SPAWN_X + (i / 5) * 65.0f;
                bool isTitan = (i == 0 || i == 12 || i == 24);
                UnitType ut = isTitan ? UnitType::ZombieTank : ((i % 2 == 0) ? UnitType::ZombieSprint : UnitType::ZombieStandard);
                float hp = isTitan ? 1800.0f : ((ut == UnitType::ZombieSprint) ? 300.0f : 400.0f);
                float spd = isTitan ? 14.0f : ((ut == UnitType::ZombieSprint) ? 45.0f : 22.0f);
                undead.push_back({ Vec3(startX, 0, LANE_Z[lane]), lane, ut, hp, hp, spd });
            }
        } else {
            int tier = waveNum - 4;
            int cnt = std::min(60, 22 + tier * 5);
            float hpMul = 1.0f + (float)tier * 0.22f;
            float spdMul = std::min(1.85f, 1.0f + (float)tier * 0.06f);
            for (int i = 0; i < cnt; ++i) {
                int lane = (i * 3 + waveNum) % 5;
                float startX = SPAWN_X + (i / 5) * 58.0f;
                UnitType ut = UnitType::ZombieStandard;
                float baseHp = 420.0f;
                float baseSpd = 23.0f;
                if (i % 7 == 0) {
                    ut = UnitType::ZombieTank; baseHp = 1800.0f; baseSpd = 15.0f;
                } else if (i % 5 == 0) {
                    ut = UnitType::ZombieMounted; baseHp = 850.0f; baseSpd = 34.0f;
                } else if (i % 4 == 0) {
                    ut = UnitType::ZombieHorn; baseHp = 480.0f; baseSpd = 24.0f;
                } else if (i % 2 == 0) {
                    ut = UnitType::ZombieSprint; baseHp = 320.0f; baseSpd = 44.0f;
                }
                float hp = baseHp * hpMul;
                undead.push_back({ Vec3(startX, 0, LANE_Z[lane]), lane, ut, hp, hp, baseSpd * spdMul });
            }
        }
    }

    void launchBarrel(int lane, SoundSynthesizer* audio) {
        if (lane < 0 || lane > 4) return;
        if (barrelsAvailable <= 0 || isGameOver || isWon) return;

        barrelsAvailable--;
        RollingBarrel b;
        b.lane = lane;
        b.pos = Vec3(BARRICADE_X + 20.0f, 3.5f, LANE_Z[lane]);
        b.speed = 210.0f;
        barrels.push_back(b);

        if (audio) {
            audio->playSwordSlash(); // Wooden rolling launch sound
        }
    }

    void update(float dt, SoundSynthesizer* audio, UpgradeManager* upgrades) {
        globalTime += dt;

        // Screen shake decay
        if (screenShake > 0.0f) {
            screenShake = std::max(0.0f, screenShake - dt * 2.5f);
        }

        // Barrel Recharge
        if (barrelsAvailable < maxBarrels) {
            barrelRechargeTimer += dt;
            if (barrelRechargeTimer >= BARREL_RECHARGE_INTERVAL) {
                barrelRechargeTimer = 0.0f;
                barrelsAvailable++;
            }
        }

        // 1. Update Rolling Barrels
        for (auto& b : barrels) {
            if (b.isDetonated) continue;

            b.pos.x += b.speed * dt;
            b.rollAngle += dt * 360.0f * (b.speed / 16.0f);
            b.fuseAnim += dt * 10.0f;

            // Check collision with any alive undead in the same lane
            for (auto& u : undead) {
                if (u.isDead || u.lane != b.lane) continue;

                float dist = std::abs(b.pos.x - u.pos.x);
                if (dist < 22.0f) {
                    // BOOM! Contact Detonation!
                    b.isDetonated = true;
                    detonateBarrel(b.pos, audio);
                    break;
                }
            }

            // Despawn if rolled past map bounds
            if (b.pos.x > SPAWN_X + 100.0f) {
                b.isDetonated = true;
            }
        }

        // Remove detonated barrels
        barrels.erase(std::remove_if(barrels.begin(), barrels.end(), [](const RollingBarrel& b) {
            return b.isDetonated;
        }), barrels.end());

        // 2. Update Undead
        int aliveCount = 0;
        for (auto& u : undead) {
            if (u.isDead) {
                u.deathTimer += dt;
                continue;
            }

            aliveCount++;
            u.pos.x -= u.speed * dt;

            // Check if undead breached barricade
            if (u.pos.x <= BARRICADE_X) {
                u.isDead = true;
                barricadeHp--;
                screenShake = 1.2f;
                if (audio) audio->playExplosion();

                if (barricadeHp <= 0) {
                    isGameOver = true;
                }
            }
        }

        // 3. Update Blasts
        for (auto& bl : blasts) {
            bl.life += dt;
        }
        blasts.erase(std::remove_if(blasts.begin(), blasts.end(), [](const BlastEffect& b) {
            return b.life >= b.maxLife;
        }), blasts.end());

        // 4. Update Floating Texts
        for (auto& ft : floatingTexts) {
            ft.life += dt;
            ft.worldPos.y += dt * 8.0f;
        }
        floatingTexts.erase(std::remove_if(floatingTexts.begin(), floatingTexts.end(), [](const FloatingText& ft) {
            return ft.life >= ft.maxLife;
        }), floatingTexts.end());

        // 5. Check Endless Wave Progression (Runs infinitely until defeat, no coin rewards)
        if (!isGameOver && aliveCount == 0 && !undead.empty()) {
            waveTimer += dt;
            if (waveTimer >= 2.0f) {
                if (currentWave == 4 && upgrades && !upgrades->isAlchemistUnlocked) {
                    upgrades->isAlchemistUnlocked = true;
                    upgrades->saveGame();
                    FloatingText ft;
                    ft.worldPos = Vec3(0.0f, 36.0f, 0.0f);
                    ft.text = "ALCHEMIST UNLOCKED! ENDLESS WAVE 5!";
                    ft.color = Color4(0.35f, 1.0f, 0.55f);
                    ft.maxLife = 2.6f;
                    floatingTexts.push_back(ft);
                }
                spawnWave(currentWave + 1);
            }
        }
    }

    void detonateBarrel(const Vec3& center, SoundSynthesizer* audio) {
        BlastEffect bl;
        bl.pos = center;
        bl.radius = 75.0f;
        blasts.push_back(bl);

        screenShake = 1.0f;
        if (audio) {
            audio->playExplosion();
        }

        int kills = 0;
        for (auto& u : undead) {
            if (u.isDead) continue;
            float d = Vec3::distance(center, u.pos);
            if (d <= bl.radius) {
                u.hp -= 1800.0f; // Massive explosive damage
                if (u.hp <= 0.0f) {
                    u.isDead = true;
                    kills++;
                    score += 50;

                    FloatingText ft;
                    ft.worldPos = u.pos;
                    ft.worldPos.y += 12.0f;
                    ft.text = "+50 PTS";
                    ft.color = Color4(1.0f, 0.85f, 0.2f);
                    floatingTexts.push_back(ft);
                }
            }
        }

        // Multi-kill bonuses!
        if (kills >= 3) {
            int bonus = kills * 50;
            score += bonus;
            FloatingText ft;
            ft.worldPos = center;
            ft.worldPos.y += 24.0f;
            ft.text = "MEGA COMBO! +" + std::to_string(bonus) + " PTS";
            ft.color = Color4(1.0f, 0.3f, 0.3f);
            ft.maxLife = 1.8f;
            floatingTexts.push_back(ft);
        }
    }

    void render(int screenW, int screenH) {
        // --- 1. 3D BATTLEFIELD VIEW ---
        Renderer3D::setup3DProjection(screenW, screenH, 50.0f);

        // Shake camera slightly on explosions
        float shakeX = (screenShake > 0.0f) ? std::sin(globalTime * 35.0f) * screenShake * 6.0f : 0.0f;
        float shakeY = (screenShake > 0.0f) ? std::cos(globalTime * 42.0f) * screenShake * 6.0f : 0.0f;

        gluLookAt(120.0f + shakeX, 580.0f + shakeY, 520.0f,
                  120.0f, 0.0f, -20.0f,
                  0, 1, 0);

        Renderer3D::setupLighting(Vec3(-280, 50, -100), Vec3(-280, 50, 100), 1.0f, 1.0f);

        // Draw Ground Terrain
        ModelDrawer::drawBattlefield();

        // Draw 5 Rolling Lanes Track Guidelines (Dirt Road Channels)
        for (int l = 0; l < 5; ++l) {
            float z = LANE_Z[l];
            glPushMatrix();
            glTranslatef(120.0f, 0.2f, z);
            Renderer3D::drawBox(SPAWN_X - BARRICADE_X + 60.0f, 0.2f, 26.0f, Color4(0.26f, 0.20f, 0.14f, 0.85f));
            glPopMatrix();

            // Lane Start Marker
            glPushMatrix();
            glTranslatef(BARRICADE_X + 15.0f, 0.4f, z);
            Renderer3D::drawBox(8.0f, 0.3f, 24.0f, Color4(0.96f, 0.77f, 0.24f, 0.65f));
            glPopMatrix();
        }

        // Draw Player Defensive Barricade at BARRICADE_X
        for (int l = 0; l < 5; ++l) {
            float z = LANE_Z[l];
            glPushMatrix();
            glTranslatef(BARRICADE_X, 3.5f, z);
            Renderer3D::drawChevalDeFrise(28.0f, 8.0f, Color4(0.28f, 0.18f, 0.10f), Color4(0.35f, 0.35f, 0.40f));
            glPopMatrix();
        }

        // Draw Rolling Barrels with Spinning Oak Meshes & Burning Fuses
        for (const auto& b : barrels) {
            glPushMatrix();
            glTranslatef(b.pos.x, b.pos.y, b.pos.z);
            glRotatef(-b.rollAngle, 0, 0, 1); // Real kinetic rolling physics!

            // 3D Oak Powder Keg
            Renderer3D::drawCylinder(5.5f, 6.0f, 11.0f, 12, Color4(0.50f, 0.32f, 0.16f));
            // Metal Hoops
            glPushMatrix();
            glTranslatef(0, 3.5f, 0);
            Renderer3D::drawCylinder(6.1f, 6.1f, 1.4f, 12, Color4(0.22f, 0.22f, 0.26f));
            glTranslatef(0, -7.0f, 0);
            Renderer3D::drawCylinder(6.1f, 6.1f, 1.4f, 12, Color4(0.22f, 0.22f, 0.26f));
            glPopMatrix();

            // Sizzling Fuse on Top
            glPushMatrix();
            glTranslatef(0, 6.5f, 0);
            Renderer3D::drawBox(0.8f, 2.2f, 0.8f, Color4(0.3f, 0.2f, 0.1f));
            float fusePulse = 1.0f + 0.35f * std::sin(b.fuseAnim);
            glTranslatef(0, 1.5f, 0);
            Renderer3D::drawSphere(1.2f * fusePulse, 6, 6, Color4(1.0f, 0.7f, 0.1f));
            glPopMatrix();

            glPopMatrix();
        }

        // Draw Marching Undead
        for (const auto& u : undead) {
            if (u.isDead) continue;
            glPushMatrix();
            glTranslatef(u.pos.x, u.pos.y, u.pos.z);
            glRotatef(-90.0f, 0, 1, 0); // Face left towards player barricade

            switch (u.type) {
                case UnitType::ZombieStandard:
                case UnitType::ZombieHorn:
                    ModelDrawer::drawZombie(globalTime);
                    break;
                case UnitType::ZombieSprint:
                    ModelDrawer::drawZombieSprint(globalTime);
                    break;
                case UnitType::ZombieMounted:
                    glScalef(0.75f, 0.75f, 0.75f);
                    ModelDrawer::drawMountedZombieKnight(true, globalTime);
                    break;
                case UnitType::ZombieTank:
                    glScalef(1.1f, 1.1f, 1.1f);
                    ModelDrawer::drawZombieTank(globalTime, 0.0f);
                    break;
                default:
                    ModelDrawer::drawZombie(globalTime);
                    break;
            }
            glPopMatrix();
        }

        // Draw Explosive Detonation Fireballs
        for (const auto& bl : blasts) {
            float progress = bl.life / bl.maxLife;
            float r = bl.radius * std::sin(progress * 3.14159f * 0.5f);
            float alpha = 1.0f - progress;

            glPushMatrix();
            glTranslatef(bl.pos.x, 4.0f, bl.pos.z);

            // Expanding Orange/Red Fireball Dome
            Renderer3D::drawDome(r, 10, 12, Color4(1.0f, 0.45f, 0.08f, alpha * 0.85f));
            // Inner White-Hot Core
            Renderer3D::drawDome(r * 0.55f, 8, 10, Color4(1.0f, 0.95f, 0.65f, alpha * 0.95f));
            // Shockwave Ring on Ground
            Renderer3D::drawCylinder(r * 1.15f, r * 1.25f, 0.5f, 16, Color4(1.0f, 0.6f, 0.1f, alpha * 0.55f));
            glPopMatrix();
        }

        // --- 2. 2D HUD OVERLAY ---
        Renderer3D::setup2DProjection(screenW, screenH);
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);

        // Top Status Bar
        UIRenderer::drawRect(0, 0, (float)screenW, 58.0f * scale, Color4(0.08f, 0.11f, 0.16f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.7f));

        // Back to Minigames Button
        float backBtnX = 24.0f * scale;
        float backBtnY = 12.0f * scale;
        float backBtnW = 160.0f * scale;
        float backBtnH = 34.0f * scale;
        UIRenderer::drawRect(backBtnX, backBtnY, backBtnW, backBtnH, Color4(0.25f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
        UIRenderer::drawString("< MINIGAMES", backBtnX + 24.0f * scale, backBtnY + 9.0f * scale, 11.5f * scale, Color4(1.0f, 0.85f, 0.85f));

        // Score & Wave
        UIRenderer::drawString("SCORE: " + std::to_string(score) + " PTS", 210.0f * scale, 18.0f * scale, 14.0f * scale, Color4(1.0f, 0.85f, 0.2f));
        UIRenderer::drawString("WAVE " + std::to_string(currentWave) + " (ENDLESS)", 400.0f * scale, 18.0f * scale, 14.0f * scale, Color4(0.85f, 0.9f, 1.0f));

        // Barricade Defense Integrity
        UIRenderer::drawString("BARRICADE:", 610.0f * scale, 18.0f * scale, 12.0f * scale, Color4(0.96f, 0.77f, 0.24f));
        float barPct = (float)barricadeHp / (float)MAX_BARRICADE_HP;
        UIRenderer::drawMeter(710.0f * scale, 16.0f * scale, 140.0f * scale, 22.0f * scale, barPct, (barPct > 0.4f) ? Color4(0.2f, 0.85f, 0.4f) : Color4(0.9f, 0.2f, 0.2f));
        UIRenderer::drawString(std::to_string(barricadeHp) + " / " + std::to_string(MAX_BARRICADE_HP), 865.0f * scale, 19.0f * scale, 11.5f * scale, Color4(1, 1, 1));

        // Barrels Remaining Indicator
        UIRenderer::drawString("KEGS READY: " + std::to_string(barrelsAvailable) + " / " + std::to_string(maxBarrels), (float)screenW - 240.0f * scale, 18.0f * scale, 13.5f * scale, (barrelsAvailable > 0) ? Color4(1.0f, 0.7f, 0.2f) : Color4(0.8f, 0.3f, 0.3f));

        // Bottom Lane Selection Control Bar
        float ctrlBarH = 68.0f * scale;
        float ctrlBarY = (float)screenH - ctrlBarH - 10.0f * scale;
        float ctrlBarW = 540.0f * scale;
        float ctrlBarX = ((float)screenW - ctrlBarW) * 0.5f;

        UIRenderer::drawRect(ctrlBarX, ctrlBarY, ctrlBarW, ctrlBarH, Color4(0.08f, 0.11f, 0.16f, 0.94f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));
        UIRenderer::drawString("CLICK LANE BUTTON OR PRESS [1 - 5] TO ROLL EXPLOSIVE BARREL:", ctrlBarX + 16.0f * scale, ctrlBarY + 8.0f * scale, 11.0f * scale, Color4(0.96f, 0.77f, 0.24f));

        // 5 Lane Launch Buttons
        float btnW = 92.0f * scale;
        float btnH = 34.0f * scale;
        float btnGap = 12.0f * scale;
        float startBtnX = ctrlBarX + 16.0f * scale;

        for (int l = 0; l < 5; ++l) {
            float bx = startBtnX + l * (btnW + btnGap);
            float by = ctrlBarY + 28.0f * scale;
            bool canLaunch = (barrelsAvailable > 0 && !isGameOver && !isWon);
            Color4 bCol = canLaunch ? Color4(0.70f, 0.35f, 0.15f, 0.95f) : Color4(0.2f, 0.22f, 0.25f, 0.75f);
            Color4 border = canLaunch ? Color4(0.96f, 0.77f, 0.24f) : Color4(0.4f, 0.4f, 0.4f);

            UIRenderer::drawRect(bx, by, btnW, btnH, bCol, true, border);
            UIRenderer::drawString("LANE " + std::to_string(l + 1) + " [" + std::to_string(l + 1) + "]", bx + 12.0f * scale, by + 10.0f * scale, 11.5f * scale, canLaunch ? Color4(1, 1, 1) : Color4(0.6f, 0.6f, 0.6f));
        }

        // Floating texts
        for (const auto& ft : floatingTexts) {
            float sx = (ft.worldPos.x + 90.0f) * 1.35f + screenW * 0.5f;
            float sy = (200.0f - ft.worldPos.y) * 1.6f;
            UIRenderer::drawString(ft.text, sx, sy, 12.0f * scale, ft.color);
        }

        // Defeat Overlay (Endless Mode — No Coin Rewards)
        if (isGameOver) {
            float modalW = 460.0f * scale;
            float modalH = 230.0f * scale;
            float mx = ((float)screenW - modalW) * 0.5f;
            float my = ((float)screenH - modalH) * 0.5f;

            UIRenderer::drawRect(mx, my, modalW, modalH, Color4(0.14f, 0.08f, 0.08f, 0.98f), true, Color4(0.95f, 0.25f, 0.25f));
            UIRenderer::drawString("BARRICADE BREACHED!", mx + 110.0f * scale, my + 28.0f * scale, 18.0f * scale, Color4(1.0f, 0.3f, 0.3f));
            UIRenderer::drawString("Survived to Endless Wave " + std::to_string(currentWave) + "!", mx + 115.0f * scale, my + 62.0f * scale, 12.0f * scale, Color4(1, 1, 1));
            UIRenderer::drawString("FINAL SCORE: " + std::to_string(score) + " PTS", mx + 140.0f * scale, my + 92.0f * scale, 13.0f * scale, Color4(1.0f, 0.85f, 0.2f));

            float retryX = mx + (modalW - 180.0f * scale) * 0.5f;
            float retryY = my + modalH - 56.0f * scale;
            UIRenderer::drawRect(retryX, retryY, 180.0f * scale, 38.0f * scale, Color4(0.65f, 0.15f, 0.15f, 0.95f), true, Color4(1.0f, 0.4f, 0.4f));
            UIRenderer::drawString("RETRY STAGE", retryX + 44.0f * scale, retryY + 11.0f * scale, 12.0f * scale, Color4(1, 1, 1));
        }
    }

    bool handleClick(int mouseX, int mouseY, int screenW, int screenH, SoundSynthesizer* audio) {
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);

        // 1. Back Button
        float backBtnX = 24.0f * scale;
        float backBtnY = 12.0f * scale;
        float backBtnW = 160.0f * scale;
        float backBtnH = 34.0f * scale;
        if (mouseX >= backBtnX && mouseX <= backBtnX + backBtnW && mouseY >= backBtnY && mouseY <= backBtnY + backBtnH) {
            return true; // Return to stage select
        }

        if (isGameOver) {
            float modalW = 460.0f * scale;
            float modalH = 230.0f * scale;
            float mx = ((float)screenW - modalW) * 0.5f;
            float my = ((float)screenH - modalH) * 0.5f;
            float retryX = mx + (modalW - 180.0f * scale) * 0.5f;
            float retryY = my + modalH - 56.0f * scale;
            if (mouseX >= retryX && mouseX <= retryX + 180.0f * scale && mouseY >= retryY && mouseY <= retryY + 38.0f * scale) {
                init(upgrades); // Restart!
                return false;
            }
            return false;
        }

        // 3. Lane Launch Buttons at Bottom
        float ctrlBarH = 68.0f * scale;
        float ctrlBarY = (float)screenH - ctrlBarH - 10.0f * scale;
        float ctrlBarW = 540.0f * scale;
        float ctrlBarX = ((float)screenW - ctrlBarW) * 0.5f;
        float btnW = 92.0f * scale;
        float btnH = 34.0f * scale;
        float btnGap = 12.0f * scale;
        float startBtnX = ctrlBarX + 16.0f * scale;

        for (int l = 0; l < 5; ++l) {
            float bx = startBtnX + l * (btnW + btnGap);
            float by = ctrlBarY + 28.0f * scale;
            if (mouseX >= bx && mouseX <= bx + btnW && mouseY >= by && mouseY <= by + btnH) {
                launchBarrel(l, audio);
                return false;
            }
        }

        return false;
    }

    void handleKeyDown(int vk, SoundSynthesizer* audio) {
        if (vk >= '1' && vk <= '5') {
            int lane = vk - '1';
            launchBarrel(lane, audio);
        }
    }
};

// --- STAGE 2 MINIGAME: 300M WATCHTOWER TACTICAL SNIPER (PRE-MATCH GUNSMITH + RMB MOUSE-LOCK + REALISTIC RECOIL) ---
struct SniperBolt {
    Vec3 startPos;
    Vec3 prevPos;
    Vec3 pos;
    Vec3 vel;
    float gravity = 16.0f;
    float damage = 650.0f;
    float splashRadius = 0.0f;
    float life = 0.0f;
    float maxLife = 1.6f;
    bool isHit = false;
};

struct EjectedBrassShell {
    Vec3 pos;
    Vec3 vel;
    float life = 0.0f;
    float maxLife = 0.95f;
};

enum class SniperWeaponType {
    Bolt762 = 0,
    Magnum338 = 1,
    Marksman762 = 2,
    AntiMateriel50 = 3
};

enum class SniperScopeType {
    Holo1_4x = 0,
    Prism3x = 1,
    Marksman6x = 2,
    Ballistic10x = 3
};

enum class FirearmClass { AR = 0, DMR = 1, SR = 2 };

struct SniperWeaponSpec {
    const char* name;
    const char* subtitle;
    const char* gameOrigin;
    FirearmClass fClass;
    float baseDamage;
    float headshotMult;
    float cycleTime;
    float kickPitch;
    float kickYaw;
    float muzzleVel;
    float splashRadius;
    bool isSemiAuto;
    bool isFullAuto;
    bool isBullpup;
    bool isWoodStock;
    bool isIntegralSupp;
    bool isCurvedMag;
    bool isDualBarrel;
    bool isEnergyTrim;
    bool hasCarryHandle;
    bool isThumbholeStock;
    Color4 woodCol;
    Color4 metalCol;
    Color4 trimCol;
    float barrelLenScale;
    int defaultMag;
};

struct SniperAttachmentSpec {
    const char* name;
    const char* effectLabel;
    float dmgMult;
    float headshotBonus;
    float recoilMult;
    float swayMult;
    float recoveryMult;
    float fireRateMult;
    float speedMult;
    int visualVariant;
};

struct SniperScopeSpec {
    const char* name;
    const char* zoomLabel;
    float fovDeg;
    float sensMult;
    float swayDeg;
    int style; // 0=Iron, 1=Holo/RedDot, 2=ACOG/LPVO, 3=Mark4/ATACR, 4=BallisticX16
};

class BoneSniperMinigame {
public:
    UpgradeManager* upgrades = nullptr;
    int score = 0;
    int killsCount = 0;
    int headshotsCount = 0;
    int currentWave = 1;
    int waveEnemiesRemainingToSpawn = 0;
    float continuousSpawnTimer = 0.0f;
    float waveTimer = 0.0f;
    bool isWon = false;
    bool isGameOver = false;

    // Pre-Match Gunsmith / Loadout Selection Screen (30 Firearms AR->SR, 30 Attachments, 8 Scopes, Custom Mag)
    bool isLoadoutPhase = true;
    int selectedWeaponIdx = 18;   // 0..29 (default #19 Scout-08 Feather / or let user pick any AR -> SR)
    int weaponFilterTab = 0;      // 0=ALL(30), 1=AR(10), 2=BR/DMR(8), 3=SR(12)
    int weaponScrollOffset = 0;   // Scroll index inside filtered weapon list
    int selectedScopeIdx = 5;     // Default 8.0x Marksman Optic for 300m watchtower
    int activeAttachSlot = 0;     // 0=Muzzle, 1=Underbarrel, 2=Barrel, 3=Stock, 4=Rail/Ammo
    int equippedAtt[5] = { 4, 4, 3, 2, 2 }; // Defaults: Pro-Comp Brake, Vanguard Bipod, 20" Match, Operator Stock, LRF Module
    int customMagCapacity = 10;   // User-configurable magazine round count (3..120)!
    float previewYawDeg = -32.0f; // 3D Armory Showcase camera turntable angle
    float previewPitchDeg = 12.0f;
    bool isAutoRotatePreview = true;
    int lastScreenW = 1280;
    int lastScreenH = 720;

    int barricadeHp = 8;
    const int MAX_BARRICADE_HP = 8;

    // Elevated 300m Sniper Watchtower & Vast Horde Valley Geometry
    static constexpr float TOWER_Y = 148.0f;         // High tower elevation above ground
    static constexpr float BARRICADE_X = -180.0f;    // Front valley defense line
    static constexpr float SPAWN_X = 1240.0f;        // ~300 meters (1500 units @ 5u/m) downrange from tower!
    const float LANE_Z[5] = { -190.0f, -95.0f, 0.0f, 95.0f, 190.0f };

    // Player Sniper Position atop Elevated Tower (W=+X Fwd, S=-X Back, A=-Z Left, D=+Z Right)
    Vec3 playerPos = Vec3(-265.0f, TOWER_Y, 0.0f);
    float playerAimYaw = 0.0f;
    float walkAnimTime = 0.0f;
    bool isMovingWASD = false;
    bool isMovingBackward = false;

    // Right-Click Cursor Lock & FPS Mouselook Camera Angles + Scope & Recoil State
    bool isFirstPersonMode = true;
    bool isScopeZoomed = false;
    bool isMouseLocked = false;
    float rButtonDownTime = -1.0f;
    bool rButtonHeldForScope = false;

    int zoomTier = 0;               // 0 = Level 1 Zoom (2.5x/Mid), 1 = Level 2 Max Zoom (5x+/Full)
    float scopeBlend = 0.0f;        // 0..1 smooth 0.12s ADS scope-in animation
    bool autoUnscopeAfterShot = true; // Heavy bolt-action auto-unscope (toggleable with [B])
    bool pendingRescopeAfterBolt = false;

    float moveInaccuracy = 0.0f;    // 0..1 rises while moving WASD, snaps to 0 on counter-strafe stop
    float recoilBloom = 0.0f;       // 0..1 consecutive shot spread bloom
    float hitmarkerTimer = 0.0f;    // Hitmarker flash duration
    bool hitmarkerWasHead = false;
    bool hitmarkerWasKill = false;

    float aimYawDeg = 0.0f;    // 0 deg = straight East (+X) across 300m valley; +deg = right (+Z), -deg = left (-Z)
    float aimPitchDeg = -6.2f; // Slight downward pitch from Y=148 tower to Y=0 valley at 300m
    float recoilPitch = 0.0f;
    float recoilYaw = 0.0f;
    float recoilVelPitch = 0.0f;
    float recoilVelYaw = 0.0f;
    float swayOffsetPitch = 0.0f;
    float swayOffsetYaw = 0.0f;
    float holdBreathStamina = 1.0f;
    bool isHoldingBreath = false;

    int hoverMouseX = 640;
    int hoverMouseY = 360;
    GLdouble modelMat[16] = {};
    GLdouble projMat[16] = {};
    GLint viewport[4] = {};
    bool has3DMatrices = false;

    // Custom Magazine & Reserve Ammunition
    int magAmmo = 10;
    int reserveAmmo = 30;
    int maxReserveAmmo = 60;

    // Realistic Bolt-Action / Semi-Auto Cycle & Tactical vs Empty Magazine Reload + Inspect
    float boltCycleTimer = 0.0f;
    bool isReloading = false;
    bool isTacticalReload = false; // Mag > 0 keeps chambered round (fast 1.65s); Mag == 0 (full 2.40s + rack!)
    float reloadTimer = 0.0f;
    const float RELOAD_DURATION = 2.40f;
    float currentReloadDuration = 2.40f;
    int reloadStage = 0; // 1=Extract/Retain Mag, 2=Draw Fresh Mag, 3=Seat & Lock, 4=Rack Bolt/Charge Handle (Empty Only)
    float inspectTimer = 0.0f;      // [F] Weapon Inspect animation timer
    float gunSprintTilt = 0.0f;     // Smooth tactical hipfire walk/carry canted angle

    // Random Rear Ammo Supply Crate (Always spawns BEHIND the player on the watchtower deck!)
    bool hasAmmoCrate = true;
    Vec3 ammoCratePos = Vec3(-365.0f, TOWER_Y, -75.0f);
    float ammoCrateDropY = 0.0f; // Height above TOWER_Y during parachute drop
    float ammoCrateRespawnTimer = 0.0f;

    std::vector<MinigameUndead> undead;
    std::vector<SniperBolt> bolts;
    std::vector<EjectedBrassShell> brassShells;
    std::vector<FloatingText> floatingTexts;

    float globalTime = 0.0f;
    float screenShake = 0.0f;
    float muzzleFlashTimer = 0.0f;

    static constexpr int NUM_WEAPONS = 30;
    static constexpr int NUM_SCOPES = 8;
    static constexpr int NUM_ATT_SLOTS = 5;
    static constexpr int NUM_ATT_PER_SLOT = 6;

    static const SniperWeaponSpec& GetWeaponSpec(int idx) {
        static const SniperWeaponSpec kWeapons[NUM_WEAPONS] = {
            // === 10 ASSAULT RIFLES (AR: 0..9 — CUSTOM TACTICAL DESIGNS) ===
            { "KESTREL-47 CARBINE",  "7.62x39mm | Heavy Iron Strike Carbine",     "IRONFORGE",   FirearmClass::AR,  245.0f, 1.85f, 0.105f, 2.20f, 0.90f, 3700.0f, 0.0f, true, true,  false, true,  false, true,  false, false, false, false, Color4(0.50f,0.26f,0.12f), Color4(0.18f,0.19f,0.22f), Color4(0.86f,0.68f,0.24f), 0.85f, 25 },
            { "WRAITH-55S SILENT",   "5.56mm Integrally Suppressed Spec-Ops AR",   "SPECTRE",     FirearmClass::AR,  205.0f, 1.80f, 0.088f, 1.25f, 0.42f, 3900.0f, 0.0f, true, true,  false, false, true,  false, false, false, false, false, Color4(0.16f,0.17f,0.20f), Color4(0.14f,0.15f,0.18f), Color4(0.32f,0.88f,1.00f), 0.88f, 30 },
            { "RANGER-15 CLASSIC",   "5.56mm Retro Carry-Handle Commando AR",     "VANGUARD",    FirearmClass::AR,  200.0f, 1.78f, 0.092f, 1.40f, 0.50f, 3850.0f, 0.0f, true, true,  false, false, false, false, false, false, true,  false, Color4(0.19f,0.20f,0.22f), Color4(0.16f,0.17f,0.20f), Color4(0.92f,0.78f,0.28f), 0.78f, 30 },
            { "VALKYRIE-416 QUAD",   "5.56mm Piston Tactical Quad-Rail AR",       "SENTINEL",    FirearmClass::AR,  218.0f, 1.82f, 0.086f, 1.38f, 0.48f, 3960.0f, 0.0f, true, true,  false, false, false, false, false, false, false, false, Color4(0.52f,0.46f,0.34f), Color4(0.20f,0.21f,0.24f), Color4(0.38f,0.98f,0.62f), 0.80f, 30 },
            { "GILDED FORGE-47",     "7.62x39mm Gold-Blue Patina Heavy Rifle",    "IRONFORGE",   FirearmClass::AR,  250.0f, 1.82f, 0.112f, 2.30f, 0.92f, 3600.0f, 0.0f, true, true,  false, true,  false, true,  false, false, false, false, Color4(0.44f,0.24f,0.11f), Color4(0.24f,0.44f,0.66f), Color4(0.96f,0.78f,0.22f), 0.86f, 30 },
            { "ALPINE-553 TACTICAL", "5.56mm Polymer Rifle w/ Scoped Rail",       "SENTINEL",    FirearmClass::AR,  222.0f, 1.82f, 0.095f, 1.48f, 0.52f, 3980.0f, 0.0f, true, true,  false, false, false, true,  false, false, false, false, Color4(0.22f,0.28f,0.24f), Color4(0.17f,0.19f,0.21f), Color4(0.45f,0.92f,0.60f), 0.84f, 30 },
            { "BULLPUP-56 BURST",    "5.56mm High-RPM Compact Bullpup AR",        "VANGUARD",    FirearmClass::AR,  195.0f, 1.78f, 0.075f, 1.45f, 0.58f, 3950.0f, 0.0f, true, true,  true,  false, false, false, false, false, true,  false, Color4(0.18f,0.19f,0.22f), Color4(0.26f,0.27f,0.30f), Color4(0.95f,0.42f,0.28f), 0.82f, 24 },
            { "VERDANT-A3 BULLPUP",  "5.56mm Olive Bullpup Assault Rifle",        "VANGUARD",    FirearmClass::AR,  220.0f, 1.80f, 0.094f, 1.40f, 0.48f, 4050.0f, 0.0f, true, true,  true,  false, false, false, false, false, false, false, Color4(0.26f,0.36f,0.22f), Color4(0.18f,0.20f,0.22f), Color4(0.45f,0.95f,0.55f), 0.88f, 30 },
            { "SPEARHEAD-LT COYOTE", "5.56mm Coyote Modular Folding AR",          "SENTINEL",    FirearmClass::AR,  225.0f, 1.80f, 0.090f, 1.35f, 0.46f, 4020.0f, 0.0f, true, true,  false, false, false, false, false, false, false, false, Color4(0.62f,0.50f,0.34f), Color4(0.22f,0.22f,0.25f), Color4(0.95f,0.82f,0.32f), 0.82f, 30 },
            { "NIGHTSHADE-9 STEALTH","9x39mm Subsonic Suppressed Commando",       "SPECTRE",     FirearmClass::AR,  255.0f, 1.85f, 0.082f, 1.05f, 0.35f, 3450.0f, 0.0f, true, true,  false, false, true,  false, false, false, false, false, Color4(0.16f,0.18f,0.20f), Color4(0.24f,0.25f,0.28f), Color4(0.35f,0.95f,0.88f), 0.92f, 20 },

            // === 8 BATTLE RIFLES & DMR (10..17) ===
            { "BASTION-H BATTLE",    "7.62x51mm Heavy FDE Battle Rifle",          "CITADEL",     FirearmClass::DMR, 395.0f, 1.84f, 0.175f, 2.75f, 1.05f, 4280.0f, 0.0f, true, false, false, false, false, false, false, false, false, false, Color4(0.72f,0.60f,0.40f), Color4(0.48f,0.40f,0.28f), Color4(0.98f,0.82f,0.30f), 0.94f, 20 },
            { "IRONCLAD-14 CHASSIS", "7.62x51mm Brushed Aluminum Marksman DMR",   "CITADEL",     FirearmClass::DMR, 425.0f, 1.86f, 0.185f, 2.60f, 0.98f, 4380.0f, 0.0f, true, false, false, false, false, false, false, false, false, false, Color4(0.34f,0.36f,0.40f), Color4(0.22f,0.24f,0.28f), Color4(0.40f,0.92f,1.00f), 0.98f, 20 },
            { "WARDEN-110 PRECISION","7.62x51mm Long-Barrel Precision DMR",       "SENTINEL",    FirearmClass::DMR, 465.0f, 1.92f, 0.210f, 2.45f, 0.90f, 4550.0f, 0.0f, true, false, false, false, false, false, false, false, false, false, Color4(0.62f,0.54f,0.40f), Color4(0.28f,0.26f,0.22f), Color4(0.95f,0.78f,0.28f), 1.04f, 12 },
            { "TEMPLAR-3G MARKSMAN", "7.62x51mm Rapid Tactical Marksman",         "CITADEL",     FirearmClass::DMR, 380.0f, 1.80f, 0.165f, 2.90f, 1.10f, 4220.0f, 0.0f, true, false, false, false, false, false, false, false, false, false, Color4(0.22f,0.30f,0.22f), Color4(0.16f,0.18f,0.20f), Color4(0.45f,0.95f,0.55f), 0.96f, 20 },
            { "TZAR-54 MARKSMAN",    "7.62x54mmR Thumbhole Walnut Marksman",      "IRONFORGE",   FirearmClass::DMR, 475.0f, 1.92f, 0.240f, 3.05f, 1.12f, 4620.0f, 0.0f, true, false, false, true,  false, true,  false, false, false, true,  Color4(0.52f,0.30f,0.14f), Color4(0.20f,0.22f,0.24f), Color4(0.92f,0.64f,0.24f), 1.12f, 10 },
            { "WHISPER-9 VINTNER",   "9x39mm Subsonic Wood Silenced DMR",         "SPECTRE",     FirearmClass::DMR, 365.0f, 1.95f, 0.155f, 1.45f, 0.50f, 3680.0f, 0.0f, true, false, false, true,  true,  false, false, false, false, true,  Color4(0.46f,0.27f,0.13f), Color4(0.22f,0.23f,0.25f), Color4(0.38f,0.96f,0.68f), 0.94f, 10 },
            { "LEGION-76 STEEL",     "7.62x51mm Heavy Steel Battle Rifle",        "IRONFORGE",   FirearmClass::DMR, 395.0f, 1.82f, 0.175f, 2.80f, 1.05f, 4300.0f, 0.0f, true, false, false, false, false, false, false, false, false, false, Color4(0.22f,0.23f,0.26f), Color4(0.28f,0.30f,0.34f), Color4(0.85f,0.85f,0.92f), 1.00f, 20 },
            { "SOVEREIGN-X7 SPEAR",  "6.8mm Fury Next-Gen Sovereign DMR",         "ROYAL",       FirearmClass::DMR, 510.0f, 1.92f, 0.180f, 2.50f, 0.92f, 4880.0f, 0.0f, true, false, false, false, false, false, false, true,  false, false, Color4(0.65f,0.52f,0.34f), Color4(0.24f,0.22f,0.20f), Color4(1.00f,0.84f,0.26f), 0.98f, 20 },

            // === 12 SNIPER RIFLES (SR: 18..29 — CUSTOM PRECISION & ANTI-MATERIEL) ===
            { "SCOUT-08 FEATHER",    "7.62mm Light Scout Bolt-Action SR",         "VANGUARD",    FirearmClass::SR,  640.0f, 1.98f, 0.420f, 3.15f, 0.85f, 4780.0f, 0.0f, false, false, false, false, false, false, false, false, false, false, Color4(0.22f,0.28f,0.36f), Color4(0.28f,0.31f,0.36f), Color4(0.45f,0.95f,1.00f), 1.06f, 10 },
            { "WYRM-338 DRAGON",     ".338 Magnum | Gold-Olive Wyrm Chassis SR",   "ROYAL",       FirearmClass::SR,  880.0f, 2.00f, 0.560f, 4.40f, 1.20f, 5050.0f, 0.0f, false, false, false, false, false, false, false, false, false, true,  Color4(0.76f,0.58f,0.20f), Color4(0.18f,0.20f,0.22f), Color4(0.95f,0.24f,0.20f), 1.18f, 5  },
            { "CRIMSON RAIL-50",     ".50 Radiant | White/Scarlet Heavy SR",      "ARCANE",      FirearmClass::SR, 1120.0f, 2.02f, 0.600f, 5.20f, 1.45f, 5400.0f, 0.0f, false, false, false, false, false, false, false, true,  false, true,  Color4(0.84f,0.86f,0.90f), Color4(0.16f,0.17f,0.20f), Color4(1.00f,0.22f,0.24f), 1.24f, 5  },
            { "GLACIER-338 CRYO",    "Cryo .338 | Frosted Precision Rail SR",     "ARCANE",      FirearmClass::SR, 1020.0f, 2.05f, 0.540f, 4.50f, 1.25f, 5350.0f, 0.0f, false, false, false, false, false, false, false, true,  false, false, Color4(0.86f,0.90f,0.96f), Color4(0.18f,0.32f,0.56f), Color4(0.24f,0.92f,1.00f), 1.20f, 6  },
            { "RESONANCE-338",       "Acoustic .338 | Amethyst Match Sniper",     "ARCANE",      FirearmClass::SR, 1060.0f, 2.05f, 0.550f, 4.65f, 1.30f, 5380.0f, 0.0f, false, false, false, false, false, false, false, true,  false, false, Color4(0.88f,0.85f,0.90f), Color4(0.24f,0.18f,0.32f), Color4(1.00f,0.36f,0.78f), 1.22f, 5  },
            { "TIMBERWOLF-338",      ".338 Lapua | Olive Thumbhole Magnum",       "SENTINEL",    FirearmClass::SR,  980.0f, 2.00f, 0.570f, 5.05f, 1.38f, 5200.0f, 0.0f, false, false, false, false, false, false, false, false, false, true,  Color4(0.26f,0.42f,0.22f), Color4(0.17f,0.19f,0.22f), Color4(0.45f,1.00f,0.55f), 1.20f, 5  },
            { "DUELIST TWIN-BORE",   "Over-Under Double Barrel | Heavy SR",       "CITADEL",     FirearmClass::SR,  920.0f, 1.98f, 0.340f, 4.85f, 1.35f, 5000.0f, 0.0f, true,  false, false, true,  false, false, true,  false, false, false, Color4(0.44f,0.26f,0.14f), Color4(0.22f,0.24f,0.28f), Color4(0.98f,0.78f,0.26f), 1.08f, 2  },
            { "NIGHTWATCH-24 SWS",   "7.62x51mm Matte Black Heavy Bolt SR",       "SPECTRE",     FirearmClass::SR,  720.0f, 1.94f, 0.480f, 3.65f, 0.95f, 4720.0f, 0.0f, false, false, false, false, false, false, false, false, false, false, Color4(0.22f,0.23f,0.25f), Color4(0.17f,0.19f,0.22f), Color4(0.45f,0.88f,1.00f), 1.08f, 5  },
            { "EMERALD-98 BOLT",     "7.62x54mmR Emerald Thumbhole Sniper",       "IRONFORGE",   FirearmClass::SR,  780.0f, 1.96f, 0.500f, 3.80f, 1.00f, 4850.0f, 0.0f, false, false, false, false, false, false, false, false, true,  true,  Color4(0.20f,0.46f,0.26f), Color4(0.18f,0.20f,0.24f), Color4(0.96f,0.82f,0.28f), 1.12f, 10 },
            { "INTERCEPTOR-408",     ".408 Heavy | Tubular Chassis Long SR",      "TITAN",       FirearmClass::SR, 1220.0f, 2.05f, 0.620f, 5.50f, 1.55f, 5520.0f, 0.0f, false, false, false, false, false, false, false, false, true,  false, Color4(0.56f,0.48f,0.36f), Color4(0.20f,0.21f,0.24f), Color4(0.98f,0.84f,0.30f), 1.26f, 7  },
            { "LONGSHOT-50 MAGNUM",  ".50 BMG Bolt | Extreme-Range Anti-Armor",   "TITAN",       FirearmClass::SR, 1480.0f, 2.05f, 0.720f, 6.90f, 1.95f, 5650.0f, 22.0f,false, false, false, false, false, false, false, false, false, false, Color4(0.26f,0.30f,0.26f), Color4(0.18f,0.20f,0.22f), Color4(0.98f,0.78f,0.24f), 1.32f, 5  },
            { "COLOSSUS-82 ANTI-M",  ".50 BMG Semi | Heavy Anti-Materiel SR",     "TITAN",       FirearmClass::SR, 1580.0f, 1.95f, 0.640f, 7.60f, 2.20f, 5600.0f, 34.0f,true,  false, false, false, false, false, false, false, true,  false, Color4(0.20f,0.21f,0.24f), Color4(0.15f,0.16f,0.19f), Color4(1.00f,0.38f,0.24f), 1.35f, 10 }
        };
        return kWeapons[std::clamp(idx, 0, NUM_WEAPONS - 1)];
    }

    static const char* GetAttachSlotName(int slot) {
        static const char* kSlotNames[NUM_ATT_SLOTS] = {
            "MUZZLE", "UNDERBARREL", "BARREL", "STOCK", "RAIL/AMMO"
        };
        return kSlotNames[std::clamp(slot, 0, NUM_ATT_SLOTS - 1)];
    }

    // 5 Tactical Slots x 6 Custom Attachments = 30 Attachments (+ index 0 = Stock / None)
    static const SniperAttachmentSpec& GetAttachmentSpec(int slot, int choiceIdx) {
        static const SniperAttachmentSpec kAtts[NUM_ATT_SLOTS][NUM_ATT_PER_SLOT + 1] = {
            // SLOT 0: MUZZLE (6)
            {
                { "None (Standard Crown)",   "Baseline muzzle crown",               1.00f, 0.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 0 },
                { "Birdcage Flash Hider",    "-8% Recoil | +2% Vel",                1.00f, 0.00f, 0.92f, 1.00f, 1.02f, 1.00f, 1.02f, 1 },
                { "Spec-Ops 556 Suppressor", "Suppressor | -18% Kick, -8% Sway",    1.03f, 0.00f, 0.82f, 0.92f, 1.06f, 1.00f, 1.05f, 2 },
                { "Wraith-S Heavy Supp.",    "Heavy Suppressor | +6% DMG, -22%Kick",1.06f, 0.04f, 0.78f, 0.94f, 1.05f, 1.00f, 1.06f, 2 },
                { "Pro-Comp Muzzle Brake",   "Compensator | -28% Muzzle Climb",     1.02f, 0.00f, 0.72f, 0.98f, 1.12f, 1.00f, 1.02f, 3 },
                { "Tank Recoil Eliminator",  "Tank Brake | -36% Recoil Kick",       1.04f, 0.00f, 0.64f, 0.96f, 1.15f, 1.00f, 1.00f, 4 },
                { "Arrowhead .50 Brake",     ".50 Dual-Baffle | -44% Kick, +7% DMG",1.07f, 0.05f, 0.56f, 0.94f, 1.18f, 1.00f, 1.03f, 5 }
            },
            // SLOT 1: UNDERBARREL (6)
            {
                { "None (Smooth Handguard)", "Standard rail weight",                1.00f, 0.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 0 },
                { "Angled Foregrip Mk2",     "-14% Sway | +12% Recovery",           1.00f, 0.00f, 0.92f, 0.86f, 1.12f, 1.00f, 1.00f, 1 },
                { "Tactical Vertical Mod 3", "-14% Recoil | -12% Sway",             1.00f, 0.00f, 0.86f, 0.88f, 1.14f, 1.00f, 1.00f, 2 },
                { "Broomhandle Foregrip",    "-18% Kick | +18% Recovery",           1.00f, 0.00f, 0.82f, 0.84f, 1.18f, 1.00f, 1.00f, 2 },
                { "Scout Tactical Bipod",    "-34% Sway | -16% Recoil",             1.00f, 0.00f, 0.84f, 0.66f, 1.24f, 1.00f, 1.00f, 3 },
                { "Vanguard LW-17 Bipod",    "-44% Sway | -22% Kick, +30% Recov",   1.00f, 0.00f, 0.78f, 0.56f, 1.30f, 1.00f, 1.00f, 4 },
                { "Heavy Wide-Stance Bipod", "-54% Sway | -28% Kick, +36% Recov",   1.00f, 0.04f, 0.72f, 0.46f, 1.36f, 1.00f, 1.00f, 5 }
            },
            // SLOT 2: BARREL (6)
            {
                { "None (Factory Barrel)",   "Standard barrel profile",             1.00f, 0.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 0 },
                { "14.5\" Carbine Barrel",   "+14% Handling Recov | -8% Sway",      0.98f, 0.00f, 0.95f, 0.92f, 1.14f, 1.05f, 0.98f, 1 },
                { "18\" Stainless SPR",      "+8% DMG | +12% Muzzle Velocity",      1.08f, 0.05f, 0.96f, 0.96f, 1.02f, 1.00f, 1.12f, 2 },
                { "20\" Match Grade Cut",    "+15% DMG | +20% Vel, -6% Sway",       1.15f, 0.08f, 0.94f, 0.94f, 1.04f, 1.00f, 1.20f, 2 },
                { "24\" Heavy Fluted",       "+22% DMG | +26% Vel, -10% Kick",      1.22f, 0.12f, 0.90f, 0.92f, 1.02f, 1.00f, 1.26f, 3 },
                { "26\" 5R Rifled Heavy",    "+28% DMG | +0.20x Head, +34% Vel",    1.28f, 0.20f, 0.88f, 0.90f, 1.00f, 1.00f, 1.34f, 4 },
                { "29\" Carbon Magnum",      "+36% DMG | +42% Vel, -14% Sway/Kick", 1.36f, 0.25f, 0.86f, 0.86f, 1.06f, 1.00f, 1.42f, 5 }
            },
            // SLOT 3: STOCK & CHASSIS (6)
            {
                { "None (Standard Stock)",   "Factory buttstock",                   1.00f, 0.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 0 },
                { "CTR Carbine Stock",       "+16% Recoil Recov | -10% Sway",       1.00f, 0.00f, 0.94f, 0.90f, 1.16f, 1.00f, 1.00f, 1 },
                { "Modular Operator Stock",  "-14% Recoil | -16% Scope Sway",       1.00f, 0.00f, 0.86f, 0.84f, 1.12f, 1.00f, 1.00f, 2 },
                { "Precision PRS Gen3",      "-20% Kick | -24% Sway, Cheek Rest",   1.00f, 0.05f, 0.80f, 0.76f, 1.16f, 1.00f, 1.00f, 3 },
                { "Marksman Cheek Rest",     "-28% Sway | +18% Recovery",           1.00f, 0.06f, 0.82f, 0.72f, 1.18f, 1.00f, 1.00f, 3 },
                { "Folding Chassis 2.0",     "-24% Kick | -32% Sway, +6% DMG",      1.06f, 0.08f, 0.76f, 0.68f, 1.22f, 1.00f, 1.00f, 4 },
                { "Dual-Strike Chassis",     "-30% Kick | -40% Sway, +28% Recov",   1.08f, 0.10f, 0.70f, 0.60f, 1.28f, 1.00f, 1.00f, 5 }
            },
            // SLOT 4: RAIL, TRIGGER & AMMO (6)
            {
                { "None (FMJ Standard)",     "Standard brass ball ammo",            1.00f, 0.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 0 },
                { "IR Tactical Laser",       "Visible Laser Beam | -18% Sway",      1.00f, 0.04f, 0.95f, 0.82f, 1.08f, 1.00f, 1.00f, 1 },
                { "Ballistic LRF Module",    "Live 300m Rangefinder | Flat Drop",   1.12f, 0.08f, 0.95f, 0.86f, 1.05f, 1.00f, 1.12f, 2 },
                { "Match 2-Stage Trigger",   "+22% Fire Rate | -10% Trigger Pull",  1.04f, 0.05f, 0.94f, 0.90f, 1.06f, 1.22f, 1.00f, 3 },
                { "Silent Recoil Buffer",    "-24% Recoil Kick | +26% Recov",       1.00f, 0.00f, 0.76f, 0.92f, 1.26f, 1.06f, 1.00f, 4 },
                { ".300 Match BTHP Ammo",    "+26% DMG | +0.30x Headshot Mult",     1.26f, 0.30f, 1.06f, 1.00f, 1.00f, 1.00f, 1.10f, 5 },
                { "Tungsten AP Core Ammo",   "+38% DMG | Pierces +1 Zombie!",       1.38f, 0.22f, 1.12f, 1.00f, 1.00f, 1.00f, 1.20f, 6 }
            }
        };
        return kAtts[std::clamp(slot, 0, NUM_ATT_SLOTS - 1)][std::clamp(choiceIdx, 0, NUM_ATT_PER_SLOT)];
    }

    static const SniperScopeSpec& GetScopeSpec(int idx) {
        static const SniperScopeSpec kScopes[NUM_SCOPES] = {
            { "IRON SIGHTS",       "1.0x",  52.0f, 1.00f, 0.05f, 0 },
            { "HOLO SIGHT MK3",    "1.5x",  44.0f, 0.88f, 0.07f, 1 },
            { "MICRO RED DOT T2",  "2.0x",  36.0f, 0.76f, 0.09f, 1 },
            { "PRISM OPTIC 4X",    "4.0x",  21.0f, 0.56f, 0.14f, 2 },
            { "TACTICAL LPVO 1-6X","6.0x",  14.5f, 0.42f, 0.18f, 2 },
            { "MARKSMAN 8X OPTIC", "8.0x",  11.2f, 0.33f, 0.23f, 3 },
            { "LONG-RANGE 12X",    "12.0x",  8.0f, 0.24f, 0.29f, 3 },
            { "BALLISTIC RANGE-X", "16.0x",  6.0f, 0.18f, 0.36f, 4 }
        };
        return kScopes[std::clamp(idx, 0, NUM_SCOPES - 1)];
    }

    std::vector<int> getFilteredWeaponIndices() const {
        std::vector<int> out;
        for (int i = 0; i < NUM_WEAPONS; ++i) {
            const SniperWeaponSpec& w = GetWeaponSpec(i);
            if (weaponFilterTab == 0 ||
                (weaponFilterTab == 1 && w.fClass == FirearmClass::AR) ||
                (weaponFilterTab == 2 && w.fClass == FirearmClass::DMR) ||
                (weaponFilterTab == 3 && w.fClass == FirearmClass::SR)) {
                out.push_back(i);
            }
        }
        return out;
    }

    bool hasRangefinder() const { return equippedAtt[4] == 2 || selectedScopeIdx == 7; }
    bool hasVisibleLaser() const { return equippedAtt[4] == 1 || equippedAtt[4] == 2; }
    int  getArmorPierceCount() const { return (equippedAtt[4] == 6) ? 2 : 1; }

    bool isAimMouseLocked() const {
        return !isLoadoutPhase && !isWon && !isGameOver && isMouseLocked;
    }

    int getEffectiveMagCapacity() const {
        return std::clamp(customMagCapacity, 3, 120);
    }

    float getEffectiveDamage() const {
        float dmg = GetWeaponSpec(selectedWeaponIdx).baseDamage;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            dmg *= GetAttachmentSpec(s, equippedAtt[s]).dmgMult;
        }
        return dmg;
    }

    float getEffectiveHeadshotMult() const {
        float h = GetWeaponSpec(selectedWeaponIdx).headshotMult;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            h += GetAttachmentSpec(s, equippedAtt[s]).headshotBonus;
        }
        return h;
    }

    float getEffectiveCycleTime() const {
        float mult = 1.0f;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            mult *= GetAttachmentSpec(s, equippedAtt[s]).fireRateMult;
        }
        return GetWeaponSpec(selectedWeaponIdx).cycleTime / std::max(0.5f, mult);
    }

    float getEffectiveMuzzleVel() const {
        float vel = GetWeaponSpec(selectedWeaponIdx).muzzleVel;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            vel *= GetAttachmentSpec(s, equippedAtt[s]).speedMult;
        }
        return vel;
    }

    float getRecoilMultiplier() const {
        float m = 1.0f;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            m *= GetAttachmentSpec(s, equippedAtt[s]).recoilMult;
        }
        return m;
    }

    float getSwayMultiplier() const {
        float m = 1.0f;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            m *= GetAttachmentSpec(s, equippedAtt[s]).swayMult;
        }
        return m;
    }

    float getRecoverySpeedMult() const {
        float m = 1.0f;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            m *= GetAttachmentSpec(s, equippedAtt[s]).recoveryMult;
        }
        return m;
    }

    float getCurrentScopeFov() const {
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        if (sc.style <= 1) {
            return sc.fovDeg; // Iron / Holo / Micro-Dot ADS FOV (36-52 deg)
        }
        // Dual-Zoom Variable Optic: Tier 0 = wider ~60% zoom, Tier 1 = max optic zoom
        if (zoomTier == 0) {
            return std::min(34.0f, sc.fovDeg * 1.65f);
        }
        return sc.fovDeg;
    }

    float getCurrentZoomLabelValue() const {
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        float baseFov = 56.0f;
        float effFov = isScopeZoomed ? getCurrentScopeFov() : baseFov;
        if (sc.style == 0) return 1.1f;
        if (sc.style == 1) return (selectedScopeIdx == 1) ? 1.5f : 2.0f;
        return std::max(1.0f, (baseFov / std::max(4.0f, effFov)) * 0.9f);
    }

    float getTotalInaccuracy() const {
        return std::clamp(moveInaccuracy + recoilBloom, 0.0f, 1.5f);
    }

    void releaseMouseLock() {
        isMouseLocked = false;
        isScopeZoomed = false;
        zoomTier = 0;
        scopeBlend = 0.0f;
        pendingRescopeAfterBolt = false;
        rButtonDownTime = -1.0f;
        rButtonHeldForScope = false;
    }

    void spawnRearAmmoCrate() {
        // Strictly behind playerPos.x on the elevated tower platform (X = -435 .. -320)
        float maxRearX = std::min(playerPos.x - 38.0f, -315.0f);
        float minRearX = -435.0f;
        if (maxRearX < minRearX + 18.0f) maxRearX = minRearX + 18.0f;
        int spanX = std::max(10, (int)(maxRearX - minRearX));
        float rx = minRearX + (float)(rand() % spanX);
        float rz = -155.0f + (float)(rand() % 311);
        if (std::abs(rz - playerPos.z) < 36.0f) {
            rz = (playerPos.z >= 0.0f) ? std::max(-155.0f, playerPos.z - 75.0f) : std::min(155.0f, playerPos.z + 75.0f);
        }
        ammoCratePos = Vec3(rx, TOWER_Y, rz);
        ammoCrateDropY = 120.0f;
        hasAmmoCrate = true;
    }

    void startCombatFromLoadout() {
        isLoadoutPhase = false;
        score = 0;
        killsCount = 0;
        headshotsCount = 0;
        currentWave = 1;
        waveTimer = 0.0f;
        isWon = false;
        isGameOver = false;
        barricadeHp = MAX_BARRICADE_HP;

        playerPos = Vec3(-265.0f, TOWER_Y, 0.0f);
        playerAimYaw = 0.0f;
        aimYawDeg = 0.0f;
        aimPitchDeg = -6.2f;
        recoilPitch = 0.0f;
        recoilYaw = 0.0f;
        recoilVelPitch = 0.0f;
        recoilVelYaw = 0.0f;
        holdBreathStamina = 1.0f;
        walkAnimTime = 0.0f;
        isMovingWASD = false;
        isMovingBackward = false;
        moveInaccuracy = 0.0f;
        recoilBloom = 0.0f;
        hitmarkerTimer = 0.0f;
        hitmarkerWasHead = false;
        hitmarkerWasKill = false;
        // FPS Cursor Lock is ALWAYS active centered from combat start (both Hipfire & Scope ADS); press ESC to exit to Main Menu!
        isMouseLocked = true;
        isScopeZoomed = false;
        zoomTier = 0;
        scopeBlend = 0.0f;
        pendingRescopeAfterBolt = false;
        rButtonDownTime = -1.0f;
        rButtonHeldForScope = false;
        has3DMatrices = false;

        int cap = getEffectiveMagCapacity();
        magAmmo = cap;
        reserveAmmo = cap * 3;
        maxReserveAmmo = std::max(cap * 6, 48);
        boltCycleTimer = 0.0f;
        isReloading = false;
        reloadTimer = 0.0f;
        reloadStage = 0;
        muzzleFlashTimer = 0.0f;

        undead.clear();
        bolts.clear();
        brassShells.clear();
        floatingTexts.clear();
        screenShake = 0.0f;

        spawnRearAmmoCrate();
        ammoCrateDropY = 0.0f;
        ammoCrateRespawnTimer = 0.0f;
        spawnWave(1);
    }

    void init(UpgradeManager* up = nullptr) {
        if (up) upgrades = up;
        isLoadoutPhase = true;
        releaseMouseLock();
        undead.clear();
        bolts.clear();
        brassShells.clear();
        floatingTexts.clear();
    }

    void spawnOneValleyUndead(float minStartX = SPAWN_X) {
        int lane = rand() % 5;
        float jitterZ = ((rand() % 61) - 30) * 1.0f;
        float startX = minStartX + (float)(rand() % 95);
        int roll = rand() % 100;
        UnitType t = UnitType::ZombieStandard;
        float hp = 460.0f;
        float spd = 34.0f;
        if (currentWave >= 2 && roll < 28) {
            t = UnitType::ZombieSprint;
            hp = 330.0f;
            spd = 58.0f;
        } else if ((currentWave >= 2 && roll >= 84) || (currentWave >= 3 && roll >= 72)) {
            t = UnitType::ZombieTank;
            hp = 1350.0f + (currentWave >= 3 ? 450.0f : 0.0f);
            spd = 26.0f;
        } else if (currentWave >= 3 && roll >= 54 && roll < 72) {
            t = UnitType::ZombieMounted;
            hp = 820.0f;
            spd = 46.0f;
        }
        if (currentWave >= 4) {
            float tier = (float)(currentWave - 3);
            hp *= (1.0f + tier * 0.18f);
            spd *= std::min(1.65f, 1.0f + tier * 0.04f);
        }
        undead.push_back({ Vec3(startX, 0.0f, LANE_Z[lane] + jitterZ), lane, t, hp, hp, spd });
    }

    void spawnWave(int waveNum) {
        currentWave = waveNum;
        waveTimer = 0.0f;
        undead.clear();
        int initialCount = std::min(34, 10 + waveNum * 4);
        int totalInWave  = 30 + waveNum * 22;
        for (int i = 0; i < initialCount; ++i) {
            spawnOneValleyUndead(SPAWN_X - 180.0f + (float)(i % 6) * 45.0f);
        }
        waveEnemiesRemainingToSpawn = std::max(0, totalInWave - initialCount);
        continuousSpawnTimer = 0.35f;
    }

    const char* getReloadStageDescription() const {
        if (!isReloading) {
            if (inspectTimer > 0.0f) return "INSPECTING FIREARM & OPTICS (3D WORKBENCH VIEW) [LMB TO CANCEL]";
            if (boltCycleTimer > 0.0f) return "CYCLING ACTION & EJECTING SPENT BRASS...";
            if (magAmmo == 0 && reserveAmmo == 0) return "NO AMMO! WALK [S/A/D] ON TOWER DECK TO REAR AMMO CRATE!";
            if (magAmmo == 0) return "MAGAZINE EMPTY! PRESS [R] FOR FULL EMPTY RELOAD + BOLT RACK!";
            return "ARMED | [RMB] ADS/ZOOM | [R] TACTICAL RELOAD | [F] INSPECT | [TAB] UNLOCK";
        }
        if (isTacticalReload) {
            switch (reloadStage) {
                case 1: return "TACTICAL [1/3]: RETAINING PARTIAL MAG INTO DROP POUCH...";
                case 2: return "TACTICAL [2/3]: DRAWING FULL BRASS-TOPPED MAG FROM RIG...";
                default: return "TACTICAL [3/3]: SEATING MAG (CHAMBER ROUND READY [CLICK!])";
            }
        }
        switch (reloadStage) {
            case 1: return "EMPTY [1/4]: PRESSING MAG CATCH & DROPPING EMPTY MAG...";
            case 2: return "EMPTY [2/4]: DRAWING FRESH MAG FROM CHEST RIG...";
            case 3: return "EMPTY [3/4]: SEATING & LOCKING MAGAZINE [CLICK!]...";
            default: return "EMPTY [4/4]: RACKING CHARGING HANDLE / SLAPPING BOLT RELEASE!";
        }
    }

    bool startReload(SoundSynthesizer* audio) {
        int cap = getEffectiveMagCapacity();
        if (isLoadoutPhase || isReloading || isWon || isGameOver) return false;
        if (magAmmo >= cap) return false;
        if (reserveAmmo <= 0) {
            if (audio) audio->playChip();
            FloatingText ft;
            ft.worldPos = playerPos + Vec3(0, 30.0f, 0);
            ft.text = "OUT OF RESERVE AMMO! BACK UP [S] TO REAR AMMO CRATE!";
            ft.color = Color4(1.0f, 0.32f, 0.25f);
            ft.maxLife = 1.6f;
            floatingTexts.push_back(ft);
            return false;
        }
        isReloading = true;
        isTacticalReload = (magAmmo > 0); // Chambered round retained -> fast Tactical Reload!
        currentReloadDuration = isTacticalReload ? 1.65f : RELOAD_DURATION;
        reloadTimer = 0.0f;
        reloadStage = 1;
        inspectTimer = 0.0f;
        boltCycleTimer = 0.0f;
        if (audio) audio->playCard();
        FloatingText ft;
        ft.worldPos = playerPos + Vec3(0, 26.0f, 0);
        ft.text = isTacticalReload ? "TACTICAL RELOAD [1/3] RETAINING MAG..." : "EMPTY RELOAD [1/4] DROP EMPTY MAG...";
        ft.color = isTacticalReload ? Color4(0.42f, 0.96f, 1.0f) : Color4(1.0f, 0.86f, 0.28f);
        ft.maxLife = 0.85f;
        floatingTexts.push_back(ft);
        return true;
    }

    void handleKeyDown(int vk, SoundSynthesizer* audio) {
        if (isLoadoutPhase) {
            if (vk == VK_RETURN || vk == VK_SPACE) {
                startCombatFromLoadout();
                if (audio) audio->playWarHorn();
            }
            return;
        }
        if (vk == 'R' || vk == 'r') {
            startReload(audio);
        } else if (vk == 'F' || vk == 'f') {
            if (!isReloading && !isScopeZoomed && boltCycleTimer <= 0.0f) {
                inspectTimer = 2.60f;
                if (audio) audio->playChip();
            }
        } else if (vk == 'Q' || vk == 'q') {
            const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
            if (isScopeZoomed && sc.style >= 2) {
                zoomTier = 1 - zoomTier;
                if (audio) audio->playChip();
            }
        } else if (vk == 'B' || vk == 'b') {
            autoUnscopeAfterShot = !autoUnscopeAfterShot;
            FloatingText ft;
            ft.worldPos = playerPos + Vec3(0, 26.0f, 0);
            ft.text = autoUnscopeAfterShot ? "OPERATOR BOLT AUTO-UNSCOPE: ON" : "MARSHAL STAY-SCOPED MODE: ON";
            ft.color = Color4(0.45f, 0.95f, 1.0f);
            ft.maxLife = 1.2f;
            floatingTexts.push_back(ft);
            if (audio) audio->playChip();
        } else if (vk == 'V' || vk == 'v') {
            isFirstPersonMode = !isFirstPersonMode;
            if (audio) audio->playChip();
        } else if (vk == VK_TAB) {
            isMouseLocked = !isMouseLocked;
            if (!isMouseLocked) isScopeZoomed = false;
            if (audio) audio->playChip();
        }
    }

    void handleMouseMove(int mx, int my) {
        hoverMouseX = mx;
        hoverMouseY = my;
    }

    void handleLockedMouseDelta(int dx, int dy) {
        if (!isAimMouseLocked()) return;
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        float zoomRatio = getCurrentZoomLabelValue();
        float scopedMult = isScopeZoomed ? std::clamp(1.25f / std::sqrt(std::max(1.0f, zoomRatio)), 0.16f, 0.95f) : 1.0f;
        float sens = 0.14f * scopedMult;
        aimYawDeg   = std::clamp(aimYawDeg   + (float)dx * sens, -48.0f, 48.0f);
        aimPitchDeg = std::clamp(aimPitchDeg - (float)dy * sens, -36.0f, 18.0f);
        playerAimYaw = aimYawDeg;
    }

    void handleRightDown(SoundSynthesizer* audio) {
        if (isLoadoutPhase || isWon || isGameOver) return;
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        rButtonDownTime = globalTime;
        rButtonHeldForScope = false;
        pendingRescopeAfterBolt = false;

        if (!isMouseLocked) {
            isMouseLocked = true;
            isScopeZoomed = true;
            zoomTier = 0;
        } else {
            if (!isScopeZoomed) {
                isScopeZoomed = true;
                zoomTier = 0;
            } else if (sc.style >= 2 && zoomTier == 0) {
                // Variable Dual-Zoom: 1st Zoom -> 2nd Max Zoom!
                zoomTier = 1;
            } else {
                isScopeZoomed = false;
                zoomTier = 0;
            }
        }
        if (audio) audio->playChip();
    }

    void handleRightUp(SoundSynthesizer* audio) {
        if (isLoadoutPhase || isWon || isGameOver) return;
        if (rButtonDownTime >= 0.0f) {
            float held = globalTime - rButtonDownTime;
            rButtonDownTime = -1.0f;
            // Hold RMB >= 0.25s -> Release un-scopes smoothly while keeping FPS mouselook active
            if (held >= 0.25f && isScopeZoomed) {
                isScopeZoomed = false;
                zoomTier = 0;
                pendingRescopeAfterBolt = false;
                if (audio) audio->playChip();
            }
        }
    }

    bool projectWorldToScreen(const Vec3& wPos, float& outX, float& outY) const {
        if (!has3DMatrices || viewport[3] <= 0) return false;
        GLdouble winX = 0.0, winY = 0.0, winZ = 0.0;
        if (gluProject((GLdouble)wPos.x, (GLdouble)wPos.y, (GLdouble)wPos.z,
                       modelMat, projMat, viewport, &winX, &winY, &winZ) == GL_TRUE) {
            if (winZ >= 0.0 && winZ <= 1.0) {
                outX = (float)winX;
                outY = (float)(viewport[3] - winY);
                return true;
            }
        }
        return false;
    }

    bool unprojectScreenPoint(float sx, float sy, float ndcZ, Vec3& outWorld) const {
        if (!has3DMatrices || viewport[3] <= 0) return false;
        GLdouble wx = 0.0, wy = 0.0, wz = 0.0;
        GLdouble glY = (GLdouble)viewport[3] - (GLdouble)sy;
        if (gluUnProject((GLdouble)sx, glY, (GLdouble)ndcZ,
                         modelMat, projMat, viewport, &wx, &wy, &wz) == GL_TRUE) {
            outWorld = Vec3((float)wx, (float)wy, (float)wz);
            return true;
        }
        return false;
    }

    static float distPointToSegmentSq(const Vec3& p, const Vec3& a, const Vec3& b) {
        Vec3 ab = b - a;
        float lenSq = ab.x * ab.x + ab.y * ab.y + ab.z * ab.z;
        if (lenSq < 1e-6f) {
            Vec3 d = p - a;
            return d.x * d.x + d.y * d.y + d.z * d.z;
        }
        Vec3 ap = p - a;
        float t = std::clamp((ap.x * ab.x + ap.y * ab.y + ap.z * ab.z) / lenSq, 0.0f, 1.0f);
        Vec3 c = a + ab * t;
        Vec3 d = p - c;
        return d.x * d.x + d.y * d.y + d.z * d.z;
    }

    void update(float dt, SoundSynthesizer* audio, UpgradeManager* up = nullptr) {
        if (up) upgrades = up;
        globalTime += dt;
        if (isLoadoutPhase) {
            if (isAutoRotatePreview) previewYawDeg += dt * 26.0f;
            return;
        }

        if (screenShake > 0.0f) screenShake = std::max(0.0f, screenShake - dt * 3.8f);
        if (muzzleFlashTimer > 0.0f) muzzleFlashTimer = std::max(0.0f, muzzleFlashTimer - dt);
        if (hitmarkerTimer > 0.0f) hitmarkerTimer = std::max(0.0f, hitmarkerTimer - dt);

        const SniperWeaponSpec& wp = GetWeaponSpec(selectedWeaponIdx);
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        int cap = getEffectiveMagCapacity();

        // Smooth 0.12s ADS Scope-In Transition & Auto-Rescope after Bolt Cycle
        if (inspectTimer > 0.0f) {
            inspectTimer = std::max(0.0f, inspectTimer - dt);
            if (isScopeZoomed || isReloading) inspectTimer = 0.0f;
        }
        float targetTilt = (isMovingWASD && !isScopeZoomed && !isReloading) ? 1.0f : 0.0f;
        gunSprintTilt += (targetTilt - gunSprintTilt) * std::min(1.0f, dt * 10.0f);

        if (pendingRescopeAfterBolt && boltCycleTimer <= 0.0f && !isReloading && isMouseLocked) {
            isScopeZoomed = true;
            pendingRescopeAfterBolt = false;
        }
        float targetBlend = (isScopeZoomed && !isReloading && !isMovingBackward) ? 1.0f : 0.0f;
        float blendStep = 9.0f * dt; // ~115ms ADS scope-in animation
        if (scopeBlend < targetBlend) scopeBlend = std::min(targetBlend, scopeBlend + blendStep);
        else if (scopeBlend > targetBlend) scopeBlend = std::max(targetBlend, scopeBlend - blendStep * 1.15f);

        // Recoil Bloom Reset (decays rapidly after trigger release)
        recoilBloom = std::max(0.0f, recoilBloom - dt * 3.4f);

        // 0. Realistic Ballistic Recoil Spring-Damper + Breathing Sway Physics
        {
            float recMult = getRecoverySpeedMult();
            float springK = 145.0f * recMult;
            float dampC   = 18.5f * std::sqrt(recMult);
            float accP = -springK * recoilPitch - dampC * recoilVelPitch;
            float accY = -springK * recoilYaw   - dampC * recoilVelYaw;
            recoilVelPitch += accP * dt;
            recoilVelYaw   += accY * dt;
            recoilPitch    = std::clamp(recoilPitch + recoilVelPitch * dt, -4.0f, 24.0f);
            recoilYaw      = std::clamp(recoilYaw   + recoilVelYaw   * dt, -14.0f, 14.0f);

            // Breathing sway (Hold SHIFT to Hold Breath & steady the 6x/10x scope!)
            bool kShift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
            if (kShift && isScopeZoomed && holdBreathStamina > 0.05f) {
                isHoldingBreath = true;
                holdBreathStamina = std::max(0.0f, holdBreathStamina - dt * 0.28f);
            } else {
                isHoldingBreath = false;
                holdBreathStamina = std::min(1.0f, holdBreathStamina + dt * 0.22f);
            }
            float swayAmp = sc.swayDeg * getSwayMultiplier() * (isMovingWASD ? 2.4f : 1.0f) * (isHoldingBreath ? 0.16f : 1.0f);
            swayOffsetPitch = std::sin(globalTime * 1.55f) * swayAmp;
            swayOffsetYaw   = std::sin(globalTime * 0.95f) * std::cos(globalTime * 0.62f) * swayAmp * 1.25f;
        }

        if (!isWon && !isGameOver) {
            // 1. WASD Movement atop the Elevated 300m Sniper Watchtower Deck (Y = TOWER_Y)
            bool kW = (GetAsyncKeyState('W') & 0x8000) != 0;
            bool kS = (GetAsyncKeyState('S') & 0x8000) != 0;
            bool kA = (GetAsyncKeyState('A') & 0x8000) != 0;
            bool kD = (GetAsyncKeyState('D') & 0x8000) != 0;
            bool kR = (GetAsyncKeyState('R') & 0x8000) != 0;
            if (kR && !isReloading && magAmmo < cap && reserveAmmo > 0) {
                startReload(audio);
            }

            Vec3 moveDir(0, 0, 0);
            if (kW) moveDir.x += 1.0f; // Forward toward front tower parapet (+X)
            if (kS) moveDir.x -= 1.0f; // Backward toward rear tower supply zone (-X)
            if (kA) moveDir.z -= 1.0f; // Left on screen (-Z)
            if (kD) moveDir.z += 1.0f; // Right on screen (+Z)
            isMovingBackward = kS;

            if (moveDir.length() > 0.01f) {
                moveDir = moveDir.normalized();
                bool kShiftWalk = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
                float moveSpd = isReloading ? 120.0f : (isScopeZoomed ? 98.0f : (kShiftWalk ? 105.0f : 165.0f));
                playerPos.x = std::clamp(playerPos.x + moveDir.x * moveSpd * dt, -445.0f, -242.0f);
                playerPos.z = std::clamp(playerPos.z + moveDir.z * moveSpd * dt, -172.0f, 172.0f);
                playerPos.y = TOWER_Y;
                walkAnimTime += dt * 10.0f;
                isMovingWASD = true;
                float maxMoveErr = kShiftWalk ? 0.36f : 1.0f;
                moveInaccuracy = std::min(maxMoveErr, moveInaccuracy + dt * 7.8f);
            } else {
                isMovingWASD = false;
                // Counter-Strafe Stop: movement inaccuracy decays sharply within ~0.10s!
                moveInaccuracy = std::max(0.0f, moveInaccuracy - dt * 10.5f);
            }

            // 2. Update Rear Ammo Supply Crate Parachute & Pickup Check atop Watchtower Deck
            if (hasAmmoCrate) {
                if (ammoCrateDropY > 0.0f) {
                    ammoCrateDropY = std::max(0.0f, ammoCrateDropY - dt * 95.0f);
                } else {
                    float distToCrate = std::hypot(playerPos.x - ammoCratePos.x, playerPos.z - ammoCratePos.z);
                    if (distToCrate <= 34.0f && reserveAmmo < maxReserveAmmo) {
                        int refillAmt = std::max(24, cap * 2);
                        int added = std::min(refillAmt, maxReserveAmmo - reserveAmmo);
                        reserveAmmo += added;
                        hasAmmoCrate = false;
                        ammoCrateRespawnTimer = 3.0f;
                        if (audio) audio->playGold();

                        FloatingText ft;
                        ft.worldPos = playerPos + Vec3(0, 26.0f, 0);
                        ft.text = "+" + std::to_string(added) + " ROUNDS RESUPPLIED! [R] RELOAD";
                        ft.color = Color4(0.35f, 1.0f, 0.55f);
                        ft.maxLife = 1.8f;
                        floatingTexts.push_back(ft);

                        if (magAmmo == 0 && !isReloading) {
                            startReload(audio);
                        }
                    }
                }
            } else {
                ammoCrateRespawnTimer -= dt;
                if (ammoCrateRespawnTimer <= 0.0f) {
                    spawnRearAmmoCrate();
                }
            }

            // 3. Tactical Reload (1.65s, 3 Stages) vs Empty Reload (2.40s, 4 Stages + Bolt Rack!)
            if (isReloading) {
                reloadTimer += dt;
                int newStage = 1;
                if (isTacticalReload) {
                    if (reloadTimer >= 1.15f) newStage = 3;
                    else if (reloadTimer >= 0.50f) newStage = 2;
                    else newStage = 1;
                } else {
                    if (reloadTimer >= 1.85f) newStage = 4;      // Step 4: Rack charging handle / slap bolt catch
                    else if (reloadTimer >= 1.25f) newStage = 3; // Step 3: Seat & lock custom magazine
                    else if (reloadTimer >= 0.55f) newStage = 2; // Step 2: Draw fresh mag from chest rig
                    else newStage = 1;                           // Step 1: Drop empty magazine
                }

                if (newStage != reloadStage) {
                    reloadStage = newStage;
                    if (audio) audio->playChip();
                    FloatingText sft;
                    sft.worldPos = playerPos + Vec3(0, 24.0f, 0);
                    if (isTacticalReload) {
                        if (reloadStage == 2) sft.text = "[2/3] GRABBING FULL MAG...";
                        else if (reloadStage == 3) sft.text = "[3/3] MAG SEATED! CHAMBERED!";
                    } else {
                        if (reloadStage == 2) sft.text = "[2/4] DRAWING " + std::to_string(cap) + "-RD MAG...";
                        else if (reloadStage == 3) sft.text = "[3/4] LOCKED INTO MAGWELL [CLICK!]";
                        else if (reloadStage == 4) sft.text = "[4/4] RACKING CHARGING HANDLE!";
                    }
                    sft.color = Color4(0.45f, 0.95f, 1.0f);
                    sft.maxLife = 0.75f;
                    floatingTexts.push_back(sft);
                }

                if (reloadTimer >= currentReloadDuration) {
                    int needed = cap - magAmmo;
                    int loaded = std::min(needed, reserveAmmo);
                    magAmmo += loaded;
                    reserveAmmo -= loaded;
                    isReloading = false;
                    isTacticalReload = false;
                    reloadTimer = 0.0f;
                    reloadStage = 0;
                    if (audio) audio->playSwordSlash();

                    FloatingText rft;
                    rft.worldPos = playerPos + Vec3(0, 28.0f, 0);
                    rft.text = "LOADED! " + std::to_string(magAmmo) + "/" + std::to_string(cap) + " READY";
                    rft.color = Color4(0.35f, 1.0f, 0.50f);
                    rft.maxLife = 1.2f;
                    floatingTexts.push_back(rft);
                }
            } else if (boltCycleTimer > 0.0f) {
                boltCycleTimer = std::max(0.0f, boltCycleTimer - dt);
            }
            if (wp.isFullAuto && !isReloading && boltCycleTimer <= 0.0f &&
                (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 &&
                (isAimMouseLocked() || hoverMouseY > 75)) {
                shootBolt(hoverMouseX, hoverMouseY, lastScreenW, lastScreenH, audio);
            }

            // 4. Dense Continuous Horde Stream Spawner at ~300m distance
            if (waveEnemiesRemainingToSpawn > 0) {
                continuousSpawnTimer -= dt;
                if (continuousSpawnTimer <= 0.0f) {
                    int burstCap = std::min(5, 1 + currentWave);
                    int burst = std::min(waveEnemiesRemainingToSpawn, burstCap);
                    for (int k = 0; k < burst; k++) {
                        spawnOneValleyUndead(SPAWN_X);
                        waveEnemiesRemainingToSpawn--;
                    }
                    continuousSpawnTimer = std::max(0.28f, 1.05f - (float)currentWave * 0.14f);
                }
            }
        }

        // 5. Update Ballistic Rifle Bullets & Swept-Segment 3D Collision at 300m
        for (auto& b : bolts) {
            if (b.isHit) continue;
            b.life += dt;
            if (b.life >= b.maxLife) {
                b.isHit = true;
                continue;
            }
            b.prevPos = b.pos;
            b.vel.y -= b.gravity * dt;
            b.pos += b.vel * dt;

            // Check impact with undead along [prevPos, pos]
            MinigameUndead* hitTarget = nullptr;
            bool hitHead = false;
            float bestT = 1e9f;
            for (auto& u : undead) {
                if (u.isDead) continue;
                float scaleR = (u.type == UnitType::ZombieTank) ? 1.35f : 1.0f;
                Vec3 headCenter = u.pos + Vec3(0.0f, 20.5f * scaleR, 0.0f);
                Vec3 bodyBase   = u.pos + Vec3(0.0f, 2.0f, 0.0f);
                Vec3 bodyTop    = u.pos + Vec3(0.0f, 18.0f * scaleR, 0.0f);
                float dHeadSq = distPointToSegmentSq(headCenter, b.prevPos, b.pos);
                float dBodySq = distPointToSegmentSq(bodyBase * 0.45f + bodyTop * 0.55f, b.prevPos, b.pos);
                float hitDist = Vec3::distance(b.startPos, u.pos);
                if (dHeadSq <= (5.4f * scaleR) * (5.4f * scaleR)) {
                    if (hitDist < bestT) {
                        bestT = hitDist;
                        hitTarget = &u;
                        hitHead = true;
                    }
                } else if (dBodySq <= (8.5f * scaleR) * (8.5f * scaleR)) {
                    if (hitDist < bestT) {
                        bestT = hitDist;
                        hitTarget = &u;
                        hitHead = false;
                    }
                }
            }

            if (hitTarget) {
                b.isHit = true;
                float dealt = hitHead ? (b.damage * getEffectiveHeadshotMult()) : b.damage;
                float distMeters = Vec3::distance(b.startPos, hitTarget->pos) / 5.0f;
                hitTarget->hp -= dealt;

                // Tungsten AP Core Ammo (Slot 4 == 6) pierces straight into 1 trailing undead behind!
                if (getArmorPierceCount() > 1) {
                    MinigameUndead* secondTarget = nullptr;
                    float bestSecondDist = 1e9f;
                    for (auto& u2 : undead) {
                        if (u2.isDead || &u2 == hitTarget) continue;
                        if (u2.pos.x <= hitTarget->pos.x) continue;
                        float d2 = Vec3::distance(hitTarget->pos, u2.pos);
                        if (d2 < 85.0f && d2 < bestSecondDist) {
                            bestSecondDist = d2;
                            secondTarget = &u2;
                        }
                    }
                    if (secondTarget) {
                        secondTarget->hp -= dealt * 0.72f;
                        if (secondTarget->hp <= 0.0f) {
                            secondTarget->isDead = true;
                            killsCount++;
                            score += 65;
                        }
                    }
                }

                FloatingText ft;
                ft.worldPos = hitTarget->pos + Vec3(0, 22.0f, 0);
                std::string mTag = hasRangefinder() ? (" [" + std::to_string((int)std::lround(distMeters)) + "m]") : "";
                ft.text = (hitHead ? "HEADSHOT! -" : "HIT! -") + std::to_string((int)dealt) + mTag;
                ft.color = hitHead ? Color4(1.0f, 0.32f, 0.25f) : Color4(1.0f, 0.92f, 0.28f);
                ft.maxLife = 1.25f;
                floatingTexts.push_back(ft);

                // Crosshair Hitmarker Feedback!
                hitmarkerTimer = 0.22f;
                hitmarkerWasHead = hitHead;
                hitmarkerWasKill = (hitTarget->hp <= 0.0f);

                if (hitTarget->hp <= 0.0f) {
                    hitTarget->isDead = true;
                    killsCount++;
                    if (hitHead) headshotsCount++;
                    int pts = hitHead ? 90 : 60;
                    score += pts;

                    FloatingText kft;
                    kft.worldPos = hitTarget->pos + Vec3(0, 34.0f, 0);
                    kft.text = hitHead ? ("300M HEADSHOT KILL! +" + std::to_string(pts)) : ("KILLED! +" + std::to_string(pts));
                    kft.color = Color4(0.35f, 1.0f, 0.48f);
                    kft.maxLife = 1.4f;
                    floatingTexts.push_back(kft);
                }

                // .50 Cal Anti-Materiel Concussion Splash
                if (b.splashRadius > 1.0f) {
                    for (auto& other : undead) {
                        if (other.isDead || &other == hitTarget) continue;
                        if (Vec3::distance(hitTarget->pos, other.pos) <= b.splashRadius) {
                            float sDmg = b.damage * 0.55f;
                            other.hp -= sDmg;
                            if (other.hp <= 0.0f) {
                                other.isDead = true;
                                killsCount++;
                                score += 60;
                            }
                        }
                    }
                }
            } else if (b.pos.y <= 0.0f) {
                b.isHit = true;
            }
        }
        bolts.erase(std::remove_if(bolts.begin(), bolts.end(), [](const SniperBolt& b) { return b.isHit; }), bolts.end());

        // 6. Update Ejected Brass Casings
        for (auto& sh : brassShells) {
            sh.life += dt;
            sh.pos += sh.vel * dt;
            sh.vel.y -= 65.0f * dt;
            if (sh.pos.y < TOWER_Y + 0.5f) {
                sh.pos.y = TOWER_Y + 0.5f;
                sh.vel.y = -sh.vel.y * 0.35f;
            }
        }
        brassShells.erase(std::remove_if(brassShells.begin(), brassShells.end(), [](const EjectedBrassShell& s) {
            return s.life >= s.maxLife;
        }), brassShells.end());

        // 7. Update Advancing Undead Horde
        int aliveCount = 0;
        for (auto& u : undead) {
            if (u.isDead) continue;
            aliveCount++;
            u.pos.x -= u.speed * dt;

            if (u.pos.x <= BARRICADE_X + 12.0f) {
                u.isDead = true;
                barricadeHp = std::max(0, barricadeHp - 1);
                screenShake = 0.8f;
                if (audio) audio->playExplosion();

                FloatingText ft;
                ft.worldPos = Vec3(BARRICADE_X, 22.0f, u.pos.z);
                ft.text = "-1 TOWER BASE BREACHED!";
                ft.color = Color4(1.0f, 0.2f, 0.2f);
                ft.maxLife = 1.6f;
                floatingTexts.push_back(ft);

                if (barricadeHp <= 0) {
                    isGameOver = true;
                    releaseMouseLock();
                }
            }
        }

        // 8. Floating Texts
        for (auto& ft : floatingTexts) {
            ft.life += dt;
            ft.worldPos.y += dt * 10.0f;
        }
        floatingTexts.erase(std::remove_if(floatingTexts.begin(), floatingTexts.end(), [](const FloatingText& ft) {
            return ft.life >= ft.maxLife;
        }), floatingTexts.end());

        // 9. Endless Wave Progression (Runs infinitely until defeat, no coin rewards)
        if (!isGameOver && waveEnemiesRemainingToSpawn == 0 && aliveCount == 0 && !undead.empty()) {
            waveTimer += dt;
            if (waveTimer >= 2.2f) {
                if (currentWave == 3 && upgrades && !upgrades->isWarDrummerUnlocked) {
                    upgrades->isWarDrummerUnlocked = true;
                    upgrades->saveGame();
                    FloatingText ft;
                    ft.worldPos = Vec3(0.0f, 40.0f, 0.0f);
                    ft.text = "WAR DRUMMER UNLOCKED! ENDLESS WAVE 4!";
                    ft.color = Color4(0.35f, 1.0f, 0.55f);
                    ft.maxLife = 2.6f;
                    floatingTexts.push_back(ft);
                }
                spawnWave(currentWave + 1);
            }
        }
    }

    void shootBolt(int mouseX, int mouseY, int screenW, int screenH, SoundSynthesizer* audio) {
        if (isLoadoutPhase || isWon || isGameOver) return;
        if (!isAimMouseLocked()) {
            hoverMouseX = mouseX;
            hoverMouseY = mouseY;
        }
        if (isReloading || boltCycleTimer > 0.0f) return;

        if (magAmmo <= 0) {
            startReload(audio);
            return;
        }

        const SniperWeaponSpec& wp = GetWeaponSpec(selectedWeaponIdx);
        magAmmo--;
        boltCycleTimer = getEffectiveCycleTime();
        muzzleFlashTimer = 0.13f;
        if (audio) audio->playExplosion();

        // Determine exact shot ray from Camera via gluUnProject (center when RMB-locked, else cursor!)
        float shootSX = isAimMouseLocked() ? ((float)screenW * 0.5f) : (float)mouseX;
        float shootSY = isAimMouseLocked() ? ((float)screenH * 0.5f) : (float)mouseY;
        Vec3 rayNear, rayFar;
        Vec3 shotOrigin = Vec3(playerPos.x + 4.0f, playerPos.y + 22.0f, playerPos.z);
        Vec3 shotDir;
        if (unprojectScreenPoint(shootSX, shootSY, 0.0f, rayNear) &&
            unprojectScreenPoint(shootSX, shootSY, 1.0f, rayFar)) {
            shotOrigin = rayNear;
            shotDir = (rayFar - rayNear).normalized();
        } else {
            float yawR = (aimYawDeg + recoilYaw + swayOffsetYaw) * 3.14159265f / 180.0f;
            float pitR = (aimPitchDeg + recoilPitch + swayOffsetPitch) * 3.14159265f / 180.0f;
            shotDir = Vec3(std::cos(pitR) * std::cos(yawR), std::sin(pitR), std::cos(pitR) * std::sin(yawR)).normalized();
        }

        // Movement Inaccuracy + ADS Tightening
        float errTotal = getTotalInaccuracy();
        float spreadRad = 0.0001f;
        if (wp.fClass == FirearmClass::SR) {
            // Snipers: 100% pinpoint when stationary & scoped; severe inaccuracy if hip-firing or moving!
            if (errTotal > 0.14f) spreadRad += errTotal * 0.038f * getSwayMultiplier();
            if (!isScopeZoomed && scopeBlend < 0.4f) spreadRad += 0.022f; // Hipfire / quick-unscoped spread
        } else {
            // AR & DMR: ADS halves first-bullet & recoil spread!
            float adsTighten = isScopeZoomed ? 0.42f : 1.0f;
            spreadRad += errTotal * 0.018f * getSwayMultiplier() * adsTighten;
        }
        if (spreadRad > 0.0008f) {
            float s1 = ((rand() % 2001) - 1000) * 0.001f * spreadRad;
            float s2 = ((rand() % 2001) - 1000) * 0.001f * spreadRad;
            shotDir = (shotDir + Vec3(0.0f, s1, s2)).normalized();
        }

        SniperBolt sb;
        sb.startPos = shotOrigin + shotDir * 8.0f;
        sb.prevPos = sb.startPos;
        sb.pos = sb.startPos;
        sb.vel = shotDir * getEffectiveMuzzleVel();
        sb.gravity = hasRangefinder() ? 6.5f : 14.0f;
        sb.damage = getEffectiveDamage();
        sb.splashRadius = wp.splashRadius;
        sb.life = 0.0f;
        sb.maxLife = 1.6f;
        sb.isHit = false;
        bolts.push_back(sb);

        // Consecutive shot recoil bloom + Bolt-Action Auto-Unscope!
        recoilBloom = std::min(1.25f, recoilBloom + (wp.isFullAuto ? 0.16f : 0.45f));
        if (!wp.isSemiAuto && isScopeZoomed && autoUnscopeAfterShot) {
            isScopeZoomed = false;
            pendingRescopeAfterBolt = true;
        }

        // Apply Realistic Gun Recoil Impulse (Tighter during ADS for ARs)
        float adsRecoilMult = (wp.fClass == FirearmClass::AR && isScopeZoomed) ? 0.80f : 1.0f;
        float rScale = getRecoilMultiplier() * adsRecoilMult * (isMovingWASD ? 1.22f : 1.0f);
        float kickP = wp.kickPitch * rScale;
        float randYawSign = ((rand() % 100) < 68) ? 1.0f : -0.65f; // Natural upward-right bolt kick bias
        float kickY = wp.kickYaw * rScale * randYawSign * (0.55f + (rand() % 60) * 0.01f);

        recoilVelPitch += kickP * 14.5f;
        recoilVelYaw   += kickY * 12.0f;
        // Permanent partial muzzle climb that player actively compensates with mouse pull-down!
        aimPitchDeg = std::clamp(aimPitchDeg + kickP * 0.34f, -36.0f, 18.0f);
        aimYawDeg   = std::clamp(aimYawDeg   + kickY * 0.25f, -48.0f, 48.0f);
        screenShake = std::clamp(0.18f + kickP * 0.055f, 0.20f, 0.65f);

        // Eject spinning brass casing onto the tower platform
        EjectedBrassShell shell;
        shell.pos = playerPos + Vec3(3.0f, 20.0f, 3.0f);
        shell.vel = Vec3(-6.0f + (rand() % 10), 20.0f + (rand() % 10), 18.0f + (rand() % 12));
        brassShells.push_back(shell);
    }

    // Shared 3D Firearm + 8 Optics + 30 Attachments + Dynamic Mag Geometry Renderer
    // Used by BOTH the 3D Armory Showcase Turntable AND First-Person Watchtower Viewmodel!
    void drawConfiguredRifle3D(bool isShowcase = false) {
        const SniperWeaponSpec& wp = GetWeaponSpec(selectedWeaponIdx);
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        int muzVar = GetAttachmentSpec(0, equippedAtt[0]).visualVariant;
        int undVar = GetAttachmentSpec(1, equippedAtt[1]).visualVariant;
        int barVar = GetAttachmentSpec(2, equippedAtt[2]).visualVariant;
        int stkVar = GetAttachmentSpec(3, equippedAtt[3]).visualVariant;
        int tacVar = GetAttachmentSpec(4, equippedAtt[4]).visualVariant;

        float bodyW = (selectedWeaponIdx >= 27) ? 0.64f : (wp.fClass == FirearmClass::AR ? 0.44f : 0.52f);
        float recLen = wp.isBullpup ? 3.2f : 2.8f;

        // 1. Stock / Chassis Rear Section (Buffer Tube, Rubber Buttpad, Thumbhole/Folding Stock & Cheek Riser)
        glPushMatrix();
        if (wp.isBullpup) {
            glTranslatef(0.0f, 0.08f, 0.6f);
            Renderer3D::drawBox(bodyW, 0.68f, 2.5f, wp.woodCol);
            glTranslatef(0.0f, -0.04f, 1.28f);
            Renderer3D::drawBox(bodyW * 0.92f, 0.72f, 0.14f, Color4(0.10f, 0.11f, 0.13f)); // Rubber buttpad
        } else if (wp.isWoodStock) {
            // Classic walnut / thumbhole skeleton stock with rubber buttpad
            glTranslatef(0.0f, 0.08f, 0.85f);
            Renderer3D::drawBox(bodyW * 0.84f, 0.44f, 2.2f, wp.woodCol);
            glPushMatrix();
            glTranslatef(0.0f, -0.16f, 0.45f);
            Renderer3D::drawBox(bodyW * 0.72f, 0.24f, 1.55f, wp.woodCol); // Lower strut
            glPopMatrix();
            glTranslatef(0.0f, -0.06f, 1.08f);
            Renderer3D::drawBox(bodyW * 0.82f, 0.68f, 0.35f, wp.woodCol);
            glTranslatef(0.0f, 0.0f, 0.20f);
            Renderer3D::drawBox(bodyW * 0.80f, 0.70f, 0.10f, Color4(0.10f, 0.10f, 0.12f)); // Buttpad
        } else {
            // Buffer tube / Folding Hinge + Tactical Stock + Buttpad
            glPushMatrix();
            glTranslatef(0.0f, 0.16f, 1.05f);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::drawCylinder(0.16f, 0.16f, 1.35f, 10, wp.metalCol); // Aluminum Buffer Tube
            glPopMatrix();

            glTranslatef(0.0f, 0.02f, 1.55f);
            if (stkVar >= 4 || wp.isThumbholeStock) {
                // Skeletal Folding / Heavy Tactical Thumbhole Chassis with Upper & Lower Struts
                Renderer3D::drawBox(bodyW * 0.56f, 0.18f, 1.78f, wp.isThumbholeStock ? wp.woodCol : wp.metalCol);
                glPushMatrix();
                glTranslatef(0.0f, -0.28f, 0.10f);
                Renderer3D::drawBox(bodyW * 0.48f, 0.15f, 1.58f, wp.woodCol);
                glPopMatrix();
                glTranslatef(0.0f, -0.10f, 0.88f);
                Renderer3D::drawBox(bodyW * 0.84f, 0.72f, 0.24f, wp.isThumbholeStock ? wp.woodCol : wp.metalCol);
                glTranslatef(0.0f, 0.0f, 0.14f);
                Renderer3D::drawBox(bodyW * 0.82f, 0.74f, 0.10f, Color4(0.10f, 0.11f, 0.13f));
            } else {
                float stkH = (stkVar >= 2) ? 0.58f : 0.48f;
                Renderer3D::drawBox(bodyW * 0.82f, stkH, 1.78f, wp.woodCol);
                glTranslatef(0.0f, -0.02f, 0.92f);
                Renderer3D::drawBox(bodyW * 0.80f, stkH + 0.08f, 0.12f, Color4(0.10f, 0.11f, 0.13f)); // Ribbed buttpad
            }
        }
        glPopMatrix();

        // Adjustable Cheek Riser (Slot 3 Stock Variants)
        if (stkVar >= 2) {
            glPushMatrix();
            glTranslatef(0.0f, 0.36f, 1.38f);
            Renderer3D::drawBox(0.42f, (stkVar >= 4 ? 0.28f : 0.20f), 1.05f, Color4(0.13f, 0.14f, 0.16f));
            glPopMatrix();
        }

        // Upper & Lower Receiver + Beveled Magwell + Ejection Port + Trigger Guard + Pistol Grip
        glPushMatrix();
        glTranslatef(0.0f, 0.22f, -0.45f);
        Renderer3D::drawBox(bodyW + 0.04f, 0.30f, recLen, wp.metalCol); // Upper Receiver
        // Lower Receiver & Flared Magwell
        glPushMatrix();
        glTranslatef(0.0f, -0.22f, 0.12f);
        Renderer3D::drawBox(bodyW + 0.02f, 0.22f, recLen * 0.78f, wp.woodCol);
        glTranslatef(0.0f, -0.14f, wp.isBullpup ? 1.0f : -0.58f);
        Renderer3D::drawBox(bodyW + 0.08f, 0.14f, 0.82f, Color4(0.16f, 0.17f, 0.20f)); // Flared Magwell Collar
        glPopMatrix();

        // Fire Selector Switch on Left Receiver + Side Charging Handle / Bolt Carrier
        float bcSlide = (muzzleFlashTimer > 0.0f) ? (muzzleFlashTimer / 0.13f) * 0.55f : 0.0f;
        glPushMatrix();
        glTranslatef(-bodyW * 0.54f, -0.10f, 0.45f);
        Renderer3D::drawBox(0.05f, 0.10f, 0.22f, Color4(0.75f, 0.65f, 0.25f)); // Fire selector
        glPopMatrix();
        // Ejection Port Window & Exposed Brass/Steel Bolt Carrier on Right Receiver (+X)
        glPushMatrix();
        glTranslatef(bodyW * 0.51f, 0.04f, -0.25f + bcSlide);
        Renderer3D::drawBox(0.06f, 0.16f, 0.72f, Color4(0.78f, 0.66f, 0.28f)); // Titanium Nitride Gold/Steel Carrier
        glPopMatrix();

        // Trigger Guard & Curved Trigger Blade
        glPushMatrix();
        glTranslatef(0.0f, -0.36f, wp.isBullpup ? -0.82f : 0.18f);
        Renderer3D::drawBox(0.18f, 0.04f, 0.46f, Color4(0.14f, 0.15f, 0.18f));
        glTranslatef(0.0f, 0.10f, -0.02f);
        glRotatef(-20.0f, 1, 0, 0);
        Renderer3D::drawBox(0.06f, 0.16f, 0.06f, Color4(0.72f, 0.75f, 0.82f)); // Trigger blade
        glPopMatrix();

        // Ergonomic Pistol Grip + First-Person Right Tactical Gloved Hand
        glPushMatrix();
        glTranslatef(0.0f, -0.45f, wp.isBullpup ? -0.35f : 0.68f);
        glRotatef(20.0f, 1, 0, 0);
        Renderer3D::drawBox(0.27f, 0.68f, 0.34f, Color4(0.13f, 0.14f, 0.17f));
        if (!isShowcase) {
            // Right gloved palm & wrist holding grip
            glTranslatef(0.08f, -0.06f, 0.08f);
            Renderer3D::drawBox(0.36f, 0.38f, 0.44f, Color4(0.18f, 0.20f, 0.22f)); // Tactical black glove
            glTranslatef(0.14f, -0.22f, 0.35f);
            glRotatef(-18.0f, 1, 0, 0);
            Renderer3D::drawBox(0.34f, 0.32f, 0.90f, Color4(0.22f, 0.28f, 0.22f)); // Camo/OD sleeve cuff
        }
        glPopMatrix();

        // M-LOK / Quad-Rail Ventilated Handguard + Exposed Stainless Gas Tube + Gas Block
        glPushMatrix();
        glTranslatef(0.0f, 0.02f, -1.72f);
        Renderer3D::drawBox(bodyW * 0.88f, 0.38f, 2.08f, (wp.fClass == FirearmClass::AR) ? wp.woodCol : wp.metalCol);
        // Bottom & Side Picatinny/M-LOK Rail Strips
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(side * (bodyW * 0.47f), 0.0f, 0.0f);
            Renderer3D::drawBox(0.05f, 0.14f, 1.85f, Color4(0.12f, 0.13f, 0.16f));
            glPopMatrix();
        }
        // Upper Gas Block & Stainless Gas Tube
        glTranslatef(0.0f, 0.18f, -0.45f);
        Renderer3D::drawBox(0.18f, 0.18f, 0.26f, Color4(0.22f, 0.24f, 0.28f)); // Gas block
        glPopMatrix();
        glPopMatrix();

        // 2. Signature Details (Energy Trim / Carry Handle / Twin Over-Under Barrels) & Fluted Barrel
        if (wp.isEnergyTrim) {
            // Glowing Signature Accent Strips (Crimson / Cryo / Resonance / Sovereign Gold)
            for (int side = -1; side <= 1; side += 2) {
                glPushMatrix();
                glTranslatef(side * (bodyW * 0.53f), 0.24f, -0.70f);
                Renderer3D::setEmissive(wp.trimCol, 0.95f);
                Renderer3D::drawBox(0.035f, 0.055f, 2.25f, wp.trimCol);
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        }
        if (wp.hasCarryHandle) {
            // Tactical Carry Handle / Arch Rail (Bullpup / Commando / Heavy Long-Range SR)
            glPushMatrix();
            glTranslatef(0.0f, 0.44f, -0.55f);
            Renderer3D::drawBox(0.16f, 0.09f, 1.45f, wp.metalCol);
            glPushMatrix();
            glTranslatef(0.0f, -0.07f, 0.55f);
            Renderer3D::drawBox(0.16f, 0.14f, 0.18f, wp.metalCol);
            glTranslatef(0.0f, 0.0f, -1.10f);
            Renderer3D::drawBox(0.16f, 0.14f, 0.18f, wp.metalCol);
            glPopMatrix();
            glPopMatrix();
        }

        float bLen = 3.7f * wp.barrelLenScale + barVar * 0.28f;
        float bRad = (barVar >= 3 || selectedWeaponIdx >= 27) ? 0.16f : 0.12f;
        if (wp.isIntegralSupp) bRad = 0.24f;
        glPushMatrix();
        glTranslatef(0.0f, wp.isDualBarrel ? 0.31f : 0.26f, -1.75f - bLen * 0.5f);
        glRotatef(90.0f, 1, 0, 0);
        Color4 barCol = wp.isIntegralSupp ? Color4(0.16f, 0.17f, 0.19f)
                      : (barVar == 2 ? Color4(0.70f, 0.72f, 0.76f) : Color4(0.24f, 0.26f, 0.30f));
        Renderer3D::drawCylinder(bRad, bRad * (wp.isIntegralSupp ? 1.0f : 0.90f), bLen, 12, barCol);
        glPopMatrix();

        if (wp.isDualBarrel) {
            // Over-Under Second Lower Barrel (Duelist Twin-Bore Double-Shot!)
            glPushMatrix();
            glTranslatef(0.0f, 0.07f, -1.75f - bLen * 0.46f);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::drawCylinder(bRad * 0.95f, bRad * 0.88f, bLen * 0.92f, 12, Color4(0.20f, 0.22f, 0.26f));
            glPopMatrix();
        }

        // Muzzle Attachment (Slot 0: Flash Hider / Suppressor / Tank Brake / Arrowhead Brake)
        if (muzVar > 0 && !wp.isIntegralSupp) {
            glPushMatrix();
            glTranslatef(0.0f, 0.26f, -1.78f - bLen);
            if (muzVar == 2) {
                // Cylindrical Tactical Suppressor
                glTranslatef(0.0f, 0.0f, -0.45f);
                glRotatef(90.0f, 1, 0, 0);
                Renderer3D::drawCylinder(0.22f, 0.22f, 1.35f, 12, Color4(0.16f, 0.17f, 0.20f));
            } else if (muzVar >= 4) {
                // Heavy Slotted / Arrowhead .50 Muzzle Brake
                Renderer3D::drawBox(muzVar == 5 ? 0.52f : 0.42f, 0.30f, 0.68f, Color4(0.30f, 0.33f, 0.38f));
            } else {
                // Flash Hider / Pro-Comp Brake
                glRotatef(90.0f, 1, 0, 0);
                Renderer3D::drawCylinder(0.17f, 0.15f, 0.48f, 8, Color4(0.32f, 0.35f, 0.40f));
            }
            glPopMatrix();
        }

        // Rail Laser / Rangefinder Box (Slot 4: IR Tactical Laser or Ballistic LRF Module)
        if (tacVar == 1 || tacVar == 2) {
            glPushMatrix();
            glTranslatef(-bodyW * 0.55f - 0.06f, 0.25f, -2.25f);
            Renderer3D::drawBox(0.18f, 0.20f, 0.68f, tacVar == 2 ? Color4(0.55f, 0.48f, 0.32f) : Color4(0.16f, 0.28f, 0.18f));
            if (isShowcase || hasVisibleLaser()) {
                Renderer3D::setEmissive(Color4(0.18f, 1.0f, 0.35f), 0.9f);
                glTranslatef(0.0f, 0.0f, -1.6f);
                Renderer3D::drawBox(0.03f, 0.03f, 2.8f, Color4(0.20f, 1.0f, 0.40f));
                Renderer3D::clearEmissive();
            }
            glPopMatrix();
        }

        // Underbarrel Grip / Bipod (Slot 1: Angled / Vertical / Extended Bipod Legs)
        if (undVar > 0) {
            glPushMatrix();
            glTranslatef(0.0f, -0.08f, -2.35f);
            if (undVar == 1) {
                // Angled Foregrip
                glRotatef(-42.0f, 1, 0, 0);
                Renderer3D::drawBox(0.22f, 0.24f, 0.62f, Color4(0.15f, 0.16f, 0.18f));
            } else if (undVar == 2) {
                // Vertical Grip
                glTranslatef(0.0f, -0.25f, 0.0f);
                Renderer3D::drawCylinder(0.11f, 0.09f, 0.64f, 8, Color4(0.15f, 0.16f, 0.18f));
            } else {
                // Precision Bipod (2 Deployed Stabilizer Legs!)
                for (int leg = -1; leg <= 1; leg += 2) {
                    glPushMatrix();
                    glTranslatef(leg * 0.26f, -0.34f, -0.15f);
                    glRotatef(leg * 22.0f, 0, 0, 1);
                    Renderer3D::drawCylinder(0.06f, 0.05f, 0.78f, 8, Color4(0.24f, 0.26f, 0.30f));
                    glPopMatrix();
                }
            }
            glPopMatrix();
        }

        // 3. True Tactical Optic Architecture + Picatinny Top Rail + Rings + Turrets + Coated Lenses
        // Top Picatinny Rail Strip
        glPushMatrix();
        glTranslatef(0.0f, 0.45f, -0.70f);
        Renderer3D::drawBox(bodyW * 0.62f, 0.08f, 2.35f, Color4(0.14f, 0.15f, 0.18f));
        for (float rz = -1.65f; rz <= 0.25f; rz += 0.24f) {
            glPushMatrix();
            glTranslatef(0.0f, 0.045f, rz);
            Renderer3D::drawBox(bodyW * 0.66f, 0.03f, 0.10f, Color4(0.24f, 0.26f, 0.30f));
            glPopMatrix();
        }
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.72f, -0.55f);
        if (sc.style == 0) {
            // Iron Sights: Rear Peep Aperture + Protective Ears & Front Tritium Post
            glTranslatef(0.0f, -0.14f, 0.65f);
            Renderer3D::drawBox(0.30f, 0.16f, 0.26f, Color4(0.18f, 0.20f, 0.24f));
            Renderer3D::drawBox(0.07f, 0.26f, 0.20f, Color4(0.22f, 0.24f, 0.28f)); // Aperture ear
            glPushMatrix();
            glTranslatef(0.12f, 0.06f, 0.0f);
            Renderer3D::drawBox(0.05f, 0.22f, 0.20f, Color4(0.22f, 0.24f, 0.28f));
            glTranslatef(-0.24f, 0.0f, 0.0f);
            Renderer3D::drawBox(0.05f, 0.22f, 0.20f, Color4(0.22f, 0.24f, 0.28f));
            glPopMatrix();

            // Front Sight Tower & Glowing Tritium Bead
            glTranslatef(0.0f, 0.0f, -2.55f);
            Renderer3D::drawBox(0.18f, 0.14f, 0.22f, Color4(0.18f, 0.20f, 0.24f));
            for (int side = -1; side <= 1; side += 2) {
                glPushMatrix();
                glTranslatef(side * 0.09f, 0.12f, 0.0f);
                Renderer3D::drawBox(0.04f, 0.20f, 0.14f, Color4(0.22f, 0.24f, 0.28f));
                glPopMatrix();
            }
            Renderer3D::setEmissive(Color4(0.25f, 1.0f, 0.45f), 1.0f);
            glTranslatef(0.0f, 0.14f, 0.0f);
            Renderer3D::drawBox(0.045f, 0.14f, 0.05f, Color4(0.28f, 1.0f, 0.48f));
            Renderer3D::clearEmissive();
        } else if (sc.style == 1) {
            // Holographic / Micro Reflex Optic: QD Base + Window Hood + Tinted Glass + Red Reticle
            glPushMatrix();
            glTranslatef(0.0f, -0.18f, 0.0f);
            Renderer3D::drawBox(0.36f, 0.12f, 0.72f, Color4(0.16f, 0.18f, 0.22f)); // QD Clamp Base
            glPopMatrix();

            // Protective U-Shroud Aluminum Hood (Bottom Deck + Top Roof + Left & Right side walls!)
            glPushMatrix();
            glTranslatef(0.0f, -0.11f, 0.0f);
            Renderer3D::drawBox(0.42f, 0.05f, 0.76f, Color4(0.16f, 0.18f, 0.22f)); // Hood floor deck
            glPopMatrix();
            glPushMatrix();
            glTranslatef(0.0f, 0.16f, 0.0f);
            Renderer3D::drawBox(0.42f, 0.06f, 0.76f, Color4(0.18f, 0.20f, 0.24f)); // Hood roof
            glPopMatrix();
            for (int side = -1; side <= 1; side += 2) {
                glPushMatrix();
                glTranslatef(side * 0.19f, 0.02f, 0.0f);
                Renderer3D::drawBox(0.055f, 0.30f, 0.76f, Color4(0.18f, 0.20f, 0.24f)); // Hood side walls
                glPopMatrix();
            }
            // Tinted Reflex Glass Pane + Floating Red Holographic Emitter Dot
            Renderer3D::drawBox(0.32f, 0.24f, 0.04f, Color4(0.12f, 0.45f, 0.58f, 0.45f));
            Renderer3D::setEmissive(Color4(1.0f, 0.18f, 0.18f), 1.0f);
            Renderer3D::drawSphere(0.045f, 6, 6, Color4(1.0f, 0.20f, 0.20f));
            Renderer3D::clearEmissive();
        } else {
            // Precision Scopes (Prism 4x, LPVO 1-6x, Marksman 8x, Long-Range 12x, Ballistic Range-X 16x)
            float tubeLen   = (sc.style == 4) ? 1.55f : ((sc.style == 3) ? 1.35f : 0.95f);
            float tubeRad   = (sc.style == 4) ? 0.145f : ((sc.style == 3) ? 0.135f : 0.125f);
            float ocularLen = (sc.style == 4) ? 0.62f : 0.52f;
            float ocularRad = tubeRad * 1.48f;
            float objLen    = (sc.style == 4) ? 1.05f : ((sc.style == 3) ? 0.85f : 0.58f);
            float objRad    = (sc.style == 4) ? tubeRad * 1.92f : ((sc.style == 3) ? tubeRad * 1.72f : tubeRad * 1.45f);
            Color4 scBody   = (selectedScopeIdx == 4) ? Color4(0.56f, 0.36f, 0.16f) : Color4(0.14f, 0.16f, 0.20f);
            Color4 ringCol  = Color4(0.24f, 0.26f, 0.31f);

            // A. Dual Scope Rings & Cantilever Mount Connecting Tube Down to Picatinny Rail
            for (int r = -1; r <= 1; r += 2) {
                float rz = r * (tubeLen * 0.32f);
                glPushMatrix();
                glTranslatef(0.0f, 0.0f, rz);
                Renderer3D::drawTorus(tubeRad + 0.035f, 0.042f, 6, 12, ringCol);
                glTranslatef(0.0f, -tubeRad - 0.12f, 0.0f);
                Renderer3D::drawBox(0.26f, 0.22f, 0.22f, Color4(0.16f, 0.18f, 0.21f)); // Ring saddle mount
                glPopMatrix();
            }

            // B. 30mm Central Main Tube (horizontal along -Z)
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, tubeLen * 0.5f);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::drawCylinder(tubeRad, tubeRad, tubeLen, 12, scBody);
            glPopMatrix();

            // C. Rear Ocular Bell + Knurled Magnification Throw-Lever + Eyepiece Lens
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, tubeLen * 0.5f + ocularLen);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::drawCylinder(ocularRad, tubeRad, ocularLen, 12, scBody);
            // Magnification Throw Lever sticking up-left
            glRotatef(-90.0f, 1, 0, 0);
            glTranslatef(-ocularRad * 0.55f, ocularRad * 0.72f, -ocularLen * 0.65f);
            Renderer3D::drawBox(0.06f, 0.14f, 0.08f, Color4(0.86f, 0.70f, 0.24f));
            glPopMatrix();
            // Rear Emerald Coated Eyepiece Glass
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, tubeLen * 0.5f + ocularLen);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::setCrystalMaterial(110.0f);
            Renderer3D::drawCylinder(ocularRad * 0.80f, ocularRad * 0.80f, 0.03f, 12, Color4(0.14f, 0.68f, 0.78f, 0.90f));
            Renderer3D::resetMaterial();
            glPopMatrix();

            // D. Front Objective Bell + Sunshade + Front Sapphire Lens
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, -tubeLen * 0.5f);
            glRotatef(90.0f, 1, 0, 0);
            Renderer3D::drawCylinder(tubeRad, objRad, objLen, 14, scBody);
            // Front Objective Glass Lens recessed inside sunshade lip
            glTranslatef(0.0f, objLen - 0.08f, 0.0f);
            Renderer3D::setCrystalMaterial(120.0f);
            Renderer3D::drawCylinder(objRad * 0.84f, objRad * 0.84f, 0.03f, 14, Color4(0.18f, 0.76f, 0.92f, 0.92f));
            Renderer3D::resetMaterial();
            glPopMatrix();

            // E. Triple Tactical Turrets: Elevation (Top), Windage (Right), Parallax + LED (Left)
            glPushMatrix();
            // Top Elevation Turret
            glPushMatrix();
            glTranslatef(0.0f, tubeRad + 0.09f, 0.0f);
            Renderer3D::drawCylinder(0.105f, 0.115f, 0.16f, 10, ringCol);
            Renderer3D::drawTorus(0.115f, 0.015f, 4, 10, Color4(0.92f, 0.76f, 0.24f));
            glPopMatrix();
            // Right Windage Turret
            glPushMatrix();
            glTranslatef(tubeRad + 0.08f, 0.0f, 0.0f);
            glRotatef(-90.0f, 0, 0, 1);
            Renderer3D::drawCylinder(0.095f, 0.105f, 0.14f, 10, ringCol);
            glPopMatrix();
            // Left Parallax / Illumination Turret with Amber Glow Ring
            glPushMatrix();
            glTranslatef(-tubeRad - 0.08f, 0.0f, 0.0f);
            glRotatef(90.0f, 0, 0, 1);
            Renderer3D::drawCylinder(0.095f, 0.105f, 0.14f, 10, ringCol);
            Renderer3D::setEmissive(Color4(1.0f, 0.35f, 0.20f), 0.75f);
            Renderer3D::drawCylinder(0.06f, 0.06f, 0.16f, 8, Color4(1.0f, 0.30f, 0.18f));
            Renderer3D::clearEmissive();
            glPopMatrix();
            glPopMatrix();

            if (selectedScopeIdx == 3) {
                // Prism Optic glowing red tritium fiber optic strip on top of housing!
                glPushMatrix();
                glTranslatef(0.0f, objRad + 0.03f, -0.15f);
                Renderer3D::setEmissive(Color4(1.0f, 0.25f, 0.15f), 0.95f);
                Renderer3D::drawBox(0.065f, 0.055f, 0.72f, Color4(1.0f, 0.28f, 0.18f));
                Renderer3D::clearEmissive();
                glPopMatrix();
            }
        }
        glPopMatrix();

        // 4. Detachable Custom-Capacity Magazine w/ Visible Brass Rounds & Tactical Hand/Bolt Animation!
        float magOffZ = wp.isBullpup ? 1.05f : -0.92f;
        float magOffY = -0.45f;
        float magOffX = 0.0f;
        float magRotX = wp.isCurvedMag ? -16.0f : 0.0f;
        float magScaleH = std::clamp(0.70f + (float)getEffectiveMagCapacity() * 0.015f, 0.70f, 1.55f);
        bool magShowBullets = isShowcase;

        // Left Support Hand Position (normally holds handguard/foregrip, reaches to swap mag / rack bolt during reload!)
        float lHandX = -0.22f, lHandY = -0.22f, lHandZ = -2.20f;
        if (!isShowcase && isReloading) {
            if (isTacticalReload) {
                // Fast Tactical Reload (1.65s: retains mag -> grabs full brass mag -> seats firmly)
                if (reloadStage == 1) {
                    float u = std::clamp(reloadTimer / 0.50f, 0.0f, 1.0f);
                    magOffY = -0.45f - u * 1.45f;
                    magOffX = -0.45f * u;
                    lHandX = magOffX - 0.16f; lHandY = magOffY - 0.15f; lHandZ = magOffZ;
                } else if (reloadStage == 2) {
                    float u = std::clamp((reloadTimer - 0.50f) / 0.65f, 0.0f, 1.0f);
                    magOffX = -0.85f * (1.0f - u);
                    magOffY = -1.75f + u * 0.95f;
                    magShowBullets = true;
                    lHandX = magOffX - 0.16f; lHandY = magOffY - 0.15f; lHandZ = magOffZ;
                } else {
                    float u = std::clamp((reloadTimer - 1.15f) / 0.50f, 0.0f, 1.0f);
                    magOffY = -0.80f + u * 0.35f;
                    magShowBullets = true;
                    lHandX = -0.16f; lHandY = magOffY - 0.18f; lHandZ = magOffZ;
                }
            } else {
                // Full Empty Reload (2.40s: drop empty mag -> seat fresh mag -> RACK CHARGING HANDLE!)
                if (reloadStage == 1) {
                    float u = std::clamp(reloadTimer / 0.55f, 0.0f, 1.0f);
                    magOffY = -0.45f - u * 2.4f;
                    magRotX += u * 22.0f;
                    lHandX = -0.20f; lHandY = magOffY * 0.45f; lHandZ = magOffZ;
                } else if (reloadStage == 2) {
                    float u = std::clamp((reloadTimer - 0.55f) / 0.70f, 0.0f, 1.0f);
                    magOffX = -1.15f * (1.0f - u);
                    magOffY = -2.05f + u * 1.05f;
                    magShowBullets = true;
                    lHandX = magOffX - 0.16f; lHandY = magOffY - 0.15f; lHandZ = magOffZ;
                } else if (reloadStage == 3) {
                    float u = std::clamp((reloadTimer - 1.25f) / 0.60f, 0.0f, 1.0f);
                    magOffY = -1.00f + u * 0.55f;
                    magShowBullets = true;
                    lHandX = -0.16f; lHandY = magOffY - 0.18f; lHandZ = magOffZ;
                } else {
                    // Stage 4: Left gloved hand reaches up & back to rack the charging handle / bolt release!
                    float u = std::clamp((reloadTimer - 1.85f) / 0.55f, 0.0f, 1.0f);
                    float pull = std::sin(u * 3.14159f);
                    lHandX = 0.25f - 0.35f * (1.0f - pull);
                    lHandY = 0.36f;
                    lHandZ = -0.25f + pull * 0.85f;
                }
            }
        }

        glPushMatrix();
        glTranslatef(magOffX, magOffY, magOffZ);
        if (std::abs(magRotX) > 0.1f) glRotatef(magRotX, 1, 0, 0);
        Color4 magCol = (!isShowcase && isReloading && reloadStage >= 2)
            ? Color4(0.88f, 0.72f, 0.22f)
            : (wp.isCurvedMag ? Color4(0.55f, 0.26f, 0.12f) : Color4(0.17f, 0.19f, 0.23f));
        Renderer3D::drawBox(0.34f, 0.85f * magScaleH, 0.68f, magCol);
        // Polymer Baseplate at bottom of magazine
        glPushMatrix();
        glTranslatef(0.0f, -0.44f * magScaleH, 0.0f);
        Renderer3D::drawBox(0.38f, 0.10f, 0.74f, Color4(0.10f, 0.11f, 0.14f));
        glPopMatrix();
        // Visible Top Brass Cartridges & Copper Bullets during Showcase & Tactical/Empty Reload!
        if (magShowBullets && (magAmmo > 0 || reloadStage >= 2 || isShowcase)) {
            for (int r = 0; r < 2; ++r) {
                glPushMatrix();
                glTranslatef((r == 0 ? -0.07f : 0.07f), 0.44f * magScaleH, -0.06f);
                Renderer3D::setGoldMaterial();
                Renderer3D::drawBox(0.09f, 0.11f, 0.42f, Color4(0.96f, 0.78f, 0.24f)); // Brass case
                glTranslatef(0.0f, 0.01f, -0.26f);
                Renderer3D::drawBox(0.06f, 0.07f, 0.16f, Color4(0.82f, 0.44f, 0.20f)); // Copper FMJ tip
                Renderer3D::resetMaterial();
                glPopMatrix();
            }
        }
        glPopMatrix();

        // Articulated First-Person Left Tactical Gloved Hand & Arm
        if (!isShowcase) {
            glPushMatrix();
            glTranslatef(lHandX, lHandY, lHandZ);
            Renderer3D::drawBox(0.36f, 0.34f, 0.46f, Color4(0.18f, 0.20f, 0.22f)); // Left tactical glove
            glTranslatef(-0.22f, -0.24f, 0.36f);
            glRotatef(22.0f, 1, 0, 0);
            glRotatef(-18.0f, 0, 1, 0);
            Renderer3D::drawBox(0.32f, 0.30f, 0.92f, Color4(0.22f, 0.28f, 0.22f)); // Left sleeve
            glPopMatrix();
        }

        // 5. Animated Bolt Handle & Top/Side Charging Handle
        float boltPullZ = 0.0f, boltLiftAngle = 0.0f;
        if (!isShowcase) {
            if (boltCycleTimer > 0.0f && !wp.isSemiAuto) {
                float p = 1.0f - (boltCycleTimer / std::max(0.05f, getEffectiveCycleTime()));
                boltPullZ = std::sin(p * 3.14159f) * 0.78f;
                boltLiftAngle = std::sin(p * 3.14159f) * 58.0f;
            } else if (isReloading && !isTacticalReload && reloadStage == 4) {
                float u = std::clamp((reloadTimer - 1.85f) / 0.55f, 0.0f, 1.0f);
                boltPullZ = std::sin(u * 3.14159f) * 0.85f;
                boltLiftAngle = std::sin(u * 3.14159f) * 62.0f;
            }
        }
        glPushMatrix();
        glTranslatef(0.30f, 0.30f, -0.25f + boltPullZ);
        glRotatef(boltLiftAngle, 0, 0, 1);
        Renderer3D::drawBox(0.46f, 0.12f, 0.14f, Color4(0.84f, 0.87f, 0.92f));
        glTranslatef(0.24f, 0.0f, 0.0f);
        Renderer3D::drawSphere(0.10f, 8, 8, Color4(0.22f, 0.24f, 0.28f)); // Tactical bolt knob
        glPopMatrix();

        // 6. Muzzle Flash in First Person
        if (!isShowcase && muzzleFlashTimer > 0.0f) {
            glPushMatrix();
            glTranslatef(0.0f, 0.26f, -1.95f - bLen);
            Renderer3D::setEmissive(Color4(1.0f, 0.85f, 0.25f), 1.0f);
            Renderer3D::drawOctahedron((muzVar == 2 || wp.isIntegralSupp) ? 0.22f : (muzVar >= 4 ? 0.45f : 0.72f),
                                       Color4(1.0f, 0.88f, 0.30f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }
    }

    // Draws the 3D First-Person Selected Weapon + Scope + Attachments Viewmodel
    // Includes Hipfire Framing, Walk/Reload Cant, and [F] Weapon Inspect!
    void drawFirstPersonRifleViewmodel(int screenW, int screenH) {
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        // Once eye is fully inside magnified scope tube, hide exterior 3D rifle!
        if (sc.style >= 2 && scopeBlend >= 0.52f && !isReloading && !isMovingBackward) {
            return;
        }

        glClear(GL_DEPTH_BUFFER_BIT);
        Renderer3D::setup3DProjection(screenW, screenH, 45.0f);
        gluLookAt(0.0f, 0.0f, 0.0f,  0.0f, 0.0f, -1.0f,  0.0f, 1.0f, 0.0f);
        Renderer3D::setupLighting(Vec3(-10, 20, 10), Vec3(10, 20, 10), 1.0f, 1.0f);

        float bobX = isMovingWASD ? std::cos(walkAnimTime * 0.5f) * 0.14f : std::cos(globalTime * 1.6f) * 0.025f;
        float bobY = isMovingWASD ? std::abs(std::sin(walkAnimTime)) * 0.16f : std::sin(globalTime * 1.6f) * 0.025f;
        float kickZ = (muzzleFlashTimer > 0.0f) ? (muzzleFlashTimer / 0.13f) * 0.92f : 0.0f;
        float vmPitch = recoilPitch * 1.15f;

        // [F] Tactical Weapon Inspect Sweep
        float inspX = 0.0f, inspY = 0.0f, inspRotY = 0.0f, inspRotZ = 0.0f;
        if (inspectTimer > 0.0f && !isReloading) {
            float p = 1.0f - (inspectTimer / 2.60f);
            float arch = std::sin(p * 3.1415926f);
            inspX = -0.85f * arch;
            inspY = 0.35f * arch;
            inspRotY = 48.0f * std::sin(p * 6.28318f * 0.65f) * arch;
            inspRotZ = -32.0f * arch;
        }

        float adsT = isReloading ? 0.0f : scopeBlend;
        float hipX = 1.72f + bobX + inspX, hipY = -1.36f - bobY + inspY, hipZ = -3.72f + kickZ;
        float adsX = bobX * 0.12f,         adsY = (sc.style == 0 ? -0.78f : -0.84f) - bobY * 0.12f, adsZ = -2.85f + kickZ * 0.65f;

        glPushMatrix();
        glTranslatef(hipX + (adsX - hipX) * adsT,
                     hipY + (adsY - hipY) * adsT,
                     hipZ + (adsZ - hipZ) * adsT);
        float reloadPitch = isReloading ? (isTacticalReload ? 11.0f : 16.0f) : 0.0f;
        float reloadYaw   = isReloading ? (isTacticalReload ? 32.0f : 24.0f) : 0.0f;
        float reloadRoll  = isReloading ? (isTacticalReload ? -26.0f : -16.0f) : 0.0f;
        float rotX = vmPitch * (1.0f - 0.45f * adsT) + reloadPitch + 1.5f * (1.0f - adsT) - 4.0f * gunSprintTilt;
        float rotY = (isReloading ? reloadYaw : (-6.5f * (1.0f - adsT) + 14.0f * gunSprintTilt)) + inspRotY;
        float rotZ = (isReloading ? reloadRoll : (-11.0f * gunSprintTilt)) + inspRotZ;
        glRotatef(rotX, 1, 0, 0);
        glRotatef(rotY, 0, 1, 0);
        glRotatef(rotZ, 0, 0, 1);
        drawConfiguredRifle3D(false);
        glPopMatrix();
    }

    // Crisp 2D Firearm Silhouette Icon Inside Selection Card (visually distinguishes AR, Bullpup, AK, DMR, SR!)
    static void drawGunSilhouette2D(int weaponIdx, float x, float y, float w, float h, bool selected) {
        const SniperWeaponSpec& wp = GetWeaponSpec(weaponIdx);
        UIRenderer::drawRect(x, y, w, h, Color4(0.05f, 0.07f, 0.11f, 0.96f), true,
                             selected ? Color4(0.35f, 0.95f, 1.0f, 0.9f) : Color4(0.24f, 0.28f, 0.36f));

        Color4 bodyCol = wp.woodCol;
        bodyCol.r = std::min(1.0f, bodyCol.r + 0.18f);
        bodyCol.g = std::min(1.0f, bodyCol.g + 0.18f);
        bodyCol.b = std::min(1.0f, bodyCol.b + 0.18f);
        Color4 barCol = Color4(0.75f, 0.80f, 0.88f, 0.95f);

        float cy = y + h * 0.44f;
        // Stock
        if (wp.isBullpup) {
            UIRenderer::drawRect(x + w * 0.08f, cy - 3.0f, w * 0.48f, h * 0.22f, bodyCol);
        } else {
            UIRenderer::drawRect(x + w * 0.07f, cy - 1.5f, w * 0.24f, h * 0.18f, bodyCol);
            UIRenderer::drawRect(x + w * 0.29f, cy - 3.0f, w * 0.30f, h * 0.18f, wp.metalCol);
        }
        // Pistol grip
        UIRenderer::drawRect(x + (wp.isBullpup ? w * 0.34f : w * 0.30f), cy + h * 0.08f, w * 0.07f, h * 0.24f, Color4(0.20f, 0.22f, 0.26f));
        // Magazine (bullpup rear / curved AK / sniper box)
        float magX = wp.isBullpup ? (x + w * 0.16f) : (x + w * 0.46f);
        float magH = wp.isCurvedMag ? h * 0.34f : (wp.fClass == FirearmClass::AR ? h * 0.30f : h * 0.20f);
        Color4 magCol = wp.isCurvedMag ? Color4(0.76f, 0.42f, 0.18f) : Color4(0.32f, 0.36f, 0.42f);
        UIRenderer::drawRect(magX, cy + h * 0.08f, w * 0.08f, magH, magCol);

        // Barrel + Integral Suppressor or Dual Over-Under (Outlaw) or Heavy Anti-Materiel Brake
        float barLen = std::clamp(w * 0.28f * wp.barrelLenScale, w * 0.20f, w * 0.38f);
        float barX = x + w * 0.56f;
        float barH = wp.isIntegralSupp ? h * 0.16f : (weaponIdx >= 27 ? h * 0.10f : h * 0.07f);
        UIRenderer::drawRect(barX, cy - barH * 0.5f, barLen, barH, barCol);
        if (wp.isDualBarrel) {
            UIRenderer::drawRect(barX, cy + barH * 0.65f, barLen * 0.92f, barH * 0.9f, Color4(0.55f, 0.62f, 0.72f));
        }
        if (wp.isEnergyTrim) {
            UIRenderer::drawRect(x + w * 0.26f, cy - 1.5f, w * 0.34f, 3.0f, wp.trimCol);
        }
        if (wp.hasCarryHandle) {
            UIRenderer::drawRect(x + w * 0.33f, cy - h * 0.16f, w * 0.20f, 2.5f, wp.trimCol);
        }
        if (weaponIdx >= 27 || wp.isThumbholeStock) {
            UIRenderer::drawRect(barX + barLen - 2.0f, cy - h * 0.10f, w * 0.055f, h * 0.20f, wp.trimCol);
            if (weaponIdx >= 27) UIRenderer::drawRect(barX + w * 0.10f, cy + h * 0.08f, 2.5f, h * 0.26f, Color4(0.65f, 0.72f, 0.82f));
        }

        // Top Optic hint
        float optW = (wp.fClass == FirearmClass::SR) ? w * 0.24f : (wp.fClass == FirearmClass::DMR ? w * 0.18f : w * 0.12f);
        UIRenderer::drawRect(x + w * 0.36f, cy - h * 0.20f, optW, h * 0.11f, Color4(0.35f, 0.85f, 1.0f, 0.90f));

        // Armory Doctrine Tag + Class tag pill
        UIRenderer::drawString(wp.gameOrigin, x + 4.0f, y + 3.0f, 7.2f, wp.trimCol);
        const char* clsTag = (wp.fClass == FirearmClass::AR) ? "AR" : (wp.fClass == FirearmClass::DMR ? "DMR" : "SR");
        Color4 clsCol = (wp.fClass == FirearmClass::AR) ? Color4(0.35f, 0.95f, 0.55f)
                      : (wp.fClass == FirearmClass::DMR ? Color4(0.98f, 0.80f, 0.25f) : Color4(0.40f, 0.88f, 1.0f));
        UIRenderer::drawString(clsTag, x + 4.0f, y + h - 12.0f, 8.2f, clsCol);
    }

    // Compact 2D Vector Icon for each of the 8 Scopes
    static void drawScopeIcon2D(int style, float x, float y, float w, float h) {
        UIRenderer::drawRect(x, y, w, h, Color4(0.05f, 0.08f, 0.12f, 0.96f), true, Color4(0.28f, 0.34f, 0.44f));
        float cy = y + h * 0.5f;
        if (style == 0) {
            UIRenderer::drawRect(x + w * 0.18f, cy - 3.0f, 4.0f, 6.0f, Color4(0.75f, 0.82f, 0.90f));
            UIRenderer::drawRect(x + w * 0.72f, cy - 5.0f, 3.0f, 8.0f, Color4(0.75f, 0.82f, 0.90f));
        } else if (style == 1) {
            UIRenderer::drawRect(x + w * 0.22f, cy - 7.0f, w * 0.56f, 14.0f, Color4(0.24f, 0.28f, 0.34f), true, Color4(0.95f, 0.30f, 0.28f));
            UIRenderer::drawRect(x + w * 0.48f, cy - 2.0f, 4.0f, 4.0f, Color4(1.0f, 0.20f, 0.20f));
        } else {
            float tubeW = (style == 4) ? w * 0.82f : (style == 3 ? w * 0.74f : w * 0.62f);
            float tx = x + (w - tubeW) * 0.5f;
            UIRenderer::drawRect(tx, cy - 4.0f, tubeW, 8.0f, Color4(0.22f, 0.26f, 0.32f), true, Color4(0.40f, 0.90f, 1.0f));
            UIRenderer::drawRect(tx + tubeW * 0.42f, cy - 8.0f, 5.0f, 4.0f, Color4(0.96f, 0.78f, 0.24f));
            UIRenderer::drawRect(tx + tubeW * 0.78f, cy - 6.0f, tubeW * 0.22f, 12.0f, Color4(0.32f, 0.68f, 0.86f, 0.85f));
        }
    }

    // Compact 2D Vector Icon for each Attachment Slot
    static void drawAttachmentIcon2D(int slot, int choiceIdx, float x, float y, float w, float h) {
        bool eq = (choiceIdx > 0);
        UIRenderer::drawRect(x, y, w, h, Color4(0.05f, 0.08f, 0.12f, 0.96f), true,
                             eq ? Color4(0.35f, 0.95f, 0.55f, 0.8f) : Color4(0.25f, 0.28f, 0.34f));
        float cy = y + h * 0.5f;
        Color4 col = eq ? Color4(0.45f, 0.96f, 0.65f) : Color4(0.50f, 0.55f, 0.62f);
        if (choiceIdx == 0) {
            UIRenderer::drawRect(x + w * 0.25f, cy - 1.0f, w * 0.5f, 2.0f, col);
        } else if (slot == 0) { // Muzzle
            UIRenderer::drawRect(x + w * 0.18f, cy - 5.0f, w * 0.64f, 10.0f, col);
        } else if (slot == 1) { // Grip / Bipod
            if (choiceIdx >= 4) {
                UIRenderer::drawRect(x + w * 0.26f, y + 6.0f, 3.0f, h - 10.0f, col);
                UIRenderer::drawRect(x + w * 0.68f, y + 6.0f, 3.0f, h - 10.0f, col);
            } else {
                UIRenderer::drawRect(x + w * 0.40f, y + 6.0f, w * 0.22f, h - 11.0f, col);
            }
        } else if (slot == 2) { // Barrel
            UIRenderer::drawRect(x + 4.0f, cy - 3.0f, w - 8.0f, 6.0f, col);
        } else if (slot == 3) { // Stock
            UIRenderer::drawRect(x + 5.0f, cy - 6.0f, w * 0.35f, 12.0f, col);
            UIRenderer::drawRect(x + 5.0f + w * 0.35f, cy - 3.0f, w * 0.45f, 6.0f, col);
        } else { // Rail / Trigger / AP Ammo
            if (choiceIdx >= 5) {
                UIRenderer::drawRect(x + w * 0.22f, cy - 4.0f, w * 0.42f, 8.0f, Color4(0.95f, 0.78f, 0.22f));
                UIRenderer::drawRect(x + w * 0.64f, cy - 3.0f, w * 0.20f, 6.0f, Color4(0.95f, 0.25f, 0.25f));
            } else {
                UIRenderer::drawRect(x + w * 0.20f, cy - 5.0f, w * 0.55f, 10.0f, col);
                UIRenderer::drawRect(x + w * 0.75f, cy - 1.0f, w * 0.20f, 2.0f, Color4(0.25f, 1.0f, 0.35f));
            }
        }
    }

    // Live 3D Rotating Firearm & Equipped Attachments Showcase Viewport
    void renderWeaponPreview3D(float vx, float vy, float vw, float vh, int screenW, int screenH) {
        UIRenderer::drawRect(vx, vy, vw, vh, Color4(0.03f, 0.05f, 0.09f, 0.98f), true, Color4(0.35f, 0.92f, 1.0f, 0.90f));

        glEnable(GL_SCISSOR_TEST);
        glScissor((GLint)vx, (GLint)(screenH - (vy + vh)), (GLsizei)vw, (GLsizei)vh);
        glViewport((GLint)vx, (GLint)(screenH - (vy + vh)), (GLsizei)vw, (GLsizei)vh);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(36.0f, vw / std::max(1.0f, vh), 0.5f, 120.0f);

        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();
        gluLookAt(0.0f, 1.6f, 9.2f,  0.0f, 0.2f, 0.0f,  0.0f, 1.0f, 0.0f);

        glEnable(GL_DEPTH_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);
        Renderer3D::setupLighting(Vec3(12, 18, 14), Vec3(-10, 10, -8), 1.0f, 1.0f);

        // Turntable Pedestal Disc under Rifle
        glPushMatrix();
        glTranslatef(0.0f, -1.65f, 0.0f);
        Renderer3D::drawCylinder(3.4f, 3.6f, 0.25f, 24, Color4(0.10f, 0.14f, 0.20f));
        Renderer3D::drawTorus(3.45f, 0.05f, 6, 28, Color4(0.35f, 0.92f, 1.0f));
        glPopMatrix();

        // Rotating Configured 3D Rifle + Scope + Attachments + Mag
        glPushMatrix();
        glRotatef(previewPitchDeg, 1, 0, 0);
        glRotatef(previewYawDeg, 0, 1, 0);
        // Center rifle lengthwise along X-axis so full silhouette spans nicely across viewport
        glRotatef(90.0f, 0, 1, 0);
        glTranslatef(0.0f, 0.0f, 1.65f);
        glScalef(0.86f, 0.86f, 0.86f);
        drawConfiguredRifle3D(true);
        glPopMatrix();

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();

        glDisable(GL_DEPTH_TEST);
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)screenW, (GLsizei)screenH);
        Renderer3D::setup2DProjection(screenW, screenH);
    }

    void handleMouseWheel(short delta, int screenW, int screenH) {
        if (!isLoadoutPhase) {
            // In Combat: Mouse Wheel toggles Dual-Zoom Magnification!
            const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
            if (isScopeZoomed && sc.style >= 2) {
                zoomTier = (delta > 0) ? 1 : 0;
            }
            return;
        }
        std::vector<int> list = getFilteredWeaponIndices();
        int maxOff = std::max(0, (int)list.size() - 8);
        if (delta > 0) weaponScrollOffset--;
        else if (delta < 0) weaponScrollOffset++;
        weaponScrollOffset = std::clamp(weaponScrollOffset, 0, maxOff);
    }

    // --- PRE-MATCH MODULAR TACTICAL GUNSMITH ARMORY SCREEN ---
    void renderLoadoutScreen(int screenW, int screenH) {
        lastScreenW = screenW;
        lastScreenH = screenH;
        Renderer3D::setup2DProjection(screenW, screenH);
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);

        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.035f, 0.048f, 0.075f, 1.0f));
        UIRenderer::drawRect(0, 0, (float)screenW, 60.0f * scale, Color4(0.07f, 0.095f, 0.145f, 0.98f), true, Color4(0.28f, 0.88f, 0.62f, 0.85f));

        float backX = 20.0f * scale, backY = 12.0f * scale, backW = 148.0f * scale, backH = 36.0f * scale;
        UIRenderer::drawRect(backX, backY, backW, backH, Color4(0.24f, 0.11f, 0.13f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
        UIRenderer::drawString("< MINIGAMES", backX + 20.0f * scale, backY + 10.0f * scale, 11.8f * scale, Color4(1, 0.85f, 0.85f));

        UIRenderer::drawString("TACTICAL GUNSMITH ARMORY // 30 FIREARMS (AR-TO-SR) & 30 ATTACHMENTS", 190.0f * scale, 11.0f * scale, 16.0f * scale, Color4(0.35f, 0.98f, 0.68f));
        UIRenderer::drawString("MODULAR 5-SLOT WEAPON CUSTOMIZATION + TACTICAL OPTICS & 300M BALLISTICS", 190.0f * scale, 36.0f * scale, 9.6f * scale, Color4(0.62f, 0.86f, 0.98f));

        float pad = 20.0f * scale;
        float topY = 70.0f * scale;
        float gap = 14.0f * scale;
        float c1W = 392.0f * scale;
        float c3W = 392.0f * scale;
        float c2W = std::max(360.0f * scale, (float)screenW - pad * 2.0f - gap * 2.0f - c1W - c3W);
        float c1X = pad;
        float c2X = c1X + c1W + gap;
        float c3X = c2X + c2W + gap;

        // ==================== COLUMN 1: 30 REALISTIC FIREARMS (AR -> DMR -> SR) ====================
        std::vector<int> filtered = getFilteredWeaponIndices();
        int maxScroll = std::max(0, (int)filtered.size() - 8);
        weaponScrollOffset = std::clamp(weaponScrollOffset, 0, maxScroll);

        UIRenderer::drawString("1. WEAPON ARSENAL (" + std::to_string((int)filtered.size()) + "):", c1X, topY, 11.2f * scale, Color4(0.96f, 0.82f, 0.28f));

        float scrW = 54.0f * scale, scrH = 18.0f * scale;
        float upX = c1X + c1W - 114.0f * scale, dnX = c1X + c1W - 56.0f * scale;
        UIRenderer::drawRect(upX, topY - 2.0f * scale, scrW, scrH, Color4(0.14f, 0.20f, 0.30f), true, Color4(0.45f, 0.88f, 1.0f));
        UIRenderer::drawString("UP", upX + 18.0f * scale, topY + 2.0f * scale, 9.0f * scale, Color4(1, 1, 1));
        UIRenderer::drawRect(dnX, topY - 2.0f * scale, scrW, scrH, Color4(0.14f, 0.20f, 0.30f), true, Color4(0.45f, 0.88f, 1.0f));
        UIRenderer::drawString("DOWN", dnX + 10.0f * scale, topY + 2.0f * scale, 9.0f * scale, Color4(1, 1, 1));

        float tabY = topY + 20.0f * scale;
        float tabW = (c1W - 15.0f * scale) / 4.0f;
        const char* tabNames[4] = { "ALL (30)", "AR (10)", "DMR (8)", "SR (12)" };
        for (int t = 0; t < 4; ++t) {
            float tx = c1X + t * (tabW + 5.0f * scale);
            bool on = (weaponFilterTab == t);
            UIRenderer::drawRect(tx, tabY, tabW, 24.0f * scale, on ? Color4(0.14f, 0.36f, 0.44f) : Color4(0.08f, 0.11f, 0.17f),
                                 true, on ? Color4(0.35f, 0.98f, 0.72f) : Color4(0.28f, 0.34f, 0.42f));
            UIRenderer::drawString(tabNames[t], tx + 10.0f * scale, tabY + 6.0f * scale, 9.4f * scale, on ? Color4(1, 1, 1) : Color4(0.76f, 0.84f, 0.94f));
        }

        float listY = tabY + 30.0f * scale;
        float cardH = 68.0f * scale;
        float cardGap = 4.0f * scale;
        for (int row = 0; row < 8; ++row) {
            int fIdx = weaponScrollOffset + row;
            if (fIdx >= (int)filtered.size()) break;
            int wIdx = filtered[fIdx];
            const SniperWeaponSpec& w = GetWeaponSpec(wIdx);
            float cy = listY + row * (cardH + cardGap);
            bool sel = (selectedWeaponIdx == wIdx);

            UIRenderer::drawRect(c1X, cy, c1W, cardH,
                                 sel ? Color4(0.13f, 0.25f, 0.33f, 0.98f) : Color4(0.075f, 0.10f, 0.15f, 0.94f),
                                 true, sel ? Color4(0.35f, 0.98f, 0.68f) : Color4(0.24f, 0.30f, 0.40f));

            drawGunSilhouette2D(wIdx, c1X + 6.0f * scale, cy + 7.0f * scale, 94.0f * scale, cardH - 14.0f * scale, sel);

            float tx = c1X + 108.0f * scale;
            std::string titleStr = "#" + std::to_string(wIdx + 1) + " " + w.name;
            UIRenderer::drawString(titleStr, tx, cy + 8.0f * scale, 10.3f * scale, sel ? Color4(0.38f, 1.0f, 0.62f) : Color4(1, 1, 1));
            UIRenderer::drawString(w.subtitle, tx, cy + 27.0f * scale, 8.5f * scale, Color4(0.75f, 0.86f, 0.96f));
            char wbuf[96];
            std::snprintf(wbuf, sizeof(wbuf), "DMG %.0f | %s | CYCLE %.2fs | KICK %.1f",
                          w.baseDamage, w.isFullAuto ? "AUTO" : (w.isSemiAuto ? "SEMI" : "BOLT"), w.cycleTime, w.kickPitch);
            UIRenderer::drawString(wbuf, tx, cy + 46.0f * scale, 8.3f * scale, Color4(1.0f, 0.84f, 0.28f));
        }

        // ==================== COLUMN 2: LIVE 3D GUNSMITH + 6 STAT BARS + CUSTOM MAG + DEPLOY ====================
        UIRenderer::drawString("2. LIVE 3D WORKBENCH:", c2X, topY, 11.2f * scale, Color4(0.96f, 0.82f, 0.28f));
        // Camera Angle Presets: SIDE | 3/4 | OPTIC | AUTO SPIN
        float angW = 54.0f * scale;
        const char* angLabels[4] = { "SIDE", "3/4", "OPTIC", isAutoRotatePreview ? "SPIN*" : "SPIN" };
        for (int a = 0; a < 4; ++a) {
            float ax = c2X + c2W - (4 - a) * (angW + 4.0f * scale) + 4.0f * scale;
            bool act = (a == 3 && isAutoRotatePreview);
            UIRenderer::drawRect(ax, topY - 2.0f * scale, angW, 18.0f * scale,
                                 act ? Color4(0.14f, 0.36f, 0.24f) : Color4(0.12f, 0.16f, 0.24f),
                                 true, act ? Color4(0.38f, 1.0f, 0.65f) : Color4(0.38f, 0.78f, 0.96f));
            UIRenderer::drawString(angLabels[a], ax + 10.0f * scale, topY + 2.0f * scale, 8.6f * scale, Color4(1, 1, 1));
        }

        float vpY = topY + 20.0f * scale;
        float vpH = 196.0f * scale;
        renderWeaponPreview3D(c2X, vpY, c2W, vpH, screenW, screenH);
        const SniperWeaponSpec& wp = GetWeaponSpec(selectedWeaponIdx);
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        UIRenderer::drawString("[" + std::string(wp.gameOrigin) + "] " + std::string(wp.name) + " // " + sc.name + " (" + sc.zoomLabel + ")", c2X + 10.0f * scale, vpY + 8.0f * scale, 9.8f * scale, wp.trimCol);
        UIRenderer::drawString("CLICK VIEWPORT TO ROTATE | [R] TACTICAL/EMPTY RELOAD | [F] INSPECT IN COMBAT", c2X + 10.0f * scale, vpY + vpH - 17.0f * scale, 8.0f * scale, Color4(0.68f, 0.88f, 1.0f));

        // 5-Slot Interactive Modular Nodes Bar
        float nodeY = vpY + vpH + 6.0f * scale;
        float nodeH = 34.0f * scale;
        float nodeW = (c2W - 16.0f * scale) / 5.0f;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            float nx = c2X + s * (nodeW + 4.0f * scale);
            bool act = (activeAttachSlot == s);
            bool eq = (equippedAtt[s] > 0);
            UIRenderer::drawRect(nx, nodeY, nodeW, nodeH,
                                 act ? Color4(0.14f, 0.30f, 0.38f) : Color4(0.07f, 0.10f, 0.15f),
                                 true, act ? Color4(0.38f, 1.0f, 0.68f) : (eq ? Color4(0.35f, 0.86f, 0.55f) : Color4(0.26f, 0.32f, 0.42f)));
            UIRenderer::drawString(GetAttachSlotName(s), nx + 5.0f * scale, nodeY + 4.0f * scale, 7.6f * scale, Color4(0.96f, 0.84f, 0.32f));
            std::string shortPart = eq ? std::string(GetAttachmentSpec(s, equippedAtt[s]).name).substr(0, 11) : "STOCK";
            UIRenderer::drawString(shortPart, nx + 5.0f * scale, nodeY + 18.0f * scale, 7.4f * scale, eq ? Color4(0.45f, 1.0f, 0.65f) : Color4(0.65f, 0.72f, 0.80f));
        }

        // 6 Live Ballistic Stat Bars (Gunsmith Telemetry)
        float statY = nodeY + nodeH + 6.0f * scale;
        float statH = 120.0f * scale;
        UIRenderer::drawRect(c2X, statY, c2W, statH, Color4(0.06f, 0.085f, 0.14f, 0.96f), true, Color4(0.32f, 0.85f, 0.96f, 0.85f));
        UIRenderer::drawString("LIVE GUNSMITH PERFORMANCE TELEMETRY (300M BALLISTICS):", c2X + 10.0f * scale, statY + 6.0f * scale, 9.2f * scale, Color4(0.45f, 0.95f, 1.0f));

        struct StatRow { const char* label; float basePct; float effPct; char valTxt[24]; };
        StatRow rows[6];
        rows[0] = { "DAMAGE",    std::clamp(wp.baseDamage / 1600.0f, 0.08f, 1.0f), std::clamp(getEffectiveDamage() / 1850.0f, 0.08f, 1.0f), "" };
        std::snprintf(rows[0].valTxt, 24, "%.0f", getEffectiveDamage());
        rows[1] = { "PRECISION", std::clamp(wp.headshotMult / 2.3f, 0.15f, 1.0f),  std::clamp(getEffectiveHeadshotMult() / 2.5f, 0.15f, 1.0f), "" };
        std::snprintf(rows[1].valTxt, 24, "%.2fx", getEffectiveHeadshotMult());
        rows[2] = { "CONTROL",   std::clamp(1.0f - wp.kickPitch / 9.0f, 0.10f, 0.95f), std::clamp(1.0f - (wp.kickPitch * getRecoilMultiplier()) / 9.0f, 0.10f, 0.98f), "" };
        std::snprintf(rows[2].valTxt, 24, "%.1f deg", wp.kickPitch * getRecoilMultiplier());
        rows[3] = { "STABILITY", 0.45f, std::clamp(1.0f - getSwayMultiplier() * 0.55f, 0.15f, 0.98f), "" };
        std::snprintf(rows[3].valTxt, 24, "%.0f%%", (1.0f - getSwayMultiplier() * 0.45f) * 100.0f);
        rows[4] = { "VELOCITY",  std::clamp(wp.muzzleVel / 6200.0f, 0.25f, 0.95f), std::clamp(getEffectiveMuzzleVel() / 7200.0f, 0.25f, 1.0f), "" };
        std::snprintf(rows[4].valTxt, 24, "%.0fm/s", getEffectiveMuzzleVel() / 5.0f);
        rows[5] = { "FIRE RATE", std::clamp(0.10f / std::max(0.06f, wp.cycleTime), 0.10f, 1.0f), std::clamp(0.10f / std::max(0.06f, getEffectiveCycleTime()), 0.10f, 1.0f), "" };
        std::snprintf(rows[5].valTxt, 24, "%.2fs", getEffectiveCycleTime());

        for (int r = 0; r < 6; ++r) {
            int col = r / 3;
            int idx = r % 3;
            float rx = c2X + 10.0f * scale + col * ((c2W - 14.0f * scale) * 0.5f);
            float ry = statY + 26.0f * scale + idx * 30.0f * scale;
            float barX = rx + 66.0f * scale;
            float barW = (c2W * 0.5f) - 118.0f * scale;
            UIRenderer::drawString(rows[r].label, rx, ry + 2.0f * scale, 8.2f * scale, Color4(0.84f, 0.90f, 0.96f));
            UIRenderer::drawRect(barX, ry + 4.0f * scale, barW, 10.0f * scale, Color4(0.10f, 0.13f, 0.19f), true, Color4(0.24f, 0.30f, 0.40f));
            UIRenderer::drawRect(barX, ry + 4.0f * scale, barW * rows[r].basePct, 10.0f * scale, Color4(0.35f, 0.78f, 0.96f));
            if (rows[r].effPct > rows[r].basePct) {
                UIRenderer::drawRect(barX + barW * rows[r].basePct, ry + 4.0f * scale, barW * (rows[r].effPct - rows[r].basePct), 10.0f * scale, Color4(0.28f, 0.98f, 0.55f));
            }
            UIRenderer::drawString(rows[r].valTxt, barX + barW + 6.0f * scale, ry + 2.0f * scale, 8.0f * scale, Color4(1.0f, 0.88f, 0.32f));
        }

        // Custom Magazine Capacity Selector
        float magY = statY + statH + 6.0f * scale;
        float magH = 92.0f * scale;
        UIRenderer::drawRect(c2X, magY, c2W, magH, Color4(0.08f, 0.12f, 0.18f, 0.96f), true, Color4(0.96f, 0.77f, 0.24f));
        int cap = getEffectiveMagCapacity();
        UIRenderer::drawString("CUSTOM MAGAZINE CAPACITY:", c2X + 12.0f * scale, magY + 8.0f * scale, 9.8f * scale, Color4(1.0f, 0.88f, 0.30f));
        UIRenderer::drawString(std::to_string(cap) + " RDS / MAG", c2X + c2W - 135.0f * scale, magY + 6.0f * scale, 12.5f * scale, Color4(0.35f, 1.0f, 0.55f));

        float stepY = magY + 28.0f * scale;
        float stepW = (c2W - 44.0f * scale) / 4.0f;
        const char* stepLabels[4] = { "-10", "-1", "+1", "+10" };
        for (int b = 0; b < 4; ++b) {
            float bx = c2X + 10.0f * scale + b * (stepW + 8.0f * scale);
            UIRenderer::drawRect(bx, stepY, stepW, 25.0f * scale, Color4(0.18f, 0.24f, 0.34f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawString(stepLabels[b], bx + stepW * 0.34f, stepY + 6.0f * scale, 10.0f * scale, Color4(1, 1, 1));
        }

        float preY = magY + 59.0f * scale;
        float preW = (c2W - 58.0f * scale) / 6.0f;
        static const int kPresets[6] = { 6, 12, 20, 30, 50, 100 };
        for (int p = 0; p < 6; ++p) {
            float px = c2X + 10.0f * scale + p * (preW + 7.5f * scale);
            bool pSel = (cap == kPresets[p]);
            UIRenderer::drawRect(px, preY, preW, 24.0f * scale, pSel ? Color4(0.20f, 0.50f, 0.28f) : Color4(0.12f, 0.16f, 0.22f), true, Color4(0.45f, 0.92f, 1.0f));
            UIRenderer::drawString(std::to_string(kPresets[p]), px + preW * 0.28f, preY + 5.0f * scale, 9.2f * scale, Color4(1, 1, 1));
        }

        // DEPLOY BUTTON
        float depY = magY + magH + 8.0f * scale;
        UIRenderer::drawRect(c2X, depY, c2W, 52.0f * scale, Color4(0.13f, 0.56f, 0.28f, 0.98f), true, Color4(0.42f, 1.0f, 0.62f));
        UIRenderer::drawString("DEPLOY TO 300M WATCHTOWER ->", c2X + 52.0f * scale, depY + 16.0f * scale, 13.5f * scale, Color4(1, 1, 1));

        // ==================== COLUMN 3: 8 REAL OPTIC SCOPES + 5 TACTICAL SLOTS (30 ATTACHMENTS) ====================
        UIRenderer::drawString("3. OPTIC SCOPES (8 REAL SIGHTS):", c3X, topY, 11.2f * scale, Color4(0.96f, 0.82f, 0.28f));
        float scGridY = topY + 20.0f * scale;
        float scCellW = (c3W - 8.0f * scale) * 0.5f;
        float scCellH = 42.0f * scale;
        for (int i = 0; i < NUM_SCOPES; ++i) {
            const SniperScopeSpec& s = GetScopeSpec(i);
            int col = i % 2;
            int row = i / 2;
            float sx = c3X + col * (scCellW + 8.0f * scale);
            float sy = scGridY + row * (scCellH + 4.0f * scale);
            bool sel = (selectedScopeIdx == i);
            UIRenderer::drawRect(sx, sy, scCellW, scCellH,
                                 sel ? Color4(0.13f, 0.25f, 0.33f, 0.98f) : Color4(0.075f, 0.10f, 0.15f, 0.94f),
                                 true, sel ? Color4(0.35f, 0.98f, 0.68f) : Color4(0.26f, 0.32f, 0.42f));
            drawScopeIcon2D(s.style, sx + 5.0f * scale, sy + 6.0f * scale, 40.0f * scale, scCellH - 12.0f * scale);
            UIRenderer::drawString(s.name, sx + 50.0f * scale, sy + 7.0f * scale, 8.6f * scale, sel ? Color4(0.40f, 1.0f, 0.62f) : Color4(1, 1, 1));
            UIRenderer::drawString(std::string(s.zoomLabel) + " | FOV " + std::to_string((int)s.fovDeg), sx + 50.0f * scale, sy + 23.0f * scale, 8.4f * scale, Color4(0.75f, 0.88f, 0.98f));
        }

        // Section 4: 5 Attachment Slots x 6 Real Attachments = 30 Total
        float attTopY = scGridY + 4 * (scCellH + 4.0f * scale) + 10.0f * scale;
        UIRenderer::drawString("4. ATTACHMENTS (5 SLOTS x 6 = 30):", c3X, attTopY, 11.2f * scale, Color4(0.96f, 0.82f, 0.28f));
        float slotTabY = attTopY + 19.0f * scale;
        float slotTabW = (c3W - 16.0f * scale) / 5.0f;
        for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
            float tx = c3X + s * (slotTabW + 4.0f * scale);
            bool act = (activeAttachSlot == s);
            bool hasEq = (equippedAtt[s] > 0);
            UIRenderer::drawRect(tx, slotTabY, slotTabW, 24.0f * scale,
                                 act ? Color4(0.14f, 0.36f, 0.44f) : Color4(0.08f, 0.11f, 0.16f),
                                 true, act ? Color4(0.38f, 1.0f, 0.68f) : (hasEq ? Color4(0.35f, 0.88f, 0.52f) : Color4(0.28f, 0.34f, 0.42f)));
            UIRenderer::drawString(GetAttachSlotName(s), tx + 6.0f * scale, slotTabY + 6.0f * scale, 8.2f * scale,
                                   act ? Color4(1, 1, 1) : (hasEq ? Color4(0.45f, 1.0f, 0.58f) : Color4(0.78f, 0.84f, 0.92f)));
        }

        float attListY = slotTabY + 29.0f * scale;
        float attRowH = 44.0f * scale;
        float attGap = 4.0f * scale;
        for (int c = 0; c <= NUM_ATT_PER_SLOT; ++c) {
            const SniperAttachmentSpec& att = GetAttachmentSpec(activeAttachSlot, c);
            float ay = attListY + c * (attRowH + attGap);
            bool on = (equippedAtt[activeAttachSlot] == c);
            UIRenderer::drawRect(c3X, ay, c3W, attRowH,
                                 on ? Color4(0.12f, 0.28f, 0.18f, 0.96f) : Color4(0.08f, 0.11f, 0.16f, 0.92f),
                                 true, on ? Color4(0.35f, 1.0f, 0.50f) : Color4(0.26f, 0.32f, 0.42f));
            drawAttachmentIcon2D(activeAttachSlot, c, c3X + 6.0f * scale, ay + 6.0f * scale, 36.0f * scale, attRowH - 12.0f * scale);
            UIRenderer::drawString(std::string(on ? "[EQUIPPED] " : "") + att.name, c3X + 48.0f * scale, ay + 6.0f * scale, 9.8f * scale,
                                   on ? Color4(0.45f, 1.0f, 0.58f) : Color4(1, 1, 1));
            UIRenderer::drawString(att.effectLabel, c3X + 48.0f * scale, ay + 23.0f * scale, 8.6f * scale, Color4(0.78f, 0.88f, 0.96f));
        }
    }

    bool handleLoadoutClick(int mx, int my, int screenW, int screenH, SoundSynthesizer* audio) {
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);
        float backX = 20.0f * scale, backY = 12.0f * scale, backW = 148.0f * scale, backH = 36.0f * scale;
        if (mx >= backX && mx <= backX + backW && my >= backY && my <= backY + backH) {
            return true;
        }

        float pad = 20.0f * scale;
        float topY = 70.0f * scale;
        float gap = 14.0f * scale;
        float c1W = 392.0f * scale;
        float c3W = 392.0f * scale;
        float c2W = std::max(360.0f * scale, (float)screenW - pad * 2.0f - gap * 2.0f - c1W - c3W);
        float c1X = pad;
        float c2X = c1X + c1W + gap;
        float c3X = c2X + c2W + gap;

        // Column 1: Scroll + Class Tabs + 8 Visible Firearm Cards
        std::vector<int> filtered = getFilteredWeaponIndices();
        int maxScroll = std::max(0, (int)filtered.size() - 8);
        float upX = c1X + c1W - 114.0f * scale, dnX = c1X + c1W - 56.0f * scale;
        float scrW = 54.0f * scale, scrH = 18.0f * scale;
        if (my >= topY - 2.0f * scale && my <= topY - 2.0f * scale + scrH) {
            if (mx >= upX && mx <= upX + scrW) { weaponScrollOffset = std::clamp(weaponScrollOffset - 2, 0, maxScroll); if (audio) audio->playChip(); return false; }
            if (mx >= dnX && mx <= dnX + scrW) { weaponScrollOffset = std::clamp(weaponScrollOffset + 2, 0, maxScroll); if (audio) audio->playChip(); return false; }
        }

        float tabY = topY + 20.0f * scale;
        float tabW = (c1W - 15.0f * scale) / 4.0f;
        if (my >= tabY && my <= tabY + 24.0f * scale && mx >= c1X && mx <= c1X + c1W) {
            for (int t = 0; t < 4; ++t) {
                float tx = c1X + t * (tabW + 5.0f * scale);
                if (mx >= tx && mx <= tx + tabW) {
                    weaponFilterTab = t;
                    weaponScrollOffset = 0;
                    if (audio) audio->playChip();
                    return false;
                }
            }
        }

        float listY = tabY + 30.0f * scale;
        float cardH = 68.0f * scale;
        float cardGap = 4.0f * scale;
        if (mx >= c1X && mx <= c1X + c1W) {
            for (int row = 0; row < 8; ++row) {
                int fIdx = weaponScrollOffset + row;
                if (fIdx >= (int)filtered.size()) break;
                float cy = listY + row * (cardH + cardGap);
                if (my >= cy && my <= cy + cardH) {
                    selectedWeaponIdx = filtered[fIdx];
                    if (audio) audio->playChip();
                    return false;
                }
            }
        }

        // Column 2: Angle Presets, 3D Rotate, 5-Slot Modular Nodes, Custom Mag Stepper/Presets, Deploy
        if (mx >= c2X && mx <= c2X + c2W) {
            float angW = 54.0f * scale;
            if (my >= topY - 2.0f * scale && my <= topY + 16.0f * scale) {
                for (int a = 0; a < 4; ++a) {
                    float ax = c2X + c2W - (4 - a) * (angW + 4.0f * scale) + 4.0f * scale;
                    if (mx >= ax && mx <= ax + angW) {
                        if (a == 0) { isAutoRotatePreview = false; previewYawDeg = 0.0f; previewPitchDeg = 8.0f; }
                        else if (a == 1) { isAutoRotatePreview = false; previewYawDeg = -35.0f; previewPitchDeg = 14.0f; }
                        else if (a == 2) { isAutoRotatePreview = false; previewYawDeg = -145.0f; previewPitchDeg = 18.0f; }
                        else { isAutoRotatePreview = !isAutoRotatePreview; }
                        if (audio) audio->playChip();
                        return false;
                    }
                }
            }
            float vpY = topY + 20.0f * scale;
            float vpH = 196.0f * scale;
            if (my >= vpY && my <= vpY + vpH) {
                isAutoRotatePreview = false;
                previewYawDeg += 35.0f;
                if (audio) audio->playChip();
                return false;
            }
            float nodeY = vpY + vpH + 6.0f * scale;
            float nodeH = 34.0f * scale;
            float nodeW = (c2W - 16.0f * scale) / 5.0f;
            if (my >= nodeY && my <= nodeY + nodeH) {
                for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
                    float nx = c2X + s * (nodeW + 4.0f * scale);
                    if (mx >= nx && mx <= nx + nodeW) {
                        activeAttachSlot = s;
                        if (audio) audio->playChip();
                        return false;
                    }
                }
            }
            float statY = nodeY + nodeH + 6.0f * scale;
            float statH = 120.0f * scale;
            float magY = statY + statH + 6.0f * scale;
            float magH = 92.0f * scale;
            float stepY = magY + 28.0f * scale;
            float stepW = (c2W - 44.0f * scale) / 4.0f;
            static const int kDeltas[4] = { -10, -1, 1, 10 };
            if (my >= stepY && my <= stepY + 25.0f * scale) {
                for (int b = 0; b < 4; ++b) {
                    float bx = c2X + 10.0f * scale + b * (stepW + 8.0f * scale);
                    if (mx >= bx && mx <= bx + stepW) {
                        customMagCapacity = std::clamp(customMagCapacity + kDeltas[b], 3, 120);
                        if (audio) audio->playChip();
                        return false;
                    }
                }
            }
            float preY = magY + 59.0f * scale;
            float preW = (c2W - 58.0f * scale) / 6.0f;
            static const int kPresets[6] = { 6, 12, 20, 30, 50, 100 };
            if (my >= preY && my <= preY + 24.0f * scale) {
                for (int p = 0; p < 6; ++p) {
                    float px = c2X + 10.0f * scale + p * (preW + 7.5f * scale);
                    if (mx >= px && mx <= px + preW) {
                        customMagCapacity = kPresets[p];
                        if (audio) audio->playChip();
                        return false;
                    }
                }
            }
            float depY = magY + magH + 8.0f * scale;
            if (my >= depY && my <= depY + 52.0f * scale) {
                startCombatFromLoadout();
                if (audio) audio->playWarHorn();
                return false;
            }
        }

        // Column 3: 8 Optic Scopes + 5 Slot Tabs + 7 Attachment Choices
        if (mx >= c3X && mx <= c3X + c3W) {
            float scGridY = topY + 20.0f * scale;
            float scCellW = (c3W - 8.0f * scale) * 0.5f;
            float scCellH = 42.0f * scale;
            for (int i = 0; i < NUM_SCOPES; ++i) {
                int col = i % 2;
                int row = i / 2;
                float sx = c3X + col * (scCellW + 8.0f * scale);
                float sy = scGridY + row * (scCellH + 4.0f * scale);
                if (mx >= sx && mx <= sx + scCellW && my >= sy && my <= sy + scCellH) {
                    selectedScopeIdx = i;
                    if (audio) audio->playChip();
                    return false;
                }
            }

            float attTopY = scGridY + 4 * (scCellH + 4.0f * scale) + 10.0f * scale;
            float slotTabY = attTopY + 19.0f * scale;
            float slotTabW = (c3W - 16.0f * scale) / 5.0f;
            if (my >= slotTabY && my <= slotTabY + 24.0f * scale) {
                for (int s = 0; s < NUM_ATT_SLOTS; ++s) {
                    float tx = c3X + s * (slotTabW + 4.0f * scale);
                    if (mx >= tx && mx <= tx + slotTabW) {
                        activeAttachSlot = s;
                        if (audio) audio->playChip();
                        return false;
                    }
                }
            }

            float attListY = slotTabY + 29.0f * scale;
            float attRowH = 44.0f * scale;
            float attGap = 4.0f * scale;
            for (int c = 0; c <= NUM_ATT_PER_SLOT; ++c) {
                float ay = attListY + c * (attRowH + attGap);
                if (my >= ay && my <= ay + attRowH) {
                    equippedAtt[activeAttachSlot] = c;
                    if (audio) audio->playChip();
                    return false;
                }
            }
        }
        return false;
    }

    void render(int screenW, int screenH) {
        if (isLoadoutPhase) {
            renderLoadoutScreen(screenW, screenH);
            return;
        }

        const SniperWeaponSpec& wp = GetWeaponSpec(selectedWeaponIdx);
        const SniperScopeSpec& sc = GetScopeSpec(selectedScopeIdx);
        int cap = getEffectiveMagCapacity();

        // --- 1. 3D ELEVATED 300M WATCHTOWER PLAYER-PERSPECTIVE VIEW ---
        bool showOverShoulderForCrate = (!isFirstPersonMode) || isMovingBackward || (magAmmo == 0 && reserveAmmo == 0);
        float targetFov = (!showOverShoulderForCrate) ? getCurrentScopeFov() : 56.0f;
        float fov = 56.0f + (targetFov - 56.0f) * (showOverShoulderForCrate ? 0.0f : scopeBlend);
        Renderer3D::setup3DProjection(screenW, screenH, fov);

        float shakeX = (screenShake > 0.0f) ? std::sin(globalTime * 38.0f) * screenShake * 1.4f : 0.0f;
        float shakeY = (screenShake > 0.0f) ? std::cos(globalTime * 44.0f) * screenShake * 1.4f : 0.0f;
        float headBob = isMovingWASD ? std::sin(walkAnimTime) * 0.75f : 0.0f;

        if (!showOverShoulderForCrate) {
            // TRUE FPS SNIPER PERSPECTIVE ATOP ELEVATED WATCHTOWER (Y = TOWER_Y + 23)
            float effYawDeg = aimYawDeg + recoilYaw + swayOffsetYaw;
            float effPitchDeg = aimPitchDeg + recoilPitch + swayOffsetPitch;
            if (!isAimMouseLocked()) {
                // Free-cursor gentle steering when not RMB-locked
                float nmx = std::clamp(((float)hoverMouseX / (float)std::max(1, screenW)) * 2.0f - 1.0f, -1.0f, 1.0f);
                float nmy = std::clamp(((float)hoverMouseY / (float)std::max(1, screenH)) * 2.0f - 1.0f, -1.0f, 1.0f);
                effYawDeg += nmx * 18.0f;
                effPitchDeg -= nmy * 12.0f;
            }
            float yawR = effYawDeg * 3.14159265f / 180.0f;
            float pitR = std::clamp(effPitchDeg, -45.0f, 35.0f) * 3.14159265f / 180.0f;
            Vec3 forward(std::cos(pitR) * std::cos(yawR), std::sin(pitR), std::cos(pitR) * std::sin(yawR));

            float eyeX = playerPos.x + 2.0f;
            float eyeY = TOWER_Y + 23.0f + headBob + shakeY;
            float eyeZ = playerPos.z + shakeX;
            Vec3 lookTarget = Vec3(eyeX, eyeY, eyeZ) + forward * 400.0f;
            gluLookAt(eyeX, eyeY, eyeZ,
                      lookTarget.x, lookTarget.y, lookTarget.z,
                      0, 1, 0);
        } else {
            // OVER-THE-SHOULDER TOWER PERSPECTIVE (Shows your Sniper + Rear Tower Ammo Crate when backing up [S])
            float eyeX = playerPos.x - 95.0f;
            float eyeY = TOWER_Y + 52.0f + shakeY;
            float eyeZ = playerPos.z * 0.85f + shakeX;
            gluLookAt(eyeX, eyeY, eyeZ,
                      playerPos.x + 280.0f, TOWER_Y - 12.0f, playerPos.z * 0.85f,
                      0, 1, 0);
        }

        // Capture exact 3D OpenGL matrices for gluUnProject bullet ballistics & gluProject UI
        glGetDoublev(GL_MODELVIEW_MATRIX, modelMat);
        glGetDoublev(GL_PROJECTION_MATRIX, projMat);
        glGetIntegerv(GL_VIEWPORT, viewport);
        has3DMatrices = true;

        Renderer3D::setupLighting(Vec3(-280, 180, -100), Vec3(400, 160, 100), 1.0f, 1.0f);

        ModelDrawer::drawBattlefield();

        // Extended 300m Valley Floor (from X = 500 to X = +1460 so 300m undead march across full terrain!)
        glPushMatrix();
        glTranslatef(980.0f, -0.4f, 0.0f);
        Renderer3D::drawBox(980.0f, 0.8f, 920.0f, Color4(0.16f, 0.24f, 0.14f));
        glPopMatrix();

        // Draw 5 Undead Approach Lanes extending 300m out to SPAWN_X = 1240
        for (int l = 0; l < 5; ++l) {
            float z = LANE_Z[l];
            glPushMatrix();
            glTranslatef((BARRICADE_X + SPAWN_X + 120.0f) * 0.5f, 0.2f, z);
            Renderer3D::drawBox((SPAWN_X - BARRICADE_X) + 180.0f, 0.25f, 34.0f, Color4(0.24f, 0.18f, 0.14f, 0.90f));
            glPopMatrix();
        }

        // Draw Elevated Stone Sniper Watchtower Fortress Structure (Height = TOWER_Y = 148)
        glPushMatrix();
        glTranslatef(-345.0f, TOWER_Y * 0.5f - 1.0f, 0.0f);
        Renderer3D::drawBox(225.0f, TOWER_Y - 2.0f, 380.0f, Color4(0.28f, 0.30f, 0.34f)); // Massive stone tower body
        glPopMatrix();
        // Watchtower Top Parapet Deck & Stone Front Railing at X = -236
        glPushMatrix();
        glTranslatef(-345.0f, TOWER_Y - 0.5f, 0.0f);
        Renderer3D::drawBox(228.0f, 2.0f, 384.0f, Color4(0.36f, 0.38f, 0.42f));
        glPopMatrix();
        for (float mz = -180.0f; mz <= 180.0f; mz += 36.0f) {
            glPushMatrix();
            glTranslatef(-234.0f, TOWER_Y + 4.5f, mz);
            Renderer3D::drawBox(6.0f, 8.0f, 18.0f, Color4(0.42f, 0.44f, 0.48f));
            glPopMatrix();
        }

        // Draw Valley Base Barricades at X = BARRICADE_X (-180)
        for (int l = 0; l < 5; ++l) {
            float z = LANE_Z[l];
            glPushMatrix();
            glTranslatef(BARRICADE_X, 5.5f, z);
            Renderer3D::drawChevalDeFrise(36.0f, 11.0f, Color4(0.32f, 0.20f, 0.12f), Color4(0.45f, 0.45f, 0.50f));
            glPopMatrix();
        }

        // Draw Random Rear Ammo Supply Crate Atop the Watchtower Deck
        if (hasAmmoCrate) {
            float pulse = 0.75f + 0.25f * std::sin(globalTime * 6.0f);
            glPushMatrix();
            glTranslatef(ammoCratePos.x, TOWER_Y + ammoCrateDropY + 4.5f, ammoCratePos.z);
            glRotatef(globalTime * 28.0f, 0, 1, 0);
            Renderer3D::drawBox(14.0f, 9.0f, 10.0f, Color4(0.28f, 0.42f, 0.22f));
            Renderer3D::setGoldMaterial();
            Renderer3D::drawBox(14.6f, 1.8f, 10.6f, Color4(0.98f, 0.82f, 0.22f));
            Renderer3D::resetMaterial();
            if (ammoCrateDropY > 1.0f) {
                glTranslatef(0.0f, 16.0f, 0.0f);
                Renderer3D::drawDome(14.0f, 8, 8, Color4(0.92f, 0.90f, 0.82f));
            }
            glPopMatrix();
            glPushMatrix();
            glTranslatef(0, TOWER_Y + 0.3f, 0);
            Renderer3D::drawGroundTelegraphCircle(ammoCratePos.x, ammoCratePos.z, 26.0f, pulse, Color4(0.25f, 1.0f, 0.45f));
            glPopMatrix();
        }

        // Draw 3D Player Sniper Character in Over-The-Shoulder view
        if (showOverShoulderForCrate) {
            glPushMatrix();
            glTranslatef(playerPos.x, TOWER_Y, playerPos.z);
            glRotatef(-aimYawDeg, 0, 1, 0);
            float legSwing = isMovingWASD ? std::sin(walkAnimTime) * 28.0f : 0.0f;
            for (int s = -1; s <= 1; s += 2) {
                glPushMatrix();
                glTranslatef(0.0f, 4.0f, s * 2.2f);
                glRotatef(s * legSwing, 0, 0, 1);
                Renderer3D::drawBox(2.4f, 7.5f, 2.4f, Color4(0.20f, 0.25f, 0.32f));
                glPopMatrix();
            }
            glPushMatrix();
            glTranslatef(0.0f, 11.5f, 0.0f);
            Renderer3D::drawBox(4.8f, 8.5f, 6.2f, Color4(0.18f, 0.32f, 0.48f));
            glTranslatef(0.0f, 6.2f, 0.0f);
            Renderer3D::drawSphere(2.8f, 8, 8, Color4(0.92f, 0.76f, 0.62f));
            glTranslatef(0.0f, 1.2f, 0.0f);
            Renderer3D::drawDome(3.2f, 8, 8, Color4(0.22f, 0.36f, 0.52f));
            glPopMatrix();
            glPopMatrix();
        }

        // Draw Ejected Brass Shells on tower
        for (const auto& sh : brassShells) {
            glPushMatrix();
            glTranslatef(sh.pos.x, sh.pos.y, sh.pos.z);
            Renderer3D::drawBox(1.2f, 0.6f, 0.6f, Color4(0.98f, 0.82f, 0.22f));
            glPopMatrix();
        }

        // Draw Dense Undead Horde Marching across the 300m Valley!
        for (const auto& u : undead) {
            if (u.isDead) continue;
            glPushMatrix();
            glTranslatef(u.pos.x, u.pos.y, u.pos.z);
            glRotatef(180.0f, 0, 1, 0);
            if (u.type == UnitType::ZombieSprint) {
                ModelDrawer::drawZombieSprint(globalTime * 12.0f);
            } else if (u.type == UnitType::ZombieTank || u.type == UnitType::ZombieMounted) {
                ModelDrawer::drawZombieTank(globalTime * 6.0f);
            } else {
                ModelDrawer::drawZombie(globalTime * 8.0f);
            }
            glPopMatrix();
        }

        // Draw High-Velocity Ballistic Sniper Tracers
        for (const auto& b : bolts) {
            glPushMatrix();
            glTranslatef(b.pos.x, b.pos.y, b.pos.z);
            Renderer3D::setEmissive(Color4(1.0f, 0.90f, 0.25f), 1.0f);
            Renderer3D::drawSphere(1.5f, 6, 6, Color4(1.0f, 0.92f, 0.35f));
            Renderer3D::clearEmissive();
            glPopMatrix();
        }

        // --- 1B. RENDER 3D FIRST-PERSON CONFIGURED SNIPER RIFLE VIEWMODEL ---
        drawFirstPersonRifleViewmodel(screenW, screenH);

        // --- 2. 2D HUD, SCOPE RETICLE, RANGEFINDER (300M) & RADAR ---
        lastScreenW = screenW;
        lastScreenH = screenH;
        Renderer3D::setup2DProjection(screenW, screenH);
        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);

        float aimSX = isAimMouseLocked() ? ((float)screenW * 0.5f) : (float)hoverMouseX;
        float aimSY = isAimMouseLocked() ? ((float)screenH * 0.5f) : (float)hoverMouseY;

        const MinigameUndead* hoveredUndead = nullptr;
        bool hoveredHeadshot = false;
        float bestHoverDist = 72.0f * scale;
        for (const auto& u : undead) {
            if (u.isDead) continue;
            float hsx = 0.0f, hsy = 0.0f;
            if (projectWorldToScreen(u.pos + Vec3(0, 26.0f, 0), hsx, hsy)) {
                float pct = std::clamp(u.hp / u.maxHp, 0.0f, 1.0f);
                float bw = 34.0f * scale, bh = 4.5f * scale;
                UIRenderer::drawRect(hsx - bw * 0.5f, hsy - bh, bw, bh, Color4(0.08f, 0.08f, 0.10f, 0.85f), true, Color4(0.3f, 0.3f, 0.35f));
                UIRenderer::drawRect(hsx - bw * 0.5f, hsy - bh, bw * pct, bh, Color4(0.95f, 0.22f, 0.22f, 0.95f));
            }
            float headX = 0.0f, headY = 0.0f;
            if (projectWorldToScreen(u.pos + Vec3(0, 20.5f, 0), headX, headY)) {
                float d = std::hypot(aimSX - headX, aimSY - headY);
                if (d <= 36.0f * scale && d < bestHoverDist) {
                    bestHoverDist = d;
                    hoveredUndead = &u;
                    hoveredHeadshot = true;
                }
            }
            float bodyX = 0.0f, bodyY = 0.0f;
            if (projectWorldToScreen(u.pos + Vec3(0, 11.0f, 0), bodyX, bodyY)) {
                float d = std::hypot(aimSX - bodyX, aimSY - bodyY);
                if (d < bestHoverDist) {
                    bestHoverDist = d;
                    hoveredUndead = &u;
                    hoveredHeadshot = false;
                }
            }
        }

        // Draw Tactical Circular Scope Lens Overlay, Dynamic Crosshair & Hitmarkers
        Color4 retCol = hoveredHeadshot ? Color4(1.0f, 0.28f, 0.24f)
                      : (hoveredUndead ? Color4(0.32f, 1.0f, 0.50f) : Color4(0.45f, 0.95f, 1.0f));
        float errTotal = getTotalInaccuracy();
        bool isPinpointAccurate = (errTotal <= 0.14f);

        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        if (sc.style >= 2 && scopeBlend > 0.06f && !showOverShoulderForCrate) {
            // --- FULL CIRCULAR SNIPER SCOPE LENS MASK & OPTICS ---
            float baseR = (sc.style == 4) ? ((float)screenH * 0.43f)
                        : ((sc.style == 3) ? ((float)screenH * 0.40f) : ((float)screenH * 0.35f));
            float scopeR = baseR * (1.28f - 0.28f * scopeBlend);
            float outerR = std::hypot((float)screenW, (float)screenH);
            const int SEGS = 72;

            // 1. Solid Matte Black Outer Scope Mask (covers entire screen outside circular lens!)
            glBegin(GL_TRIANGLE_STRIP);
            for (int i = 0; i <= SEGS; ++i) {
                float a = (float)i / (float)SEGS * 6.2831853f;
                float ca = std::cos(a), sa = std::sin(a);
                glColor4f(0.015f, 0.018f, 0.025f, 0.96f * scopeBlend);
                glVertex2f(aimSX + ca * scopeR, aimSY + sa * scopeR);
                glColor4f(0.01f, 0.012f, 0.018f, 0.99f * scopeBlend);
                glVertex2f(aimSX + ca * outerR, aimSY + sa * outerR);
            }
            glEnd();

            // 2. Optical Glass Lens Tint & Subtle Inner Rim Shadow
            glBegin(GL_TRIANGLE_FAN);
            glColor4f(0.10f, 0.24f, 0.30f, 0.06f * scopeBlend);
            glVertex2f(aimSX, aimSY);
            for (int i = 0; i <= SEGS; ++i) {
                float a = (float)i / (float)SEGS * 6.2831853f;
                glColor4f(0.02f, 0.05f, 0.08f, 0.42f * scopeBlend);
                glVertex2f(aimSX + std::cos(a) * scopeR, aimSY + std::sin(a) * scopeR);
            }
            glEnd();

            // 3. Machined Gunmetal Scope Bezel Rings (2 concentric rings + 12/3/6/9 o'clock notches)
            glLineWidth(3.0f);
            glBegin(GL_LINE_LOOP);
            glColor4f(0.16f, 0.19f, 0.24f, 0.95f * scopeBlend);
            for (int i = 0; i < SEGS; ++i) {
                float a = (float)i / (float)SEGS * 6.2831853f;
                glVertex2f(aimSX + std::cos(a) * (scopeR + 2.0f), aimSY + std::sin(a) * (scopeR + 2.0f));
            }
            glEnd();

            glLineWidth(1.5f);
            glBegin(GL_LINE_LOOP);
            glColor4f(0.32f, 0.78f, 0.92f, 0.55f * scopeBlend);
            for (int i = 0; i < SEGS; ++i) {
                float a = (float)i / (float)SEGS * 6.2831853f;
                glVertex2f(aimSX + std::cos(a) * (scopeR - 5.0f * scale), aimSY + std::sin(a) * (scopeR - 5.0f * scale));
            }
            glEnd();

            // 4. Curved Telemetry Arcs inside Left (Breath) & Right (Bolt Chamber Ready)
            float arcR = scopeR * 0.74f;
            float chamberPct = (boltCycleTimer > 0.0f)
                ? std::clamp(1.0f - boltCycleTimer / std::max(0.05f, getEffectiveCycleTime()), 0.0f, 1.0f)
                : 1.0f;
            glLineWidth(3.0f);
            // Left Arc Background + Hold Breath Stamina Fill
            glBegin(GL_LINE_STRIP);
            glColor4f(0.18f, 0.26f, 0.34f, 0.45f * scopeBlend);
            for (int k = 0; k <= 16; ++k) {
                float ang = 2.55f + (float)k / 16.0f * 1.18f;
                glVertex2f(aimSX + std::cos(ang) * arcR, aimSY + std::sin(ang) * arcR);
            }
            glEnd();
            glBegin(GL_LINE_STRIP);
            glColor4f(isHoldingBreath ? 0.35f : 0.45f, 0.95f, 1.0f, 0.85f * scopeBlend);
            int breathSteps = std::max(1, (int)(holdBreathStamina * 16.0f));
            for (int k = 0; k <= breathSteps; ++k) {
                float ang = 3.73f - (float)k / 16.0f * 1.18f;
                glVertex2f(aimSX + std::cos(ang) * arcR, aimSY + std::sin(ang) * arcR);
            }
            glEnd();

            // Right Arc Background + Bolt Chamber Ready Fill
            glBegin(GL_LINE_STRIP);
            glColor4f(0.18f, 0.26f, 0.34f, 0.45f * scopeBlend);
            for (int k = 0; k <= 16; ++k) {
                float ang = -0.59f + (float)k / 16.0f * 1.18f;
                glVertex2f(aimSX + std::cos(ang) * arcR, aimSY + std::sin(ang) * arcR);
            }
            glEnd();
            glBegin(GL_LINE_STRIP);
            glColor4f(chamberPct >= 0.99f ? 0.98f : 1.0f, chamberPct >= 0.99f ? 0.85f : 0.45f, 0.24f, 0.90f * scopeBlend);
            int chamSteps = std::max(1, (int)(chamberPct * 16.0f));
            for (int k = 0; k <= chamSteps; ++k) {
                float ang = 0.59f - (float)k / 16.0f * 1.18f;
                glVertex2f(aimSX + std::cos(ang) * arcR, aimSY + std::sin(ang) * arcR);
            }
            glEnd();

            // 5. Internal Precision Reticle (Duplex Stadia + Mil-Dots / Prism BDC + Accuracy Red Dot)
            float centerGap = errTotal * 26.0f * scale;
            if (sc.style == 2) {
                // Prism / LPVO Horseshoe Ring + Illuminated Chevron BDC!
                glLineWidth(2.2f);
                glBegin(GL_LINE_STRIP);
                glColor4f(1.0f, 0.26f, 0.20f, 0.92f * scopeBlend);
                for (int k = 0; k <= 20; ++k) {
                    float a = -3.70f + (float)k / 20.0f * 4.26f;
                    glVertex2f(aimSX + std::cos(a) * (20.0f * scale + centerGap * 0.4f), aimSY + std::sin(a) * (20.0f * scale + centerGap * 0.4f));
                }
                glEnd();
                // Ballistic Drop Post & 100m / 200m / 300m BDC Ticks below center
                glLineWidth(1.6f);
                glBegin(GL_LINES);
                glColor4f(0.05f, 0.06f, 0.08f, 0.90f * scopeBlend);
                glVertex2f(aimSX, aimSY + 18.0f * scale); glVertex2f(aimSX, aimSY + scopeR);
                glVertex2f(aimSX - scopeR, aimSY); glVertex2f(aimSX - 24.0f * scale, aimSY);
                glVertex2f(aimSX + 24.0f * scale, aimSY); glVertex2f(aimSX + scopeR, aimSY);
                glColor4f(0.40f, 0.95f, 1.0f, 0.85f * scopeBlend);
                for (int bdc = 1; bdc <= 4; ++bdc) {
                    float by = aimSY + bdc * 26.0f * scale;
                    float bw = (14.0f - bdc * 2.0f) * scale;
                    glVertex2f(aimSX - bw, by); glVertex2f(aimSX + bw, by);
                }
                glEnd();
            } else {
                // Precision Duplex Stadia + Mil-Dots (8x / 12x / 16x)
                glLineWidth(1.25f);
                glBegin(GL_LINES);
                glColor4f(0.04f, 0.05f, 0.07f, 0.92f * scopeBlend);
                glVertex2f(aimSX - scopeR, aimSY); glVertex2f(aimSX - centerGap, aimSY);
                glVertex2f(aimSX + centerGap, aimSY); glVertex2f(aimSX + scopeR, aimSY);
                glVertex2f(aimSX, aimSY - scopeR); glVertex2f(aimSX, aimSY - centerGap);
                glVertex2f(aimSX, aimSY + centerGap); glVertex2f(aimSX, aimSY + scopeR);
                // Mil-Dot windage & elevation ticks
                for (int m = -4; m <= 4; ++m) {
                    if (m == 0) continue;
                    float pos = m * 30.0f * scale;
                    float tLen = (std::abs(m) % 2 == 0) ? 7.0f * scale : 4.0f * scale;
                    glVertex2f(aimSX + pos, aimSY - tLen); glVertex2f(aimSX + pos, aimSY + tLen);
                    glVertex2f(aimSX - tLen, aimSY + pos); glVertex2f(aimSX + tLen, aimSY + pos);
                }
                glEnd();

                // Heavy Black Outer Stadia Posts framing the center
                glLineWidth(4.5f);
                glBegin(GL_LINES);
                glColor4f(0.03f, 0.035f, 0.05f, 0.98f * scopeBlend);
                float postStart = scopeR * 0.44f;
                glVertex2f(aimSX - scopeR, aimSY); glVertex2f(aimSX - postStart, aimSY);
                glVertex2f(aimSX + postStart, aimSY); glVertex2f(aimSX + scopeR, aimSY);
                glVertex2f(aimSX, aimSY + postStart); glVertex2f(aimSX, aimSY + scopeR);
                glEnd();
            }

            // 6. Movement Inaccuracy Indicator:
            // Crisp Solid RED DOT in dead center ONLY when stationary & settled (totalInaccuracy <= 0.14)!
            if (isPinpointAccurate) {
                float dotR = 3.2f * scale;
                glBegin(GL_TRIANGLE_FAN);
                glColor4f(1.0f, 0.14f, 0.14f, 0.98f * scopeBlend);
                glVertex2f(aimSX, aimSY);
                for (int i = 0; i <= 16; ++i) {
                    float a = (float)i / 16.0f * 6.2831853f;
                    glVertex2f(aimSX + std::cos(a) * dotR, aimSY + std::sin(a) * dotR);
                }
                glEnd();
            } else {
                // Moving/Inaccurate Blur Warning Halo
                float errR = (8.0f + errTotal * 28.0f) * scale;
                glLineWidth(2.0f);
                glBegin(GL_LINE_LOOP);
                glColor4f(1.0f, 0.42f, 0.24f, 0.72f * scopeBlend);
                for (int i = 0; i < 24; ++i) {
                    float a = (float)i / 24.0f * 6.2831853f;
                    glVertex2f(aimSX + std::cos(a) * errR, aimSY + std::sin(a) * errR);
                }
                glEnd();
            }
            glLineWidth(1.0f);

            // Clean Numeric Scope Telemetry around bottom of circular lens
            char zBuf[96];
            std::snprintf(zBuf, sizeof(zBuf), "%.1fx [Q/WHEEL DUAL-ZOOM] | %s",
                          getCurrentZoomLabelValue(),
                          isPinpointAccurate ? "ACCURATE [STOPPED]" : "MOVEMENT ERROR! STOP TO FIRE");
            UIRenderer::drawString(zBuf, aimSX - 135.0f * scale, aimSY + scopeR - 36.0f * scale, 9.2f * scale,
                                   isPinpointAccurate ? Color4(0.40f, 1.0f, 0.62f) : Color4(1.0f, 0.50f, 0.30f));
            UIRenderer::drawString(isHoldingBreath ? "BREATH HELD [STEADY]" : "[SHIFT] STEADY  |  [B] BOLT UNSCOPE: " + std::string(autoUnscopeAfterShot ? "ON" : "OFF"),
                                   aimSX - 135.0f * scale, aimSY + scopeR - 20.0f * scale, 8.6f * scale, Color4(0.84f, 0.92f, 1.0f));
        } else {
            // --- DYNAMIC CROSSHAIR + HOLO ADS HOLOGRAPHIC RING ---
            float gap = (5.0f + errTotal * 26.0f) * scale;
            float prong = 11.0f * scale;
            glLineWidth(2.0f);
            glBegin(GL_LINES);
            glColor4f(retCol.r, retCol.g, retCol.b, 0.94f);
            glVertex2f(aimSX - gap - prong, aimSY); glVertex2f(aimSX - gap, aimSY);
            glVertex2f(aimSX + gap, aimSY);         glVertex2f(aimSX + gap + prong, aimSY);
            glVertex2f(aimSX, aimSY - gap - prong); glVertex2f(aimSX, aimSY - gap);
            glVertex2f(aimSX, aimSY + gap);         glVertex2f(aimSX, aimSY + gap + prong);
            glEnd();

            // Center precision dot (tightens when ADS / stopped)
            UIRenderer::drawRect(aimSX - 1.5f, aimSY - 1.5f, 3.0f, 3.0f,
                                 isPinpointAccurate ? Color4(1.0f, 0.25f, 0.22f) : retCol);

            // 65-MOA Holographic Segmented Circle when using Holo/RedDot ADS
            if (sc.style == 1 && scopeBlend > 0.1f) {
                float hR = 26.0f * scale;
                glLineWidth(1.6f);
                glBegin(GL_LINE_LOOP);
                glColor4f(1.0f, 0.22f, 0.20f, 0.82f * scopeBlend);
                for (int i = 0; i < 32; ++i) {
                    float a = (float)i / 32.0f * 6.2831853f;
                    glVertex2f(aimSX + std::cos(a) * hR, aimSY + std::sin(a) * hR);
                }
                glEnd();
            }
            glLineWidth(1.0f);
        }

        // --- X-HITMARKER & CRIT KILL RING ---
        if (hitmarkerTimer > 0.0f) {
            float alpha = std::clamp(hitmarkerTimer / 0.22f, 0.0f, 1.0f);
            float hmIn = (7.0f + (1.0f - alpha) * 4.0f) * scale;
            float hmOut = (16.0f + (1.0f - alpha) * 6.0f) * scale;
            Color4 hmCol = hitmarkerWasHead ? Color4(1.0f, 0.22f, 0.20f, alpha) : Color4(1.0f, 0.96f, 0.85f, alpha);
            glLineWidth(hitmarkerWasHead ? 2.6f : 2.0f);
            glBegin(GL_LINES);
            glColor4f(hmCol.r, hmCol.g, hmCol.b, hmCol.a);
            glVertex2f(aimSX - hmOut, aimSY - hmOut); glVertex2f(aimSX - hmIn, aimSY - hmIn);
            glVertex2f(aimSX + hmOut, aimSY - hmOut); glVertex2f(aimSX + hmIn, aimSY - hmIn);
            glVertex2f(aimSX - hmOut, aimSY + hmOut); glVertex2f(aimSX - hmIn, aimSY + hmIn);
            glVertex2f(aimSX + hmOut, aimSY + hmOut); glVertex2f(aimSX + hmIn, aimSY + hmIn);
            glEnd();
            if (hitmarkerWasKill) {
                float kR = (22.0f + (1.0f - alpha) * 18.0f) * scale;
                glBegin(GL_LINE_LOOP);
                glColor4f(1.0f, 0.30f, 0.24f, alpha * 0.85f);
                for (int i = 0; i < 24; ++i) {
                    float a = (float)i / 24.0f * 6.2831853f;
                    glVertex2f(aimSX + std::cos(a) * kR, aimSY + std::sin(a) * kR);
                }
                glEnd();
            }
            glLineWidth(1.0f);
        }

        if (hoveredUndead) {
            float distM = Vec3::distance(playerPos, hoveredUndead->pos) / 5.0f;
            std::string rngTxt = hasRangefinder() ? (" [" + std::to_string((int)std::lround(distM)) + "m]") : "";
            UIRenderer::drawString((hoveredHeadshot ? "[HEADSHOT!]" : "[TARGET]") + rngTxt,
                                   aimSX - 46.0f * scale, aimSY - 36.0f * scale, 10.2f * scale, retCol);
        }

        // Top HUD Bar
        UIRenderer::drawRect(0, 0, (float)screenW, 56.0f * scale, Color4(0.08f, 0.11f, 0.16f, 0.95f), true, Color4(0.3f, 0.85f, 1.0f, 0.8f));

        float backBtnX = 20.0f * scale, backBtnY = 12.0f * scale, backBtnW = 105.0f * scale, backBtnH = 34.0f * scale;
        UIRenderer::drawRect(backBtnX, backBtnY, backBtnW, backBtnH, Color4(0.20f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
        UIRenderer::drawString("< MENU", backBtnX + 14.0f * scale, backBtnY + 9.0f * scale, 11.5f * scale, Color4(1.0f, 0.85f, 0.85f));

        float armBtnX = 135.0f * scale, armBtnW = 140.0f * scale;
        UIRenderer::drawRect(armBtnX, backBtnY, armBtnW, backBtnH, Color4(0.16f, 0.22f, 0.32f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawString("ARMORY SETUP", armBtnX + 14.0f * scale, backBtnY + 10.0f * scale, 10.2f * scale, Color4(1.0f, 0.90f, 0.32f));

        char topHudBuf[128];
        std::snprintf(topHudBuf, sizeof(topHudBuf), "%s [%s] | %.1fx | [RMB] ADS [TAB] CURSOR [ESC] MINIGAMES",
                      wp.name, wp.gameOrigin, getCurrentZoomLabelValue());
        UIRenderer::drawString(topHudBuf, 286.0f * scale, 18.0f * scale, 9.8f * scale, Color4(0.4f, 0.95f, 1.0f));

        // Bottom-Right Firearm Nameplate Badge (Tactical Combat HUD Style)
        float wpPlateW = 248.0f * scale, wpPlateH = 54.0f * scale;
        float wpPlateX = (float)screenW - wpPlateW - 18.0f * scale;
        float wpPlateY = (float)screenH - wpPlateH - 14.0f * scale;
        UIRenderer::drawRect(wpPlateX, wpPlateY, wpPlateW, wpPlateH, Color4(0.06f, 0.085f, 0.135f, 0.94f), true, wp.trimCol);
        UIRenderer::drawString(wp.name, wpPlateX + 12.0f * scale, wpPlateY + 8.0f * scale, 10.6f * scale, Color4(1, 1, 1));
        UIRenderer::drawString(std::string(wp.gameOrigin) + "  |  " + (wp.isFullAuto ? "AUTO" : (wp.isSemiAuto ? "SEMI" : "BOLT")) + "  |  " + sc.name,
                               wpPlateX + 12.0f * scale, wpPlateY + 29.0f * scale, 8.2f * scale, wp.trimCol);
        UIRenderer::drawString("ENDLESS W" + std::to_string(currentWave) + " | KILLS:" + std::to_string(killsCount) + " | PTS:" + std::to_string(score),
                               755.0f * scale, 18.0f * scale, 11.2f * scale, Color4(0.35f, 1.0f, 0.50f));

        // Base Barricade HP Meter
        float barPct = (float)barricadeHp / (float)MAX_BARRICADE_HP;
        UIRenderer::drawString("BASE:", 1005.0f * scale, 19.0f * scale, 10.5f * scale, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawMeter(1050.0f * scale, 16.0f * scale, 105.0f * scale, 22.0f * scale, barPct, (barPct > 0.4f) ? Color4(0.2f, 0.85f, 0.4f) : Color4(0.9f, 0.2f, 0.2f));
        UIRenderer::drawString(std::to_string(barricadeHp) + "/" + std::to_string(MAX_BARRICADE_HP), 1165.0f * scale, 19.0f * scale, 10.5f * scale, Color4(1, 1, 1));

        // Live Rear-View Radar on Watchtower (Top-Right)
        float radW = 225.0f * scale, radH = 114.0f * scale;
        float radX = (float)screenW - radW - 18.0f * scale, radY = 64.0f * scale;
        UIRenderer::drawRect(radX, radY, radW, radH, Color4(0.05f, 0.09f, 0.14f, 0.94f), true,
                             (magAmmo == 0 && reserveAmmo == 0) ? Color4(1.0f, 0.30f, 0.28f) : Color4(0.35f, 0.90f, 0.55f));
        UIRenderer::drawString("TOWER DECK & REAR CRATE", radX + 10.0f * scale, radY + 6.0f * scale, 9.8f * scale, Color4(0.96f, 0.82f, 0.28f));

        auto mapToRadarX = [&](float wz) { return radX + radW * 0.5f + (wz / 190.0f) * (radW * 0.42f); };
        auto mapToRadarY = [&](float wx) {
            float u = (wx - (-450.0f)) / ((-240.0f) - (-450.0f));
            return radY + radH - 22.0f * scale - std::clamp(u, 0.0f, 1.0f) * (radH - 46.0f * scale);
        };
        float pRadX = mapToRadarX(playerPos.z), pRadY = mapToRadarY(playerPos.x);
        UIRenderer::drawRect(pRadX - 4.0f * scale, pRadY - 4.0f * scale, 8.0f * scale, 8.0f * scale, Color4(0.35f, 0.95f, 1.0f), true, Color4(1, 1, 1));

        if (hasAmmoCrate) {
            float cRadX = mapToRadarX(ammoCratePos.z), cRadY = mapToRadarY(ammoCratePos.x);
            UIRenderer::drawRect(cRadX - 5.0f * scale, cRadY - 5.0f * scale, 10.0f * scale, 10.0f * scale, Color4(0.25f, 1.0f, 0.45f), true, Color4(1.0f, 0.92f, 0.25f));
            float dx = ammoCratePos.x - playerPos.x, dz = ammoCratePos.z - playerPos.z;
            std::string dirGuide = "PRESS ";
            if (dx < -10.0f) dirGuide += "[S] BACK "; else if (dx > 10.0f) dirGuide += "[W] FWD ";
            if (dz < -12.0f) dirGuide += "+ [A] LEFT"; else if (dz > 12.0f) dirGuide += "+ [D] RIGHT";
            UIRenderer::drawString(dirGuide, radX + 10.0f * scale, radY + radH - 16.0f * scale, 9.0f * scale, Color4(0.35f, 1.0f, 0.52f));
        } else {
            UIRenderer::drawString("NEXT CRATE: " + std::to_string((int)std::ceil(ammoCrateRespawnTimer)) + "S",
                                   radX + 12.0f * scale, radY + radH - 16.0f * scale, 9.0f * scale, Color4(0.85f, 0.88f, 0.95f));
        }

        // Bottom Tactical Sniper HUD: Custom Magazine Counter & Bar + Reload Progress
        float hudW = 860.0f * scale, hudH = 92.0f * scale;
        float hudX = ((float)screenW - hudW) * 0.5f, hudY = (float)screenH - hudH - 10.0f * scale;
        UIRenderer::drawRect(hudX, hudY, hudW, hudH, Color4(0.06f, 0.09f, 0.14f, 0.96f), true,
                             isReloading ? Color4(1.0f, 0.82f, 0.24f) : (magAmmo == 0 ? Color4(1.0f, 0.28f, 0.25f) : Color4(0.35f, 0.88f, 1.0f)));

        UIRenderer::drawString("CUSTOM MAG:", hudX + 16.0f * scale, hudY + 12.0f * scale, 11.0f * scale, Color4(0.96f, 0.82f, 0.28f));
        if (cap <= 16) {
            for (int b = 0; b < cap; b++) {
                float bx = hudX + (122.0f + b * (180.0f / std::max(6, cap))) * scale;
                float bw = std::max(6.0f, 150.0f / std::max(6, cap)) * scale;
                bool loaded = (b < magAmmo);
                UIRenderer::drawRect(bx, hudY + 10.0f * scale, bw, 22.0f * scale,
                                     loaded ? Color4(0.96f, 0.78f, 0.20f, 0.98f) : Color4(0.14f, 0.16f, 0.20f, 0.85f),
                                     true, loaded ? Color4(1.0f, 0.95f, 0.55f) : Color4(0.35f, 0.38f, 0.42f));
            }
        } else {
            UIRenderer::drawMeter(hudX + 122.0f * scale, hudY + 10.0f * scale, 185.0f * scale, 22.0f * scale,
                                  (float)magAmmo / (float)cap, Color4(0.96f, 0.78f, 0.20f));
        }

        std::string resText = "MAG: " + std::to_string(magAmmo) + "/" + std::to_string(cap) +
                              "  |  RESERVE: " + std::to_string(reserveAmmo) + "/" + std::to_string(maxReserveAmmo);
        UIRenderer::drawString(resText, hudX + 325.0f * scale, hudY + 13.0f * scale, 12.0f * scale,
                               (reserveAmmo > 0) ? Color4(0.45f, 0.96f, 1.0f) : Color4(1.0f, 0.35f, 0.30f));

        float relBtnX = hudX + hudW - 190.0f * scale, relBtnY = hudY + 8.0f * scale;
        bool canRel = (!isReloading && magAmmo < cap && reserveAmmo > 0);
        UIRenderer::drawRect(relBtnX, relBtnY, 174.0f * scale, 30.0f * scale,
                             canRel ? Color4(0.18f, 0.48f, 0.26f, 0.96f) : Color4(0.16f, 0.18f, 0.22f, 0.85f),
                             true, canRel ? Color4(0.42f, 1.0f, 0.55f) : Color4(0.45f, 0.48f, 0.52f));
        UIRenderer::drawString(isReloading ? "RELOADING..." : "RELOAD RIFLE [R]", relBtnX + 16.0f * scale, relBtnY + 8.0f * scale, 10.8f * scale, Color4(1, 1, 1));

        UIRenderer::drawString(getReloadStageDescription(), hudX + 16.0f * scale, hudY + 44.0f * scale, 10.6f * scale,
                               isReloading ? Color4(1.0f, 0.88f, 0.30f) : (magAmmo == 0 ? Color4(1.0f, 0.38f, 0.32f) : Color4(0.40f, 0.98f, 0.55f)));
        if (isReloading) {
            float prog = std::clamp(reloadTimer / std::max(0.1f, currentReloadDuration), 0.0f, 1.0f);
            UIRenderer::drawMeter(hudX + 545.0f * scale, hudY + 42.0f * scale, 295.0f * scale, 16.0f * scale, prog, Color4(1.0f, 0.78f, 0.22f));
        }

        std::string crateHint = hasAmmoCrate
            ? "TOWER Y=148 (300M RANGE) | [W/S/A/D] MOVE ON TOWER | [RMB] LOCK MOUSE+SCOPE | [V] OTS VIEW | GREEN CRATE BEHIND YOU!"
            : "TOWER Y=148 (300M RANGE) | [W/S/A/D] MOVE | [RMB] LOCK MOUSE+SCOPE | NEXT CRATE: " + std::to_string((int)std::ceil(ammoCrateRespawnTimer)) + "S";
        UIRenderer::drawString(crateHint, hudX + 16.0f * scale, hudY + 68.0f * scale, 9.2f * scale, Color4(0.82f, 0.92f, 1.0f));

        if (hasAmmoCrate) {
            float csx = 0.0f, csy = 0.0f;
            if (projectWorldToScreen(ammoCratePos + Vec3(0, ammoCrateDropY + 14.0f, 0), csx, csy)) {
                UIRenderer::drawString("[AMMO CRATE - WALK HERE (S/A/D)]", csx - 85.0f * scale, csy - 14.0f * scale, 10.2f * scale, Color4(0.35f, 1.0f, 0.50f));
            }
        }

        for (const auto& ft : floatingTexts) {
            float sx = 0.0f, sy = 0.0f;
            if (projectWorldToScreen(ft.worldPos, sx, sy)) {
                UIRenderer::drawString(ft.text, sx - 35.0f * scale, sy, 11.0f * scale, ft.color);
            }
        }

        // Defeat Modal (Endless Mode — No Coin Rewards)
        if (isGameOver) {
            float modalW = 460.0f * scale, modalH = 240.0f * scale;
            float mx = ((float)screenW - modalW) * 0.5f, my = ((float)screenH - modalH) * 0.5f;
            UIRenderer::drawRect(mx, my, modalW, modalH, Color4(0.14f, 0.08f, 0.08f, 0.98f), true, Color4(0.95f, 0.25f, 0.25f));
            UIRenderer::drawString("WATCHTOWER BASE BREACHED!", mx + 82.0f * scale, my + 28.0f * scale, 18.0f * scale, Color4(1.0f, 0.3f, 0.3f));
            UIRenderer::drawString("ENDLESS WAVE REACHED: " + std::to_string(currentWave), mx + 125.0f * scale, my + 60.0f * scale, 12.0f * scale, Color4(0.55f, 0.95f, 1.0f));
            UIRenderer::drawString("KILLS: " + std::to_string(killsCount) + "  |  HEADSHOTS: " + std::to_string(headshotsCount), mx + 100.0f * scale, my + 86.0f * scale, 12.0f * scale, Color4(1, 1, 1));
            UIRenderer::drawString("FINAL SCORE: " + std::to_string(score) + " PTS", mx + 140.0f * scale, my + 114.0f * scale, 13.0f * scale, Color4(1.0f, 0.85f, 0.2f));

            float retryX = mx + (modalW - 180.0f * scale) * 0.5f, retryY = my + modalH - 56.0f * scale;
            UIRenderer::drawRect(retryX, retryY, 180.0f * scale, 38.0f * scale, Color4(0.65f, 0.15f, 0.15f, 0.95f), true, Color4(1.0f, 0.4f, 0.4f));
            UIRenderer::drawString("RE-EQUIP ARMORY", retryX + 26.0f * scale, retryY + 11.0f * scale, 12.0f * scale, Color4(1, 1, 1));
        }
    }

    bool handleClick(int mouseX, int mouseY, int screenW, int screenH, SoundSynthesizer* audio) {
        if (isLoadoutPhase) {
            return handleLoadoutClick(mouseX, mouseY, screenW, screenH, audio);
        }

        float scale = std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);

        if (!isAimMouseLocked()) {
            float backBtnX = 20.0f * scale, backBtnY = 12.0f * scale, backBtnW = 105.0f * scale, backBtnH = 34.0f * scale;
            if (mouseX >= backBtnX && mouseX <= backBtnX + backBtnW && mouseY >= backBtnY && mouseY <= backBtnY + backBtnH) {
                releaseMouseLock();
                return true;
            }
            float armBtnX = 135.0f * scale, armBtnW = 140.0f * scale;
            if (mouseX >= armBtnX && mouseX <= armBtnX + armBtnW && mouseY >= backBtnY && mouseY <= backBtnY + backBtnH) {
                releaseMouseLock();
                isLoadoutPhase = true;
                if (audio) audio->playChip();
                return false;
            }

            float hudW = 860.0f * scale, hudH = 92.0f * scale;
            float hudX = ((float)screenW - hudW) * 0.5f, hudY = (float)screenH - hudH - 10.0f * scale;
            float relBtnX = hudX + hudW - 190.0f * scale, relBtnY = hudY + 8.0f * scale;
            if (mouseX >= relBtnX && mouseX <= relBtnX + 174.0f * scale && mouseY >= relBtnY && mouseY <= relBtnY + 30.0f * scale) {
                startReload(audio);
                return false;
            }
        }

        if (isGameOver) {
            releaseMouseLock();
            float modalW = 460.0f * scale, modalH = 240.0f * scale;
            float mx = ((float)screenW - modalW) * 0.5f, my = ((float)screenH - modalH) * 0.5f;
            float retryX = mx + (modalW - 180.0f * scale) * 0.5f, retryY = my + modalH - 56.0f * scale;
            if (mouseX >= retryX && mouseX <= retryX + 180.0f * scale && mouseY >= retryY && mouseY <= retryY + 38.0f * scale) {
                init(upgrades);
                return false;
            }
            return false;
        }

        shootBolt(mouseX, mouseY, screenW, screenH, audio);
        return false;
    }
};

} // namespace MedievalTD
