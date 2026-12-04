#pragma once

#include "Common.hpp"
#include "Renderer3D.hpp"
#include "SkinManager.hpp"
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

namespace MedievalTD {

struct StageMapNode {
    int stageIndex;       // 0..99 (Stages 1-1 through 5-20)
    std::string code;     // "STAGE 1-1"
    std::string name;     // Short tactical mission title
    std::string subtitle; // Geographic location label
    float normX;          // Normalized X inside map [0.0 - 1.0]
    float normY;          // Normalized Y inside map [0.0 - 1.0]
    int difficultyStars;  // 1 to 5
    std::string briefing;
    std::string enemyIntel;
    std::string unlockUnit;
    int stipendReward;
    bool isBossMilestone = false;
};

class CampaignMapView {
public:
    int selectedStage = 0;    // 0 to 99
    int maxUnlockedStage = 0; // Stage 1-1 unlocked by default, clears up to Stage 5-20 (idx 99)
    float animTimer = 0.0f;
    int hoveredNode = -1;

    enum class Action {
        None,
        DeployBattle,
        DeploySubStage,
        DeployPart1Story,
        DeployPart1Combat,
        StartEndlessMode,
        BackToMenu,
        OpenMinigames,
        DifficultyChanged
    };

    int currentPart = 0;           // 0..11 (Part 0 = 12 Classic Acts 1-1..12-20; Part 1..11 = Story & 3rd-Person Combat)
    int selectedPart1Stage = 0;    // 0..PART1_STAGE_COUNT-1 (Part 1 Act 1: 1-1..1-10)
    bool part1Unlocked = false;
    int part1MaxUnlocked = 0;
    uint32_t part1ClearedMask = 0u;

    static std::pair<float, float> getPart1NodeNormPos(int k) {
        int col = k % 5;
        int row = k / 5;
        float nx = 0.14f + (float)col * 0.18f;
        float ny = (row == 0) ? 0.36f : 0.65f;
        return { nx, ny };
    }

    bool isPart1NodeUnlocked(int k) const {
        return part1Unlocked && k >= 0 && k < PART1_STAGE_COUNT && k <= part1MaxUnlocked;
    }

    GameDifficulty selectedDifficulty = GameDifficulty::Normal;
    bool showEndlessModal = false;
    bool showSubStageMode = false;
    int selectedSubStageIdx = 0; // 0..19 across Act 6 (0..9) & Act 7 (10..19)
    int campaignRunMult = 1;     // 1..40 Campaign / Sub-Stage Run & Reward Multiplier
    bool isDraggingCampaignSlider = false;

    // Left Story Part Sidebar & Per-Part Scrollable Horizontal Act Navigation State
    int currentActByPart[TOTAL_CAMPAIGN_PARTS]{};
    float actScrollXByPart[TOTAL_CAMPAIGN_PARTS]{};
    float actTargetScrollXByPart[TOTAL_CAMPAIGN_PARTS]{};
    int lastSyncedPart0Act = -1;
    float partScrollY = 0.0f;
    float partTargetScrollY = 0.0f;

    int hoveredPart = -1;
    int hoveredAct = -1;
    int hoveredActArrow = 0; // -1 left, +1 right, 0 none

    bool isDraggingActBar = false;
    bool actDragMoved = false;
    float actDragStartX = 0.0f;
    float actDragStartScrollX = 0.0f;
    int actPressedIdx = -1;
    bool isDraggingActThumb = false;

    bool isDraggingPartRail = false;
    bool partDragMoved = false;
    float partDragStartY = 0.0f;
    float partDragStartScrollY = 0.0f;
    int partPressedIdx = -1;

    bool isDraggingAny() const {
        return isDraggingCampaignSlider || isDraggingActBar || isDraggingActThumb || isDraggingPartRail;
    }

    int getActivePartAct() const {
        return (currentPart == 0) ? currentAct : currentActByPart[std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1)];
    }

    bool isShowingPart1PlayableAct() const {
        return currentPart == 1 && currentActByPart[1] == 1;
    }

    bool isShowingComingSoonView() const {
        return currentPart >= 2 || (currentPart == 1 && currentActByPart[1] >= 2);
    }

    struct CampaignLayout {
        float scale;
        float contentY, contentH;
        // Left vertical Story Parts sidebar
        float partRailX, partRailY, partRailW, partRailH;
        float partHeaderH;
        float partViewX, partViewY, partViewW, partViewH;
        float partItemH, partItemGap, partContentH, partMaxScrollY, partCardW;
        // Right Stage Intel Dossier Panel
        float panelX, panelY, panelW, panelH;
        // Center Map Canvas
        float mapX, mapY, mapW, mapH;
        // Top Horizontal Scrollable Act Bar inside Map Canvas
        float actBarX, actBarY, actBarW, actBarH;
        float actArrowW;
        float actViewX, actViewY, actViewW, actViewH;
        float actTabW, actTabGap, actContentW, actMaxScrollX;
        float actTrackX, actTrackY, actTrackW, actTrackH;
        // Sub-stage toggle strip / Part 1 info bar
        float subBarX, subBarY, subBarW, subBarH;
    };

    static CampaignLayout computeLayout(int screenW, int screenH, int actCount = CAMPAIGN_ACTS) {
        CampaignLayout L{};
        L.scale = getScale(screenW, screenH);
        float s = L.scale;
        L.contentY = 70.0f * s;
        L.contentH = (float)screenH - 95.0f * s;

        // Left Vertical Part Navigation Sidebar
        L.partRailX = 16.0f * s;
        L.partRailY = L.contentY;
        L.partRailW = 142.0f * s;
        L.partRailH = L.contentH;
        L.partHeaderH = 26.0f * s;
        L.partViewX = L.partRailX + 5.0f * s;
        L.partViewY = L.partRailY + L.partHeaderH + 4.0f * s;
        L.partViewW = L.partRailW - 10.0f * s;
        L.partViewH = std::max(40.0f, L.partRailH - L.partHeaderH - 10.0f * s);
        L.partItemH = 44.0f * s;
        L.partItemGap = 4.0f * s;
        L.partContentH = (float)TOTAL_CAMPAIGN_PARTS * L.partItemH + (float)(TOTAL_CAMPAIGN_PARTS - 1) * L.partItemGap;
        L.partMaxScrollY = std::max(0.0f, L.partContentH - L.partViewH);
        L.partCardW = (L.partMaxScrollY > 0.5f) ? (L.partViewW - 7.0f * s) : L.partViewW;

        // Right Stage Intel Dossier Panel
        L.panelW = 340.0f * s;
        L.panelX = (float)screenW - L.panelW - 18.0f * s;
        L.panelY = L.contentY;
        L.panelH = L.contentH;

        // Center Map Canvas
        L.mapX = L.partRailX + L.partRailW + 10.0f * s;
        L.mapY = L.contentY;
        L.mapW = std::max(260.0f * s, (L.panelX - 12.0f * s) - L.mapX);
        L.mapH = L.contentH;

        // Top Horizontal Scrollable Act Bar
        L.actBarX = L.mapX + 12.0f * s;
        L.actBarY = L.mapY + 8.0f * s;
        L.actBarW = L.mapW - 24.0f * s;
        L.actBarH = 28.0f * s;
        L.actArrowW = 24.0f * s;
        L.actViewX = L.actBarX + L.actArrowW + 5.0f * s;
        L.actViewY = L.actBarY;
        L.actViewW = std::max(80.0f, L.actBarW - 2.0f * (L.actArrowW + 5.0f * s));
        L.actViewH = L.actBarH;
        L.actTabW = 158.0f * s;
        L.actTabGap = 6.0f * s;
        L.actContentW = (float)actCount * L.actTabW + (float)std::max(0, actCount - 1) * L.actTabGap;
        L.actMaxScrollX = std::max(0.0f, L.actContentW - L.actViewW);

        // Slim horizontal scrollbar track beneath Act tabs
        L.actTrackX = L.actViewX;
        L.actTrackY = L.actBarY + L.actBarH + 4.0f * s;
        L.actTrackW = L.actViewW;
        L.actTrackH = 6.0f * s;

        // Sub-stage / Part 1 info strip
        L.subBarX = L.actBarX;
        L.subBarY = L.actTrackY + L.actTrackH + 5.0f * s;
        L.subBarW = L.actBarW;
        L.subBarH = 20.0f * s;
        return L;
    }

    static const char* getPartShortTitle(int partIdx) {
        static const char* kShortTitles[TOTAL_CAMPAIGN_PARTS] = {
            "DAWN CRUSADE",
            "SHATTERED HORIZON",
            "FROSTBOUND",
            "SIREN ABYSS",
            "ROCK KINGS",
            "ONI CITADEL",
            "CHRONO VAULT",
            "RAVEN PEAKS",
            "SOLAR ARCHON",
            "DEMON RIFT",
            "DRAGON THRONE",
            "ETERNAL DAWN"
        };
        return kShortTitles[std::clamp(partIdx, 0, TOTAL_CAMPAIGN_PARTS - 1)];
    }

    static std::string getActTabLabel(int partIdx, int actNum, bool unlocked) {
        static const char* kTabShortNames[CAMPAIGN_ACTS] = {
            "ACT 1: FRONTIER",
            "ACT 2: SHADOWS",
            "ACT 3: GAUNTLET",
            "ACT 4: XUAN YU",
            "ACT 5: DOMINION",
            "ACT 6: BLOODMOON",
            "ACT 7: CATACOMBS",
            "ACT 8: NECROPOLIS",
            "ACT 9: ECLIPSE",
            "ACT 10: IMMORTAL",
            "ACT 11: ABYSSAL",
            "ACT 12: EMPEROR"
        };
        int aIdx = std::clamp(actNum - 1, 0, CAMPAIGN_ACTS - 1);
        if (partIdx == 0) {
            return unlocked ? std::string(kTabShortNames[aIdx]) : (std::string(kTabShortNames[aIdx]) + " [L]");
        }
        if (partIdx == 1 && actNum == 1) {
            return unlocked ? std::string("ACT 1: HORIZON") : std::string("ACT 1: HORIZON [L]");
        }
        return "ACT " + std::to_string(actNum) + ": SOON";
    }

    static std::string fitTextToWidth(const std::string& text, float maxW, float fontSize) {
        if (maxW <= 8.0f || UIRenderer::getStringWidth(text, fontSize) <= maxW) return text;
        std::string out = text;
        while (out.size() > 2 && UIRenderer::getStringWidth(out + "..", fontSize) > maxW) {
            out.pop_back();
        }
        return (out.size() <= 2) ? out : (out + "..");
    }

    void ensureActVisible(int partIdx, int actNum, int screenW, int screenH, bool snapImmediate = false) {
        int p = std::clamp(partIdx, 0, TOTAL_CAMPAIGN_PARTS - 1);
        int a = std::clamp(actNum, 1, CAMPAIGN_ACTS);
        CampaignLayout L = computeLayout(screenW, screenH);
        float pad = 14.0f * L.scale;
        float tabLeft = (float)(a - 1) * (L.actTabW + L.actTabGap);
        float tabRight = tabLeft + L.actTabW;
        float tgt = std::clamp(actTargetScrollXByPart[p], 0.0f, L.actMaxScrollX);
        if (tabLeft < tgt + pad) {
            tgt = std::max(0.0f, tabLeft - pad);
        } else if (tabRight > tgt + L.actViewW - pad) {
            tgt = std::min(L.actMaxScrollX, tabRight - L.actViewW + pad);
        }
        tgt = std::clamp(tgt, 0.0f, L.actMaxScrollX);
        actTargetScrollXByPart[p] = tgt;
        if (snapImmediate) {
            actScrollXByPart[p] = tgt;
        }
    }

    void selectPart(int partIdx, int screenW, int screenH) {
        int p = std::clamp(partIdx, 0, TOTAL_CAMPAIGN_PARTS - 1);
        currentActByPart[0] = currentAct;
        currentPart = p;
        hoveredNode = -1;
        int activeAct = (p == 0) ? currentAct : currentActByPart[p];
        ensureActVisible(p, activeAct, screenW, screenH, false);
    }

    void selectActForCurrentPart(int actNum, int screenW, int screenH) {
        int a = std::clamp(actNum, 1, CAMPAIGN_ACTS);
        if (currentPart == 0) {
            int actStartStage = (a - 1) * STAGES_PER_ACT;
            if (maxUnlockedStage >= actStartStage) {
                currentAct = a;
                currentActByPart[0] = a;
                lastSyncedPart0Act = a;
                if (currentAct != 6 && currentAct != 7) {
                    showSubStageMode = false;
                } else {
                    selectedSubStageIdx = (currentAct == 6) ? 0 : 10;
                }
                int actEndStage = a * STAGES_PER_ACT - 1;
                if (selectedStage < actStartStage || selectedStage > actEndStage) {
                    selectedStage = std::min(actEndStage, maxUnlockedStage);
                }
                hoveredNode = -1;
                ensureActVisible(0, a, screenW, screenH, false);
            }
        } else {
            int p = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);
            currentActByPart[p] = a;
            hoveredNode = -1;
            ensureActVisible(p, a, screenW, screenH, false);
        }
    }

    struct CampaignSliderLayout {
        float boxX, boxY, boxW, boxH;
        float minusX, minusY, btnS;
        float plusX, plusY;
        float trackX, trackY, trackW, trackH;
        float chipY, chipW, chipH, chipGap;
    };

    static CampaignSliderLayout computeCampaignSliderLayout(int screenW, int screenH) {
        CampaignSliderLayout S{};
        CampaignLayout L = computeLayout(screenW, screenH);
        float scale = L.scale;
        float panelW = L.panelW;
        float panelX = L.panelX;
        float panelY = L.panelY;
        float panelH = L.panelH;
        float deployBtnY = panelY + panelH - 64.0f * scale;

        S.boxX = panelX + 16.0f * scale;
        S.boxY = panelY + 476.0f * scale;
        S.boxW = panelW - 32.0f * scale;
        S.boxH = std::clamp(deployBtnY - S.boxY - 6.0f * scale, 56.0f * scale, 78.0f * scale);

        S.btnS   = 20.0f * scale;
        S.minusY = S.boxY + 23.0f * scale;
        S.minusX = S.boxX + 8.0f * scale;
        S.plusX  = S.boxX + S.boxW - S.btnS - 8.0f * scale;
        S.plusY  = S.minusY;

        S.trackX = S.minusX + S.btnS + 8.0f * scale;
        S.trackW = std::max(40.0f, S.plusX - S.trackX - 8.0f * scale);
        S.trackH = 7.0f * scale;
        S.trackY = S.minusY + (S.btnS - S.trackH) * 0.5f;

        S.chipGap = 6.0f * scale;
        S.chipH   = std::min(19.0f * scale, std::max(14.0f * scale, S.boxY + S.boxH - (S.minusY + S.btnS + 6.0f * scale)));
        S.chipY   = S.boxY + S.boxH - S.chipH - 5.0f * scale;
        S.chipW   = (S.boxW - 16.0f * scale - 3.0f * S.chipGap) / 4.0f;
        return S;
    }

    void updateCampaignSliderFromMouse(int mouseX, int screenW, int screenH) {
        CampaignSliderLayout S = computeCampaignSliderLayout(screenW, screenH);
        float t = std::clamp(((float)mouseX - S.trackX) / std::max(1.0f, S.trackW), 0.0f, 1.0f);
        campaignRunMult = std::clamp(1 + (int)std::lround(t * 39.0f), 1, 40);
    }

    void updateActScrollFromThumb(int mouseX, int screenW, int screenH) {
        CampaignLayout L = computeLayout(screenW, screenH);
        if (L.actMaxScrollX <= 0.5f) return;
        float thumbW = std::max(28.0f * L.scale, L.actTrackW * (L.actViewW / std::max(1.0f, L.actContentW)));
        float usableW = std::max(1.0f, L.actTrackW - thumbW);
        float t = std::clamp(((float)mouseX - L.actTrackX - thumbW * 0.5f) / usableW, 0.0f, 1.0f);
        int p = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);
        float sc = t * L.actMaxScrollX;
        actScrollXByPart[p] = sc;
        actTargetScrollXByPart[p] = sc;
    }

    void handleMouseUp(int mouseX = 0, int mouseY = 0, int screenW = 1280, int screenH = 720) {
        (void)mouseX;
        (void)mouseY;
        if (isDraggingActBar && !actDragMoved && actPressedIdx >= 1) {
            selectActForCurrentPart(actPressedIdx, screenW, screenH);
        }
        if (isDraggingPartRail && !partDragMoved && partPressedIdx >= 0) {
            selectPart(partPressedIdx, screenW, screenH);
        }
        isDraggingCampaignSlider = false;
        isDraggingActBar = false;
        actDragMoved = false;
        actPressedIdx = -1;
        isDraggingActThumb = false;
        isDraggingPartRail = false;
        partDragMoved = false;
        partPressedIdx = -1;
    }

    static std::string getSubStageCode(int subIdx) {
        int idx = std::clamp(subIdx, 0, 19);
        int act = (idx < 10) ? 6 : 7;
        int sub = (idx % 10) * 2 + 1; // 1, 3, ..., 19
        return std::to_string(act) + "-" + std::to_string(sub) + "S";
    }

    static std::pair<float, float> getSubStageNodeNormPos(int localIdx) {
        int col = localIdx % 5;
        int row = localIdx / 5;
        float nx = 0.14f + (float)col * 0.18f;
        float ny = (row == 0) ? 0.36f : 0.65f;
        return { nx, ny };
    }

    bool isSubStageUnlocked(int subIdx) const {
        int hostSt = GetSubStageHostStageNum(subIdx); // 1-based stage 101..139
        return maxUnlockedStage >= (hostSt - 1);
    }

    int currentAct = 1; // 1 to 12 (20 stages each)
    std::vector<StageMapNode> nodesByAct[CAMPAIGN_ACTS];

    const std::vector<StageMapNode>& getActiveNodes() const {
        int actIdx = std::clamp(currentAct - 1, 0, CAMPAIGN_ACTS - 1);
        return nodesByAct[actIdx];
    }

    const StageMapNode& getSelectedNode() const {
        int clamped = std::clamp(selectedStage, 0, TOTAL_CAMPAIGN_STAGES - 1);
        int actIdx = clamped / STAGES_PER_ACT;
        int subIdx = clamped % STAGES_PER_ACT;
        return nodesByAct[actIdx][subIdx];
    }

    CampaignMapView() {
        for (int p = 0; p < TOTAL_CAMPAIGN_PARTS; p++) {
            currentActByPart[p] = 1;
            actScrollXByPart[p] = 0.0f;
            actTargetScrollXByPart[p] = 0.0f;
        }
        for (int act = 1; act <= CAMPAIGN_ACTS; act++) {
            nodesByAct[act - 1].reserve(STAGES_PER_ACT);
            for (int sub = 1; sub <= STAGES_PER_ACT; sub++) {
                nodesByAct[act - 1].push_back(buildStageNode(act, sub));
            }
        }
    }

    void update(float dt) {
        animTimer += dt;
        float alpha = 1.0f - std::exp(-16.0f * std::clamp(dt, 0.001f, 0.05f));
        int p = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);
        if (!isDraggingActBar && !isDraggingActThumb) {
            float diff = actTargetScrollXByPart[p] - actScrollXByPart[p];
            if (std::fabs(diff) < 0.5f) actScrollXByPart[p] = actTargetScrollXByPart[p];
            else actScrollXByPart[p] += diff * alpha;
        }
        if (!isDraggingPartRail) {
            float diffY = partTargetScrollY - partScrollY;
            if (std::fabs(diffY) < 0.5f) partScrollY = partTargetScrollY;
            else partScrollY += diffY * alpha;
        }
    }

    void handleMouseWheel(short delta, int mouseX, int mouseY, int screenW, int screenH) {
        if (showEndlessModal) return;
        CampaignLayout L = computeLayout(screenW, screenH);
        if ((float)mouseX >= L.partRailX && (float)mouseX <= L.partRailX + L.partRailW &&
            (float)mouseY >= L.partRailY && (float)mouseY <= L.partRailY + L.partRailH) {
            if (L.partMaxScrollY > 0.5f) {
                float stepY = (delta < 0 ? 52.0f : -52.0f) * L.scale;
                partTargetScrollY = std::clamp(partTargetScrollY + stepY, 0.0f, L.partMaxScrollY);
            }
            return;
        }
        if ((float)mouseX >= L.mapX && (float)mouseX <= L.mapX + L.mapW &&
            (float)mouseY >= L.mapY && (float)mouseY <= L.mapY + L.mapH) {
            if (L.actMaxScrollX > 0.5f) {
                int p = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);
                float stepX = (delta < 0 ? 115.0f : -115.0f) * L.scale;
                actTargetScrollXByPart[p] = std::clamp(actTargetScrollXByPart[p] + stepX, 0.0f, L.actMaxScrollX);
            }
        }
    }

    void handleHorizontalWheel(short delta, int screenW, int screenH) {
        if (showEndlessModal) return;
        CampaignLayout L = computeLayout(screenW, screenH);
        if (L.actMaxScrollX > 0.5f) {
            int p = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);
            float stepX = (delta > 0 ? 115.0f : -115.0f) * L.scale;
            actTargetScrollXByPart[p] = std::clamp(actTargetScrollXByPart[p] + stepX, 0.0f, L.actMaxScrollX);
        }
    }

    void handleMouseMove(int mouseX, int mouseY, int screenW, int screenH) {
        CampaignLayout L = computeLayout(screenW, screenH);
        float scale = L.scale;
        int p = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);

        if (isDraggingCampaignSlider) {
            updateCampaignSliderFromMouse(mouseX, screenW, screenH);
        }
        if (isDraggingActThumb) {
            updateActScrollFromThumb(mouseX, screenW, screenH);
        }
        if (isDraggingActBar) {
            float dx = (float)mouseX - actDragStartX;
            if (std::fabs(dx) > 6.0f * scale) {
                actDragMoved = true;
            }
            if (actDragMoved) {
                float sc = std::clamp(actDragStartScrollX - dx, 0.0f, L.actMaxScrollX);
                actScrollXByPart[p] = sc;
                actTargetScrollXByPart[p] = sc;
            }
        }
        if (isDraggingPartRail) {
            float dy = (float)mouseY - partDragStartY;
            if (std::fabs(dy) > 6.0f * scale) {
                partDragMoved = true;
            }
            if (partDragMoved) {
                float sy = std::clamp(partDragStartScrollY - dy, 0.0f, L.partMaxScrollY);
                partScrollY = sy;
                partTargetScrollY = sy;
            }
        }

        hoveredPart = -1;
        hoveredAct = -1;
        hoveredActArrow = 0;

        if (!showEndlessModal) {
            // Left Part Sidebar hover
            if ((float)mouseX >= L.partViewX && (float)mouseX <= L.partViewX + L.partCardW &&
                (float)mouseY >= L.partViewY && (float)mouseY <= L.partViewY + L.partViewH) {
                float localY = (float)mouseY - L.partViewY + partScrollY;
                float stride = L.partItemH + L.partItemGap;
                int idx = (int)std::floor(localY / stride);
                float within = localY - (float)idx * stride;
                if (idx >= 0 && idx < TOTAL_CAMPAIGN_PARTS && within >= 0.0f && within <= L.partItemH) {
                    hoveredPart = idx;
                }
            }

            // Top Act Arrow & Tab hover
            float leftArrowX = L.actBarX;
            float rightArrowX = L.actBarX + L.actBarW - L.actArrowW;
            if ((float)mouseY >= L.actBarY && (float)mouseY <= L.actBarY + L.actBarH) {
                if ((float)mouseX >= leftArrowX && (float)mouseX <= leftArrowX + L.actArrowW) {
                    hoveredActArrow = -1;
                } else if ((float)mouseX >= rightArrowX && (float)mouseX <= rightArrowX + L.actArrowW) {
                    hoveredActArrow = 1;
                } else if ((float)mouseX >= L.actViewX && (float)mouseX <= L.actViewX + L.actViewW) {
                    float localX = (float)mouseX - L.actViewX + actScrollXByPart[p];
                    float stride = L.actTabW + L.actTabGap;
                    int idx = (int)std::floor(localX / stride);
                    float within = localX - (float)idx * stride;
                    if (idx >= 0 && idx < CAMPAIGN_ACTS && within >= 0.0f && within <= L.actTabW) {
                        hoveredAct = idx + 1;
                    }
                }
            }
        }

        float mapX = L.mapX;
        float mapY = L.mapY;
        float mapW = L.mapW;
        float mapH = L.mapH;

        const auto& activeNodes = getActiveNodes();
        hoveredNode = -1;
        if ((float)mouseX < mapX || (float)mouseX > mapX + mapW || (float)mouseY < L.actTrackY + L.actTrackH + 2.0f * scale || (float)mouseY > mapY + mapH) {
            return;
        }
        if (isShowingComingSoonView()) {
            return;
        }
        if (isShowingPart1PlayableAct()) {
            for (int k = 0; k < PART1_STAGE_COUNT; k++) {
                auto [fnx, fny] = getPart1NodeNormPos(k);
                float nx = mapX + fnx * mapW;
                float ny = mapY + fny * mapH;
                float r = 22.0f * scale;
                float dx = (float)mouseX - nx;
                float dy = (float)mouseY - ny;
                if (dx * dx + dy * dy <= r * r) {
                    hoveredNode = k;
                    break;
                }
            }
            return;
        }
        if (showSubStageMode && (currentAct == 6 || currentAct == 7)) {
            int baseSub = (currentAct == 6) ? 0 : 10;
            for (int k = 0; k < 10; k++) {
                auto [fnx, fny] = getSubStageNodeNormPos(k);
                float nx = mapX + fnx * mapW;
                float ny = mapY + fny * mapH;
                float r = 21.0f * scale;
                float dx = (float)mouseX - nx;
                float dy = (float)mouseY - ny;
                if (dx * dx + dy * dy <= r * r) {
                    hoveredNode = baseSub + k;
                    break;
                }
            }
            return;
        }
        for (size_t i = 0; i < activeNodes.size(); i++) {
            float nx = mapX + activeNodes[i].normX * mapW;
            float ny = mapY + activeNodes[i].normY * mapH;
            float r = 21.0f * scale;
            float dx = (float)mouseX - nx;
            float dy = (float)mouseY - ny;
            if (dx * dx + dy * dy <= r * r) {
                hoveredNode = (int)i;
                break;
            }
        }
    }

    Action handleClick(int mouseX, int mouseY, int screenW, int screenH) {
        float scale = getScale(screenW, screenH);

        if (showEndlessModal) {
            float mw = std::min(620.0f * scale, (float)screenW - 40.0f);
            float mh = std::min(430.0f * scale, (float)screenH - 40.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            float closeX = mx0 + mw - 42.0f * scale;
            float closeY = my0 + 10.0f * scale;
            float closeS = 30.0f * scale;
            if (mouseX >= closeX && mouseX <= closeX + closeS && mouseY >= closeY && mouseY <= closeY + closeS) {
                showEndlessModal = false;
                return Action::None;
            }

            float rowX = mx0 + 26.0f * scale;
            float rowW = mw - 52.0f * scale;
            float startY = my0 + 98.0f * scale;
            float rowH = 44.0f * scale;
            float rowGap = 7.0f * scale;
            for (int i = 0; i < 5; i++) {
                float ry = startY + (float)i * (rowH + rowGap);
                if (mouseX >= rowX && mouseX <= rowX + rowW && mouseY >= ry && mouseY <= ry + rowH) {
                    selectedDifficulty = static_cast<GameDifficulty>(i);
                    return Action::DifficultyChanged;
                }
            }

            float btnY = my0 + mh - 56.0f * scale;
            float btnH = 38.0f * scale;
            float halfW = (rowW - 14.0f * scale) * 0.5f;
            if (mouseX >= rowX && mouseX <= rowX + halfW && mouseY >= btnY && mouseY <= btnY + btnH) {
                showEndlessModal = false;
                return Action::None;
            }
            float goX = rowX + halfW + 14.0f * scale;
            if (mouseX >= goX && mouseX <= goX + halfW && mouseY >= btnY && mouseY <= btnY + btnH) {
                showEndlessModal = false;
                return Action::StartEndlessMode;
            }
            if (mouseX < mx0 || mouseX > mx0 + mw || mouseY < my0 || mouseY > my0 + mh) {
                showEndlessModal = false;
            }
            return Action::None;
        }

        // 1. Top-Left Main Menu Button
        float backBtnX = 24.0f * scale;
        float backBtnY = 12.0f * scale;
        float backBtnW = 150.0f * scale;
        float backBtnH = 36.0f * scale;
        if (mouseX >= backBtnX && mouseX <= backBtnX + backBtnW && mouseY >= backBtnY && mouseY <= backBtnY + backBtnH) {
            return Action::BackToMenu;
        }

        // 1B. Top-Right Minigames & Endless Buttons
        float miniBtnW = 180.0f * scale;
        float miniBtnH = 36.0f * scale;
        float miniBtnX = (float)screenW - 395.0f * scale;
        float miniBtnY = 12.0f * scale;
        if (mouseX >= miniBtnX && mouseX <= miniBtnX + miniBtnW && mouseY >= miniBtnY && mouseY <= miniBtnY + miniBtnH) {
            return Action::OpenMinigames;
        }

        float endlessBtnW = 175.0f * scale;
        float endlessBtnH = 36.0f * scale;
        float endlessBtnX = (float)screenW - 200.0f * scale;
        float endlessBtnY = 12.0f * scale;
        if (mouseX >= endlessBtnX && mouseX <= endlessBtnX + endlessBtnW && mouseY >= endlessBtnY && mouseY <= endlessBtnY + endlessBtnH) {
            showEndlessModal = true;
            return Action::None;
        }

        // 2. Layout Geometry (Left Part Sidebar + Center Map Canvas + Right Dossier)
        CampaignLayout L = computeLayout(screenW, screenH);
        float mapX = L.mapX;
        float mapY = L.mapY;
        float mapW = L.mapW;
        float mapH = L.mapH;
        int curP = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);

        // 2A. Left Vertical Story Parts Sidebar
        if ((float)mouseX >= L.partViewX && (float)mouseX <= L.partViewX + L.partCardW &&
            (float)mouseY >= L.partViewY && (float)mouseY <= L.partViewY + L.partViewH) {
            float localY = (float)mouseY - L.partViewY + partScrollY;
            float stride = L.partItemH + L.partItemGap;
            int idx = (int)std::floor(localY / stride);
            float within = localY - (float)idx * stride;
            if (idx >= 0 && idx < TOTAL_CAMPAIGN_PARTS && within >= 0.0f && within <= L.partItemH) {
                if (L.partMaxScrollY <= 0.5f) {
                    selectPart(idx, screenW, screenH);
                } else {
                    isDraggingPartRail = true;
                    partDragMoved = false;
                    partDragStartY = (float)mouseY;
                    partDragStartScrollY = partScrollY;
                    partPressedIdx = idx;
                }
                return Action::None;
            }
        }

        // 2B. Top Horizontal Scrollable Act Bar (Chevrons, Scrollbar Track, Draggable Act Tabs)
        float leftArrowX = L.actBarX;
        float rightArrowX = L.actBarX + L.actBarW - L.actArrowW;
        if ((float)mouseY >= L.actBarY && (float)mouseY <= L.actBarY + L.actBarH) {
            if ((float)mouseX >= leftArrowX && (float)mouseX <= leftArrowX + L.actArrowW) {
                actTargetScrollXByPart[curP] = std::clamp(actTargetScrollXByPart[curP] - 280.0f * scale, 0.0f, L.actMaxScrollX);
                return Action::None;
            }
            if ((float)mouseX >= rightArrowX && (float)mouseX <= rightArrowX + L.actArrowW) {
                actTargetScrollXByPart[curP] = std::clamp(actTargetScrollXByPart[curP] + 280.0f * scale, 0.0f, L.actMaxScrollX);
                return Action::None;
            }
            if ((float)mouseX >= L.actViewX && (float)mouseX <= L.actViewX + L.actViewW) {
                float localX = (float)mouseX - L.actViewX + actScrollXByPart[curP];
                float stride = L.actTabW + L.actTabGap;
                int idx = (int)std::floor(localX / stride);
                float within = localX - (float)idx * stride;
                int hitAct = (idx >= 0 && idx < CAMPAIGN_ACTS && within >= 0.0f && within <= L.actTabW) ? (idx + 1) : -1;
                isDraggingActBar = true;
                actDragMoved = false;
                actDragStartX = (float)mouseX;
                actDragStartScrollX = actScrollXByPart[curP];
                actPressedIdx = hitAct;
                return Action::None;
            }
        }
        if (L.actMaxScrollX > 0.5f &&
            (float)mouseX >= L.actTrackX && (float)mouseX <= L.actTrackX + L.actTrackW &&
            (float)mouseY >= L.actTrackY - 3.0f * scale && (float)mouseY <= L.actTrackY + L.actTrackH + 3.0f * scale) {
            isDraggingActThumb = true;
            updateActScrollFromThumb(mouseX, screenW, screenH);
            return Action::None;
        }

        // Act 6 & Act 7: Main Stages vs 20 Wu Village Sub-Stages Toggle Strip
        if (currentPart == 0 && (currentAct == 6 || currentAct == 7)) {
            float pillGap = 8.0f * scale;
            float pillW = (L.subBarW - pillGap) * 0.5f;
            if ((float)mouseY >= L.subBarY && (float)mouseY <= L.subBarY + L.subBarH) {
                if ((float)mouseX >= L.subBarX && (float)mouseX <= L.subBarX + pillW) {
                    showSubStageMode = false;
                    return Action::None;
                }
                if ((float)mouseX >= L.subBarX + pillW + pillGap && (float)mouseX <= L.subBarX + pillW * 2.0f + pillGap) {
                    showSubStageMode = true;
                    selectedSubStageIdx = (currentAct == 6) ? std::clamp(selectedSubStageIdx, 0, 9)
                                                            : std::clamp(selectedSubStageIdx, 10, 19);
                    return Action::None;
                }
            }
        }

        // Bottom Minigames Banner Click (Part 0)
        float bannerX = mapX + 16.0f * scale;
        float bannerY = mapY + mapH - 34.0f * scale;
        float bannerW = mapW - 32.0f * scale;
        float bannerH = 26.0f * scale;
        if (currentPart == 0 && mouseX >= bannerX && mouseX <= bannerX + bannerW && mouseY >= bannerY && mouseY <= bannerY + bannerH) {
            return Action::OpenMinigames;
        }

        if (isShowingPart1PlayableAct()) {
            for (int k = 0; k < PART1_STAGE_COUNT; k++) {
                auto [fnx, fny] = getPart1NodeNormPos(k);
                float nx = mapX + fnx * mapW;
                float ny = mapY + fny * mapH;
                float r = 24.0f * scale;
                float dx = (float)mouseX - nx;
                float dy = (float)mouseY - ny;
                if (dx * dx + dy * dy <= r * r) {
                    selectedPart1Stage = k;
                    return Action::None;
                }
            }
        } else if (currentPart == 0) {
            // Sub-Stage Nodes when active in Act 6 / Act 7
            if (showSubStageMode && (currentAct == 6 || currentAct == 7)) {
                int baseSub = (currentAct == 6) ? 0 : 10;
                for (int k = 0; k < 10; k++) {
                    auto [fnx, fny] = getSubStageNodeNormPos(k);
                    float nx = mapX + fnx * mapW;
                    float ny = mapY + fny * mapH;
                    float r = 22.0f * scale;
                    float dx = (float)mouseX - nx;
                    float dy = (float)mouseY - ny;
                    if (dx * dx + dy * dy <= r * r) {
                        selectedSubStageIdx = baseSub + k;
                        return Action::None;
                    }
                }
            } else {
                // 20 Stage Nodes on Map
                const auto& activeNodes = getActiveNodes();
                for (size_t i = 0; i < activeNodes.size(); i++) {
                    float nx = mapX + activeNodes[i].normX * mapW;
                    float ny = mapY + activeNodes[i].normY * mapH;
                    float r = 22.0f * scale;
                    float dx = (float)mouseX - nx;
                    float dy = (float)mouseY - ny;
                    if (dx * dx + dy * dy <= r * r) {
                        selectedStage = activeNodes[i].stageIndex;
                        return Action::None;
                    }
                }
            }
        }

        // 3. Right Dossier Panel: Difficulty Selector Pills & Deploy Troops Button
        float panelW = L.panelW;
        float panelX = L.panelX;
        float panelY = L.panelY;
        float panelH = L.panelH;

        float diffBoxX = panelX + 16.0f * scale;
        float diffBoxY = panelY + 348.0f * scale;
        float diffBoxW = panelW - 32.0f * scale;
        float row1Y = diffBoxY + 22.0f * scale;
        float rowH = 24.0f * scale;
        float gap = 5.0f * scale;
        float w1 = (diffBoxW - 12.0f * scale - gap * 2.0f) / 3.0f;
        for (int i = 0; i < 3; i++) {
            float bx = diffBoxX + 6.0f * scale + (float)i * (w1 + gap);
            if (mouseX >= bx && mouseX <= bx + w1 && mouseY >= row1Y && mouseY <= row1Y + rowH) {
                selectedDifficulty = static_cast<GameDifficulty>(i);
                return Action::DifficultyChanged;
            }
        }
        float row2Y = row1Y + rowH + 5.0f * scale;
        float w2 = (diffBoxW - 12.0f * scale - gap) / 2.0f;
        for (int i = 0; i < 2; i++) {
            float bx = diffBoxX + 6.0f * scale + (float)i * (w2 + gap);
            if (mouseX >= bx && mouseX <= bx + w2 && mouseY >= row2Y && mouseY <= row2Y + rowH) {
                selectedDifficulty = static_cast<GameDifficulty>(3 + i);
                return Action::DifficultyChanged;
            }
        }

        // 4. Campaign x1..x40 Run Multiplier Slider & Presets
        if (isSelectedSliderAreaEnabled(screenW, screenH, mouseX, mouseY)) {
            return Action::None;
        }

        float deployBtnX = panelX + 20.0f * scale;
        float deployBtnY = panelY + panelH - 64.0f * scale;
        float deployBtnW = panelW - 40.0f * scale;
        float deployBtnH = 46.0f * scale;

        if (mouseX >= deployBtnX && mouseX <= deployBtnX + deployBtnW && mouseY >= deployBtnY && mouseY <= deployBtnY + deployBtnH) {
            isDraggingCampaignSlider = false;
            if (isShowingComingSoonView()) {
                return Action::None;
            }
            if (isShowingPart1PlayableAct()) {
                if (isPart1NodeUnlocked(selectedPart1Stage)) {
                    const Part1StageSpec& psp = GetPart1StageSpec(selectedPart1Stage);
                    return (psp.kind == CampaignNodeKind::StoryNode) ? Action::DeployPart1Story : Action::DeployPart1Combat;
                }
                return Action::None;
            }
            if (showSubStageMode && (currentAct == 6 || currentAct == 7)) {
                if (isSubStageUnlocked(selectedSubStageIdx)) {
                    return Action::DeploySubStage;
                }
                return Action::None;
            }
            if (selectedStage <= maxUnlockedStage) {
                return Action::DeployBattle;
            }
            return Action::None;
        }

        return Action::None;
    }

    bool isSelectedSliderAreaEnabled(int screenW, int screenH, int mouseX, int mouseY) {
        CampaignSliderLayout S = computeCampaignSliderLayout(screenW, screenH);
        float scale = getScale(screenW, screenH);
        if (mouseX >= S.minusX && mouseX <= S.minusX + S.btnS && mouseY >= S.minusY && mouseY <= S.minusY + S.btnS) {
            campaignRunMult = std::max(1, campaignRunMult - 1);
            return true;
        }
        if (mouseX >= S.plusX && mouseX <= S.plusX + S.btnS && mouseY >= S.plusY && mouseY <= S.plusY + S.btnS) {
            campaignRunMult = std::min(40, campaignRunMult + 1);
            return true;
        }
        if (mouseX >= S.trackX - 8.0f * scale && mouseX <= S.trackX + S.trackW + 8.0f * scale &&
            mouseY >= S.minusY - 2.0f * scale && mouseY <= S.minusY + S.btnS + 2.0f * scale) {
            isDraggingCampaignSlider = true;
            updateCampaignSliderFromMouse(mouseX, screenW, screenH);
            return true;
        }
        static const int kPresets[4] = { 1, 10, 20, 40 };
        for (int p = 0; p < 4; p++) {
            float cx = S.boxX + 8.0f * scale + (float)p * (S.chipW + S.chipGap);
            if (mouseX >= cx && mouseX <= cx + S.chipW && mouseY >= S.chipY && mouseY <= S.chipY + S.chipH) {
                campaignRunMult = kPresets[p];
                return true;
            }
        }
        return false;
    }

    void render(int screenW, int screenH, int64_t playerCoins = 0, const int* stageMasteryMasks = nullptr, int totalMasteryBuffs = 0, uint32_t subStageClearedMask = 0) {
        Renderer3D::setup2DProjection(screenW, screenH);
        CampaignLayout L = computeLayout(screenW, screenH);
        float scale = L.scale;

        if (lastSyncedPart0Act != currentAct) {
            currentActByPart[0] = currentAct;
            lastSyncedPart0Act = currentAct;
            ensureActVisible(0, currentAct, screenW, screenH, true);
        }
        int curP = std::clamp(currentPart, 0, TOTAL_CAMPAIGN_PARTS - 1);
        partScrollY = std::clamp(partScrollY, 0.0f, L.partMaxScrollY);
        partTargetScrollY = std::clamp(partTargetScrollY, 0.0f, L.partMaxScrollY);
        actScrollXByPart[curP] = std::clamp(actScrollXByPart[curP], 0.0f, L.actMaxScrollX);
        actTargetScrollXByPart[curP] = std::clamp(actTargetScrollXByPart[curP], 0.0f, L.actMaxScrollX);

        int activeActNum = getActivePartAct();
        bool showPart1Playable = isShowingPart1PlayableAct();
        bool showComingSoon = isShowingComingSoonView();

        // --- 1. OVERALL BACKGROUND & TOP HEADER BAR ---
        UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.04f, 0.06f, 0.09f, 1.0f));
        UIRenderer::drawRect(0, 0, (float)screenW, 60.0f * scale, Color4(0.08f, 0.11f, 0.16f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.7f));

        // Back to Menu Button & Everyday Coins Balance Badge
        float backBtnX = 24.0f * scale;
        float backBtnY = 12.0f * scale;
        float backBtnW = 142.0f * scale;
        float backBtnH = 36.0f * scale;
        UIRenderer::drawRect(backBtnX, backBtnY, backBtnW, backBtnH, Color4(0.24f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
        UIRenderer::drawStringCentered("< MAIN MENU", backBtnX + backBtnW * 0.5f, backBtnY + 11.0f * scale, 11.5f * scale, Color4(1.0f, 0.85f, 0.85f));

        float coinPillX = backBtnX + backBtnW + 10.0f * scale;
        float coinPillW = 166.0f * scale;
        UIRenderer::drawRect(coinPillX, backBtnY, coinPillW, backBtnH, Color4(0.14f, 0.12f, 0.05f, 0.96f), true, Color4(1.0f, 0.85f, 0.25f));
        UIRenderer::drawStringCentered("COINS: " + formatCurrency(playerCoins), coinPillX + coinPillW * 0.5f, backBtnY + 11.0f * scale, 11.0f * scale, Color4(1.0f, 0.88f, 0.28f));

        // Center Act Title & Subtitle
        static const char* kActTitles[CAMPAIGN_ACTS] = {
            "ACT 1: MORTAL FRONTIER (1-1 TO 1-20)",
            "ACT 2: SHADOW REALM (2-1 TO 2-20)",
            "ACT 3: ABYSSAL GAUNTLET (3-1 TO 3-20)",
            "ACT 4: PAST OF THE ZOMBIE QUEEN XUAN YU (4-1 TO 4-20)",
            "ACT 5: VAMPIRE DOMINION (5-1 TO 5-20)",
            "ACT 6: BLOOD MOON CITADEL (6-1 TO 6-20)",
            "ACT 7: NOSFERATU CATACOMBS (7-1 TO 7-20)",
            "ACT 8: SCARLET NECROPOLIS (8-1 TO 8-20)",
            "ACT 9: ECLIPSE BLOOD THRONE (9-1 TO 9-20)",
            "ACT 10: IMMORTAL PROGENITOR HALLS (10-1 TO 10-20)",
            "ACT 11: ABYSSAL BLOOD SINGULARITY (11-1 TO 11-20)",
            "ACT 12: SUPREME VAMPIRE EMPEROR (12-1 TO 12-20)"
        };
        static const char* kActSubs[CAMPAIGN_ACTS] = {
            "HOLD ALDRIC'S CITADEL & CONQUER MINI-BOSSES GRAVE TITAN & ABYSSAL BUTCHER",
            "TWIN GATEHOUSE DEFENSE - VANQUISH DREAD REVENANT, BLIGHT BEHEMOTH & COLOSSUS",
            "CRUSH THE ASCENDED CALAMITY MINI-BOSSES TO UNLOCK THE EMPRESS'S SANCTUM",
            "20 SUB-STAGE CHRONICLES REVEALING THE TRAGIC PAST OF ZOMBIE QUEEN XUAN YU",
            "CRUSADE INTO THE CRIMSON NIGHT AGAINST THE VAMPIRE DOMINION & LORD VLADRIK",
            "PURSUE VLADRIK'S TRUE BLOODLINE ACROSS THE SHATTERED BLOOD MOON CITADEL",
            "DESCEND INTO ANCIENT VAMPIRE CRYPTS WHERE ELDER BLOOD DUKES SLUMBER",
            "STORM THE SCARLET NECROPOLIS GUARDED BY ARCH-VAMPIRES & REANIMATED TITANS",
            "SHATTER THE ECLIPSE BLOOD THRONE BEFORE THE ETERNAL NIGHT SWALLOWS EARTH",
            "BREACH THE IMMORTAL PROGENITOR HALLS WHERE THOUSAND-HP THRALLS MARCH",
            "SURVIVE THE ABYSSAL BLOOD SINGULARITY & DEFEAT THE PROGENITOR REGENTS",
            "FINAL ACT: SLAY SUPREME VAMPIRE EMPEROR VLADRIK (48,000,000 HP - 150X 5-20!)"
        };
        int actIdx = std::clamp(currentAct - 1, 0, CAMPAIGN_ACTS - 1);
        float titleCenterX = (float)screenW * 0.5f;
        const CampaignPartInfo& partInfo = GetCampaignPartInfo(currentPart);
        Color4 titleCol = showComingSoon ? Color4(0.68f, 0.74f, 0.86f)
                        : showPart1Playable ? Color4(0.38f, 0.96f, 0.90f)
                        : ((currentAct == 12) ? Color4(1.0f, 0.22f, 0.35f)
                        : ((currentAct >= 5) ? Color4(1.0f, 0.35f, 0.40f)
                        : ((currentAct == 4) ? Color4(1.0f, 0.82f, 0.25f) : Color4(0.96f, 0.77f, 0.24f))));
        std::string hdrMainTitle = (currentPart == 0)
            ? std::string(kActTitles[actIdx])
            : (std::string(partInfo.code) + " - ACT " + std::to_string(activeActNum) + ": " + std::string(partInfo.title));
        std::string hdrSubTitle = (currentPart == 0)
            ? std::string(kActSubs[actIdx])
            : (showPart1Playable ? std::string(partInfo.subtitle)
                                 : (std::string(partInfo.code) + " ACT " + std::to_string(activeActNum) + " CHAPTERS - COMING SOON..."));
        UIRenderer::drawStringCentered(hdrMainTitle, titleCenterX, 10.0f * scale, 16.5f * scale, titleCol);
        UIRenderer::drawStringCentered(hdrSubTitle, titleCenterX, 34.0f * scale, 9.5f * scale,
                                       showComingSoon ? Color4(0.96f, 0.78f, 0.34f) : Color4(0.72f, 0.83f, 0.94f));

        // Right Header Buttons
        float miniBtnW = 180.0f * scale;
        float miniBtnH = 36.0f * scale;
        float miniBtnX = (float)screenW - 395.0f * scale;
        float miniBtnY = 12.0f * scale;
        bool mgUnlocked = (maxUnlockedStage >= 35);
        UIRenderer::drawRect(miniBtnX, miniBtnY, miniBtnW, miniBtnH,
                             mgUnlocked ? Color4(0.15f, 0.40f, 0.22f, 0.95f) : Color4(0.24f, 0.14f, 0.15f, 0.95f),
                             true, mgUnlocked ? Color4(0.35f, 0.95f, 0.45f) : Color4(0.85f, 0.38f, 0.36f));
        UIRenderer::drawStringCentered(mgUnlocked ? "ROYAL MINIGAMES ->" : "MINIGAMES [2-15]",
                                       miniBtnX + miniBtnW * 0.5f, miniBtnY + 11.0f * scale, 10.5f * scale,
                                       mgUnlocked ? Color4(1.0f, 1.0f, 1.0f) : Color4(1.0f, 0.65f, 0.58f));

        float endlessBtnW = 175.0f * scale;
        float endlessBtnH = 36.0f * scale;
        float endlessBtnX = (float)screenW - 200.0f * scale;
        float endlessBtnY = 12.0f * scale;
        UIRenderer::drawRect(endlessBtnX, endlessBtnY, endlessBtnW, endlessBtnH, Color4(0.42f, 0.14f, 0.16f, 0.95f), true, Color4(1.0f, 0.35f, 0.35f));
        UIRenderer::drawStringCentered("ENDLESS SURVIVAL", endlessBtnX + endlessBtnW * 0.5f, endlessBtnY + 11.0f * scale, 11.5f * scale, Color4(1.0f, 0.90f, 0.4f));

        // --- 1B. LEFT VERTICAL STORY PARTS SIDEBAR ---
        UIRenderer::drawRect(L.partRailX, L.partRailY, L.partRailW, L.partRailH, Color4(0.06f, 0.08f, 0.12f, 0.98f), true, Color4(0.78f, 0.64f, 0.26f, 0.85f));
        UIRenderer::drawRect(L.partRailX + 1.0f, L.partRailY + 1.0f, L.partRailW - 2.0f, L.partHeaderH, Color4(0.11f, 0.14f, 0.21f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.45f));
        UIRenderer::drawStringCentered("STORY PARTS", L.partRailX + L.partRailW * 0.5f, L.partRailY + 7.5f * scale, 9.2f * scale, Color4(1.0f, 0.88f, 0.38f));

        {
            GLint scX = std::max(0, (GLint)std::floor(L.partViewX));
            GLint scY = std::max(0, (GLint)std::floor((float)screenH - (L.partViewY + L.partViewH)));
            GLsizei scW = std::max(1, (GLsizei)std::ceil(L.partViewW));
            GLsizei scH = std::max(1, (GLsizei)std::ceil(L.partViewH));
            glEnable(GL_SCISSOR_TEST);
            glScissor(scX, scY, scW, scH);

            float stride = L.partItemH + L.partItemGap;
            for (int p = 0; p < TOTAL_CAMPAIGN_PARTS; p++) {
                float py = L.partViewY + (float)p * stride - partScrollY;
                if (py + L.partItemH < L.partViewY - 1.0f || py > L.partViewY + L.partViewH + 1.0f) continue;

                bool activeP = (currentPart == p);
                bool hovP = (hoveredPart == p);
                const CampaignPartInfo& pi = GetCampaignPartInfo(p);
                bool ready = pi.implemented && (p == 0 || part1Unlocked);

                Color4 pBg = activeP
                    ? ((p == 1) ? Color4(0.11f, 0.40f, 0.39f, 0.98f) : (p >= 2 ? Color4(0.24f, 0.22f, 0.34f, 0.98f) : Color4(0.42f, 0.28f, 0.09f, 0.98f)))
                    : hovP
                        ? Color4(0.16f, 0.22f, 0.32f, 0.96f)
                        : (ready ? Color4(0.10f, 0.14f, 0.20f, 0.94f) : Color4(0.07f, 0.08f, 0.11f, 0.90f));
                Color4 pBdr = activeP
                    ? ((p == 1) ? Color4(0.42f, 1.0f, 0.88f) : Color4(1.0f, 0.88f, 0.32f))
                    : hovP
                        ? Color4(0.65f, 0.80f, 0.98f, 0.90f)
                        : (pi.implemented ? Color4(0.36f, 0.50f, 0.65f, 0.78f) : Color4(0.24f, 0.26f, 0.32f, 0.55f));
                UIRenderer::drawRect(L.partViewX, py, L.partCardW, L.partItemH, pBg, true, pBdr);

                if (activeP) {
                    Color4 accentCol = (p == 1) ? Color4(0.42f, 1.0f, 0.88f) : Color4(1.0f, 0.86f, 0.28f);
                    UIRenderer::drawRect(L.partViewX + 1.0f, py + 2.0f, 3.5f * scale, L.partItemH - 4.0f, accentCol);
                }

                std::string codeTxt = std::string(pi.code);
                std::string badgeTxt = (p == 0) ? "12 ACTS"
                                     : (p == 1) ? (part1Unlocked ? "ACT 1" : "LOCK")
                                                : "SOON";
                Color4 codeCol = activeP ? Color4(1.0f, 0.95f, 0.52f) : (ready ? Color4(0.88f, 0.94f, 1.0f) : Color4(0.60f, 0.64f, 0.72f));
                Color4 badgeCol = (p == 0) ? Color4(0.98f, 0.82f, 0.34f)
                                : (p == 1) ? (part1Unlocked ? Color4(0.42f, 1.0f, 0.82f) : Color4(1.0f, 0.52f, 0.45f))
                                           : Color4(0.54f, 0.58f, 0.68f);

                float textLeft = L.partViewX + 8.0f * scale;
                UIRenderer::drawString(codeTxt, textLeft, py + 5.0f * scale, 8.2f * scale, codeCol);
                float bw = UIRenderer::getStringWidth(badgeTxt, 7.2f * scale);
                UIRenderer::drawString(badgeTxt, L.partViewX + L.partCardW - bw - 6.0f * scale, py + 6.0f * scale, 7.2f * scale, badgeCol);

                std::string subLine = fitTextToWidth(getPartShortTitle(p), L.partCardW - 14.0f * scale, 7.5f * scale);
                Color4 subCol = activeP ? Color4(0.98f, 0.98f, 1.0f) : (ready ? Color4(0.70f, 0.80f, 0.92f) : Color4(0.48f, 0.52f, 0.60f));
                UIRenderer::drawString(subLine, textLeft, py + 22.0f * scale, 7.5f * scale, subCol);
            }
            glDisable(GL_SCISSOR_TEST);

            if (L.partMaxScrollY > 0.5f) {
                float sbX = L.partViewX + L.partCardW + 2.5f * scale;
                float sbW = 4.0f * scale;
                UIRenderer::drawRect(sbX, L.partViewY, sbW, L.partViewH, Color4(0.04f, 0.05f, 0.08f, 0.9f));
                float thumbH = std::max(24.0f * scale, L.partViewH * (L.partViewH / std::max(1.0f, L.partContentH)));
                float tY = (partScrollY / L.partMaxScrollY) * (L.partViewH - thumbH);
                UIRenderer::drawRect(sbX, L.partViewY + tY, sbW, thumbH, Color4(0.92f, 0.75f, 0.28f, 0.88f));
            }
        }

        // --- 2. MAP CANVAS ---
        float mapX = L.mapX;
        float mapY = L.mapY;
        float mapW = L.mapW;
        float mapH = L.mapH;

        bool inSubMapView = (currentPart == 0 && showSubStageMode && (currentAct == 6 || currentAct == 7));
        int previewStageNum = (currentPart == 1)
            ? (TOTAL_CAMPAIGN_STAGES + 1 + std::clamp(selectedPart1Stage, 0, PART1_STAGE_COUNT - 1))
            : (inSubMapView ? GetSubStageHostStageNum(std::clamp(selectedSubStageIdx, 0, 19))
                            : (selectedStage + 1));
        StageEnvironmentProfile selEnv = GetStageEnvironmentProfile(
            previewStageNum, false, 1, inSubMapView, inSubMapView ? std::clamp(selectedSubStageIdx, 0, 19) : -1
        );
        WeatherCombatMods selMods = GetWeatherCombatMods(selEnv.weather);

        Color4 borderCol = (currentPart == 0 && currentAct >= 5) ? selEnv.hudFrameColor
                         : showPart1Playable ? Color4(0.36f, 0.92f, 0.88f, 0.95f)
                                             : Color4(selEnv.hudFrameColor.r, selEnv.hudFrameColor.g, selEnv.hudFrameColor.b, 0.95f);
        UIRenderer::drawRect(mapX, mapY, mapW, mapH, Color4(0.12f, 0.11f, 0.09f, 0.98f), true, borderCol);
        Color4 innerCanvasCol(
            std::clamp(selEnv.groundPrimary.r * 0.42f + 0.04f, 0.04f, 0.24f),
            std::clamp(selEnv.groundPrimary.g * 0.42f + 0.04f, 0.04f, 0.24f),
            std::clamp(selEnv.groundPrimary.b * 0.42f + 0.06f, 0.05f, 0.26f),
            0.98f
        );
        UIRenderer::drawRect(mapX + 6.0f * scale, mapY + 6.0f * scale, mapW - 12.0f * scale, mapH - 12.0f * scale, innerCanvasCol, true, Color4(selMods.badgeColor.r, selMods.badgeColor.g, selMods.badgeColor.b, 0.65f));

        // Stylized Per-Stage Cartography
        drawMapCartography(mapX + 8.0f * scale, mapY + 50.0f * scale, mapW - 16.0f * scale, mapH - 84.0f * scale, scale, &selEnv);

        // --- 2A. HORIZONTALLY SCROLLABLE ACT NAVIGATION BAR (SINGLE ROW) ---
        float actScrollX = actScrollXByPart[curP];
        float leftArrowX = L.actBarX;
        float rightArrowX = L.actBarX + L.actBarW - L.actArrowW;
        bool canScrollLeft = (actScrollX > 1.0f);
        bool canScrollRight = (actScrollX < L.actMaxScrollX - 1.0f);

        auto drawActArrowBtn = [&](float bx, const char* lbl, bool enabled, bool hovered) {
            Color4 bg = !enabled ? Color4(0.07f, 0.08f, 0.11f, 0.72f)
                      : hovered  ? Color4(0.26f, 0.32f, 0.44f, 0.98f)
                                 : Color4(0.11f, 0.15f, 0.22f, 0.94f);
            Color4 bd = !enabled ? Color4(0.24f, 0.27f, 0.34f, 0.50f)
                      : hovered  ? Color4(1.0f, 0.88f, 0.34f, 0.98f)
                                 : Color4(0.44f, 0.56f, 0.72f, 0.85f);
            Color4 tx = !enabled ? Color4(0.36f, 0.40f, 0.48f, 0.7f)
                      : hovered  ? Color4(1.0f, 0.94f, 0.48f)
                                 : Color4(0.88f, 0.94f, 1.0f);
            UIRenderer::drawRect(bx, L.actBarY, L.actArrowW, L.actBarH, bg, true, bd);
            UIRenderer::drawStringCentered(lbl, bx + L.actArrowW * 0.5f, L.actBarY + 7.5f * scale, 10.5f * scale, tx);
        };
        drawActArrowBtn(leftArrowX, "<", canScrollLeft, hoveredActArrow == -1);
        drawActArrowBtn(rightArrowX, ">", canScrollRight, hoveredActArrow == 1);

        {
            GLint scX = std::max(0, (GLint)std::floor(L.actViewX));
            GLint scY = std::max(0, (GLint)std::floor((float)screenH - (L.actViewY + L.actViewH)));
            GLsizei scW = std::max(1, (GLsizei)std::ceil(L.actViewW));
            GLsizei scH = std::max(1, (GLsizei)std::ceil(L.actViewH));
            glEnable(GL_SCISSOR_TEST);
            glScissor(scX, scY, scW, scH);

            float stride = L.actTabW + L.actTabGap;
            for (int a = 1; a <= CAMPAIGN_ACTS; a++) {
                float tx = L.actViewX + (float)(a - 1) * stride - actScrollX;
                if (tx + L.actTabW < L.actViewX - 1.0f || tx > L.actViewX + L.actViewW + 1.0f) continue;

                bool unlocked = (curP == 0) ? (maxUnlockedStage >= (a - 1) * STAGES_PER_ACT)
                              : (curP == 1 && a == 1) ? part1Unlocked
                                                      : false;
                bool active = (activeActNum == a);
                bool hovA = (hoveredAct == a);
                bool isSoonAct = (curP >= 2) || (curP == 1 && a >= 2);

                Color4 tBg = active
                    ? ((curP == 0 && a >= 5) ? Color4(0.54f, 0.10f, 0.18f, 0.98f)
                       : (curP == 1 && a == 1) ? Color4(0.10f, 0.42f, 0.40f, 0.98f)
                       : isSoonAct ? Color4(0.24f, 0.22f, 0.34f, 0.98f)
                                   : Color4(0.24f, 0.30f, 0.42f, 0.98f))
                    : hovA
                        ? Color4(0.18f, 0.24f, 0.35f, 0.96f)
                        : (unlocked ? Color4(0.10f, 0.13f, 0.18f, 0.92f) : Color4(0.06f, 0.07f, 0.09f, 0.88f));
                Color4 tBdr = active
                    ? ((curP == 1 && a == 1) ? Color4(0.42f, 1.0f, 0.88f, 1.0f) : Color4(0.96f, 0.77f, 0.24f, 1.0f))
                    : hovA
                        ? Color4(0.72f, 0.84f, 1.0f, 0.92f)
                        : (unlocked ? Color4(0.42f, 0.50f, 0.65f, 0.82f) : Color4(0.25f, 0.25f, 0.28f, 0.55f));

                UIRenderer::drawRect(tx, L.actViewY, L.actTabW, L.actViewH, tBg, true, tBdr);
                if (active) {
                    Color4 barCol = (curP == 1 && a == 1) ? Color4(0.42f, 1.0f, 0.88f) : Color4(1.0f, 0.84f, 0.28f);
                    UIRenderer::drawRect(tx + 2.0f, L.actViewY + L.actViewH - 2.5f * scale, L.actTabW - 4.0f, 2.5f * scale, barCol);
                }

                std::string tLbl = fitTextToWidth(getActTabLabel(curP, a, unlocked), L.actTabW - 10.0f * scale, 8.4f * scale);
                Color4 tTxt = active
                    ? ((curP == 1 && a == 1) ? Color4(0.78f, 1.0f, 0.95f) : Color4(1.0f, 0.92f, 0.42f))
                    : (unlocked ? Color4(0.86f, 0.91f, 0.98f) : Color4(0.50f, 0.53f, 0.60f));
                UIRenderer::drawStringCentered(tLbl, tx + L.actTabW * 0.5f, L.actViewY + 8.0f * scale, 8.4f * scale, tTxt);
            }
            glDisable(GL_SCISSOR_TEST);
        }

        // Slim Horizontal Scrollbar Track & Thumb beneath Act Bar
        if (L.actMaxScrollX > 0.5f) {
            UIRenderer::drawRect(L.actTrackX, L.actTrackY, L.actTrackW, L.actTrackH, Color4(0.05f, 0.07f, 0.10f, 0.92f), true, Color4(0.28f, 0.35f, 0.48f, 0.65f));
            float thumbW = std::max(28.0f * scale, L.actTrackW * (L.actViewW / std::max(1.0f, L.actContentW)));
            float usableW = std::max(1.0f, L.actTrackW - thumbW);
            float thumbX = L.actTrackX + (actScrollX / L.actMaxScrollX) * usableW;
            Color4 thumbCol = (isDraggingActThumb || isDraggingActBar) ? Color4(1.0f, 0.90f, 0.38f, 0.98f) : Color4(0.72f, 0.64f, 0.30f, 0.88f);
            UIRenderer::drawRect(thumbX, L.actTrackY + 1.0f, thumbW, std::max(2.0f, L.actTrackH - 2.0f), thumbCol);
        }

        // Act 6 & Act 7: Main Campaign vs 20 Wu Village Sub-Stages Switcher, or Part 1 Info Bar
        if (currentPart == 0 && (currentAct == 6 || currentAct == 7)) {
            float pillGap = 8.0f * scale;
            float pillW = (L.subBarW - pillGap) * 0.5f;
            int subClearedCount = 0;
            for (int sb = 0; sb < 20; sb++) if ((subStageClearedMask & (1u << sb)) != 0) subClearedCount++;

            UIRenderer::drawRect(L.subBarX, L.subBarY, pillW, L.subBarH,
                !showSubStageMode ? Color4(0.28f, 0.34f, 0.46f, 0.96f) : Color4(0.10f, 0.13f, 0.18f, 0.88f),
                true, !showSubStageMode ? Color4(0.96f, 0.77f, 0.24f) : Color4(0.35f, 0.40f, 0.50f));
            UIRenderer::drawStringCentered("MAIN STAGES (ACT " + std::to_string(currentAct) + ": 20 STAGES)",
                L.subBarX + pillW * 0.5f, L.subBarY + 4.5f * scale, 8.2f * scale,
                !showSubStageMode ? Color4(1.0f, 0.92f, 0.42f) : Color4(0.75f, 0.80f, 0.88f));

            UIRenderer::drawRect(L.subBarX + pillW + pillGap, L.subBarY, pillW, L.subBarH,
                showSubStageMode ? Color4(0.16f, 0.42f, 0.34f, 0.98f) : Color4(0.10f, 0.16f, 0.18f, 0.90f),
                true, showSubStageMode ? Color4(0.42f, 1.0f, 0.72f) : Color4(0.30f, 0.65f, 0.52f));
            UIRenderer::drawStringCentered("SUB-STAGES 6-1S..7-19S (" + std::to_string(subClearedCount) + "/20: MAIDENS + VILLAGE COINS)",
                L.subBarX + pillW * 1.5f + pillGap, L.subBarY + 4.5f * scale, 7.8f * scale,
                showSubStageMode ? Color4(0.45f, 1.0f, 0.75f) : Color4(0.55f, 0.90f, 0.78f));
        } else if (showPart1Playable) {
            UIRenderer::drawRect(L.subBarX, L.subBarY, L.subBarW, L.subBarH, Color4(0.08f, 0.20f, 0.24f, 0.94f), true, Color4(0.36f, 0.92f, 0.88f, 0.85f));
            std::string p1Bar = part1Unlocked
                ? "PART 1 ACT 1: STORY CHAPTERS & 3RD-PERSON HERO COMBAT | SCROLL/DRAG ACTS ABOVE"
                : "PART 1 UNLOCKS AFTER CLEARING PART 0 STAGE 12-20! PREVIEW STORY & 3RD-PERSON NODES BELOW";
            UIRenderer::drawStringCentered(fitTextToWidth(p1Bar, L.subBarW - 14.0f * scale, 8.4f * scale),
                                           L.subBarX + L.subBarW * 0.5f, L.subBarY + 4.5f * scale, 8.4f * scale,
                                           part1Unlocked ? Color4(0.55f, 1.0f, 0.90f) : Color4(1.0f, 0.80f, 0.42f));
        }

        // Bottom Minigames / Coming Soon Banner
        float bannerX = mapX + 16.0f * scale;
        float bannerY = mapY + mapH - 34.0f * scale;
        float bannerW = mapW - 32.0f * scale;
        float bannerH = 26.0f * scale;
        if (currentPart == 0) {
            UIRenderer::drawRect(bannerX, bannerY, bannerW, bannerH,
                                 mgUnlocked ? Color4(0.12f, 0.26f, 0.18f, 0.95f) : Color4(0.22f, 0.13f, 0.14f, 0.95f),
                                 true, mgUnlocked ? Color4(0.35f, 0.85f, 0.45f) : Color4(0.85f, 0.40f, 0.35f));
            std::string mgMsg = mgUnlocked
                ? "[SPECIAL CHALLENGES] ROYAL MINIGAMES: ROLLING POWDER KEGS & DRILLS -> CLICK TO PLAY"
                : "[LOCKED UNTIL STAGE 2-15] CLEAR STAGE 2-15 IN CAMPAIGN TO UNLOCK ROYAL MINIGAMES";
            UIRenderer::drawString(fitTextToWidth(mgMsg, bannerW - 32.0f * scale, 10.2f * scale),
                                   bannerX + 16.0f * scale, bannerY + 6.0f * scale, 10.2f * scale,
                                   mgUnlocked ? Color4(0.4f, 1.0f, 0.5f) : Color4(1.0f, 0.65f, 0.52f));
        } else {
            UIRenderer::drawRect(bannerX, bannerY, bannerW, bannerH,
                                 Color4(0.10f, 0.14f, 0.22f, 0.95f), true, Color4(0.42f, 0.62f, 0.86f, 0.85f));
            UIRenderer::drawStringCentered("12-PART CHRONICLES (PART 0 TO PART 11) | SCROLL OR DRAG ACT TABS ABOVE",
                                           bannerX + bannerW * 0.5f, bannerY + 7.0f * scale, 9.2f * scale, Color4(0.98f, 0.84f, 0.36f));
        }

        if (showComingSoon) {
            float boxW = std::min(540.0f * scale, mapW - 50.0f * scale);
            float boxH = 240.0f * scale;
            float bx = mapX + (mapW - boxW) * 0.5f;
            float by = mapY + (mapH - boxH) * 0.5f;
            UIRenderer::drawRect(bx, by, boxW, boxH, Color4(0.06f, 0.08f, 0.13f, 0.96f), true, Color4(0.96f, 0.78f, 0.28f, 0.90f));
            UIRenderer::drawRect(bx + 8.0f * scale, by + 8.0f * scale, boxW - 16.0f * scale, boxH - 16.0f * scale, Color4(0, 0, 0, 0), true, Color4(0.40f, 0.55f, 0.82f, 0.45f));
            UIRenderer::drawStringCentered(std::string(partInfo.code) + " - ACT " + std::to_string(activeActNum) + ": " + std::string(partInfo.title),
                                           bx + boxW * 0.5f, by + 42.0f * scale, 13.5f * scale, Color4(0.65f, 0.85f, 1.0f));
            UIRenderer::drawStringCentered("COMING SOON...", bx + boxW * 0.5f, by + 98.0f * scale, 26.0f * scale, Color4(1.0f, 0.86f, 0.28f));
            UIRenderer::drawStringCentered("NEW STORY CHAPTERS & 3RD-PERSON HERO COMBAT MISSIONS",
                                           bx + boxW * 0.5f, by + 162.0f * scale, 10.0f * scale, Color4(0.75f, 0.82f, 0.92f));
            UIRenderer::drawStringCentered("IN ACTIVE DEVELOPMENT FOR FUTURE UPDATES",
                                           bx + boxW * 0.5f, by + 184.0f * scale, 9.2f * scale, Color4(0.55f, 0.65f, 0.78f));
        } else if (showPart1Playable) {
            for (int k = 0; k < PART1_STAGE_COUNT - 1; k++) {
                auto [nx0, ny0] = getPart1NodeNormPos(k);
                auto [nx1, ny1] = getPart1NodeNormPos(k + 1);
                bool nextOpen = isPart1NodeUnlocked(k + 1);
                glColor4f(nextOpen ? 0.36f : 0.26f, nextOpen ? 0.94f : 0.30f, nextOpen ? 0.86f : 0.36f, 0.80f);
                glLineWidth(2.6f * scale);
                glBegin(GL_LINES);
                glVertex2f(mapX + nx0 * mapW, mapY + ny0 * mapH);
                glVertex2f(mapX + nx1 * mapW, mapY + ny1 * mapH);
                glEnd();
            }
            for (int k = 0; k < PART1_STAGE_COUNT; k++) {
                const Part1StageSpec& psp = GetPart1StageSpec(k);
                auto [fnx, fny] = getPart1NodeNormPos(k);
                float nx = mapX + fnx * mapW;
                float ny = mapY + fny * mapH;
                bool unlockedP1 = isPart1NodeUnlocked(k);
                bool clearedP1 = ((part1ClearedMask & (1u << k)) != 0u);
                bool isSel = (selectedPart1Stage == k);
                bool isHov = (hoveredNode == k);
                bool isStory = (psp.kind == CampaignNodeKind::StoryNode);
                float baseR = (isSel ? 21.0f : 17.5f) * scale;
                if (isHov && !isSel) baseR += 2.0f * scale;

                Color4 nBg = !unlockedP1 ? Color4(0.10f, 0.12f, 0.15f, 0.94f)
                           : isSel       ? (isStory ? Color4(0.32f, 0.92f, 0.90f, 0.98f) : Color4(0.98f, 0.72f, 0.24f, 0.98f))
                           : clearedP1   ? Color4(0.15f, 0.44f, 0.34f, 0.96f)
                                         : (isStory ? Color4(0.14f, 0.32f, 0.44f, 0.96f) : Color4(0.40f, 0.18f, 0.22f, 0.96f));
                Color4 nBd = isSel       ? Color4(1, 1, 1, 1)
                           : clearedP1   ? Color4(0.42f, 1.0f, 0.65f, 0.96f)
                           : isStory     ? Color4(0.40f, 0.92f, 1.0f, 0.95f)
                                         : (psp.isBoss ? Color4(1.0f, 0.38f, 0.32f, 0.98f) : Color4(0.96f, 0.78f, 0.28f, 0.95f));
                UIRenderer::drawRect(nx - baseR, ny - baseR, baseR * 2, baseR * 2, nBg, true, nBd);
                UIRenderer::drawStringCentered(psp.code, nx, ny - 6.0f * scale, 10.5f * scale,
                                               isSel ? Color4(0.06f, 0.08f, 0.10f) : Color4(0.98f, 0.96f, 0.88f));

                std::string kindTag = isStory ? "STORY" : (psp.isBoss ? "BOSS 3P" : "3RD-PERSON");
                UIRenderer::drawStringCentered(kindTag, nx, ny - baseR - 13.0f * scale, 7.6f * scale,
                                               isStory ? Color4(0.45f, 0.95f, 1.0f) : Color4(1.0f, 0.72f, 0.32f));

                float banW = std::min(122.0f * scale, mapW * 0.168f), banH = 26.0f * scale;
                float banX = nx - banW * 0.5f, banY = ny + baseR + 5.0f * scale;
                UIRenderer::drawRect(banX, banY, banW, banH, Color4(0.07f, 0.10f, 0.16f, 0.95f), true, nBd);
                std::string bLbl = unlockedP1 ? fitTextToWidth(psp.name, banW - 8.0f * scale, 7.4f * scale) : "[LOCKED]";
                UIRenderer::drawStringCentered(bLbl, nx, banY + 7.5f * scale, 7.4f * scale,
                                               clearedP1 ? Color4(0.45f, 1.0f, 0.65f) : (unlockedP1 ? Color4(0.92f, 0.96f, 1.0f) : Color4(0.65f, 0.40f, 0.40f)));
            }
        } else if (showSubStageMode && (currentAct == 6 || currentAct == 7)) {
            int baseSub = (currentAct == 6) ? 0 : 10;
            // Serpentine connecting trail between 10 sub-stages
            for (int k = 0; k < 9; k++) {
                auto [nx0, ny0] = getSubStageNodeNormPos(k);
                auto [nx1, ny1] = getSubStageNodeNormPos(k + 1);
                bool nextOpen = isSubStageUnlocked(baseSub + k + 1);
                glColor4f(nextOpen ? 0.35f : 0.25f, nextOpen ? 0.95f : 0.28f, nextOpen ? 0.68f : 0.34f, 0.75f);
                glLineWidth(2.4f * scale);
                glBegin(GL_LINES);
                glVertex2f(mapX + nx0 * mapW, mapY + ny0 * mapH);
                glVertex2f(mapX + nx1 * mapW, mapY + ny1 * mapH);
                glEnd();
            }
            for (int k = 0; k < 10; k++) {
                int sIdx = baseSub + k;
                auto [fnx, fny] = getSubStageNodeNormPos(k);
                float nx = mapX + fnx * mapW;
                float ny = mapY + fny * mapH;
                bool unlockedSub = isSubStageUnlocked(sIdx);
                bool clearedSub = ((subStageClearedMask & (1u << sIdx)) != 0);
                bool isSel = (selectedSubStageIdx == sIdx);
                bool isHov = (hoveredNode == sIdx);
                float baseR = (isSel ? 20.0f : 16.5f) * scale;
                if (isHov && !isSel) baseR += 2.0f * scale;

                Color4 nBg = !unlockedSub ? Color4(0.10f, 0.12f, 0.15f, 0.94f)
                           : isSel        ? Color4(0.32f, 0.94f, 0.66f, 0.98f)
                           : clearedSub   ? Color4(0.16f, 0.42f, 0.30f, 0.96f)
                                          : Color4(0.24f, 0.28f, 0.44f, 0.96f);
                Color4 nBd = isSel        ? Color4(1, 1, 1, 1)
                           : clearedSub   ? Color4(0.45f, 1.0f, 0.65f, 0.95f)
                           : unlockedSub  ? Color4(0.96f, 0.80f, 0.28f, 0.95f)
                                          : Color4(0.32f, 0.34f, 0.40f, 0.65f);
                UIRenderer::drawRect(nx - baseR, ny - baseR, baseR * 2, baseR * 2, nBg, true, nBd);
                UIRenderer::drawStringCentered(getSubStageCode(sIdx), nx, ny - 6.0f * scale, 10.0f * scale,
                                               isSel ? Color4(0.06f, 0.10f, 0.08f) : Color4(0.95f, 0.98f, 0.85f));

                UnitType mType = static_cast<UnitType>(static_cast<int>(UnitType::SubMaiden01) + sIdx);
                const ExtraTroopSpec* mSpec = GetExtraTroopSpec(mType);
                float banW = std::min(104.0f * scale, mapW * 0.165f), banH = 22.0f * scale;
                float banX = nx - banW * 0.5f, banY = ny + baseR + 5.0f * scale;
                UIRenderer::drawRect(banX, banY, banW, banH, Color4(0.07f, 0.11f, 0.15f, 0.94f), true, nBd);
                std::string lbl = clearedSub ? (mSpec ? std::string(mSpec->cardName) : "CLEARED")
                                             : (unlockedSub ? (mSpec ? std::string(mSpec->cardName) : "OPEN") : "[LOCKED]");
                UIRenderer::drawStringCentered(fitTextToWidth(lbl, banW - 6.0f * scale, 7.5f * scale), nx, banY + 6.5f * scale, 7.5f * scale,
                                               clearedSub ? Color4(0.45f, 1.0f, 0.65f) : (unlockedSub ? Color4(1.0f, 0.90f, 0.42f) : Color4(0.65f, 0.40f, 0.40f)));
            }
        } else {
        const auto& activeNodes = getActiveNodes();

        // --- 3. SERPENTINE WAR-MARCH CONNECTING ROADS ---
        for (size_t i = 0; i + 1 < activeNodes.size(); i++) {
            float x0 = mapX + activeNodes[i].normX * mapW;
            float y0 = mapY + activeNodes[i].normY * mapH;
            float x1 = mapX + activeNodes[i + 1].normX * mapW;
            float y1 = mapY + activeNodes[i + 1].normY * mapH;
            bool isPathUnlocked = (activeNodes[i + 1].stageIndex <= maxUnlockedStage);

            int segments = 12;
            for (int s = 0; s < segments; s++) {
                float t0 = (float)s / (float)segments;
                float t1 = (float)(s + 0.65f) / (float)segments;
                float px0 = x0 + (x1 - x0) * t0;
                float py0 = y0 + (y1 - y0) * t0;
                float px1 = x0 + (x1 - x0) * t1;
                float py1 = y0 + (y1 - y0) * t1;

                if (isPathUnlocked) {
                    float dashWave = std::sin(animTimer * 4.5f - (float)s * 0.5f);
                    Color4 dashCol = (dashWave > 0.0f) ? Color4(0.98f, 0.82f, 0.28f, 0.95f) : Color4(0.68f, 0.52f, 0.22f, 0.65f);
                    glColor4f(dashCol.r, dashCol.g, dashCol.b, dashCol.a);
                    glLineWidth(2.8f * scale);
                } else {
                    glColor4f(0.28f, 0.30f, 0.35f, 0.45f);
                    glLineWidth(1.6f * scale);
                }
                glBegin(GL_LINES);
                glVertex2f(px0, py0);
                glVertex2f(px1, py1);
                glEnd();
            }
        }

        // --- 4. 20 STAGE LOCATION NODES ---
        for (size_t i = 0; i < activeNodes.size(); i++) {
            const auto& node = activeNodes[i];
            float nx = mapX + node.normX * mapW;
            float ny = mapY + node.normY * mapH;
            bool isUnlocked = (node.stageIndex <= maxUnlockedStage);
            bool isFrontier = (node.stageIndex == maxUnlockedStage);
            bool isSelected = (selectedStage == node.stageIndex);
            bool isHovered = (hoveredNode == (int)i);

            float baseR = (isSelected ? 19.0f : (node.isBossMilestone ? 17.5f : 15.0f)) * scale;
            if (isHovered && !isSelected) baseR += 2.5f * scale;

            if (isFrontier && isUnlocked) {
                float beaconPulse = 1.0f + 0.22f * std::sin(animTimer * 5.0f);
                float beaconR = baseR * 1.50f * beaconPulse;
                UIRenderer::drawRect(nx - beaconR, ny - beaconR, beaconR * 2, beaconR * 2, Color4(0.96f, 0.85f, 0.24f, 0.22f), true, Color4(1.0f, 0.92f, 0.35f, 0.85f));
            }

            if (isSelected) {
                float pulse = 1.0f + 0.16f * std::sin(animTimer * 5.0f);
                float haloR = baseR * 1.48f * pulse;
                UIRenderer::drawRect(nx - haloR, ny - haloR, haloR * 2, haloR * 2, Color4(0.96f, 0.77f, 0.24f, 0.28f), true, Color4(0.96f, 0.77f, 0.24f, 0.95f));
            }

            Color4 nodeBg;
            Color4 nodeBorder;
            if (isUnlocked) {
                if (isSelected) {
                    nodeBg = Color4(0.96f, 0.77f, 0.24f, 0.98f);
                    nodeBorder = Color4(1.0f, 1.0f, 1.0f, 1.0f);
                } else if (node.isBossMilestone) {
                    nodeBg = isHovered ? Color4(0.65f, 0.18f, 0.24f, 0.98f) : Color4(0.45f, 0.11f, 0.16f, 0.98f);
                    nodeBorder = Color4(1.0f, 0.42f, 0.25f, 0.98f);
                } else if (isHovered) {
                    nodeBg = Color4(0.35f, 0.45f, 0.60f, 0.98f);
                    nodeBorder = Color4(1.0f, 0.92f, 0.45f, 0.95f);
                } else {
                    nodeBg = Color4(0.18f, 0.24f, 0.36f, 0.98f);
                    nodeBorder = Color4(0.90f, 0.76f, 0.28f, 0.95f);
                }
            } else {
                nodeBg = Color4(0.10f, 0.12f, 0.15f, 0.95f);
                nodeBorder = node.isBossMilestone ? Color4(0.48f, 0.22f, 0.25f, 0.8f) : Color4(0.28f, 0.32f, 0.38f, 0.65f);
            }
            UIRenderer::drawRect(nx - baseR, ny - baseR, baseR * 2, baseR * 2, nodeBg, true, nodeBorder);

            std::string stageNumStr = std::to_string(currentAct) + "-" + std::to_string((int)i + 1);
            if (isUnlocked) {
                Color4 textCol = isSelected ? Color4(0.1f, 0.1f, 0.1f, 1.0f) : Color4(1.0f, 0.92f, 0.45f, 1.0f);
                UIRenderer::drawStringCentered(stageNumStr, nx, ny - 6.0f * scale, 10.5f * scale, textCol);
            } else {
                UIRenderer::drawStringCentered(stageNumStr, nx, ny - 6.0f * scale, 9.5f * scale, Color4(0.50f, 0.52f, 0.58f, 0.85f));
            }
            if (stageMasteryMasks) {
                int mMask = stageMasteryMasks[node.stageIndex];
                static const Color4 kNodePipCols[4] = {
                    Color4(1.0f, 0.62f, 0.15f), Color4(0.35f, 0.92f, 1.0f),
                    Color4(0.98f, 0.28f, 0.34f), Color4(0.86f, 0.34f, 1.0f)
                };
                for (int b = 0; b < 4; b++) {
                    float px = nx - 11.0f * scale + (float)b * 6.0f * scale;
                    float py = ny - baseR + 2.5f * scale;
                    Color4 pc = ((mMask & (1 << b)) != 0) ? kNodePipCols[b] : Color4(0.18f, 0.20f, 0.25f, 0.7f);
                    UIRenderer::drawRect(px, py, 4.2f * scale, 3.8f * scale, pc);
                }
            }

            // Compact Stage Label Banner Below Node
            float nodeBannerW = std::min(126.0f * scale, mapW * 0.180f);
            float nodeBannerH = 27.0f * scale;
            float nodeBannerX = nx - nodeBannerW * 0.5f;
            float nodeBannerY = ny + baseR + 5.0f * scale;

            Color4 banBg = isSelected ? Color4(0.10f, 0.15f, 0.24f, 0.98f)
                         : (isUnlocked ? Color4(0.08f, 0.11f, 0.16f, 0.92f) : Color4(0.06f, 0.08f, 0.10f, 0.85f));
            Color4 banBorder = isSelected ? Color4(0.96f, 0.77f, 0.24f, 1.0f)
                             : (node.isBossMilestone ? Color4(0.88f, 0.32f, 0.28f, 0.85f)
                             : (isUnlocked ? Color4(0.50f, 0.58f, 0.70f, 0.75f) : Color4(0.25f, 0.28f, 0.34f, 0.5f)));
            UIRenderer::drawRect(nodeBannerX, nodeBannerY, nodeBannerW, nodeBannerH, banBg, true, banBorder);

            if (isUnlocked) {
                Color4 nCol = node.isBossMilestone ? Color4(1.0f, 0.72f, 0.32f) : Color4(0.88f, 0.92f, 0.98f);
                UIRenderer::drawStringCentered(fitTextToWidth(node.name, nodeBannerW - 8.0f * scale, 8.0f * scale), nx, nodeBannerY + 7.5f * scale, 8.0f * scale, nCol);
            } else {
                std::string lockLbl = node.isBossMilestone ? "[BOSS LOCKED]" : "[LOCKED]";
                UIRenderer::drawStringCentered(fitTextToWidth(lockLbl, nodeBannerW - 8.0f * scale, 8.0f * scale), nx, nodeBannerY + 7.5f * scale, 8.0f * scale, Color4(0.68f, 0.36f, 0.36f));
            }
        }
        } // end main vs sub-stage node render

        // --- 5. RIGHT STAGE INTEL DOSSIER PANEL ---
        float panelW = L.panelW;
        float panelX = L.panelX;
        float panelY = L.panelY;
        float panelH = L.panelH;

        UIRenderer::drawRect(panelX, panelY, panelW, panelH, Color4(0.07f, 0.09f, 0.13f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.9f));
        UIRenderer::drawRect(panelX + 4.0f * scale, panelY + 4.0f * scale, panelW - 8.0f * scale, panelH - 8.0f * scale, Color4(0, 0, 0, 0), true, Color4(0.96f, 0.77f, 0.24f, 0.3f));

        const auto& cur = getSelectedNode();
        bool inPart1 = showPart1Playable;
        bool inComingSoon = showComingSoon;
        bool inSubView = (currentPart == 0 && showSubStageMode && (currentAct == 6 || currentAct == 7));
        int sIdx = std::clamp(selectedSubStageIdx, 0, 19);
        UnitType subMaidenType = static_cast<UnitType>(static_cast<int>(UnitType::SubMaiden01) + sIdx);
        const ExtraTroopSpec* subMaidenSpec = GetExtraTroopSpec(subMaidenType);
        bool subCleared = ((subStageClearedMask & (1u << sIdx)) != 0);
        const Part1StageSpec& p1Spec = GetPart1StageSpec(selectedPart1Stage);
        bool p1IsStory = (p1Spec.kind == CampaignNodeKind::StoryNode);
        bool isSelectedUnlocked = inComingSoon ? false
                                : inPart1      ? isPart1NodeUnlocked(selectedPart1Stage)
                                : inSubView    ? isSubStageUnlocked(sIdx)
                                               : (selectedStage <= maxUnlockedStage);
        const DifficultyConfig& dc = GetDifficultyConfig(selectedDifficulty);

        std::string hdrCode = inComingSoon ? (std::string(partInfo.code) + " ACT " + std::to_string(activeActNum) + " PREVIEW")
                            : inPart1      ? (std::string("PART 1 ") + (p1IsStory ? "STORY: " : (p1Spec.isBattlefieldStage ? "BATTLEFIELD: " : "OPEN-WORLD: ")) + p1Spec.code)
                            : inSubView    ? ("SUB-STAGE " + getSubStageCode(sIdx))
                                           : ("MISSION INTEL: " + cur.code);
        std::string hdrName = inComingSoon ? std::string(partInfo.title)
                            : inPart1      ? std::string(p1Spec.name)
                            : inSubView    ? (subMaidenSpec ? std::string(subMaidenSpec->unitName) : "Wu Village Sub-Stage")
                                           : cur.name;
        std::string locStr  = inComingSoon ? "Uncharted Realm (Coming Soon)"
                            : inPart1      ? std::string(p1Spec.location)
                            : inSubView    ? ("Wu Village Frontier (" + getSubStageCode(sIdx) + ")")
                                           : cur.subtitle;
        std::string brfStr  = inComingSoon ? "This chapter of the 12-Part Saga is currently in development. Clear Part 0 (12-20) and Part 1 Act 1 while awaiting upcoming releases!"
                            : inPart1      ? std::string(p1Spec.briefing)
                            : inSubView    ? ("Defend Wu Village lanes against cursed Jiangshi & Blood Raiders to recruit " + hdrName + " and earn Wu Village Silver Coins!")
                                           : cur.briefing;
        std::string intStr  = inComingSoon ? "COMING SOON..."
                            : inPart1      ? std::string(p1Spec.enemyIntel)
                            : inSubView    ? "Jiangshi Thralls, Blood Mages & Sub-Stage Warlord (Repeatable Village Coins!)"
                                           : cur.enemyIntel;
        std::string unlStr  = inComingSoon ? "COMING SOON..."
                            : inPart1      ? ("+" + std::to_string(p1Spec.stoneReward) + " ASTRAL STONES + " + formatCurrency(p1Spec.coinReward) + " COINS")
                            : inSubView    ? (subCleared ? "MAIDEN OWNED + REPEATABLE VILLAGE COIN HARVEST!" : ("UNLOCKS SUPPORT/ECO MAIDEN: " + hdrName))
                                           : cur.unlockUnit;
        int rawStipend = inComingSoon ? 0
                       : inPart1      ? p1Spec.coinReward
                       : inSubView    ? GetSubStageVillageCoinReward(sIdx, !subCleared)
                                      : cur.stipendReward;
        int scaledStipend = (int)std::lround((float)rawStipend * dc.crRewardMult);

        UIRenderer::drawRect(panelX + 10.0f * scale, panelY + 10.0f * scale, panelW - 20.0f * scale, 54.0f * scale, Color4(0.12f, 0.16f, 0.24f, 0.95f), true, Color4(0.96f, 0.77f, 0.24f, 0.5f));
        UIRenderer::drawString(hdrCode, panelX + 20.0f * scale, panelY + 16.0f * scale, 13.5f * scale, inSubView ? Color4(0.45f, 1.0f, 0.72f) : Color4(0.96f, 0.77f, 0.24f));
        UIRenderer::drawString(hdrName, panelX + 20.0f * scale, panelY + 36.0f * scale, 11.0f * scale, Color4(1.0f, 1.0f, 1.0f));

        float currY = panelY + 72.0f * scale;
        UIRenderer::drawString("LOCATION:", panelX + 16.0f * scale, currY, 9.6f * scale, Color4(0.6f, 0.7f, 0.8f));
        UIRenderer::drawString(locStr, panelX + 82.0f * scale, currY, 9.6f * scale, Color4(0.9f, 0.95f, 1.0f));

        currY += 18.0f * scale;
        UIRenderer::drawString("THREAT LEVEL:", panelX + 16.0f * scale, currY, 9.6f * scale, Color4(0.6f, 0.7f, 0.8f));
        std::string starsStr = "";
        int starsCount = inSubView ? 4 : cur.difficultyStars;
        for (int s = 0; s < 5; s++) starsStr += (s < starsCount) ? "[*]" : "[ ]";
        UIRenderer::drawString(starsStr, panelX + 115.0f * scale, currY, 10.0f * scale, Color4(1.0f, 0.35f, 0.35f));

        currY += 15.0f * scale;
        UIRenderer::drawRect(panelX + 16.0f * scale, currY, panelW - 32.0f * scale, 1.5f, Color4(0.96f, 0.77f, 0.24f, 0.4f));

        currY += 6.0f * scale;
        UIRenderer::drawString("STRATEGIC BRIEFING:", panelX + 16.0f * scale, currY, 9.8f * scale, Color4(0.96f, 0.77f, 0.24f));
        currY += 13.0f * scale;
        UIRenderer::drawRect(panelX + 16.0f * scale, currY, panelW - 32.0f * scale, 34.0f * scale, Color4(0.09f, 0.12f, 0.17f, 0.95f), true, Color4(0.3f, 0.35f, 0.45f, 0.6f));
        UIRenderer::drawString(fitTextToWidth(brfStr, panelW - 44.0f * scale, 8.8f * scale), panelX + 22.0f * scale, currY + 9.0f * scale, 8.8f * scale, Color4(0.85f, 0.88f, 0.92f));

        currY += 38.0f * scale;
        UIRenderer::drawString("ENVIRONMENT & WEATHER (NO RNG):", panelX + 16.0f * scale, currY, 9.5f * scale, selMods.badgeColor);
        currY += 13.0f * scale;
        UIRenderer::drawRect(panelX + 16.0f * scale, currY, panelW - 32.0f * scale, 38.0f * scale, Color4(0.07f, 0.11f, 0.16f, 0.96f), true, selMods.badgeColor);
        int mapWUnits = (int)std::lround(selEnv.fieldMaxX - CASTLE_WALL_X);
        int mapHUnits = (int)std::lround(selEnv.fieldHalfZ * 2.0f);
        std::string envLine1 = std::string(selEnv.biomeName) + " | " + std::to_string(mapWUnits) + "x" + std::to_string(mapHUnits) + " | " + selEnv.timeLabel;
        std::string envLine2 = std::string(selMods.shortName) + " (" + selEnv.layoutName + "): " + selMods.effectSummary;
        UIRenderer::drawString(fitTextToWidth(envLine1, panelW - 44.0f * scale, 8.1f * scale), panelX + 22.0f * scale, currY + 5.0f * scale, 8.1f * scale, selEnv.hudFrameColor);
        UIRenderer::drawString(fitTextToWidth(envLine2, panelW - 44.0f * scale, 7.9f * scale), panelX + 22.0f * scale, currY + 20.0f * scale, 7.9f * scale, selMods.badgeColor);

        currY += 42.0f * scale;
        UIRenderer::drawString("ENEMY RECONNAISSANCE:", panelX + 16.0f * scale, currY, 9.8f * scale, Color4(1.0f, 0.45f, 0.45f));
        currY += 13.0f * scale;
        UIRenderer::drawRect(panelX + 16.0f * scale, currY, panelW - 32.0f * scale, 28.0f * scale, Color4(0.18f, 0.08f, 0.08f, 0.95f), true, Color4(0.85f, 0.25f, 0.25f, 0.6f));
        UIRenderer::drawString(fitTextToWidth(intStr, panelW - 44.0f * scale, 8.6f * scale), panelX + 22.0f * scale, currY + 7.0f * scale, 8.6f * scale, Color4(1.0f, 0.8f, 0.8f));

        currY += 32.0f * scale;
        UIRenderer::drawString(inSubView ? "SUB-STAGE MAIDEN & VILLAGE REWARD:" : "CLEAR UNLOCK REWARD:", panelX + 16.0f * scale, currY, 9.6f * scale, Color4(0.4f, 1.0f, 0.6f));
        currY += 13.0f * scale;
        UIRenderer::drawRect(panelX + 16.0f * scale, currY, panelW - 32.0f * scale, 26.0f * scale, Color4(0.08f, 0.18f, 0.12f, 0.95f), true, Color4(0.25f, 0.85f, 0.45f, 0.6f));
        UIRenderer::drawString(fitTextToWidth(unlStr, panelW - 44.0f * scale, 8.4f * scale), panelX + 22.0f * scale, currY + 6.0f * scale, 8.4f * scale, Color4(0.5f, 1.0f, 0.65f));

        currY += 30.0f * scale;
        UIRenderer::drawString((inSubView ? "VILLAGE COINS: +" : "CLEAR STIPEND: +") + formatCurrency(scaledStipend) + " COINS", panelX + 18.0f * scale, currY, 10.2f * scale, Color4(0.96f, 0.77f, 0.24f));

        // --- 5B. BATTLE DIFFICULTY SELECTOR ---
        float diffBoxX = panelX + 16.0f * scale;
        float diffBoxY = panelY + 344.0f * scale;
        float diffBoxW = panelW - 32.0f * scale;
        float diffBoxH = 126.0f * scale;
        UIRenderer::drawRect(diffBoxX, diffBoxY, diffBoxW, diffBoxH, Color4(0.10f, 0.12f, 0.18f, 0.96f), true, Color4(dc.color.r, dc.color.g, dc.color.b, 0.85f));
        UIRenderer::drawString("BATTLE DIFFICULTY:", diffBoxX + 8.0f * scale, diffBoxY + 5.0f * scale, 9.8f * scale, Color4(0.85f, 0.90f, 0.98f));
        UIRenderer::drawString(dc.name, diffBoxX + 148.0f * scale, diffBoxY + 5.0f * scale, 10.2f * scale, dc.color);

        float row1Y = diffBoxY + 22.0f * scale;
        float rowH = 24.0f * scale;
        float gap = 5.0f * scale;
        float w1 = (diffBoxW - 12.0f * scale - gap * 2.0f) / 3.0f;
        for (int i = 0; i < 3; i++) {
            const DifficultyConfig& opt = GetDifficultyConfig(static_cast<GameDifficulty>(i));
            bool active = (selectedDifficulty == opt.id);
            float bx = diffBoxX + 6.0f * scale + (float)i * (w1 + gap);
            Color4 bBg = active ? Color4(opt.color.r * 0.35f, opt.color.g * 0.35f, opt.color.b * 0.35f, 0.98f) : Color4(0.06f, 0.08f, 0.12f, 0.92f);
            Color4 bBd = active ? opt.color : Color4(0.32f, 0.36f, 0.45f, 0.75f);
            UIRenderer::drawRect(bx, row1Y, w1, rowH, bBg, true, bBd);
            UIRenderer::drawStringCentered(opt.name, bx + w1 * 0.5f, row1Y + 6.5f * scale, 8.6f * scale, active ? opt.color : Color4(0.75f, 0.80f, 0.88f));
        }

        float row2Y = row1Y + rowH + 5.0f * scale;
        float w2 = (diffBoxW - 12.0f * scale - gap) / 2.0f;
        for (int i = 0; i < 2; i++) {
            const DifficultyConfig& opt = GetDifficultyConfig(static_cast<GameDifficulty>(3 + i));
            bool active = (selectedDifficulty == opt.id);
            float bx = diffBoxX + 6.0f * scale + (float)i * (w2 + gap);
            Color4 bBg = active ? Color4(opt.color.r * 0.35f, opt.color.g * 0.35f, opt.color.b * 0.35f, 0.98f) : Color4(0.06f, 0.08f, 0.12f, 0.92f);
            Color4 bBd = active ? opt.color : Color4(0.32f, 0.36f, 0.45f, 0.75f);
            UIRenderer::drawRect(bx, row2Y, w2, rowH, bBg, true, bBd);
            UIRenderer::drawStringCentered(opt.name, bx + w2 * 0.5f, row2Y + 6.5f * scale, 9.0f * scale, active ? opt.color : Color4(0.75f, 0.80f, 0.88f));
        }

        char statBuf[160];
        snprintf(statBuf, sizeof(statBuf), "START %dG | HP x%.1f | HORDE x%.2f | GOLD x%.2f",
                 dc.startingGold, dc.hpMult, dc.spawnCountMult, dc.goldMult);
        UIRenderer::drawString(statBuf, diffBoxX + 8.0f * scale, row2Y + rowH + 6.0f * scale, 8.0f * scale, Color4(0.92f, 0.94f, 0.98f));
        static const char* kTierBuffLabel[5] = {
            "Normal clear unlocks Troops (shared on all modes)",
            "Clear Hard Stage: Unit gains +10% ATK permanently",
            "Clear V.Hard Stage: Unit gains -15% Cost permanently",
            "Clear Nightmare Stage: Unit gains +25% HP permanently",
            "Clear Ultimate Stage: Unit gains +45% Atk Spd"
        };
        UIRenderer::drawString(kTierBuffLabel[std::clamp((int)selectedDifficulty, 0, 4)],
                               diffBoxX + 8.0f * scale, row2Y + rowH + 20.0f * scale, 7.8f * scale, dc.color);
        std::string masteryLine = "4/4 Diff Buffs -> +20% ATK/HP, +80 ARM, -10% Cost! (" + std::to_string(totalMasteryBuffs) + " Earned)";
        UIRenderer::drawString(masteryLine,
                               diffBoxX + 8.0f * scale, row2Y + rowH + 33.0f * scale, 7.3f * scale, Color4(1.0f, 0.88f, 0.35f));

        // --- 5C. CAMPAIGN RUN MULTIPLIER SLIDER (x1 TO x40) ---
        {
            CampaignSliderLayout S = computeCampaignSliderLayout(screenW, screenH);
            UIRenderer::drawRect(S.boxX, S.boxY, S.boxW, S.boxH, Color4(0.08f, 0.11f, 0.17f, 0.96f), true,
                                 campaignRunMult > 1 ? Color4(0.96f, 0.77f, 0.24f, 0.92f) : Color4(0.32f, 0.48f, 0.68f, 0.85f));
            UIRenderer::drawString("CAMPAIGN RUNS (SLIDER x1-x40):", S.boxX + 8.0f * scale, S.boxY + 5.0f * scale, 8.6f * scale, Color4(0.75f, 0.90f, 1.0f));
            std::string curMultStr = "x" + std::to_string(campaignRunMult);
            UIRenderer::drawString(curMultStr, S.boxX + S.boxW - (float)curMultStr.size() * 7.5f * scale - 10.0f * scale,
                                   S.boxY + 4.5f * scale, 10.5f * scale,
                                   campaignRunMult > 1 ? Color4(1.0f, 0.86f, 0.25f) : Color4(0.45f, 1.0f, 0.72f));

            // [-] Nudge Button
            UIRenderer::drawRect(S.minusX, S.minusY, S.btnS, S.btnS,
                                 campaignRunMult > 1 ? Color4(0.28f, 0.14f, 0.18f, 0.95f) : Color4(0.10f, 0.12f, 0.16f, 0.70f),
                                 true, campaignRunMult > 1 ? Color4(1.0f, 0.50f, 0.45f) : Color4(0.28f, 0.32f, 0.38f));
            UIRenderer::drawStringCentered("-", S.minusX + S.btnS * 0.5f, S.minusY + 3.0f * scale, 11.0f * scale, Color4(1, 1, 1));

            // Slider Groove + Filled Track + Tick Notches + Draggable Knob
            UIRenderer::drawRect(S.trackX, S.trackY, S.trackW, S.trackH, Color4(0.04f, 0.06f, 0.10f, 0.98f), true, Color4(0.32f, 0.44f, 0.62f));
            float tNorm = (float)(campaignRunMult - 1) / 39.0f;
            float fillW = S.trackW * tNorm;
            if (fillW > 1.0f) {
                UIRenderer::drawRect(S.trackX + 1.0f, S.trackY + 1.0f, std::max(0.0f, fillW - 2.0f), S.trackH - 2.0f,
                                     Color4(0.96f, 0.74f, 0.22f, 0.96f));
            }
            static const int kTicks[5] = { 1, 10, 20, 30, 40 };
            for (int ti = 0; ti < 5; ti++) {
                float tx = S.trackX + ((float)(kTicks[ti] - 1) / 39.0f) * S.trackW;
                UIRenderer::drawRect(tx - 1.0f, S.trackY + S.trackH + 1.0f, 2.0f, 3.0f * scale, Color4(0.55f, 0.65f, 0.80f, 0.65f));
            }
            float knobW = 12.0f * scale, knobH = 18.0f * scale;
            float knobX = std::clamp(S.trackX + fillW - knobW * 0.5f, S.trackX - 2.0f, S.trackX + S.trackW - knobW + 2.0f);
            float knobY = S.trackY + S.trackH * 0.5f - knobH * 0.5f;
            UIRenderer::drawRect(knobX, knobY, knobW, knobH,
                                 isDraggingCampaignSlider ? Color4(0.45f, 1.0f, 0.72f, 1.0f) : Color4(1.0f, 0.90f, 0.32f, 0.98f),
                                 true, Color4(1, 1, 1));

            // [+] Nudge Button
            UIRenderer::drawRect(S.plusX, S.plusY, S.btnS, S.btnS,
                                 campaignRunMult < 40 ? Color4(0.14f, 0.34f, 0.22f, 0.95f) : Color4(0.10f, 0.12f, 0.16f, 0.70f),
                                 true, campaignRunMult < 40 ? Color4(0.42f, 1.0f, 0.58f) : Color4(0.28f, 0.32f, 0.38f));
            UIRenderer::drawStringCentered("+", S.plusX + S.btnS * 0.5f, S.plusY + 3.0f * scale, 11.0f * scale, Color4(1, 1, 1));

            // Quick Preset Chips (x1, x10, x20, x40)
            static const int kPresets[4] = { 1, 10, 20, 40 };
            for (int p = 0; p < 4; p++) {
                float cx = S.boxX + 8.0f * scale + (float)p * (S.chipW + S.chipGap);
                bool activeP = (campaignRunMult == kPresets[p]);
                UIRenderer::drawRect(cx, S.chipY, S.chipW, S.chipH,
                                     activeP ? Color4(0.24f, 0.42f, 0.18f, 0.98f) : Color4(0.11f, 0.14f, 0.21f, 0.92f),
                                     true, activeP ? Color4(1.0f, 0.88f, 0.28f) : Color4(0.32f, 0.42f, 0.56f, 0.7f));
                UIRenderer::drawStringCentered("x" + std::to_string(kPresets[p]), cx + S.chipW * 0.5f, S.chipY + 3.5f * scale, 8.2f * scale,
                                               activeP ? Color4(1.0f, 0.95f, 0.45f) : Color4(0.84f, 0.90f, 0.98f));
            }
        }

        float deployBtnX = panelX + 20.0f * scale;
        float deployBtnY = panelY + panelH - 64.0f * scale;
        float deployBtnW = panelW - 40.0f * scale;
        float deployBtnH = 46.0f * scale;

        if (inComingSoon) {
            UIRenderer::drawRect(deployBtnX, deployBtnY, deployBtnW, deployBtnH,
                Color4(0.14f, 0.16f, 0.22f, 0.95f), true, Color4(0.55f, 0.62f, 0.78f, 0.85f));
            UIRenderer::drawStringCentered("COMING SOON...", deployBtnX + deployBtnW * 0.5f, deployBtnY + 15.0f * scale, 13.5f * scale, Color4(1.0f, 0.86f, 0.30f));
        } else if (isSelectedUnlocked) {
            float pulseGold = 0.90f + 0.10f * std::sin(animTimer * 6.0f);
            Color4 bFill = (inPart1 && p1IsStory)
                ? Color4(0.22f * pulseGold, 0.84f * pulseGold, 0.82f * pulseGold, 0.98f)
                : Color4(0.96f * pulseGold, 0.77f * pulseGold, 0.24f * pulseGold, 0.98f);
            UIRenderer::drawRect(deployBtnX, deployBtnY, deployBtnW, deployBtnH, bFill, true, Color4(1.0f, 1.0f, 1.0f));
            std::string deployLbl = inPart1
                ? (p1IsStory ? "PLAY STORY CHAPTER ->" : "DEPLOY (3RD-PERSON COMBAT)")
                : ((campaignRunMult > 1) ? ("DEPLOY TROOPS (x" + std::to_string(campaignRunMult) + " FIGHT)") : "DEPLOY TROOPS (FIGHT)");
            UIRenderer::drawStringCentered(deployLbl, deployBtnX + deployBtnW * 0.5f, deployBtnY + 15.0f * scale,
                                           (inPart1 ? 12.2f : 13.8f) * scale, Color4(0.08f, 0.08f, 0.08f));
        } else {
            UIRenderer::drawRect(deployBtnX, deployBtnY, deployBtnW, deployBtnH,
                Color4(0.18f, 0.13f, 0.15f, 0.95f), true, Color4(0.50f, 0.25f, 0.28f, 0.8f));
            std::string lMsg = (inPart1 && !part1Unlocked) ? "[CLEAR 12-20 TO UNLOCK PART 1]" : "[STAGE LOCKED - CLEAR PREVIOUS]";
            UIRenderer::drawStringCentered(lMsg, deployBtnX + deployBtnW * 0.5f, deployBtnY + 16.0f * scale, 10.6f * scale, Color4(0.85f, 0.40f, 0.40f));
        }

        if (showEndlessModal) {
            UIRenderer::drawRect(0, 0, (float)screenW, (float)screenH, Color4(0.0f, 0.0f, 0.0f, 0.72f));
            float mw = std::min(620.0f * scale, (float)screenW - 40.0f);
            float mh = std::min(430.0f * scale, (float)screenH - 40.0f);
            float mx0 = ((float)screenW - mw) * 0.5f;
            float my0 = ((float)screenH - mh) * 0.5f;

            UIRenderer::drawRect(mx0, my0, mw, mh, Color4(0.06f, 0.08f, 0.12f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f));
            UIRenderer::drawRect(mx0, my0, mw, 50.0f * scale, Color4(0.11f, 0.14f, 0.20f, 0.98f), true, Color4(0.96f, 0.77f, 0.24f, 0.6f));
            UIRenderer::drawString("ENDLESS SURVIVAL: SELECT DIFFICULTY", mx0 + 22.0f * scale, my0 + 16.0f * scale, 15.0f * scale, Color4(0.96f, 0.77f, 0.24f));

            float closeX = mx0 + mw - 42.0f * scale;
            float closeY = my0 + 10.0f * scale;
            float closeS = 30.0f * scale;
            UIRenderer::drawRect(closeX, closeY, closeS, closeS, Color4(0.45f, 0.12f, 0.12f, 0.95f), true, Color4(0.95f, 0.4f, 0.4f));
            UIRenderer::drawStringCentered("X", closeX + closeS * 0.5f, closeY + 7.5f * scale, 13.0f * scale, Color4(1, 1, 1));

            UIRenderer::drawStringCentered("DAILY SCALING: ALL UNDEAD GAIN x1.75 HP & x1.75 DAMAGE EVERY NEW DAY!",
                                           mx0 + mw * 0.5f, my0 + 66.0f * scale, 10.2f * scale, Color4(0.45f, 0.95f, 1.0f));

            float rowX = mx0 + 26.0f * scale;
            float rowW = mw - 52.0f * scale;
            float startY = my0 + 98.0f * scale;
            float rowH = 44.0f * scale;
            float rowGap = 7.0f * scale;
            for (int i = 0; i < 5; i++) {
                const DifficultyConfig& opt = GetDifficultyConfig(static_cast<GameDifficulty>(i));
                bool active = (selectedDifficulty == opt.id);
                float ry = startY + (float)i * (rowH + rowGap);
                Color4 bg = active ? Color4(opt.color.r * 0.28f, opt.color.g * 0.28f, opt.color.b * 0.28f, 0.98f)
                                   : Color4(0.09f, 0.11f, 0.16f, 0.95f);
                Color4 bd = active ? opt.color : Color4(0.30f, 0.35f, 0.45f, 0.75f);
                UIRenderer::drawRect(rowX, ry, rowW, rowH, bg, true, bd);
                UIRenderer::drawString(opt.name, rowX + 14.0f * scale, ry + 7.0f * scale, 12.0f * scale, opt.color);
                char eStatBuf[160];
                snprintf(eStatBuf, sizeof(eStatBuf), "START %dG  |  HP x%.1f  |  DMG x%.1f  |  GOLD x%.2f  |  %s",
                         opt.startingGold, opt.hpMult, opt.dmgMult, opt.goldMult, opt.mechSummary);
                UIRenderer::drawString(eStatBuf, rowX + 14.0f * scale, ry + 24.0f * scale, 8.6f * scale, Color4(0.86f, 0.90f, 0.95f));
                if (active) {
                    UIRenderer::drawString("[SELECTED]", rowX + rowW - 88.0f * scale, ry + 14.0f * scale, 10.5f * scale, opt.color);
                }
            }

            float btnY = my0 + mh - 56.0f * scale;
            float btnH = 38.0f * scale;
            float halfW = (rowW - 14.0f * scale) * 0.5f;
            UIRenderer::drawRect(rowX, btnY, halfW, btnH, Color4(0.24f, 0.12f, 0.14f, 0.95f), true, Color4(0.85f, 0.35f, 0.35f));
            UIRenderer::drawStringCentered("CANCEL", rowX + halfW * 0.5f, btnY + 11.0f * scale, 12.5f * scale, Color4(1.0f, 0.85f, 0.85f));

            float goX = rowX + halfW + 14.0f * scale;
            UIRenderer::drawRect(goX, btnY, halfW, btnH, Color4(0.14f, 0.38f, 0.45f, 0.98f), true, dc.color);
            UIRenderer::drawStringCentered("DEPLOY ENDLESS", goX + halfW * 0.5f, btnY + 11.0f * scale, 12.5f * scale, Color4(1, 1, 1));
        }
    }

private:
    static float getScale(int screenW, int screenH) {
        return std::clamp(std::min(screenW / 1280.0f, screenH / 720.0f), 0.75f, 1.35f);
    }

    static StageMapNode buildStageNode(int act, int sub) {
        int stageNum = (act - 1) * STAGES_PER_ACT + sub;
        int stageIdx = stageNum - 1;
        int row = (sub - 1) / 5;
        int colRaw = (sub - 1) % 5;
        int col = (row % 2 == 0) ? colRaw : (4 - colRaw); // Clean 5x4 serpentine path
        float nx = 0.105f + (float)col * 0.1975f;
        float ny = 0.145f + (float)row * 0.195f;

        std::string code = "STAGE " + FormatStageCode(stageNum);
        int reward = CalculateStageInvestmentReward(stageNum);
        int stars = std::clamp(act + (sub >= 15 ? 1 : 0), 1, 5);

        std::string name = "FRONTIER SKIRMISH";
        std::string loc = "Outer Bastion Road";
        std::string brief = "Hold the citadel lanes against escalating hostile waves. Coordinate melee shields with ranged support.";
        std::string intel = "Mixed Undead Horde Vanguards";
        std::string unlock = "Tactical Treasury Payout";
        bool isBoss = false;

        // Act I Handcrafted Progression + Unlock Stages
        if (act == 1) {
            loc = (sub <= 5) ? "Citadel Outer Courtyard" : ((sub <= 10) ? "Obsidian Causeway" : "Nether Border Bastion");
            if (sub == 1) { name = "VANGUARD MUSTER"; intel = "Zombie Footmen (Low Armor)"; }
            else if (sub == 2) { name = "GOLDEN VEIN MINE"; intel = "Footmen, Bugle Horn & Bone Archers"; }
            else if (sub == 3) { name = "SHIELD WALL STAND"; intel = "Skeletal Cavalry & Bone Archers"; }
            else if (sub == 4) { name = "ARCANE DUSK"; intel = "Shadow Warlocks & Armored Corpses"; }
            else if (sub == 5) {
                name = "THE JADE RIFT"; intel = "Empress Xuan Yu (Immortal Cameo)";
                brief = "Daoist Empress Xuan Yu opens the astral Jade Rift! Clear x-5 milestone for a Store Item (no Troop).";
                isBoss = true;
            }
            else if (sub == 6) { name = "BRIMSTONE RIDGE"; intel = "Bulwark Titans & Bone Archers"; }
            else if (sub == 7) { name = "GHOUL BLITZ"; intel = "High-Speed Lightning Sprinters"; }
            else if (sub == 8) { name = "SNIPER PLATEAU"; intel = "Long-Range Cursed Bone Snipers"; }
            else if (sub == 9) { name = "IRON SIEGE LINE"; intel = "Heavy Tanks, Warlocks & Snipers"; }
            else if (sub == 10) {
                name = "OVERLORD MALAKOR"; intel = "ACT I BOSS: Overlord Malakor (5 Phases)";
                brief = "Break Overlord Malakor's Obsidian Altar across 5 phases! x-10 Milestone awards a Boutique Shop Item.";
                isBoss = true;
            }
            else if (sub == 15) {
                name = "GRAVE TITAN GOLEM"; intel = "MINI-BOSS #1: Grave Titan Golem";
                brief = "Calamity Mini-Boss Grave Titan marches! Clear x-15 Milestone for a Boutique Shop Item.";
                isBoss = true;
            }
            else if (sub == 20) {
                name = "ABYSSAL BUTCHER"; intel = "MINI-BOSS #2: Abyssal Butcher";
                brief = "Act I Finale! Crush Abyssal Butcher to open Act II & claim a Boutique Shop Item!";
                isBoss = true;
            } else {
                name = "CITADEL WATCH " + std::to_string(sub);
                intel = "Necromancers, Cavalry, Bone Snipers & Sprinters";
            }
        } else if (act == 2) {
            loc = "Dual-Gate Shadow Theater";
            if (sub == 1) { name = "TWIN GATE SIEGE"; brief = "Dual Gate Assault! Defend both North and South Gates against simultaneous 20-unit waves!"; }
            else if (sub == 5) { name = "DREAD REVENANT"; brief = "MINI-BOSS #3: Dread Revenant Warlord leads Dual-Lane shock cavalry! Awards Shop Item."; intel = "MINI-BOSS: Dread Revenant Warlord"; isBoss = true; }
            else if (sub == 10) { name = "BLIGHT BEHEMOTH"; brief = "MINI-BOSS #4: Blight Behemoth unleashes caustic acid pools! Awards Shop Item."; intel = "MINI-BOSS: Blight Behemoth"; isBoss = true; }
            else if (sub == 15) { name = "NETHER COLOSSUS"; brief = "MINI-BOSS #5: Nether Void Colossus bends gravity! Awards Shop Item."; intel = "MINI-BOSS: Nether Void Colossus"; isBoss = true; }
            else if (sub == 20) { name = "AWAKENED TITAN"; brief = "Act II Finale! Ascended Grave Titan leads the abyssal vanguard! Awards Shop Item & Act III."; intel = "MINI-BOSS: Ascended Grave Titan"; isBoss = true; }
            else { name = "SHADOW PASS " + std::to_string(sub); intel = "Necromancers, Warlocks & Heavy Tanks"; }
        } else if (act == 3) {
            loc = "Abyssal Gauntlet Bastion";
            if (sub == 5) { name = "ASCENDED BUTCHER"; brief = "Calamity Mini-Boss returns with Bulldozer Cleave Charges! Awards Boutique Shop Item."; intel = "MINI-BOSS: Ascended Abyssal Butcher"; isBoss = true; }
            else if (sub == 10) { name = "WARLORD REVENANT"; brief = "Calamity Mini-Boss Dread Revenant unleashes Blade Tempest! Awards Boutique Shop Item."; intel = "MINI-BOSS: Ascended Dread Revenant"; isBoss = true; }
            else if (sub == 15) { name = "ABYSSAL BEHEMOTH"; brief = "Calamity Mini-Boss Blight Behemoth corrupts the field with acid! Awards Boutique Shop Item."; intel = "MINI-BOSS: Ascended Blight Behemoth"; isBoss = true; }
            else if (sub == 20) { name = "SUPREME COLOSSUS"; brief = "Act III Finale! Destroy Supreme Nether Colossus to breach Act IV & claim Shop Item!"; intel = "MINI-BOSS: Supreme Nether Colossus"; isBoss = true; }
            else { name = "ABYSSAL MARCH " + std::to_string(sub); intel = "Elite Necromancers, Snipers & Bulwark Titans"; }
        } else if (act == 4) {
            static const char* kAct4SubNames[20] = {
                "PAST I: PEACH BLOSSOM PRINCESS",
                "PAST II: LANTERN FESTIVAL OF KUNLUN",
                "PAST III: OATH OF THE JADE SWORD",
                "PAST IV: RED RAIN AT DUSK",
                "PAST V: ENVOY OF THE BLOOD THRONE",
                "PAST VI: FALL OF THE SOUTHERN GATE",
                "PAST VII: WEEPING IMPERIAL ANCESTORS",
                "PAST VIII: THE FORBIDDEN TALISMAN",
                "PAST IX: NINE NIGHTS OF ASHES",
                "PAST X: RITUAL OF THE CORPSE CROWN",
                "PAST XI: TEARS FROZEN IN JADE",
                "PAST XII: BIRTH OF THE JIangSHI QUEEN",
                "PAST XIII: SEALING MILLIONS OF DEAD",
                "PAST XIV: VLADRIK'S BLOOD MIRROR CURSE",
                "PAST XV: PUPPET OF THE CRIMSON STRINGS",
                "PAST XVI: THREE CENTURIES OF SOLITUDE",
                "PAST XVII: WHISPERS BEHIND THE TALISMAN",
                "PAST XVIII: SHATTERING THE SOUL CHAINS",
                "PAST XIX: LAST TEAR OF THE MORTAL GIRL",
                "PAST XX: AWAKENING OF EMPRESS XUAN YU"
            };
            static const char* kAct4SubLocs[20] = {
                "Memory Fragment 1: Kunlun Peach Courtyard (300 Years Ago)",
                "Memory Fragment 2: Imperial River of Ten Thousand Lanterns",
                "Memory Fragment 3: Celestial Daoist Pavilion",
                "Memory Fragment 4: Border Watchtower Under Blood Rain",
                "Memory Fragment 5: Crimson Envoy's Audience Hall",
                "Memory Fragment 6: Burning Southern Imperial Gate",
                "Memory Fragment 7: Desecrated Royal Mausoleum",
                "Memory Fragment 8: Underground Talisman Archive",
                "Memory Fragment 9: Sea of Coffins at Kunlun Foot",
                "Memory Fragment 10: Altar of the Forbidden Jiangshi Seal",
                "Memory Fragment 11: Frozen Jade Lotus Chamber",
                "Memory Fragment 12: Obsidian Coffin of Rebirth",
                "Memory Fragment 13: Great Seal of the Eastern Necropolis",
                "Memory Fragment 14: Hall of the Blood Moon Mirror",
                "Memory Fragment 15: Puppet Throne of the Jiangshi Court",
                "Memory Fragment 16: Silent Jade Sanctum (Year 100-300)",
                "Memory Fragment 17: Inner Mindscape of the Zombie Queen",
                "Memory Fragment 18: Pillar of Sanguine Chains",
                "Memory Fragment 19: Steps of the Celestial Jade Throne",
                "Memory Fragment 20: Heart of the Jade Sanctum (Final Liberation)"
            };
            static const char* kAct4SubBriefs[20] = {
                "Sub-Stage 4-1 (Past Ch.1): Witness Princess Xuan Yu's peaceful youth tending Kunlun peach blossoms before the Vampire Plague.",
                "Sub-Stage 4-2 (Past Ch.2): In her memory, young Xuan Yu released a wish lantern to protect her people forever.",
                "Sub-Stage 4-3 (Past Ch.3): She mastered Daoist spirit-talismans not for war, but to heal the wounded along the frontier.",
                "Sub-Stage 4-4 (Past Ch.4): A crimson rain fell from a sunless sky—Lord Vladrik's Sanguine Blight began turning villagers into corpses.",
                "Sub-Stage 4-5 (Past Ch.5): Vladrik's envoy demanded Xuan Yu's royal bloodline in marriage, or her entire dynasty would rise as undead.",
                "Sub-Stage 4-6 (Past Ch.6): Refusing to kneel, Princess Xuan Yu held the burning Southern Gate for seven days as her guards fell.",
                "Sub-Stage 4-7 (Past Ch.7): Even her fallen father and brothers were reanimated by the Vampire Plague to march against her.",
                "Sub-Stage 4-8 (Past Ch.8): In the forbidden archive, she discovered the Sovereign Jiangshi Scroll: only an Undead Queen can command the dead to sleep.",
                "Sub-Stage 4-9 (Past Ch.9): For nine nights she wept blood while inscribing 10,000 golden talismans with her own lifeblood.",
                "Sub-Stage 4-10 (Past Ch.10): Xuan Yu drank the Yin-Cold Elixir on the jade altar, stopping her own heartbeat to save humanity.",
                "Sub-Stage 4-11 (Past Ch.11): Her warm mortal tears froze into green jade as her soul bridged the living world and the netherworld.",
                "Sub-Stage 4-12 (Past Ch.12): Rising from the obsidian coffin as the Zombie Queen, she ordered ten million corpses to halt their march.",
                "Sub-Stage 4-13 (Past Ch.13): She sealed the undead legions inside the Jade Sanctum, vowing to guard their slumber for eternity.",
                "Sub-Stage 4-14 (Past Ch.14): Enraged by her defiance, Lord Vladrik forged the Blood Moon Mirror to corrupt her talisman crown from afar.",
                "Sub-Stage 4-15 (Past Ch.15): Whenever the Blood Moon rose, Vladrik's strings forced her body to wage war while her trapped soul cried out.",
                "Sub-Stage 4-16 (Past Ch.16): For 300 lonely years she endured the curse in silence, waiting for a mortal army strong enough to break the mirror.",
                "Sub-Stage 4-17 (Past Ch.17): Her projections at 1-5 and across the sanctum were desperate pleas guiding Commander Aldric to her throne.",
                "Sub-Stage 4-18 (Past Ch.18): Shatter the outer Sanguine Pillars binding Xuan Yu's memories as all 57 undead types surge in frenzy!",
                "Sub-Stage 4-19 (Past Ch.19): One final memory remains: the mortal girl's promise that dawn would return when her cursed crown is broken.",
                "Sub-Stage 4-20 (Past Ch.20 - Finale): Duel Zombie Queen Xuan Yu across 5 Phases to shatter Vladrik's curse and awaken her as your Dawn General!"
            };
            int sIdx = std::clamp(sub - 1, 0, 19);
            name = kAct4SubNames[sIdx];
            loc = kAct4SubLocs[sIdx];
            brief = kAct4SubBriefs[sIdx];
            if (sub == 5 || sub == 10 || sub == 15) {
                intel = "EMPRESS MEMORY PROJECTION + Imperial Jiangshi Guard";
                isBoss = true;
            } else if (sub == 20) {
                intel = "OFFICIAL BOSS: Zombie Queen Xuan Yu (250,000 HP, 5 Phases)";
                isBoss = true;
            } else {
                intel = "Xuan Yu Past Flashback (" + std::to_string(sub) + "/20) - 40 Elite Undead Waves";
            }
        } else if (act == 5) {
            loc = "Crimson Blood Dominion";
            if (sub == 1) { name = "DAWN GENERAL PACT"; brief = "Empress Xuan Yu fights at your side! Clear 5-1 to recruit General Sir Galahad [W/A/S/D]!"; intel = "Flying Vampire Thralls & Nosferatu Bat Stalkers"; }
            else if (sub <= 5) { name = "NIGHTFALL MARCH " + std::to_string(sub); intel = "Flying Vampire Thralls, Bat Stalkers & Crossbows"; }
            else if (sub <= 11) { name = "SCARLET CITADEL " + std::to_string(sub); intel = "Dread Vampire Knights, Bat Stalkers & Arbalests"; }
            else if (sub < 20) { name = "SANGUINE COURT " + std::to_string(sub); intel = "Blood Countesses, Vampire Knights & Bats"; }
            else {
                name = "LORD VLADRIK";
                intel = "ACT V BOSS: Lord Vladrik, Vampire Sovereign (320,000 HP)";
                brief = "Act V Finale! Defeat Lord Vladrik's 320,000 HP Avatar across 5 Blood Phases—before his true Empire awakens in Acts 6-12!";
                isBoss = true;
            }
        } else if (act >= 6 && act <= 12) {
            static const char* kLateActLocs[7] = {
                "Blood Moon Citadel (Act VI)",
                "Nosferatu Catacombs (Act VII)",
                "Scarlet Necropolis (Act VIII)",
                "Eclipse Blood Throne (Act IX)",
                "Immortal Progenitor Halls (Act X)",
                "Abyssal Blood Singularity (Act XI)",
                "Omega Sanguine Sanctum (Act XII Finale)"
            };
            static const char* kLateActStagePrefixes[7] = {
                "BLOOD MOON BASTION ",
                "CATACOMB CRYPT ",
                "SCARLET SPIRE ",
                "ECLIPSE ALTAR ",
                "PROGENITOR GATE ",
                "SINGULARITY RIFT ",
                "OMEGA THRONE "
            };
            static const char* kLateActBossNames[7] = {
                "BLOOD ARCHDUKE VLADRIK II",
                "NOSFERATU PATRIARCH",
                "SCARLET SOVEREIGN",
                "ECLIPSE BLOOD MONARCH",
                "PROGENITOR ARCH-SOVEREIGN",
                "ABYSSAL BLOOD REGENT",
                "SUPREME VAMPIRE EMPEROR"
            };
            int lIdx = std::clamp(act - 6, 0, 6);
            loc = kLateActLocs[lIdx];
            if (act == 12 && sub == 20) {
                name = "SUPREME VAMPIRE EMPEROR";
                intel = "FINAL BOSS: 48,000,000 HP (150x 5-20) + Boss Summons + Nerf/Buff!";
                brief = "STAGE 12-20 GRAND FINALE! Supreme Vampire Emperor Vladrik has 48,000,000 HP (150x Stage 5-20), summons multi-thousand-HP legions & Calamity Bosses, nerfs your defenders, and buffs all Undead!";
                isBoss = true;
            } else if (sub == 20) {
                name = kLateActBossNames[lIdx];
                intel = std::string("ACT ") + std::to_string(act) + " BOSS: " + kLateActBossNames[lIdx] + " (5 Phases + Boss Summons)";
                brief = "Conquer the Act " + std::to_string(act) + " Vampire Sovereign to unseal Act " + std::to_string(act + 1) + " on your march toward Stage 12-20!";
                isBoss = true;
            } else if (sub % 5 == 0) {
                name = std::string(kLateActStagePrefixes[lIdx]) + std::to_string(sub);
                intel = "Calamity Mini-Boss + Multi-Thousand HP Vampire Legions";
                brief = "High-HP Vampire & Undead Vanguard led by an Ascended Calamity Mini-Boss! Awards a Boutique Shop Item.";
                isBoss = true;
            } else {
                name = std::string(kLateActStagePrefixes[lIdx]) + std::to_string(sub);
                intel = (act == 12) ? "All Enemies Spawn with Multi-Thousand HP + Vampire Lords" : "High-HP Vampire Lords, Countesses & Elite Undead";
                brief = "Advance through Act " + std::to_string(act) + "! Enemy HP, armor, and vampiric legions scale relentlessly toward Stage 12-20.";
            }
        }

        // Single-Source Stage Reward Metadata (Troops, x-5/10/15/20 Shop Items, Act V WASD Generals)
        StageRewardInfo sRew = GetStageRewardInfo(stageNum);
        if (sRew.kind == StageRewardKind::ShopItem) {
            int msIdx = (sRew.milestoneIndex >= 0) ? sRew.milestoneIndex : ((stageNum / 5) - 1);
            const SkinItem* previewItem = g_skins.previewMilestoneShopItem(msIdx);
            unlock = "SHOP ITEM: " + (previewItem ? previewItem->name : std::string("Boutique Armory Cosmetic"));
        } else if (sRew.kind == StageRewardKind::General) {
            unlock = "GENERAL [WASD]: " + sRew.title;
        } else if (sRew.kind == StageRewardKind::Troop) {
            unlock = "TROOP: " + sRew.title;
        } else {
            unlock = sRew.title;
        }
        if (sub == 20 && act == 4) {
            unlock += " + Gen. Xuan Yu + Act 5";
        } else if (sub == 20 && act < CAMPAIGN_ACTS) {
            unlock += " + Act " + std::to_string(act + 1);
        } else if (sub == 20 && act == CAMPAIGN_ACTS) {
            unlock += " + Eternal Emperor Crown";
        }

        // Append Mini-Boss / Boss tag if scheduled
        UnitType dummy; std::string mTitle;
        if (GetCampaignMiniBossForStage(stageNum, dummy, mTitle)) {
            isBoss = true;
        }

        return { stageIdx, code, name, loc, nx, ny, stars, brief, intel, unlock, reward, isBoss };
    }

    void drawMapCartography(float x, float y, float w, float h, float scale, const StageEnvironmentProfile* env = nullptr) {
        float compassX = x + w - 70.0f * scale;
        float compassY = y + 60.0f * scale;
        float cr = 28.0f * scale;
        Color4 accent = env ? env->hudFrameColor : Color4(0.96f, 0.77f, 0.24f);
        Color4 riverCol = env ? Color4(env->moatWaterColor.r, env->moatWaterColor.g, env->moatWaterColor.b, 0.55f)
                              : ((currentAct == 5) ? Color4(0.55f, 0.12f, 0.18f, 0.45f) : Color4(0.20f, 0.35f, 0.48f, 0.45f));

        // Subtle cartographic grid lines scaled to selected map density
        glColor4f(accent.r, accent.g, accent.b, 0.10f);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
        for (int gx = 1; gx < 6; gx++) {
            float lx = x + w * ((float)gx / 6.0f);
            glVertex2f(lx, y + 34.0f * scale); glVertex2f(lx, y + h - 8.0f * scale);
        }
        for (int gy = 1; gy < 4; gy++) {
            float ly = y + h * ((float)gy / 4.0f);
            glVertex2f(x + 8.0f * scale, ly); glVertex2f(x + w - 8.0f * scale, ly);
        }
        glEnd();

        glColor4f(accent.r, accent.g, accent.b, 0.45f);
        glLineWidth(1.5f);
        glBegin(GL_LINES);
        glVertex2f(compassX - cr, compassY); glVertex2f(compassX + cr, compassY);
        glVertex2f(compassX, compassY - cr); glVertex2f(compassX, compassY + cr);
        glVertex2f(compassX - cr * 0.7f, compassY - cr * 0.7f); glVertex2f(compassX + cr * 0.7f, compassY + cr * 0.7f);
        glVertex2f(compassX - cr * 0.7f, compassY + cr * 0.7f); glVertex2f(compassX + cr * 0.7f, compassY - cr * 0.7f);
        glEnd();
        UIRenderer::drawString("N", compassX - 4.0f * scale, compassY - cr - 12.0f * scale, 10.5f * scale, Color4(accent.r, accent.g, accent.b, 0.85f));

        float waveShift = env ? (float)(env->stageNum % 7) * 0.6f : 0.0f;
        glColor4f(riverCol.r, riverCol.g, riverCol.b, riverCol.a);
        glLineWidth(4.0f * scale);
        glBegin(GL_LINE_STRIP);
        for (int p = 0; p <= 30; p++) {
            float t = (float)p / 30.0f;
            float rx = x + w * 0.05f + t * (w * 0.90f);
            float ry = y + h * 0.25f + std::sin(t * 7.5f + waveShift) * (h * 0.12f) + t * (h * 0.45f);
            glVertex2f(rx, ry);
        }
        glEnd();

        glColor4f(accent.r * 0.55f, accent.g * 0.50f, accent.b * 0.42f, 0.35f);
        glLineWidth(1.8f * scale);
        for (int m = 0; m < 9; m++) {
            float mx = x + 40.0f * scale + (float)m * (w * 0.10f);
            float my = y + 36.0f * scale + std::sin((float)m * 1.5f + waveShift) * 10.0f * scale;
            float mw = 18.0f * scale;
            float mh = 14.0f * scale;
            glBegin(GL_LINE_STRIP);
            glVertex2f(mx - mw, my + mh);
            glVertex2f(mx, my - mh);
            glVertex2f(mx + mw, my + mh);
            glEnd();
        }
    }
};

} // namespace MedievalTD
