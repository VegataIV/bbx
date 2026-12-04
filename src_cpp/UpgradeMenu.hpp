#pragma once

#include "Common.hpp"
#include "UI.hpp"
#include "UpgradeManager.hpp"
#include "SkinShop.hpp"
#include <string>
#include <vector>
#include <algorithm>

namespace MedievalTD {

class UpgradeMenuView {
public:
    enum class MenuAction {
        None,
        BackToMainMenu
    };

    int mainTab = 0; // 0 = WALL & GENERALS, 1 = ELITE TROOPS, 2 = SQUAD & COST, 3 = ULTIMATE VAULT, 4 = GEAR CHESTS, 5 = COIN BAZAAR, 6 = SKINS & RELICS
    int troopFilter = 0; // Tab 1 filter: 0 = ALL, 1 = 5 ON SALE, 2 = ECONOMY (24), 3 = COMBAT ELITES, 4 = OWNED, 5 = UNOWNED
    int squadScrollRow = 0;
    int hoverX = 0;
    int hoverY = 0;
    std::string bazaarToast;
    float bazaarToastUntil = -99.0f;
    bool bazaarToastOk = true;

    static constexpr float SIDEBAR_X = 16.0f;
    static constexpr float SIDEBAR_Y = 80.0f;
    static constexpr float SIDEBAR_W = 216.0f;
    static constexpr float CONTENT_X = 248.0f;

    static std::string formatHMS(int totalSec) {
        int s = std::max(0, totalSec);
        int h = s / 3600;
        int m = (s % 3600) / 60;
        int sec = s % 60;
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, sec);
        return std::string(buf);
    }

    void handleMouseMove(int mx, int my) {
        hoverX = mx;
        hoverY = my;
    }

    struct SquadItem {
        UnitType type;
        std::string name;
        std::string role;
    };

    static std::vector<SquadItem> getCoreRosterCatalog() {
        static const SquadItem kCoreRoster[] = {
            { UnitType::Knight,              "Kingdom Knight",        "Melee Frontline" },
            { UnitType::Miner,               "Gold Ore Miner",        "Ore Harvester (80G/trip)" },
            { UnitType::GoldCaravan,         "Dwarven Gold Caravan",  "Fast Armored Wagon (180G)" },
            { UnitType::TreasuryMint,        "Royal Mint Steward",    "+95G/6s Mint & Hauler Haste" },
            { UnitType::ArcaneAirship,       "Arcane Harvest Balloon", "Aerial Ore Harvester (220G)" },
            { UnitType::HeavyKnight,         "Heavy Tower Knight",    "Armored Taunt Tank" },
            { UnitType::ExplosiveBarrel,     "Powder Keg (35m)",      "2,000 DMG Blast Trap" },
            { UnitType::Crossbowman,         "Royal Arbalestier",     "Ranged DPS" },
            { UnitType::Priest,              "Holy Light Priest",     "Healer / Smite" },
            { UnitType::IceMage,             "Frost Archmage",        "Ranged Slow CC" },
            { UnitType::Paladin,             "Crusader Paladin",      "Holy Bruiser" },
            { UnitType::Pyromancer,          "Pyromancer Mage",       "Naphtha AoE Splash" },
            { UnitType::StandardBearer,      "Royal Bannerman",       "+50% DMG / +25% SPD" },
            { UnitType::Halberdier,          "Imperial Halberdier",   "Anti-Cavalry Polearm" },
            { UnitType::BattleMedic,         "Field Combat Medic",    "AoE Heal Flasks" },
            { UnitType::Cannonball,          "Siege Artillery",       "Long-Range Bombard" },
            { UnitType::MountedKnight,       "Royal Cavalry",         "Fast Shock Charger" },
            { UnitType::Assassin,            "Shadow Assassin",       "High-Crit Striker" },
            { UnitType::TempestMage,         "Tempest Archmage",      "Chain Lightning AoE" },
            { UnitType::ShieldSmith,         "Runesmith Enchanter",   "+Armor & Wall Repair" },
            { UnitType::WarDrummer,          "Royal War Drummer",     "+45% ATK / +35% Spd" },
            { UnitType::Shieldbreaker,       "Shieldbreaker",         "Heavy Armor Shred" },
            { UnitType::AegisKnight,         "Aegis Guardian",        "50% DMG Reduction Dome" },
            { UnitType::Alchemist,           "Grand Alchemist",       "Heal Vapor & Acid" },
            { UnitType::SunCleric,           "Sunfire Cleric",        "Solar Ranged Burst" },
            { UnitType::Bannerman,           "March Herald",          "+50% Move Spd Aura" },
            { UnitType::Chaplain,            "Exorcist Chaplain",     "Cleanse & Holy Bless" },
            { UnitType::SupplyQuartermaster, "Quartermaster Mule",    "+75 HP Rations & +40G Drop" },
            { UnitType::Ballista,            "Repeater Ballista",     "Rapid Siege Piercer" },
            { UnitType::SupportThrower,      "Holy Grenadier",        "Heal & 2.5s Stun" },
            { UnitType::SentinelWarden,      "Sentinel Warden",       "Fortress Defender" },
            { UnitType::SkyRider,            "Sky Griffin Rider",     "Aerial Ranged Unit" },
            { UnitType::Valkyrie,            "Winged Valkyrie",       "Elite Aerial Striker" }
        };
        return std::vector<SquadItem>(std::begin(kCoreRoster), std::end(kCoreRoster));
    }

    static std::vector<SquadItem> getRecruitCatalog() {
        std::vector<SquadItem> out = getCoreRosterCatalog();
        for (const auto& sp : GetExtraTroopSpecs()) {
            if (sp.type == UnitType::ColossusCyclops) continue; // Strictly unlocked at Stage 5-1+
            out.push_back({ sp.type, sp.unitName, sp.category == CardCategory::Ranged ? "Specialist Ranged"
                                                 : (sp.category == CardCategory::Siege ? "Specialist Siege"
                                                 : (sp.category == CardCategory::Support ? "Specialist Support" : "Specialist Melee")) });
        }
        return out;
    }

    static std::vector<SquadItem> getOwnedSquadItems(const UpgradeManager& upgrades) {
        std::vector<SquadItem> out;
        for (const auto& item : getRecruitCatalog()) {
            if (upgrades.isSupportUnlocked(item.type)) {
                out.push_back(item);
            }
        }
        for (const auto& usp : GetUltimateTroopSpecs()) {
            if (upgrades.isSupportUnlocked(usp.type)) {
                out.push_back({ usp.type, usp.fullTitle, "Sacrifice " + std::to_string(usp.sacrificeCount) + "x " + usp.sacBaseName });
            }
        }
        return out;
    }

    struct SupportCardInfo {
        UnitType type;
        std::string name;
        std::string role;
        std::string desc;
        int cost;
    };

    static std::vector<SupportCardInfo> getShopTroopCatalog() {
        std::vector<SupportCardInfo> out;
        out.push_back({ UnitType::HeroChronoTraveler, "Chrono Sovereign E [FUTURE GENERAL]",
                        "[85,000 HP | 260 ARM | 620 DMG | 195u RANGED | 80% AP | 30-60s BUNNY GACHA]",
                        "Future Archmage! Spatial Pull + Time-Stop + 30-60s Gacha Summon (Gift Box, Bunny Soldier/Miner).",
                        UpgradeManager::CHRONO_GENERAL_PRICE });
        for (const auto& sp : GetExtraTroopSpecs()) {
            if (sp.shopCoinPrice <= 0) continue;
            char statLine[128];
            std::snprintf(statLine, sizeof(statLine), "[%d HP | %d ARM | %d DMG | %.0fu RNG%s%s]",
                          (int)sp.maxHp, (int)sp.armor, (int)sp.damage, sp.range,
                          sp.isFlying ? " | AERIAL" : "", sp.healsAllies ? " | BUFF+HEAL" : "");
            out.push_back({ sp.type, sp.unitName, statLine, sp.roleDesc, sp.shopCoinPrice });
        }
        out.push_back({ UnitType::GoldCaravan,   "Dwarven Gold Caravan",   "[ECONOMY - 180G WAGON]",    "Fast armored cart hauling 180G ore per Gear-Lift trip!", 180 });
        out.push_back({ UnitType::TreasuryMint,  "Royal Mint Steward",     "[ECONOMY - +40G/13.5S MINT]", "Mints +40G/13.5s & boosts Miner/Caravan speed +35%!", 300 });
        out.push_back({ UnitType::ArcaneAirship, "Arcane Harvest Balloon", "[ECONOMY - AERIAL 220G]", "Levitates over battle & beams +220G ore nonstop!", 150 });
        return out;
    }

    std::vector<SupportCardInfo> getFilteredShopTroops(const UpgradeManager& upgrades) const {
        auto all = getShopTroopCatalog();
        if (upgrades.isNenePossessed) {
            all.erase(std::remove_if(all.begin(), all.end(), [](const SupportCardInfo& it) {
                return it.type == UnitType::HeroChronoTraveler;
            }), all.end());
        }
        if (troopFilter == 0) return all;
        std::vector<SupportCardInfo> out;
        for (const auto& it : all) {
            bool owned = upgrades.isSupportUnlocked(it.type);
            bool isEco = GetUnitKuroRoleInfo(it.type).isEconomy;
            int disc = upgrades.getShopDiscountPct(it.type);
            if (troopFilter == 1 && disc <= 0) continue;
            if (troopFilter == 2 && !isEco) continue;
            if (troopFilter == 3 && isEco) continue;
            if (troopFilter == 4 && !owned) continue;
            if (troopFilter == 5 && owned) continue;
            out.push_back(it);
        }
        return out;
    }

    struct ShopGridLayout {
        float startX, startY, cardW, cardH, gapX, gapY, availW;
        int cols, visRows;
        float sbX;
    };

    static ShopGridLayout computeShopGridLayout(int screenW, int screenH) {
        ShopGridLayout L{};
        L.startX = CONTENT_X;
        L.startY = 148.0f;
        L.gapX = 10.0f;
        L.gapY = 10.0f;
        L.sbX = (float)screenW - 68.0f;
        L.availW = std::max(460.0f, L.sbX - L.startX - 12.0f);
        L.cols = std::clamp((int)((L.availW + L.gapX) / 138.0f), 4, 8);
        L.cardW = (L.availW - (float)(L.cols - 1) * L.gapX) / (float)L.cols;
        L.cardH = 152.0f;
        L.visRows = std::max(2, (int)((screenH - L.startY - 16.0f) / (L.cardH + L.gapY)));
        return L;
    }

    struct BazaarGridLayout {
        float startX, startY, cardW, cardH, gapX, gapY, availW, sbX;
        int cols, visRows;
    };

    static BazaarGridLayout computeBazaarGridLayout(int screenW, int screenH) {
        BazaarGridLayout B{};
        B.startX = CONTENT_X;
        B.startY = 146.0f;
        B.gapX = 10.0f;
        B.gapY = 10.0f;
        B.sbX = (float)screenW - 68.0f;
        B.availW = std::max(540.0f, B.sbX - B.startX - 12.0f);
        B.cols = std::clamp((int)((B.availW + B.gapX) / 168.0f), 4, 6);
        B.cardW = (B.availW - (float)(B.cols - 1) * B.gapX) / (float)B.cols;
        B.cardH = 168.0f;
        B.visRows = std::max(2, (int)((screenH - B.startY - 14.0f) / (B.cardH + B.gapY)));
        return B;
    }

    static void drawUnitAvatarThumb(UnitType t, float x, float y, float sz, int screenW, int screenH, SkinShopView& shop) {
        UnitRoleInfo rInfo = GetUnitKuroRoleInfo(t);
        GLuint tex = shop.getOrBakeSoldierAvatarTex(t, screenW, screenH);
        UIRenderer::drawRect(x, y, sz, sz, Color4(0.05f, 0.08f, 0.13f, 0.98f), true, rInfo.color);
        if (tex != 0) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, tex);
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 1.0f); glVertex2f(x + 1.0f, y + 1.0f);
            glTexCoord2f(1.0f, 1.0f); glVertex2f(x + sz - 1.0f, y + 1.0f);
            glTexCoord2f(1.0f, 0.0f); glVertex2f(x + sz - 1.0f, y + sz - 1.0f);
            glTexCoord2f(0.0f, 0.0f); glVertex2f(x + 1.0f, y + sz - 1.0f);
            glEnd();
            glBindTexture(GL_TEXTURE_2D, 0);
            glDisable(GL_TEXTURE_2D);
        } else {
            SkinShopView::drawUnitMiniAvatar(t, x, y, sz, rInfo.color);
        }
    }

    void handleMouseWheel(short delta, SkinShopView* shop = nullptr) {
        if (mainTab == 6 && shop) {
            shop->handleSkinsEmbeddedWheel(delta);
            return;
        }
        if ((mainTab >= 1 && mainTab <= 3) || mainTab == 5) {
            if (delta > 0) squadScrollRow = std::max(0, squadScrollRow - 1);
            else if (delta < 0) squadScrollRow++;
        }
    }

    MenuAction handleClick(int mx, int my, int screenW, int screenH, UpgradeManager& upgrades, SkinShopView& shop, SoundSynthesizer* audio = nullptr) {
        if (shop.gachaModalOpen) {
            shop.handleGachaModalClick(mx, my, screenW, screenH, audio);
            return MenuAction::None;
        }
        if (shop.skinGachaModalOpen) {
            shop.handleSkinsEmbeddedClick(mx, my, screenW, screenH, upgrades, audio, CONTENT_X);
            return MenuAction::None;
        }

        // Back Button in Top-Left
        if (mx >= 24 && mx <= 184 && my >= 18 && my <= 54) {
            if (audio) audio->playChip();
            return MenuAction::BackToMainMenu;
        }

        // 7 Vertical Navigation Tabs on Left Sidebar
        for (int t = 0; t < 7; t++) {
            float tx = SIDEBAR_X + 10.0f;
            float ty = SIDEBAR_Y + 28.0f + (float)t * 48.0f;
            float tw = SIDEBAR_W - 20.0f;
            float th = 42.0f;
            if (mx >= tx && mx <= tx + tw && my >= ty && my <= ty + th) {
                mainTab = t;
                squadScrollRow = 0;
                if (t == 5) upgrades.syncDailyBazaarRollover(false);
                if (t == 6) {
                    shop.standaloneGearMode = false;
                    shop.showMilestoneTab = false;
                    shop.showShopTroopsTab = false;
                    shop.showGachaTab = false;
                    shop.showEquipTab = false;
                }
                if (audio) audio->playChip();
                return MenuAction::None;
            }
        }

        if (mainTab == 6) {
            shop.handleSkinsEmbeddedClick(mx, my, screenW, screenH, upgrades, audio, CONTENT_X);
            return MenuAction::None;
        }

        if (mainTab == 4) {
            if (shop.gachaFilterModalOpen) {
                shop.handleGachaFilterModalClick(mx, my, screenW, screenH, upgrades, audio);
                return MenuAction::None;
            }
            shop.handleGearChestsClick(mx, my, screenW, screenH, upgrades, audio, CONTENT_X);
            return MenuAction::None;
        }

        if (mainTab == 5) {
            upgrades.syncDailyBazaarRollover(false);
            BazaarGridLayout B = computeBazaarGridLayout(screenW, screenH);
            int totalRows = std::max(1, (UpgradeManager::DAILY_BAZAAR_COUNT + B.cols - 1) / B.cols);
            int maxScroll = std::max(0, totalRows - B.visRows);
            squadScrollRow = std::clamp(squadScrollRow, 0, maxScroll);

            if (mx >= B.sbX && mx <= B.sbX + 46.0f) {
                if (my >= B.startY && my <= B.startY + 42.0f) {
                    if (squadScrollRow > 0) squadScrollRow--;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
                if (my >= B.startY + 56.0f && my <= B.startY + 98.0f) {
                    if (squadScrollRow < maxScroll) squadScrollRow++;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }

            for (int r = 0; r < B.visRows; r++) {
                int rowIdx = squadScrollRow + r;
                if (rowIdx >= totalRows) break;
                for (int c = 0; c < B.cols; c++) {
                    int idx = rowIdx * B.cols + c;
                    if (idx >= UpgradeManager::DAILY_BAZAAR_COUNT) break;
                    float cx = B.startX + (float)c * (B.cardW + B.gapX);
                    float cy = B.startY + (float)r * (B.cardH + B.gapY);
                    if (mx >= cx && mx <= cx + B.cardW && my >= cy && my <= cy + B.cardH) {
                        std::string msg;
                        if (upgrades.buyDailyBazaarOffer(idx, msg)) {
                            bazaarToast = msg;
                            bazaarToastOk = true;
                            if (audio) audio->playGold();
                        } else {
                            bazaarToast = msg;
                            bazaarToastOk = false;
                            if (audio) audio->playChip();
                        }
                        bazaarToastUntil = shop.animClock + 4.5f;
                        return MenuAction::None;
                    }
                }
            }
            return MenuAction::None;
        }

        if (mainTab == 0) {
            float startX = CONTENT_X;
            float startY = 92.0f;
            float fullW = std::max(540.0f, (float)screenW - CONTENT_X - 24.0f);
            float wallCardW = (fullW - 20.0f) * 0.5f;
            float cardH = 104.0f;

            for (size_t i = 0; i < upgrades.options.size() && i < 2; i++) {
                float cx = startX + (float)i * (wallCardW + 20.0f);
                float btnW = 164.0f, btnH = 34.0f;
                float btnX = cx + wallCardW - btnW - 14.0f;
                float btnY = startY + cardH - btnH - 10.0f;
                if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                    if (i == 0 && upgrades.options[0].level >= 10 && !upgrades.isCastleBreakthrough && upgrades.canBreakthrough()) {
                        if (upgrades.performBreakthrough() && audio) audio->playGold();
                    } else if (upgrades.purchaseUpgrade(i)) {
                        if (audio) audio->playGold();
                    } else if (audio) {
                        audio->playChip();
                    }
                    return MenuAction::None;
                }
            }

            // Card #6 (i == 5, row 2 col 1): Non-Story Chrono General purchasable for 200M Coins (hidden/locked while Vladrik possesses Nene)
            if (!upgrades.isNenePossessed && !upgrades.isGeneralUnlocked(UnitType::HeroChronoTraveler)) {
                float secY = startY + cardH + 16.0f;
                float gStartY = secY + 38.0f;
                float gCardW = (fullW - 24.0f) * 0.5f;
                float gCardH = 78.0f;
                float cx = startX + gCardW + 24.0f;
                float cy = gStartY + 2 * (gCardH + 8.0f);
                if (mx >= cx && mx <= cx + gCardW && my >= cy && my <= cy + gCardH) {
                    if (upgrades.buySupport(UnitType::HeroChronoTraveler) && audio) audio->playGold();
                    else if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
        } else if (mainTab == 1) {
            upgrades.refreshShopSales(false);
            // Tactical Shop Filter Pills (ALL | 5 ON SALE | ECO | COMBAT | OWNED | UNOWNED) + [REROLL SALES]
            float fY = 114.0f, fW = 94.0f, fH = 22.0f;
            for (int f = 0; f < 6; f++) {
                float fx = CONTENT_X + (float)f * (fW + 6.0f);
                if (mx >= fx && mx <= fx + fW && my >= fY && my <= fY + fH) {
                    troopFilter = f;
                    squadScrollRow = 0;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }
            float rerollW = 142.0f;
            float rerollX = (float)screenW - 24.0f - rerollW;
            if (mx >= rerollX && mx <= rerollX + rerollW && my >= fY && my <= fY + fH) {
                upgrades.refreshShopSales(true);
                upgrades.saveGame();
                if (audio) audio->playGold();
                return MenuAction::None;
            }

            auto cards = getFilteredShopTroops(upgrades);
            ShopGridLayout G = computeShopGridLayout(screenW, screenH);
            int totalRows = std::max(1, ((int)cards.size() + G.cols - 1) / G.cols);
            int maxScroll = std::max(0, totalRows - G.visRows);
            squadScrollRow = std::clamp(squadScrollRow, 0, maxScroll);

            if (mx >= G.sbX && mx <= G.sbX + 46.0f) {
                if (my >= G.startY && my <= G.startY + 42.0f) {
                    if (squadScrollRow > 0) squadScrollRow--;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
                if (my >= G.startY + 52.0f && my <= G.startY + 94.0f) {
                    if (squadScrollRow < maxScroll) squadScrollRow++;
                    if (audio) audio->playChip();
                    return MenuAction::None;
                }
            }

            for (int r = 0; r < G.visRows; r++) {
                int rowIdx = squadScrollRow + r;
                if (rowIdx >= totalRows) break;
                for (int c = 0; c < G.cols; c++) {
                    int idx = rowIdx * G.cols + c;
                    if (idx >= (int)cards.size()) break;
                    float cx = G.startX + (float)c * (G.cardW + G.gapX);
                    float cy = G.startY + (float)r * (G.cardH + G.gapY);
                    if (mx >= cx && mx <= cx + G.cardW && my >= cy && my <= cy + G.cardH) {
                        if (!upgrades.isSupportUnlocked(cards[idx].type)) {
                            if (upgrades.buySupport(cards[idx].type) && audio) audio->playGold();
                            else if (audio) audio->playChip();
                        } else if (audio) {
                            audio->playChip();
                        }
                        return MenuAction::None;
                    }
                }
            }
        } else if (mainTab == 2) {
            auto items = getOwnedSquadItems(upgrades);
            int totalRows = std::max(1, ((int)items.size() + 1) / 2);
            float startX = CONTENT_X;
            float startY = 136.0f;
            float cardW = std::max(280.0f, ((float)screenW - CONTENT_X - 96.0f - 20.0f) * 0.5f);
            float cardH = 84.0f;
            float gapX = 20.0f;
            float gapY = 12.0f;
            int visRows = std::max(1, (int)((screenH - startY - 24.0f) / (cardH + gapY)));
            int maxScroll = std::max(0, totalRows - visRows);
            squadScrollRow = std::clamp(squadScrollRow, 0, maxScroll);

            // Scroll buttons on right edge
            float sbX = (float)screenW - 76.0f;
            if (mx >= sbX && mx <= sbX + 52.0f) {
                if (my >= startY && my <= startY + 42.0f) {
                    if (squadScrollRow > 0) squadScrollRow--;
                    return MenuAction::None;
                }
                if (my >= startY + 52.0f && my <= startY + 94.0f) {
                    if (squadScrollRow < maxScroll) squadScrollRow++;
                    return MenuAction::None;
                }
            }

            for (int r = 0; r < visRows; r++) {
                int rowIdx = squadScrollRow + r;
                if (rowIdx >= totalRows) break;
                for (int c = 0; c < 2; c++) {
                    int idx = rowIdx * 2 + c;
                    if (idx >= (int)items.size()) break;
                    float cx = startX + (float)c * (cardW + gapX);
                    float cy = startY + (float)r * (cardH + gapY);

                    float minusX = cx + cardW - 146.0f;
                    float plusX  = cx + cardW - 52.0f;
                    float btnY   = cy + 24.0f;
                    float btnS   = 36.0f;

                    if (my >= btnY && my <= btnY + btnS) {
                        if (mx >= minusX && mx <= minusX + btnS) {
                            upgrades.adjustUnitDeployCount(items[idx].type, -1);
                            if (audio) audio->playChip();
                            return MenuAction::None;
                        }
                        if (mx >= plusX && mx <= plusX + btnS) {
                            upgrades.adjustUnitDeployCount(items[idx].type, +1);
                            if (audio) audio->playChip();
                            return MenuAction::None;
                        }
                    }
                }
            }
        } else if (mainTab == 3) {
            const auto& ultSpecs = GetUltimateTroopSpecs();
            float startX = CONTENT_X;
            float startY = 120.0f;
            float cardW = std::max(280.0f, ((float)screenW - CONTENT_X - 24.0f - 24.0f) * 0.5f);
            float cardH = 148.0f;
            float gapX = 24.0f;
            float gapY = 14.0f;
            int totalRows = ((int)ultSpecs.size() + 1) / 2;
            int maxVisRows = 3;
            squadScrollRow = std::clamp(squadScrollRow, 0, std::max(0, totalRows - maxVisRows));

            for (int r = 0; r < maxVisRows; r++) {
                int dataRow = squadScrollRow + r;
                if (dataRow >= totalRows) break;
                for (int c = 0; c < 2; c++) {
                    int idx = dataRow * 2 + c;
                    if (idx >= (int)ultSpecs.size()) break;
                    const auto& usp = ultSpecs[idx];
                    float cx = startX + c * (cardW + gapX);
                    float cy = startY + r * (cardH + gapY);
                    float btnW = 190.0f, btnH = 30.0f;
                    float btnX = cx + cardW - btnW - 14.0f;
                    float btnY = cy + cardH - btnH - 8.0f;
                    if (mx >= btnX && mx <= btnX + btnW && my >= btnY && my <= btnY + btnH) {
                        if (!upgrades.isSupportUnlocked(usp.type) && upgrades.isUltimateMilestoneReached(usp)) {
                            if (upgrades.buySupport(usp.type) && audio) audio->playGold();
                            else if (audio) audio->playChip();
                            return MenuAction::None;
                        }
                    }
                }
            }
        }
        return MenuAction::None;
    }

    void render(int screenW, int screenH, const UpgradeManager& upgrades, SkinShopView& shop) {
        shop.soldierAvatarsBakedThisFrame = 0;
        Renderer3D::setup2DProjection(screenW, screenH);
        UIRenderer::drawRect(0, 0, screenW, screenH, Color4(0.06f, 0.08f, 0.12f, 1.0f));

        // Top Navigation Bar
        UIRenderer::drawRect(0, 0, screenW, 70, Color4(0.09f, 0.12f, 0.18f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
        UIRenderer::drawRect(24, 18, 160, 36, Color4(0.20f, 0.25f, 0.35f, 0.9f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
        UIRenderer::drawString("< MAIN MENU", 41, 28, 13, Color4(0.96f, 0.77f, 0.24f));

        UIRenderer::drawStringCentered("ROYAL CITADEL SHOP", (float)screenW * 0.5f - 40.0f, 14.0f, 18.0f, Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawStringCentered("WALL & GENERALS | ELITE TROOPS | SQUAD | ULTIMATES | CHESTS | BAZAAR | SKINS", (float)screenW * 0.5f - 40.0f, 40.0f, 9.2f, Color4(0.70f, 0.86f, 0.96f));

        // Coins Balance Badge
        float trW = 320.0f;
        float trX = screenW - trW - 24.0f;
        UIRenderer::drawRect(trX, 10, trW, 52, Color4(0.14f, 0.12f, 0.05f, 0.95f), true, Color4(1.0f, 0.85f, 0.2f, 0.95f));
        UIRenderer::drawRect(trX + 10, 18, 36, 36, Color4(0.96f, 0.77f, 0.24f, 0.35f), true, Color4(1.0f, 0.88f, 0.25f, 1.0f));
        UIRenderer::drawString("CN", trX + 18, 28, 14, Color4(1.0f, 0.92f, 0.4f));
        UIRenderer::drawString("SILVER COINS: " + formatCurrency(upgrades.treasury) + " COINS", trX + 54, 16, 11.8f, Color4(1.0f, 0.88f, 0.25f));
        UIRenderer::drawString("NET WORTH: " + formatCurrency(upgrades.calculateNetWorth() + g_skins.calculateSkinPortfolioValue()) + " C", trX + 54, 32, 11.0f, Color4(0.35f, 1.0f, 0.55f));
        UIRenderer::drawString("Bank Yield: +1.5% Dividend / Victory (Capped)", trX + 54, 47, 9.0f, Color4(0.85f, 0.75f, 0.45f));

        // Vertical Left Sidebar Navigation Panel (7 Categories)
        float sbH = std::max(468.0f, (float)screenH - SIDEBAR_Y - 14.0f);
        UIRenderer::drawRect(SIDEBAR_X, SIDEBAR_Y, SIDEBAR_W, sbH, Color4(0.08f, 0.11f, 0.16f, 0.96f), true, Color4(0.30f, 0.44f, 0.64f, 0.85f));
        UIRenderer::drawString("SHOP CATEGORIES", SIDEBAR_X + 14.0f, SIDEBAR_Y + 8.0f, 8.6f, Color4(0.60f, 0.82f, 0.98f));

        int eliteTotal = (int)getShopTroopCatalog().size();
        int unlockedChests = upgrades.getUnlockedChestTierCount();
        std::string tabNames[7] = {
            "1. WALL & GENERALS",
            "2. ELITE TROOPS (" + std::to_string(eliteTotal) + ")",
            "3. SQUAD & COST",
            "4. ULTIMATE VAULT",
            "5. GEAR CHESTS (" + std::to_string(unlockedChests) + "/7)",
            "6. COIN BAZAAR (30)",
            "7. SKINS & RELICS"
        };
        const char* chestTabSub = upgrades.isGearGachaUnlocked() ? "+1 Tier / 25 Stages" : "LOCKED: STAGE 5-1";
        const char* tabSubs[7] = {
            "Citadel & 6 Heroes",
            "Units & 5 Daily Deals",
            "Summon Qty x1 - x15",
            "Stage X-10 / X-20",
            chestTabSub,
            "10 Sales | +50 Stam!",
            "200 Skins & Gacha"
        };
        for (int t = 0; t < 7; t++) {
            float tx = SIDEBAR_X + 10.0f;
            float ty = SIDEBAR_Y + 28.0f + (float)t * 48.0f;
            float tw = SIDEBAR_W - 20.0f;
            float th = 42.0f;
            bool sel = (mainTab == t);
            Color4 tBg = sel ? ((t == 6) ? Color4(0.32f, 0.14f, 0.44f, 0.98f)
                                         : ((t == 4) ? Color4(0.46f, 0.16f, 0.32f, 0.98f)
                                         : ((t == 5) ? Color4(0.46f, 0.30f, 0.08f, 0.98f) : Color4(0.18f, 0.30f, 0.46f, 0.98f))))
                             : Color4(0.10f, 0.13f, 0.19f, 0.92f);
            Color4 tBd = sel ? ((t == 6) ? Color4(0.86f, 0.50f, 1.00f)
                                         : ((t == 4) ? GetGearRarityColor(static_cast<uint8_t>(GearRarity::LR), shop.animClock)
                                         : ((t == 5) ? Color4(1.0f, 0.86f, 0.25f) : Color4(0.45f, 0.92f, 1.0f))))
                             : ((t == 6) ? Color4(0.76f, 0.42f, 0.92f, 0.78f)
                                         : ((t == 5) ? Color4(0.96f, 0.68f, 0.22f, 0.80f)
                                         : ((t == 4) ? Color4(0.96f, 0.55f, 0.72f, 0.70f) : Color4(0.30f, 0.36f, 0.48f, 0.65f))));
            UIRenderer::drawRect(tx, ty, tw, th, tBg, true, tBd);
            if (sel) {
                UIRenderer::drawRect(tx, ty + 4.0f, 4.0f, th - 8.0f, tBd);
            }
            UIRenderer::drawString(tabNames[t], tx + 10.0f, ty + 6.0f, 8.6f, sel ? Color4(1.0f, 0.94f, 0.48f) : Color4(0.90f, 0.94f, 0.98f));
            UIRenderer::drawString(tabSubs[t], tx + 10.0f, ty + 23.5f, 7.0f, sel ? Color4(0.75f, 0.96f, 1.0f) : Color4(0.62f, 0.72f, 0.84f));
        }

        // Bottom Sidebar Quick Status (Farm Stamina + Bazaar Daily Restock Timer)
        float infoY = SIDEBAR_Y + sbH - 96.0f;
        if (infoY > SIDEBAR_Y + 366.0f) {
            int maxStam = upgrades.getMaxFarmStamina();
            UIRenderer::drawRect(SIDEBAR_X + 10.0f, infoY, SIDEBAR_W - 20.0f, 84.0f, Color4(0.05f, 0.08f, 0.13f, 0.95f), true, Color4(0.32f, 0.56f, 0.78f));
            UIRenderer::drawString("FARM STAMINA", SIDEBAR_X + 18.0f, infoY + 8.0f, 7.6f, Color4(0.45f, 0.95f, 1.0f));
            UIRenderer::drawString(std::to_string(upgrades.farmStamina) + "/" + std::to_string(maxStam) + "  (+" + std::to_string(upgrades.farmReserveStamina) + ")",
                                   SIDEBAR_X + 18.0f, infoY + 24.0f, 8.2f, Color4(0.45f, 1.0f, 0.62f));
            UIRenderer::drawString("BAZAAR RESTOCK", SIDEBAR_X + 18.0f, infoY + 46.0f, 7.4f, Color4(1.0f, 0.82f, 0.28f));
            UIRenderer::drawString(formatHMS(upgrades.getSecondsToBazaarRestock()),
                                   SIDEBAR_X + 18.0f, infoY + 62.0f, 8.6f, Color4(1.0f, 0.94f, 0.62f));
        }

        if (mainTab == 6) {
            shop.renderSkinsEmbedded(screenW, screenH, upgrades.treasury, upgrades, CONTENT_X);
            return;
        }

        if (mainTab == 4) {
            shop.renderGachaTab(screenW, screenH, upgrades.treasury, upgrades, CONTENT_X);
            if (shop.gachaFilterModalOpen) {
                shop.renderGachaFilterModal(screenW, screenH, upgrades);
            }
            if (shop.gachaModalOpen) {
                shop.renderGachaModal(screenW, screenH);
            }
            return;
        }

        if (mainTab == 5) {
            const_cast<UpgradeManager&>(upgrades).syncDailyBazaarRollover(false);
            UIRenderer::drawRect(CONTENT_X, 82.0f, (float)screenW - CONTENT_X - 24.0f, 54.0f, Color4(0.11f, 0.12f, 0.07f, 0.95f), true, Color4(1.0f, 0.80f, 0.24f));
            UIRenderer::drawString("DAILY GACHA COIN BAZAAR (30 ITEMS | 10 RANDOM DISCOUNTS | +50 STAMINA PACK)",
                                   CONTENT_X + 14.0f, 90.0f, 11.4f, Color4(1.0f, 0.88f, 0.26f));
            UIRenderer::drawString("Fair Rarity Pricing! Restocks Every Day After Reset | Timer: " + formatHMS(upgrades.getSecondsToBazaarRestock())
                                   + " | Stamina: " + std::to_string(upgrades.farmStamina) + "/" + std::to_string(upgrades.getMaxFarmStamina())
                                   + " (+" + std::to_string(upgrades.farmReserveStamina) + ")",
                                   CONTENT_X + 14.0f, 112.0f, 8.8f, Color4(0.68f, 0.94f, 1.0f));
            if (!bazaarToast.empty() && shop.animClock <= bazaarToastUntil) {
                float tw = 420.0f;
                float tx = (float)screenW - 28.0f - tw;
                UIRenderer::drawRect(tx, 86.0f, tw, 24.0f,
                                     bazaarToastOk ? Color4(0.10f, 0.34f, 0.16f, 0.98f) : Color4(0.36f, 0.10f, 0.10f, 0.98f),
                                     true, bazaarToastOk ? Color4(0.45f, 1.0f, 0.58f) : Color4(1.0f, 0.45f, 0.38f));
                UIRenderer::drawStringCentered(bazaarToast, tx + tw * 0.5f, 92.0f, 7.6f, Color4(1, 1, 1));
            }

            BazaarGridLayout B = computeBazaarGridLayout(screenW, screenH);
            int totalRows = std::max(1, (UpgradeManager::DAILY_BAZAAR_COUNT + B.cols - 1) / B.cols);
            int maxScroll = std::max(0, totalRows - B.visRows);
            int curScroll = std::clamp(squadScrollRow, 0, maxScroll);

            // Right Scrollbar Up / Down
            UIRenderer::drawRect(B.sbX, B.startY, 46.0f, 42.0f, (curScroll > 0) ? Color4(0.16f, 0.22f, 0.32f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
            UIRenderer::drawStringCentered("^", B.sbX + 23.0f, B.startY + 12.0f, 14.0f, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawStringCentered(std::to_string(curScroll + 1) + "/" + std::to_string(maxScroll + 1), B.sbX + 23.0f, B.startY + 44.0f, 7.4f, Color4(0.84f, 0.90f, 0.98f));
            UIRenderer::drawRect(B.sbX, B.startY + 56.0f, 46.0f, 42.0f, (curScroll < maxScroll) ? Color4(0.16f, 0.22f, 0.32f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
            UIRenderer::drawStringCentered("v", B.sbX + 23.0f, B.startY + 68.0f, 14.0f, Color4(0.96f, 0.77f, 0.24f));

            int hoveredIdx = -1;
            for (int r = 0; r < B.visRows; r++) {
                int rowIdx = curScroll + r;
                if (rowIdx >= totalRows) break;
                for (int c = 0; c < B.cols; c++) {
                    int idx = rowIdx * B.cols + c;
                    if (idx >= UpgradeManager::DAILY_BAZAAR_COUNT) break;
                    const auto& o = upgrades.dailyBazaar[idx];
                    float cx = B.startX + (float)c * (B.cardW + B.gapX);
                    float cy = B.startY + (float)r * (B.cardH + B.gapY);
                    bool soldOut = (o.stock == 0);
                    int finalPrice = upgrades.getDailyBazaarFinalPrice(idx);
                    bool affordable = (!soldOut && upgrades.treasury >= finalPrice);
                    bool hov = (hoverX >= cx && hoverX <= cx + B.cardW && hoverY >= cy && hoverY <= cy + B.cardH);
                    if (hov) hoveredIdx = idx;

                    Color4 rarCol = (o.kind == 2)
                        ? GetGearRarityColor(o.rarity, shop.animClock, (float)idx * 0.35f)
                        : ((o.kind == 1) ? Color4(0.28f, 0.96f, 0.92f)
                        : ((o.rarity == 0) ? Color4(0.76f, 0.82f, 0.90f)
                        : (o.rarity == 1) ? Color4(0.36f, 0.96f, 0.54f)
                        : (o.rarity == 2) ? Color4(0.36f, 0.78f, 1.00f)
                        : (o.rarity == 3) ? Color4(0.84f, 0.46f, 1.00f)
                        : (o.rarity == 4) ? Color4(1.00f, 0.78f, 0.24f) : Color4(1.00f, 0.36f, 0.48f)));

                    Color4 bgCol = soldOut ? Color4(0.06f, 0.07f, 0.09f, 0.86f)
                                           : (hov ? Color4(0.14f, 0.18f, 0.26f, 0.98f) : Color4(0.09f, 0.12f, 0.17f, 0.96f));
                    Color4 bdCol = soldOut ? Color4(0.28f, 0.30f, 0.36f, 0.55f)
                                           : (o.discountPct > 0 ? Color4(1.0f, 0.52f, 0.24f, 0.98f) : rarCol);
                    UIRenderer::drawRect(cx, cy, B.cardW, B.cardH, bgCol, true, bdCol);

                    // Top Left Category/Rarity Tag & Top Right Sale Badge
                    const char* rarTag = (o.kind == 2) ? GetGearRarityName(o.rarity)
                                       : ((o.rarity == 0) ? "COMMON" : (o.rarity == 1) ? "UNCOM" : (o.rarity == 2) ? "RARE"
                                       : (o.rarity == 3) ? "EPIC" : (o.rarity == 4) ? "LEGEND" : "MYTHIC");
                    UIRenderer::drawRect(cx + 4.0f, cy + 4.0f, 64.0f, 14.0f, Color4(0.04f, 0.06f, 0.10f, 0.94f), true, rarCol);
                    UIRenderer::drawStringCentered(rarTag, cx + 36.0f, cy + 5.5f, 6.4f, rarCol);

                    if (o.discountPct > 0 && !soldOut) {
                        UIRenderer::drawRect(cx + B.cardW - 50.0f, cy + 4.0f, 46.0f, 15.0f, Color4(0.86f, 0.16f, 0.12f, 0.98f), true, Color4(1.0f, 0.90f, 0.30f));
                        UIRenderer::drawStringCentered("-" + std::to_string((int)o.discountPct) + "%", cx + B.cardW - 27.0f, cy + 6.0f, 7.0f, Color4(1.0f, 0.96f, 0.65f));
                    } else {
                        UIRenderer::drawString(std::to_string((int)o.stock) + "/" + std::to_string((int)o.maxStock),
                                               cx + B.cardW - 34.0f, cy + 6.0f, 6.8f, soldOut ? Color4(0.55f, 0.42f, 0.42f) : Color4(0.70f, 0.84f, 0.96f));
                    }

                    // Center Gacha Icon / Set-Kit Gear Model / Stamina Cell / Chest
                    float icX = cx + B.cardW * 0.5f;
                    float icY = cy + 52.0f;
                    std::string title, subLine;
                    if (o.kind == 0) {
                        int mId = std::clamp((int)o.itemId, 0, CRAFT_MAT_COUNT - 1);
                        DrawGachaItemShapeIcon(mId, icX, icY, 22.0f, rarCol);
                        title = std::string(GetCraftMatName(mId));
                        if (o.bundleQty > 1) title += " x" + std::to_string((int)o.bundleQty);
                        subLine = GetCraftMatDesc(mId);
                    } else if (o.kind == 1) {
                        DrawGachaItemShapeIcon(91, icX, icY, 23.0f, Color4(0.32f, 0.98f, 0.94f));
                        title = "+50 STAMINA PACK";
                        subLine = "Instant +50 Farm Stamina";
                    } else if (o.kind == 2) {
                        SkinShopView::drawGearSetModelEmblem(icX, icY, 44.0f, o.gearPreview.slot, o.gearPreview.weaponKind, o.gearPreview.setId, rarCol);
                        title = std::string(SkinShopView::getGearSetShortTag(o.gearPreview.setId)) + " " + std::string(GetGearSlotName(o.gearPreview.slot));
                        subLine = FormatGearStatLine(o.gearPreview.mainType, o.gearPreview.mainVal) + " (" + GetGearWeaponKindName(o.gearPreview.weaponKind) + ")";
                    } else if (o.kind == 3) {
                        SkinShopView::drawChestArt(icX, icY, 42.0f, 34.0f, (int)o.itemId, 0.25f, shop.animClock);
                        title = std::string(GetChestDisplayName((int)o.itemId));
                        subLine = "Instant 1x Gacha Roll";
                    } else {
                        static const char* kPackNames[3] = { "FORGE CRATE I", "FORGE CRATE II", "FORGE CRATE III" };
                        static const char* kPackDesc[3]  = { "+180 Dust +6 St +6K XP", "+520 Dust +18 St +22K XP", "+1.4K Dust +45 St +65K XP" };
                        int pt = std::clamp((int)o.itemId, 0, 2);
                        DrawGachaItemShapeIcon(25, icX, icY, 22.0f, rarCol);
                        title = kPackNames[pt];
                        subLine = kPackDesc[pt];
                    }

                    if (title.size() > 19) title = title.substr(0, 17) + "..";
                    if (subLine.size() > 24) subLine = subLine.substr(0, 22) + "..";
                    UIRenderer::drawStringCentered(title, icX, cy + 86.0f, 7.6f, soldOut ? Color4(0.55f, 0.58f, 0.64f) : Color4(0.96f, 0.98f, 1.0f));
                    UIRenderer::drawStringCentered(subLine, icX, cy + 104.0f, 6.6f, Color4(0.72f, 0.86f, 0.96f));
                    if (o.discountPct > 0 && !soldOut) {
                        UIRenderer::drawStringCentered("Was " + formatCurrency(o.baseCoinPrice) + "C | Stock " + std::to_string((int)o.stock),
                                                       icX, cy + 120.0f, 6.2f, Color4(0.95f, 0.64f, 0.52f));
                    } else {
                        UIRenderer::drawStringCentered("Stock: " + std::to_string((int)o.stock) + "/" + std::to_string((int)o.maxStock),
                                                       icX, cy + 120.0f, 6.4f, Color4(0.68f, 0.78f, 0.90f));
                    }

                    // Bottom Buy Button
                    float btnX = cx + 6.0f, btnY = cy + B.cardH - 27.0f, btnW = B.cardW - 12.0f, btnH = 21.0f;
                    if (soldOut) {
                        UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.14f, 0.14f, 0.18f, 0.90f), true, Color4(0.35f, 0.35f, 0.42f));
                        UIRenderer::drawStringCentered("SOLD OUT", cx + B.cardW * 0.5f, btnY + 5.0f, 7.6f, Color4(0.58f, 0.58f, 0.65f));
                    } else {
                        Color4 bBg = affordable ? (o.discountPct > 0 ? Color4(0.72f, 0.22f, 0.12f, 0.98f) : Color4(0.96f, 0.77f, 0.24f, 0.96f))
                                                : Color4(0.20f, 0.22f, 0.28f, 0.90f);
                        Color4 bTx = affordable ? (o.discountPct > 0 ? Color4(1.0f, 0.95f, 0.55f) : Color4(0.06f, 0.06f, 0.08f))
                                                : Color4(0.65f, 0.68f, 0.75f);
                        UIRenderer::drawRect(btnX, btnY, btnW, btnH, bBg, true, affordable ? Color4(1, 1, 1) : Color4(0.38f, 0.42f, 0.50f));
                        UIRenderer::drawStringCentered("BUY " + formatCurrency(finalPrice) + " C", cx + B.cardW * 0.5f, btnY + 5.0f, 7.6f, bTx);
                    }
                }
            }

            if (hoveredIdx >= 0 && hoveredIdx < UpgradeManager::DAILY_BAZAAR_COUNT) {
                const auto& ho = upgrades.dailyBazaar[hoveredIdx];
                float tipW = 390.0f, tipH = 92.0f;
                float tipX = std::clamp((float)hoverX + 16.0f, CONTENT_X, (float)screenW - tipW - 8.0f);
                float tipY = std::clamp((float)hoverY - tipH - 8.0f, 76.0f, (float)screenH - tipH - 8.0f);
                UIRenderer::drawRect(tipX, tipY, tipW, tipH, Color4(0.05f, 0.08f, 0.13f, 0.99f), true, Color4(1.0f, 0.82f, 0.28f));
                if (ho.kind == 2) {
                    const GearItem& g = ho.gearPreview;
                    UIRenderer::drawString(GetGearItemDisplayName(g) + " [" + GetGearSetName(g.setId) + "]", tipX + 10.0f, tipY + 8.0f, 8.2f, GetGearRarityColor(g.rarity, shop.animClock));
                    UIRenderer::drawString("MAIN: " + FormatGearStatLine(g.mainType, g.mainVal) + " | FOR: " + GetGearWeaponKindName(g.weaponKind), tipX + 10.0f, tipY + 26.0f, 7.6f, Color4(1.0f, 0.90f, 0.34f));
                    std::string s1 = FormatGearStatLine(g.subTypes[0], g.subVals[0]) + " | " + FormatGearStatLine(g.subTypes[1], g.subVals[1]) + " | " + FormatGearStatLine(g.subTypes[2], g.subVals[2]);
                    std::string s2 = FormatGearStatLine(g.subTypes[3], g.subVals[3]) + " | " + FormatGearStatLine(g.subTypes[4], g.subVals[4]);
                    UIRenderer::drawString(s1, tipX + 10.0f, tipY + 46.0f, 7.2f, Color4(0.84f, 0.92f, 1.0f));
                    UIRenderer::drawString(s2, tipX + 10.0f, tipY + 64.0f, 7.2f, Color4(0.76f, 0.88f, 0.98f));
                } else if (ho.kind == 0) {
                    int mId = std::clamp((int)ho.itemId, 0, CRAFT_MAT_COUNT - 1);
                    UIRenderer::drawString(std::string(GetCraftMatName(mId)) + " x" + std::to_string((int)ho.bundleQty) + " (" + GetCraftMatRarityName(mId) + ")",
                                           tipX + 10.0f, tipY + 10.0f, 8.4f, GetCraftMatColor(mId));
                    UIRenderer::drawString(GetCraftMatDesc(mId), tipX + 10.0f, tipY + 34.0f, 7.8f, Color4(0.90f, 0.96f, 1.0f));
                    UIRenderer::drawString("Price: " + formatCurrency(upgrades.getDailyBazaarFinalPrice(hoveredIdx)) + " COINS  (Owned: " + std::to_string(upgrades.materialBag[mId]) + ")",
                                           tipX + 10.0f, tipY + 58.0f, 7.6f, Color4(1.0f, 0.88f, 0.32f));
                } else if (ho.kind == 1) {
                    UIRenderer::drawString("+50 FARM STAMINA PACK [RARE ENERGY CELL]", tipX + 10.0f, tipY + 10.0f, 8.4f, Color4(0.32f, 0.98f, 0.94f));
                    UIRenderer::drawString("Restores +50 Stamina (overflows into 5,000 Reserve Tank!).", tipX + 10.0f, tipY + 34.0f, 7.6f, Color4(0.90f, 0.96f, 1.0f));
                    UIRenderer::drawString("Price: " + formatCurrency(upgrades.getDailyBazaarFinalPrice(hoveredIdx)) + " COINS", tipX + 10.0f, tipY + 58.0f, 7.6f, Color4(1.0f, 0.88f, 0.32f));
                } else if (ho.kind == 3) {
                    UIRenderer::drawString(GetChestDisplayName((int)ho.itemId) + std::string(" [1x DIRECT PULL]"), tipX + 10.0f, tipY + 10.0f, 8.4f, Color4(1.0f, 0.82f, 0.32f));
                    UIRenderer::drawString("Rolls 1 gear piece immediately (counts toward 75-pull pity!).", tipX + 10.0f, tipY + 34.0f, 7.6f, Color4(0.90f, 0.96f, 1.0f));
                    UIRenderer::drawString("Discounted Bazaar Price: " + formatCurrency(upgrades.getDailyBazaarFinalPrice(hoveredIdx)) + " COINS", tipX + 10.0f, tipY + 58.0f, 7.6f, Color4(1.0f, 0.88f, 0.32f));
                } else {
                    UIRenderer::drawString("FORGE DUST + ENHANCE STONES + HERO EXP CRATE", tipX + 10.0f, tipY + 10.0f, 8.4f, Color4(0.84f, 0.56f, 1.0f));
                    UIRenderer::drawString("Instant Forge Dust, Breakthrough Stones & Pooled Hero EXP.", tipX + 10.0f, tipY + 34.0f, 7.6f, Color4(0.90f, 0.96f, 1.0f));
                    UIRenderer::drawString("Price: " + formatCurrency(upgrades.getDailyBazaarFinalPrice(hoveredIdx)) + " COINS", tipX + 10.0f, tipY + 58.0f, 7.6f, Color4(1.0f, 0.88f, 0.32f));
                }
            }
            return;
        }

        if (mainTab == 0) {
            float startX = CONTENT_X;
            float startY = 92.0f;
            float fullW = std::max(540.0f, (float)screenW - CONTENT_X - 24.0f);
            float wallCardW = (fullW - 20.0f) * 0.5f;
            float cardH = 104.0f;

            for (size_t i = 0; i < upgrades.options.size() && i < 2; i++) {
                const auto& opt = upgrades.options[i];
                float cx = startX + (float)i * (wallCardW + 20.0f);
                bool isMax = (opt.level >= opt.maxLevel);
                bool affordable = upgrades.canAfford(i);
                Color4 borderCol = isMax ? Color4(0.3f, 0.85f, 0.4f, 0.85f) : (affordable ? Color4(0.96f, 0.77f, 0.24f, 0.85f) : Color4(0.35f, 0.40f, 0.48f, 0.5f));
                UIRenderer::drawRect(cx, startY, wallCardW, cardH, Color4(0.10f, 0.13f, 0.18f, 0.95f), true, borderCol);
                UIRenderer::drawString(opt.name, cx + 16, startY + 10, 14.0f, Color4(0.96f, 0.77f, 0.24f));

                std::string statLine;
                if (i == 0) {
                    statLine = "LV " + std::to_string(opt.level) + "/" + std::to_string(opt.maxLevel) +
                               " | WALL: " + formatCurrency((int)upgrades.getCastleMaxHp()) + " HP, " +
                               std::to_string((int)upgrades.getCastleArmor()) + " ARM";
                } else {
                    char rateBuf[32];
                    snprintf(rateBuf, sizeof(rateBuf), "%.2fs", UpgradeManager::GetRampartFireInterval(opt.level));
                    statLine = "LV " + std::to_string(opt.level) + "/" + std::to_string(opt.maxLevel) +
                               " [" + UpgradeManager::GetRampartWeaponName(opt.level) + " | " + UpgradeManager::GetRampartRangeLabel(opt.level) + "] " +
                               std::to_string((int)UpgradeManager::GetRampartArrowDamage(upgrades.castleWallLevel, opt.level, upgrades.isCastleBreakthrough)) +
                               " DMG x" + std::to_string(upgrades.getArrowsPerArcher()) + " / " + std::string(rateBuf);
                }
                UIRenderer::drawString(statLine, cx + 16, startY + 32, 10.6f, Color4(0.45f, 0.92f, 1.0f));
                UIRenderer::drawString(opt.description, cx + 16, startY + 50, 9.6f, Color4(0.82f, 0.88f, 0.95f));

                float btnW = 164.0f, btnH = 34.0f;
                float btnX = cx + wallCardW - btnW - 14.0f;
                float btnY = startY + cardH - btnH - 10.0f;
                if (i == 0 && opt.level >= 10 && !upgrades.isCastleBreakthrough) {
                    bool canBreak = upgrades.canBreakthrough();
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, canBreak ? Color4(1.0f, 0.75f, 0.1f, 0.95f) : Color4(0.28f, 0.22f, 0.12f, 0.85f), true, Color4(1.0f, 0.9f, 0.3f));
                    UIRenderer::drawString("ASCEND: 3,500 COINS", btnX + 10, btnY + 9, 10.2f, canBreak ? Color4(0.1f, 0.05f, 0) : Color4(0.8f, 0.75f, 0.5f));
                } else if (isMax) {
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.20f, 0.45f, 0.25f, 0.95f), true, Color4(0.4f, 1.0f, 0.5f));
                    UIRenderer::drawString("MAXED RANK", btnX + 34, btnY + 9, 10.8f, Color4(0.4f, 1.0f, 0.5f));
                } else {
                    int cost = upgrades.getCost(i);
                    UIRenderer::drawRect(btnX, btnY, btnW, btnH, affordable ? Color4(0.96f, 0.77f, 0.24f, 0.9f) : Color4(0.20f, 0.22f, 0.26f, 0.8f), true, affordable ? Color4(1, 1, 1) : Color4(0.35f, 0.35f, 0.4f));
                    UIRenderer::drawString("UPGRADE: " + formatCurrency(cost) + " COINS", btnX + 8, btnY + 9, 9.8f, affordable ? Color4(0.08f, 0.08f, 0.08f) : Color4(0.55f, 0.55f, 0.6f));
                }
            }

            // Heroic Generals Roster Section (6 Story Generals 4-20..5-5 + 1 Non-Story 200M Future General)
            float secY = startY + cardH + 16.0f;
            UIRenderer::drawString("PLAYABLE GENERALS [7] (STAGE 4-20 TO 5-5 + 200M SHOP CHRONO GENERAL | W/A/S/D)", startX, secY, 11.4f, Color4(0.45f, 0.88f, 1.0f));
            UIRenderer::drawString("A: Retreat to Castle  |  D: Advance to Frontline  |  W: Up North Lane  |  S: Down South Lane", startX, secY + 17.0f, 9.6f, Color4(0.75f, 0.85f, 0.95f));

            struct HeroCard { UnitType t; const char* name; const char* stageStr; const char* skill; };
            const HeroCard heroes[7] = {
                { UnitType::HeroEmpressXuanYu,  "ALLIED EMPRESS XUAN YU", "Clear Stage 4-20",   "Redeemed Celestial Outfit! Azure Taiji AoE + Ally Sanctuary Heal." },
                { UnitType::HeroSirGalahad,     "GENERAL SIR GALAHAD",     "Clear Stage 5-1",    "Citadel Lion Champion with heavy cleave & frontline Armor aura." },
                { UnitType::HeroLadyZephyr,     "GENERAL LADY ZEPHYR",     "Clear Stage 5-2",    "Arch-Cryomancer Marshal launching chilling Frost Storm orbs." },
                { UnitType::HeroCaptainLyra,    "GENERAL CAPTAIN LYRA",    "Clear Stage 5-3",    "Winged Skybreaker Marshal dashing swiftly with sunlit spears." },
                { UnitType::HeroLordDave,       "HIGH COMMANDER ALDRIC",   "Clear Stage 5-4",    "Kingdom Monarch wielding Excalibur & global +Damage Warcry." },
                { UnitType::HeroChronoTraveler, "CHRONO SOVEREIGN E",      "Buy 200M Coins ONLY","Future Space-Time Archmage: 30-60s Bunny Gacha Summons + Time-Stop." },
                { UnitType::HeroYume,           "YUME (NENE'S BESTIE)",    "Clear Stage 5-5",    "Nene's Best Friend! Huge Team Heal + +95% DMG Boost (Tiny Direct DMG)." }
            };

            float gStartY = secY + 38.0f;
            float gCardW = (fullW - 24.0f) * 0.5f;
            float gCardH = 78.0f;
            for (int i = 0; i < 7; i++) {
                float cx = (i % 2 == 0) ? startX : (startX + gCardW + 24.0f);
                float cy = gStartY + (i / 2) * (gCardH + 8.0f);
                bool owned = upgrades.isGeneralUnlocked(heroes[i].t);
                bool nenePossessed = (i == 5 && upgrades.isNenePossessed);
                Color4 bc = owned ? Color4(0.35f, 0.88f, 1.0f, 0.9f)
                                  : (nenePossessed ? Color4(0.95f, 0.22f, 0.45f, 0.90f)
                                  : ((i == 5) ? Color4(0.78f, 0.48f, 1.0f, 0.85f) : Color4(0.32f, 0.36f, 0.44f, 0.55f)));
                UIRenderer::drawRect(cx, cy, gCardW, gCardH, Color4(0.09f, 0.12f, 0.18f, 0.95f), true, bc);
                drawUnitAvatarThumb(heroes[i].t, cx + 12.0f, cy + 14.0f, 54.0f, screenW, screenH, shop);
                UIRenderer::drawString(heroes[i].name, cx + 76, cy + 10, 12.2f,
                                       owned ? Color4(0.45f, 0.95f, 1.0f) : (nenePossessed ? Color4(1.0f, 0.38f, 0.55f) : ((i == 5) ? Color4(0.84f, 0.62f, 1.0f) : Color4(0.65f, 0.70f, 0.78f))));
                UIRenderer::drawString(owned ? ("[RECRUITED - " + std::to_string(GetUnitBaseGoldCost(heroes[i].t)) + "G]")
                                             : (nenePossessed ? "POSSESSED BY VLADRIK — RESCUE AT 12-20!"
                                             : ((i == 5) ? "NON-STORY: 200,000,000 COINS" : ("UNLOCK ONLY: " + std::string(heroes[i].stageStr)))),
                                       cx + 76, cy + 30, 9.8f,
                                       owned ? Color4(0.35f, 1.0f, 0.55f) : (nenePossessed ? Color4(1.0f, 0.42f, 0.48f) : ((i == 5) ? Color4(0.96f, 0.80f, 0.32f) : Color4(1.0f, 0.72f, 0.28f))));
                UIRenderer::drawString(nenePossessed ? "Vanished from Shop & Roster! Defeat Emperor Vladrik at Stage 12-20 to free her." : heroes[i].skill,
                                       cx + 76, cy + 50, 9.0f, Color4(0.82f, 0.88f, 0.95f));
                if (i == 5 && !owned && !nenePossessed) {
                    bool affordChrono = (upgrades.treasury >= UpgradeManager::CHRONO_GENERAL_PRICE);
                    float bW = 116.0f, bH = 22.0f;
                    float bX = cx + gCardW - bW - 10.0f, bY = cy + 8.0f;
                    UIRenderer::drawRect(bX, bY, bW, bH,
                                         affordChrono ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.20f, 0.22f, 0.28f, 0.92f),
                                         true, affordChrono ? Color4(1, 1, 1) : Color4(0.55f, 0.42f, 0.75f));
                    UIRenderer::drawStringCentered("BUY: 200M C", bX + bW * 0.5f, bY + 5.0f, 8.6f,
                                                   affordChrono ? Color4(0.06f, 0.06f, 0.08f) : Color4(0.75f, 0.78f, 0.88f));
                } else if (nenePossessed) {
                    float bW = 116.0f, bH = 22.0f;
                    float bX = cx + gCardW - bW - 10.0f, bY = cy + 8.0f;
                    UIRenderer::drawRect(bX, bY, bW, bH, Color4(0.32f, 0.08f, 0.16f, 0.94f), true, Color4(1.0f, 0.35f, 0.55f));
                    UIRenderer::drawStringCentered("RESCUE: 12-20", bX + bW * 0.5f, bY + 5.0f, 8.4f, Color4(1.0f, 0.78f, 0.85f));
                }
            }
        } else if (mainTab == 1) {
            auto cards = getFilteredShopTroops(upgrades);
            UIRenderer::drawString("ROYAL CITADEL SHOP - LARGE AVATAR CARDS (HOVER CARD FOR STATS, CLICK TO BUY!)",
                                   CONTENT_X, 90.0f, 10.2f, Color4(0.96f, 0.77f, 0.24f));
            static const char* kTfLbls[6] = { "ALL TROOPS", "5 ON SALE!", "ECO (24)", "COMBAT ELITES", "OWNED", "UNOWNED" };
            float fY = 114.0f, fW = 94.0f, fH = 22.0f;
            for (int f = 0; f < 6; f++) {
                float fx = CONTENT_X + (float)f * (fW + 6.0f);
                bool aF = (troopFilter == f);
                Color4 fBg = aF ? (f == 1 ? Color4(0.56f, 0.16f, 0.14f, 0.96f) : (f == 2 ? Color4(0.45f, 0.34f, 0.08f, 0.96f) : Color4(0.20f, 0.42f, 0.60f, 0.96f)))
                                : Color4(0.11f, 0.14f, 0.20f, 0.92f);
                Color4 fBd = aF ? (f == 1 ? Color4(1.0f, 0.42f, 0.36f) : (f == 2 ? Color4(1.0f, 0.86f, 0.28f) : Color4(0.45f, 0.95f, 1.0f)))
                                : (f == 1 ? Color4(0.92f, 0.45f, 0.36f, 0.75f) : Color4(0.30f, 0.36f, 0.46f));
                UIRenderer::drawRect(fx, fY, fW, fH, fBg, true, fBd);
                UIRenderer::drawStringCentered(kTfLbls[f], fx + fW * 0.5f, fY + 5.0f, 7.2f, aF ? Color4(1, 1, 0.72f) : Color4(0.84f, 0.90f, 0.96f));
            }
            float rerollW = 142.0f;
            float rerollX = (float)screenW - 24.0f - rerollW;
            UIRenderer::drawRect(rerollX, fY, rerollW, fH, Color4(0.38f, 0.16f, 0.46f, 0.96f), true, Color4(0.95f, 0.58f, 1.0f));
            UIRenderer::drawStringCentered("REROLL 5 DEALS", rerollX + rerollW * 0.5f, fY + 5.0f, 7.6f, Color4(1.0f, 0.92f, 0.45f));

            ShopGridLayout G = computeShopGridLayout(screenW, screenH);
            int totalRows = std::max(1, ((int)cards.size() + G.cols - 1) / G.cols);
            int maxScroll = std::max(0, totalRows - G.visRows);
            int curScroll = std::clamp(squadScrollRow, 0, maxScroll);

            UIRenderer::drawRect(G.sbX, G.startY, 46.0f, 42.0f, (curScroll > 0) ? Color4(0.16f, 0.22f, 0.32f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
            UIRenderer::drawStringCentered("^", G.sbX + 23.0f, G.startY + 12.0f, 14.0f, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawStringCentered(std::to_string(curScroll + 1) + "/" + std::to_string(maxScroll + 1), G.sbX + 23.0f, G.startY + 43.0f, 7.2f, Color4(0.80f, 0.88f, 0.96f));
            UIRenderer::drawRect(G.sbX, G.startY + 56.0f, 46.0f, 42.0f, (curScroll < maxScroll) ? Color4(0.16f, 0.22f, 0.32f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
            UIRenderer::drawStringCentered("v", G.sbX + 23.0f, G.startY + 68.0f, 14.0f, Color4(0.96f, 0.77f, 0.24f));

            const SupportCardInfo* hoveredCard = nullptr;
            int hoveredDisc = 0;

            for (int r = 0; r < G.visRows; r++) {
                int rowIdx = curScroll + r;
                if (rowIdx >= totalRows) break;
                for (int c = 0; c < G.cols; c++) {
                    int idx = rowIdx * G.cols + c;
                    if (idx >= (int)cards.size()) break;
                    const auto& item = cards[idx];
                    float cx = G.startX + (float)c * (G.cardW + G.gapX);
                    float cy = G.startY + (float)r * (G.cardH + G.gapY);

                    bool owned = upgrades.isSupportUnlocked(item.type);
                    int discPct = upgrades.getShopDiscountPct(item.type);
                    int finalPrice = upgrades.getDiscountedShopPrice(item.type);
                    bool affordable = (!owned && finalPrice > 0 && upgrades.treasury >= finalPrice);
                    bool hov = (hoverX >= cx && hoverX <= cx + G.cardW && hoverY >= cy && hoverY <= cy + G.cardH);
                    if (hov) { hoveredCard = &item; hoveredDisc = discPct; }
                    UnitRoleInfo rInfo = GetUnitKuroRoleInfo(item.type);

                    Color4 cardBg = owned ? Color4(0.09f, 0.18f, 0.12f, 0.96f)
                                          : (hov ? Color4(0.16f, 0.21f, 0.30f, 0.98f) : Color4(0.10f, 0.13f, 0.19f, 0.96f));
                    Color4 borderCol = owned ? Color4(0.32f, 0.92f, 0.45f, 0.92f)
                                             : (discPct > 0 ? Color4(1.0f, 0.42f, 0.28f, 0.98f)
                                                            : (affordable ? Color4(0.96f, 0.77f, 0.24f, 0.92f) : Color4(0.32f, 0.38f, 0.48f, 0.70f)));
                    UIRenderer::drawRect(cx, cy, G.cardW, G.cardH, cardBg, true, borderCol);

                    // Top Role & Sale Tag Strip (Clean Tactical Seed Packet Header!)
                    static const char* kRoleMini[6] = { "TANK", "DPS", "SUB", "SUP", "CTL", "ECO" };
                    const char* rMini = kRoleMini[std::clamp(static_cast<int>(rInfo.category), 0, 5)];
                    UIRenderer::drawRect(cx + 4.0f, cy + 4.0f, 38.0f, 14.0f, Color4(0.04f, 0.06f, 0.10f, 0.92f), true, rInfo.color);
                    UIRenderer::drawStringCentered(rMini, cx + 23.0f, cy + 5.5f, 6.8f, rInfo.color);
                    if (discPct > 0 && !owned) {
                        UIRenderer::drawRect(cx + G.cardW - 50.0f, cy + 4.0f, 46.0f, 15.0f, Color4(0.86f, 0.14f, 0.12f, 0.98f), true, Color4(1.0f, 0.90f, 0.30f));
                        UIRenderer::drawStringCentered("-" + std::to_string(discPct) + "%", cx + G.cardW - 27.0f, cy + 6.0f, 7.2f, Color4(1.0f, 0.96f, 0.65f));
                    }

                    // HUGE Central 3D Avatar Portrait (No right-side clutter!)
                    float avSz = std::min(G.cardW - 24.0f, 88.0f);
                    float avX = cx + (G.cardW - avSz) * 0.5f;
                    float avY = cy + 21.0f;
                    drawUnitAvatarThumb(item.type, avX, avY, avSz, screenW, screenH, shop);

                    // Compact Centered Name below Avatar
                    std::string dispNm = item.name;
                    if (dispNm.size() > 16) dispNm = dispNm.substr(0, 14) + "..";
                    UIRenderer::drawStringCentered(dispNm, cx + G.cardW * 0.5f, cy + 112.0f, 7.6f,
                                                   owned ? Color4(0.86f, 1.0f, 0.88f) : Color4(0.95f, 0.97f, 1.0f));

                    // Bottom Tactical Price Plaque (or OWNED)
                    float pBx = cx + 6.0f, pBy = cy + G.cardH - 24.0f, pBw = G.cardW - 12.0f, pBh = 19.0f;
                    if (owned) {
                        UIRenderer::drawRect(pBx, pBy, pBw, pBh, Color4(0.14f, 0.44f, 0.20f, 0.96f), true, Color4(0.35f, 1.0f, 0.45f));
                        UIRenderer::drawStringCentered("OWNED", pBx + pBw * 0.5f, pBy + 3.5f, 7.8f, Color4(0.85f, 1.0f, 0.88f));
                    } else if (discPct > 0) {
                        UIRenderer::drawRect(pBx, pBy, pBw, pBh,
                                             affordable ? Color4(0.66f, 0.18f, 0.14f, 0.98f) : Color4(0.26f, 0.12f, 0.14f, 0.90f),
                                             true, Color4(1.0f, 0.82f, 0.28f));
                        UIRenderer::drawStringCentered("SALE " + formatCurrency(finalPrice) + "C",
                                                       pBx + pBw * 0.5f, pBy + 3.5f, 7.6f, affordable ? Color4(1.0f, 0.94f, 0.45f) : Color4(1.0f, 0.65f, 0.58f));
                    } else {
                        UIRenderer::drawRect(pBx, pBy, pBw, pBh,
                                             affordable ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.18f, 0.20f, 0.26f, 0.90f),
                                             true, affordable ? Color4(1, 1, 1) : Color4(0.35f, 0.40f, 0.48f));
                        std::string priceTag = formatCurrency(finalPrice) + (finalPrice >= 1000000 ? " COINS" : " C");
                        UIRenderer::drawStringCentered(priceTag,
                                                       pBx + pBw * 0.5f, pBy + 3.5f, 7.8f, affordable ? Color4(0.06f, 0.06f, 0.08f) : Color4(0.65f, 0.70f, 0.78f));
                    }
                }
            }

            if (hoveredCard != nullptr) {
                float tipW = 390.0f, tipH = 104.0f;
                float tipX = std::clamp((float)hoverX + 16.0f, 8.0f, (float)screenW - tipW - 8.0f);
                float tipY = std::clamp((float)hoverY - tipH - 8.0f, 8.0f, (float)screenH - tipH - 8.0f);
                UnitRoleInfo hRole = GetUnitKuroRoleInfo(hoveredCard->type);
                bool hOwned = upgrades.isSupportUnlocked(hoveredCard->type);
                int hFinal = upgrades.getDiscountedShopPrice(hoveredCard->type);
                UIRenderer::drawRect(tipX, tipY, tipW, tipH, Color4(0.05f, 0.08f, 0.13f, 0.99f), true, hoveredDisc > 0 ? Color4(1.0f, 0.48f, 0.34f) : hRole.color);
                UIRenderer::drawString(hoveredCard->name + "  [" + std::string(hRole.roleTitle) + " | " + GetGearWeaponKindName(GetUnitRequiredWeaponKind(hoveredCard->type)) + "]",
                                       tipX + 10.0f, tipY + 8.0f, 8.6f, Color4(1.0f, 0.92f, 0.36f));
                UIRenderer::drawString(hoveredCard->role + "  |  Deploy: " + std::to_string(GetUnitBaseGoldCost(hoveredCard->type)) + "G",
                                       tipX + 10.0f, tipY + 26.0f, 7.8f, hRole.color);
                std::string pMsg = hOwned ? "STATUS: OWNED & READY FOR BATTLE"
                                          : (hoveredDisc > 0 ? ("SALE -" + std::to_string(hoveredDisc) + "%: " + formatCurrency(hFinal) + " COINS (Was " + formatCurrency(hoveredCard->cost) + " C)")
                                                             : ("PRICE: " + formatCurrency(hoveredCard->cost) + " COINS"));
                UIRenderer::drawString(pMsg, tipX + 10.0f, tipY + 44.0f, 8.0f, hoveredDisc > 0 ? Color4(0.45f, 1.0f, 0.62f) : Color4(1.0f, 0.86f, 0.28f));
                std::string dTxt = hoveredCard->desc;
                if (dTxt.size() > 62) {
                    UIRenderer::drawString(dTxt.substr(0, 62), tipX + 10.0f, tipY + 64.0f, 7.4f, Color4(0.86f, 0.90f, 0.96f));
                    UIRenderer::drawString(dTxt.substr(62), tipX + 10.0f, tipY + 80.0f, 7.4f, Color4(0.86f, 0.90f, 0.96f));
                } else {
                    UIRenderer::drawString(dTxt, tipX + 10.0f, tipY + 66.0f, 7.6f, Color4(0.86f, 0.90f, 0.96f));
                }
            }
        } else if (mainTab == 2) {
            auto items = getOwnedSquadItems(upgrades);
            UIRenderer::drawString("ADJUST DEPLOYMENT SQUAD COUNT PER SUMMON (1 TO 15) - IN-BATTLE GOLD COST SCALES AUTOMATICALLY",
                                   CONTENT_X, 92.0f, 10.6f, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawString("All combat troops & Ultimate Champions can summon up to 15 per click! Powder Kegs use Multi-Barrel Fan Spread!",
                                   CONTENT_X, 112.0f, 9.2f, Color4(0.75f, 0.85f, 0.95f));

            int totalRows = std::max(1, ((int)items.size() + 1) / 2);
            float startX = CONTENT_X;
            float startY = 136.0f;
            float cardW = std::max(280.0f, ((float)screenW - CONTENT_X - 96.0f - 20.0f) * 0.5f);
            float cardH = 84.0f;
            float gapX = 20.0f;
            float gapY = 12.0f;
            int visRows = std::max(1, (int)((screenH - startY - 24.0f) / (cardH + gapY)));
            int maxScroll = std::max(0, totalRows - visRows);
            int curScroll = std::clamp(squadScrollRow, 0, maxScroll);

            // Scroll buttons
            float sbX = (float)screenW - 76.0f;
            UIRenderer::drawRect(sbX, startY, 52.0f, 42.0f, (curScroll > 0) ? Color4(0.16f, 0.22f, 0.32f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
            UIRenderer::drawString("^", sbX + 21.0f, startY + 12.0f, 14.0f, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawRect(sbX, startY + 52.0f, 52.0f, 42.0f, (curScroll < maxScroll) ? Color4(0.16f, 0.22f, 0.32f, 0.95f) : Color4(0.08f, 0.10f, 0.14f, 0.6f), true, Color4(0.96f, 0.77f, 0.24f, 0.8f));
            UIRenderer::drawString("v", sbX + 21.0f, startY + 64.0f, 14.0f, Color4(0.96f, 0.77f, 0.24f));

            for (int r = 0; r < visRows; r++) {
                int rowIdx = curScroll + r;
                if (rowIdx >= totalRows) break;
                for (int c = 0; c < 2; c++) {
                    int idx = rowIdx * 2 + c;
                    if (idx >= (int)items.size()) break;
                    const auto& item = items[idx];
                    float cx = startX + (float)c * (cardW + gapX);
                    float cy = startY + (float)r * (cardH + gapY);

                    int unitCost = GetUnitBaseGoldCost(item.type);
                    int qty = upgrades.getUnitDeployCount(item.type);
                    int totalCost = upgrades.getEffectiveCost(item.type, unitCost);
                    const UltimateTroopSpec* usp = GetUltimateTroopSpec(item.type);

                    UIRenderer::drawRect(cx, cy, cardW, cardH, Color4(0.10f, 0.13f, 0.18f, 0.95f), true, Color4(0.40f, 0.78f, 0.96f, 0.65f));
                    drawUnitAvatarThumb(item.type, cx + 10.0f, cy + 15.0f, 52.0f, screenW, screenH, shop);
                    UIRenderer::drawString(item.name, cx + 70.0f, cy + 12.0f, 12.6f, Color4(0.96f, 0.77f, 0.24f));
                    UIRenderer::drawString(item.role + " | " + std::to_string(unitCost) + "G PER UNIT", cx + 70.0f, cy + 32.0f, 9.6f, Color4(0.45f, 0.88f, 1.0f));
                    std::string costStr = usp
                        ? ("RITUAL (x" + std::to_string(qty) + "): " + formatCurrency(totalCost) + "G + " + std::to_string(usp->sacrificeCount * qty) + "x " + usp->sacBaseName)
                        : ("DEPLOY COST (x" + std::to_string(qty) + "): " + formatCurrency(totalCost) + "G");
                    UIRenderer::drawString(costStr, cx + 70.0f, cy + 52.0f, usp ? 9.0f : 10.2f, Color4(1.0f, 0.86f, 0.26f));

                    float minusX = cx + cardW - 146.0f;
                    float qtyX   = cx + cardW - 104.0f;
                    float plusX  = cx + cardW - 52.0f;
                    float btnY   = cy + 24.0f;
                    float btnS   = 36.0f;

                    bool canDec = (qty > 1);
                    bool canInc = (qty < 15);
                    UIRenderer::drawRect(minusX, btnY, btnS, btnS, canDec ? Color4(0.28f, 0.14f, 0.16f, 0.95f) : Color4(0.12f, 0.14f, 0.18f, 0.6f), true, Color4(0.95f, 0.4f, 0.4f, canDec ? 0.9f : 0.3f));
                    UIRenderer::drawString("-", minusX + 14.0f, btnY + 8.0f, 16.0f, canDec ? Color4(1, 1, 1) : Color4(0.4f, 0.4f, 0.45f));

                    UIRenderer::drawRect(qtyX, btnY, 46.0f, btnS, Color4(0.06f, 0.09f, 0.14f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.85f));
                    UIRenderer::drawString("x" + std::to_string(qty), qtyX + (qty >= 10 ? 7.0f : 12.0f), btnY + 9.0f, 13.5f, Color4(0.35f, 1.0f, 0.55f));

                    UIRenderer::drawRect(plusX, btnY, btnS, btnS, canInc ? Color4(0.14f, 0.28f, 0.18f, 0.95f) : Color4(0.12f, 0.14f, 0.18f, 0.6f), true, Color4(0.35f, 0.95f, 0.5f, canInc ? 0.9f : 0.3f));
                    UIRenderer::drawString("+", plusX + 11.0f, btnY + 8.0f, 16.0f, canInc ? Color4(1, 1, 1) : Color4(0.4f, 0.4f, 0.45f));
                }
            }
        } else if (mainTab == 3) {
            const auto& ultSpecs = GetUltimateTroopSpecs();
            UIRenderer::drawString("APEX CITADEL ULTIMATE VAULT - CLEAR STAGE X-10/X-20 THEN PURCHASE WITH SILVER COINS!",
                CONTENT_X, 92.0f, 10.2f, Color4(1.0f, 0.85f, 0.28f));

            float startX = CONTENT_X;
            float startY = 120.0f;
            float cardW = std::max(280.0f, ((float)screenW - CONTENT_X - 24.0f - 24.0f) * 0.5f);
            float cardH = 148.0f;
            float gapX = 24.0f;
            float gapY = 14.0f;

            int totalRows = ((int)ultSpecs.size() + 1) / 2;
            int maxVisRows = 3;
            squadScrollRow = std::clamp(squadScrollRow, 0, std::max(0, totalRows - maxVisRows));

            UIRenderer::drawString("MOUSE WHEEL: SCROLL ROW (" + std::to_string(squadScrollRow + 1) + "/" + std::to_string(std::max(1, totalRows - maxVisRows + 1)) + ")",
                (float)screenW - 280.0f, 92.0f, 9.4f, Color4(0.55f, 0.92f, 1.0f));

            for (int r = 0; r < maxVisRows; r++) {
                int dataRow = squadScrollRow + r;
                if (dataRow >= totalRows) break;
                for (int c = 0; c < 2; c++) {
                    int idx = dataRow * 2 + c;
                    if (idx >= (int)ultSpecs.size()) break;
                    const auto& usp = ultSpecs[idx];
                    float cx = startX + c * (cardW + gapX);
                    float cy = startY + r * (cardH + gapY);

                    bool stageCleared = upgrades.isUltimateMilestoneReached(usp);
                    bool owned = upgrades.isSupportUnlocked(usp.type);
                    bool affordable = (stageCleared && !owned && upgrades.treasury >= usp.coinUnlockCost);
                    Color4 borderCol = owned ? Color4(1.0f, 0.85f, 0.25f, 0.95f)
                                             : (stageCleared ? Color4(0.35f, 0.92f, 1.0f, 0.90f) : Color4(0.35f, 0.38f, 0.45f, 0.55f));
                    UIRenderer::drawRect(cx, cy, cardW, cardH,
                        owned ? Color4(0.14f, 0.12f, 0.20f, 0.96f) : Color4(0.09f, 0.11f, 0.16f, 0.92f), true, borderCol);
                    drawUnitAvatarThumb(usp.type, cx + 10.0f, cy + 12.0f, 52.0f, screenW, screenH, shop);

                    UIRenderer::drawString(std::string(usp.fullTitle) + "  " + usp.iconTag, cx + 70, cy + 10, 12.0f, usp.auraCol);
                    int actN = (usp.unlockStage - 1) / 20 + 1;
                    int stN = (usp.unlockStage - 1) % 20 + 1;
                    std::string badge = owned ? ("OWNED (STAGE " + std::to_string(actN) + "-" + std::to_string(stN) + ")")
                                              : (stageCleared ? ("STAGE " + std::to_string(actN) + "-" + std::to_string(stN) + " CLEARED -> BUY!")
                                                              : ("LOCKED - CLEAR " + std::to_string(actN) + "-" + std::to_string(stN)));
                    UIRenderer::drawString(badge, cx + cardW - 225.0f, cy + 12, 9.2f,
                        owned ? Color4(0.35f, 1.0f, 0.50f) : (stageCleared ? Color4(0.35f, 0.95f, 1.0f) : Color4(1.0f, 0.45f, 0.35f)));

                    UIRenderer::drawString("SUMMON: Sacrifice " + std::to_string(usp.sacrificeCount) + "x " +
                        usp.sacBaseName + " + " + formatCurrency(usp.goldCost) + "G | PRICE: " + formatCurrency(usp.coinUnlockCost) + "C",
                        cx + 70, cy + 31, 9.2f, Color4(1.0f, 0.72f, 0.30f));
                    UIRenderer::drawString(usp.statScaleNote, cx + 70, cy + 50, 9.2f, Color4(0.45f, 0.94f, 1.0f));
                    UIRenderer::drawString("DUAL SKILLS (10-15s): AoE Nova DMG + Friendly Heal (Up to x15 Summon!)",
                        cx + 14, cy + 74, 8.8f, Color4(0.45f, 1.0f, 0.62f));
                    UIRenderer::drawString(usp.lore, cx + 14, cy + 94, 8.6f, Color4(0.82f, 0.86f, 0.94f));

                    float btnW = 190.0f, btnH = 30.0f;
                    float btnX = cx + cardW - btnW - 14.0f;
                    float btnY = cy + cardH - btnH - 8.0f;
                    if (owned) {
                        UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.15f, 0.45f, 0.20f, 0.95f), true, Color4(0.3f, 1.0f, 0.4f));
                        UIRenderer::drawString("PURCHASED & READY", btnX + 20, btnY + 8, 10.2f, Color4(0.4f, 1.0f, 0.5f));
                    } else if (stageCleared) {
                        Color4 btnBg = affordable ? Color4(0.96f, 0.77f, 0.24f, 0.95f) : Color4(0.20f, 0.22f, 0.26f, 0.85f);
                        Color4 txtCol = affordable ? Color4(0.08f, 0.08f, 0.08f) : Color4(0.55f, 0.55f, 0.60f);
                        UIRenderer::drawRect(btnX, btnY, btnW, btnH, btnBg, true, affordable ? Color4(1, 1, 1) : Color4(0.35f, 0.35f, 0.4f));
                        UIRenderer::drawString("BUY: " + formatCurrency(usp.coinUnlockCost) + " COINS", btnX + 12, btnY + 8, 9.8f, txtCol);
                    } else {
                        UIRenderer::drawRect(btnX, btnY, btnW, btnH, Color4(0.18f, 0.12f, 0.14f, 0.85f), true, Color4(0.55f, 0.25f, 0.28f));
                        UIRenderer::drawString("CLEAR STAGE " + std::to_string(actN) + "-" + std::to_string(stN) + " FIRST", btnX + 12, btnY + 8, 9.4f, Color4(0.85f, 0.45f, 0.45f));
                    }
                }
            }
        }
    }
};

} // namespace MedievalTD
